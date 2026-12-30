// Functions of game/ai/combat/CombatBehaviorRangedGun in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include <xmmintrin.h>
#include "types/CombatState.h"
#include "types/CombatBehaviorThread.h"
#include "types/CombatBehaviorController.h"

// @f4 0x140891990  game/ai/combat/CombatBehaviorRangedGun.cpp:883
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};
static inline NiPoint3 Unpack(PackedFloat4 v) {
    NiPoint3 result;
    _mm_store_ss(&result.x, v);
    _mm_store_ss(&result.y, _mm_shuffle_ps(v, v, 0x55));
    _mm_store_ss(&result.z, _mm_shuffle_ps(v, v, 0xaa));
    return result;
}
static inline NiPoint3 Translate(const NiPoint3A &origin, const NiPoint3 &offset) {
    __declspec(align(16)) NiPoint3A delta(offset);
    return Unpack(_mm_add_ps(_mm_load_ps(&origin.x), _mm_load_ps(&delta.x)));
}
// The result buffer for the cross product follows the receiver and precedes the other vector.
extern NiPoint3 &NiPoint3_UnitCross(const NiPoint3 *, NiPoint3 *, const NiPoint3 &);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor *>(entry.pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
// Each lookup reads a separate copy of the controller handle.
struct ActorHandleCopy : ActorHandle {
    ActorHandleCopy(const ActorHandle &h) { iBits = h.iBits; }
    ActorHandleCopy(const ActorHandleCopy &h) { iBits = h.iBits; }
};
struct ActorSource {
    Actor *direct;
    ActorHandleCopy handle;
    ActorSource(Actor *a, const ActorHandle &h) : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
            actor = held;
        } else
            actor = source.direct;
    }
};

class CombatController {
  public:
    char state[0x48];
    CombatState *pCombatState;
    char handles[0x18];
    ActorHandle hAttacker, hTarget;
    char other[0x178 - 0x70];
    Actor *spCachedAttacker;
    Actor *spCachedTarget;
};
struct ResourceUser {
    unsigned priority;
    CombatBehaviorThread *thread;
};
class CombatBehaviorResource : public NiRefObject {
  public:
    char state[0x30];
    struct UserArray : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        const ResourceUser &operator[](unsigned i) const { return static_cast<const ResourceUser *>(data)[i]; }
        const ResourceUser &back() const { return (*this)[size - 1]; }
    } users;
    bool empty() const { return users.empty(); }
    unsigned priority() const { return empty() ? 0 : users.back().priority; }
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatBehaviorThread *Thread() { return CombatBehaviorController_pCurrentThread; }
static inline CombatBehaviorController *Controller() { return Thread()->pController; }
extern const float CombatPath_DEFAULT_RADIUS;
extern float DEG_45_CombatBehaviorRangedGun, DEG_180_CombatBehaviorRangedGun, fCombatRangedGunReloadBehindCoverWidthMultMax_uValue_str, fCombatRangedGunReloadBehindCoverWidthMultMin_uValue_str, fCombatRangedGunReloadBehindCoverShuffleChance_uValue_str;
extern const NiPoint3 NiPoint3_UNIT_Z;
extern const BSFixedString CombatMovementResource;
template <class T> struct CombatFlagsT {
    T value;
    CombatFlagsT(T v) : value(v) {}
};
struct ActionInput {
    struct Data {
        unsigned value;
        Data(unsigned v) : value(v) {}
    };
};
struct ActorStance {
    unsigned short state;
    unsigned char weapon;
    ActorStance() : state(0), weapon(0) {}
};
class CombatPath : public NiRefObject {
  public:
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(class BGSSaveGameBuffer *) const;
    virtual void LoadGame(class BGSLoadGameBuffer *);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
};
struct CombatBehaviorGunReloadBehindCover {
    void *base;
    NiPointer<CombatPath> spPath;
    NiPoint3 StartLocation;
    void Enter();
};
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSFixedString_dtor(void *);
extern void ActionInput_dtor(void *);
extern void *BGSActionData_vftable[];
namespace AnimationSystemUtils {
struct UtilsClipData {
    void *clip;
    void *bound;
    float timing[4];
    ~UtilsClipData();
};
} // namespace AnimationSystemUtils
struct BGSActionData {
    void **vt;
    char action[0x20];
    BSFixedString event;
    BSFixedString targetEvent;
    char flags[0x28];
    __forceinline ~BGSActionData() {
        vt = BGSActionData_vftable;
        BSFixedString_dtor(&targetEvent);
        BSFixedString_dtor(&event);
        ActionInput_dtor(this);
    }
};
struct ClipArray : BSScrapArrayAllocator, BSTArrayBase {
    __forceinline ~ClipArray() {
        if (data) {
            AnimationSystemUtils::UtilsClipData *p = (AnimationSystemUtils::UtilsClipData *)data;
            if (size) {
                size_t n = size;
                do {
                    p->~UtilsClipData();
                    ++p;
                } while (--n);
            }
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};
struct CombatMovementAnimation {
    __forceinline ~CombatMovementAnimation() {}
    BGSActionData ActionData;
    ClipArray ClipData;
    unsigned eState;
    unsigned stateAlign;
    NiPoint3 MovementVector, EndLocation;
    float fMovementDirection, fMovementDistance;
};
extern bool IMovementState_CanStrafe(const IMovementState *);
// Q14: CanStrafe takes the movement receiver unconditionally. A nullable base
// conversion would also admit a null receiver here.
struct ActorMovementInterfaces {
    TESObjectREFR reference;
    MagicTarget magicTarget;
    ActorState movement;
};
static inline bool CanStrafe(const Actor &actor) {
    const ActorMovementInterfaces &interfaces = reinterpret_cast<const ActorMovementInterfaces &>(actor);
    return IMovementState_CanStrafe(&interfaces.movement);
}
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float);
extern unsigned char Actor_GetMobilityCrippled(const Actor *);
extern bool CombatBehaviorController_GetResource(CombatBehaviorController *, const BSFixedString &,
                          NiPointer<CombatBehaviorResource> &);
extern bool CombatController_ChooseBestMovementDirection(const CombatController *, const NiPoint3 &, const NiPoint3 &, float);
extern float Actor_GetWidth(const Actor *);
extern float CombatPath_CalculateSpeed_DIRECTION(Actor *, int, int);
extern bool CombatController_CheckStraightPath(const CombatController *, NiPoint3 &, float, float, CombatFlagsT<int>);
extern bool CombatController_CheckLOS(const CombatController *, const ActorStance &, const NiPoint3 &);
extern bool CombatBehaviorResource_ForceAcquireResource(CombatBehaviorResource *, CombatBehaviorThread *);
extern float BSRandom_Float0To1();
// The displacement occupies an aligned point temporary at the constructor call.
extern void CombatMovementAnimation_ctor(CombatMovementAnimation *, Actor *, unsigned, const NiPoint3A &);
extern bool CombatMovementAnimation_FindAnimation(CombatMovementAnimation *, float, float, float, float);
// Length is read from the animation base at the same address as the movement object.
extern float CombatAnimation_GetLength(CombatMovementAnimation *);
extern bool CombatController_CheckLocation(const CombatController *, const NiPoint3 &, float, CombatFlagsT<int>);
extern bool CombatMovementAnimation_Execute(CombatMovementAnimation *);
extern CombatPath *CombatPathUtilities_CreateAnimatedPath(Actor *, const NiPoint3 &, CombatFlagsT<__int64>);
extern CombatPath *CombatPathUtilities_CreateStraightPath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
// Both path factories pass their result to the folded path pointer assignment.
extern NiPointer<CombatPath> &NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(NiPointer<CombatPath> *, CombatPath *);
extern bool CombatAnimation_Execute_Actor(Actor *, int, ActionInput::Data);
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *);
static inline bool roll(float probability) { return BSRandom_Float0To1() <= probability; }
// src: PC_PDB_2019 0x140891990
void CombatBehaviorGunReloadBehindCover::Enter() {
    CombatController *active = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(ActorSource(active->spCachedAttacker, ActorHandleCopy(active->hAttacker)));
    active = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef sptarget(ActorSource(active->spCachedTarget, ActorHandleCopy(active->hTarget)));
    Actor *actor = spattacker.actor;
    Actor *target = sptarget.actor;
    CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    if (controller->pCombatState->bTarget360LOS && CanStrafe(*actor) &&
        Actor_IsPointInAimCone(actor, target->data.Location, DEG_45_CombatBehaviorRangedGun) && !Actor_GetMobilityCrippled(actor)) {
        NiPointer<CombatBehaviorResource> spresource;
        if (CombatBehaviorController_GetResource(Controller(), CombatMovementResource, spresource) && spresource->priority() <= 1) {
            NiPoint3 targetVec =
                Unpack(_mm_sub_ps(_mm_load_ps(&actor->data.Location.x), _mm_load_ps(&target->data.Location.x)));
            NiPoint3 leftVector;
            NiPoint3_UnitCross(&targetVec, &leftVector, NiPoint3_UNIT_Z);
            bool direction = CombatController_ChooseBestMovementDirection(controller, leftVector, -leftVector, 0.5f);
            float width = Actor_GetWidth(actor);
            for (unsigned n = 0; n < 2; direction = !direction, ++n) {
                NiPoint3 location = Translate(actor->data.Location,
                                              leftVector * width * fCombatRangedGunReloadBehindCoverWidthMultMax_uValue_str * (direction ? 1.0f : -1.0f));
                float speed = CombatPath_CalculateSpeed_DIRECTION(actor, 3, direction ? 2 : 3);
                float minDistance = fCombatRangedGunReloadBehindCoverWidthMultMin_uValue_str * width;
                if (CombatController_CheckStraightPath(controller, location, speed, minDistance, 5) &&
                    !CombatController_CheckLOS(controller, ActorStance(), location)) {
                    if (CombatBehaviorResource_ForceAcquireResource(spresource, CombatBehaviorController_pCurrentThread)) {

                        // Q14: Form the components from highest to lowest before the aligned conversion.
                        NiPoint3 movement;
                        movement.z = location.z - actor->data.Location.z;
                        movement.y = location.y - actor->data.Location.y;
                        movement.x = location.x - actor->data.Location.x;
                        CombatMovementAnimation shuffleAnim;
                        CombatMovementAnimation_ctor(&shuffleAnim, actor, 29, movement);
                        if (roll(fCombatRangedGunReloadBehindCoverShuffleChance_uValue_str) &&
                            CombatMovementAnimation_FindAnimation(&shuffleAnim, minDistance, shuffleAnim.fMovementDistance, 0,
                                          DEG_180_CombatBehaviorRangedGun) &&
                            CombatController_CheckLocation(controller, shuffleAnim.EndLocation, CombatAnimation_GetLength(&shuffleAnim),
                                          5) &&
                            !CombatController_CheckLOS(controller, ActorStance(), shuffleAnim.EndLocation))
                            NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatMovementAnimation_Execute(&shuffleAnim)
                                                       ? CombatPathUtilities_CreateAnimatedPath(actor, shuffleAnim.EndLocation, 0)
                                                       : 0);
                        if (!spPath && CombatAnimation_Execute_Actor(actor, 26, 0)) {
                            NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath, CombatPathUtilities_CreateStraightPath(actor, location, CombatPath_DEFAULT_RADIUS, 3));
                            spPath->Start();
                        }
                        StartLocation = actor->data.Location;
                    }
                    break;
                }
            }
        }
    }
    if (!spPath) {
        CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(thread, true);
        CombatBehaviorThread_Ascend(thread);
    }
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
