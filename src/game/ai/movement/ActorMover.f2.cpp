// Functions of game/ai/movement/ActorMover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include "Actor.h"
#include "types/ActorMover.h"

// @f4 0x140f1f0d0  game/ai/movement/ActorMover.cpp:175
struct Object2;
struct Object3;
struct Object4;


struct Object2
{
    Object3* ptr;
};

struct Object3
{
    virtual void Release(int flag);
    virtual void unk1();
    virtual void unk2();
    virtual Object4* GetPath(void* request);
    int32_t refCount;
};

struct Object4
{
    virtual void unk0();
    virtual uint8_t SetGoal(void* request);
};

struct BSPathingRequest
{
    virtual void Release(int flag);
    int32_t refCount;
    uint8_t padc[0x3c];
    float Goal_TargetPoint_x;
    uint8_t pad4c[0x8];
    float Goal_fTargetAngleTolerance;
    uint8_t pad58[0x2b];
    uint8_t flags83;
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_Pathing;
extern uint8_t IMovementSetGoal_TypeString[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* PathingRequest_ctor(void*);
void Pathing_MakePathingLocation_TESWorldSpace(void*, void*, void*, void*, void*);
void ActorMover_BuildRequest_BSPathingLocation(void*, void*, void*, float, void*, uint8_t);
void BSPathingLocation_dtor(void*);
extern "C" Object2* Actor_QMovementControllerNPC(void*);

uint8_t ActorMover_SetGoalAndAngle_NiPoint3(ActorMover* mover, void* aGoalLocation, void* apCell, void* apWorldSpace,
                      float afAngleToFace, float afTargetRadius, float afTargetAngleTolerance,
                      void* apAvoidNodes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BSPathingRequest* pRequest = (BSPathingRequest*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140, 0, 0);
    if (pRequest != 0)
    {
        pRequest = (BSPathingRequest*)PathingRequest_ctor(pRequest);
    }
    BSPathingRequest* sprequest = pRequest;
    if (pRequest != 0)
    {
        _InterlockedIncrement((long*)&pRequest->refCount);
    }
    void* actor = mover->pActor;
    BSPathingLocation location;
    Pathing_MakePathingLocation_TESWorldSpace(BSTSingletonSDMBase_pinstanceS_Pathing, &location, aGoalLocation, apCell, apWorldSpace);
    ActorMover_BuildRequest_BSPathingLocation(actor, &sprequest, &location, afTargetRadius, apAvoidNodes, 0);
    BSPathingLocation_dtor(&location);

    BSPathingRequest* req = sprequest;
    float tol = afTargetAngleTolerance;
    float angle = afAngleToFace;
    req->flags83 = req->flags83 & 0xf7;
    req->flags83 = req->flags83 | 4;
    req->Goal_TargetPoint_x = angle;
    if (tol != 1.1754944e-38f)
    {
        req->Goal_fTargetAngleTolerance = tol;
    }

    uint8_t result = 0;
    Object2* controller = Actor_QMovementControllerNPC(mover->pActor);
    Object3* movement = controller->ptr;
    if (controller->ptr != 0)
    {
        Object3* movement2 = controller->ptr;
        _InterlockedIncrement((long*)&controller->ptr->refCount);
        if (movement2 != 0)
        {
            Object4* pathObj = movement->GetPath(&IMovementSetGoal_TypeString);
            if (pathObj != 0)
            {
                result = pathObj->SetGoal(&sprequest);
            }
            if (_InterlockedDecrement((long*)&movement->refCount) == 0)
            {
                movement->Release(1);
            }
        }
    }
    BSPathingRequest* release = sprequest;
    if (release != 0)
    {
        if (_InterlockedDecrement((long*)&release->refCount) == 0)
        {
            release->Release(1);
        }
    }
    return result;
}

// @f4 0x140f1f890  game/ai/movement/ActorMover.cpp:332
namespace ns_ActorMover_SetLookAtTarget_NiPoint3 {
struct ScaledRadiusSource {
    char pad0[0x1d4];
    float baseRadius;
};

struct Actor;

struct RadiusOwnerObjectVtbl {
    void* earlierSlots[0x91];
    ScaledRadiusSource* (*GetRadiusSource)(Actor* object);
};

struct Actor {
    RadiusOwnerObjectVtbl* vtbl;
};

struct ActorMover {
    void* vtbl;
    Actor* pActor;
    void SetLookAtTarget(void* target, float radius, float minValue, float maxValue);
};

extern const float real_00800000;
extern const float DEG_TO_RAD_ActorMover;
extern const float fDefaultAngleTolerance_uValue_str;

void ActorMover_SetLookAtTarget_NiPoint3_2(ActorMover* query, void* target, float radius, float radiusCopy, float minValue, float maxValue);

// Replaces the default radius with the owner's scaled one, then runs the query
// src: reasoned name
void ActorMover::SetLookAtTarget(void* arPoint, float afTolerance, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration)
{
    if (afTolerance == real_00800000) {
        if (pActor->vtbl->GetRadiusSource(pActor)) {
            afTolerance = DEG_TO_RAD_ActorMover * pActor->vtbl->GetRadiusSource(pActor)->baseRadius;
        } else {
            afTolerance = fDefaultAngleTolerance_uValue_str;
        }
    }
    ActorMover_SetLookAtTarget_NiPoint3_2(this, arPoint, afTolerance, afTolerance, afNormalizedRotationSpeed, afNormalizedRotationAcceleration);
}
}   // namespace ns_ActorMover_SetLookAtTarget_NiPoint3

// @f4 0x140f1fa10  game/ai/movement/ActorMover.cpp:308
namespace ns_ActorMover_SetLookAtTarget {
// src: PC_PDB_2019 0x140f1fa10

struct BSTSmartPointerIntrusiveRefCount {};
struct RefCountedBase {
    void** vtbl;
    volatile long refCount;
};

class MovementControllerNPC;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) throw() : ptr(o.ptr)
    {
        if (o.ptr)
            _InterlockedIncrement(&((RefCountedBase*)ptr)->refCount);
    }
    ~BSTSmartPointer() throw()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&((RefCountedBase*)old)->refCount) == 0)
            ((void(*)(RefCountedBase*, int))((RefCountedBase*)old)->vtbl[0])((RefCountedBase*)old, 1);
    }
};

class Actor {
public:
    char pad[8];
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> const& QMovementControllerNPC() const throw();
};

struct LookAtTargetParams {
    unsigned int enabled;
    float value0;
    float value1;
    float value2;
    float angle;
    float tolerance;
    float tolerance2;
};

class ActorMover {
public:
    char pad[8];
    Actor* pActor;
    void SetLookAtTarget(float afAngle, float afTolerance,
                         float afNormalizedRotationSpeed,
                         float afNormalizedRotationAcceleration) throw();
};

extern "C" {
    extern float real_00800000;
    extern float fDefaultAngleTolerance_uValue_str;
    extern float DEG_TO_RAD_ActorMover;
    extern float NiPoint3_INFINITY_POINT3;
    extern float NiPoint3_INFINITY_POINT3_y;
    extern float NiPoint3_INFINITY_POINT3_z;
    extern char IMovementSetState_TypeString[];
}

void ActorMover::SetLookAtTarget(float afAngle, float afTolerance,
                                 float afNormalizedRotationSpeed,
                                 float afNormalizedRotationAcceleration) throw()
{
    float ft = afTolerance;
    if (afTolerance == real_00800000)
    {
        void* p = ((void* (*)(Actor*))(*(void***)pActor)[145])(pActor);
        if (p)
        {
            void* q = ((void* (*)(Actor*))(*(void***)pActor)[145])(pActor);
            ft = DEG_TO_RAD_ActorMover * *(float*)((char*)q + 0x1d4);
        }
        else
            ft = fDefaultAngleTolerance_uValue_str;
    }

    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> controller(pActor->QMovementControllerNPC());
    if (controller.ptr)
    {
        void** vt = *(void***)controller.ptr;
        void* result = ((void* (*)(void*, const void*))vt[3])(controller.ptr, IMovementSetState_TypeString);
        if (result)
        {
            LookAtTargetParams params = {
                1, NiPoint3_INFINITY_POINT3, NiPoint3_INFINITY_POINT3_y, NiPoint3_INFINITY_POINT3_z,
                afAngle, ft, ft
            };
            void** rvt = *(void***)result;
            ((void (*)(void*, LookAtTargetParams*, float, float))rvt[1])(
                result, &params, afNormalizedRotationSpeed,
                afNormalizedRotationAcceleration);
        }
    }
}
}   // namespace ns_ActorMover_SetLookAtTarget
