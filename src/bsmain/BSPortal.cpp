// Functions of bsmain/BSPortal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "types/NiRTTI.h"
#include "enums/BSGraphics.h"

// @f4 0x141ccb040  bsmain/BSPortal.cpp:81
namespace ns_BSPortalSharedNode_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, true);
    }
};

class NiCloningProcess;
class BSPortal;
class BSLight;

class NiNode : public NiObject
{
public:
    __declspec(nothrow) NiNode(unsigned int uiFlags);

protected:
    char nodeState[0xf8];
    uint64_t m_uiFlags;
    char nodeState2[0x30];
};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

struct LightArray
{
    LightArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSPortalSharedNode : public NiNode
{
public:
    __declspec(nothrow) BSPortalSharedNode(BSPortal* portal, NiCloningProcess& cloning) : NiNode(0)
    {
        m_uiFlags |= 0x2800;
        pPortal = portal;
    }

    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

private:
    LightArray kLights;
    BSPortal* pPortal;
};

// src: PC_PDB_2019 0x141ccb040
NiObject* BSPortalSharedNode::CreateClone(NiCloningProcess& arCloneData)
{
    return new BSPortalSharedNode(pPortal, arCloneData);
}
}   // namespace ns_BSPortalSharedNode_CreateClone

// @f4 0x141ccb180  bsmain/BSPortal.cpp:69
namespace ns_BSPortalSharedNode_dtor {
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSPortalSharedNode
{
    void* vtable;
    uint8_t unk08[0x138];
    HeapArray kLights;
    uint64_t pPortal;
};

extern void* BSPortalSharedNode_vftable;

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void NiNode_dtor(BSPortalSharedNode* node);

void BSPortalSharedNode_dtor(BSPortalSharedNode* node)
{
    node->vtable = &BSPortalSharedNode_vftable;
    HeapArray* array = &node->kLights;

    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    node->pPortal = 0;
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
    NiNode_dtor(node);
}
}   // namespace ns_BSPortalSharedNode_dtor

// @f4 0x141ccb200  bsmain/BSPortal.cpp:101
namespace ns_BSPortalSharedNode_OnVisible {
class NiCullingProcess;
class NiAVObject {
public:
    void Cull(NiCullingProcess& kCuller);
};
class BSCompoundFrustum {
public:
    void PrethreadOpList();
};
class BSPortalGraphEntry {
protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* apKey) const;
    friend class BSPortalSharedNode;
};
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
    uint64_t unk08;
    uint64_t m_pkVisibleSet;
    uint64_t m_pkCamera;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    BSPortalGraphEntry* pPortalGraphEntry;    // 150
    uint32_t eCullMode;                       // 158
    uint32_t unk15c;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    BSCompoundFrustum* pCompoundFrustum;      // 188
};
template <class T>
class NiTArray {
public:
    virtual ~NiTArray();
    uint16_t GetSize() const { return m_usSize; }
    uint16_t GetEffectiveSize() const { return m_usESize; }
    T GetAt(uint32_t i) const { return m_pBase[i]; }
    T* m_pBase;          // 08
    uint16_t m_usMaxSize;
    uint16_t m_usSize;   // 12
    uint16_t m_usESize;  // 14
    uint16_t m_usGrowBy;
};
class NiNode {
public:
    virtual ~NiNode();
    uint16_t GetArrayCount() const { return m_kChildren.GetSize(); }
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    NiTArray<NiAVObject*> m_kChildren;   // 120
};
class BSPortalSharedNode : public NiNode {
public:
    virtual void OnVisible(NiCullingProcess& kCuller);
};

// src: PC_PDB_2019 0x141ccb200
void BSPortalSharedNode::OnVisible(NiCullingProcess& kCuller) {
    if (m_kChildren.GetEffectiveSize() > 0) {
        BSCompoundFrustum* pOldFrustum = kCuller.pCompoundFrustum;
        BSPortalGraphEntry* pEntry = kCuller.pPortalGraphEntry;
        BSCompoundFrustum* pFrustum = pEntry ? pEntry->GetVisibilityFromMap(this) : 0;
        if (pFrustum || kCuller.eCullMode == BSGraphics::RASTER_STATE_CULL_MODE_BACK || kCuller.eCullMode == BSGraphics::RASTER_STATE_CULL_MODE_COUNT) {
            kCuller.pCompoundFrustum = pFrustum;
            if (pFrustum)
                pFrustum->PrethreadOpList();
            const uint32_t uiCount = m_kChildren.GetSize();
            for (uint32_t i = 0; i < uiCount; ++i) {
                NiAVObject* pChild = m_kChildren.GetAt(i);
                if (pChild)
                    pChild->Cull(kCuller);
            }
            kCuller.pCompoundFrustum = pOldFrustum;
        }
    }
}
}   // namespace ns_BSPortalSharedNode_OnVisible

// @f4 0x141ccb2e0  bsmain/BSPortal.cpp:38
namespace ns_BSPortal_CreateClone {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
inline void* allocate(size_t size, unsigned alignment = 0)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, alignment, alignment != 0);
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T> struct NiPointer
{
    T* object;
    NiPointer() throw() : object(0) {}
    void reset() throw()
    {
        T* old = object;
        if (old)
        {
            object = 0;
            if (!AtomicDecrement(&old->refCount))
                old->DeleteThis();
        }
    }
};

class Base_BSOcclusionPlane_ctor : public NiRefObject
{
public:
    Base_BSOcclusionPlane_ctor() throw();
    char pad10[0x130 - 0x10];
};

// src: RTTI
class BSPortal : public Base_BSOcclusionPlane_ctor
{
public:
    BSPortal() throw() { shared.object = 0; second = 0; first = 0; shared.reset(); }
    virtual void GetRTTI() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual void IsGeometry() {}
    virtual void IsTriStrips() {}
    virtual void IsTriShape() {}
    virtual void IsDynamicTriShape() {}
    virtual void IsSegmentedTriShape() {}
    virtual void IsSubIndexTriShape() {}
    virtual void IsNiGeometry() {}
    virtual void IsNiTriBasedGeom() {}
    virtual void IsNiTriShape() {}
    virtual void IsParticlesGeom() {}
    virtual void IsParticleSystem() {}
    virtual void IsLinesGeom() {}
    virtual void IsLight() {}
    virtual void IsBhkNiCollisionObject() {}
    virtual void IsBhkBlendCollisionObject() {}
    virtual void IsBhkRigidBody() {}
    virtual void IsBhkLimitedHingeConstraint() {}
    virtual void IsbhkNPCollisionObject() {}
    virtual void CreateClone() {}
    virtual BSPortal* Clone();

    void* first;
    void* second;
    NiPointer<NiRefObject> shared;
};

BSPortal* BSPortal::Clone()
{
    BSPortal* copy = new (allocate(0x150, 16)) BSPortal();
    copy->first = first;
    copy->second = second;
    return copy;
}
}   // namespace ns_BSPortal_CreateClone

// @f4 0x141ccb450  bsmain/BSPortal.h:104
struct PortalDispatch;
struct RoomNode
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct OcclusionPlane
{
    const PortalDispatch* dispatch;
    uint32_t references;
    uint32_t objectFlags;
    float origin[3];
    float planeEquations[3][4];
    uint32_t planeFlags;
    uint32_t vertexCount;
    uint32_t triangleCount;
    uint32_t visibilityMask;
    float halfExtents[2];
    float edgePlanes[6][4];
    uint32_t frontMask;
    uint32_t backMask;
    float worldBounds[15];
    bool active;
    void* geometry;
    void* parent;
    void* visibleCells;
    void* linkedPlane;
};

struct RoomReference
{
    RoomNode* node;

    RoomReference() : node(0) {}

    void Reset()
    {
        RoomNode* previous = node;
        if (previous)
        {
            node = 0;
            if (!_InterlockedDecrement(&previous->references))
            {
                previous->DeleteThis();
            }
        }
    }
};

struct Portal : OcclusionPlane
{
    void* connectedCell;
    void* portalGraph;
    RoomReference connectedRoom;

    Portal* BSPortal_ctor();
};

extern const PortalDispatch BSPortal_vftable;
void BSOcclusionPlane_ctor(OcclusionPlane* plane);

Portal* Portal::BSPortal_ctor()
{
    BSOcclusionPlane_ctor(this);
    dispatch = &BSPortal_vftable;
    connectedRoom.RoomReference::RoomReference();
    portalGraph = 0;
    connectedCell = 0;
    connectedRoom.Reset();
    return this;
}

// @f4 0x141ccb4b0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSPortalSharedNode_dtor(void*, int);

void* BSPortalSharedNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPortalSharedNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x141ccb510  bsmain/BSPortal.h:54
namespace ns_BSPortalSharedNode_GetRTTI {
extern const NiRTTI BSPortalSharedNode_ms_RTTI;

class BSPortalSharedNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPortalSharedNode::GetRTTI() const
{
    return &BSPortalSharedNode_ms_RTTI;
}
}   // namespace ns_BSPortalSharedNode_GetRTTI

// @f4 0x141ccb520  bsmain/BSMultiBound.h:58
struct Obj {
    char m_pad_0x0[0x18];
    char* m_value;
};

int BSMultiBound_QCullResult(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x10) : 0; }

// @f4 0x141ccb530  bsmain/BSMultiBoundNode.h:77
struct InnerData
{
    uint8_t unk00[0x10];
    int32_t value;
};

struct MiddleData
{
    uint8_t unk00[0x18];
    InnerData* inner;
};

struct TargetStruct
{
    uint8_t unk00[0x140];
    MiddleData* middle;
};

extern "C" int32_t BSMultiBoundNode_QCullResult(TargetStruct* self)
{
    if (self->middle != nullptr)
    {
        if (self->middle->inner != nullptr)
        {
            return self->middle->inner->value;
        }
    }

    return 0;
}

// @f4 0x142af4bd0  bsmain/BSPortal.cpp:29
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPortal_ms_RTTI;
extern TypeInfo BSOcclusionPlane_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPortal type by name.  src: STRING "BSPortal"
void init_BSPortal_ms_RTTI()
{
    NiRTTI_ctor(&BSPortal_ms_RTTI, "BSPortal", &BSOcclusionPlane_ms_RTTI);
}

// @f4 0x142af4bf0  bsmain/BSPortal.cpp:30
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPortalSharedNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPortalSharedNode type by name.  src: STRING "BSPortalSharedNode"
void init_BSPortalSharedNode_ms_RTTI()
{
    NiRTTI_ctor(&BSPortalSharedNode_ms_RTTI, "BSPortalSharedNode", &NiNode_ms_RTTI);
}
