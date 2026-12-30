// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ef2140  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlsModifier.cpp:16
namespace ns_hkbRigidBodyRagdollControlsModifier_ctor {
// src: PC_PDB_2019 0x141ef2140 (Havok/Behavior/Behavior/Modifier/Ragdoll/hkbRigidBodyRagdollControlsModifier.cpp)

enum hkbNodeType {
    HKB_NODE_TYPE_RIGID_BODY_RAGDOLL_CONTROLS_MODIFIER = 0x56
};

// src: Havok SDK (hkbNode)
class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t m_flags;   // 30
    char unk38[0x50 - 0x38];
};

// src: Havok SDK (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: Havok SDK (hkbKeyFrameControlData; default gains)
struct hkbKeyFrameControlData
{
    hkbKeyFrameControlData()
        : m_hierarchyGain(0.17f),
          m_velocityDamping(0.0f),
          m_accelerationGain(1.0f),
          m_velocityGain(0.6f),
          m_positionGain(0.05f),
          m_positionMaxLinearVelocity(1.4f),
          m_positionMaxAngularVelocity(1.8f),
          m_snapGain(0.1f),
          m_snapMaxLinearVelocity(0.3f),
          m_snapMaxAngularVelocity(0.3f),
          m_snapMaxLinearDistance(0.03f),
          m_snapMaxAngularDistance(0.1f)
    {
    }

    float m_hierarchyGain;
    float m_velocityDamping;
    float m_accelerationGain;
    float m_velocityGain;
    float m_positionGain;
    float m_positionMaxLinearVelocity;
    float m_positionMaxAngularVelocity;
    float m_snapGain;
    float m_snapMaxLinearVelocity;
    float m_snapMaxAngularVelocity;
    float m_snapMaxLinearDistance;
    float m_snapMaxAngularDistance;
};

// src: Havok SDK (hkbRigidBodyRagdollControlData)
struct __declspec(align(16)) hkbRigidBodyRagdollControlData
{
    hkbRigidBodyRagdollControlData() : m_durationToBlend(0.0f) {}

    hkbKeyFrameControlData m_keyFrameControlData;   // 00
    float m_durationToBlend;                        // 30
};

class hkbBoneIndexArray;

// src: Havok SDK (hkRefPtr)
template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkbRigidBodyRagdollControlsModifier : public hkbModifier
{
public:
    hkbRigidBodyRagdollControlsModifier();
    virtual ~hkbRigidBodyRagdollControlsModifier();

    hkbRigidBodyRagdollControlData m_controlData;   // 60
    hkRefPtr<hkbBoneIndexArray> m_bones;            // a0
    float m_animationBlendFraction;                 // a8
};

hkbRigidBodyRagdollControlsModifier::hkbRigidBodyRagdollControlsModifier()
    : hkbModifier(HKB_NODE_TYPE_RIGID_BODY_RAGDOLL_CONTROLS_MODIFIER),
      m_animationBlendFraction(0.0f)
{
    m_flags |= 1;
}
}   // namespace ns_hkbRigidBodyRagdollControlsModifier_ctor

// @f4 0x141ef23a0  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlsModifier.cpp:62
namespace ns_hkbRigidBodyRagdollControlsModifier_dtor {
struct hkbRigidBodyRagdollControlsModifier;

class hkbBoneIndexArray;
struct hkbRigidBodyRagdollControlsModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x98];
    hkbBoneIndexArray* m_bones; // +0xa0
};

extern unsigned char hkbRigidBodyRagdollControlsModifier_vftable[];
void hkbNode_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbRigidBodyRagdollControlsModifier_dtor(hkbRigidBodyRagdollControlsModifier* apArg1)
{
    apArg1->m0 = hkbRigidBodyRagdollControlsModifier_vftable;
    if (apArg1->m_bones != 0)
    {
        HkRemoveReference(apArg1->m_bones);
    }
    apArg1->m_bones = 0;
    hkbNode_dtor(apArg1);
}
}   // namespace ns_hkbRigidBodyRagdollControlsModifier_dtor

// @f4 0x141ef2420  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlsModifier.cpp:66
namespace ns_hkbRigidBodyRagdollControlsModifier_collectBindables {
struct hkbBindableCollector;
struct hkbRigidBodyRagdollControlsModifier;
struct hkbBoneIndexArray;

struct hkbBindableCollector
{
    virtual void collectBindable(void*);
};

struct hkbRigidBodyRagdollControlsModifier
{
    uint8_t pad0[0xa0];
    hkbBoneIndexArray* m_bones; // +0xa0
};

struct hkbBoneIndexArray
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables(hkbBindableCollector*);
};


void hkbRigidBodyRagdollControlsModifier_collectBindables(hkbRigidBodyRagdollControlsModifier* apArg1, hkbBindableCollector& collector)
{
    collector.collectBindable(apArg1);
    if (apArg1->m_bones != 0)
    {
        apArg1->m_bones->collectBindables(&collector);
    }
}
}   // namespace ns_hkbRigidBodyRagdollControlsModifier_collectBindables

// @f4 0x141ef2470  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlsModifier.cpp:78
namespace ns_hkbRigidBodyRagdollControlsModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbRigidBodyRagdollControlsModifier_ctor(uint64_t, uint64_t);

void hkbRigidBodyRagdollControlsModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb0));
  if (value1 == 0) {
    return;
  }
  hkbRigidBodyRagdollControlsModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbRigidBodyRagdollControlsModifier_cloneNode

// @f4 0x141ef24c0  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlsModifier.cpp:83
void hkbRagdollModifierUtils_rigidBodyRagdollControlsModifierModify(void*, void*, void*);

void hkbRigidBodyRagdollControlsModifier_modify(void* apArg1, void* apArg2, void* apArg3)
{
    hkbRagdollModifierUtils_rigidBodyRagdollControlsModifierModify(apArg1, apArg3, apArg3);
}

// @f4 0x141ef24d0  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlsModifier.cpp:49
namespace ns_hkbRigidBodyRagdollControlsModifier_ctor_hkFinishLoadedObjectFlag {

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_30[0x30 - 0x08];
    unsigned __int64 m_flags;
    unsigned char m_padding38_43[0x43 - 0x38];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag);
    unsigned char m_padding50_60[0x60 - 0x50];
};

inline hkbModifier::hkbModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkbRigidBodyRagdollControlsModifier : public hkbModifier
{
public:
    hkbRigidBodyRagdollControlsModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141ef24d0
hkbRigidBodyRagdollControlsModifier::hkbRigidBodyRagdollControlsModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0x56;
    }
    m_flags |= 1;
}
}   // namespace ns_hkbRigidBodyRagdollControlsModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef25d0  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlsModifier.h:27
namespace ns_hkbRigidBodyRagdollControlsModifier_operator_new {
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

void hkbRigidBodyRagdollControlsModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbRigidBodyRagdollControlsModifier_operator_new

// @f4 0x141ef2600  Havok/behavior/behavior/modifier/ragdoll/hkbRigidBodyRagdollControlsModifier.h:27
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbRigidBodyRagdollControlsModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef2650
namespace ns_hkbRigidBodyRagdollControlsModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbRigidBodyRagdollControlsModifier_dtor(void* self);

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
    hkbRigidBodyRagdollControlsModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbRigidBodyRagdollControlsModifier_scalar_deleting_dtor
