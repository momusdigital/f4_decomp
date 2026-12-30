// Functions of shared/nvflex/DebrisNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <string.h>
#include <new>
#include "shared/NiTObjectArray.h"
#include "shared/NiColorA.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "types/TaskQueueInterface.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x140265b30  shared/nvflex/DebrisNode.cpp:37
namespace ns_NVFlex_DebrisNode_CreateClone {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 NVFlex_DebrisNode_ctor(unsigned __int64);
void BSNiNode_CopyMembers(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 NVFlex_DebrisNode_CreateClone(unsigned __int64 auiArg0, unsigned __int64 cloneData)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x150, 0x10, true);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = NVFlex_DebrisNode_ctor(r1);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	BSNiNode_CopyMembers(auiArg0, v0, cloneData);
	return v0;
}
}   // namespace ns_NVFlex_DebrisNode_CreateClone

// @f4 0x140265c40  shared/nvflex/DebrisNode.cpp:67
namespace ns_NVFlex_DebrisNode_ctor_NiNode {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

struct RefCounted_265c40
{
    void* vtable;
    volatile int32_t refCount;
};

extern RefCounted_265c40* BSTSingletonSDMBase_pinstanceS_NVFlex;

// Stand-in for the node base class; constructor is BSNiNode_ctor_NiNode.
class NodeBase_BSNiNode_ctor_NiNode
{
public:
    NodeBase_BSNiNode_ctor_NiNode(void* unused, bool flag) throw();
    virtual ~NodeBase_BSNiNode_ctor_NiNode();
    void NiObjectNET_SetName_2(const BSFixedString& name) throw();

    char pad08[0x140 - 0x8];
    RefCounted_265c40* shared;      // 0x140
};

namespace NVFlex
{
    class DebrisNode : public NodeBase_BSNiNode_ctor_NiNode
    {
    public:
        DebrisNode(void* arg);
        virtual ~DebrisNode();
    };

    DebrisNode::DebrisNode(void* node) : NodeBase_BSNiNode_ctor_NiNode(node, true)
    {
        shared = BSTSingletonSDMBase_pinstanceS_NVFlex;
        if (shared)
            _InterlockedIncrement((long*)&shared->refCount);
        NiObjectNET_SetName_2(BSFixedString("FLEX"));
    }
}
}   // namespace ns_NVFlex_DebrisNode_ctor_NiNode

// @f4 0x140265d30  shared/nvflex/DebrisNode.cpp:87
namespace ns_NVFlex_DebrisNode_AttachRigidBody {



extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct GeometryVisitor
{
};

void BSVisit_TraverseScenegraphGeometries_lambda_16cc9d12(NiAVObject* apObject, const GeometryVisitor& arVisitor);

namespace NVFlex
{
    class DebrisInstanceManager
    {
    public:
        void AddDebrisInstance(NiAVObject* node);
    };

    class DebrisNode : public NiNode
    {
    public:
        DebrisInstanceManager* m_instanceManager;

        void AttachRigidBody(NiAVObject* node);
    };

    // src: PC_PDB_2019 0x140265d30
    void DebrisNode::AttachRigidBody(NiAVObject* node)
    {
        if (node)
        {
            TaskQueueInterface_pInstance->QueueNodeAttach(node, this, true, false);
            BSVisit_TraverseScenegraphGeometries_lambda_16cc9d12(node, GeometryVisitor());
            m_instanceManager->AddDebrisInstance(node);
        }
    }
}
}   // namespace ns_NVFlex_DebrisNode_AttachRigidBody

// @f4 0x140265d90  shared/nvflex/DebrisNode.cpp:114
uint64_t NVFlex_DebrisInstanceManager_RemoveDebrisInstance(uint64_t);
uint64_t TaskQueueInterface_QueueNodeDetach(uint64_t, uint64_t);

extern uint64_t TaskQueueInterface_pInstance;

void NVFlex_DebrisNode_DetachRigidBody(uint64_t self, uint64_t node)
{
    if (!(node == 0)) {
        const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self + 0x140);
        NVFlex_DebrisInstanceManager_RemoveDebrisInstance(value101);
        const uint64_t value251 = TaskQueueInterface_pInstance;
        TaskQueueInterface_QueueNodeDetach(value251, node);
    }
}

// @f4 0x140265de0  shared/nvflex/DebrisNode.cpp:77
namespace ns_DebrisNode_lambda_e306b361_operator_call {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x140];
	unsigned __int64 u140;
};

void NVFlex_DebrisInstanceManager_RemoveDebrisInstance(unsigned __int64);

unsigned int DebrisNode_lambda_e306b361_operator_call(Object* apThis)
{
	NVFlex_DebrisInstanceManager_RemoveDebrisInstance(apThis->p0->u140);
	return BSContainer::Continue;
}
}   // namespace ns_DebrisNode_lambda_e306b361_operator_call

// @f4 0x140265e10  shared/nvflex/DebrisNode.cpp:95
namespace ns_DebrisNode_lambda_16cc9d12_operator_call {
// The RTTI descriptor the object's kind must match.  src: RTTI
extern "C" char BSLightingShaderProperty_ms_RTTI;

struct Object;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct ObjectVTable {
    void* pad000[0x10 / 8];
    void* (*kind)(Object*);  // 0x10
};

// The object reached through the argument: its table and the flags at 0xe2.
// src: reasoned name
struct Object {
    ObjectVTable* vtable;  // 0x000
    uint8_t pad008[0xda];
    uint16_t flags;        // 0x0e2
};

// The argument holding the object reference.  src: reasoned name
struct Holder {
    uint8_t pad000[0x138];
    Object* object;  // 0x138
};

// Marks the referenced object when it is of the expected kind.  src: reasoned name
int DebrisNode_lambda_16cc9d12_operator_call(void* self, Holder* geom)
{
    Object* object = geom->object;
    if (object != NULL) {
        if (object->vtable->kind(object) == &BSLightingShaderProperty_ms_RTTI)
            object->flags = 1;
    }

    return BSVisit::Continue;
}
}   // namespace ns_DebrisNode_lambda_16cc9d12_operator_call

// @f4 0x140265e60  shared/nvflex/DebrisNode.cpp:103
namespace ns_DebrisNode_lambda_16cc9d12_helper_func_cdecl {
class NiObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t GetRTTI() = 0;
};

extern unsigned char BSLightingShaderProperty_ms_RTTI[];

uint32_t DebrisNode_lambda_16cc9d12_helper_func_cdecl(uint64_t geom)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(geom + 0x138);
    if (value1 == 0) {
        return BSVisit::Continue;
    }
    const uint64_t callResult1 = reinterpret_cast<NiObject*>(value1)->GetRTTI();
    if (callResult1 != reinterpret_cast<uintptr_t>(BSLightingShaderProperty_ms_RTTI)) {
        return BSVisit::Continue;
    }
    *reinterpret_cast<uint16_t*>(value1 + 0xe2) = static_cast<uint16_t>(1);
    return BSVisit::Continue;
}
}   // namespace ns_DebrisNode_lambda_16cc9d12_helper_func_cdecl

// @f4 0x140265f00  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_e306b361 {
void NVFlex_DebrisInstanceManager_RemoveDebrisInstance(__int64, __int64);

static inline bool HasMoreChildren(uint32_t index, uint16_t count)
{
    return index < count && index <= count;
}

int NiNode_ForEachChild_lambda_e306b361(__int64 self, __int64 aFunctor)
{
    uint64_t functor = (uint64_t)aFunctor;
    uint64_t node = (uint64_t)self;
    uint32_t index = 0;
    while (HasMoreChildren(index, *(uint16_t*)(node + 0x132)))
    {
        uint64_t* children = (uint64_t*)(*(uint64_t*)(node + 0x128));
        uint64_t child = children[index];
        if (child != 0)
        {
            uint64_t holder = *(uint64_t*)functor;
            uint64_t target = *(uint64_t*)(holder + 0x140);
            NVFlex_DebrisInstanceManager_RemoveDebrisInstance((__int64)target, (__int64)child);
        }
        ++index;
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_e306b361

// @f4 0x140265f70  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_16cc9d12 {
class NiRTTI;
extern const NiRTTI BSLightingShaderProperty_ms_RTTI;
class NiNode;
class BSGeometry;
class NiAVObject;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual class BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual class NiGeometry* IsNiGeometry();
    virtual BSGeometry* IsGeometry();
};

template<class T> struct NiPointer { T* m_pObject; };

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<class NiTimeController> m_spControllers;
    class NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<class NiCollisionObject> m_spCollisionObject;
    unsigned __int64 m_uFlags, uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};


class NiNode : public NiAVObject {
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};
class NiProperty : public NiObjectNET {};
class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class NiShadeProperty : public NiProperty {};
class BSShaderProperty : public NiShadeProperty {
public:
    struct RenderPassArray { class BSRenderPass* pPassList; };
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList, kDebugRenderPassList;
    class BSFadeNode* pFadeNode;
    class BSEffectShaderData* pEffectData;
    class BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int ClearRenderPassesLock;
};
class BSLightingShaderProperty : public BSShaderProperty {
public:
    NiColorA kProjectedUVParams, kProjectedUVColor;
    RenderPassArray kDepthMapRenderPassListA[3];
    class BSRenderPass* pDepthRenderPass;
    RenderPassArray kForwardPassList;
    class NiColor* pEmitColor;
    BSFixedString rootName;
    float fEmitColorScale, fForcedDarkness, fSpecularLODFade, fEnvmapLODFade;
    unsigned int uiBaseTechniqueID, ClearCommandBufferCount;
    unsigned short usDebugTintIndex, uiStencilRef;
};

namespace BSVisit {
enum BSVisitControl { Continue, Stop };
}

namespace BSVisit {
struct DebrisGeometryVisitor {
    BSVisitControl operator()(BSGeometry* geometry) const {
        NiProperty* property = geometry->spProperties[1].m_pObject;
        if (property && property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
            static_cast<BSLightingShaderProperty*>(property)->uiStencilRef = 1;
        return Continue;
    }
};

// src: PC_PDB_2019 0x140265f70
template<class Visitor>
BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const Visitor& visitor)
{
    BSVisit::BSVisitControl result = BSVisit::Continue;
    if (apAVObject) {
        if (BSGeometry* geometry = apAVObject->IsGeometry()) {
            result = visitor(geometry);
        } else if (NiNode* node = apAVObject->IsNode()) {
            const unsigned int count = node->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < count && result != BSVisit::Stop; ++i) {
                NiAVObject* child = node->m_kChildren.m_pBase[i].m_pObject;
                result = TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}

template BSVisitControl TraverseScenegraphGeometries<DebrisGeometryVisitor>(NiAVObject*, const DebrisGeometryVisitor&);
}

}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_16cc9d12

// @f4 0x1402660a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void NVFlex_DebrisNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* NVFlex_DebrisNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NVFlex_DebrisNode_dtor(apArg1, apArg2);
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

// @f4 0x140266110  shared/nvflex/DebrisNode.h:30
namespace ns_NVFlex_DebrisNode_GetRTTI {
class NiObject;
class NiRTTI;

extern "C" NiRTTI NVFlex_DebrisNode_ms_RTTI;

// src: RTTI and class-name string, NVFlex::DebrisNode::GetRTTI, slot 2.
extern "C" const NiRTTI* NVFlex_DebrisNode_GetRTTI(const NiObject*)
{
    return &NVFlex_DebrisNode_ms_RTTI;
}
}   // namespace ns_NVFlex_DebrisNode_GetRTTI

// @f4 0x140266120  bscore/bstsingleton.h:200
extern void* BSTSingletonSDMBase_pinstanceS_NVFlex;

void* BSTSingletonSDM_QInstance_NVFlex()
{
    return BSTSingletonSDMBase_pinstanceS_NVFlex;
}

// @f4 0x140266130  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_NVFlex {
// A global singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_NVFlex;

// Returns the singleton stored at BSTSingletonSDMBase_pinstanceS_NVFlex.
void* BSTSingletonSDMBase_QInstance_NVFlex()
{
    return BSTSingletonSDMBase_pinstanceS_NVFlex;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_NVFlex

// @f4 0x140266140  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_NVFlex_DebrisInstanceManager_Release {
// NiPointer_NVFlex_DebrisInstanceManager_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class DebrisInstanceManager {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_NVFlex_DebrisInstanceManager_Release(DebrisInstanceManager* a_object);
};

void Object::NiPointer_NVFlex_DebrisInstanceManager_Release(DebrisInstanceManager* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->DeleteThis();
    }
}
}   // namespace ns_NiPointer_NVFlex_DebrisInstanceManager_Release

// @f4 0x1429bd590  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisNode;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisNode(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisNode);
}

// @f4 0x1429bd5a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisNode {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisNode;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisNode(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisNode

// @f4 0x1429bd5b0  shared/nvflex/DebrisNode.cpp:31
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t NVFlex_DebrisNode_ms_RTTI;
extern uint8_t BSNiNode_ms_RTTI;
}

// src: string DebrisNode; registers this Gamebryo type.
void RegisterType_DebrisNode()
{
    NiRTTI_ctor(&NVFlex_DebrisNode_ms_RTTI, "DebrisNode", &BSNiNode_ms_RTTI);
}

// @f4 0x142b60cd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DebrisNode

// @f4 0x142b60ce0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DebrisNode()
{
}
