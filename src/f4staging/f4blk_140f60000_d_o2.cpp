// src/f4staging/f4blk_140f60000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include <stdlib.h>
#include <string.h>
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140f6d010
namespace f4m_140f6d010 {
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202();
	virtual void V203();
};



unsigned char FUN_140f6d010(void*, Arg1* apArg1)
{
	apArg1->V203();
	return 1;
}
}   // namespace f4m_140f6d010

// @f4 0x140f6d110
namespace f4m_140f6d110 {
class Actor;

class BSFixedString;

class StopMountCameraHandler;

// src: reasoned layout from this function: the actor's state interface at +0x128 (slot 36 its state, slot 35 sets one)
class MountCameraActorState {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35(uint32_t value);
    virtual int32_t v36();
};

// src: RTTI (.?AVActor@@); fields from this function
struct MountCameraActorView {
    uint8_t unk000[0x128];
    MountCameraActorState state;   // 128
    uint8_t unk130[0x1d0];
    void* unk300;                  // 300 (the mount data)
};

int32_t FUN_140db8920(Actor* actor);                       // a count for the actor
void FUN_140e749c0(void* mount, Actor* actor, uint32_t flags);  // the mount's stop
void FUN_140f1d170(Actor* actor);                          // the final actor update

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (StopMountCameraHandler). For an actor in state 4, stops the mount (with at most one of the counted things) or
// sets state 0; then runs the final update and reports the event handled.
bool ExecuteHandler(StopMountCameraHandler* handler, Actor& actor, const BSFixedString& tag)
{
    MountCameraActorView* view = reinterpret_cast<MountCameraActorView*>(&actor);
    if (view->state.v36() == 4) {
        void* mount = view->unk300;
        if (mount && FUN_140db8920(&actor) <= 1) {
            FUN_140e749c0(mount, &actor, 0);
        } else {
            view->state.v35(0);
        }
    }
    FUN_140f1d170(&actor);
    return true;
}
}   // namespace f4m_140f6d110

// @f4 0x140f6d1a0
namespace f4m_140f6d1a0 {
class AIProcess;
class Actor;
class RefrInteraction;
enum SIT_SLEEP_STATE {};
class TESObjectREFR;
bool FUN_140f6d1a0(uint8_t *self,uint8_t *a1,uint8_t *a2);
class AIProcess {
public:
    void SetSitSleepState(Actor *, SIT_SLEEP_STATE);
};
class RefrInteraction {
public:
    static void BeginInteractionFinalize(TESObjectREFR &);
};

extern uint8_t * DAT_1459d7608;
uint8_t * FUN_140411410(uint8_t *, uint8_t *);
void FUN_140811bc0(uint8_t *, uint8_t);
int FUN_140db8920(uint8_t *);

bool FUN_140f6d1a0(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint8_t *this_00;
    uint8_t *v1;
    int v2;
    uint64_t home_10;

    v2 = (*(int (**)(uint8_t *))(*(int64_t *)(a1 + 0x128) + 0x120))(a1 + 0x128);
    if (v2 != 2) goto LAB_140f6d218;
    this_00 = *(uint8_t **)(a1 + 0x300);
    if (this_00 != (uint8_t *)0x0) {
        v2 = FUN_140db8920(a1);
        if (1 < v2) goto LAB_140f6d1f7;
        ((AIProcess *)(this_00))->SetSitSleepState((Actor *)(a1), (SIT_SLEEP_STATE)(3));
    }
    else {
LAB_140f6d1f7:
        (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)(a1 + 0x128) + 0x118))(a1 + 0x128,3);
    }
    RefrInteraction::BeginInteractionFinalize(*(TESObjectREFR *)((uint8_t *)a1));
LAB_140f6d218:
    v1 = DAT_1459d7608;
    FUN_140811bc0(v1,(uint8_t)((FUN_140411410((uint8_t *)a1,(uint8_t *)(&home_10)))));
    return true;
}
}   // namespace f4m_140f6d1a0

// @f4 0x140f6d250
namespace f4m_140f6d250 {
void ShakeCamera(float afStrength, const NiPoint3& arPosition, float afDuration, float afFrequency);

extern const float DAT_142c48d60;   // 1.0

// src: PC_PDB_2019 (CameraShakeHandler: an animation event handler)
class CameraShakeHandler
{
public:
    virtual ~CameraShakeHandler();

protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// Shakes the camera at the actor for an event payload "strength[,duration[,frequency]]".
// src: PC_PDB_2019 0x140f6d250
bool CameraShakeHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    if (arPayload.QLength())
    {
        const float fStrength = static_cast<float>(atof(arPayload.QString()));
        float fDuration = 0.0f;
        float fFrequency = DAT_142c48d60;
        const char* pDuration = strchr(arPayload.QString(), ',');
        if (pDuration)
        {
            ++pDuration;
            fDuration = static_cast<float>(atof(pDuration));
            const char* pFrequency = strchr(pDuration, ',');
            if (pFrequency)
                fFrequency = static_cast<float>(atof(pFrequency + 1));
        }
        if (fStrength > 0.0f)
            ShakeCamera(fStrength, arActor.data.Location, fDuration, fFrequency);
    }
    return true;
}
}   // namespace f4m_140f6d250

// @f4 0x140f6d360
namespace f4m_140f6d360 {
class KillMoveStartHandler;

bool FUN_140f6d360(const KillMoveStartHandler*)
{
    return true;
}
}   // namespace f4m_140f6d360

// @f4 0x140f6d370
namespace f4m_140f6d370 {
class Actor;

class BSFixedString;

class KillMoveEndHandler;

void FUN_140e03d80(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (KillMoveEndHandler). The animation-event handler calls FUN_140e03d80 on the actor and reports the event handled.
bool ExecuteHandler(KillMoveEndHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140e03d80(&actor);
    return true;
}
}   // namespace f4m_140f6d370

// @f4 0x140f6d390
namespace f4m_140f6d390 {
class Actor;

class BSFixedString;

class DeathEmoteHandler;

// src: RTTI (.?AVActor@@); fields from this function
struct DeathEmoteHandlerActorView {
    uint8_t unk000[0x300];
    void* unk300;   // 300
};

void FUN_140e3a750(void* value);   // the handling of the actor's +0x300 object

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (DeathEmoteHandler). Runs
// FUN_140e3a750 on the actor's +0x300 object when it has one and reports the event handled.
bool ExecuteHandler(DeathEmoteHandler* handler, Actor& actor, const BSFixedString& tag)
{
    void* value = reinterpret_cast<DeathEmoteHandlerActorView*>(&actor)->unk300;
    if (value) {
        FUN_140e3a750(value);
    }
    return true;
}
}   // namespace f4m_140f6d390

// @f4 0x140f6d910
namespace f4m_140f6d910 {
class bhkWorld;

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

struct Reference_140f6d910
{
    char pad00[0xb8];
    TESObjectCELL* cell;            // 0xb8
};

struct Ragdoll_140f6d910;

extern void* DAT_145ac64f0;

Ragdoll_140f6d910* FUN_140d6fd00(Reference_140f6d910* ref);
void FUN_140d5a190(void* manager, Ragdoll_140f6d910* ragdoll);

class RemoveRagdollHandler
{
public:
    virtual void v0();
    virtual bool FUN_140f6d910(Reference_140f6d910* ref);
};

bool RemoveRagdollHandler::FUN_140f6d910(Reference_140f6d910* ref)
{
    TESObjectCELL* cell = ref->cell;
    bhkWorld* world = cell ? cell->GetHavokWorld() : 0;
    Ragdoll_140f6d910* ragdoll = FUN_140d6fd00(ref);
    if (world && ragdoll)
        FUN_140d5a190(DAT_145ac64f0, ragdoll);
    return true;
}
}   // namespace f4m_140f6d910

// @f4 0x140f6dce0
namespace f4m_140f6dce0 {
class Actor;

class BSFixedString;

class GetUpStartHandler;

bool FUN_140f70850(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (GetUpStartHandler). The animation-event handler returns what FUN_140f70850 reports for the actor.
bool ExecuteHandler(GetUpStartHandler* handler, Actor& actor, const BSFixedString& tag)
{
    return FUN_140f70850(&actor);
}
}   // namespace f4m_140f6dce0

// @f4 0x140f6dcf0
namespace f4m_140f6dcf0 {
class Actor;

class BSFixedString;

class GetUpEndHandler;

bool FUN_140f70ad0(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (GetUpEndHandler). The animation-event handler returns what FUN_140f70ad0 reports for the actor.
bool ExecuteHandler(GetUpEndHandler* handler, Actor& actor, const BSFixedString& tag)
{
    return FUN_140f70ad0(&actor);
}
}   // namespace f4m_140f6dcf0

// @f4 0x140f6dd00
namespace f4m_140f6dd00 {
struct Result0;
struct Arg2;

struct Result0
{
	unsigned __int64 u0;
};

struct Arg2
{
	unsigned __int64 u0;
};

Result0* FUN_14161b710();
unsigned char FUN_140f70ad0(unsigned __int64);

unsigned char FUN_140f6dd00(void*, unsigned __int64 auiArg1, Arg2* apArg2)
{
	Result0* r0 = FUN_14161b710();
	if (apArg2->u0 == r0->u0)
	{
	return FUN_140f70ad0(auiArg1);

	}
	return 1;
}
}   // namespace f4m_140f6dd00

// @f4 0x140f6ddc0
namespace f4m_140f6ddc0 {
class NiAVObject;
class NiTransform;
struct HandleRefObject_140f6ddc0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR
{
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual NiAVObject* Get3D();
    char pad[0x18];
    HandleRefObject_140f6ddc0 handleRefObject;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* ptr;
};

struct Actor : TESObjectREFR
{
    char pad2[0x300 - 0x30];
    void* pCurrentProcess;
};

uint32_t* AIProcess_GetCurrentFurnitureHandle(void* process, uint32_t* out);
bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);
class BSUtilities { public: static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool a, bool b); };
namespace TESObjectREFRSync { bool Add(TESObjectREFR* a, TESObjectREFR* b, NiAVObject* c, const NiTransform& t, bool flag); }
extern NiTransform DAT_145c08db0;

class NPCAttachHandler
{
public:
    virtual void v0();
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6ddc0
bool NPCAttachHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    uint32_t tmp;
    uint32_t* handle = AIProcess_GetCurrentFurnitureHandle(arActor.pCurrentProcess, &tmp);
    SmartPtr_14000ac90 spfurniture;
    spfurniture.ptr = 0;
    ResolveHandle_14000ac90(handle, spfurniture);
    TESObjectREFR* furn = spfurniture.ptr;
    if (furn)
    {
        NiAVObject* root = furn->Get3D();
        if (root)
        {
            NiAVObject* node = BSUtilities::GetObjectByName(root, arPayload, true, true);
            if (node)
                TESObjectREFRSync::Add(&arActor, furn, node, DAT_145c08db0, true);
        }
        HandleRefObject_140f6ddc0* o = &furn->handleRefObject;
        if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return true;
}
}   // namespace f4m_140f6ddc0

// @f4 0x140f6de80
namespace f4m_140f6de80 {
class Actor;

class BSFixedString;

class NPCDetachHandler;

void FUN_140487570(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (NPCDetachHandler). The animation-event handler calls FUN_140487570 on the actor and reports the event handled.
bool ExecuteHandler(NPCDetachHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140487570(&actor);
    return true;
}
}   // namespace f4m_140f6de80

// @f4 0x140f6dea0
namespace f4m_140f6dea0 {
extern void* DAT_145ac64f0;
void FUN_140d5ab40(void* manager, void* argument, bool flag);

bool FUN_140f6dea0(void* unused, void* argument)
{
    FUN_140d5ab40(DAT_145ac64f0, argument, true);
    return true;
}
}   // namespace f4m_140f6dea0

// @f4 0x140f6dec0
namespace f4m_140f6dec0 {
class Actor;

class BSFixedString;

class DisableCharacterBumperHandler;

class HandlerTargetManager;
extern HandlerTargetManager* DAT_145ac64f0;                                        // the manager told about the actor
void FUN_140d5ab40(HandlerTargetManager* manager, Actor* actor, uint32_t flags);     // hands the actor to it

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI (DisableCharacterBumperHandler). Hands
// the actor to DAT_145ac64f0 through FUN_140d5ab40 and reports the event handled.
bool ExecuteHandler(DisableCharacterBumperHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d5ab40(DAT_145ac64f0, &actor, 0);
    return true;
}
}   // namespace f4m_140f6dec0

// @f4 0x140f6dee0
namespace f4m_140f6dee0 {
class Actor;

class BSFixedString;

class EnableCollisionHandler;

void FUN_140d73a20(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (EnableCollisionHandler). The animation-event handler calls FUN_140d73a20 on the actor and reports the event handled.
bool ExecuteHandler(EnableCollisionHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d73a20(&actor);
    return true;
}
}   // namespace f4m_140f6dee0

// @f4 0x140f6df00
namespace f4m_140f6df00 {
class Actor;

class BSFixedString;

class DisableCollisionHandler;

void FUN_140d73ab0(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (DisableCollisionHandler). The animation-event handler calls FUN_140d73ab0 on the actor and reports the event handled.
bool ExecuteHandler(DisableCollisionHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d73ab0(&actor);
    return true;
}
}   // namespace f4m_140f6df00

// @f4 0x140f6df20
namespace f4m_140f6df20 {
class Actor;

class BSFixedString;

class StartFloatingHandler;

void FUN_140d73b40(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (StartFloatingHandler). The animation-event handler calls FUN_140d73b40 on the actor and reports the event handled.
bool ExecuteHandler(StartFloatingHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d73b40(&actor);
    return true;
}
}   // namespace f4m_140f6df20

// @f4 0x140f6df40
namespace f4m_140f6df40 {
class Actor;

class BSFixedString;

class StopFloatingHandler;

void FUN_140d73b80(Actor* actor);

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (StopFloatingHandler). The animation-event handler calls FUN_140d73b80 on the actor and reports the event handled.
bool ExecuteHandler(StopFloatingHandler* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140d73b80(&actor);
    return true;
}
}   // namespace f4m_140f6df40

// @f4 0x140f6df60
namespace f4m_140f6df60 {
// A named entry returned by the animation-object lookup. The byte at 0x1a is
// the object's type tag.
struct AnimObjectEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t type;
};

AnimObjectEntry* FUN_140152d40(void* name);
uint32_t* FUN_140411410(void* actor, uint32_t* id);
void FUN_140f8cce0(void* database, uint32_t* id, AnimObjectEntry* entry);
void FUN_141b42170(void* name);

extern void* DAT_1459d75c0;

// AnimationObjectLoadHandler, virtual function slot 1.  src: RTTI
class AnimationObjectLoadHandler {
public:
    bool FUN_140f6df60(void* actor, void* name);
};

// Resolves an animation object by name and, when it is one, registers it with
// the object database. The handler reports success in every case.
bool AnimationObjectLoadHandler::FUN_140f6df60(void* actor, void* name)
{
    AnimObjectEntry* entry = FUN_140152d40(name);
    if (entry && entry->type == 0x56) {
        uint32_t id;
        void* database = DAT_1459d75c0;
        FUN_140f8cce0(database, FUN_140411410(actor, &id), entry);
        return true;
    }
    FUN_141b42170(name);
    return true;
}
}   // namespace f4m_140f6df60

// @f4 0x140f6dfe0
namespace f4m_140f6dfe0 {
class Actor;
class BSFixedString;
class AnimationObjectDrawHandler;

// src: modding community (ObjectRefHandle: a 32-bit handle, returned through the caller's buffer)
struct AnimObjectRefHandle {
    uint32_t value;

    AnimObjectRefHandle(const AnimObjectRefHandle& other) : value(other.value) {}
};

// src: reasoned layout from this function: a form (its type byte at +0x1A; 0x56 is an animation object)
struct AnimObjectForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: modding community (TESObjectREFR::GetHandle, called on the actor)
class AnimObjectActorView {
public:
    AnimObjectRefHandle FUN_140411410();
};

// src: reasoned layout: the manager that loads animation objects for actors
class AnimObjectManager {
public:
    void FUN_140f8cfb0(const AnimObjectRefHandle& actor, AnimObjectForm* object);  // draws the object for the actor
};

extern AnimObjectManager* DAT_1459d75c0;

AnimObjectForm* FUN_140152d40(const BSFixedString& editorID);  // the form with that editor ID
void FUN_141b42170(const BSFixedString& text);                // reports an unknown animation object

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AnimationObjectDrawHandler). Draws the animation object named by the event's tag for the actor, or reports it.
bool ExecuteHandler(AnimationObjectDrawHandler* handler, Actor& actor, const BSFixedString& tag)
{
    AnimObjectForm* object = FUN_140152d40(tag);
    if (object && object->formType == 0x56) {
        AnimObjectManager* manager = DAT_1459d75c0;
        manager->FUN_140f8cfb0(reinterpret_cast<AnimObjectActorView&>(actor).FUN_140411410(), object);
    } else {
        FUN_141b42170(tag);
    }
    return true;
}
}   // namespace f4m_140f6dfe0
