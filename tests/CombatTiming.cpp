#include "../src/Game/Component/Player/ConcretePlayerCharacter/CombatTiming.hpp"
using namespace CombatTiming;

static_assert(ConnectAt(1.f,1.f,true)==0.42f, "Boss without a marker");
static_assert(ConnectAt(1.f,1.f,false)==1.f, "Original roster");
static_assert(ConnectAt(0.65f,1.f,true)==0.65f, "Explicit marker");
static_assert(ConnectAt(0.f,2.f,true)==0.84f, "Missing marker");
static_assert(!Landed(true,2.f,0.12f), "Rising despite stale contact");
static_assert(!Landed(false,-2.f,0.12f), "Descending above ground");
static_assert(!Landed(true,-2.f,0.02f), "First physics frame");
static_assert(Landed(true,-2.f,0.12f), "Touchdown while descending");
static_assert(!AirFinished(false,0.80f,1.30f,1.15f), "Usagi long airborne attack");
static_assert(!AirFinished(false,0.09f,0.47f,1.15f), "Hun resumed");
static_assert(AirFinished(true,0.42f,0.47f,1.15f), "Hun clip complete");
static_assert(AirFinished(false,0.62f,0.47f,1.15f), "Stalled clip safety");
static_assert(AirFinished(false,0.76f,0.f,0.f), "Invalid clip");

#include "../src/Game/Component/Enemy/AllyMelee.hpp"
static_assert(!AirFinished(true,0.42f,0.47f,1.15f,true), "F2 above ground");
static_assert(!AirFinished(true,1.2f,0.47f,1.15f,true), "Hun falling from platform");
static_assert(AllyMelee::CanStrike(2.25f,0.1f,0.2f), "In reach");
static_assert(!AllyMelee::CanStrike(4.f,0.f,0.f), "Out of reach");
static_assert(!AllyMelee::CanStrike(1.f,-1.2f,0.f), "Different floors");
static_assert(!AllyMelee::CanStrike(1.f,0.f,3.14f), "Behind");

static_assert(MovingConnect(.42f,1.f)==.8f, "Buffer early taps");
static_assert(MovingConnect(.91f,1.f)==.91f, "Retain late marker");
static_assert(!RushTarget(1.f,-1.f,0.f), "Behind");
static_assert(!RushTarget(1.f,1.f,2.f), "Above");
static_assert(RushTarget(4.f,2.f,0.f), "Visible ahead");
static_assert(RushTime(.8f,1.1f,18.f)==0.f, "No overshoot");
static_assert(RushTime(20.f,1.1f,18.f)==.65f, "Rush cap");
static_assert(!RecoveryExpired(.3f,.6f), "Recovery in progress");
static_assert(RecoveryExpired(1.f,0.f), "Missing recovery clip");

#include "../src/Game/System/Texture/DetailFilter.hpp"
struct Pixel { unsigned char red,green,blue,alpha; };
constexpr Pixel solid = {200,40,120,255}, clear = {0,0,0,0};
static_assert(DetailFilter::Quarter(solid,solid,solid,solid).red==200, "Flat color");
static_assert(DetailFilter::Quarter(solid,clear,clear,clear).red==200, "Alpha edge");
static_assert(DetailFilter::Quarter(clear,clear,clear,clear).alpha==0, "Empty pixel");

static_assert(!RunningStrike(.05f, 4.f), "Direction tap");
static_assert(!RunningStrike(2.f, .01f), "Blocked by wall");
static_assert(!RunningStrike(.5f, 3.9f), "Short step");
static_assert(RunningStrike(.31f, 4.1f), "Sustained approach");
static_assert(AirHitActive(.04f,.06f,1.f,false), "Playback controls moving attack");
static_assert(!AirHitActive(.8f,.9f,1.f,false), "End window follows accelerated playback");
static_assert(AirHitActive(.1f,0.f,.5f,true), "Paused plunge retains its time window");

static_assert(ComboConnect(.42f,1.f)==.62f,"Do not cancel at the default before contact");
static_assert(ComboConnect(.80f,1.f)==.80f,"Keep the late authored marker");
