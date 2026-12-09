namespace windows_message_log_translation {
using Catalog=std::map<std::string,std::string,std::less<>>;
thread_local const Catalog* worker_catalog{};

Status lookup(TextComponent component,const char* original,const char* domain,std::string& output) {
    const auto value=worker_catalog->find(message_catalog::key({component,original,domain}));
    if(value==worker_catalog->end()) return Status::unavailable;
    output=value->second;
    return Status::ok;
}

struct Job {
    std::string original,translated;
    u64 revision{};
    bool running{},requested{};
};

class TranslationService {
    std::mutex mutex;
    std::condition_variable available;
    std::vector<std::thread> workers;
    std::shared_ptr<const Catalog> catalog;
    std::map<std::string,std::shared_ptr<Job>,std::less<>> jobs;
    std::deque<std::shared_ptr<Job>> queue;
    std::vector<std::shared_ptr<Job>> demand;
    u64 revision{},page_revision{};
    bool stopping{};

    void work() {
        for(;;) {
            std::unique_lock lock(mutex);
            available.wait(lock,[this] {return stopping || !queue.empty();});
            if(stopping) return;
            auto job=std::move(queue.front());
            queue.pop_front();
            job->running=true;
            const auto dictionary=catalog;
            lock.unlock();

            // History grammar uses the complete record and static rules. The
            // resident Host lock is never entered by a translation worker.
            worker_catalog=dictionary.get();
            std::string translated;
            const auto status=native_message_source::project(
                windows_message_history::source(job->original),lookup,true,translated);
            worker_catalog=nullptr;
            if(status==Status::unavailable) translated=job->original;

            lock.lock();
            job->translated=std::move(translated);
            job->revision=++revision;
            job->running=false;
        }
    }

public:
    void set_catalog(std::shared_ptr<const Catalog> snapshot) {
        std::lock_guard lock(mutex);
        catalog=std::move(snapshot);
        queue.clear();
        demand.clear();
        jobs.clear();
    }

    void begin_page() {
        std::lock_guard lock(mutex);
        // Width and paragraph construction use the same completed results
        // throughout this native read, even if more jobs finish meanwhile.
        page_revision=revision;
    }

    void submit(const std::vector<std::string>& records) {
        {
            std::lock_guard lock(mutex);
            for(const auto& job:demand) job->requested=false;
            demand.clear();
            queue.clear();
            for(const auto& original:records) {
                // FED1E formats authored notes as "-- %s".
                if(original.empty() || original.starts_with("-- ")) continue;
                auto& job=jobs[original];
                if(!job) job=std::make_shared<Job>(Job{original,{}});
                if(job->requested || (job->revision && job->revision<=page_revision)) continue;
                job->requested=true;
                demand.push_back(job);
                if(!job->running && !job->revision) queue.push_back(job);
            }
            if(workers.empty() && !queue.empty()) {
                const auto hardware=std::thread::hardware_concurrency();
                const auto count=hardware>2 ? std::min(4u,hardware-1) : 2u;
                for(unsigned worker=0;worker<count;++worker)
                    workers.emplace_back([this] {work();});
            }
        }
        available.notify_all();
    }

    std::string display(std::string original) {
        std::lock_guard lock(mutex);
        const auto found=jobs.find(original);
        if(found!=jobs.end() && found->second->revision && found->second->revision<=page_revision)
            return found->second->translated;
        return original;
    }

    bool ready() {
        std::lock_guard lock(mutex);
        // Publish a complete batch together. A missing translation already
        // displays the original and needs no repaint by itself.
        bool changed=false;
        for(const auto& job:demand) {
            if(!job->revision) return false;
            changed|=job->translated!=job->original;
        }
        return changed;
    }

    ~TranslationService() {
        {
            std::lock_guard lock(mutex);
            stopping=true;
        }
        available.notify_all();
        for(auto& worker:workers) worker.join();
    }
};

// Module shutdown joins the workers before unloading the Adapter image.
TranslationService* service{};

Status load_catalog() {
    std::vector<char> snapshot;
    const auto status=service_text(ModuleId::catalog,catalog_op::message_entries,nullptr,0,snapshot);
    if(status!=Status::ok) return status;
    auto catalog=std::make_shared<Catalog>();
    const std::string_view entries(snapshot.data(),snapshot.size()-1);
    for(std::size_t begin=0;begin<entries.size();) {
        const auto tab=entries.find('\t',begin);
        const auto end=entries.find('\n',tab+1);
        catalog->emplace(entries.substr(begin,tab-begin),entries.substr(tab+1,end-tab-1));
        begin=end+1;
    }
    if(!service) service=new TranslationService;
    service->set_catalog(std::move(catalog));
    return Status::ok;
}

void shutdown() {
    delete service;
    service=nullptr;
}
}
