// Completed semantic results belong to one synchronous native-text parse.
// Live actor fields do not change while its recursive grammar is resolving;
// quest placeholders and recorded text retain separate parsing domains.
namespace windows_text_parse {
using Text=native_message_source::Text;
enum class ParseDomain { history,conversation,item,live_conversation,quest_conversation };
struct ParseResult { bool matched;Text text; };
using ParseKey=std::pair<ParseDomain,std::pair<char,std::string>>;
using ParseMemo=std::map<ParseKey,ParseResult>;
struct ParseSession;
thread_local ParseSession* current_parse{};
// No translated output, UI identity, position or pixels are retained. Only
// completed results are reused, and the root call releases the entire memo.
struct ParseSession {
    ParseMemo local;
    ParseSession* previous;
    ParseMemo* memo;
    ParseSession():previous(current_parse),memo(previous?previous->memo:&local) {current_parse=this;}
    ~ParseSession() {current_parse=previous;}
    template<class Parser>
    bool resolve(ParseDomain domain,const std::string& input,char kind,Text& output,Parser parser) {
        const ParseKey key{domain,{kind,input}};
        const auto found=memo->find(key);
        if(found!=memo->end()) {
            if(found->second.matched) output=found->second.text;
            return found->second.matched;
        }
        Text text;
        const bool matched=parser(input,kind,text);
        const auto entry=memo->emplace(key,ParseResult{matched,std::move(text)}).first;
        if(matched) output=entry->second.text;
        return matched;
    }
};
}
