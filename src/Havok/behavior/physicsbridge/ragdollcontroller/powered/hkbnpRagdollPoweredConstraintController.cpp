// Functions of Havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpRagdollPoweredConstraintController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "types/hkbRagdollController.h"

// @f4 0x1419c0a90  Havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpRagdollPoweredConstraintController.cpp:25
namespace ns_hkbnpRagdollPoweredConstraintController_ctor {
extern void* hkbnpRagdollPoweredConstraintController_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (__stdcall* imp_TlsGetValue)(uint32_t index);

void* hknpRagdollMotorController_ctor(void* allocator, void* source, int flags);

struct TlsBlock
{
    char pad00[0x58];
    void* allocator;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void* blockAlloc(uint32_t size);
};

class hknpRagdoll;
struct hkbnpRagdollInterface
{
    char pad00[0x18];
    hknpRagdoll* m_ragdoll;
};

struct hkbnpRagdollPoweredConstraintController
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

hkbnpRagdollPoweredConstraintController* hkbnpRagdollPoweredConstraintController_ctor(hkbnpRagdollPoweredConstraintController* result, hkbnpRagdollInterface* ragdollInterface)
{
    result->vtable = &hkbnpRagdollPoweredConstraintController_vftable;
    result->unk08 = 0xffff0001;

    TlsBlock* tls = (TlsBlock*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = (hkMemoryAllocator*)tls->allocator;
    void* memory = allocator->blockAlloc(0x48);

    if (memory != 0)
        result->unk10 = hknpRagdollMotorController_ctor(memory, ragdollInterface->m_ragdoll, 0);
    else
        result->unk10 = 0;

    return result;
}
}   // namespace ns_hkbnpRagdollPoweredConstraintController_ctor

// @f4 0x1419c0b10  Havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpRagdollPoweredConstraintController.cpp:31
namespace ns_hkbnpRagdollPoweredConstraintController_dtor {
struct hkbnpRagdollPoweredConstraintController;
struct hknpRagdollMotorController;

struct hkbnpRagdollPoweredConstraintController
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hknpRagdollMotorController* m10; // +0x10
};

struct hknpRagdollMotorController
{
    virtual void vf0(int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkbnpRagdollPoweredConstraintController_vftable[];

void* hkbnpRagdollPoweredConstraintController_dtor(hkbnpRagdollPoweredConstraintController* apArg1)
{
    apArg1->m0 = hkbnpRagdollPoweredConstraintController_vftable;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbnpRagdollPoweredConstraintController_dtor

// @f4 0x1419c0b50  Havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpRagdollPoweredConstraintController.cpp:38
struct hkbPoweredRagdollControlData;
struct hkbRigidBodyRagdollControlData;
struct hkQsTransformf;

inline float hkMath_clamp(float x, float mi, float ma) {
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi)), _mm_load_ss(&ma)));
}

struct hkbRagdollControllerData {
    union {
        const hkbPoweredRagdollControlData* m_poweredControlData;
        const hkbRigidBodyRagdollControlData* m_rigidBodyControlData;
    };
    char m_numControlDatas;
    const int* m_boneIndexToDataIndex;
    const float* m_boneWeights;
    const hkQsTransformf* m_poseLocalSpace;
    const hkQsTransformf* m_worldFromModel;
};

struct hkaSkeleton {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_name_m_stringAndFlag;
    uint64_t m_parentIndices_m_data;
    uint64_t unk20;
    uint64_t m_bones_m_data;
    int m_numBones;
};

struct hknpRagdoll {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_data_m_pntr;
    uint64_t m_world_m_pntr;
    uint64_t m_bodyIds_m_data;
    uint64_t unk28;
    uint64_t m_constraintIds_m_data;
    uint64_t unk38;
    const hkaSkeleton* m_skeleton;
};

template <typename T>
struct hkArrayRef {
    const T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void setUserData(const T* ptr, int size) {
        m_data = ptr;
        m_size = size;
        m_capacityAndFlags = size | 0x80000000;
    }

    void clearUserData() {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = 0;
    }
};

class hknpRagdollMotorController {
public:
    virtual ~hknpRagdollMotorController();
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void driveToPose();

    uint64_t unk08;
    const hknpRagdoll* m_ragdoll;
    float m_gain;
    uint32_t unk1C;
    hkArrayRef<hkQsTransformf> m_poseLocalSpace;
    hkArrayRef<float> m_boneWeights;
};


class hkbnpRagdollPoweredConstraintController : public hkbRagdollController {
public:
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void driveToPose(const hkbRagdollControllerData& data, float deltaTime);

protected:
    void updateJointMotors(const hkbPoweredRagdollControlData* controlData, const int* boneIndexToDataIndex, const float* boneWeights);

    hknpRagdollMotorController* m_controller;
};

// src: PC_PDB_2019 0x1419c0b50
void hkbnpRagdollPoweredConstraintController::driveToPose(const hkbRagdollControllerData& data, float deltaTime) {
    (void)deltaTime;
    updateJointMotors(data.m_poweredControlData, data.m_boneIndexToDataIndex, data.m_boneWeights);
    if (data.m_numControlDatas <= 0) {
        m_controller->m_gain = hkMath_clamp(0.0f, 0.0f, 1.0f);
    }

    int numBones = m_controller->m_ragdoll->m_skeleton->m_numBones;
    m_controller->m_poseLocalSpace.setUserData(data.m_poseLocalSpace, numBones);
    m_controller->m_boneWeights.setUserData(data.m_boneWeights, numBones);

    m_controller->driveToPose();

    m_controller->m_poseLocalSpace.clearUserData();
    m_controller->m_boneWeights.clearUserData();
}

// @f4 0x1419c0e80  Havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpRagdollPoweredConstraintController.cpp:119
struct Target
{
    uint8_t unk00[0x10];
    uint8_t flag;
    uint8_t unk11[0x1c - 0x11];
    float x;
    float y;
    float z;
    float w;
    float v;
};

struct Source
{
    float x;
    float y;
    float z;
    float w;
    float v;
};

void hkbnpRagdollPoweredConstraintController_setMotor(void* unused, Target* target, const Source* source, float scale)
{
    if (target != 0 && target->flag == 1)
    {
        target->x = source->x * scale;
        target->y = source->y;
        target->z = source->z;
        target->w = source->w;
        target->v = source->v;
    }
}

// @f4 0x1419c0ec0
namespace ns_hkbRagdollController_ctor {
struct hkbRagdollController;

struct hkbRagdollController
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
};

extern unsigned char hkbRagdollController_vftable[];

hkbRagdollController* hkbRagdollController_ctor(hkbRagdollController* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkbRagdollController_vftable;
    return apArg1;
}
}   // namespace ns_hkbRagdollController_ctor

// @f4 0x1419c0ee0
namespace ns_hkbRagdollController_dtor {
struct hkbRagdollController;

struct hkbRagdollController
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbRagdollController_dtor(hkbRagdollController* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbRagdollController_dtor

// @f4 0x1419c0ef0  Havok/animation/physicsbridge/ragdoll/controller/motor/hknpRagdollMotorController.h:21
namespace ns_hknpRagdollMotorController_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpRagdollMotorController_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpRagdollMotorController_operator_new

// @f4 0x1419c0f20  Havok/behavior/utilities/physics/interface/hkbRagdollController.h:19
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbRagdollController_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419c0f70  Havok/behavior/physicsbridge/ragdollcontroller/powered/hkbnpRagdollPoweredConstraintController.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbnpRagdollPoweredConstraintController_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419c0fd0
namespace ns_hkbRagdollController_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbRagdollController_scalar_deleting_dtor

// @f4 0x1419c1030
namespace ns_hkbnpRagdollPoweredConstraintController_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbnpRagdollPoweredConstraintController_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbnpRagdollPoweredConstraintController_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpRagdollPoweredConstraintController_scalar_deleting_dtor

// @f4 0x1419c1140  Havok/physics/physics/dynamics/world/hknpWorld.inl:346

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};


typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraint
{
public:
    unsigned int m_constraintId;                // 0x00
    char pad04[0x38 - 4];
};

class hknpConstraintManager
{
public:
    char pad00[8];
    hknpConstraint* m_constraints;              // 0x08
    int m_constraintsSize;                      // 0x10
    char pad14[0x30 - 0x14];
};

class hknpWorld
{
public:
    bool isConstraintValid(hknpConstraintId constraintId) const;

    char pad00[0x120];
    hknpConstraintManager m_constraintManager;  // 0x120
    char pad150[0x690 - 0x150];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x1419c1140
bool hknpWorld::isConstraintValid(hknpConstraintId constraintId) const
{
    ReadAccessGuard guard(m_threadSafetyCheck);
    bool valid;
    if (constraintId.m_value != 0x7fffffff && constraintId.m_value < (unsigned)m_constraintManager.m_constraintsSize && m_constraintManager.m_constraints[constraintId.m_value].m_constraintId != 0x7fffffff)
        valid = true;
    else
        valid = false;
    return valid;
}
