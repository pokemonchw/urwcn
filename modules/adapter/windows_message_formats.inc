// Windows 3.89 message-producing sprintf call sites.
// Evidence: docs/evidence/settlement-formats-implemented-sites.tsv and the
// complete Ghidra caller / native disassembly records named there.
// Original buffers, formats, arguments and return values remain native.

namespace windows_conversation_sources { Status source(const char*,MessageText&); }
namespace windows_message_formats {
constexpr u32 first_hook=0xb600;
enum class Kind { signed32,signed_long32,unsigned32,real64,character,domain,descriptor,bound,optional_bound,control,literal,speech,debug_generated_name };
struct Parameter {
    u32 word;
    const char* conversion;
    Kind kind;
    const char* tag;
};
struct Entry {
    u32 site;
    u32 format;
    const char* key;
    std::initializer_list<Parameter> parameters;
};
const Entry entries[]{
    {0x2be3,0x0,nullptr,{}},
    {0x3fda,0x18ca90,"format.0058ca90",{{2,"%s",Kind::domain,"terrain"}}},
    {0x42c9,0x18cc10,"format.0058cc10",{{2,"%s",Kind::bound,nullptr}}},
    {0x463c,0x18cc74,"format.0058cc74",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x4f86,0x18cf80,"format.0058cf80",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x5d48,0x18d2e8,"format.0058d2e8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x5d6f,0x18d308,"format.0058d308",{{2,"%s",Kind::bound,nullptr}}},
    {0x63df,0x18d458,"format.0058d458",{{2,"%s",Kind::bound,nullptr}}},
    {0x64a9,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.0058d49c"},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::literal,"format.0058d494"}}},
    {0x69af,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x6d5b,0x18d4d8,"format.0058d4d8",{{2,"%s",Kind::bound,nullptr}}},
    {0x6e1a,0x18d4ec,"format.0058d4ec",{{2,"%s",Kind::bound,nullptr}}},
    {0x6e41,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0xb857,0x18e290,"format.0058e290",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::control,nullptr}}},
    {0x10106,0x18f77c,"format.0058f77c",{{2,"%s",Kind::control,nullptr}}},
    {0x13c05,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1ac0c,0x191368,"format.00591368",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x1ac42,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1bee0,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x1dfa2,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1f3b9,0x1918a0,"format.005918a0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr}}},
    {0x1f3ef,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1f7d9,0x1918cc,"format.005918cc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x1f80f,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1fb98,0x19190c,"format.0059190c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1fbc6,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x22391,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x2243c,0x1919ac,"format.005919ac",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%s",Kind::domain,"npc"}}},
    {0x225c2,0x1919f4,"format.005919f4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%s",Kind::domain,"npc"}}},
    {0x2288b,0x191a2c,"format.00591a2c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x228d2,0x191a44,"format.00591a44",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x22919,0x191a70,"format.00591a70",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x22ac3,0x191a88,"format.00591a88",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x231d9,0x191aa4,"format.00591aa4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x23206,0x191ab8,"format.00591ab8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x2344e,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x23675,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x2373e,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x23a06,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x23afb,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x23e6e,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x23ec6,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x2446e,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x24522,0x191c0c,"format.00591c0c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x24557,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x25c8b,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x26742,0x191e80,"format.00591e80",{{2,"%d",Kind::signed32,nullptr}}},
    {0x2b489,0x192138,"format.00592138",{{2,"%d",Kind::signed32,nullptr}}},
    {0x2b4bf,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x2b501,0x19214c,"format.0059214c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x2b537,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x2c842,0x192180,"format.00592180",{{2,"%s",Kind::bound,nullptr}}},
    {0x2c8c7,0x1921b0,"format.005921b0",{{2,"%s",Kind::bound,nullptr}}},
    {0x2cdf0,0x192280,"format.00592280",{{2,"%s",Kind::bound,nullptr}}},
    {0x2cf23,0x192320,"format.00592320",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x2cf5b,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x2cfb5,0x192344,"format.00592344",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x2cfed,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x2d04b,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x2d342,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x2d432,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x2da85,0x192468,"format.00592468",{{2,"%s",Kind::bound,nullptr}}},
    {0x2daaf,0x1924d8,"format.005924d8",{{2,"%s",Kind::bound,nullptr}}},
    {0x2dfba,0x1927f4,"format.005927f4",{{2,"%s",Kind::domain,"terrain"}}},
    {0x2e4c6,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005aabd4"},{3,"%s",Kind::literal,"format.005928a0"},{4,"%s",Kind::control,nullptr}}},
    {0x2e50f,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005aabd4"},{3,"%s",Kind::literal,"format.005928b0"},{4,"%s",Kind::control,nullptr}}},
    {0x2e541,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005aabd4"},{3,"%s",Kind::literal,"format.005928b8"},{4,"%s",Kind::control,nullptr}}},
    {0x2fafe,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x2fef0,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x30036,0x192a70,"format.00592a70",{{2,"%d",Kind::signed32,nullptr}}},
    {0x3006b,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x304b1,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x311a7,0x192c28,"format.00592c28",{{2,"%s",Kind::bound,nullptr}}},
    {0x311a7,0x192c80,"format.00592c80",{{2,"%s",Kind::bound,nullptr}}},
    {0x311a7,0x192cd0,"format.00592cd0",{{2,"%s",Kind::bound,nullptr}}},
    {0x31c48,0x192ff0,"format.00592ff0",{{2,"%s",Kind::bound,nullptr}}},
    {0x31c96,0x193040,"format.00593040",{{2,"%s",Kind::bound,nullptr}}},
    {0x32a2d,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x32b86,0x193208,"format.00593208",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x32bbc,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x32f06,0x1933a8,"format.005933a8",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"herbal.effect"}}},
    {0x33e70,0x1935f4,"format.005935f4",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x33ea6,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x33ef3,0x193624,"format.00593624",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x33f29,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x341af,0x19365c,"format.0059365c",{{2,"%s",Kind::descriptor,nullptr},{3,"%.2f",Kind::real64,nullptr},{5,"%.2f",Kind::real64,nullptr}}},
    {0x341e5,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x3424c,0x193698,"format.00593698",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr},{6,"%.2f",Kind::real64,nullptr},{8,"%.2f",Kind::real64,nullptr}}},
    {0x34283,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x344cd,0x1936d8,"format.005936d8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%.2f",Kind::real64,nullptr}}},
    {0x347c6,0x193720,"format.00593720",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x34dcd,0x1937b8,"format.005937b8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x34df6,0x1937cc,"format.005937cc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x350e1,0x1938f4,"format.005938f4",{{2,"%s",Kind::bound,nullptr}}},
    {0x350e1,0x193910,"format.00593910",{{2,"%s",Kind::bound,nullptr}}},
    {0x357e9,0x0,nullptr,{}},
    {0x35b90,0x193bac,"format.00593bac",{{2,"%s",Kind::bound,nullptr}}},
    {0x3634d,0x0,nullptr,{{2,"%s",Kind::literal,"format.00593c10"}}},
    {0x36400,0x193c34,"format.00593c34",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x36436,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x364a6,0x193c64,"format.00593c64",{{2,"%s",Kind::descriptor,nullptr},{3,"%u",Kind::unsigned32,nullptr}}},
    {0x364dc,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x36646,0x193c94,"format.00593c94",{{2,"%.2f",Kind::real64,nullptr}}},
    {0x36fa2,0x193cf0,"format.00593cf0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%.2f",Kind::real64,nullptr}}},
    {0x36fc6,0x193d24,"format.00593d24",{{2,"%.2f",Kind::real64,nullptr}}},
    {0x37140,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x3ae09,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x3b7e2,0x194510,"format.00594510",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x3efea,0x196424,"format.00596424",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::literal,"format.005ae618"}}},
    {0x3f042,0x196440,"format.00596440",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::literal,"format.005ae618"}}},
    {0x3f7c4,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x3f94b,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x3faca,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005964ac"},{3,"%s",Kind::domain,"menu.recipe"},{4,"%s",Kind::domain,"menu.recipe"}}},
    {0x40a53,0x19650c,"format.0059650c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr},{7,"%d",Kind::signed32,nullptr}}},
    {0x40a83,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x40abe,0x19653c,"format.0059653c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x40aee,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x40da5,0x19656c,"format.0059656c",{{2,"%d",Kind::signed32,nullptr},{3,"%u",Kind::unsigned32,nullptr}}},
    {0x40dd5,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x40e39,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x41185,0x1965d0,"format.005965d0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x411b5,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x4152d,0x0,nullptr,{{2,"%s",Kind::optional_bound,nullptr}}},
    {0x415a5,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x41624,0x1966f0,"format.005966f0",{{2,"%s",Kind::bound,nullptr}}},
    {0x41624,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x41bab,0x0,nullptr,{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x41cd1,0x196818,"format.00596818",{{2,"%u",Kind::unsigned32,nullptr},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::bound,nullptr}}},
    {0x4201d,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x438b8,0x0,nullptr,{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x43b35,0x196ac8,"format.00596ac8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x43b65,0x196ae0,"format.00596ae0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x43baa,0x196af8,"format.00596af8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x43ed6,0x196b48,"format.00596b48",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x43f22,0x196b78,"format.00596b78",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x4445a,0x196cf4,"format.00596cf4",{{2,"%s",Kind::bound,nullptr}}},
    {0x444a1,0x196d24,"format.00596d24",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x444ce,0x196c5c,"format.00596c5c",{{2,"%s",Kind::bound,nullptr}}},
    {0x44bdb,0x0,nullptr,{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x45384,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x45683,0x0,nullptr,{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x45a5d,0x196ac8,"format.00596ac8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x45a8d,0x196ae0,"format.00596ae0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x45ad2,0x196af8,"format.00596af8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x45b93,0x196b48,"format.00596b48",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x45b93,0x196b78,"format.00596b78",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x45b93,0x196efc,"format.00596efc",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x46175,0x197004,"format.00597004",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x461a6,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x472fc,0x19721c,"format.0059721c",{{2,"%s",Kind::bound,nullptr}}},
    {0x47337,0x197250,"format.00597250",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x475fe,0x1971ec,"format.005971ec",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x475fe,0x1972b4,"format.005972b4",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x47728,0x197348,"format.00597348",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x4775e,0x19738c,"format.0059738c",{{2,"%s",Kind::bound,nullptr}}},
    {0x47aaf,0x1974d0,"format.005974d0",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::bound,nullptr}}},
    {0x4904b,0x0,nullptr,{{2,"%s",Kind::domain,"skill"}}},
    {0x4908b,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x490c4,0x19789c,"format.0059789c",{{2,"%s",Kind::bound,nullptr}}},
    {0x4c2b5,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x4c901,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x4cb93,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x4dcc6,0x1988b4,"format.005988b4",{{2,"%s",Kind::bound,nullptr}}},
    {0x4eaf8,0x198bdc,"format.00598bdc",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x4eb28,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x4edb3,0x198bf8,"format.00598bf8",{{2,"%s",Kind::bound,nullptr}}},
    {0x4f442,0x198c40,"format.00598c40",{{2,"%u",Kind::unsigned32,nullptr}}},
    {0x4f4b1,0x198c70,"format.00598c70",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x4f4b1,0x0,nullptr,{}},
    {0x4f596,0x198c88,"format.00598c88",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x4f855,0x198c40,"format.00598c40",{{2,"%u",Kind::unsigned32,nullptr}}},
    {0x4f885,0x198c70,"format.00598c70",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x4f96a,0x198c88,"format.00598c88",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x50416,0x193bac,"format.00593bac",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x50466,0x198d70,"format.00598d70",{{2,"%s",Kind::bound,nullptr}}},
    {0x505cf,0x193bac,"format.00593bac",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x50605,0x0,nullptr,{}},
    {0x50747,0x1955e8,"format.005955e8",{{2,"%s",Kind::bound,nullptr}}},
    {0x508aa,0x195600,"format.00595600",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x50a0d,0x195620,"format.00595620",{{2,"%s",Kind::descriptor,nullptr},{3,"%.2f",Kind::real64,nullptr}}},
    {0x50af1,0x19564c,"format.0059564c",{{2,"%s",Kind::bound,nullptr}}},
    {0x50b33,0x0,nullptr,{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x511d6,0x198bf8,"format.00598bf8",{{2,"%s",Kind::bound,nullptr}}},
    {0x54e4e,0x195ab4,"format.00595ab4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x54e7e,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x56b8e,0x0,nullptr,{{2,"%s",Kind::domain,"action"}}},
    {0x56bba,0x0,nullptr,{{2,"%s",Kind::domain,"action"}}},
    {0x56be6,0x0,nullptr,{{2,"%s",Kind::domain,"action"}}},
    {0x57995,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x57a9d,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x57b1c,0x195ddc,"format.00595ddc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x57b4c,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x58140,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x58417,0x195f4c,"format.00595f4c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x5849b,0x1d8258,"format.005d8258",{{2,"%s",Kind::literal,"format.00595e48"},{3,"%s",Kind::bound,nullptr}}},
    {0x58909,0x196008,"format.00596008",{{2,"%s",Kind::bound,nullptr}}},
    {0x58a41,0x196064,"format.00596064",{{2,"%s",Kind::bound,nullptr}}},
    {0x5a3ab,0x1962c0,"format.005962c0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x5a3e1,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x5a41e,0x1962d8,"format.005962d8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x5a454,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x5a4e1,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x5a62d,0x19630c,"format.0059630c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x5a663,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x5a6a0,0x196314,"format.00596314",{{2,"%.2f",Kind::real64,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x5a6d6,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x5a71e,0x196334,"format.00596334",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x5a754,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x5a7ab,0x196348,"format.00596348",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x5a7e1,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x5a826,0x196364,"format.00596364",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x5a856,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x5aa1b,0x196398,"format.00596398",{{2,"%.0f",Kind::real64,nullptr}}},
    {0x5aa54,0x1963a4,"format.005963a4",{{2,"%d",Kind::signed32,nullptr},{3,"%.2f",Kind::real64,nullptr}}},
    {0x5ac07,0x1963c8,"format.005963c8",{{2,"%.0f",Kind::real64,nullptr}}},
    {0x5ac44,0x1963a4,"format.005963a4",{{2,"%d",Kind::signed32,nullptr},{3,"%.2f",Kind::real64,nullptr}}},
    {0x5aca5,0x1963d4,"format.005963d4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x5acd5,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x5ae50,0x196404,"format.00596404",{{2,"%s",Kind::bound,nullptr}}},
    {0x61f00,0x199228,"format.00599228",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x62104,0x199238,"format.00599238",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x621ec,0x18d4ec,"format.0058d4ec",{{2,"%s",Kind::bound,nullptr}}},
    {0x6220e,0x19925c,"format.0059925c",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::domain,"tool-suitability"}}},
    {0x6224f,0x199270,"format.00599270",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::domain,"tool-suitability"}}},
    {0x622b1,0x18d4ec,"format.0058d4ec",{{2,"%s",Kind::bound,nullptr}}},
    {0x622c6,0x199290,"format.00599290",{{2,"%s",Kind::bound,nullptr}}},
    {0x622f7,0x19929c,"format.0059929c",{{2,"%s",Kind::domain,"item.quality"}}},
    {0x622f7,0x1992bc,"format.005992bc",{{2,"%s",Kind::domain,"item.quality"}}},
    {0x62385,0x1992e4,"format.005992e4",{{2,"%s",Kind::domain,"item.quality"}}},
    {0x62385,0x199308,"format.00599308",{{2,"%s",Kind::domain,"item.quality"}}},
    {0x624d5,0x19932c,"format.0059932c",{{2,"%s",Kind::bound,nullptr}}},
    {0x62674,0x199330,"format.00599330",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x626a4,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x628e3,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x62920,0x199354,"format.00599354",{{2,"%u",Kind::unsigned32,nullptr},{3,"%.2f",Kind::real64,nullptr}}},
    {0x62950,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x629d2,0x19936c,"format.0059936c",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x62a02,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x62a4e,0x1993a0,"format.005993a0",{{2,"%u",Kind::unsigned32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x62b1a,0x1993d0,"format.005993d0",{{2,"%.2f",Kind::real64,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x62b4a,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x62bff,0x1993f0,"format.005993f0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x62c2f,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x65282,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.0059a1d0"},{3,"%s",Kind::domain,"craft-requirement-description"},{4,"%s",Kind::literal,"format.0059a1cc"}}},
    {0x6550b,0x19a1d4,"format.0059a1d4",{{2,"%s",Kind::descriptor,nullptr},{3,"%s",Kind::domain,"material"},{4,"%.2f",Kind::real64,nullptr}}},
    {0x65541,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x65615,0x19a1f0,"format.0059a1f0",{{2,"%s",Kind::domain,"material"}}},
    {0x6564b,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x6598a,0x19a1f0,"format.0059a1f0",{{2,"%s",Kind::domain,"material"}}},
    {0x659c1,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x65c7c,0x19a25c,"format.0059a25c",{{2,"%s",Kind::descriptor,nullptr},{3,"%s",Kind::domain,"material"},{4,"%d",Kind::signed32,nullptr}}},
    {0x65cbf,0x19a288,"format.0059a288",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x65d0b,0x19a29c,"format.0059a29c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr},{7,"%d",Kind::signed32,nullptr}}},
    {0x67f5f,0x19a848,"format.0059a848",{{2,"%s",Kind::bound,nullptr}}},
    {0x680fc,0x19a8b0,"format.0059a8b0",{{2,"%d",Kind::signed32,nullptr}}},
    {0x68132,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x68180,0x19a8cc,"format.0059a8cc",{{2,"%u",Kind::unsigned32,nullptr},{3,"%u",Kind::unsigned32,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x681b6,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x68234,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x68548,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x689c4,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x68a2a,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x68d28,0x19a92c,"format.0059a92c",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x68dc4,0x19a954,"format.0059a954",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x68e59,0x19a968,"format.0059a968",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x68eff,0x19a980,"format.0059a980",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x68f34,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x69014,0x19a9a4,"format.0059a9a4",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x69048,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x69182,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.0059a1d0"},{3,"%s",Kind::domain,"craft-requirement-description"},{4,"%s",Kind::literal,"format.0059a1cc"}}},
    {0x69222,0x19a9f8,"format.0059a9f8",{{2,"%s",Kind::bound,nullptr}}},
    {0x692d3,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x693e7,0x19aa68,"format.0059aa68",{{2,"%s",Kind::bound,nullptr}}},
    {0x693e7,0x19aa7c,"format.0059aa7c",{{2,"%s",Kind::bound,nullptr}}},
    {0x6941c,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x694b8,0x19aa90,"format.0059aa90",{{2,"%u",Kind::unsigned32,nullptr},{3,"%u",Kind::unsigned32,nullptr}}},
    {0x695e0,0x18d4ec,"format.0058d4ec",{{2,"%s",Kind::bound,nullptr}}},
    {0x6963d,0x18d4ec,"format.0058d4ec",{{2,"%s",Kind::bound,nullptr}}},
    {0x69659,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x69f18,0x19aad0,"format.0059aad0",{{2,"%s",Kind::bound,nullptr}}},
    {0x6a08d,0x19ab50,"format.0059ab50",{{2,"%s",Kind::bound,nullptr}}},
    {0x6a1c2,0x19aad0,"format.0059aad0",{{2,"%s",Kind::bound,nullptr}}},
    {0x6b117,0x19acb0,"format.0059acb0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x6b147,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x6b2c1,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x6b7b8,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x6b834,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x6b8a6,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x6b8fe,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x6b957,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x6b9a0,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x6d63b,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x807a6,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x80a26,0x19bdd4,"format.0059bdd4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x80aba,0x19be04,"format.0059be04",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x80b5c,0x19be60,"format.0059be60",{{2,"%d",Kind::signed32,nullptr}}},
    {0x80bd6,0x19be24,"format.0059be24",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x80c45,0x19be80,"format.0059be80",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x80c7a,0x19bea8,"format.0059bea8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x80c9d,0x19becc,"format.0059becc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x81909,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x81a74,0x19bf78,"format.0059bf78",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x81aad,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x8202b,0x19bff4,"format.0059bff4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x82064,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x820ac,0x19c024,"format.0059c024",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x820e5,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x8212b,0x19c044,"format.0059c044",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x82164,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x8219f,0x19c068,"format.0059c068",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x821d8,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x8221a,0x19c094,"format.0059c094",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x82253,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x82293,0x19c0bc,"format.0059c0bc",{{2,"%d",Kind::signed32,nullptr},{3,"%u",Kind::unsigned32,nullptr}}},
    {0x822cc,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x823ea,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x82453,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x82593,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x82633,0x19c220,"format.0059c220",{{2,"%d",Kind::signed32,nullptr}}},
    {0x82683,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x826d9,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x82bbf,0x19c2f0,"format.0059c2f0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x82bef,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x8387d,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x838f5,0x19c428,"format.0059c428",{{2,"%.2f",Kind::real64,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x83929,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x83aab,0x19c46c,"format.0059c46c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x83ae1,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x85314,0x19c8d4,"format.0059c8d4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x8534a,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x85652,0x19c940,"format.0059c940",{{2,"%d",Kind::signed32,nullptr}}},
    {0x85688,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x86c4b,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x86ece,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x86f8b,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x873ac,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x87c47,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x8879c,0x19cab0,"format.0059cab0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x887d2,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x89292,0x19cc3c,"format.0059cc3c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x892c3,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x8a01d,0x19ce9c,"format.0059ce9c",{{2,"%s",Kind::bound,nullptr}}},
    {0x8a01d,0x19cebc,"format.0059cebc",{{2,"%s",Kind::bound,nullptr}}},
    {0x8a01d,0x19cedc,"format.0059cedc",{{2,"%s",Kind::bound,nullptr}}},
    {0x8a091,0x19cf08,"format.0059cf08",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x8a0f2,0x19cf44,"format.0059cf44",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x8a123,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x8aa5e,0x19d080,"format.0059d080",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr},{7,"%d",Kind::signed32,nullptr}}},
    {0x8aa8e,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    // Search input and the selected creature's +30h name stay original.
    {0x8b525,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.0059d104"},{3,"%s",Kind::control,nullptr},{4,"%s",Kind::control,nullptr}}},
    {0x8b588,0x19d130,"format.0059d130",{{2,"%s",Kind::control,nullptr}}},
    {0x8b5b3,0x19d13c,"format.0059d13c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x8b5db,0x19d14c,"format.0059d14c",{{2,"%d",Kind::signed32,nullptr},{3,"%u",Kind::unsigned32,nullptr}}},
    {0x8b5fd,0x19d160,"format.0059d160",{{2,"%u",Kind::unsigned32,nullptr}}},
    {0x8b7a6,0x19d188,"format.0059d188",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x8b8e1,0x19d1bc,"format.0059d1bc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x8ba16,0x19d188,"format.0059d188",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x8e014,0x19d314,"format.0059d314",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x8e044,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x9266d,0x19d648,"format.0059d648",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr}}},
    {0x926a5,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x926fd,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x928e5,0x19d68c,"format.0059d68c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr}}},
    {0x9291b,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x9618e,0x19d848,"format.0059d848",{{2,"%s",Kind::bound,nullptr}}},
    {0x9620e,0x19d85c,"format.0059d85c",{{2,"%s",Kind::bound,nullptr}}},
    {0x9f9bb,0x1d8258,"format.005d8258",{{2,"%s",Kind::literal,"format.0059e41c"},{3,"%s",Kind::bound,nullptr}}},
    {0x9fe5a,0x19e440,"format.0059e440",{{2,"%s",Kind::bound,nullptr}}},
    {0xa09a8,0x19e5d0,"format.0059e5d0",{{2,"%s",Kind::domain,"npc"}}},
    {0xa0e50,0x19e654,"format.0059e654",{{2,"%d",Kind::signed32,nullptr},{3,"%.2f",Kind::real64,nullptr},{5,"%.2f",Kind::real64,nullptr}}},
    {0xa0e80,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xa0ee5,0x19e678,"format.0059e678",{{2,"%d",Kind::signed32,nullptr},{3,"%.2f",Kind::real64,nullptr}}},
    {0xa0f15,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xa10d0,0x19e690,"format.0059e690",{{2,"%d",Kind::signed32,nullptr}}},
    {0xa1105,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xa13f9,0x19e72c,"format.0059e72c",{{2,"%s",Kind::bound,nullptr}}},
    {0xa14fc,0x19e750,"format.0059e750",{{2,"%s",Kind::bound,nullptr}}},
    {0xa1682,0x19e81c,"format.0059e81c",{{2,"%d",Kind::signed32,nullptr}}},
    {0xa2473,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0xa26ad,0x19ea7c,"format.0059ea7c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0xaaa72,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xab6b5,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0xab762,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0xaba9a,0x1a021c,"format.005a021c",{{2,"%s",Kind::domain,"npc"}}},
    {0xabaf7,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xad228,0x1a0298,"format.005a0298",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr},{7,"%d",Kind::signed32,nullptr}}},
    {0xaf568,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xaf763,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xbfd7f,0x1a43d8,"format.005a43d8",{{2,"%d",Kind::signed32,nullptr}}},
    {0xbff55,0x1a441c,"format.005a441c",{{2,"%d",Kind::signed32,nullptr}}},
    {0xd535c,0x1a5230,"format.005a5230",{{2,"%s",Kind::domain,"fatigue-prefix"},{3,"%s",Kind::domain,"fatigue"}}},
    {0xd5595,0x1a529c,"format.005a529c",{{2,"%s",Kind::domain,"status"}}},
    {0xd5651,0x1a52a8,"format.005a52a8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0xd56b1,0x1a529c,"format.005a529c",{{2,"%s",Kind::domain,"status"}}},
    {0xd6c95,0x1a53f4,"format.005a53f4",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0xd817e,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005a5570"},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::domain,"injury-change"}}},
    {0xd81f8,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005a5584"},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::literal,"format.005a5578"}}},
    {0xd8da9,0x1a579c,"format.005a579c",{{2,"%s",Kind::bound,nullptr}}},
    {0xd8e09,0x1a57c4,"format.005a57c4",{{2,"%d",Kind::signed32,nullptr}}},
    {0xd9334,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0xd95ca,0x1a5824,"format.005a5824",{{2,"%s",Kind::domain,"herbal.effect"}}},
    {0xd95fa,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xd984d,0x1a5838,"format.005a5838",{{2,"%s",Kind::domain,"herbal.effect"}}},
    {0xd9885,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xd993a,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0xd9a29,0x1a5858,"format.005a5858",{{2,"%s",Kind::bound,nullptr}}},
    {0xd9a84,0x1a587c,"format.005a587c",{{2,"%s",Kind::bound,nullptr}}},
    {0xd9c18,0x1a5920,"format.005a5920",{{2,"%s",Kind::bound,nullptr}}},
    {0xd9c8f,0x0,nullptr,{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0xda349,0x1a5a0c,"format.005a5a0c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0xda376,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xda39e,0x1a5a30,"format.005a5a30",{{2,"%d",Kind::signed32,nullptr}}},
    {0xda3cb,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xdab60,0x1a5df0,"format.005a5df0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0xdab7f,0x1a5e10,"format.005a5e10",{{2,"%d",Kind::signed32,nullptr}}},
    {0xdc9f8,0x0,nullptr,{{2,"%s",Kind::domain,"action"}}},
    {0xdccb9,0x1a5fbc,"format.005a5fbc",{{2,"%s",Kind::domain,"physical-requirement"},{3,"%s",Kind::domain,"bodypart"}}},
    {0xdccf8,0x0,nullptr,{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::domain,"action"}}},
    {0xdcd1b,0x1a6004,"format.005a6004",{{2,"%s",Kind::domain,"physical-requirement"}}},
    {0xdcd6c,0x1a6010,"format.005a6010",{{2,"%s",Kind::domain,"action"}}},
    {0xdce07,0x1a603c,"format.005a603c",{{2,"%.2f",Kind::real64,nullptr}}},
    {0xdce3d,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0xe8f91,0x1a8a70,"format.005a8a70",{{2,"%s",Kind::bound,nullptr}}},
    {0xe8ffd,0x1a8ab4,"format.005a8ab4",{{2,"%s",Kind::bound,nullptr}}},
    {0xe90b8,0x1a8ad0,"format.005a8ad0",{{2,"%s",Kind::bound,nullptr}}},
    {0xe9bc1,0x1a8e50,"format.005a8e50",{{2,"%s",Kind::bound,nullptr}}},
    {0xf6f53,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::bound,nullptr}}},
    {0xfb926,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::control,nullptr},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::control,nullptr}}},
    {0xfbb85,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::control,nullptr},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::control,nullptr}}},
    {0xfc51f,0x1aa764,"format.005aa764",{{2,"%d",Kind::signed32,nullptr}}},
    {0x101090,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1010e3,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x101a5d,0x0,nullptr,{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x101ab3,0x1aaf2c,"format.005aaf2c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x101ae3,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x101b0e,0x1aaf4c,"format.005aaf4c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x101b44,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x101d00,0x1aaf60,"format.005aaf60",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x101e42,0x1aafd4,"format.005aafd4",{{2,"%s",Kind::bound,nullptr}}},
    {0x101e6d,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x101ecf,0x196ac8,"format.00596ac8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x101efc,0x196ae0,"format.00596ae0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x101f26,0x1ab000,"format.005ab000",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x102129,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x102485,0x1ab1b0,"format.005ab1b0",{{2,"%s",Kind::domain,"terrain"}}},
    {0x10296e,0x196ac8,"format.00596ac8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x10299e,0x196ae0,"format.00596ae0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1029f0,0x196af8,"format.00596af8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x107593,0x1ac28c,"format.005ac28c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1075e8,0x1ac2ac,"format.005ac2ac",{{2,"%s",Kind::domain,"location-relative"}}},
    {0x1075e8,0x1ac2cc,"format.005ac2cc",{{2,"%s",Kind::domain,"location-relative"}}},
    {0x107724,0x1ac2e4,"format.005ac2e4",{{2,"%s",Kind::control,nullptr}}},
    {0x10776f,0x1ac2fc,"format.005ac2fc",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x1077ea,0x1ac320,"format.005ac320",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::bound,nullptr}}},
    {0x10780e,0x18c680,"format.0058c680",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x107882,0x1ac340,"format.005ac340",{{2,"%s",Kind::bound,nullptr}}},
    {0x1078cf,0x1ac354,"format.005ac354",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr}}},
    {0x1078fe,0x1ac378,"format.005ac378",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1079b6,0x1ac398,"format.005ac398",{{2,"%s",Kind::bound,nullptr}}},
    {0x107aa8,0x1ac3e4,"format.005ac3e4",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x107ada,0x1ac3ec,"format.005ac3ec",{{2,"%s",Kind::bound,nullptr}}},
    {0x107ada,0x1ac3f4,"format.005ac3f4",{{2,"%s",Kind::bound,nullptr}}},
    {0x107b0b,0x1ac404,"format.005ac404",{{2,"%d",Kind::signed32,nullptr}}},
    {0x107b4e,0x1ac418,"format.005ac418",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x107b88,0x1ac434,"format.005ac434",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x107bb2,0x1ac44c,"format.005ac44c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x107db8,0x1ac4a8,"format.005ac4a8",{{2,"%s",Kind::bound,nullptr}}},
    {0x107e3a,0x18c670,"format.0058c670",{{2,"%s",Kind::bound,nullptr}}},
    {0x107e7c,0x1ac4cc,"format.005ac4cc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x107f17,0x1ac4ec,"format.005ac4ec",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x107f42,0x1ac510,"format.005ac510",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::domain,"location-relative"}}},
    {0x107fcb,0x1ac520,"format.005ac520",{{2,"%s",Kind::bound,nullptr}}},
    {0x10801c,0x1ac53c,"format.005ac53c",{{2,"%u",Kind::unsigned32,nullptr}}},
    {0x1081dd,0x1ac550,"format.005ac550",{{2,"%s",Kind::domain,"terrain"},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr},{7,"%d",Kind::signed32,nullptr},{8,"%d",Kind::signed32,nullptr},{9,"%.2f",Kind::real64,nullptr}}},
    {0x10820d,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x10825c,0x1ac5a0,"format.005ac5a0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x10828c,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1082db,0x1ac5bc,"format.005ac5bc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x10830b,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x10834d,0x1ac5d4,"format.005ac5d4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1083b0,0x1ac5dc,"format.005ac5dc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1083d6,0x1ac5f8,"format.005ac5f8",{{2,"%s",Kind::bound,nullptr}}},
    {0x108470,0x1ac600,"format.005ac600",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr},{7,"%d",Kind::signed32,nullptr}}},
    {0x1084a4,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x10867b,0x1ac65c,"format.005ac65c",{{2,"%s",Kind::bound,nullptr}}},
    {0x117d52,0x1acef4,"format.005acef4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x117d87,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x117df4,0x1acf1c,"format.005acf1c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x117e2a,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x117f25,0x1acf34,"format.005acf34",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x117f53,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1182a3,0x1acf34,"format.005acf34",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1182d1,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1189d6,0x1ad090,"format.005ad090",{{2,"%s",Kind::domain,"terrain"}}},
    {0x118a25,0x1acfd4,"format.005acfd4",{{2,"%s",Kind::domain,"terrain"}}},
    {0x118f00,0x1ad1f0,"format.005ad1f0",{{2,"%s",Kind::bound,nullptr}}},
    {0x119104,0x0,nullptr,{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x119c73,0x1ad428,"format.005ad428",{{2,"%d",Kind::signed32,nullptr}}},
    {0x119d74,0x1ad43c,"format.005ad43c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x119db4,0x1ad45c,"format.005ad45c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x11a055,0x1ad494,"format.005ad494",{{2,"%d",Kind::signed32,nullptr}}},
    {0x11a082,0x1ad4b4,"format.005ad4b4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x11b14c,0x196ac8,"format.00596ac8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x11b17e,0x196ae0,"format.00596ae0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x11b1d1,0x196af8,"format.00596af8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x11b8cb,0x1ad750,"format.005ad750",{{2,"%.2f",Kind::real64,nullptr}}},
    {0x11b8fb,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x11b91f,0x1ad768,"format.005ad768",{}},
    {0x11b948,0x1ad77c,"format.005ad77c",{}},
    {0x11b971,0x1ad7a8,"format.005ad7a8",{}},
    {0x11b99a,0x1ad7d4,"format.005ad7d4",{}},
    {0x11b9c3,0x1ad808,"format.005ad808",{}},
    {0x11b9e8,0x1ad840,"format.005ad840",{}},
    {0x11c036,0x1adab4,"format.005adab4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x11c04e,0x1adac4,"format.005adac4",{{2,"%s",Kind::bound,nullptr}}},
    {0x11c84a,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x11c91a,0x1adcb0,"format.005adcb0",{{2,"%s",Kind::domain,"npc"}}},
    {0x11ccc7,0x1adcf8,"format.005adcf8",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x11cd7f,0x1add1c,"format.005add1c",{{2,"%s",Kind::bound,nullptr}}},
    {0x11ce1a,0x196064,"format.00596064",{{2,"%s",Kind::bound,nullptr}}},
    {0x11d379,0x1ad6a8,"format.005ad6a8",{{2,"%s",Kind::bound,nullptr}}},
    {0x11d3fe,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x11da7a,0x196064,"format.00596064",{{2,"%s",Kind::bound,nullptr}}},
    {0x11de3a,0x1ade5c,"format.005ade5c",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x11ee5a,0x1ade5c,"format.005ade5c",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x11f0c9,0x1ae128,"format.005ae128",{{2,"%s",Kind::bound,nullptr}}},
    {0x11fb0f,0x1ae250,"format.005ae250",{{2,"%s",Kind::domain,"terrain"}}},
    {0x1202ff,0x0,nullptr,{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x120534,0x1ae78c,"format.005ae78c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12057a,0x1ae7b0,"format.005ae7b0",{{2,"%s",Kind::bound,nullptr}}},
    {0x12057a,0x1ae7f0,"format.005ae7f0",{{2,"%s",Kind::bound,nullptr}}},
    {0x120dad,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x120f7c,0x1aeac0,"format.005aeac0",{{2,"%u",Kind::unsigned32,nullptr},{3,"%u",Kind::unsigned32,nullptr}}},
    {0x121c9b,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x1220d4,0x1aeeb8,"format.005aeeb8",{{2,"%s",Kind::bound,nullptr}}},
    {0x122104,0x1aeee4,"format.005aeee4",{{2,"%s",Kind::bound,nullptr}}},
    {0x1224a1,0x1aefa4,"format.005aefa4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x1224d7,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x122508,0x1aefc8,"format.005aefc8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x12253e,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12259a,0x1aefe0,"format.005aefe0",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1225d0,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x122627,0x1aefa4,"format.005aefa4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x12265d,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12268f,0x1aeff0,"format.005aeff0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1226bf,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x122c01,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x122c9b,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1233a4,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005af088"},{3,"%s",Kind::domain,"skill"},{4,"%s",Kind::control,nullptr}}},
    {0x126e29,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x126ea6,0x1b0140,"format.005b0140",{{2,"%d",Kind::signed32,nullptr}}},
    {0x126ed6,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x127b61,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12899e,0x1b05fc,"format.005b05fc",{{2,"%s",Kind::control,nullptr}}},
    {0x1289ce,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x128efb,0x1b060c,"format.005b060c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x128f31,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x129305,0x1b0668,"format.005b0668",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr},{7,"%d",Kind::signed32,nullptr}}},
    {0x129335,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12af89,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12b2f4,0x1b08ac,"format.005b08ac",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr}}},
    {0x12b328,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12b38c,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12b435,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12b5af,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12b962,0x1b096c,"format.005b096c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x12b998,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12b9cd,0x1b098c,"format.005b098c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x12ba03,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12ba96,0x1b09b0,"format.005b09b0",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x12bacd,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12bcbf,0x1b09cc,"format.005b09cc",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr},{6,"%.2f",Kind::real64,nullptr}}},
    {0x12bcef,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12be18,0x1b0a00,"format.005b0a00",{{2,"%.2f",Kind::real64,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x12be48,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12bf0c,0x1b0a1c,"format.005b0a1c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x12bf42,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12bf71,0x1b0a48,"format.005b0a48",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x12bfa1,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12d6cf,0x1b0b9c,"format.005b0b9c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x12d6ff,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12dc85,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x12dd3f,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x12ddfe,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x12de72,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x12e554,0x1b0c40,"format.005b0c40",{{2,"%d",Kind::signed32,nullptr}}},
    {0x12e58a,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x12e627,0x1b0c50,"format.005b0c50",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x12f257,0x1b0cfc,"format.005b0cfc",{{2,"%s",Kind::control,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x12f450,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x12f4f9,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x13019e,0x1b0f80,"format.005b0f80",{{2,"%d",Kind::signed32,nullptr}}},
    {0x130202,0x1b0fa4,"format.005b0fa4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x1305c2,0x1b101c,"format.005b101c",{{2,"%s",Kind::domain,"skill"},{3,"%d",Kind::signed32,nullptr},{4,"%s",Kind::domain,"skill"},{5,"%d",Kind::signed32,nullptr}}},
    {0x1305f8,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x130671,0x1b0bbc,"format.005b0bbc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x1306b5,0x1b0bbc,"format.005b0bbc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x1306ea,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x13087c,0x1b1090,"format.005b1090",{{2,"%d",Kind::signed32,nullptr}}},
    {0x130931,0x1b10e8,"format.005b10e8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1309ac,0x1b10f8,"format.005b10f8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1309ec,0x1b1108,"format.005b1108",{{2,"%d",Kind::signed32,nullptr}}},
    {0x130a8c,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x130abe,0x1b1138,"format.005b1138",{{2,"%d",Kind::signed32,nullptr}}},
    {0x130af5,0x1b1154,"format.005b1154",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x130b2a,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x130b54,0x1b116c,"format.005b116c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x130b89,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x130bd1,0x1b1180,"format.005b1180",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x130c06,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x130d0e,0x1b119c,"format.005b119c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x130d43,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x130d92,0x1b11c4,"format.005b11c4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x130dc7,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x13133a,0x1b11e8,"format.005b11e8",{{2,"%s",Kind::bound,nullptr}}},
    {0x132289,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1322bd,0x1b13a4,"format.005b13a4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x132472,0x1b13f4,"format.005b13f4",{{2,"%s",Kind::domain,"terrain"}}},
    {0x132622,0x1b1434,"format.005b1434",{{2,"%s",Kind::domain,"terrain"}}},
    {0x1326c0,0x1b1488,"format.005b1488",{{2,"%s",Kind::domain,"npc"}}},
    {0x1431fd,0x1b62a4,"format.005b62a4",{{2,"%s",Kind::bound,nullptr}}},
    {0x147272,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1472eb,0x1b6b60,"format.005b6b60",{{2,"%u",Kind::unsigned32,nullptr}}},
    {0x147330,0x1b6b98,"format.005b6b98",{{2,"%u",Kind::unsigned32,nullptr},{3,"%u",Kind::unsigned32,nullptr}}},
    {0x1476e4,0x1b6c80,"format.005b6c80",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x14771d,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1578e5,0x1cc660,"format.005cc660",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x157915,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x157957,0x1cc698,"format.005cc698",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x157987,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x158bc1,0x1cc808,"format.005cc808",{{2,"%s",Kind::bound,nullptr}}},
    {0x1612f7,0x1d80dc,"format.005d80dc",{{2,"%s",Kind::control,nullptr}}},
    {0x1614e1,0x1d8104,"format.005d8104",{{2,"%s",Kind::control,nullptr}}},
    {0x1616a9,0x1d8188,"format.005d8188",{{2,"%s",Kind::control,nullptr}}},
    {0x16390d,0x1d88c4,"format.005d88c4",{{2,"%s",Kind::literal,"format.00592d20"}}},
    {0x165b23,0x1d9050,"format.005d9050",{{2,"%s",Kind::bound,nullptr}}},
    {0x165cce,0x1d90a8,"format.005d90a8",{{2,"%s",Kind::bound,nullptr}}},
    {0x165ee8,0x1d91f8,"format.005d91f8",{{2,"%s",Kind::bound,nullptr}}},
    {0x16615a,0x1d9328,"format.005d9328",{{2,"%s",Kind::bound,nullptr}}},
    {0x166307,0x18ca90,"format.0058ca90",{{2,"%s",Kind::domain,"terrain"}}},
    {0x16639a,0x1aafd4,"format.005aafd4",{{2,"%s",Kind::bound,nullptr}}},
    {0x1663d8,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0x1663f5,0x1d9398,"format.005d9398",{}},
    {0x16643e,0x196ac8,"format.00596ac8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x16646f,0x196ae0,"format.00596ae0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x166498,0x1ab000,"format.005ab000",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1664be,0x1d93bc,"format.005d93bc",{}},
    {0x1664db,0x1d93d8,"format.005d93d8",{}},
    {0x1666cb,0x196ac8,"format.00596ac8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x1666fb,0x196ae0,"format.00596ae0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x16674c,0x196af8,"format.00596af8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x166b22,0x1d9584,"format.005d9584",{{2,"%d",Kind::signed32,nullptr}}},
    {0x166b52,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x166d36,0x0,nullptr,{{2,"%s",Kind::domain,"terrain"}}},
    {0x166d6d,0x1d95bc,"format.005d95bc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x166d9d,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x16736f,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005d9688"},{3,"%s",Kind::descriptor,nullptr},{4,"%s",Kind::literal,"format.005d9660"}}},
    {0x167577,0x1d9714,"format.005d9714",{{2,"%s",Kind::bound,nullptr}}},
    {0x167800,0x1d98cc,"format.005d98cc",{{2,"%s",Kind::bound,nullptr}}},
    {0x167a82,0x193ccc,"format.00593ccc",{{2,"%s",Kind::domain,"track-size"}}},
    {0x167aa2,0x193ccc,"format.00593ccc",{{2,"%s",Kind::domain,"track-size"}}},
    {0x167b28,0x1d9974,"format.005d9974",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::bound,nullptr}}},
    {0x167b4a,0x1d99b0,"format.005d99b0",{{2,"%s",Kind::literal,"format.005d9990"}}},
    {0x167b94,0x1d99b0,"format.005d99b0",{{2,"%s",Kind::literal,"format.005d99b4"}}},
    // 567BC6 reads the full direction from 58E710 (e.g. "south-east").
    {0x167bda,0x1d99dc,"format.005d99dc",{{2,"%s",Kind::domain,"geography.direction"}}},
    {0x167c54,0x1d99e8,"format.005d99e8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x167c89,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x167ccc,0x1d99fc,"format.005d99fc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x167d01,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x167d2f,0x1d9a0c,"format.005d9a0c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x167d64,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x16b005,0x1d9b48,"format.005d9b48",{{2,"%d",Kind::signed32,nullptr}}},
    {0x16b035,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x16b13f,0x1d9b54,"format.005d9b54",{{2,"%d",Kind::signed32,nullptr}}},
    {0x16b3ea,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x16c130,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x16c1ce,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005d9d48"},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::control,nullptr}}},
    {0x16c5ae,0x1d9de4,"format.005d9de4",{{2,"%s",Kind::bound,nullptr}}},
    {0x16c9a6,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005d9f70"},{3,"%s",Kind::descriptor,nullptr},{4,"%s",Kind::bound,nullptr}}},
    {0x16ca35,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005d9f94"},{3,"%s",Kind::descriptor,nullptr},{4,"%s",Kind::bound,nullptr}}},
    {0x16ffb1,0x196564,"format.00596564",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::descriptor,nullptr}}},
    {0x170013,0x1da3d8,"format.005da3d8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x170061,0x1da3f8,"format.005da3f8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1702dc,0x1da448,"format.005da448",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x170333,0x1da468,"format.005da468",{{2,"%d",Kind::signed32,nullptr}}},
    {0x170588,0x1da514,"format.005da514",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1705de,0x1da52c,"format.005da52c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1706e0,0x1da54c,"format.005da54c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17071c,0x1da560,"format.005da560",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17076e,0x1da578,"format.005da578",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1707aa,0x1da590,"format.005da590",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1707f2,0x1da578,"format.005da578",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x170831,0x1da5a8,"format.005da5a8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x170883,0x1da578,"format.005da578",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x170912,0x1da5c8,"format.005da5c8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x170944,0x1da5dc,"format.005da5dc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x17096b,0x1da608,"format.005da608",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1709a1,0x1da618,"format.005da618",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x1709dd,0x1da644,"format.005da644",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x170a1c,0x1da674,"format.005da674",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x170a49,0x1da698,"format.005da698",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x170a7b,0x1da6b0,"format.005da6b0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x170ad7,0x1da6d8,"format.005da6d8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x170b08,0x1da6fc,"format.005da6fc",{{2,"%.2f",Kind::real64,nullptr}}},
    {0x170b34,0x1da710,"format.005da710",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x170dc3,0x1da7c4,"format.005da7c4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1710bd,0x1da800,"format.005da800",{{2,"%d",Kind::signed32,nullptr}}},
    {0x171351,0x1da840,"format.005da840",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x1714b6,0x1da868,"format.005da868",{{2,"%d",Kind::signed32,nullptr}}},
    {0x171501,0x1da86c,"format.005da86c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x171cb1,0x1da8ec,"format.005da8ec",{{2,"%s",Kind::bound,nullptr}}},
    {0x171d25,0x18c680,"format.0058c680",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x171d38,0x1b3b20,"format.005b3b20",{{2,"%s",Kind::bound,nullptr}}},
    {0x171d88,0x1da920,"format.005da920",{{2,"%s",Kind::bound,nullptr}}},
    {0x171dfc,0x18c680,"format.0058c680",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x171e0f,0x1b3b20,"format.005b3b20",{{2,"%s",Kind::bound,nullptr}}},
    {0x171fb2,0x1da96c,"format.005da96c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x172042,0x1da97c,"format.005da97c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1721dc,0x1da9c4,"format.005da9c4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x172506,0x18c680,"format.0058c680",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x17257f,0x1da9f8,"format.005da9f8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1725fd,0x1daa08,"format.005daa08",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17267b,0x1daa14,"format.005daa14",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17273d,0x1daa4c,"format.005daa4c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1728a5,0x1daa74,"format.005daa74",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x172910,0x18c680,"format.0058c680",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x172928,0x1daa80,"format.005daa80",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x172955,0x1daa9c,"format.005daa9c",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::bound,nullptr}}},
    {0x17297b,0x18c670,"format.0058c670",{{2,"%s",Kind::bound,nullptr}}},
    {0x172b05,0x1daa74,"format.005daa74",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x172b70,0x18c680,"format.0058c680",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x172b88,0x1daa80,"format.005daa80",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x172bb5,0x1daa9c,"format.005daa9c",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr},{4,"%s",Kind::bound,nullptr}}},
    {0x172bdb,0x18c670,"format.0058c670",{{2,"%s",Kind::bound,nullptr}}},
    {0x172ca8,0x1da86c,"format.005da86c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x172f37,0x1a569c,"format.005a569c",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr},{6,"%.2f",Kind::real64,nullptr}}},
    {0x172f7f,0x1dab04,"format.005dab04",{{2,"%d",Kind::signed32,nullptr}}},
    {0x173078,0x1dab28,"format.005dab28",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%s",Kind::bound,nullptr}}},
    {0x17319d,0x1a915c,"format.005a915c",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x173fbd,0x1dabdc,"format.005dabdc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x174021,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x174076,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1740d2,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x174127,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17417c,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1741d4,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x174227,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17427a,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1746d1,0x1dac08,"format.005dac08",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x1747f0,0x1dac3c,"format.005dac3c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x174a3d,0x1daca4,"format.005daca4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x174aaf,0x1dacc4,"format.005dacc4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x174ae8,0x1dace4,"format.005dace4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x174bfe,0x1dacc4,"format.005dacc4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x174c34,0x1dace4,"format.005dace4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x174ca8,0x1dad08,"format.005dad08",{{2,"%d",Kind::signed32,nullptr}}},
    {0x174d97,0x1acf34,"format.005acf34",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x174dcc,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x174e25,0x1dad18,"format.005dad18",{{2,"%d",Kind::signed32,nullptr}}},
    {0x174ee0,0x1acf34,"format.005acf34",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x174f15,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x174f6e,0x1dad30,"format.005dad30",{{2,"%d",Kind::signed32,nullptr}}},
    {0x174fa2,0x1dad48,"format.005dad48",{{2,"%d",Kind::signed32,nullptr}}},
    {0x175060,0x1acf34,"format.005acf34",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x175095,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1750ee,0x1dad60,"format.005dad60",{{2,"%d",Kind::signed32,nullptr}}},
    {0x175421,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005dadc0"},{3,"%s",Kind::debug_generated_name,nullptr},{4,"%s",Kind::control,nullptr}}},
    {0x175461,0x1a9f38,"format.005a9f38",{{2,"%s",Kind::literal,"format.005dadc8"},{3,"%s",Kind::debug_generated_name,nullptr},{4,"%s",Kind::control,nullptr}}},
    {0x17627b,0x1dae74,"format.005dae74",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1762a9,0x1dae84,"format.005dae84",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1765ac,0x1daea8,"format.005daea8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17662c,0x1daebc,"format.005daebc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x176746,0x1daecc,"format.005daecc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17676d,0x1daedc,"format.005daedc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x176794,0x1daef4,"format.005daef4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1767bb,0x1daf0c,"format.005daf0c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17681e,0x1daf24,"format.005daf24",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%s",Kind::domain,"npc"}}},
    {0x17685a,0x1daf38,"format.005daf38",{{2,"%d",Kind::signed32,nullptr}}},
    {0x176a73,0x1daf7c,"format.005daf7c",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x176fe4,0x1daff4,"format.005daff4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1774d6,0x1db184,"format.005db184",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1776f2,0x1db1d0,"format.005db1d0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x1779af,0x1db220,"format.005db220",{{2,"%d",Kind::signed32,nullptr}}},
    {0x178095,0x1db2a8,"format.005db2a8",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x1780cc,0x1db2b4,"format.005db2b4",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x178103,0x1db2c4,"format.005db2c4",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x1787eb,0x1db344,"format.005db344",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x178dbd,0x1db3a8,"format.005db3a8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x178e88,0x1db3d8,"format.005db3d8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x179023,0x1db3f8,"format.005db3f8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x179066,0x1db404,"format.005db404",{{2,"%.2f",Kind::real64,nullptr}}},
    {0x1790dd,0x1db414,"format.005db414",{{2,"%d",Kind::signed32,nullptr}}},
    {0x179116,0x1db424,"format.005db424",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x179156,0x1db440,"format.005db440",{{2,"%.2f",Kind::real64,nullptr}}},
    {0x17919b,0x1db454,"format.005db454",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x1791e1,0x1db478,"format.005db478",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17920a,0x1db484,"format.005db484",{{2,"%d",Kind::signed32,nullptr}}},
    {0x179241,0x1db494,"format.005db494",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x17926a,0x1db4b8,"format.005db4b8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x179297,0x1db4c8,"format.005db4c8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1792bd,0x1db4b8,"format.005db4b8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1792e6,0x1db4dc,"format.005db4dc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17930f,0x1db4e8,"format.005db4e8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x179338,0x1db4e8,"format.005db4e8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x179361,0x1db4f4,"format.005db4f4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1793ea,0x1db504,"format.005db504",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"reputation"}}},
    {0x179415,0x1db514,"format.005db514",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"reputation"}}},
    {0x179440,0x1db524,"format.005db524",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"reputation"}}},
    {0x17946b,0x1db534,"format.005db534",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"reputation"}}},
    {0x1798fa,0x1db5d0,"format.005db5d0",{{2,"%d",Kind::signed32,nullptr}}},
    {0x179920,0x1db5e0,"format.005db5e0",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17994f,0x1db5ec,"format.005db5ec",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x179971,0x1db608,"format.005db608",{{2,"%ld",Kind::signed_long32,nullptr},{3,"%ld",Kind::signed_long32,nullptr}}},
    {0x179994,0x1db620,"format.005db620",{{2,"%ld",Kind::signed_long32,nullptr}}},
    {0x1799c3,0x1db630,"format.005db630",{{2,"%ld",Kind::signed_long32,nullptr},{3,"%ld",Kind::signed_long32,nullptr},{4,"%ld",Kind::signed_long32,nullptr},{5,"%ld",Kind::signed_long32,nullptr},{6,"%d",Kind::signed32,nullptr},{7,"%ld",Kind::signed_long32,nullptr},{8,"%ld",Kind::signed_long32,nullptr}}},
    {0x1799e6,0x1db694,"format.005db694",{{2,"%ld",Kind::signed_long32,nullptr}}},
    {0x179a0c,0x1db6a0,"format.005db6a0",{{2,"%ld",Kind::signed_long32,nullptr}}},
    {0x179a32,0x1db6b0,"format.005db6b0",{{2,"%ld",Kind::signed_long32,nullptr}}},
    {0x179a55,0x1db6bc,"format.005db6bc",{{2,"%ld",Kind::signed_long32,nullptr}}},
    {0x179a7b,0x1db6c8,"format.005db6c8",{{2,"%ld",Kind::signed_long32,nullptr}}},
    {0x179aa1,0x1db6d4,"format.005db6d4",{{2,"%ld",Kind::signed_long32,nullptr}}},
    {0x179ac7,0x1db6e0,"format.005db6e0",{{2,"%ld",Kind::signed_long32,nullptr}}},
    {0x179c9c,0x1db6fc,"format.005db6fc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x179ddd,0x1db714,"format.005db714",{{2,"%d",Kind::signed32,nullptr}}},
    {0x179e28,0x1db71c,"format.005db71c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x179ecd,0x1db728,"format.005db728",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17a3b4,0x1db808,"format.005db808",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x17a455,0x1db82c,"format.005db82c",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x17a542,0x1db82c,"format.005db82c",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::bound,nullptr}}},
    {0x17a662,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17ab4a,0x1db9dc,"format.005db9dc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17aba8,0x1db9e4,"format.005db9e4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr}}},
    {0x17ac2f,0x1dba30,"format.005dba30",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17acb7,0x1dba44,"format.005dba44",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17ace4,0x1dba64,"format.005dba64",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17ad14,0x1dba78,"format.005dba78",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17ad74,0x1dba94,"format.005dba94",{{2,"%.2f",Kind::real64,nullptr}}},
    {0x17ae77,0x1dbaa8,"format.005dbaa8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    // 57CE15 writes a decimal selector here; 57CDD2 clears the same field.
    {0x17aea8,0x1dbabc,"format.005dbabc",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::control,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x17aed7,0x1dbadc,"format.005dbadc",{{2,"%d",Kind::signed32,nullptr},{3,"%u",Kind::unsigned32,nullptr}}},
    {0x17af85,0x1dbaf8,"format.005dbaf8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr}}},
    {0x17afac,0x1dbb18,"format.005dbb18",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17b010,0x1dbb3c,"format.005dbb3c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17b055,0x1dbb48,"format.005dbb48",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17b0c9,0x1dbb60,"format.005dbb60",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17b2c0,0x1dbb9c,"format.005dbb9c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17b382,0x1903bc,"format.005903bc",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17b3c3,0x1dbbb8,"format.005dbbb8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17b3fa,0x1dbbc8,"format.005dbbc8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17b43a,0x1dbbd8,"format.005dbbd8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17b471,0x1dbbec,"format.005dbbec",{{2,"%s",Kind::bound,nullptr}}},
    {0x17b4a9,0x1dbc00,"format.005dbc00",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17b4db,0x1dc18c,"format.005dc18c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17b812,0x1dbc48,"format.005dbc48",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17b8d1,0x1dbc54,"format.005dbc54",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x17ba02,0x1dbc90,"format.005dbc90",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::bound,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    // 57BA77 passes the copied creature record's +30h proper-name field.
    {0x17babd,0x1dbca4,"format.005dbca4",{{2,"%s",Kind::bound,nullptr},{3,"%s",Kind::domain,"npc"},{4,"%d",Kind::signed32,nullptr},{5,"%s",Kind::control,nullptr}}},
    {0x17bae7,0x1dbcb4,"format.005dbcb4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17bb30,0x1dbcc0,"format.005dbcc0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr}}},
    {0x17bb82,0x1dbcf4,"format.005dbcf4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x17bbc0,0x1dbd18,"format.005dbd18",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x17bc1f,0x1dbd38,"format.005dbd38",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x17bc59,0x1dbd60,"format.005dbd60",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr}}},
    {0x17bc8e,0x1dbda4,"format.005dbda4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x17bcbb,0x1dbde0,"format.005dbde0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x17bd31,0x1dbe18,"format.005dbe18",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17bda1,0x1dbe30,"format.005dbe30",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x17bfa7,0x1dbe84,"format.005dbe84",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x17bfdc,0x1dbe94,"format.005dbe94",{{2,"%s",Kind::bound,nullptr}}},
    {0x17c003,0x1dbea4,"format.005dbea4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17c035,0x1dbeb4,"format.005dbeb4",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17c05b,0x1dbec0,"format.005dbec0",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17c0cf,0x1dbecc,"format.005dbecc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    // Both operands are descriptor+4Ch TILEGFX identifiers, not identity text.
    {0x17c130,0x1dbef8,"format.005dbef8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%s",Kind::control,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr},{7,"%d",Kind::signed32,nullptr},{8,"%d",Kind::signed32,nullptr},{9,"%d",Kind::signed32,nullptr},{10,"%d",Kind::signed32,nullptr}}},
    {0x17c156,0x1dbf3c,"format.005dbf3c",{{2,"%s",Kind::control,nullptr}}},
    {0x17c188,0x1dbf48,"format.005dbf48",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17c1be,0x1dbf54,"format.005dbf54",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x17c1e7,0x1dbf70,"format.005dbf70",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17c226,0x1dbf7c,"format.005dbf7c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x17c29d,0x1dbfa8,"format.005dbfa8",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr},{6,"%.6f",Kind::real64,nullptr},{8,"%.2f",Kind::real64,nullptr},{10,"%.2f",Kind::real64,nullptr}}},
    {0x17c2ce,0x1dbfec,"format.005dbfec",{{2,"%f",Kind::real64,nullptr}}},
    {0x17c2f4,0x1dbff8,"format.005dbff8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17c344,0x1dc004,"format.005dc004",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x17c395,0x1dc024,"format.005dc024",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x17c3d3,0x1dc044,"format.005dc044",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17c59c,0x1dc05c,"format.005dc05c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17c5cb,0x1dc070,"format.005dc070",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17c5f1,0x1dc088,"format.005dc088",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17c622,0x1dc09c,"format.005dc09c",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x17c666,0x1dc0b8,"format.005dc0b8",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x17c6ac,0x1dc0dc,"format.005dc0dc",{{2,"%s",Kind::domain,"material.field"},{3,"%s",Kind::bound,nullptr}}},
    {0x17c6ee,0x1dc0f8,"format.005dc0f8",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x17c745,0x1dc114,"format.005dc114",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr},{7,"%d",Kind::signed32,nullptr},{8,"%d",Kind::signed32,nullptr}}},
    {0x17cf55,0x1dc2a4,"format.005dc2a4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17cf75,0x1dc2a4,"format.005dc2a4",{{2,"%d",Kind::signed32,nullptr}}},
    {0x17da23,0x1dbb74,"format.005dbb74",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x182f4d,0x1dca2c,"format.005dca2c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x183036,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x18307a,0x1dca84,"format.005dca84",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x1830b0,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x183146,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1831ab,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x183222,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x183287,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1832b1,0x1dcb48,"format.005dcb48",{{2,"%d",Kind::signed32,nullptr}}},
    {0x1832e7,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x183317,0x1dcb60,"format.005dcb60",{{2,"%d",Kind::signed32,nullptr}}},
    {0x18334d,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x183389,0x1dcb78,"format.005dcb78",{{2,"%.2f",Kind::real64,nullptr}}},
    {0x1833bf,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1838a1,0x1dcba4,"format.005dcba4",{{2,"%.2f",Kind::real64,nullptr}}},
    {0x183ade,0x1dcbc0,"format.005dcbc0",{{2,"%s",Kind::bound,nullptr}}},
    {0x183b14,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x183b53,0x1dcbd8,"format.005dcbd8",{{2,"%d",Kind::signed32,nullptr}}},
    {0x183b89,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x183c71,0x1dcbec,"format.005dcbec",{{2,"%d",Kind::signed32,nullptr}}},
    {0x183c71,0x1dcc0c,"format.005dcc0c",{{2,"%d",Kind::signed32,nullptr}}},
    {0x183ca7,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x183ff5,0x1dcc2c,"format.005dcc2c",{{2,"%.2f",Kind::real64,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x184035,0x1dcc50,"format.005dcc50",{{2,"%.2f",Kind::real64,nullptr}}},
    {0x184074,0x1dcc60,"format.005dcc60",{{2,"%d",Kind::signed32,nullptr},{3,"%.2f",Kind::real64,nullptr}}},
    {0x1840aa,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x184104,0x1dcc88,"format.005dcc88",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x18413d,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    {0x1842db,0x1dcc94,"format.005dcc94",{{2,"%s",Kind::bound,nullptr}}},
    {0x18444a,0x1dcc98,"format.005dcc98",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x18447f,0x1aad8c,"format.005aad8c",{{2,"%s",Kind::bound,nullptr}}},
    // 4D4600 binds the selected BODYPART resource to its returned buffer.
    {0x1844bb,0x1dccb8,"format.005dccb8",{{2,"%s",Kind::bound,nullptr}}},
    {0x18454a,0x1dcce8,"format.005dcce8",{{2,"%s",Kind::domain,"frost-severity"},{3,"%s",Kind::bound,nullptr}}},
    // 52C110's three native friendly-fire diagnostic branches. Append so
    // the existing stable CALL IDs retain their original identities.
    {0x12c39a,0x1b0ac4,"format.005b0ac4",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x12c402,0x1b0ad8,"format.005b0ad8",{{2,"%s",Kind::bound,nullptr}}},
    {0x12c43c,0x1b0ae8,"format.005b0ae8",{{2,"%s",Kind::bound,nullptr}}},
    // 446020 completes this same native deconstruction branch after its
    // terrain-name copy; append to retain all existing formatter Hook IDs.
    {0x46564,0x197088,"format.00597088",{{2,"%s",Kind::domain,"terrain"}}},
    // 462780's native debug branch prints the selected material's full name.
    {0x628b3,0x199348,"format.00599348",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::bound,nullptr}}},
    // 51E24F consumes 451770's actual item; 51FCF1 consumes one of the
    // three strings selected in 51F970 for the collected branches.
    {0x11e24f,0x1adf00,"format.005adf00",{{2,"%s",Kind::bound,nullptr}}},
    {0x11fcf1,0x1ae398,"format.005ae398",{{2,"%s",Kind::domain,"natural.yield"}}},
    // 42CE50 copies each item's record to 5915258 before formatting the
    // +9 descriptor; the existing debug wrapper consumes this buffer.
    {0x2d30c,0x1923fc,"format.005923fc",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x2d3fc,0x1923fc,"format.005923fc",{{2,"%s",Kind::descriptor,nullptr}}},
    // 51E2CE receives two copied, lowercased 563190 activity labels.
    {0x11e2ce,0x1ade5c,"format.005ade5c",{{2,"%s",Kind::domain,"activity"},{3,"%s",Kind::domain,"activity"}}},
    // 51ABDD and 51E587 consume the actual bound action and completion time.
    {0x11abdd,0x1ad6a8,"format.005ad6a8",{{2,"%s",Kind::bound,nullptr}}},
    {0x11e587,0x1966f0,"format.005966f0",{{2,"%s",Kind::bound,nullptr}}},
    // 51BD01 uses the single native climbing restriction literal.
    {0x11bd01,0x1d8270,"format.005d8270",{{2,"%s",Kind::domain,"action"}}},
    // 432876 copies the actual lowercased fish item name; 4328B9 expands
    // the selected visible splash resource with that native local value.
    {0x32876,0x18c670,"format.0058c670",{{2,"%s",Kind::bound,nullptr}}},
    {0x328b9,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    // The two NPC speech helpers format their selected resource with the
    // exact utterance passed by the native caller.
    {0x25780,0x0,nullptr,{{2,"%s",Kind::speech,nullptr}}},
    {0x25910,0x0,nullptr,{{2,"%s",Kind::speech,nullptr}}},
    // Debug inputs assembled before the native ? %s / 5010C0 wrappers.
    {0x13bcf,0x1909f0,"format.005909f0",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"npc"}}},
    {0x2341c,0x191ac8,"format.00591ac8",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"npc"},{4,"%d",Kind::signed32,nullptr},{5,"%s",Kind::domain,"npc"},{6,"%d",Kind::signed32,nullptr}}},
    {0x2370c,0x191ac8,"format.00591ac8",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"npc"},{4,"%d",Kind::signed32,nullptr},{5,"%s",Kind::domain,"npc"},{6,"%d",Kind::signed32,nullptr}}},
    {0x23643,0x191af8,"format.00591af8",{{2,"%s",Kind::domain,"npc"}}},
    {0x239d6,0x191b34,"format.00591b34",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"npc"},{4,"%s",Kind::domain,"npc"}}},
    {0x23ac5,0x191b64,"format.00591b64",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"npc"},{4,"%s",Kind::domain,"npc"}}},
    {0x23e37,0x191b8c,"format.00591b8c",{{2,"%s",Kind::domain,"npc"},{3,"%d",Kind::signed32,nullptr}}},
    {0x24001,0x191bb8,"format.00591bb8",{{2,"%s",Kind::domain,"npc"},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x24439,0x191bf0,"format.00591bf0",{{2,"%s",Kind::domain,"npc"},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%s",Kind::descriptor,nullptr}}},
    {0x25c55,0x191d04,"format.00591d04",{{2,"%d",Kind::signed32,nullptr}}},
    // Additional wrapped item, plant and skill diagnostics, with arguments
    // recovered from the source record or the actual native value builder.
    {0x329f7,0x1931e8,"format.005931e8",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x3add5,0x194394,"format.00594394",{{2,"%s",Kind::descriptor,nullptr},{3,"%s",Kind::domain,"item"}}},
    {0x5795f,0x195da8,"format.00595da8",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::descriptor,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x5a4ab,0x1962e8,"format.005962e8",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%.2f",Kind::real64,nullptr}}},
    {0x681fe,0x19a8ec,"format.0059a8ec",{{2,"%s",Kind::bound,nullptr}}},
    {0x68512,0x19a8fc,"format.0059a8fc",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x6b291,0x19acbc,"format.0059acbc",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%s",Kind::bound,nullptr}}},
    {0x122bd1,0x1af008,"format.005af008",{{2,"%s",Kind::domain,"skill"},{3,"%d",Kind::signed32,nullptr}}},
    {0x122c6b,0x1af028,"format.005af028",{{2,"%s",Kind::domain,"skill"},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr},{6,"%d",Kind::signed32,nullptr}}},
    {0x12af59,0x1b0864,"format.005b0864",{{2,"%s",Kind::descriptor,nullptr},{3,"%.2f",Kind::real64,nullptr},{5,"%.2f",Kind::real64,nullptr},{7,"%.2f",Kind::real64,nullptr}}},
    {0x12b358,0x1b08d4,"format.005b08d4",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x12b401,0x1b08e4,"format.005b08e4",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x12b57b,0x1b0908,"format.005b0908",{{2,"%s",Kind::domain,"skill"},{3,"%d",Kind::signed32,nullptr}}},
    // Native social/stock diagnostics use the selected creature or item.
    {0x818d0,0x19bef0,"format.0059bef0",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%s",Kind::control,nullptr}}},
    {0x823b1,0x19c0ec,"format.0059c0ec",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"quest.debug.role"},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x82554,0x19c254,"format.0059c254",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"npc"}}},
    {0x86e98,0x19ca40,"format.0059ca40",{{2,"%s",Kind::bound,nullptr}}},
    {0x8737c,0x19ca88,"format.0059ca88",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::descriptor,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x87c11,0x19caa0,"format.0059caa0",{{2,"%s",Kind::descriptor,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0xaaa3c,0x1a0058,"format.005a0058",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"npc"}}},
    {0xaf533,0x1a06c0,"format.005a06c0",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0xaf732,0x1a06dc,"format.005a06dc",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr},{5,"%d",Kind::signed32,nullptr}}},
    {0x12aa4b,0x1b0778,"format.005b0778",{{2,"%d",Kind::signed32,nullptr}}},
    {0x27d83,0x191f18,"format.00591f18",{{2,"%s",Kind::domain,"npc"}}},
    {0x2a954,0x191f18,"format.00591f18",{{2,"%s",Kind::domain,"npc"}}},
    {0x32c38,0x193224,"format.00593224",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x54a89,0x195a40,"format.00595a40",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x54b1f,0x195a7c,"format.00595a7c",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    {0x54da5,0x195a98,"format.00595a98",{{2,"%s",Kind::domain,"npc"}}},
    {0x5a8ad,0x196388,"format.00596388",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x5aaa5,0x196388,"format.00596388",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x87307,0x19ca64,"format.0059ca64",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::descriptor,nullptr},{4,"%d",Kind::signed32,nullptr}}},
    {0x8ab62,0x19d0a4,"format.0059d0a4",{{2,"%s",Kind::bound,nullptr}}},
    {0xad3f0,0x1a02fc,"format.005a02fc",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"npc"},{4,"%d",Kind::signed32,nullptr},{5,"%s",Kind::domain,"npc"}}},
    {0xdbb85,0x1a5e2c,"format.005a5e2c",{{2,"%d",Kind::signed32,nullptr},{3,"%s",Kind::domain,"npc"},{4,"%d",Kind::signed32,nullptr}}},
    {0x127b2b,0x1b0438,"format.005b0438",{{2,"%s",Kind::control,nullptr},{3,"%d",Kind::signed32,nullptr}}},
#include "windows_message_formats_additional_numeric.inc"
    // 56738F constructs the actual light-item requirement title consumed by
    // 56740C -> 46B760 and its diagnostic message.
    {0x16738f,0x1d9690,"format.005d9690",{{2,"%s",Kind::descriptor,nullptr}}},
    {0x384a2,0x193e24,"format.00593e24",{{2,"%s",Kind::bound,nullptr},{3,"%d",Kind::signed32,nullptr}}},
    // 4B0C4D/4B0D3C format the selected PICK_UP resource with the actual
    // 452640 item before passing the local buffer to 4FDCB0.
    {0xb0c4d,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    {0xb0d3c,0x0,nullptr,{{2,"%s",Kind::bound,nullptr}}},
    // 4FE946 builds the original history-viewer debug coordinates before
    // 4FE957 appends the resulting text to the current native paragraph.
    {0xfe946,0x1aac20,"format.005aac20",{{2,"%d",Kind::signed32,nullptr},{3,"%d",Kind::signed32,nullptr}}},
};

// This is only the synchronous before/after state of one native sprintf call.
// The callee does not enter an input wait. It carries no UI/layout state.
struct Pending {
    u64 token;
    u32 destination;
    Status source_status;
    MessageText source;
};
std::vector<Pending> pending;
void save(std::vector<unsigned char>& output) {
    message_state_write(output,static_cast<u32>(pending.size()));
    for(const auto& call:pending) {
        message_state_write(output,call.token);message_state_write(output,call.destination);
        message_state_write(output,call.source_status);
        native_message_source::write(output,call.source);
    }
}
void restore(const unsigned char*& input) {
    u32 count;message_state_read(input,count);pending.clear();
    for(u32 index=0;index<count;++index) {
        u64 token;u32 destination;Status status;
        message_state_read(input,token);message_state_read(input,destination);message_state_read(input,status);
        pending.push_back({token,destination,status,native_message_source::read(input)});
    }
}

u32 argument_words(const Entry& entry) {
    u32 count=2;
    for(const auto& parameter:entry.parameters)
        count=parameter.word+(parameter.kind==Kind::real64 ? 2u : 1u);
    return count;
}

void append_hooks(std::vector<HookSpec>& hooks) {
    for(std::size_t first=0;first<std::size(entries);) {
        std::size_t last=first+1;
        u32 count=argument_words(entries[first]);
        while(last<std::size(entries) && entries[last].site==entries[first].site) {
            count=std::max(count,argument_words(entries[last]));
            ++last;
        }
        // 4AECB0 uses these two formatted values both for diagnostics and
        // its following native description; the value builder owns them.
        if(windows_build::is_3891() &&
           (entries[first].site==0xaf533 || entries[first].site==0xaf732)) {
            first=last;continue;
        }
        if(!windows_build::is_3891() &&
           (entries[first].site==0xb0c4d || entries[first].site==0xb0d3c || entries[first].site==0xfe946)) {
            first=last;continue;
        }
        hooks.push_back(native_name_input::native_call(first_hook+static_cast<u32>(first),
            entries[first].site,0x10d0,count));
        first=last;
    }
}

MessageText parameter_source(const NativeEvent& event,const Parameter& parameter,Status& status) {
    using native_message_source::Scalar;
    using native_message_source::scalar;
    const auto word=event.arguments[parameter.word];
    switch(parameter.kind) {
    case Kind::signed32:
        return scalar(Scalar::signed32,word,parameter.conversion);
    case Kind::signed_long32:
        return scalar(Scalar::signed_long32,word,parameter.conversion);
    case Kind::unsigned32:
        return scalar(Scalar::unsigned32,word,parameter.conversion);
    case Kind::character:
        return scalar(Scalar::character,word,parameter.conversion);
    case Kind::real64: {
        u64 bits;
        std::memcpy(&bits,event.arguments+parameter.word,sizeof(bits));
        return scalar(Scalar::real64,bits,parameter.conversion);
    }
    case Kind::domain:
        return message_source_value(parameter.tag,ptr<char>(word));
    case Kind::descriptor: {
        // These operands are the actual native descriptor +9 field, including
        // CRT _strlwr, whose return is the same field address. Scratch strings
        // returned by 4D4020 use the separately bound producer instead.
        MessageText source;
        status=message_crafted_item_source(ptr<unsigned char>(word)-9,ptr<char>(word),source);
        return source;
    }
    case Kind::bound:
    case Kind::optional_bound:
        return message_source_bound(ptr<char>(word));
    case Kind::control:
        // Only individually proven native control data or identifiers use this.
        return message_source_identity(ptr<char>(word));
    case Kind::debug_generated_name:
        return windows_build::is_3891() ? message_source_bound(ptr<char>(word)) :
            message_source_identity(ptr<char>(word));
    case Kind::literal:
        return message_source_template(parameter.tag,ptr<char>(word));
    case Kind::speech: {
        return windows_npc_speech::source(ptr<char>(word));
    }
    }
    return {};
}

MessageText construct(const NativeEvent& event,const Entry& entry,Status& status) {
    if(windows_build::is_3891() && entry.site==0xf6f53) {
        // 4F6F40 is a native three-part wrapper. Its three known callers
        // supply different complete messages and different operand origins.
        const auto caller=*ptr<const u32>(event.frame->ebp+4)-static_cast<u32>(host->image_base);
        if(caller==0x2dbc) {
            return native_message_source::format(
                message_source_lookup("message.wrapper","#Gathering %s..."),
                {message_source_bound(ptr<char>(event.arguments[3]))},{"%s"});
        }
        if(caller==0xa0139) {
            const auto* name=ptr<char>(event.arguments[3]);
            MessageText item;
            status=message_crafted_item_source(reinterpret_cast<const unsigned char*>(name)-9,name,item);
            if(status==Status::unavailable) {
                status=Status::ok;
                return native_message_source::concat({message_source_identity(ptr<char>(event.arguments[2])),
                    message_source_identity(name),message_source_identity(ptr<char>(event.arguments[4]))});
            }
            if(status!=Status::ok) return {};
            return native_message_source::format(message_source_lookup("message.wrapper",
                "!To shove your %s ahead you must have sesta or paddle wielded!"),
                {std::move(item)},{"%s"});
        }
        if(caller==0x17a57a) {
            return native_message_source::concat({message_source_identity(ptr<char>(event.arguments[2])),
                message_source_bound(ptr<char>(event.arguments[3])),
                message_source_identity(ptr<char>(event.arguments[4]))});
        }
    }
    auto pattern=entry.format ?
        message_source_template(entry.key,ptr<char>(event.arguments[1])) :
        message_source_bound(ptr<char>(event.arguments[1]));
    if(entry.site==0x37140 || entry.site==0x6d63b) {
        // The actual format is either record+9's authored [name:...] value,
        // "%s " plus the native lowercase recipe, or "%s beverage".
        // The exact installed grammar inventory preserves all three classes.
        pattern=message_source_lookup("crafted-name-format",ptr<char>(event.arguments[1]));
    }
    std::vector<MessageText> values;
    std::vector<std::string> conversions;
    for(const auto& parameter:entry.parameters) {
        // 44152D receives either a one-operand resource template copied into
        // record+184, or the complete message already formatted by520DAD /
        // 521C9B. Native printf ignores its extra argument in the latter case.
        if(parameter.kind==Kind::optional_bound && pattern.original.find("%s")==std::string::npos) continue;
        values.push_back(parameter_source(event,parameter,status));
        if(status!=Status::ok) return {};
        conversions.emplace_back(parameter.conversion);
    }
    auto source=native_message_source::format(std::move(pattern),std::move(values),std::move(conversions));
    if(entry.site==0x18454a) {
        // 58454A supplies severity first and the selected BODYPART second.
        // The Chinese format names the body part first; keep both actual
        // native operands while projecting them in that explicit order.
        std::swap(source.children[1],source.children[2]);
        source.syntax={"{1}","{0}"};
    }
    return source;
}

Status dispatch(const NativeEvent& event,DispatchResult&,bool& handled) {
    handled=event.id>=first_hook && event.id<first_hook+std::size(entries);
    if(!handled) return Status::ok;
    if(event.phase==NativePhase::before) {
        auto first=entries+(event.id-first_hook);
        auto last=first+1;
        while(last!=std::end(entries) && last->site==first->site) ++last;
        // Every alternative here is a recovered branch of this same call.
        const auto entry=std::find_if(first,last,[&event](const Entry& candidate) {
            return candidate.format==0 || event.arguments[1]==address(at<char>(candidate.format));
        });
        Status status=Status::ok;
        auto source=construct(event,*entry,status);
        pending.push_back({event.token,event.arguments[0],status,std::move(source)});
        return status;
    }
    auto current=std::move(pending.back());
    pending.pop_back();
    if(current.source_status==Status::ok)
        message_bind_source(ptr<char>(current.destination),std::move(current.source));
    else if(current.source_status==Status::unavailable) {
        const auto* original=ptr<char>(current.destination);
        message_bind_source(original,native_message_source::unavailable(message_source_utf8(original)));
    }
    return current.source_status;
}
}


























