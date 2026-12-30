// src/f4staging/f4blk_140f10000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include <intrin.h>

// @f4 0x140f1f0d0
namespace f4m_140f1f0d0 {
struct Object2;
struct Object3;
struct Object4;

struct ActorMover
{
    void* pad0[1];
    void* pActor;
};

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
    float field48;
    uint8_t pad4c[0x8];
    float field54;
    uint8_t pad58[0x2b];
    uint8_t flags83;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458cd038;
extern uint8_t DAT_146594830[];

void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_14077b570(void*);
void FUN_140768860(void*, void*, void*, void*, void*);
void FUN_140f219a0(void*, void*, void*, float, void*, uint8_t);
void FUN_1424891c0(void*);
extern "C" Object2* FUN_140dadbf0(void*);

uint8_t FUN_140f1f0d0(ActorMover* mover, void* aGoalLocation, void* apCell, void* apWorldSpace,
                      float afAngleToFace, float afTargetRadius, float afTargetAngleTolerance,
                      void* apAvoidNodes)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    BSPathingRequest* pRequest = (BSPathingRequest*)FUN_141b0efd0(&DAT_1438cc980, 0x140, 0, 0);
    if (pRequest != 0)
    {
        pRequest = (BSPathingRequest*)FUN_14077b570(pRequest);
    }
    BSPathingRequest* sprequest = pRequest;
    if (pRequest != 0)
    {
        _InterlockedIncrement((long*)&pRequest->refCount);
    }
    void* actor = mover->pActor;
    BSPathingLocation location;
    FUN_140768860(DAT_1458cd038, &location, aGoalLocation, apCell, apWorldSpace);
    FUN_140f219a0(actor, &sprequest, &location, afTargetRadius, apAvoidNodes, 0);
    FUN_1424891c0(&location);

    BSPathingRequest* req = sprequest;
    float tol = afTargetAngleTolerance;
    float angle = afAngleToFace;
    req->flags83 = req->flags83 & 0xf7;
    req->flags83 = req->flags83 | 4;
    req->field48 = angle;
    if (tol != 1.1754944e-38f)
    {
        req->field54 = tol;
    }

    uint8_t result = 0;
    Object2* controller = FUN_140dadbf0(mover->pActor);
    Object3* movement = controller->ptr;
    if (controller->ptr != 0)
    {
        Object3* movement2 = controller->ptr;
        _InterlockedIncrement((long*)&controller->ptr->refCount);
        if (movement2 != 0)
        {
            Object4* pathObj = movement->GetPath(&DAT_146594830);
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
}   // namespace f4m_140f1f0d0

// @f4 0x140f1f890
namespace f4m_140f1f890 {
struct ScaledRadiusSource {
    char pad0[0x1d4];
    float baseRadius;
};

struct RadiusOwnerObject;

struct RadiusOwnerObjectVtbl {
    void* earlierSlots[0x91];
    ScaledRadiusSource* (*GetRadiusSource)(RadiusOwnerObject* object);
};

struct RadiusOwnerObject {
    RadiusOwnerObjectVtbl* vtbl;
};

struct RadiusQuery {
    void* vtbl;
    RadiusOwnerObject* owner;
};

extern const float DAT_142c9bdc0;
extern const float DAT_143797eac;
extern const float DAT_14371c308;

void FUN_140f1f920(RadiusQuery* query, void* target, float radius, float radiusCopy, float minValue, float maxValue);

// Replaces the default radius with the owner's scaled one, then runs the query
// src: reasoned name
void FUN_140f1f890(RadiusQuery* query, void* target, float radius, float minValue, float maxValue)
{
    if (radius == DAT_142c9bdc0) {
        if (query->owner->vtbl->GetRadiusSource(query->owner)) {
            radius = DAT_143797eac * query->owner->vtbl->GetRadiusSource(query->owner)->baseRadius;
        } else {
            radius = DAT_14371c308;
        }
    }
    FUN_140f1f920(query, target, radius, radius, minValue, maxValue);
}
}   // namespace f4m_140f1f890

// @f4 0x140f1fa10
namespace f4m_140f1fa10 {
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
    extern float DAT_142c9bdc0;
    extern float DAT_14371c308;
    extern float DAT_143797eac;
    extern float DAT_1438487e0;
    extern float DAT_1438487e4;
    extern float DAT_1438487e8;
    extern char DAT_146594888[];
}

void ActorMover::SetLookAtTarget(float afAngle, float afTolerance,
                                 float afNormalizedRotationSpeed,
                                 float afNormalizedRotationAcceleration) throw()
{
    float ft = afTolerance;
    if (afTolerance == DAT_142c9bdc0)
    {
        void* p = ((void* (*)(Actor*))(*(void***)pActor)[145])(pActor);
        if (p)
        {
            void* q = ((void* (*)(Actor*))(*(void***)pActor)[145])(pActor);
            ft = DAT_143797eac * *(float*)((char*)q + 0x1d4);
        }
        else
            ft = DAT_14371c308;
    }

    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> controller(pActor->QMovementControllerNPC());
    if (controller.ptr)
    {
        void** vt = *(void***)controller.ptr;
        void* result = ((void* (*)(void*, const void*))vt[3])(controller.ptr, DAT_146594888);
        if (result)
        {
            LookAtTargetParams params = {
                1, DAT_1438487e0, DAT_1438487e4, DAT_1438487e8,
                afAngle, ft, ft
            };
            void** rvt = *(void***)result;
            ((void (*)(void*, LookAtTargetParams*, float, float))rvt[1])(
                result, &params, afNormalizedRotationSpeed,
                afNormalizedRotationAcceleration);
        }
    }
}
}   // namespace f4m_140f1fa10
