// FE2B0 consumes the original msglog.txt body, after F6510 has expanded
// resources, changed sentence case and removed control markers. These rules
// describe complete native expressions; no actor lookup or UI state is kept.
namespace windows_combat_declarations {
bool lexical(const std::string&,char,native_message_source::Text&);
bool word(const std::string&,char,native_message_source::Text&);
}
namespace windows_message_history {
using namespace windows_conversation_sources;
enum class ParseDomain { history,conversation,item };
struct ParseResult { bool matched;Text text; };
using ParseKey=std::pair<ParseDomain,std::pair<char,std::string>>;
using ParseMemo=std::map<ParseKey,ParseResult>;
struct ParseSession;
thread_local ParseSession* current_parse{};
// A completed (domain, kind, original input) has the same semantic result
// throughout one synchronous recorded-text parse. In particular, each of the
// four native "{0} {1}" item productions must share its operand results.
// This memo owns no translated output, UI identity, position or cache pixels,
// and its root releases every entry before the native text call returns.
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
const Form history_forms[]{
#include "windows_message_history_tool_forms.inc"
#include "windows_message_history_resource_forms.inc"
#include "windows_message_history_eating_forms.inc"
#include "windows_message_history_diagnostic_forms.inc"
#include "windows_message_history_numeric_diagnostics.inc"
#include "windows_message_history_creature_prototype_forms.inc"
#include "windows_message_history_village_encounter_forms.inc"
    // 425720/4258B0 insert the actual utterance into the selected resource.
    {"{0} says: \"{1}\"","c#",'h',"01","message.history.speech.form"},
    {"{0} shouts: \"{1}\"","c#",'h',"01","message.history.speech.form"},
    {"You hear someone uttering: \"{0}\"","#",'h',"0","message.history.speech.form"},
    {"You hear someone shouting: \"{0}\"","#",'h',"0","message.history.speech.form"},
    {"I need some equipment to {0}.","A",'#',"0","message.history.form"},
    // 577C2C..577C55 print selected chat resources directly in the native
    // diagnostic dispatcher, without the NPC speech wrapper.
    {"And just what did you {0} think of offering?",";",'h',"0","conversation.form.t.t"},
    {"So let's barter! What have you got to offer, {0}?","]",'h',"0","conversation.form.t.p"},
    {"My pleasure to start trading with {0}.","*",'h',"0","conversation.form.t.t"},
    {"I'm pleasantly surprised. Maybe you are not {0} after all.","*",'h',"0","conversation.form.t.t"},
    {"Thank you, {0}. That was generous.","]",'h',"0","conversation.form.t.p"},
    {"Many thanks, {0}! You are not only {1}, but generous too.","]*",'h',"01","conversation.form.t.pt"},
    {"You {0} need to pay your debt right now!",";",'h',"0","conversation.form.t.t"},
    {"a {0}",";",'*',"0","conversation.lexical.article"},
    {"an {0}",";",'*',"0","conversation.lexical.article"},
    // Standalone 49B040/49C300 diagnostic results after F6510 casing.
    {"Near {0}","?",'h',"0","message.history.geography"},
    {"Border location of {0}{1} area right next to {2} in the {3}","?{{?",'h',"0132","message.history.geography"},
    // 561480's missing-key and empty-selection texts contain the actual
    // resource identifier; 48B480 prints the entered search and found name.
    {"I haven't been taught to talk about {0}.","n",'h',"0","conversation.form.t.n"},
    {"I can't talk about {0}.","n",'h',"0","conversation.form.t.n"},
    {"Looking for {0}","n",'h',"0","message.history.proper-input"},
    {"Name: {0}","n",'h',"0","message.history.proper-input"},
    {"ERROR: {0} is missing!","n",'h',"0","message.history.proper-input"},
    // 57BABD prints the 4AE3F0 result and the record's +8 description,
    // followed by the integer and the +30 name. With an empty name and
    // identical recorded descriptions, both operands are the same known
    // NPC word; the repeated placeholder retains that native structure.
    {"{0} {0} ({1}) ()","!V",'h',"001","message.history.diagnostic"},
#include "windows_message_history_combat_fragments.inc"
    // 526F70 assembles native attack, trajectory, conjunction and defense
    // fragments before the complete narrative reaches 4FDCB0.
    {"{0}.","6",'h',"0","message.history.combat.join"},
    {"{0}.","7",'h',"0","message.history.combat.join"},
    {"{0} {1} {2}.","697",'h',"012","message.history.combat.join"},
    {"{0} {1}.","67",'h',"01","message.history.combat.join"},
    {"{0} {1} {2}","698",'h',"012","message.history.combat.join"},
    {"{0} {1}","68",'h',"01","message.history.combat.join"},
    {"{0} {1} {2}","798",'h',"012","message.history.combat.join"},
    {"{0} {1}","78",'h',"01","message.history.combat.join"},
    {"{0}. {1} {2} {3}","6798",'h',"0123","message.history.combat.join"},
    {"{0}. {1} {2}","678",'h',"012","message.history.combat.join"},
    // 4030D0 appends the original marked withering resource after the
    // ripening/flowering sentence; only the first color marker is removed.
    {"It will be fully ripe after {0}. ","+",'h',"0","message.history.form"},
    {"It will be flowering after {0}. ","+",'h',"0","message.history.form"},
    {"It's withering and will die in {0}.","+",'h',"0","message.history.form"},
    {"It will be fully ripe after {0}. :It's withering and will die in {1}.","++",'h',"01","message.history.form"},
    {"It will be flowering after {0}. :It's withering and will die in {1}.","++",'h',"01","message.history.form"},
    {"It's too early for planting {0}. Try again after {1}.","i+",'h',"01","message.history.form"},
    {"What do you want to call {0}?","c",'h',"0","message.history.form"},
    {" Light a {0}","i",'h',"0","message.history.form"},
    // 56C9A6/56CA35 prepend the selected weapon slot to the actual
    // descriptor name; F6510 removes the leading color marker.
    {"1st weapon: {0}","i",'h',"0","message.history.form"},
    {"2nd weapon: {0}","i",'h',"0","message.history.form"},
    {" {0} - {1} PORTIONS","$q",'h',"01","message.history.form"},
    {"ANIMAL COMMANDS: {0}: {1}","cm",'h',"01","message.history.form"},
    {"ANIMAL GROUP COMMANDS: {0}","m",'h',"0","message.history.form"},
    {"{0} {1}.","cs",'h',"01","message.history.form"},
    // urw_sounds.txt expands the selected creature, sound and direction;
    // F6510 removes the original {sound} prefix before the history write.
    {"{0} {1} at {2}.","csc",'h',"021","message.history.form"},
    {"You hear a {0} from the {1}.","^d",'h',"10","message.history.form"},
    {"{0} {1} in hunger.","cs",'h',"01","message.history.form"},
    {"{0} {1} in disagreement.","cs",'h',"01","message.history.form"},
    {"{0} {1} in agreement.","cs",'h',"01","message.history.form"},
    {"You hear a creature {0} in hunger in the {1}.","@d",'h',"10","message.history.form"},
    {"You hear a creature {0} in disagreement in the {1}.","@d",'h',"10","message.history.form"},
    {"You hear a creature {0} in agreement in the {1}.","@d",'h',"10","message.history.form"},
    // The same original sound selectors also feed alarm, injury and bird calls.
    {"{0} {1} in alarm.","cs",'h',"01","message.history.form"},
    {"You hear a creature {0} in alarm in the {1}.","@d",'h',"10","message.history.form"},
    {"{0} {1} in pain.","cs",'h',"01","message.history.form"},
    {"You hear a {0} of pain from the {1}.","^d",'h',"10","message.history.form"},
    {"{0} only {1} miserably and refuses to obey.","cs",'h',"01","message.history.form"},
    {"You hear a creature {0} miserably in the {1}.","@d",'h',"10","message.history.form"},
    {"You hear {0} {1} in the {2}.","c@d",'h',"021","message.history.form"},
    {"You hear {0} {1} nearby in the {2}.","c@d",'h',"021","message.history.form"},
    // 435CB0/435FF6 select sip, gulp or drink based on the consumed item.
    {"You take a sip of {0}.","i",'h',"0","message.history.form"},
    {"You gulp that {0}.","i",'h',"0","message.history.form"},
    {"You drink some {0}.","i",'h',"0","message.history.form"},
    {"{0} eats {1}.","ci",'h',"01","message.history.form"},
    // Native movement/sound resources at 41CF72..41DDA0 and 532B58.
    {"{0} flees.","c",'h',"0","message.history.form"},
    {"{0} climbs up into a tree.","c",'h',"0","message.history.form"},
    {"{0} lands down.","c",'h',"0","message.history.form"},
    {"{0} flies up into the air.","c",'h',"0","message.history.form"},
    {"{0} dives under the water.","c",'h',"0","message.history.form"},
    {"You hear something running away in the {0}.","d",'h',"0","message.history.form"},
    {"You hear branches rustling in the {0}.","d",'h',"0","message.history.form"},
    {"You hear rustle of wings from the {0}.","d",'h',"0","message.history.form"},
    {"You hear a splash from the {0}.","d",'h',"0","message.history.form"},
    {"You notice a {0} splashing in the water.","i",'h',"0","message.history.form"},
    {"{0} sets a shingle burning.","c",'h',"0","message.history.form"},
    // 44F04C selects the worn haft/item resource for the actual owner.
    {"Worn haft of your {0} breaks!","i",'h',"0","message.history.form"},
    {"Haft of the {0}'s {1} breaks!","ci",'h',"01","message.history.form"},
    {"Worn out {0} of {1} breaks apart!","ic",'h',"10","message.history.form"},
    {"Your worn out {0} breaks apart!","i",'h',"0","message.history.form"},
    {"There is {0} here and you take a closer look at this area.","g",'h',"0","message.history.form"},
    {"There is {0} here and you encounter something.","g",'h',"0","message.history.form"},
    {"There is {0} here and ","g",'h',"0","message.history.form"},
    {"You don't have anything to {0}.","A",'h',"0","message.history.form"},
    // 4D6C95 records the selected fall distance and 4D4600 BODYPART.
    {"You fall {0} meters and get your {1} knocked on the way down!","qB",'h',"01","message.history.form"},
    // 406D49 obtains the affected 4D4600 body part before 406D5B.
    {"Your {0} gets hurt!","B",'h',"0","message.history.form"},
    // PET_PHRASE's four native selectors expand npc_desc before F6510.
    {"\"Eat now, {0}.\"","c",'h',"0","message.history.form"},
    {"\"Attack, {0}, attack!\"","c",'h',"0","message.history.form"},
    {"\"Stay there, {0}.\"","c",'h',"0","message.history.form"},
    {"\"Come {0} come!\"","c",'h',"0","message.history.form"},
    // 410106 reports the actual unresolved native skill identifier.
    {"Bug! Couldn't resolve {0}-skill. Report!","n",'h',"0","message.history.form"},
    // 4DCCB9 copies the selected physical requirement and arm/hand result.
    {"{0} needed, but only your {1} is in usable condition.","PB",'h',"01","message.history.form"},
    {"{0} needed.","P",'h',"0","message.history.form"},
    // 4BFF55 counts retained objects; 50801C records the omitted item count.
    {"{0} objects kept.","q",'h',"0","message.history.form"},
    {"...and {0} more.","q",'h',"0","message.history.form"},
    {"...And {0} more.","q",'h',"0","message.history.form"},
    // Direct F6510 messages with 4076C0/407730/494BC0 terrain operands.
    {"That's not possible because the ground is {0}!","g",'h',"0","message.history.form"},
    {"Placing {0} there is either too far or incorrectly aligned from the framework center!","g",'h',"0","message.history.form"},
    {"You successfully deconstructed the {0}.","g",'h',"0","message.history.form"},
    {"It is not possible to peel bark from a {0} at this time of the year.","g",'h',"0","message.history.form"},
    {"That's only a {0} and doesn't provide proper bark.","g",'h',"0","message.history.form"},
    {"That's only a {0} and doesn't provide proper branches.","g",'h',"0","message.history.form"},
    {"You kick the {0} behind you with your heel.","g",'h',"0","message.history.form"},
    {"You kick the {0}. Ouch!","g",'h',"0","message.history.form"},
    // These operands are the native creature record's name/class field.
    {"You reckon the {0} is somewhere up ahead, just out of sight. Move forward carefully to catch up with it.","c",'h',"0","message.history.form"},
    {"{0} seems to notice your hideout!","c",'h',"0","message.history.form"},
    {"You start to cut the {0} carcass...","c",'h',"0","message.history.form"},
    {"You can't reach to hit the {0}! It's high above your head.","c",'h',"0","message.history.form"},
    // 4DCD6C consumes the action string; 51F0C9 consumes a 563190 activity.
    {"It will be slow and difficult to {0} now.","A",'h',"0","message.history.form"},
    {"Tanning process now requires you to {0}.","O",'h',"0","message.history.form"},
    // 4AD4F0 provides the original creature name; 51CCC7 also supplies a count.
    {"You got {0} edible cuts of {1} meat.","qc",'h',"10","message.history.form"},
    {"You see {0} is bleeding.","c",'h',"0","message.history.form"},
    // 51CD7F names the harvested fat using the original creature name.
    {"You got {0} fat.","c",'h',"0","message.history.form"},
    // Native POUR_OK, DIY_CONTINUE and BIY_CONTINUE resource formats.
    {"You fill {0} with {1}.","ii",'h',"10","message.history.form"},
    {"You continue working on the {0} {1}.","xi",'h',"01","message.history.form"},
    {"You continue working on the {0}.","W",'h',"0","message.history.form"},
    // 42FAFE/42FEF0 join the actual 452640 fishing results via 5627A0.
    {"You caught {0}!","y",'h',"0","message.history.form"},
    {"{0}, {1}","yy",'y',"01","message.history.form"},
    {"{0} and {1}","yy",'y',"01","message.history.form"},
    {"{0}","i",'y',"0","message.history.form"},
    // 4D8B70 selects one treatment and one of six wound outcome resources.
    {"You are about to treat {0}...","I",'h',"0","message.history.form"},
    {"You try to {0} to the best of your ability.","t",'h',"0","message.history.form"},
    {"After treating the {0} you consider it {1}.","Io",'h',"01","message.history.form"},
    // 4DC790 selects these physical restrictions without changing the action.
    {"To {0}, first you need to get on your feet.","A",'h',"0","message.history.form"},
    {"With {0}, you are in no condition to {1}!","lA",'h',"01","message.history.form"},
    {"{0} and {1}","ll",'l',"01","message.history.form"},
    // 455060 supplies the selected inventory verb and full item to the
    // invalid, worn and in-use resource branches at 456B8E..456BE6.
    {"You cannot {0} {1}!","Ai",'h',"01","message.history.form"},
    {"You cannot {0} {1} while it is being worn.","Ai",'h',"10","message.history.form"},
    {"You cannot {0} {1} while it is in use.","Ai",'h',"10","message.history.form"},
    // 440B20 constructs the item and any quality/count groups before
    // the selected cooking/crafting completion resource is expanded.
    {"Ok, you finished preparing {0}.","u",'h',"0","message.history.form"},
    {"Ok, you leave {0} to cook and prepare.","u",'h',"0","message.history.form"},
    {"Ok, you made {0} here.","u",'h',"0","message.history.form"},
    {"Ok, you obtained {0}.","u",'h',"0","message.history.form"},
    {"Ok, you set and leave {0} here to prepare.","u",'h',"0","message.history.form"},
    // 51E9AF/51F83B pass these selected hideworking formats to 441060;
    // the substitution is the same quality/count list produced by 440B20.
    {"You obtained {0} which can be now processed further, or cured for preservation.","u",'h',"0","message.history.form"},
    {"You finish the tanning process and obtained {0}.","u",'h',"0","message.history.form"},
    {"{0}, {1}","uu",'u',"01","message.history.form"},
    {"{0}","i",'u',"0","message.history.form"},
    // 41BEE0/44CB93 use the original item and 4199B0 completion time.
    {"The {0} will be ready {1}. You may not pick it up yet.","iT",'h',"01","message.history.form"},
    // 468740 may join multiple selected 452640 names before these resources.
    {"{0} nearby will be used.","y",'h',"0","message.history.form"},
    {"{0} in your inventory will be used.","y",'h',"0","message.history.form"},
    // 4A2473 supplies a native terrain name and its indefinite article.
    {"There's {0} blocking your way!","g",'h',"0","message.history.form"},
    {"a {0}","g",'g',"0","message.history.form"},
    {"an {0}","g",'g',"0","message.history.form"},
    // 52DC85..52DE72 select the item's original FUMBLE_DO branch.
    {"The {0} slips from your grasp.","i",'h',"0","message.history.form"},
    {"The {0} slips from {1}'s grasp.","ic",'h',"01","message.history.form"},
    {"You hear something dropping down in the {0}.","d",'h',"0","message.history.form"},
    // 521C9B/520DAD preserve the selected item in the delayed task message.
    {"You leave the {0} to soak in the water, after which they are properly retted.","i",'h',"0","message.history.form"},
    {"The {0} are now set in loose bundles to dry out fully, after which you can proceed to extract the fibre.","i",'h',"0","message.history.form"},
    {"The {0} are now left to dry, after which you can proceed to separate the sinew fibre.","i",'h',"0","message.history.form"},
    // 489B77..489C68 retain the selected actor in task interruption messages.
    {"Meanwhile, {0} turns hostile on you...","c",'h',"0","message.history.form"},
    {"Meanwhile, an aggressive {0} approaches...","c",'h',"0","message.history.form"},
    {"Meanwhile, an aggressive {0} enters your view...","c",'h',"0","message.history.form"},
    {"Meanwhile, {0} enters your view...","c",'h',"0","message.history.form"},
    {"You drop the {0}.","i",'h',"0","message.history.form"},
    {"{0} drops {1}.","ci",'h',"01","message.history.form"},
    {"{0} picks up {1}.","ci",'h',"01","message.history.form"},
    {"You finish eating {0}.","i",'h',"0","message.history.form"},
    {"You finish eating some of that {0}.","i",'h',"0","message.history.form"},
    {"Ok, {0} will be poured in there.","i",'h',"0","message.history.form"},
    {"It's impossible for you to repair {0}.","i",'h',"0","message.history.form"},
    {"{0} doesn't work as {1}!","ir",'h',"01","message.history.form"},
    // 51E23C supplies 451770's original selected item.
    {"The {0} needs no de-hairing.","i",'h',"0","message.history.form"},
    // Trap names are the 405340 result with the selected native article.
    {"You walk into {0}!","R",'h',"0","message.history.form"},
    {"{0} enters {1}.","cR",'h',"01","message.history.form"},
    {"You hear a trap being triggered in the {0}.","d",'h',"0","message.history.form"},
    {"You manage to free yourself from {0}.","R",'h',"0","message.history.form"},
    {"{0} manages to get free from {1}.","cR",'h',"01","message.history.form"},
    {"a {0}","R",'R',"0","message.history.form"},
    {"an {0}","R",'R',"0","message.history.form"},
    {"the {0}","R",'R',"0","message.history.form"},
    // 566D36 selects the original actor and normalized terrain; 52F450 and
    // 52F4F9 use the original projectile and 407730 terrain with an article.
    {"{0} is now tied to the {1}.","cg",'h',"01","message.history.form"},
    {"{0} hits {1}.","ig",'h',"01","message.history.form"},
    {"{0} hits {1} and breaks!","ig",'h',"01","message.history.form"},
    {"You cannot wear {0} over {1} already being worn.","ii",'h',"10","message.history.form"},
    {"{0} here is past its flowering period and will not yield flowers.","i",'h',"0","message.history.form"},
    // 51C84A/51D3FE use 4AE750's original corpse description.
    {"This {0} is not fresh enough to be utilized.","i",'h',"0","message.history.form"},
    {"Hide of this {0} is mutilated beyond usage.","i",'h',"0","message.history.form"},
    // 43B3D0 chooses the native herblore resource and original item tag.
    {"You do know that's {0}.","i",'h',"0","message.history.form"},
    {"You recognize that being {0}.","i",'h',"0","message.history.form"},
    {"You reckon it must be {0}.","i",'h',"0","message.history.form"},
    {"You have learned something new about {0}.","i",'h',"0","message.history.form"},
    {"You do not recognize what {0} might be.","i",'h',"0","message.history.form"},
    {"It smells like {0} is ready.","i",'h',"0","message.history.form"},
    {"It smells like {0} is burning soon.","i",'h',"0","message.history.form"},
    {"It's not possible to grind {0} for flour.","i",'h',"0","message.history.form"},
    // 448EF0 consumes the original item, skill and selected combat resources.
    {"The applicable weapon skill for {0} is \"{1}\".","ij",'h',"01","message.history.form"},
    {"Weapon classification of {0} gives it {1} bonus to attack, and {2} bonus to defense.","iLL",'h',"012","message.history.form"},
    {"{0} is two-handed weapon. Using it with one hand is {1}.","iG",'h',"01","message.history.form"},
    // F6510 strips the native {sound} prefix before saving these resources.
    {"{0} fell a tree.","c",'h',"0","message.history.form"},
    {"{0} opens a door.","c",'h',"0","message.history.form"},
    {"{0} closes a door.","c",'h',"0","message.history.form"},
    // Direct 561B00 resources at 450DB7, 5323A6, 5330F1/533180,
    // 4D8530 and 527CAA/527DF6; selection remains native.
    {"You start to load {0}.","i",'h',"0","message.history.form"},
    {"{0} starts to load {1}.","ci",'h',"01","message.history.form"},
    {"You can not strike with {0}.","i",'h',"0","message.history.form"},
    {"{0} stumbles and falls.","c",'h',"0","message.history.form"},
    {"You hear some stumbling in the {0}.","d",'h',"0","message.history.form"},
    {"{0} seems to have fallen unconscious.","c",'h',"0","message.history.form"},
    {"You and {0} engage in an awkward standoff which results in mere fumbling.","c",'h',"0","message.history.form"},
    {"{0} and {1} engage in an awkward standoff which results in mere fumbling.","cc",'h',"01","message.history.form"},
    {"You and {0} collide against each other struggling not to trip over.","c",'h',"0","message.history.form"},
    {"{0} and {1} collide against each other struggling not to trip over.","cc",'h',"01","message.history.form"},
    // 526F70's direct final strike/miss/parry resources after native
    // selector and tag expansion; 0..5 are their distinct resource words.
    {"You land a solid hit to {0} {1}.","0B",'h',"01","message.history.form"},
    {"{0} lands a solid hit to {1} {2}.","20B",'h',"012","message.history.form"},
    {"Your {0} strikes hard to {1} {2}!","i0B",'h',"012","message.history.form"},
    {"{0} {1} strikes hard to {2} {3}!","0i0B",'h',"0123","message.history.form"},
    {"{0} {1} glances off of {2} {3} still hurting {4}.","030B1",'h',"01234","message.history.form"},
    {"It barely catches {0} but manages {1} {2} in {3} {4}.","1510B",'h',"01234","message.history.form"},
    {"Its {0} {1} {2}.","40B",'h',"012","message.history.form"},
    {"Its {0} {1} {2} fiercely!","40B",'h',"012","message.history.form"},
    {"The {0} scratches {1} {2}.","i0B",'h',"012","message.history.form"},
    {"The {0} hits {1} {2}.","i0B",'h',"012","message.history.form"},
    {"The {0} pierces {1} {2}!","i0B",'h',"012","message.history.form"},
    {"You block {0} {1}.","0i",'h',"01","message.history.form"},
    {"{0} blocks {1} {2}.","c0i",'h',"012","message.history.form"},
    {"You deftly parry {0} {1}.","0i",'h',"01","message.history.form"},
    {"{0} deftly parries {1} {2}.","c0i",'h',"012","message.history.form"},
    {"You completely miss {0}.","1",'h',"0","message.history.form"},
    {"Its {0} the thin air.","4",'h',"0","message.history.form"},
    {"{0} completely misses {1}.","c1",'h',"01","message.history.form"},
    {"You narrowly miss {0}.","c",'h',"0","message.history.form"},
    {"{0} narrowly misses {1}.","2c",'h',"01","message.history.form"},
    {"Your {0} flies past {1}.","ic",'h',"01","message.history.form"},
    {"{0} {1} flies past {2}.","0ic",'h',"012","message.history.form"},
    {"{0} {1} hits {2} shield.","0i0",'h',"012","message.history.form"},
    // 528D70 records the 4D4600 wound location; 53034F/530362
    // record the native projectile and actual accidental target.
    {"You start to bleed from the {0}.","B",'h',"0","message.history.form"},
    {"{0} starts to bleed from the {1}.","2B",'h',"01","message.history.form"},
    {"The blood pours out of {0} {1}.","0B",'h',"01","message.history.form"},
    {"The blood gushes out of {0} {1}!","0B",'h',"01","message.history.form"},
    {"Your {0} misses its mark and flies at {1} on its course!","ic",'h',"01","message.history.form"},
    {"{0} {1} misses its mark and flies at {2} on its course!","0ic",'h',"012","message.history.form"},
    {"Your {0} narrowly misses its mark but flies at {1} behind!","ic",'h',"01","message.history.form"},
    {"{0} {1} narrowly misses its mark but flies at {2} behind!","0ic",'h',"012","message.history.form"},
    {"{0} rises back on {1} feet.","c0",'h',"01","message.history.form"},
    // Standalone combat and actor state resources, outside attack narratives.
    {"{0} gains tactical advantage to strike back immediately!","c",'h',"0","message.history.form"},
    {"{0} gains tactical advantage to immediately attack again!","c",'h',"0","message.history.form"},
    {"Your {0} breaks!","i",'h',"0","message.history.form"},
    {"{0} {1} breaks!","0i",'h',"01","message.history.form"},
    {"{0} has trouble holding onto {1} weapon.","c0",'h',"01","message.history.form"},
    {"{0} staggers trying to maintain {1} balance.","c0",'h',"01","message.history.form"},
    {"{0} rushes at you!","c",'h',"0","message.history.form"},
    {"{0} attacks {1}!","cc",'h',"01","message.history.form"},
    {"{0} calms down.","c",'h',"0","message.history.form"},
    {"{0} {1} is nearly cut in half!","0B",'h',"01","message.history.form"},
    {"The impact doesn't penetrate {0} armour.","0",'h',"0","message.history.form"},
    {"The impact doesn't hurt {0}.","1",'h',"0","message.history.form"},
    {"{0} drops dead in an instant!","2",'h',"0","message.history.form"},
    {"It's {0} to use your {1} with one hand.","Gi",'h',"10","message.history.form"},
    // 530748..5307B1 consumes the selected native WEAPON_CLASS_BONUS.
    {"The attack properties of the {0} add a {1} bonus to the success of {2} attack.","i%0",'h',"021","message.history.form"},
    {"The short reach of {0} {1} gives {2} a {3} advantage to dodge.","0i1%",'h',"0123","message.history.form"},
    {"{0} {1} performs better on attack than {2} {3} on defense giving {4} {5} advantage.","0i0i1%",'h',"012345","message.history.form"},
    {"Using a {0} to defend against {1} {2} gains {3} a {4} advantage.","i0i1%",'h',"01234","message.history.form"},
    {"You hear the sound of a tree falling down in the {0}.","d",'h',"0","message.history.form"},
    {"You hear the sound of a big tree falling down in the {0}.","d",'h',"0","message.history.form"},
    {"You hear a thud from the {0}.","d",'h',"0","message.history.form"},
    {"You hear a rattle of death from the {0}.","d",'h',"0","message.history.form"},
    // 43EEA0 receives the fixed action "start the fire" from 52001B.
    {"You use the lit {0} to start the fire.","i",'h',"0","message.history.form"},
    {"You use the lit {0} nearby to start the fire.","i",'h',"0","message.history.form"},
    // 56736F records the original unmodified item name for burnt-out lights.
    {"Your {0} has burnt out and can't be lighted.","i",'h',"0","message.history.form"},
    // 4F6F40 combines the actual item with the caller's fixed message parts.
    {"Gathering {0}...","i",'h',"0","message.history.form"},
    {"To shove your {0} ahead you must have sesta or paddle wielded!","i",'h',"0","message.history.form"},
    // 567920 combines 567880's age, the recorded subject and motion,
    // and one of the three native direction/mixed-track suffixes.
    {"Here you notice {0} {1} {2} leading {3}.","abed",'h',"0123","message.history.form"},
    {"Here you notice {0} {1} {2} mixed with some other unclear tracks.","abe",'h',"012","message.history.form"},
    {"Here you notice {0} {1} {2} which are numerous and mixed.","abe",'h',"012","message.history.form"},
    {"small {0}","c",'b',"0","message.history.form"},
    {"big {0}","c",'b',"0","message.history.form"},
    {"{0}","c",'b',"0","message.history.form"},
    // 507310 joins the seven independently selected nearby map features.
    {"There is {0} at this location.","f",'h',"0","message.history.form"},
    {"{0}, {1}","ff",'f',"01","message.history.form"},
    {"{0} and {1}","ff",'f',"01","message.history.form"},
    // 507310 builds a single observed object's original description, then
    // 562BD0 may add an article before 507F42 records here/there.
    {"You see {0} here.","p",'h',"0","message.history.form"},
    {"You see {0} there.","p",'h',"0","message.history.form"},
    {"a {0}","p",'p',"0","message.history.form"},
    {"an {0}","p",'p',"0","message.history.form"},
    {"marked location - \"{0}\"","n",'p',"0","message.history.form"},
    {"Freezeitem: {0} * {1} [extrach: {2}]","iVV",'p',"012","message.history.form"},
    {"{0} shaped figure in the distance","c",'p',"0","message.history.form"},
    {"{0} set to catch fish","i",'p',"0","message.history.form"},
    {"{0} (being prepared)","i",'p',"0","message.history.form"},
    {"{0} {1} (work in progress)","xi",'p',"01","message.history.form"},
    {"{0} {1} {2} (work in progress)","qxi",'p',"012","message.history.form"},
    {"fresh {0}","i",'p',"0","message.history.form"},
    {"set {0}","R",'p',"0","message.history.form"},
    {"triggered {0}","R",'p',"0","message.history.form"},
    {"{0}","i",'p',"0","message.history.form"},
    {"{0}","W",'p',"0","message.history.form"},
    {"{0}","c",'p',"0","message.history.form"},
    // For multiple objects 507F99 sends each bare description through
    // 4F6F70, which preserves the original initial case in the history.
    {"marked location - \"{0}\"","n",'w',"0","message.history.form"},
    {"Freezeitem: {0} * {1} [extrach: {2}]","iVV",'w',"012","message.history.form"},
    {"{0} shaped figure in the distance","c",'w',"0","message.history.form"},
    {"{0} set to catch fish","i",'w',"0","message.history.form"},
    {"{0} (being prepared)","i",'w',"0","message.history.form"},
    {"{0} {1} (work in progress)","xi",'w',"01","message.history.form"},
    {"{0} {1} {2} (work in progress)","qxi",'w',"012","message.history.form"},
    {"fresh {0}","i",'w',"0","message.history.form"},
    {"set {0}","R",'w',"0","message.history.form"},
    {"triggered {0}","R",'w',"0","message.history.form"},
    {"{0}","i",'w',"0","message.history.form"},
    {"{0}","W",'w',"0","message.history.form"},
    // 523410 returns the already-selected mobility causes and their join.
    {"You are not able move ahead {0}!","M",'h',"0","message.history.form"},
    {"You can't run any longer {0}!","M",'h',"0","message.history.form"},
    {"due to {0}","Q",'M',"0","message.history.form"},
    {"mostly due to {0}","Q",'M',"0","message.history.form"},
    {"due to {0} and {1}","QQ",'M',"01","message.history.form"},
    {"due to {0} and {1} - plus other penalties","QQ",'M',"01","message.history.form"},
    // 5239C0 joins the actual skill tier, penalty and 523410 cause.
    {"Your {0} {1} {2}.","()M",'h',"012","message.history.skill-penalty"},
    {"Your {0} {1} {2}!","()M",'h',"012","message.history.skill-penalty"},
    {"Your {0} {1} .","()",'h',"01","message.history.skill-penalty"},
    {"Your {0} {1} !","()",'h',"01","message.history.skill-penalty"},
    {"already unskilled {0} attempt","j",'(',"0","message.history.skill-penalty"},
    {"{0} attempt","j",'(',"0","message.history.skill-penalty"},
    {"{0} performance","j",'(',"0","message.history.skill-penalty"},
    {"{0} expertise","j",'(',"0","message.history.skill-penalty"},
    {"mastery in {0}","j",'(',"0","message.history.skill-penalty"},
    // 4D535C selects one of five prefixes and seven 58E938 fatigue values.
    {"You are {0}.","F",'h',"0","message.history.form"},
    {"You feel {0}.","F",'h',"0","message.history.form"},
    {"You are getting {0}.","F",'h',"0","message.history.form"},
    {"You are sleepy and {0}.","F",'h',"0","message.history.form"},
    {"You are very sleepy and {0}.","F",'h',"0","message.history.form"},
    // 405340 returns a 452640 item, 563190 trap activity, or old-trap literal.
    {"The {0} is now set and readied. Don't forget to check it after a day or two.","R",'h',"0","message.history.form"},
    {"You trigger and release the {0}.","R",'h',"0","message.history.form"},
    {"Ok, you have disassembled the {0} now.","R",'h',"0","message.history.form"},
    {"{0}","i",'R',"0","message.history.form"},
    // 4E7EF0 copies the original spell-subject field.
    {"This spell about {0} is performed by following the given instructions by using the common game mechanics and actions.","X",'h',"0","message.history.form"},
    // 430FE0..431116 select the four fish; 5627A0 joins the list.
    {"This might be a good location considering the ongoing {0} spawning period.","Y",'h',"0","message.history.form"},
    {"The {0} are spawning at this time of the year, but not quite at this location.","Y",'h',"0","message.history.form"},
    {"The {0} is spawning at this time of the year, but not quite at this location.","Y",'h',"0","message.history.form"},
    {"{0}, {1}","YY",'Y',"01","message.history.form"},
    {"{0} and {1}","YY",'Y',"01","message.history.form"},
    // 501790 combines the original work stage and 4076C0 terrain.
    {"Not possible! There's {0}.","W",'h',"0","message.history.form"},
    {"{0} {1} (under construction)","Zg",'W',"01","message.history.form"},
    // 4AAF20 and 562ED0 build the actual helper-name/count list.
    {"{0} helps you with this task.","H",'h',"0","message.history.form"},
    {"{0} help you with this task.","H",'h',"0","message.history.form"},
    {"You get some help with this task from {0}.","H",'h',"0","message.history.form"},
    // 42CDF0 uses the same 562ED0 list for companions left behind.
    {"{0} can not reach you and will be left behind.","H",'h',"0","message.history.form"},
    // 42D342/42D432 wrap this selected item diagnostic in "? %s".
    {" Transporting {0}.","i",'h',"0","message.history.form"},
    {"{0}, {1}","HH",'H',"01","message.history.form"},
    {"{0} and {1}","HH",'H',"01","message.history.form"},
    {"{0} and and more","H",'H',"0","message.history.form"},
    {"{0}, and more","H",'H',"0","message.history.form"},
    {"{0} {1}","qc",'H',"01","message.history.form"},
    {"{0}","c",'H',"0","message.history.form"},
    // 51C036 formats the original signed distance into the fall warning.
    {"You lose your grip at {0} meters!","V",'h',"0","message.history.form"},
    // 562D90/562DE0 construct action restrictions; 45849B/49F9BB
    // use the same complete form with their native fixed actions.
    {"You can't {0} while {1}!","Az",'h',"10","message.history.form"},
    {"You can't haul items while {0}!","z",'h',"0","message.history.form"},
    {"You can't sneak while {0}!","z",'h',"0","message.history.form"},
    {"You can't {0}!","A",'h',"0","message.history.form"},
    // 5233A4 records the selected, native-uppercase skill label.
    {"Using: {0}","j",'h',"0","message.history.form"},
    // 558BC1 uses the saved F1E0 quest title at +31. Its native
    // producers include fixed titles and the five structured title types.
    {"{0} quest has expired and is removed from the quest journal.","E",'h',"0","message.history.form"},
    {"{0}","i",'E',"0","message.history.form"},
    {"Adventurer's {0}","i",'E',"0","message.history.form"},
    {"{0} in the forest cover","c",'E',"0","message.history.form"},
    {"From {0} to {1}","KK",'E',"01","message.history.form"},
    {"Disoriented {0}","c",'E',"0","message.history.form"},
    {"Need for {0}","N",'E',"0","message.history.form"},
    // 42C842/42C8C7 consume 562BD0/55EE90's encounter description.
    {"You encounter an animal. You think it's {0}...","c",'h',"0","message.history.form"},
    {"You encounter {0}...","c",'h',"0","message.history.form"},
    // 42DA60 copies the 58E38C culture name before 562BD0 adds an article.
    {"You shake the needles from your shoulders and come forward among the people. You are entering a {0} village...","K",'h',"0","message.history.form"},
    {"You shake the needles from your shoulders and come forward among the people. You are entering an {0} village...","K",'h',"0","message.history.form"},
    {"You shake the needles from your shoulders and come forward among the people. You are entering a {0} settlement...","K",'h',"0","message.history.form"},
    {"You shake the needles from your shoulders and come forward among the people. You are entering an {0} settlement...","K",'h',"0","message.history.form"},
    // 419610/4199B0 supply native duration and completion-time expressions.
    {"This fire will burn {0}.","T",'h',"0","message.history.form"},
    {"This process should be complete {0}.","T",'h',"0","message.history.form"},
    // 51F832 stores this custom time format in the native tanning record;
    // 441624 substitutes the same 4199B0 time as the default process line.
    {"This step is complete {0}. After that, continue tanning the skin until the whole process is finished off.","T",'h',"0","message.history.form"},
    // 563840 selects 563190's action or its native "do that" value.
    {"I need some equipment to {0}.","A",'h',"0","message.history.form"},
    // 4D71B0 joins an injury type, side, body part and optional bleeding.
    {"There is no external treatment for {0}!","I",'h',"0","message.history.form"},
    {"The {0} still continues to bleed.","I",'h',"0","message.history.form"},
    {"Bleeding of the {0} is now stopped.","I",'h',"0","message.history.form"},
    {"The treatment causes the {0} to start bleeding.","I",'h',"0","message.history.form"},
    // 4D7FDF/4D817E select the disease and one of four change phrases.
    {"Your {0} is getting dramatically worse.","I",'h',"0","message.history.form"},
    {"Your {0} is getting worse.","I",'h',"0","message.history.form"},
    {"Your {0} eases a bit.","I",'h',"0","message.history.form"},
    {"Your {0} is getting much better.","I",'h',"0","message.history.form"},
    {"You don't suffer from {0} anymore.","I",'h',"0","message.history.form"},
    // 4D7CB0 appends one of these two original tails to 4D4EF0's
    // injury or disease description; F6510 removes its :@ controls.
    {"{0} has fully healed!","I",'h',"0","message.history.form"},
    {"{0} seems to ease and go away!","I",'h',"0","message.history.form"},
    // 521DA4 records the same 587AB0 forecast used by conversation.
    {"During the day the temperature will be {0} During the night the temperature will be {1}","<<",'h',"01","conversation.form.t.ww"},
    {"During the night the temperature will be {0} Tomorrow the temperature will be {1}","<<",'h',"01","conversation.form.t.ww"},
    {"{0} in {1}","DJ",'I',"10","message.history.form"},
    {"{0} (bleeding)","I",'I',"0","message.history.form"},
    {"left {0}","B",'J',"0","message.history.form"},
    {"right {0}","B",'J',"0","message.history.form"},
    {"{0}","B",'J',"0","message.history.form"},
    // Both operands are independently constructed by native item/action builders.
    {"Ok. Some {0} has been ground into the {1}.","ii",'h',"01","message.history.form"},
    {"You obtained {0} and {1}.","ii",'h',"01","message.history.form"},
    {"Do {0} first! Only then it is possible to {1}.","OO",'h',"01","message.history.form"},
    // 4C0190/4C0110 provide the original item descriptor +9.
    {"There's really no need to repair this {0} yet.","i",'h',"0","message.history.form"},
    {"Unfortunately this {0} has been worn out beyond repair.","i",'h',"0","message.history.form"},
    {"You finish repairing your {0}.","i",'h',"0","message.history.form"},
    {"The {0} is empty now.","i",'h',"0","message.history.form"},
    {"The {0} is empty!","i",'h',"0","message.history.form"},
    // 44B800 receives flags=0 at these call sites and emits a number and
    // its selected native length unit; item operands use 451770.
    {"How much of this {0} {1} you want to cut?","Ui",'h',"01","message.history.form"},
    {"{0} {1} is too short to be shortened anymore.","Ui",'h',"01","message.history.form"},
    {"You cut {0} piece from the {1}.","Ui",'h',"01","message.history.form"},
    {"You are about to join {0} {1} to another piece of tying equipment.","Ui",'h',"01","message.history.form"},
    {"After tying the two {0} together you now got {1} {2}.","iUi",'h',"012","message.history.form"},
    {"You can spin {0} of yarn on one go.","U",'h',"0","message.history.form"},
    {"From that stack of fibre you can spin about {0} of yarn.","U",'h',"0","message.history.form"},
    {"From that stack of sinew fibre you can make about {0} of sinew yarn.","U",'h',"0","message.history.form"},
    // 451770/452640 item results in complete native F6510 messages.
#include "windows_message_history_item_forms.inc"
    // 100846 formats the selected native title and row, then 1008A2
    // removes the pipe annotation before F6510 writes the English body.
    // 52ECA5/52ED76/52EE47 construct a defense option from the original
    // item descriptor; 52F0D8 supplies this exact title to 5002B0.
    {"Defense Maneuver: Block with {0}","i",'h',"0","message.history.form"},
    {"Defense Maneuver: Counterstrike with {0}","i",'h',"0","message.history.form"},
    // 4431A8/44326E append the native 440330 count to the recipe name
    // before 4FFF30/4FFD60 creates the selected menu row.
    {"{0} ({1} pieces)","OV",'O',"01","message.history.form"},
    {"{0}: {1}","MO",'h',"01","message.history.form"},
    // 507F42, PICK_UP:PC and CARRY_TOO_HEAVY:PC. Item operands use the
    // same complete recorded-name grammar as retained combat declarations.
    {"You see {0} here.","i",'h',"0","message.history.form"},
    {"You see {0} there.","i",'h',"0","message.history.form"},
    {"You pick up the {0}.","i",'h',"0","message.history.form"},
    {"Nggggh! {0} is too heavy for you to lift.","i",'h',"0","message.history.form"},
    // 441CD1 formats the native yield and two D4020 material/item names.
    // The Chinese pattern consumes material, yield, then product (2,0,1).
    {"You can make {0} {1} from one {2}.","qrr",'h',"201","message.history.form"},
    // urw_combat WIELD_WEAPON / UNWIELD_WEAPON and urw_msg WEAR_OK /
    // TAKEOFF_OK after native expansion and sentence case in F6510.
    {"{0} wielded as a primary weapon.","i",'h',"0","message.history.form"},
    {"{0} wielded as a secondary weapon.","i",'h',"0","message.history.form"},
    {"{0} wields {1}.","ci",'h',"01","message.history.form"},
    {"You unwield your {0}.","i",'h',"0","message.history.form"},
    {"{0} unwields {1}.","ci",'h',"01","message.history.form"},
    {"You are now wearing {0}.","i",'h',"0","message.history.form"},
    {"{0} wears {1}.","ci",'h',"01","message.history.form"},
    {"You take off your {0}.","i",'h',"0","message.history.form"},
    // 464730 constructs the numbered requirement and selected preference.
    {"({0}) You need {1}.","qr",'h',"01","message.history.form"},
    {"({0}) You may optionally use {1}.","qr",'h',"01","message.history.form"},
    {"({0}) You need {1} - preferably {2}.","qri",'h',"012","message.history.form"},
    {"({0}) You need {1} - preferably of {2}.","qri",'h',"012","message.history.form"},
    {"Using {0} is optional. Press [ESC] to skip the item selection.","r",'h',"0","message.history.form"},
    {"{0} of {1} * {2}","iiq",'r',"012","message.history.form"},
    {"{0} * {1}","iq",'r',"01","message.history.form"},
    {"{0} (of {1})","rq",'r',"01","message.history.form"},
    {"{0}, or {1}","rr",'r',"01","message.history.form"},
    {"{0} or {1}","rr",'r',"01","message.history.form"},
    {"{0} or by hand","r",'r',"0","message.history.form"},
    // 4633B0 appends the selected authored '+' annotation to the name.
#include "windows_message_history_craft_suffix_forms.inc"
    {"{0}","i",'r',"0","message.history.form"},
    // 494BC0 supplies standalone terrain and snow/crust descriptions.
    {"{0}","g",'h',"0","message.history.form"},
    // 5083D6 quotes the terrain string returned directly by 407520.
    {"'{0}'","g",'h',"0","message.history.form"},
    {"{0}","w",'h',"0","message.history.form"},
    {"{0} with {1}","SC",'g',"01","message.history.form"},
    {"the {0}","c",'c',"0","conversation.lexical.npc"},
    {"a {0}","c",'c',"0","conversation.lexical.article"},
    {"an {0}","c",'c',"0","conversation.lexical.article"},
    {"A {0}","c",'c',"0","conversation.lexical.article"},
    {"An {0}","c",'c',"0","conversation.lexical.article"},
    {"The {0}","c",'c',"0","message.history.form"},
    {"bull {0}","c",'c',"0","conversation.lexical.npc"},
    {"female {0}","c",'c',"0","conversation.lexical.npc"},
    {"Bull {0}","c",'c',"0","conversation.lexical.npc"},
    {"Female {0}","c",'c',"0","conversation.lexical.npc"},
    {"{0} called {1}","cn",'c',"01","message.history.form"},
    {"{0} the {1}","nc",'c',"01","conversation.lexical.npc"},
    // 54F2E1 and 54BBxx write the recorded name and lowercase NPC description.
    {"{0}, the {1}","n!",'c',"01","conversation.form.c.nC"},
    // AD4F0 also emits a bare proper name. The record itself is the source;
    // a renamed/departed animal's old name need not occur in today's actors.
    {"{0}","n",'c',"0","message.history.form"}
};
const Lexeme history_words[]{
    {"animal","conversation.form","animal",'c'},
    // Sided eyes use the same exact native operands as the injury producers.
    {"left eye","injury.side-body","left eye",'J'},
    {"right eye","injury.side-body","right eye",'J'},
#include "windows_message_history_tool_words.inc"
#include "windows_message_history_diagnostic_words.inc"
#include "windows_message_history_treasure_words.inc"
#include "windows_message_history_speech_words.inc"
#include "windows_message_history_words.inc"
#include "windows_message_history_menu_words.inc"
#include "windows_message_history_craft_words.inc"
#include "windows_message_history_recipe_title_words.inc"
#include "windows_message_history_bodypart_words.inc"
#include "windows_message_history_action_words.inc"
#include "windows_message_history_injury_words.inc"
#include "windows_message_history_spell_words.inc"
#include "windows_message_history_combat_words.inc"
#include "windows_message_history_combat_fragment_words.inc"
#include "windows_message_history_timespan_words.inc"
#include "windows_message_history_sound_words.inc"
    {"little","combat.class.bonus","little",'%'},
    {"slight","combat.class.bonus","slight",'%'},
    {"decent","combat.class.bonus","decent",'%'},
    {"good","combat.class.bonus","good",'%'},
    {"remarkable","combat.class.bonus","remarkable",'%'},
    {"useless old trap","trap","useless old trap",'R'},
    {"light lever trap","activity","light lever trap",'R'},
    {"small deadfall trap","activity","small deadfall trap",'R'},
    {"big deadfall trap","activity","big deadfall trap",'R'},
    {"heavy deadfall bear trap","activity","heavy deadfall bear trap",'R'},
    {"trap pit","activity","trap pit",'R'},
    {"trap pit with sharp stakes","activity","trap pit with sharp stakes",'R'},
    {"pike","fish-spawning","pike",'Y'},
    {"bream","fish-spawning","bream",'Y'},
    {"salmon","fish-spawning","salmon",'Y'},
    {"lavaret","fish-spawning","lavaret",'Y'},
    {"initially prepared","work","initially prepared",'Z'},
    {"partially built","work","partially built",'Z'},
    {"half-finished","work","half-finished",'Z'},
    {"semi-finished","work","semi-finished",'Z'},
    {"finishing","work","finishing",'Z'},
    {"very fresh","track.age","very fresh",'a'},
    {"fresh","track.age","fresh",'a'},
    {"quite fresh","track.age","quite fresh",'a'},
    {"an hour old","track.age","an hour old",'a'},
    {"some hours old","track.age","some hours old",'a'},
    {"half a day old","track.age","half a day old",'a'},
    {"day old","track.age","day old",'a'},
    {"few days old","track.age","few days old",'a'},
    {"old","track.age","old",'a'},
    {"unknown","track.subject","unknown",'b'},
    {"tracks","track.motion","tracks",'e'},
    {"running tracks","track.motion","running tracks",'e'},
    {"limping tracks","track.motion","limping tracks",'e'},
    {"your settlement","nearby-object","your settlement",'f'},
    {"a shelter","nearby-object","a shelter",'f'},
    {"a kota","nearby-object","a kota",'f'},
    {"set traps","nearby-object","set traps",'f'},
    {"a net set to catch","nearby-object","a net set to catch",'f'},
    {"a punt","nearby-object","a punt",'f'},
    {"a raft","nearby-object","a raft",'f'},
    {"fire","object-description","fire",'p'},
    {"burnt-out fire","object-description","burnt-out fire",'p'},
    {"burnt-out fire with glowing embers","object-description","burnt-out fire with glowing embers",'p'},
    {"burnt-out fire with still warm embers","object-description","burnt-out fire with still warm embers",'p'},
    {"bloodscape","object-description","bloodscape",'p'},
    {"initially prepared","work","initially prepared",'x'},
    {"partially crafted","work","partially crafted",'x'},
    {"half-crafted","work","half-crafted",'x'},
    {"largely crafted","work","largely crafted",'x'},
    {"almost finished","work","almost finished",'x'},
    {"badly injured arms","physical-condition","badly injured arms",'l'},
    {"badly injured hands","physical-condition","badly injured hands",'l'},
    {"hurt body","physical-condition","hurt body",'l'},
    {"healing quickly and easily","wound.outcome","healing quickly and easily",'o'},
    {"healing just fine","wound.outcome","healing just fine",'o'},
    {"a wound with good chances to heal normally","wound.outcome","a wound with good chances to heal normally",'o'},
    {"a serious wound that may not heal easily","wound.outcome","a serious wound that may not heal easily",'o'},
    {"a grievous wound with a risk of turning fatal","wound.outcome","a grievous wound with a risk of turning fatal",'o'},
    {"a deadly wound","wound.outcome","a deadly wound",'o'},
    {"stop the wound from bleeding","treatment","stop the wound from bleeding",'t'},
    {"apply a compress to the wound","treatment","apply a compress to the wound",'t'},
    {"clean the wound","treatment","clean the wound",'t'},
    {"dress the wound","treatment","dress the wound",'t'},
    {"splint the fractured bone","treatment","splint the fractured bone",'t'},
    {"warm up the injured body part","treatment","warm up the injured body part",'t'},
    {"treat the wound","treatment","treat the wound",'t'},
    {"zero","weapon.class","zero",'L'},
    {"a very little","weapon.class","a very little",'L'},
    {"a little","weapon.class","a little",'L'},
    {"a decent","weapon.class","a decent",'L'},
    {"a good","weapon.class","a good",'L'},
    {"a remarkable","weapon.class","a remarkable",'L'},
    {"a superior","weapon.class","a superior",'L'},
    {"a little clumsy","weapon.handmode","a little clumsy",'G'},
    {"quite clumsy","weapon.handmode","quite clumsy",'G'},
    {"clumsy","weapon.handmode","clumsy",'G'},
    {"not easy","weapon.handmode","not easy",'G'},
    {"difficult","weapon.handmode","difficult",'G'},
    {"very difficult","weapon.handmode","very difficult",'G'},
    {"walking","posture","walking",'z'},
    {"swimming","posture","swimming",'z'},
    {"wading","posture","wading",'z'},
    {"rowing","posture","rowing",'z'},
    {"skiing","posture","skiing",'z'},
    {"hauling","posture","hauling",'z'},
    {"not walking","posture","not walking",'z'},
    {"laying down","posture","laying down",'z'},
    {"being wounded","skill.cause","being wounded",'Q'},
    {"being fatigued","skill.cause","being fatigued",'Q'},
    {"being fatigued from carrying excess load","skill.cause","being fatigued from carrying excess load",'Q'},
    {"suffering starvation","skill.cause","suffering starvation",'Q'},
    {"the load you are carrying","skill.cause","the load you are carrying",'Q'},
    {"is slightly lowered","skill.penalty","is slightly lowered ",')'},
    {"is prone to fail more easily","skill.penalty","is prone to fail more easily ",')'},
    {"is prone to succeed poorly","skill.penalty","is prone to succeed poorly ",')'},
    {"is significantly degraded","skill.penalty","is significantly degraded ",')'},
    {"is severely impaired","skill.penalty","is severely impaired ",')'},
    {"is most likely to succeed poorly","skill.penalty","is most likely to succeed poorly ",')'},
    {"is determined to succeed poorly","skill.penalty","is determined to succeed poorly ",')'},
    {"is just a little disturbed","skill.penalty","is just a little disturbed ",')'},
    {"vigorous","fatigue","vigorous",'F'},
    {"lively","fatigue","lively",'F'},
    {"a bit tired","fatigue","a bit tired",'F'},
    {"tired","fatigue","tired",'F'},
    {"weary","fatigue","weary",'F'},
    {"extremely tired","fatigue","extremely tired",'F'},
    {"ready to drop","fatigue","ready to drop",'F'},
};
const Grammar& history_grammar() {
    static const Grammar value=[] {
        Grammar result(std::begin(history_forms),std::end(history_forms),
            std::begin(history_words),std::end(history_words));
        for(const auto& word:lexemes) {
            if(std::strcmp(word.domain,"npc")==0 || std::strcmp(word.domain,"terrain")==0 ||
               std::strcmp(word.domain,"geography.snow")==0 || std::strcmp(word.domain,"geography.crust")==0 ||
               std::strcmp(word.domain,"activity")==0 || std::strcmp(word.domain,"skill")==0 ||
               std::strcmp(word.domain,"quest.title")==0 || std::strcmp(word.domain,"quest.need")==0)
                result.words[word.source].push_back(&word);
        }
        return result;
    }();
    return value;
}
bool parse_history(const std::string&,char,Text&);
bool history_static_conversation_impl(const std::string&,char,Text&);
// Historical speech, geography and identity descriptions use the recorded
// text and static native grammar, never the current actor or world state.
bool history_static_conversation(const std::string& input,char kind,Text& output) {
    ParseSession session;
    return session.resolve(ParseDomain::conversation,input,kind,output,history_static_conversation_impl);
}
bool history_static_conversation_impl(const std::string& input,char kind,Text& output) {
    if(kind=='.' || kind=='/') return windows_conversation_sources::culture_people(input,kind,output);
    if(kind=='n' || kind=='a') {output=native_message_source::original(input);return true;}
    if(kind=='v') return windows_conversation_sources::domain(input,kind,output);
    if(kind=='c' || kind=='C') return parse_history(input,'c',output);
    if(kind=='i') return windows_combat_declarations::lexical(input,'i',output);
    if(input.empty()) {output=native_message_source::original("");return true;}
    const auto& data=windows_conversation_sources::grammar();
    const auto literal=data.literals.find(input);
    if(literal!=data.literals.end()) for(const auto* form:literal->second)
        if(accepts(kind,form->kind)) {
            output=native_message_source::lookup(TextComponent::message_value,input,form->domain);return true;
        }
    const auto word=data.words.find(input);
    if(word!=data.words.end()) for(const auto* lexeme:word->second)
        if(kind=='j' ? std::strcmp(lexeme->domain,"skill")==0 :
           kind=='O' ? std::strcmp(lexeme->domain,"activity")==0 :
           kind=='R' ? std::strcmp(lexeme->domain,"treasure")==0 :
           kind=='H' ? std::strcmp(lexeme->domain,"terrain")==0 :
           kind=='Q' ? std::strcmp(lexeme->domain,"sound.noun")==0 : accepts(kind,lexeme->kind)) {
            output=native_message_source::lookup(TextComponent::message_value,lexeme->key,lexeme->domain);return true;
        }
    for(const auto& rule:data.rules) {
        if(!accepts(kind,rule.kind)) continue;
        std::vector<std::string> operands(rule.slots.size());std::vector<Text> values;
        if(!match(rule,input,0,0,operands,values,history_static_conversation)) continue;
        output={};output.kind=native_message_source::Kind::format;output.original=input;
        output.children.push_back(native_message_source::lookup(
            TextComponent::message_value,rule.source,rule.domain));
        for(const auto position:rule.order) {
            const auto index=static_cast<std::size_t>(position-'0');
            output.syntax.push_back("{"+std::to_string(index)+"}");
            output.children.push_back(values[index]);
        }
        return true;
    }
    // 48E420 combines both outputs of 4A8F50. A named-region record
    // produces the same original name in both positions; the historical
    // record contains those two copies, but no region index.
    if(kind=='g' || kind=='L') {
        static const Rule named_region{"{0} \"{0}\"","n",'g',"00",
            "message.history.geography",{""," \"","\""},{0,0}};
        std::vector<std::string> operands(1);std::vector<Text> values;
        if(match(named_region,input,0,0,operands,values,history_static_conversation)) {
            output={};output.kind=native_message_source::Kind::format;output.original=input;
            output.children.push_back(native_message_source::lookup(
                TextComponent::message_value,named_region.source,named_region.domain));
            for(const auto position:named_region.order) {
                output.syntax.push_back("{"+std::string(1,position)+"}");
                output.children.push_back(values[static_cast<std::size_t>(position-'0')]);
            }
            return true;
        }
    }
    if(kind=='t') for(const auto* piece:append_pieces) {
        const std::string atom(piece);
        if(input.size()<=atom.size()) continue;
        Text rest;
        if(input.compare(0,atom.size(),atom)==0 &&
           history_static_conversation(input.substr(atom.size()),'t',rest)) {
            output=native_message_source::concat({native_message_source::lookup(
                TextComponent::message_value,atom,"conversation.form"),
                std::move(rest)});return true;
        }
        if(input.compare(input.size()-atom.size(),atom.size(),atom)==0 &&
           history_static_conversation(input.substr(0,input.size()-atom.size()),'t',rest)) {
            output=native_message_source::concat({std::move(rest),
                native_message_source::lookup(TextComponent::message_value,atom,"conversation.form")});return true;
        }
    }
    return false;
}
bool robber_quest_reply(const std::string& input,Text& output) {
    // 54D0D3..54D16A appends these three native sentences into TALKLINE 7.
    // Resolve its two saved geography operands with the static history
    // grammar, never with the current map or quest state.
    static const Rule rule{
        "I was lost in the woods when I met them and then ran for my life without watching scenery. "
        "But if I think about it, I guess it might have been {0}."
        "I'm sure they aren't stupid to have stayed there for a long time. Tresspassers have brought us rumors from every corner of {1} so they are on the move a lot.",
        "gg",'t',"01","conversation.form.t.gg",
        {"I was lost in the woods when I met them and then ran for my life without watching scenery. But if I think about it, I guess it might have been ",
         ".I'm sure they aren't stupid to have stayed there for a long time. Tresspassers have brought us rumors from every corner of ",
         " so they are on the move a lot."},{0,1}};
    std::vector<std::string> operands(2);std::vector<Text> values;
    if(!match(rule,input,0,0,operands,values,history_static_conversation)) return false;
    output=native_message_source::format(message_source_lookup(rule.domain.c_str(),rule.source.c_str()),
        std::move(values),{"{0}","{1}"});
    return true;
}
bool robber_quest_actor(const std::string& text,char,Text& result) {
    const std::string separator=", the ";
    const auto& words=windows_conversation_sources::grammar().words;
    bool found=false;
    for(auto position=text.find(separator);position!=std::string::npos;
        position=text.find(separator,position+separator.size())) {
        const auto word=words.find(text.substr(position+separator.size()));
        if(word==words.end()) continue;
        for(const auto* lexeme:word->second) {
            if(std::strcmp(lexeme->domain,"npc")!=0) continue;
            if(found) return false;
            result=native_message_source::format(message_source_lookup("conversation.form.c.nC","{0}, the {1}"),
                {native_message_source::original(text.substr(0,position)),
                 native_message_source::lookup(TextComponent::message_value,lexeme->key,lexeme->domain)},
                {"{0}","{1}"});
            found=true;
        }
    }
    return found;
}
bool robber_quest_contact(const std::string& input,Text& output) {
    // 54BBDF writes the actual proper name and lowercase actor description
    // as "%s, the %s"; 54D24F saves it in TALKLINE 8.
    static const Rule rule{
        "If you really are up to confronting them you should talk to {0} about it. These ruthless bandits need to be chased away from our lands - and soon!",
        "c",'t',"0","conversation.form.t.c",
        {"If you really are up to confronting them you should talk to ",
         " about it. These ruthless bandits need to be chased away from our lands - and soon!"},{0}};
    std::vector<std::string> operands(1);std::vector<Text> values;
    if(!match(rule,input,0,0,operands,values,robber_quest_actor)) return false;
    output=native_message_source::format(message_source_lookup(rule.domain.c_str(),rule.source.c_str()),
        std::move(values),{"{0}"});
    return true;
}
bool robber_quest_activity(const std::string& input,Text& output) {
    // 54C0F0 saves the 49B040(0) region and the selected actor's +30h name
    // in the quest giver's reply. Resolve only its recorded text.
    static const Rule rule{
        "They move around {0} and can be lurking anywhere out there now. Sneaky forest robbers! Every sighting of them seems to come from a bit different location. First it was trespassing wanderers who told us having been robbed on their way, but now our {1} has met them too!",
        "gn",'t',"01","conversation.form.t.gn",
        {"They move around ",
         " and can be lurking anywhere out there now. Sneaky forest robbers! Every sighting of them seems to come from a bit different location. First it was trespassing wanderers who told us having been robbed on their way, but now our ",
         " has met them too!"},{0,1}};
    std::vector<std::string> operands(2);std::vector<Text> values;
    if(!match(rule,input,0,0,operands,values,history_static_conversation)) return false;
    output=native_message_source::format(message_source_lookup(rule.domain.c_str(),rule.source.c_str()),
        std::move(values),{"{0}","{1}"});
    return true;
}
bool robber_quest_witness(const std::string& input,Text& output) {
    // 54C362 saves the selected actor's name and 54BBDF's name/description
    // in the quest giver's reply; neither is looked up in the current actors.
    static const Rule rule{
        "{0} was out in the woods and stumbled into them by accident. He was lucky to get away alive as they didn't hesitate to attack. You really should go talk to {1} and ask him the whole story.",
        "nc",'t',"01","conversation.form.t.nc",
        {"", " was out in the woods and stumbled into them by accident. He was lucky to get away alive as they didn't hesitate to attack. You really should go talk to ",
         " and ask him the whole story."},{0,1}};
    const auto resolve=[](const std::string& text,char kind,Text& result) {
        return kind=='n' ? history_static_conversation(text,kind,result) : robber_quest_actor(text,kind,result);
    };
    std::vector<std::string> operands(2);std::vector<Text> values;
    if(!match(rule,input,0,0,operands,values,resolve)) return false;
    output=native_message_source::format(message_source_lookup(rule.domain.c_str(),rule.source.c_str()),
        std::move(values),{"{0}","{1}"});
    return true;
}
bool robber_quest_region(const std::string& input,bool robbery,Text& output) {
    // TALKLINE 0 is one formatted sentence; TALKLINE 5 appends the latter
    // formatted sentence to two exact native fragments. Both use 49B040(0).
    static const std::string first=
        "As soon as they noticed me they grabbed their blades and stepped forward. ";
    static const std::string second=
        "Only then I realized having faced the danger and looking at these rumoured robbers with my own eyes. ";
    static const Rule sighting{
        "I sure did! And I was lucky it didn't end up to be the last time for me to roam in forests of {0}. Down with them pitiless bunch!",
        "g",'t',"0","conversation.form.t.g",
        {"I sure did! And I was lucky it didn't end up to be the last time for me to roam in forests of ",
         ". Down with them pitiless bunch!"},{0}};
    static const Rule encounter{
        first+second+"One of them commanded me to hand over my belongings and others joked about robbing at {0} getting boringly easy.",
        "g",'t',"0","conversation.form.t.g",
        {first+second+"One of them commanded me to hand over my belongings and others joked about robbing at ",
         " getting boringly easy."},{0}};
    const auto& rule=robbery?encounter:sighting;
    std::vector<std::string> operands(1);std::vector<Text> values;
    if(!match(rule,input,0,0,operands,values,history_static_conversation)) return false;
    if(!robbery) {
        output=native_message_source::format(message_source_lookup(rule.domain.c_str(),rule.source.c_str()),
            std::move(values),{"{0}"});
    } else {
        auto final=native_message_source::format(message_source_lookup("conversation.form.t.g",
            "One of them commanded me to hand over my belongings and others joked about robbing at {0} getting boringly easy."),
            std::move(values),{"{0}"});
        output=native_message_source::concat({message_source_lookup("conversation.form",first.c_str()),
            message_source_lookup("conversation.form",second.c_str()),std::move(final)});
    }
    return true;
}
bool parse_history_impl(const std::string&,char,Text&);
bool parse_history(const std::string& input,char kind,Text& output) {
    ParseSession session;
    return session.resolve(ParseDomain::history,input,kind,output,parse_history_impl);
}
bool parse_history_impl(const std::string& input,char kind,Text& output) {
    if(kind=='.' || kind=='/') return windows_conversation_sources::culture_people(input,kind,output);
    if(kind=='n') {output=native_message_source::original(input);return true;}
    // 49C300's two area operands are the actual terrain names from 4076C0,
    // even when the same spelling also exists as a generated-place lexeme.
    if(kind=='{') return history_static_conversation(input,'H',output);
    if(kind=='?') return history_static_conversation(input,'g',output);
    if(kind=='<') return history_static_conversation(input,'w',output);
    if(kind=='>') return history_static_conversation(input,'k',output);
    if(kind==']') return history_static_conversation(input,'p',output);
    if(kind=='i') return windows_combat_declarations::lexical(input,kind,output);
    // 439900 explicitly selects the literal unknown when no host is found.
    if(kind=='}') {
        if(input=="unknown" || input=="Unknown") {
            output=message_source_lookup("item","unknown");return true;
        }
        return windows_combat_declarations::lexical(input,'i',output);
    }
    if(kind=='U') return windows_combat_declarations::lexical(input,'u',output);
    if(kind=='T') return windows_combat_declarations::lexical(input,'h',output);
    if(kind=='K') return windows_combat_declarations::lexical(input,'k',output);
    if(kind=='V') return windows_conversation_sources::domain(input,'v',output);
    if(kind=='d') return windows_combat_declarations::word(input,'d',output);
    if(kind=='q') {
        // Native requirement indices and the herbal flag sequence contain digits.
        if(input.empty() || input.find_first_not_of("0123456789")!=std::string::npos) return false;
        output=native_message_source::original(input);return true;
    }
    const auto& data=history_grammar();
    const auto word=data.words.find(input);
    if(word!=data.words.end()) {
        for(const auto* lexeme:word->second) if(kind==lexeme->kind ||
            (kind=='w' && lexeme->kind=='p') ||
            (kind=='O' && std::strcmp(lexeme->domain,"activity")==0) ||
            (kind=='j' && std::strcmp(lexeme->domain,"skill")==0) ||
            (kind=='!' && std::strcmp(lexeme->domain,"npc")==0) ||
            (kind=='E' && std::strcmp(lexeme->domain,"quest.title")==0) ||
            (kind=='N' && std::strcmp(lexeme->domain,"quest.need")==0) ||
            (kind=='S' && std::strcmp(lexeme->domain,"geography.snow")==0) ||
            (kind=='C' && std::strcmp(lexeme->domain,"geography.crust")==0)) {
            output=native_message_source::lookup(TextComponent::message_value,lexeme->key,lexeme->domain);
            return true;
        }
    }
    for(const auto& rule:data.rules) {
        if(rule.kind!=kind) continue;
        std::vector<std::string> operands(rule.slots.size());
        std::vector<Text> values;
        if(!match(rule,input,0,0,operands,values,parse_history)) continue;
        output={};output.kind=native_message_source::Kind::format;output.original=input;
        output.children.push_back(native_message_source::lookup(
            TextComponent::message_value,rule.source,rule.domain));
        for(const auto position:rule.order) {
            const auto index=static_cast<std::size_t>(position-'0');
            output.syntax.push_back("{"+std::to_string(index)+"}");
            output.children.push_back(values[index]);
        }
        return true;
    }
    // 4E9C00 also generates the actual native conversation sentences used by
    // NPC_SAYS, including its already catalogued constructed phrases.
    if(kind=='#') return history_static_conversation(input,'t',output);
    if(kind=='h' && !input.empty()) {
        // The six 56FE30 date diagnostics print 48A310's complete date.
        // F6510 capitalizes its first ASCII letter before logging; the native
        // date grammar itself is recorded with its original lowercase prefix.
        auto date=input;
        if(date[0]>='A' && date[0]<='Z') date[0]=static_cast<char>(date[0]-'A'+'a');
        if(history_static_conversation(date,'D',output)) {output.original=input;return true;}
    }
    // 4432AB can use the selected base item rather than a glossary label.
    if(kind=='O') return windows_combat_declarations::lexical(input,'i',output);
    return false;
}
native_text_resource::TextSource source(const char* original) {
    ParseSession session;
    const auto english=message_source_utf8(original);
    const auto expression=[&](const Text& value) {
        if(chinese_enabled) {
            std::string translated;
            if(message_project_source(value,true,translated)==Status::unavailable)
                return native_text_resource::original_text(english.c_str());
        }
        return windows_inventory::expression(original,value);
    };
    Text text;
    if(windows_combat_declarations::parse(english,text)) return expression(text);
    if(parse_history(english,'h',text)) return expression(text);
    // A standalone 48E4F0 location may start with the repeated name from
    // 48E420. F6510 capitalizes the record's first ASCII letter; retain both
    // observed spellings and accept precisely that native transformation.
    static const Rule capitalized_named_region{"{0} \"{1}\"","nn",'L',"01",
        "conversation.lexical.geography.format",{""," \"","\""},{0,1}};
    std::vector<std::string> operands(2);std::vector<Text> values;
    if(match(capitalized_named_region,english,0,0,operands,values,history_static_conversation)) {
        auto first=operands[1];
        for(auto& letter:first) {
            if(letter>='a' && letter<='z') letter=static_cast<char>(letter-'a'+'A');
            break;
        }
        if(operands[0]==first) {
            text={};text.kind=native_message_source::Kind::format;text.original=english;
            text.children.push_back(native_message_source::lookup(TextComponent::message_value,
                capitalized_named_region.source,capitalized_named_region.domain));
            for(const auto position:capitalized_named_region.order) {
                text.syntax.push_back("{"+std::string(1,position)+"}");
                text.children.push_back(values[static_cast<std::size_t>(position-'0')]);
            }
            return expression(text);
        }
    }
    // 56FE30 also prints the complete 49C7D0/49B040/55EC00 and 48E4F0
    // geographic results directly. Their grammar contains only the native
    // extracted geographic words and structured location formats.
    if(history_static_conversation(english,'L',text)) return expression(text);
    if(chinese_enabled) {
        std::string translated;
        if(windows_messages::lookup(TextComponent::message_value,english.c_str(),"message.history",translated)==Status::unavailable)
            return native_text_resource::original_text(english.c_str());
    }
    return native_text_resource::from_request({TextComponent::message_value,english.c_str(),"message.history"});
}
}
