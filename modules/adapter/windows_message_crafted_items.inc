// PE 3.89 persistent descriptor-name grammar. 4C0AC0 stores the entire native
// 0xAC record, and 4C0110/4C0190 copy that record back without retaining a
// construction call frame. These readers recover its English source grammar;
// they never store a Chinese value in the record or a translated name cache.
namespace windows_message_crafted_items {
struct Atom { const char* source;const char* domain; };
struct Pattern { const char* source; };
struct Wood { const char* source;const char* pattern;const char* tree; };
#include "windows_message_crafted_item_atoms.inc"

MessageText lookup(const char* domain,const std::string& source) {
    return native_message_source::lookup(TextComponent::message_value,source,domain);
}
bool material(const std::string& source,MessageText& output);
bool capture(const std::string& source,const char* pattern,std::string& value) {
    const std::string syntax(pattern);
    const auto marker=syntax.find("%s");
    const auto prefix=syntax.substr(0,marker);
    const auto suffix=syntax.substr(marker+2);
    if(source.size()<=prefix.size()+suffix.size() ||
        source.compare(0,prefix.size(),prefix)!=0 ||
        source.compare(source.size()-suffix.size(),suffix.size(),suffix)!=0) return false;
    value=source.substr(prefix.size(),source.size()-prefix.size()-suffix.size());return true;
}
bool material(const std::string& source,MessageText& output) {
    for(const auto& atom:atoms) if(source==atom.source) {
        output=lookup(atom.domain,source);return true;
    }
    // 451B51 prefixes the native tree name to a timber item's base name;
    // 467A30's first-word mode can retain that tree as the crafting material.
    for(const auto* tree:trees) if(source==tree) {
        output=lookup("tree",source);return true;
    }
    // Exact wood replacements performed at 451C5B/451D3E. A translated word
    // is never sliced to reproduce the original English replacement offsets.
    for(const auto& wood:woods) if(source==wood.source) {
        output=native_message_source::format(lookup("crafted-wood-format",wood.pattern),
            {lookup("tree",wood.tree)},{"%s"});output.original=source;return true;
    }
    // 451770:4521EB/45254C combines the selected native flora adjective
    // with the noun chosen by its item-id and count branches. 467A30 uses
    // count=1, flags=4; 451650 calls the same producer with flags=0x12.
    struct FloraNoun { const char* word;const char* grammar; };
    for(const auto& noun:{
        FloraNoun{"flour","flour/flour"},FloraNoun{"straw","straw/straws"},
        FloraNoun{"grass","grass/grasses"},FloraNoun{"berry shrub","berry shrub/berry shrubs"},
        FloraNoun{"berries","berry/berries"},FloraNoun{"berry","berry/berries"},
        FloraNoun{"beans","bean/beans"},FloraNoun{"root","root/roots"},
        FloraNoun{"seeds","seed/seeds"},FloraNoun{"grains","grain/grains"},
        FloraNoun{"leaves","leaf/leaves"},FloraNoun{"flowers","flower/flowers"},
        FloraNoun{"cereal","cereal/cereals"},FloraNoun{"plant","plant/plants"},
        FloraNoun{"fruit","fruit/fruits"},FloraNoun{"mushroom","mushroom/mushrooms"}}) {
        // 467A30 mode 0x63 can select the last word of this native name.
        if(source==noun.word) {
            output=native_message_source::concat({lookup("grammar",noun.grammar)});
            output.original=source;return true;
        }
        for(const auto* adjective:flora_names) {
            if(source!=std::string(adjective)+" "+noun.word) continue;
            auto selected=native_message_source::concat({lookup("grammar",noun.grammar)});
            selected.original=noun.word;
            output=native_message_source::format(lookup("item","%s %s"),
                {lookup("nameatom",adjective),std::move(selected)},{"%s","%s"});
            output.original=source;return true;
        }
    }
    // 520CD5 / 521B97 persist these complete plant-name grammars in +9.
    // 451770 may subsequently sentence-case or lowercase that same name.
    // Keep the retting state before the generic "dried %s" rule below.
    for(const auto* pattern:{"Retted %s","retted %s","Dried retted %s","dried retted %s"}) {
        std::string argument;MessageText child;
        if(capture(source,pattern,argument) && material(argument,child)) {
            output=native_message_source::format(lookup("crafted-name-format",pattern),
                {std::move(child)},{"%s"});output.original=source;return true;
        }
    }
    for(const auto& pattern:crafted_patterns) {
        std::string argument;MessageText child;
        if(capture(source,pattern.source,argument) && material(argument,child)) {
            output=native_message_source::format(lookup("crafted-name-format",pattern.source),
                {std::move(child)},{"%s"});output.original=source;return true;
        }
    }
    // 467A30 requests count=1, flags=4. That native mode suppresses quality
    // and hook/string text; spoiled/rotten and winter still participate.
    for(const auto* prefix:{"spoiled ","rotten "}) {
        const auto length=std::strlen(prefix);
        if(source.compare(0,length,prefix)==0) {
            MessageText child;
            if(material(source.substr(length),child)) {
                const auto* key=*prefix=='s' ? "Spoiled " : "Rotten ";
                output=native_message_source::concat({lookup("item",key),std::move(child)});
                output.original=source;return true;
            }
        }
    }
    for(const auto* pattern:{"winter %s","slender %s trunk","block of %s wood"}) {
        std::string argument;MessageText child;
        if(capture(source,pattern,argument) && material(argument,child)) {
            output=native_message_source::format(lookup("item",pattern),{std::move(child)},{"%s"});
            output.original=source;return true;
        }
    }
    // 51CEC0 / 51E9D0 and the cleaning/dehairing branches preserve the
    // actual species atom in descriptor +0x31. Its native 25-byte spelling
    // has a dedicated inventory; it is never a creature's proper-name field.
    for(const auto* pattern:{"%s-skin","clean %s-skin","De-haired %s-skin",
                            "de-haired %s-skin","Cured %s-skin","cured %s-skin",
                            "Cured de-haired %s-skin","cured de-haired %s-skin",
                            "Soaked %s-skin","soaked %s-skin",
                            "Tanning %s-skin","tanning %s-skin",
                            "Rinsed %s-skin","rinsed %s-skin",
                            "%s fur","%s leather","%s cut","%s fat",
                            "%s bone","%s skull","%s tendon","%s tooth",
                            "%s feather","%s droppings",
                            "dried %s tendon","Dried %s tendon"}) {
        std::string argument;
        if(capture(source,pattern,argument)) {
            for(const auto& animal:animals) if(argument==animal) {
                output=native_message_source::format(lookup("crafted-animal-format",pattern),
                    {lookup("material.animal",argument)},{"%s"});output.original=source;return true;
            }
            // 467A30 mode 0x63 keeps only the last word of the native
            // "<species>-skin" name; that word can be part of a species.
            if(std::strcmp(pattern,"%s-skin")==0)
                for(const auto* fragment:animal_skin_fragments) if(argument==fragment) {
                    output=native_message_source::format(lookup("crafted-animal-format",pattern),
                        {lookup("material.word",argument)},{"%s"});output.original=source;return true;
                }
        }
    }
    // Native 451B51 prepends a concrete tree atom to the concrete base name.
    for(const auto* tree:trees) {
        const std::string prefix=std::string(tree)+" ";
        if(source.compare(0,prefix.size(),prefix)!=0) continue;
        MessageText child;
        if(material(source.substr(prefix.size()),child)) {
            output=native_message_source::format(lookup("item","%s %s"),
                {lookup("tree",tree),std::move(child)},{"%s","%s"});output.original=source;return true;
        }
    }
    return false;
}

bool garment(const unsigned char* descriptor,const char* original,MessageText& output) {
    // 442108 copies the textile descriptor selected by 4652A0. 4421A7
    // writes its +31 material and the original garment name to +9 with
    // "%s %s", retaining the copied descriptor's naming selector.
    const auto ingredient=message_source_utf8(reinterpret_cast<const char*>(descriptor+0x31));
    const auto source=message_source_utf8(original);
    if(ingredient.empty() || !source.starts_with(ingredient+" ")) return false;

    MessageText material_name;
    if(!material(ingredient,material_name)) return false;
    const auto base_name=source.substr(ingredient.size()+1);
    output=native_message_source::format(lookup("item","%s %s"),
        {std::move(material_name),lookup("item",base_name)},{"%s","%s"});
    output.original=source;
    return true;
}
}

Status message_material_source(const char* original,MessageText& output) {
    return windows_message_crafted_items::material(message_source_utf8(original),output) ?
        Status::ok : Status::unavailable;
}
Status message_crafted_item_source(const unsigned char* descriptor,const char* original,MessageText& output) {
    u32 id;std::memcpy(&id,descriptor+4,sizeof(id));
    // 4022B0 and 4BD813 retain the source naming selector while writing
    // "%s-flour" into a class-7, id-0x3d record. Higher selectors are
    // subsequently replaced by 451770's native unidentified-flora branch.
    std::string flour_material;
    if(id==0x3d && descriptor[0]==7 && descriptor[0x93]<2 &&
       windows_message_crafted_items::capture(message_source_utf8(original),"%s-flour",flour_material))
        return message_material_source(original,output);
    // 40148C constructs a straw record from the original flora descriptor.
    std::string straw_plant;
    if(id==0x1ad && descriptor[0]==11 && descriptor[0x93]<2 &&
       windows_message_crafted_items::capture(message_source_utf8(original),"%s straw",straw_plant))
        return message_material_source(original,output);
    if(id==0x10e || id==0x146 || id==0x151 || id==0x18f || id==0x198 ||
       id==0x19a || id==0x19b || id==0x19c || id==0x19d || id==0x19f ||
       id==0x1a0 || id==0x1a2 || id==0x1a3 || id==0x1ce || id==0x1cf ||
       id==0x1cd || id==0x1d6 || id==0x1d7 || id==0x1f4) {
        return message_material_source(original,output);
    }
    // 4BF4C0 constructs class-7, id-0 eggs with the exact "%s egg" name.
    std::string egg_species;
    if(id==0 && descriptor[0]==7 && windows_message_crafted_items::capture(
        message_source_utf8(original),"%s egg",egg_species))
        return message_material_source(original,output);
    if(descriptor[0]==2 && descriptor[0x93]==0 &&
       windows_message_crafted_items::garment(descriptor,original,output))
        return Status::ok;
    // +0x93 is the native naming selector: zero uses the base inventory;
    // one retains the supplied/generated +9 name. Flora selectors >=2 are
    // applied later by 451770 itself, after this same base-name boundary.
    if(descriptor[0x93]!=1) {
        output=message_source_lookup("item",original);return Status::ok;
    }
    return message_material_source(original,output);
}
