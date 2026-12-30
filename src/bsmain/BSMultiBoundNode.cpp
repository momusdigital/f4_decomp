// Functions of bsmain/BSMultiBoundNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "shared/InstancePool.h"
#include "shared/PoolState.h"
#include "shared/NiBinaryStream.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"
#include "types/BSMultiBound.h"
#include "types/BSMultiBoundNode.h"

// @f4 0x141cd84e0  bsmain/BSMultiBoundNode.cpp:139
namespace ns_BSMultiBoundNode_CopyMembers {
uint64_t BSNiNode_CopyMembers();
class BSMultiBound {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t CreateClone(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint32_t BSMultiBoundNode_CopyMembers(BSMultiBoundNode* self, uint64_t pDest, uint64_t arCloneData)
{
    BSNiNode_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<char*>(self) + 0x140);
    const uint64_t callResult421 = reinterpret_cast<BSMultiBound*>(value291)->CreateClone(arCloneData);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(pDest + 0x140);
    if (!(value481 == callResult421)) {
        if (!(callResult421 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult421)->value);
        }
        *reinterpret_cast<uint64_t*>(pDest + 0x140) = callResult421;
        if (!(value481 == 0)) {
            const uint32_t atomicValue811 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value481)->value));
            if (!(atomicValue811 != 0)) {
                const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value481);
                reinterpret_cast<NiRefObject*>(value481)->DeleteThis();
            }
        }
    }
    const uint32_t value931 = self->CullingMode;
    *reinterpret_cast<uint32_t*>(pDest + 0x148) = value931;
    return value931;
}
}   // namespace ns_BSMultiBoundNode_CopyMembers

// @f4 0x141cd8560  bsmain/BSMultiBoundNode.cpp:156
uint64_t NiNode_LoadBinary();
uint64_t NiStream_ReadLinkID(uint64_t);
class DispatchInterface141cd8560_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSMultiBoundNode_LoadBinary(uint64_t self, uint64_t arStream)
{
    NiNode_LoadBinary();
    const uint64_t callResult2 = NiStream_ReadLinkID(arStream);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arStream + 0x8);
    if (value3 < 0x4e) {
        return callResult2;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arStream + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141cd8560_3d*>(value4)->Invoke(self + 0x148, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult3);
    return callResult3;
}

// @f4 0x141cd85c0  bsmain/BSMultiBoundNode.cpp:170
namespace ns_BSMultiBoundNode_LinkObject {
uint64_t NiNode_LinkObject();
uint64_t NiStream_GetObjectFromLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t BSMultiBoundNode_LinkObject(uint64_t self, uint64_t arStream)
{
    NiNode_LinkObject();
    const uint64_t callResult241 = NiStream_GetObjectFromLinkID(arStream);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self + 0x140);
    if (value291 == callResult241) {
        return callResult241;
    } else {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x140) = callResult241;
        if (value291 == 0) {
            return callResult241;
        } else {
            const uint32_t atomicValue621 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (atomicValue621 != 0) {
                return callResult241;
            } else {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value291);
                const uint64_t callResult711 = reinterpret_cast<NiRefObject*>(value291)->DeleteThis();
                return callResult711;
            }
        }
    }
}
}   // namespace ns_BSMultiBoundNode_LinkObject

// @f4 0x141cd8620  bsmain/BSMultiBoundNode.cpp:184
extern "C" bool NiNode_RegisterStreamables(void* self, void* arg);

struct Cls_141cd8620 {
    uint8_t unk00[0x140];
    void* ptr140;
};

extern "C" bool BSMultiBoundNode_RegisterStreamables(Cls_141cd8620* self, void* arg)
{
    if (!NiNode_RegisterStreamables(self, arg)) {
        return false;
    }
    void* obj = self->ptr140;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[0xe8 / 8]);
    fn(obj, arg);
    return true;
}

// @f4 0x141cd8670  bsmain/BSMultiBoundNode.cpp:200
namespace ns_BSMultiBoundNode_SaveBinary {
// Writes a multi-bound node: its node data, a link to its multi-bound object, then its culling mode.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class BSMultiBoundNode;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiStream;


// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiNode)
class NiNode : public NiObject
{
public:
    void NiNode_SaveBinary(NiStream& stream);   // NiNode::SaveBinary, the base class's own
};


// src: RTTI (BSMultiBoundNode); its two fields as the NIF format names them (NifTools nif.xml).
class BSMultiBoundNode : public NiNode
{
public:
    void BSMultiBoundNode_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x130];
    BSMultiBound* multiBound;
    uint32_t cullingMode;
};

void BSMultiBoundNode::BSMultiBoundNode_SaveBinary(NiStream& arStream)
{
    NiNode::NiNode_SaveBinary(arStream);
    arStream.SaveLinkID(multiBound);
    arStream.ostr->Write(&cullingMode, sizeof(cullingMode));
}
}   // namespace ns_BSMultiBoundNode_SaveBinary

// @f4 0x141cd86d0  bsmain/BSMultiBoundNode.cpp:214
namespace ns_BSMultiBoundNode_IsEqual {
// Compares the node with another as any node does, then answers whether both have the same multi-bound (the node comparison's own answer is not used).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (NiObject)
// src: RTTI (NiNode; bases NiAVObject, NiObjectNET)
class NiNode : public NiObject
{
public:
    bool NiNode_IsEqual(NiObject* object);   // NiNode's IsEqual (src: CommonLibF4 NiObject.h, slot 1F)
};

// src: RTTI (BSNiNode)
class BSNiNode : public NiNode
{
};

// src: RTTI (BSMultiBoundNode); the field as the NIF format names it (src: nif.xml (NifTools), Multi Bound).
class BSMultiBoundNode : public BSNiNode
{
public:
    bool BSMultiBoundNode_IsEqual(NiObject* object);   // IsEqual

    unsigned char unknown010[0x130];
    BSMultiBound* multiBound;   // 140
};

bool BSMultiBoundNode::BSMultiBoundNode_IsEqual(NiObject* apObject)
{
    NiNode::NiNode_IsEqual(apObject);
    if (multiBound != static_cast<BSMultiBoundNode*>(apObject)->multiBound)
        return false;
    return true;
}
}   // namespace ns_BSMultiBoundNode_IsEqual

// @f4 0x141cd8710  bsmain/BSMultiBoundNode.cpp:233
namespace ns_BSMultiBoundNode_CreateObject {
// BSMultiBoundNode_CreateObject: BSMultiBoundNode creation function: allocates a 16-byte aligned node from the
// small-block pool, builds the NiNode base, installs the vtable and clears the multi-bound
// fields.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void* MemoryManager_Allocate(InstancePool* a_pool, unsigned long long a_size, unsigned int a_alignment, bool a_aligned);

class BSMultiBound;
class BSMultiBoundNode
{
public:
    virtual ~BSMultiBoundNode() {}

    void BSNiNode_ctor();

    unsigned char pad008[0x138];
    BSMultiBound* multiBound;
    unsigned int cullingMode;
    unsigned char pad14c[0x4];
};

BSMultiBoundNode* BSMultiBoundNode_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence.state != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BSMultiBoundNode* node = static_cast<BSMultiBoundNode*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x150, 0x10, true));
    if (node) {
        node->BSNiNode_ctor();
        // The empty destructor emits no vptr store under Clang. The loader
        // must dispatch to BSMultiBoundNode to consume its two extra fields.
        extern void* BSMultiBoundNode_vftable[];
        *reinterpret_cast<void***>(node) = BSMultiBoundNode_vftable;
        node->multiBound = 0;
        *reinterpret_cast<unsigned long long*>(&node->cullingMode) = 0;
        return node;
    }
    return 0;
}
}   // namespace ns_BSMultiBoundNode_CreateObject

// @f4 0x141cd8790  bsmain/BSMultiBoundNode.cpp:49
namespace ns_BSMultiBoundNode_ctor {
struct BSMultiBoundNode
{
	void** pVtable;
	char pad08[0x138];
	unsigned __int64 spMultiBound;
	unsigned __int64 u148;
};
extern void* BSMultiBoundNode_vftable[];
void BSNiNode_ctor(BSMultiBoundNode* apThis);

BSMultiBoundNode* BSMultiBoundNode_ctor(BSMultiBoundNode* apThis)
{
	BSNiNode_ctor(apThis);
	apThis->pVtable = BSMultiBoundNode_vftable;
	apThis->spMultiBound = 0;
	apThis->u148 = 0;
	return apThis;
}
}   // namespace ns_BSMultiBoundNode_ctor

// @f4 0x141cd87d0  bsmain/BSMultiBoundNode.cpp:108
namespace ns_BSMultiBoundNode_ctor_NiNode {
class NiNode;
extern "C" void BSNiNode_ctor_NiNode(void* self, void* param, uint8_t flag);
extern "C" void* BSMultiBoundNode_vftable;

class BSMultiBound;
struct BSMultiBoundNode {
    void* vtable;
    uint8_t unk08[0x138];
    BSMultiBound* spMultiBound;
    void* unk148;
};

extern "C" BSMultiBoundNode* BSMultiBoundNode_ctor_NiNode(BSMultiBoundNode* self, NiNode* apNode)
{
    BSNiNode_ctor_NiNode(self, apNode, 1);
    self->vtable = &BSMultiBoundNode_vftable;
    self->spMultiBound = nullptr;
    self->unk148 = nullptr;
    return self;
}
}   // namespace ns_BSMultiBoundNode_ctor_NiNode

// @f4 0x141cd8810  bsmain/BSMultiBoundNode.cpp:115
namespace ns_BSMultiBoundNode_dtor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class BSMultiBound
{
public:
    virtual ~BSMultiBound();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;      // 0x08
};

class Handle_141cd8810
{
public:
    ~Handle_141cd8810() throw()
    {
        BSMultiBound* p = object;
        if (p && AtomicDecrement((long*)&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }

    void Reset() throw()
    {
        BSMultiBound* p = object;
        if (p) {
            object = 0;
            if (AtomicDecrement((long*)&p->m_uiRefCount) == 0)
                p->DeleteThis();
        }
    }

    BSMultiBound* object;
};

class Base_BSNiNode_dtor
{
public:
    virtual void v0();
    virtual ~Base_BSNiNode_dtor() throw();

    char pad08[0x140 - 0x8];
};

class BSMultiBoundNode : public Base_BSNiNode_dtor
{
public:
    virtual ~BSMultiBoundNode() throw();

    Handle_141cd8810 multiBound;    // 0x140
};

BSMultiBoundNode::~BSMultiBoundNode() throw()
{
    multiBound.Reset();
}
}   // namespace ns_BSMultiBoundNode_dtor

// @f4 0x141cd8880  bsmain/BSMultiBoundNode.cpp:54
class BSMultiBoundRoom;

BSMultiBoundRoom* BSMultiBoundNode_IsMultiBoundNode(BSMultiBoundRoom* self)
{
    return self;
}

// @f4 0x141cd8a20  bsmain/BSMultiBoundNode.cpp:387
namespace ns_BSMultiBoundNode_UpdateWorldBound {
// src: PC_PDB_2019 0x141cd8a20

class NiBound
{
public:
    void Set(const NiPoint3& center, float radius)
    {
        m_kCenter = center;
        m_fRadius = radius;
    }
    void Merge(const NiBound*);
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};
class BSMultiBoundShape
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void QType();
    virtual void QMultiBoundRadius();
    virtual void Slot42();
    virtual void Slot43();
    virtual void WithinFrustum();
    virtual void CompletelyWithinFrustum();
    virtual bool GetNiBound(NiBound*);
};
class BSMultiBound
{
public:
    unsigned char prefix[0x18];
    NiPointer<BSMultiBoundShape> spShape;
};
class NiAVObject
{
public:
    virtual void UpdateWorldBound();
    unsigned char beforeBound[0xa8];
    NiBound worldBound;
    unsigned char remaining[0x60];
};
template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* data;
    unsigned short capacity, freeIndex, size, growth;
    T& operator[](unsigned int i) const { return data[i]; }
};
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > children;
    unsigned char nodeTail[8];
};
class BSNiNode : public NiNode {};
class BSCullingProcess
{
public:
    enum BSCPCullingType : int;
};
class BSMultiBoundNode : public BSNiNode
{
public:
    virtual void UpdateWorldBound();
    NiPointer<BSMultiBound> spMultiBound;
    BSCullingProcess::BSCPCullingType CullingMode;
    float fLastAccumTime;
};
static_assert(sizeof(BSMultiBoundNode) == 0x150, "BSMultiBoundNode layout");

void BSMultiBoundNode::UpdateWorldBound()
{
    if (spMultiBound && spMultiBound->spShape)
    {
        spMultiBound->spShape->GetNiBound(&worldBound);
        return;
    }

    unsigned int count = children.freeIndex;
    worldBound.m_iRadiusAsInt = 0;
    unsigned int i = 0;
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
        {
            worldBound.Set(child->worldBound.m_kCenter, child->worldBound.m_fRadius);
            ++i;
            break;
        }
    }
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
            worldBound.Merge(&child->worldBound);
    }
}
}   // namespace ns_BSMultiBoundNode_UpdateWorldBound

// @f4 0x141cd8d10  bsmain/BSMultiBoundNode.cpp:87
namespace ns_BSMultiBoundNode_UpdateUpwardPass {
// The upward update pass of a multi-bound node: the node's own pass, then the world bound is updated.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class NiUpdateData;


// src: RTTI (NiNode)
class NiNode : public NiAVObject
{
public:
    void NiNode_UpdateUpwardPass(NiUpdateData& data);   // NiNode::UpdateUpwardPass (src: CommonLibF4 NiNode.h, slot 0x42)
};

// src: RTTI (BSMultiBoundNode)
class BSMultiBoundNode : public NiNode
{
public:
    void BSMultiBoundNode_UpdateUpwardPass(NiUpdateData& data);
};

void BSMultiBoundNode::BSMultiBoundNode_UpdateUpwardPass(NiUpdateData& arData)
{
    NiNode::NiNode_UpdateUpwardPass(arData);
    UpdateWorldBound();
}
}   // namespace ns_BSMultiBoundNode_UpdateUpwardPass

// @f4 0x141cd8d40  bsmain/BSMultiBoundNode.cpp:98
class BSMultiBoundNode;

int BSMultiBoundNode_GetMultiBoundRoom(const BSMultiBoundNode*)
{
    return 0;
}

// @f4 0x141cd8d50  bsmain/BSMultiBoundNode.cpp:466
namespace ns_BSMultiBoundNode_FindMultiboundNode {
// src: PC_PDB_2019 0x141cd8d50
class NiRTTI
{
public:
    const char* name;
    const NiRTTI* base;
};
extern "C" const NiRTTI BSMultiBoundNode_ms_RTTI;

class NiObjectNET
{
public:
    virtual ~NiObjectNET();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
private:
    unsigned char objectState[0x20];
};

class NiNode;
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    unsigned char sceneState[0xf0];
};
class NiNode : public NiAVObject { unsigned char childState[0x20]; };
class BSNiNode : public NiNode {};
class BSCullingProcess { public: enum BSCPCullingType : int; };

class BSMultiBoundNode : public BSNiNode
{
public:
    static BSMultiBoundNode* FindMultiboundNode(NiAVObject* apObject);
    NiPointer<BSMultiBound> spMultiBound;
    BSCullingProcess::BSCPCullingType CullingMode;
    float fLastAccumTime;
};

static_assert(sizeof(NiAVObject) == 0x120, "NiAVObject layout");
static_assert(sizeof(BSMultiBoundNode) == 0x150, "BSMultiBoundNode layout");

inline BSMultiBoundNode* ExactCast(NiAVObject* p)
{
    if (p && p->GetRTTI() == &BSMultiBoundNode_ms_RTTI)
        return static_cast<BSMultiBoundNode*>(p);
    return 0;
}

BSMultiBoundNode* BSMultiBoundNode::FindMultiboundNode(NiAVObject* apObject)
{
    if (apObject)
    {
        while (!ExactCast(apObject))
        {
            if (!apObject->m_pkParent)
                return 0;
            apObject = apObject->m_pkParent;
        }
    }
    if (apObject && apObject->GetRTTI() == &BSMultiBoundNode_ms_RTTI)
        return static_cast<BSMultiBoundNode*>(apObject);
    return 0;
}
}   // namespace ns_BSMultiBoundNode_FindMultiboundNode

// @f4 0x141cd8dc0  bsmain/BSMultiBoundNode.cpp:483
namespace ns_BSMultiBoundNode_QPointWithin {
// A multi-bound scene node.  Only the member forwarded by this virtual is
// modelled.  src: RTTI (BSMultiBoundNode)
class BSMultiBound;
struct BSMultiBoundNode {
    uint8_t pad000[0x140];  // 0x000
    BSMultiBound* multiBound;       // 0x140
};

extern "C" bool BSMultiBound_GetPointWithin(void* multiBound);

// Forwards the query to the node's multi bound.  src: reasoned name (RTTI:
// BSMultiBoundNode, vtable slot 68)
bool BSMultiBoundNode_Forward(BSMultiBoundNode* self)
{
    return BSMultiBound_GetPointWithin(self->multiBound);
}
}   // namespace ns_BSMultiBoundNode_QPointWithin

// @f4 0x141cd8de0  bsmain/BSMultiBoundNode.cpp:492
namespace ns_BSMultiBoundNode_CheckBound_NiBound {
// Whether the node's multi-bound data passes its check against a bound.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class BSMultiBound;

// src: CommonLibF4 NiBound.h
class NiBound;

// The multi-bound's data as the NIF format names its type (src: nif.xml (NifTools), BSMultiBoundData); slots
// after NiObject's by their vtable offset.
class BSMultiBoundShape : public NiObject
{
public:
    virtual void QType();
    virtual void QMultiBoundRadius();
    virtual bool unknown150(const BSMultiBound& bound);
    virtual bool unknown158(const NiBound& bound);
};

// src: RTTI (BSMultiBound); the field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSMultiBound : public NiObject
{
public:
    unsigned char unknown010[0x8];
    BSMultiBoundShape* data;   // 018
};

// src: RTTI (BSMultiBoundNode); the field as the NIF format names it (src: nif.xml (NifTools), Multi Bound).
class BSMultiBoundNode : public NiObject
{
public:
    bool BSMultiBoundNode_CheckBound_NiBound(const NiBound& bound);

    unsigned char unknown010[0x130];
    BSMultiBound* multiBound;   // 140
};

bool BSMultiBoundNode::BSMultiBoundNode_CheckBound_NiBound(const NiBound& aTargetBound)
{
    return multiBound->data->unknown158(aTargetBound);
}
}   // namespace ns_BSMultiBoundNode_CheckBound_NiBound

// @f4 0x141cd8e00  bsmain/BSMultiBoundNode.cpp:505
namespace ns_BSMultiBoundNode_CheckBound_BSMultiBound {
// Whether the node's multi-bound data passes its check against another multi-bound.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class BSMultiBound;

// src: CommonLibF4 NiBound.h
class NiBound;

// The multi-bound's data as the NIF format names its type (src: nif.xml (NifTools), BSMultiBoundData); slots
// after NiObject's by their vtable offset.
class BSMultiBoundShape : public NiObject
{
public:
    virtual void QType();
    virtual void QMultiBoundRadius();
    virtual bool unknown150(const BSMultiBound& bound);
    virtual bool unknown158(const NiBound& bound);
};

// src: RTTI (BSMultiBound); the field as the NIF format names it (src: nif.xml (NifTools), Data).
class BSMultiBound : public NiObject
{
public:
    unsigned char unknown010[0x8];
    BSMultiBoundShape* data;   // 018
};

// src: RTTI (BSMultiBoundNode); the field as the NIF format names it (src: nif.xml (NifTools), Multi Bound).
class BSMultiBoundNode : public NiObject
{
public:
    bool BSMultiBoundNode_CheckBound_BSMultiBound(const BSMultiBound& bound);

    unsigned char unknown010[0x130];
    BSMultiBound* multiBound;   // 140
};

bool BSMultiBoundNode::BSMultiBoundNode_CheckBound_BSMultiBound(const BSMultiBound& aTargetBound)
{
    return multiBound->data->unknown150(aTargetBound);
}
}   // namespace ns_BSMultiBoundNode_CheckBound_BSMultiBound

// @f4 0x141cd8e20  bsmain/BSMultiBoundNode.cpp:236
namespace ns_CreateNS_BSMultiBoundNode_Create {
void BSMultiBoundNode_CreateObject();

void CreateNS_BSMultiBoundNode_Create(void)
{
    BSMultiBoundNode_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSMultiBoundNode_Create

// @f4 0x141cd8e30  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
// Writes a 4-byte value from a_data through virtual 0x28 and advances the stream position by the bytes written.

class Stream141cd8e30
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual uint64_t Write(const void* a_data, uint32_t a_size);  // 28

	void NiBinaryStreamLoadEnum_BSCullingProcess_BSCPCullingType(const void* a_data);

	uint64_t position;  // 08
};

void Stream141cd8e30::NiBinaryStreamLoadEnum_BSCullingProcess_BSCPCullingType(const void* a_data)
{
	position += Write(a_data, 4);
}

// @f4 0x141cd8e50  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}

// @f4 0x141cd8e70  gamebryo/corelibs/nimain/NiStream.inl:42
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadEnum_BSCullingProcess_BSCPCullingType(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadEnum_BSCullingProcess_BSCPCullingType(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}

// @f4 0x141cd8ea0  gamebryo/corelibs/nimain/NiStream.inl:69
namespace ns_NiStreamSaveEnum_BSCullingProcess_BSCPCullingType {
// src: PDB 1.10.155  NiStreamSaveEnum<enum BSCullingProcess::BSCPCullingType>
// Writes one enum value to the stream's binary output, accounting for the
// number of bytes actually written.

class NiBinaryStream {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void Seek() = 0;
    virtual void GetPosition() = 0;
    virtual void GetBufferInfo() = 0;
    virtual void DoRead() = 0;
    virtual unsigned long long DoWrite(const void* data, unsigned int byteCount) = 0;

    unsigned long long m_uiAbsoluteCurrentPos; // +0x08
};

class NiStream {
public:
    char reserved[0x3a0];
    NiBinaryStream* m_pkOstr; // +0x3a0
};

void NiStreamSaveEnum_BSCullingProcess_BSCPCullingType(NiStream* kStream, const void* value)
{
    NiBinaryStream* out = kStream->m_pkOstr;
    out->m_uiAbsoluteCurrentPos += out->DoWrite(value, 4u);
}
}   // namespace ns_NiStreamSaveEnum_BSCullingProcess_BSCPCullingType

// @f4 0x141cd8ee0
namespace ns_BSMultiBoundNode_scalar_deleting_dtor {
extern "C" {
extern const void* const BSMultiBoundNode_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
}

struct BSMultiBound
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct BSMultiBoundNode
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t m_kChildren_m_pBase;
    uint64_t unk130;
    uint64_t unk138;
    BSMultiBound* spMultiBound;
};

void BSNiNode_dtor(BSMultiBoundNode* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, bool flag);

void* BSMultiBoundNode_scalar_deleting_dtor(BSMultiBoundNode* object, uint32_t flags)
{
    object->vtable = BSMultiBoundNode_vftable;

    BSMultiBound* oldHandle = object->spMultiBound;
    if (oldHandle)
    {
        object->spMultiBound = 0;
        long count0 = _InterlockedDecrement(&oldHandle->m_uiRefCount);
        if (count0 == 0)
            oldHandle->DeleteThis();
    }

    BSMultiBound* nextHandle = object->spMultiBound;
    if (nextHandle)
    {
        if (_InterlockedDecrement(&nextHandle->m_uiRefCount) == 0)
            nextHandle->DeleteThis();
    }

    BSNiNode_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_BSMultiBoundNode_scalar_deleting_dtor

// @f4 0x141cd8fa0  bsmain/BSMultiBoundNode.h:44
class NiRTTI;
class BSMultiBoundNode;
extern const NiRTTI BSMultiBoundNode_ms_RTTI;

// src: RTTI identifies the receiver of BSMultiBoundNode_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundNode_GetRTTI(const BSMultiBoundNode*)
{
    return &BSMultiBoundNode_ms_RTTI;
}

// @f4 0x141cd8fb0  bsmain/BSMultiBoundNode.h:65
struct Obj {
    char m_pad[0x148];
    int m_value;
};

int BSMultiBoundNode_QCullingMode(Obj* self) { return self->m_value; }

// @f4 0x142af4df0  bsmain/BSMultiBoundNode.cpp:34
namespace ns_init_BSMultiBoundNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundNode_ms_RTTI;
extern TypeInfo BSNiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundNode type by name.  src: STRING "BSMultiBoundNode"
void init_BSMultiBoundNode_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundNode_ms_RTTI, "BSMultiBoundNode", &BSNiNode_ms_RTTI);
}
}   // namespace ns_init_BSMultiBoundNode_ms_RTTI
