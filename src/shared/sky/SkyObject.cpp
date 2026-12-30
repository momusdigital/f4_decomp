// Functions of shared/sky/SkyObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140658b80  shared/sky/SkyObject.cpp:27
namespace ns_SkyObject_ctor {
struct SkyObject
{
	void** pVtable;
	volatile unsigned __int64 u8;
};
extern void* SkyObject_vftable[];

SkyObject* SkyObject_ctor(SkyObject* apThis)
{
	apThis->pVtable = SkyObject_vftable;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_SkyObject_ctor

// @f4 0x140658ba0  shared/sky/SkyObject.cpp:34
namespace ns_SkyObject_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char SkyObject_vftable[];

void SkyObject_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(SkyObject_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<NiRefObject*>(value231)->DeleteThis();
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value521 == 0)) {
        const uint32_t atomicValue611 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue611 != 0)) {
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface_46*>(value521)->DeleteThis();
        }
    }
}
}   // namespace ns_SkyObject_dtor

// @f4 0x140658c00  shared/sky/SkyObject.cpp:43
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* SkyObject_GetRoot(UnkObject* self) {
    return self->unk08;
}

// @f4 0x140658c10  shared/sky/SkyObject.cpp:52
namespace ns_SkyObject_InitSkyObj {
struct SkyObject;
struct Object2;
struct NiNode;
struct Object4;

struct SkyObject
{
    uint8_t pad0[0x8];
    NiNode* m8; // +0x8
    void InitSkyObj(Object4* apArg2);
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct NiNode
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
    uint8_t padc[0xfc];
    __int64 m_uFlags; // +0x108
};

struct Object4
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void* AttachChild(void*, unsigned char);
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
Object2* NiNode_ctor(void*, int);

void SkyObject::InitSkyObj(Object4* apSkyRoot)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0x10, 1);
    Object2* value4 = (Object2*)result2;
    if (result2 != 0)
    {
        Object2* result3 = (Object2*)(NiNode_ctor(result2, 0));
        value4 = result3;
    }
    if (m8 != (void*)value4)
    {
        NiNode* value6 = m8;
        if (value4 != 0)
        {
            void* value5 = m8;
            _InterlockedIncrement((long*)&value4->m8);
            value6 = (NiNode*)value5;
        }
        m8 = (NiNode*)value4;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m_uiRefCount);
            if (count0 == 0)
            {
                value6->DeleteThis();
            }
        }
    }
    m8->m_uFlags |= 2;
    m8->m_uFlags |= 0x20;
    if (apSkyRoot != 0)
    {
        apSkyRoot->AttachChild(m8, 1);
    }
}
}   // namespace ns_SkyObject_InitSkyObj

// @f4 0x140658cd0  shared/sky/SkyObject.cpp:68
// src: RTTI .?AVSkyObject@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class SkyObject {
public:
    virtual void Update();  // vtable slot 2
};

// Does nothing in this class.
void SkyObject::Update()
{
}

// @f4 0x140658ce0  shared/sky/SkyObject.cpp:73
extern "C" void SkyObject_SetDisplayObject(void* rcx, uint8_t r8)
{
    struct InnerStruct {
        uint8_t unk00[0x108];
        uint64_t value;
    };

    struct OuterStruct {
        uint8_t unk00[0x8];
        InnerStruct* inner;
    };

    OuterStruct* outer = (OuterStruct*)rcx;
    InnerStruct* inner = outer->inner;

    if (r8 != 0)
    {
        inner->value |= 0x20;
    }
    else
    {
        inner->value &= 0xffffffffffffffdf;
    }
}

// @f4 0x140658d00
namespace ns_SkyObject_scalar_deleting_dtor {
extern "C" const void* const SkyObject_vftable[];

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint64_t MemoryManager_Instance_cbuffer;

struct NiNode
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

// src: RTTI
class SkyObject
{
public:
    const void* const* vtable;
    NiNode* spRoot_m_pObject;

    void* SkyObject_scalar_deleting_dtor(uint32_t flags);
};

void* SkyObject::SkyObject_scalar_deleting_dtor(uint32_t flags)
{
    vtable = SkyObject_vftable;

    NiNode* old = spRoot_m_pObject;
    if (old) {
        spRoot_m_pObject = 0;
        long count0 = _InterlockedDecrement(&old->m_uiRefCount);
        if (count0 == 0)
            old->DeleteThis();
    }

    NiNode* current = spRoot_m_pObject;
    if (current) {
        if (_InterlockedDecrement(&current->m_uiRefCount) == 0)
            current->DeleteThis();
    }

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_SkyObject_scalar_deleting_dtor
