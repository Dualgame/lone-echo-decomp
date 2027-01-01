#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include <stddef.h>
namespace NRadEngine { class CCanvasUICS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitCreditsCI {
public:
    ::NRadEngine::CCanvasUICS * ccs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitCreditsCI) == 8, "sizeof NRadEngine::NRadGame::SInitCreditsCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitCreditsCI, ccs) == 0, "offsetof NRadEngine::NRadGame::SInitCreditsCI::ccs");

#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14creditsuics.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/cmath.h"
#include "error/errormacros.h"
#include "error/cerrmsg.h"

namespace NRadEngine {
namespace NRadGame { extern const char *kCredits; }
int NRadGame::CR14CreditsUICS::InitCreditsUICI(NRadGame::SR14CreditsUICI &ci, const NRadGame::SR14CreditsUICD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    NRadGame::SInitCreditsCI &init = *(NRadGame::SInitCreditsCI *)context;
    ci.hself = comphandle;
    ci.dataidx = dataidx;
    ci.hcanvas = init.ccs->Component(compid.actor, kEmptySymbol);
    ci.current = NRadGame::kCredits;
    for (int i = 0, count = (int)ci.freecenter.MaxSize(); i < count; ++i) {
        CFixedStringT<64> str;
        str.SPrintF("line%03d", i);
        CSymbol64 elemname(CSymbol64::CalculateSymbolValue(str.Ascii(), -1, 1, 0xffffffffffffffff, 1));
        ci.freecenter.Enqueue(elemname);
    }
    for (int i = 0, count = (int)ci.freename.MaxSize(); i < count; ++i) {
        CFixedStringT<64> str;
        str.SPrintF("name%03d", i);
        CSymbol64 elemname(CSymbol64::CalculateSymbolValue(str.Ascii(), -1, 1, 0xffffffffffffffff, 1));
        ci.freename.Enqueue(elemname);
    }
    for (int i = 0, count = (int)ci.freetitle.MaxSize(); i < count; ++i) {
        CFixedStringT<64> str;
        str.SPrintF("title%03d", i);
        CSymbol64 elemname(CSymbol64::CalculateSymbolValue(str.Ascii(), -1, 1, 0xffffffffffffffff, 1));
        ci.freetitle.Enqueue(elemname);
    }
    if (!init.ccs->IsComponentValid(ci.hcanvas))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14creditsuics.cpp", 0x157, RAD_SYM("RAD:DATA ERROR"), "Credits component failed to access canvas component on actor '%s'", gamespace->ActorName(compid.actor).String());
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
CR14CreditsUICS::CR14CreditsUICS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(nullptr), components() {
}
}}

namespace NRadEngine { namespace NRadGame {
CR14CreditsUICS::~CR14CreditsUICS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14CreditsUICS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval == 0) {
        SInitCreditsCI init;
        init.ccs = gamespace->GetST()->FindComponentSystem<CCanvasUICS>();
        erval = InitializeComponentsFromData(datatable, components, &CR14CreditsUICS::InitCreditsUICI, &init);
    }
    return erval;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14CreditsUICS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
static const char *kCredits =
    "\n"
    "\n"
    "\n"
    "\n"
    "Ready At Dawn Studios\n"
    "\n"
    "\n"
    "\n"
    "Lone Echo Development Team\n"
    "(Based on Seniority)\n"
    "\n"
    "Ru Weerasuriya|Creative Director / Executive Producer\n"
    "Nathan Phail-Liff|Art Director\n"
    "Garret Foster|Technical Director\n"
    "Dana Jan|Game Director\n"
    "Anthony Vitale|Lead Environment Artist\n"
    "David Neubelt|Multiplayer Lead\n"
    "Marc Turndorf|Director of Operations\n"
    "Chad Verrall|Senior Designer\n"
    "Hisae \"Jo\" Watanabe|Senior Texture Artist\n"
    "James Rosenkranz|Senior Environment Artist\n"
    "Sean Weronko|Lead Character Technical Artist\n"
    "Adam Byrne|Lead Animator\n"
    "Aaron Halstead|Senior Engine Programmer\n"
    "Matt Pettineo|Lead Engine Programmer\n"
    "Shaheed Khan|Senior Systems Designer\n"
    "Daniel Medeiros|Senior Gameplay Programmer\n"
    "Michal Sekowski|Lead Concept Artist\n"
    "Jacob Copenhaver|Lead Gameplay Programmer\n"
    "Kristoffer Clark|Senior Animator\n"
    "Erin McKown|Environment Texture Artist\n"
    "Megan Parks|Senior Environment Texture Artist\n"
    "Brian Merrill|Lead FX Artist\n"
    "Dushyant Agarwal|Lead Lighting Artist\n"
    "Nam Ho|Tools Programmer\n"
    "Quentin Arnold Rezin|Level Designer\n"
    "Joseph Thomas|Gameplay Programmer\n"
    "Scot Andreason|Lead Texture Artist\n"
    "Andrew Gardner|Gameplay Programmer\n"
    "Brandi Andreason|Texture Artist\n"
    "Aaron \"Joe\" Ferfecki|Lead Tools Programmer\n"
    "Kyle Lauing|Gameplay Programmer\n"
    "Ryan Ellis|Gameplay Programmer\n"
    "David Lieu|Environment Artist\n"
    "Peter Tummillo|Gameplay Programmer\n"
    "Stephen Camardella|Senior Animator\n"
    "Scott Murray|Director of Programming\n"
    "Jamie Hayes|Senior Engine Programmer\n"
    "Bryan Ploof|Sound Engineer\n"
    "Anna Nguyen|Producer\n"
    "Robert Duncan|Lead Systems Designer\n"
    "Rob Kim|Senior Animator\n"
    "Matthew Neubelt|Build Engineer\n"
    "Daniel Peteuil|Character Artist\n"
    "Sabra Haskell Goebel|FX Artist\n"
    "Jessica Lucas|Administrative Coordinator\n"
    "Dan Erwin|Senior Animator\n"
    "Filip Krynicki|Gameplay Programmer\n"
    "Alex Salcedo|Producer\n"
    "Tommy Blashaw|Associate Producer\n"
    "Cameron Enfinger|IT Manager\n"
    "David Dunne|Narrative Designer\n"
    "Darryl Taverner|Senior Level Designer\n"
    "Cory Lanham|Narrative Designer\n"
    "Marcelino Huerta|Associate Producer\n"
    "Benjamin Callaway|Engine Programmer\n"
    "Dallas Chavis|Level Designer\n"
    "Heather Howard|Environment Technical Artist\n"
    "Noah Johnson|Tools Programmer\n"
    "Trevor Westphal|Scripter\n"
    "Matthew Cooke|Senior Lighting Artist\n"
    "Brian Roycewicz|Multiplayer Level Designer\n"
    "Christian Viera|QA Tester\n"
    "Dimitri Neron|Concept Artist\n"
    "Matthew Bischoff|Environment Artist\n"
    "Austin Farris|FX Artist\n"
    "Jason Schoonover|Producer\n"
    "David Weaver|QA Tester\n"
    "Jason Wickham|FX Artist\n"
    "James Kruer|QA Tester\n"
    "Andrew Gillespie|Associate Build Engineer\n"
    "Eric Hankins|Systems Designer\n"
    "Taylor Buck|UI Designer\n"
    "Anthony Dickson|QA Tester\n"
    "Anthony Sixto|Senior Concept Artist\n"
    "Joshua Flores|Systems Designer\n"
    "Ryan Jones|Tools Programmer\n"
    "Ian Runnels|Environment Artist\n"
    "Anna Coulter|Community Manager\n"
    "Kyle Kilpatrick|Lead QA Tester\n"
    "Eric Cappello|Sound Designer\n"
    "Skylr Ciolino|QA Tester\n"
    "Ashley Thundercliffe|Environment Artist\n"
    "Rhonda Chan|Environment Artist\n"
    "Samuel Burton|Prop Artist\n"
    "Loren Broach|Senior Prop Artist\n"
    "Kenneth Blossom|IT Help Desk Coordinator\n"
    "Christopher Schmidt|Senior QA Tester\n"
    "Connor Stokes|QA Tester\n"
    "Marc Soskin|Narrative Technical Designer\n"
    "Basiel Korsmit|Senior Tools Programmer\n"
    "Kelly Siska|QA Tester\n"
    "Jeremy Nikolai|Senior Programmer\n"
    "Daniel Sipes|Lead Cinematic Animator\n"
    "\n"
    "\n"
    "Additional Support\n"
    "\n"
    "Andrea Pessino|Chief Technology Officer\n"
    "Jason Hise|Physics Programmer\n"
    "Derek Hise|Design Technical Artist\n"
    "Tony Wu|Systems Designer\n"
    "Matthew Wright|Systems Designer\n"
    "Katelyn Roland|Character Artist\n"
    "Marjan Mahdjoubi|Environment Artist\n"
    "Sean Brinkerhoff|Prop Artist\n"
    "Jonathan Hamel|Lead Designer\n"
    "\n"
    "Brandon Bien|Senior Concept Artist\n"
    "Davison Silva de Carvalho|Senior UI Artist\n"
    "Dmitri Savine|Senior Engine Programmer\n"
    "Evan Whiting|Technical Designer\n"
    "Jason Shum|Senior Animator\n"
    "Mansu Kim|Character Artist\n"
    "Matt Powers|Director of Production\n"
    "Aaron Hamman|Senior Prop Artist\n"
    "Nestor Carpintero|Environment Artist\n"
    "Carsten Rojahn|Senior Sound Designer\n"
    "Nicholas Blasingame|Engine Programmer\n"
    "Peijun Zhou|Tools Programmer\n"
    "Rory McKay|QA Tester\n"
    "Sophie Brennan|Character Technical Designer\n"
    "Jason Tong|QA Tester\n"
    "Victor Sar|IT Help Desk Coordinator\n"
    "\n"
    "\n"
    "Business and Finance\n"
    "\n"
    "Stephen Rubin\n"
    "Paul Sams\n"
    "Mark Almeida\n"
    "Kate Forrester\n"
    "\n"
    "\n"
    "Contractors\n"
    "\n"
    "Ash Thorp|UI Look Development\n"
    "Bruno Williams|UI Artist\n"
    "Ilya Nedyal|Prop Artist\n"
    "Dariusz Drobnica|Prop Artist\n"
    "Max Katsylo|Prop Artist\n"
    "Elimint|Website Development\n"
    "Martin Bergstom|Concept Artist\n"
    "Richard Dumont|Concept Artist\n"
    "Tobi Kwan|Concept Artist\n"
    "Eric Wu|Animator\n"
    "Bryan Silva|Blendshape Artist\n"
    "Lynda Arnold|Tibetan Bowl Performer\n"
    "\n"
    "\n"
    "Voiceover Talent\n"
    "\n"
    "Alice Coulthard|Olivia Rhodes\n"
    "Troy Baker| Jack | Echo Two\n"
    "Liam O'Brien|Apollo | Titan Command | Labor Unit-Series 8\n"
    "Laura Bailey|Hera | Athena | Rescue Pilot\n"
    "Dave Fouquette|MP Announcer | Labor Unit-Series 8\n"
    "\n"
    "\n"
    "Music by Jason Graves\n"
    "\n"
    "\n"
    "Facial Solves by Cubic Motion\n"
    "\n"
    "\n"
    "\n"
    "Oculus Studios\n"
    "\n"
    "Andrew Welch\n"
    "David Yee\n"
    "Jason Rubin\n"
    "Michael Morishita\n"
    "Mike Doran\n"
    "Rade Stojsavljevic\n"
    "Ruth Bram\n"
    "Ryan Rutherford\n"
    "Steve Arnold\n"
    "Tamara Sciamanna\n"
    "\n"
    "\n"
    "\n"
    "Babel QA Testing\n"
    "\n"
    "Amanda Rodrigues\n"
    "Thomas Arthur Mancini\n"
    "Guillaume Favreau\n"
    "Sean Brown\n"
    "Dustyn Beaudoin\n"
    "Melanie Grenier\n"
    "Brad Faucher\n"
    "Carmen Clipston\n"
    "Steve Desroches\n"
    "Philip Mckay\n"
    "\n"
    "\n"
    "\n"
    "Lone Echo Development was possible thanks\n"
    "to the following Tools:\n"
    "\n"
    "AUDIOKINETIC INC. - WWISE\n"
    "Powered by WWISE \251 2006 - 2017 AUDIOKINETIC INC.\n"
    "ALL RIGHTS RESERVED\n"
    "\n"
    "JURY RIG SOFTWARE LIMITED - ELEPHANT\n"
    "ELEPHANT MEMORY MANAGER.\n"
    "PROVIDED BY JURY RIG LTD. \251 2011\n"
    "\n"
    "RAD GAME TOOLS, INC. - OODLE - 1.1.8 OODLE - 1.1.8-PC\n"
    "USES OODLE. COPYRIGHT \251 2008 - 2017.\n"
    "BY RAD GAME TOOLS, INC.\n"
    "\n"
    "SIMPLYGON\n"
    "USES SIMPLYGON\256, COPYRIGHT \251 2012\n"
    "DONYA\256 LABS AB.\n"
    "\n"
    "\n"
    "\n"
    "Echo Babies\n"
    "\n"
    "Amadeo\n"
    "Arielle\n"
    "Boyd\n"
    "Graham\n"
    "Kairi\n"
    "Lincoln\n"
    "Lucas\n"
    "Noah\n"
    "Reese\n"
    "Rosalie\n"
    "\n"
    "\n"
    "\n"
    "Special Thanks\n"
    "\n"
    "David Yee|\n"
    "Jason Rubin|\n"
    "Austin Wintory|\n"
    "Sean Murrin|Takeoff\n"
    "\n"
    "Ready At Dawn would like to thank our spouses,\n"
    "significant others, children, families and friends.\n"
    "We could not have done this without your love and support.\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "";

void CR14CreditsUICS::OnComponentDisabled(SCompactPoolHandle component)
{
    CComponentSystem::OnComponentDisabled(component);
    if (gamespace->LevelName() == RAD_SYM("mnu_master")) {
        SR14CreditsUICI &ci = components.Get(component);
        ci.current = kCredits;
        CSymbol64 name = kEmptySymbol;
        while (ci.updatename.Dequeue(name))
            ci.freename.Enqueue(name);
        while (ci.updatetitle.Dequeue(name))
            ci.freetitle.Enqueue(name);
        while (ci.updatecenter.Dequeue(name))
            ci.freecenter.Enqueue(name);
    }
}
}}

namespace NRadEngine {
extern const float kR14CreditsScrollSpeed;
extern const float kR14CreditsTitleOffset;
void NRadGame::CR14CreditsUICS::Update() {
    CCanvasUICS::MT *canvasui = gamespace->FindComponentSystemMT<CCanvasUICS>();
    if (CGlobal<NRadGame::CR14Game>::Instance()->ShouldForcePause())
        return;
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        NRadGame::SR14CreditsUICI &ci = components.entries[i];
        while (ci.freecenter.Used() > 0) {
            if (*ci.current == 0)
                break;
            unsigned __int64 linelen = CSysString::IndexOf(ci.current, '\n', 1, 0);
            unsigned __int64 namelen = CSysString::IndexOf(ci.current, '|', 1, 0);
            namelen = CMath::Min(namelen, linelen);
            if (linelen == (unsigned __int64)-1)
                break;
            CSymbol64 name = kEmptySymbol;
            if (!ci.freename.Dequeue(name))
                break;
            CSymbol64 center = kEmptySymbol;
            if (!ci.freecenter.Dequeue(center))
                break;
            CSymbol64 title = kEmptySymbol;
            if (!ci.freetitle.Dequeue(title))
                break;
            RAD_ASSERT(name != kEmptySymbol);
            RAD_ASSERT(center != kEmptySymbol);
            RAD_ASSERT(title != kEmptySymbol);
            CFixedStringT<64> strline;
            strline.Append(ci.current, linelen);
            if (linelen == namelen) {
                canvasui->SetText(ci.hcanvas, center, strline.Ascii());
                canvasui->SetText(ci.hcanvas, name, "");
                canvasui->SetText(ci.hcanvas, title, "");
            } else {
                canvasui->SetText(ci.hcanvas, center, "");
                canvasui->SetText(ci.hcanvas, name, strline.SubString(0, namelen).Ascii());
                canvasui->SetText(ci.hcanvas, title, strline.SubString(namelen + 1, linelen).Ascii());
            }
            ci.updatename.Enqueue(name);
            ci.updatecenter.Enqueue(center);
            ci.updatetitle.Enqueue(title);
            ci.current += linelen + 1;
            C3Vector npos = canvasui->ElementPosition(ci.hcanvas, name, (EUICoordinateSpace)0);
            C3Vector tpos = canvasui->ElementPosition(ci.hcanvas, title, (EUICoordinateSpace)0);
            C3Vector cpos = canvasui->ElementPosition(ci.hcanvas, center, (EUICoordinateSpace)0);
            npos.y = (float)canvasui->ResolutionHeight(ci.hcanvas);
            tpos.y = (float)canvasui->ResolutionHeight(ci.hcanvas) + kR14CreditsTitleOffset;
            cpos.y = (float)canvasui->ResolutionHeight(ci.hcanvas);
            canvasui->SetElementPosition(ci.hcanvas, name, npos, (EUICoordinateSpace)0);
            canvasui->SetElementPosition(ci.hcanvas, title, tpos, (EUICoordinateSpace)0);
            canvasui->SetElementPosition(ci.hcanvas, center, cpos, (EUICoordinateSpace)0);
        }
        if (!ci.updatename.IsEmpty()) {
            unsigned int it = ci.updatename.GetFirstIndex();
            if (it != 0xffffffff) {
                CSymbol64 name = ci.updatename.GetEntry(it);
                C3Vector npos = canvasui->ElementPosition(ci.hcanvas, name, (EUICoordinateSpace)0);
                C2Vector pos(npos.x, npos.y);
                pos.y -= gamespace->Clock()->TimeDelta() * kR14CreditsScrollSpeed;
                while (it != 0xffffffff) {
                    name = ci.updatename.GetEntry(it);
                    canvasui->SetElementPosition(ci.hcanvas, name, pos, (EUICoordinateSpace)0);
                    C2Vector size = canvasui->ElementSize(ci.hcanvas, name, (EUICoordinateSpace)0);
                    pos.y += size.y;
                    it = ci.updatename.GetNextIndex(it);
                }
            }
        }
        if (!ci.updatecenter.IsEmpty()) {
            unsigned int it = ci.updatecenter.GetFirstIndex();
            if (it != 0xffffffff) {
                CSymbol64 center = ci.updatecenter.GetEntry(it);
                C3Vector cpos = canvasui->ElementPosition(ci.hcanvas, center, (EUICoordinateSpace)0);
                C2Vector pos(cpos.x, cpos.y);
                pos.y -= gamespace->Clock()->TimeDelta() * kR14CreditsScrollSpeed;
                while (it != 0xffffffff) {
                    center = ci.updatecenter.GetEntry(it);
                    canvasui->SetElementPosition(ci.hcanvas, center, pos, (EUICoordinateSpace)0);
                    C2Vector size = canvasui->ElementSize(ci.hcanvas, center, (EUICoordinateSpace)0);
                    pos.y += size.y;
                    it = ci.updatecenter.GetNextIndex(it);
                }
            }
        }
        if (!ci.updatetitle.IsEmpty()) {
            unsigned int it = ci.updatetitle.GetFirstIndex();
            if (it != 0xffffffff) {
                CSymbol64 title = ci.updatetitle.GetEntry(it);
                C3Vector tpos = canvasui->ElementPosition(ci.hcanvas, title, (EUICoordinateSpace)0);
                C2Vector pos(tpos.x, tpos.y);
                pos.y -= gamespace->Clock()->TimeDelta() * kR14CreditsScrollSpeed;
                while (it != 0xffffffff) {
                    title = ci.updatetitle.GetEntry(it);
                    canvasui->SetElementPosition(ci.hcanvas, title, pos, (EUICoordinateSpace)0);
                    C2Vector size = canvasui->ElementSize(ci.hcanvas, title, (EUICoordinateSpace)0);
                    pos.y += size.y;
                    it = ci.updatetitle.GetNextIndex(it);
                }
            }
        }
        while (!ci.updatename.IsEmpty()) {
            CSymbol64 name = ci.updatename.GetFirst();
            CSymbol64 title = ci.updatetitle.GetFirst();
            CSymbol64 center = ci.updatecenter.GetFirst();
            C3Vector npos = canvasui->ElementPosition(ci.hcanvas, name, (EUICoordinateSpace)0);
            C2Vector size = canvasui->ElementSize(ci.hcanvas, name, (EUICoordinateSpace)0);
            if (npos.y + size.y > -10.0f)
                break;
            ci.updatename.Dequeue();
            ci.updatetitle.Dequeue();
            ci.updatecenter.Dequeue();
            ci.freename.Enqueue(name);
            ci.freetitle.Enqueue(title);
            ci.freecenter.Enqueue(center);
            if (ci.updatename.Used() == 0)
                EmitCompleted(ci.hself);
        }
    }
}
}
