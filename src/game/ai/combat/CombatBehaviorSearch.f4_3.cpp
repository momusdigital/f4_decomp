// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "MemoryManager.h"
#include <new>
#include "shared/CombatRange.h"
#include "types/CombatGroup.h"
#include "types/CombatSearchLocation.h"

// @f4 0x1411994d0  game/ai/combat/CombatBehaviorSearch.cpp:1248
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorSearchTakeCover_Enter {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// Movement state slot 16 returns the vertical aiming offset as a float.
class IMovementState {
public:
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual float GetHeight() const;
};
// The movement interface follows both base objects. Its height query returns a float.
struct ActorMovementView {
    TESObjectREFR reference;
    MagicTarget magic;
    IMovementState movement;
};
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(T *p) : ptr(p) {
        if (ptr)
            ptr->IncRefCount();
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) { handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits; }
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};

class CombatController {
public:
    CombatGroup *GetGroup() const { return pCombatGroup; }
    char state[0x40];
    CombatGroup *pCombatGroup;
    char state2[0x68 - 0x48];
    ActorHandle hAttacker, hTarget;
    char updateState[0x178 - 0x70];
    Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
    CombatController *GetCombatController() const { return pCombatController; }
    char state[0x68];
    CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

extern const NiPoint3 NiPoint3_ZERO;
extern const float real_ff7fffff;
template <class T> class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT(T f = 0) : Flags(f) {}
    bool IsClear(unsigned bit) const { return (unsigned char)~((unsigned)Flags >> bit) & 1; }
};
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm *pSpace;
    BGSWorldLocation() : Point(NiPoint3_ZERO), pSpace(0) {}
};
class CombatSearchLocation {
public:
    BGSWorldLocation WorldLoc;
    ActorHandle hActor;
    int eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    CombatFlagsT<int> Flags;
    CombatSearchLocation() { fTimeStamp.fTimeStamp = real_ff7fffff; }
};
class CombatCoverSearchData {
public:
    char data[0x78];
    CombatCoverSearchData(CombatController *, CombatFlagsT<int>, const CombatRange &, const CombatRange &);
    ~CombatCoverSearchData();
};
class CombatCoverSearch : public NiRefObject {
public:
    using NiRefObject::DeleteThis;
    char data0[0x4];
    unsigned uiFlags;
    char data1[0x4c - 0x18];
    NiPoint3 location;
    NiPoint3 offset;
    char data2[0x178 - 0x64];
    CombatCoverSearch(const CombatCoverSearchData &);
};
template <> inline NiPointer<CombatCoverSearch>::~NiPointer() {
    if (ptr && !_InterlockedDecrement(reinterpret_cast<long *>(&ptr->m_uiRefCount)))
        ptr->DeleteThis();
}
class CombatCoverSearchResult : public NiRefObject {
public:
    char data[0x20 - 0x10];
    CombatCoverSearchResult(CombatCoverSearch *);
};
// The constructor takes this three-float record by address.
struct Point3 : NiPoint3 {
    Point3(float px, float py, float pz) {
        z = pz;
        x = px;
        y = py;
    }
};
class CombatAimController : public NiRefObject {
public:
    char data0[0x34 - 0x10];
    CombatFlagsT<int> Flags;
    AITimer UpdateTimer;
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void CheckExactAim();
    virtual void GetTargetLocation();
    virtual void Update();
    CombatAimController(void *, unsigned, const Point3 *);
};

class CombatPath : public NiRefObject {
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Update();
    virtual void Queue();
};
class CombatNavmeshSearch;
class CombatPathingGoalPolicyFindCover {
public:
    CombatNavmeshSearch* pReserved;
    NiPointer<CombatCoverSearch> spCoverSearch;
    CombatPathingGoalPolicyFindCover(CombatCoverSearch *s) : pReserved(0), spCoverSearch(s) {}
};
extern CombatPath *CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindCover(Actor *, const CombatPathingGoalPolicyFindCover &, CombatFlagsT<__int64>);
extern void CombatPath_SetSearchRadius(CombatPath *, float);
extern bool Actor_CanUseCover(const Actor *);
extern bool CombatGroup_FindSearchLocation(const CombatGroup *, Actor *, unsigned, CombatSearchLocation &, float, float);
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *);
extern float AITimer_fTimer;
extern const float fCombatSearchTakeCoverReactionTime_uValue_str, real_7f7fffff, fCombatSearchTakeCoverSearchDistance_uValue_str;
extern CombatRange CombatRange_INFINITE_RANGE;

template <class T> inline void *AllocateObject() {
    return MemoryManager::Instance().Allocate(sizeof(T), 0, false);
}

class CombatCoverLocation;
class CombatBehaviorSearchTakeCover {
public:
    NiPointer<CombatPath> spPath;
    NiPointer<CombatCoverSearch> spCoverSearch;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatAimController> spAimController;
    AITimer WaitTimer;
    void Enter();
};

// src: PC_PDB_2019 0x1411994d0
void CombatBehaviorSearchTakeCover::Enter() {
    CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandle(controller->hAttacker)));
    Actor *attacker = spattacker.actor;
    CombatSearchLocation searchLocation;
    if (Actor_CanUseCover(attacker) &&
        CombatGroup_FindSearchLocation(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetGroup(), attacker, 3, searchLocation,
                      AITimer_fTimer - fCombatSearchTakeCoverReactionTime_uValue_str, real_7f7fffff) &&
        searchLocation.eType == ::CombatSearchLocation::ATTACK_LOCATION) {
        CombatController *targetController = CombatBehaviorController_pCurrentThread->pController->pCombatController;
        ActorRef sptarget(ActorSource(targetController->spCachedTarget, ActorHandle(targetController->hTarget)));
        spCoverSearch = new (AllocateObject<CombatCoverSearch>()) CombatCoverSearch(
            CombatCoverSearchData(CombatBehaviorController_pCurrentThread->pController->pCombatController, 6, CombatRange_INFINITE_RANGE, CombatRange_INFINITE_RANGE));
        CombatCoverSearch *cs = spCoverSearch.ptr;
        cs->offset += searchLocation.WorldLoc.Point - cs->location;
        cs->location = searchLocation.WorldLoc.Point;
        cs->uiFlags |= 0x40000;
        spCoverSearchResult =
            new (AllocateObject<CombatCoverSearchResult>()) CombatCoverSearchResult(spCoverSearch.ptr);
        {
            CombatPathingGoalPolicyFindCover goal(spCoverSearch.ptr);
            spPath = CombatPathUtilities_CreateGenericPath_CombatPathingGoalPolicyFindCover(attacker, goal, CombatFlagsT<__int64>(0x407));
        }
        CombatPath_SetSearchRadius(spPath.ptr, fCombatSearchTakeCoverSearchDistance_uValue_str);
        spPath.ptr->Queue();
        CombatAimController *aim = 0;
        void *mem = AllocateObject<CombatAimController>();
        if (mem) {
            float height = reinterpret_cast<const ActorMovementView *>(attacker)->movement.GetHeight();

            CombatCoverSearch *cover = spCoverSearch.ptr;
            Point3 point(cover->location.x, cover->location.y, height + cover->location.z);
            aim = new (mem) CombatAimController(CombatBehaviorController_pCurrentThread->pController->GetCombatController(), 3, &point);
        }
        spAimController = aim;
        CombatAimController *a = spAimController.ptr;
        if (AITimer_fTimer - a->UpdateTimer.fStartTime >= a->UpdateTimer.fTargetTime && a->Flags.IsClear(1))
            a->Update();
    } else {
        CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(thread, true);
        CombatBehaviorThread_Ascend(thread);
    }
}
}   // namespace ns_CombatBehaviorSearchTakeCover_Enter
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
