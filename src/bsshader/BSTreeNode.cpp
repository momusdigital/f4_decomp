// Functions of bsshader/BSTreeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "shared/PointerEntry.h"
#include "shared/SourceStruct.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "Setting.h"
#include "types/BSGeometry.h"
#include "types/NiRTTI.h"
#include "types/BSTreeNode.h"
#include "types/NiStream.h"
#include "NiAVObject.h"
#include "types/BSFadeNode.h"
#include "enums/BSVisit.h"

// @f4 0x1427d3cc0  bsshader/BSTreeNode.cpp:288
namespace ns_BSTreeNode_CreateClone {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Clone;
struct ArrayState {void* field0;void* field8;void* field10;void BSTArray_CopyTo_NiAVObject(ArrayState*);};
class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
struct BSTreeNode {
void* field0;
void* field8;
void* m_kName;
NiTimeController* m_spControllers;
NiExtraDataContainer* pExtra;
NiNode* m_pkParent;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
NiCollisionObject* m_spCollisionObject;
void* m_uFlags;
void* uiUserData;
void* field118;
void* field120;
void* m_kChildren_m_pBase;
void* field130;
void* field138;
void* field140;
void* field148;
void* kLightData_lLightList_pBuffer;
void* field158;
void* field160;
void* kGeomArray_pBuffer;
void* field170;
void* field178;
void* MergedGeomBounds_pBuffer;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
int field1e0,field1e4,field1e8,field1ec;ArrayState first,second;BSTreeNode* BSTreeNode_ctor();void BSLeafAnimNode_CopyMembers(BSTreeNode*,Clone*);BSTreeNode* BSTreeNode_CreateClone(Clone*);};
BSTreeNode* BSTreeNode::BSTreeNode_CreateClone(Clone* arCloneData){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);BSTreeNode* result=(BSTreeNode*)MemoryManager_Instance_cbuffer.Allocate(sizeof(BSTreeNode),16,true);if(result)result=result->BSTreeNode_ctor();else result=0;BSLeafAnimNode_CopyMembers(result,arCloneData);first.BSTArray_CopyTo_NiAVObject(&result->first);second.BSTArray_CopyTo_NiAVObject(&result->second);result->field1e0=field1e0;result->field1e4=field1e4;result->field1e8=field1e8;return result;}
}   // namespace ns_BSTreeNode_CreateClone

// @f4 0x1427d3d90  bsshader/BSTreeNode.cpp:299
namespace ns_BSTreeNode_CopyMembers {
// Copy the base subobject, the two trailing arrays and the three scalar fields.

void BSLeafAnimNode_CopyMembers(char* a, char* b);
void BSTArray_CopyTo_NiAVObject(char* a, char* b);

void BSTreeNode_CopyMembers(char* self, char* pDest)
{
    BSLeafAnimNode_CopyMembers(self, pDest);
    BSTArray_CopyTo_NiAVObject(self + 0x1f0, pDest + 0x1f0);
    BSTArray_CopyTo_NiAVObject(self + 0x208, pDest + 0x208);

    int* s = (int*)(self + 0x1e0);
    int* o = (int*)(pDest + 0x1e0);
    o[0] = s[0];
    o[1] = s[1];
    o[2] = s[2];
}
}   // namespace ns_BSTreeNode_CopyMembers

// @f4 0x1427d3e00  bsshader/BSTreeNode.cpp:85
namespace ns_BSTreeNode_LoadBinary {
class NiStream;

class NiBinaryStream
{
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void Seek() = 0;
    virtual void GetPosition() = 0;
    virtual void GetBufferInfo() = 0;
    virtual uint64_t Read(void* dst, uint32_t size) = 0;

    uint64_t m_uiAbsoluteCurrentPos; // +0x08
};

class NiStream
{
public:
    void ReadLinkID();

    char pad00[0x398];
    NiBinaryStream* buffer; // +0x398
};

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* self, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* self, uint32_t minCount, uint32_t frontCount,
    uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTreeNodeArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize)
    {
        bool result = true;
        if (newSize == 0) {
            if (this->data)
                size = 0;
        } else if (newSize != size) {
            if (newSize > this->capacity) {
                if (this->capacity == 0)
                    result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
                else
                    result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
                if (!result)
                    return false;
            }
        }
        size = newSize;
        return result;
    }
};

class BSLeafAnimNode
{
public:
    virtual void LoadBinary(NiStream& stream);

    char pad08[0x1e0];
};

class BSTreeNode : public BSLeafAnimNode
{
public:
    virtual void LoadBinary(NiStream& stream);

    uint32_t uiNumBranchesToAnimate;
    BSTreeNodeArray<uint64_t, BSTArrayHeapAllocator> childArray;  // +0x1f0
    BSTreeNodeArray<uint64_t, BSTArrayHeapAllocator> extraArray;  // +0x208
};

// src: PC_PDB_2019 0x1427d3e00
void BSTreeNode::LoadBinary(NiStream& arStream)
{
    BSLeafAnimNode::LoadBinary(arStream);

    int iSize;
    NiBinaryStream* buf = arStream.buffer;
    buf->m_uiAbsoluteCurrentPos += buf->Read(&iSize, sizeof(iSize));
    for (int i = 0; i < iSize; ++i)
        arStream.ReadLinkID();
    childArray.SetSize(iSize);

    buf = arStream.buffer;
    buf->m_uiAbsoluteCurrentPos += buf->Read(&iSize, sizeof(iSize));
    for (int i = 0; i < iSize; ++i)
        arStream.ReadLinkID();
    extraArray.SetSize(iSize);
    uiNumBranchesToAnimate = iSize;
}
}   // namespace ns_BSTreeNode_LoadBinary

// @f4 0x1427d3f80  bsshader/BSTreeNode.cpp:107
namespace ns_BSTreeNode_LinkObject {
NiObject* NiStream_GetObjectFromLinkID(NiStream& stream);  // NiStream::GetObjectFromLinkID

// src: RTTI (.?AVBSTreeNode@@, a BSLeafAnimNode); its two bone lists, filled from link IDs
struct BSTreeNode {
    uint8_t unk000[0x1f0];
    NiObject** kTrunkBones_pBuffer;       // 1F0
    void* unk1F8;
    uint32_t kTrunkBones_iSize;    // 200
    uint32_t unk204;
    NiObject** kBranchBones_pBuffer;       // 208
    void* unk210;
    uint32_t kBranchBones_iSize;    // 218
};

void BSLeafAnimNode_LinkObject(BSTreeNode* node, NiStream& stream);  // the base node's LinkObject

// src: modding community (NiObject::LinkObject, slot 28, overridden by BSTreeNode) and RTTI. Links the base node, then
// resolves both bone lists from the stream's link IDs.
void LinkObject(BSTreeNode* node, NiStream& arStream)
{
    BSLeafAnimNode_LinkObject(node, arStream);
    unsigned int i = 0;
    while (i < node->kTrunkBones_iSize) {
        NiObject** bones = node->kTrunkBones_pBuffer;
        bones[i++] = NiStream_GetObjectFromLinkID(arStream);
    }
    for (unsigned int j = 0; j < node->kBranchBones_iSize; ++j) {
        NiObject** bones = node->kBranchBones_pBuffer;
        bones[j] = NiStream_GetObjectFromLinkID(arStream);
    }
}
}   // namespace ns_BSTreeNode_LinkObject

// @f4 0x1427d4020  bsshader/BSTreeNode.cpp:221
namespace ns_BSTreeNode_RegisterStreamables {
struct TreeUpdateContext;

// Scene node of the tree system; the thirtieth virtual function applies an update.
class NiAVObject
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
    virtual bool Update(TreeUpdateContext* context);
};

// BSTArray<BSTreeNodeBase*>.
struct TreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    NiAVObject* operator[](uint32_t index) const { return static_cast<NiAVObject**>(data)[index]; }
};

// Tree node with two lists of child nodes.
class BSTreeNode : public NiAVObject
{
public:
    bool RegisterStreamables(TreeUpdateContext* context);

    uint8_t pad008[0x1e8];
    TreeNodeArray branches;  // 0x1f0
    TreeNodeArray leaves;    // 0x208
};

bool BSLeafAnimNode_RegisterStreamables(BSTreeNode* node, TreeUpdateContext* context);

// Applies the update to this node, then to every branch and leaf.
bool BSTreeNode::RegisterStreamables(TreeUpdateContext* arStream)
{
    if (!BSLeafAnimNode_RegisterStreamables(this, arStream))
        return false;
    for (uint32_t i = 0; i < branches.size; ++i)
        branches[i]->Update(arStream);
    for (uint32_t i = 0; i < leaves.size; ++i)
        leaves[i]->Update(arStream);
    return true;
}
}   // namespace ns_BSTreeNode_RegisterStreamables

// @f4 0x1427d40d0  bsshader/BSTreeNode.cpp:239
namespace ns_BSTreeNode_SaveBinary {
struct NiAVObject;

// Binary output with a running byte position.
struct NiBinaryStream
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Write(const void* data, uint32_t size);  // slot 6

    uint64_t m_uiAbsoluteCurrentPos;  // 0x08
};

// Stream that objects save themselves into.
struct NiStream
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveLinkID(NiAVObject* object);  // slot 11

    uint8_t pad08[0x3a0 - 0x08];
    NiBinaryStream* writer;  // 0x3a0
};

// BSTArray<NiAVObject*>.
struct NodeObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    NiAVObject* operator[](uint32_t index) const { return static_cast<NiAVObject**>(data)[index]; }
};

// Scene node of a tree, with its branch and leaf objects.
struct BSTreeNode
{
    void SaveBinary(NiStream& stream);

    uint8_t pad000[0x1f0];
    NodeObjectArray branches;  // 0x1f0
    NodeObjectArray leaves;    // 0x208
};

void BSLeafAnimNode_SaveBinary(BSTreeNode* node, NiStream* stream);

// Saves the base node, then the count and links of the branch objects and of the leaf objects.
void BSTreeNode::SaveBinary(NiStream& arStream)
{
    BSLeafAnimNode_SaveBinary(this, &arStream);

    uint32_t count = branches.size;
    NiBinaryStream* writer = arStream.writer;
    writer->m_uiAbsoluteCurrentPos += writer->Write(&count, 4);
    for (uint32_t i = 0; i < branches.size; ++i)
        arStream.SaveLinkID(branches[i]);

    count = leaves.size;
    writer = arStream.writer;
    writer->m_uiAbsoluteCurrentPos += writer->Write(&count, 4);
    for (uint32_t i = 0; i < leaves.size; ++i)
        arStream.SaveLinkID(leaves[i]);
}
}   // namespace ns_BSTreeNode_SaveBinary

// @f4 0x1427d41c0  bsshader/BSTreeNode.cpp:258
void BSLeafAnimNode_IsEqual();

void BSTreeNode_IsEqual(void)
{
    BSLeafAnimNode_IsEqual();
    return;
}

// @f4 0x1427d41d0  bsshader/BSTreeNode.cpp:75
namespace ns_BSTreeNode_CreateObject {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, bool);
void MemoryManager_UpdateInitState(void*, void*);
void BSTreeNode_ctor(void*);

void BSTreeNode_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 544, 16, true);
    if (result != 0) {
        BSTreeNode_ctor(result);
    }
}
}   // namespace ns_BSTreeNode_CreateObject

// @f4 0x1427d4230  bsshader/BSTreeNode.cpp:44
namespace ns_BSTreeNode_ctor {
extern "C" void BSLeafAnimNode_ctor(void* self);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t a, uint32_t b);
extern "C" uint8_t BSTreeNode_vftable[];
extern "C" uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct BSTreeNode {
    uint8_t unk00[0x108];
    uint64_t m_uFlags;
    uint8_t unk110[0xd0];
    uint64_t unk1e0;
    uint32_t uiNumBranchesToAnimate;
    uint8_t unk1ec[4];
    uint8_t unk1f0[0x18];
    uint8_t unk208[0x18];
};

extern "C" void* BSTreeNode_ctor(BSTreeNode* self)
{
    BSLeafAnimNode_ctor(self);
    *reinterpret_cast<void**>(self) = BSTreeNode_vftable;
    self->unk1e0 = 0;
    self->uiNumBranchesToAnimate = 0;
    uint8_t* rbx = self->unk1f0;
    BSTArrayHeapAllocator_ctor(rbx);
    BSTArrayBase_ctor(rbx + 0x10);
    void* rbp = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    void* functor[2];
    functor[0] = rbp;
    functor[1] = rbx;
    BSTArrayBase_InitialReserve(rbx + 0x10, functor, 0, 8);
    uint8_t* rbx2 = self->unk208;
    BSTArrayHeapAllocator_ctor(rbx2);
    BSTArrayBase_ctor(rbx2 + 0x10);
    functor[0] = rbp;
    functor[1] = rbx2;
    BSTArrayBase_InitialReserve(rbx2 + 0x10, functor, 0, 8);
    self->m_uFlags &= 0xfffffffeffffffffULL;
    return self;
}
}   // namespace ns_BSTreeNode_ctor

// @f4 0x1427d4310  bsshader/BSTreeNode.cpp:58
namespace ns_BSTreeNode_ctor_NiNode {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*) throw();
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t capacity, uint32_t itemSize) throw();

template <class T>
struct PtrArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    explicit PtrArray(uint32_t capacity) throw()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(T));
    }
};

struct ArrayPair
{
    void* first;
    void* second;
    ArrayPair(void* a, void* b) throw() : first(a), second(b) {}
};

struct Field1e4
{
    uint32_t value[2];
    Field1e4() throw() { value[0] = value[1] = 0; }
};

#pragma pack(push, 1)
class BSTreeNodeBase_BSLeafAnimNode_ctor_NiNode
{
public:
    BSTreeNodeBase_BSLeafAnimNode_ctor_NiNode() throw();
    virtual ~BSTreeNodeBase_BSLeafAnimNode_ctor_NiNode();
    uint8_t pad08[0x100];
    uint64_t flags108;      // 0x108
    uint8_t pad110[0x1e4 - 0x110];
};

// src: RTTI (vtable ??_7BSTreeNode@@6B@)
class BSTreeNode : public BSTreeNodeBase_BSLeafAnimNode_ctor_NiNode
{
public:
    BSTreeNode() throw();
    virtual ~BSTreeNode();

    Field1e4 field1e4;        // 0x1e4
    uint32_t pad1ec;
    PtrArray<void*> first;    // 0x1f0
    PtrArray<void*> second;   // 0x208
};
#pragma pack(pop)

void BSVisit_TraverseScenegraphAVObjects_DoFindBones(BSTreeNode* self, const ArrayPair& pair) throw();

BSTreeNode::BSTreeNode() throw() : first(0), second(0)
{
    BSVisit_TraverseScenegraphAVObjects_DoFindBones(this, ArrayPair(&first, &second));
    flags108 &= 0xfffffffeffffffffULL;
}
}   // namespace ns_BSTreeNode_ctor_NiNode

// @f4 0x1427d44b0  bsshader/BSTreeNode.cpp:268
void BSLeafAnimNode_OnVisible();

void BSTreeNode_OnVisible(void)
{
    BSLeafAnimNode_OnVisible();
    return;
}

// @f4 0x1427d44c0  bsshader/BSTreeNode.cpp:207
namespace ns_BSTreeNode_KillSkinnedTreeData {
struct BSTreeNode;

struct BSTreeNode
{
	char pad00[0x1e8];
	unsigned int uiNumBranchesToAnimate;
	char pad1ec[0x4];
	unsigned __int64 kTrunkBones_pBuffer;
	char pad1f8[0x8];
	unsigned int kTrunkBones_iSize;
	char pad204[0x14];
	unsigned int kBranchBones_iSize;
    unsigned int KillSkinnedTreeData();
};

unsigned int BSTreeNode::KillSkinnedTreeData()
{
	uiNumBranchesToAnimate = 0;
	if (kTrunkBones_pBuffer)
	{
	kTrunkBones_iSize = 0;
	}
	kTrunkBones_iSize = 0;
	kBranchBones_iSize = 0;
	return 0;
}
}   // namespace ns_BSTreeNode_KillSkinnedTreeData

// @f4 0x1427d44f0  bsshader/BSTreeNode.cpp:364
class BSTreeNode_GetMultiBoundNode_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();    virtual void* Get(); // 0x38
};

// Reasoned: Get of the object behind the handle at 0x128, or NULL.
struct BSTreeNode_GetMultiBoundNode_Owner
{
    void* BSTreeNode_GetMultiBoundNode();

    uint8_t                 unk000[0x128];
    BSTreeNode_GetMultiBoundNode_Object** handle; // 0x128
};

void* BSTreeNode_GetMultiBoundNode_Owner::BSTreeNode_GetMultiBoundNode()
{
    if (BSTreeNode_GetMultiBoundNode_Object* o = *handle)
        return o->Get();
    return NULL;
}

// @f4 0x1427d4510  bsshader/BSTreeNode.cpp:311
namespace ns_BSTreeNode_ProcessClone {
class NiCloningProcess;
class NiNode;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        auto uiKeyBits = reinterpret_cast<unsigned __int64>(akKey);
        BSCRC32::GenerateCRC(uiHash, uiKeyBits, 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};



class NiAVObject : public NiObject {
};

// src: PC_PDB_2019 (class name)
class NiNode : public NiAVObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (class and member names)
template <class T>
class BSTArrayOfPointers {
public:
    T* data;
    unsigned int capacity;
    uint32_t pad0C;
    unsigned int size;
    uint32_t pad14;
};

// src: PC_PDB_2019 (class and member names)
class BSTreeNode : public NiNode {
public:
    void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk10[0x1e0 - 0x10];
    float fDistanceBetweenLODTrees;
    unsigned int uiBranchAnimationRangeStart;
    unsigned int uiNumBranchesToAnimate;
    BSTArrayOfPointers<NiAVObject*> kTrunkBones;
    BSTArrayOfPointers<NiAVObject*> kBranchBones;
};

// src: PC_PDB_2019 0x1427d4510
void BSTreeNode::ProcessClone(NiCloningProcess& arCloneData)
{
    NiNode::ProcessClone(arCloneData);

    NiObject* pkClone = nullptr;
    if (arCloneData.m_kCloneMap.GetAt(this, pkClone)) {
        BSTreeNode* pkDest = static_cast<BSTreeNode*>(pkClone);
        for (unsigned int i = 0; i < kTrunkBones.size; ++i) {
            if (arCloneData.m_kCloneMap.GetAt(kTrunkBones.data[i], pkClone)) {
                pkDest->kTrunkBones.data[i] = static_cast<NiAVObject*>(pkClone);
            }
        }
        for (unsigned int i = 0; i < kBranchBones.size; ++i) {
            if (arCloneData.m_kCloneMap.GetAt(kBranchBones.data[i], pkClone)) {
                pkDest->kBranchBones.data[i] = static_cast<NiAVObject*>(pkClone);
            }
        }
    }
}
}   // namespace ns_BSTreeNode_ProcessClone

// @f4 0x1427d4710  bsshader/BSTreeNode.cpp:356
namespace ns_BSTreeNode_FindBones {
struct BSTreeNode {
    char pad00[0x1f0];
    char first[0x18];   // 1F0
    char second[1];     // 208
    void* FindBones(NiAVObject* target);
};
struct Pair {
    void* first;
    void* second;
};
void* BSVisit_TraverseScenegraphAVObjects_DoFindBones(void* target, Pair* pair);

// Calls BSVisit_TraverseScenegraphAVObjects_DoFindBones for the target with the object's two members at +0x1f0 and +0x208.
void* BSTreeNode::FindBones(NiAVObject* apAVObj)
{
    Pair findBonesFunctor;
    findBonesFunctor.first = first;
    findBonesFunctor.second = second;
    return BSVisit_TraverseScenegraphAVObjects_DoFindBones(apAVObj, &findBonesFunctor);
}
}   // namespace ns_BSTreeNode_FindBones

// @f4 0x1427d4750  bsshader/BSTreeNode.cpp:78
namespace ns_CreateNS_BSTreeNode_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, bool);
void MemoryManager_UpdateInitState(void*, void*);
void BSTreeNode_ctor(void*);

void CreateNS_BSTreeNode_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 544, 16, true);
    if (result != 0) {
        BSTreeNode_ctor(result);
    }
}
}   // namespace ns_CreateNS_BSTreeNode_Create

// @f4 0x1427d47b0  bsshader/BSTreeNode.cpp:195
void BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision(void* object, void*** slot);

// Asks BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision for a pointer through a pointer to it, starting from null.
void* FindFirstBoneWithCollision(void* object)
{
    void* value = 0;
    void** slot = &value;
    BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision(object, &slot);
    return value;
}

// @f4 0x1427d47e0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_NiAVObject {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item* T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_NiAVObject(const Unknown_Array* source, Unknown_Array* arDestArray)
{
    bool result = true;
    if (arDestArray->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            arDestArray->Data()[i++] = item;
        }
        arDestArray->BSTArray_NiAVObject_BSTArrayHeapAllocator_SetSize_ExtraDataList(source->size);
    } else if (arDestArray->capacity >= source->size || arDestArray->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = arDestArray->size;
        for (auto& item : *source) {
            if (i < count) {
                arDestArray->Data()[i] = item;
                ++i;
            } else {
                arDestArray->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_NiAVObject

// @f4 0x1427d4970  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_DoFindBones {
struct TraversalVisitor;

int DoFindBones_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoFindBones(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = DoFindBones_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoFindBones(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_DoFindBones

// @f4 0x1427d4a40  bsmain/bsnodevisitation.h:55
namespace ns_BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision {
struct NiNode;

struct NiAVObject
{
    virtual void* GetType();
    virtual void* AsGeometry();
    virtual void* AsLight();
    virtual void* AsCamera();
    virtual NiNode* AsNode();
};

class NiCollisionObject;
struct NiNode : NiAVObject
{
    unsigned char objectState[0xf8];
    NiCollisionObject* m_spCollisionObject;
    unsigned char nodeState[0x20];
    NiAVObject** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

enum VisitResult
{
    ContinueVisit,
    StopVisit
};

struct DoFindBoneWithCollision
{
    NiNode** pBone;

    VisitResult Visit(NiNode* node) const
    {
        if (node->m_spCollisionObject)
        {
            *pBone = node;
            return StopVisit;
        }
        return ContinueVisit;
    }
};

VisitResult BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision(NiAVObject* ap3D, const DoFindBoneWithCollision& visitor)
{
    VisitResult result = ContinueVisit;
    if (ap3D)
    {
        NiNode* node = ap3D->AsNode();
        if (node)
        {
            result = visitor.Visit(node);
            const uint32_t count = node->m_kChildren_m_usSize;
            for (uint32_t index = 0; index < count; ++index)
            {
                if (result == StopVisit)
                    break;
                NiAVObject* child = node->m_kChildren_m_pBase[index];
                if (child)
                    result = BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_DoFindBoneWithCollision

// @f4 0x1427d4b10  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1427d4bb0  bsshader/BSTreeNode.cpp:143
namespace ns_DoFindBones_operator_call {
class BSFixedString
{
public:
    void* BSFixedString_QString();
};

class NiAVObject
{
public:
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual void* GetObject();      // 0x20

    char pad08[8];
    BSFixedString m_kName;        // 0x10
};

void* BSstristr_BGSModelMaterialSwap(void* name, const char* key);
void BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_ExtraDataList(void* target, NiAVObject** node);

class Owner
{
public:
    int DoFindBones_operator_call(NiAVObject* node);

    void* first;                    // 0x00
    void* second;                   // 0x08
};

int Owner::DoFindBones_operator_call(NiAVObject* apAVObject)
{
    NiAVObject* n = apAVObject;
    if (n && n->GetObject())
    {
        void* str = n->m_kName.BSFixedString_QString();
        bool trunk = BSstristr_BGSModelMaterialSwap(str, "trunk") != 0;
        bool branch = BSstristr_BGSModelMaterialSwap(str, "branch") != 0;
        bool bone = BSstristr_BGSModelMaterialSwap(str, "bone") != 0;
        if (trunk && bone)
            BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_ExtraDataList(first, &apAVObject);
        else if (branch && bone)
            BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_ExtraDataList(second, &apAVObject);
    }
    return BSVisit::Continue;
}
}   // namespace ns_DoFindBones_operator_call

// @f4 0x1427d4c80
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSTreeNode_dtor(void*, int);

void* BSTreeNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTreeNode_dtor(apArg1, apArg2);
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

// @f4 0x1427d4ce0  bsshader/BSTreeNode.h:43
extern const NiRTTI BSTreeNode_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTreeNode::GetRTTI() const
{
    return &BSTreeNode_ms_RTTI;
}

// @f4 0x1427d4cf0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_NiAVObject_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_NiAVObject_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1427d4d30  bsshader/BSTreeNode.h:65
namespace ns_BSTreeNode_IsTreeNode {
class BSTreeNode;

BSTreeNode* BSTreeNode_IsTreeNode(BSTreeNode* self)
{
    return self;
}
}   // namespace ns_BSTreeNode_IsTreeNode

// @f4 0x1427d4d40  bscore/BSTArray.inl:492
struct Object {
    void** entries;
};

// Stores *value into entry index.
void BSTArray_NiAVObject_BSTArrayHeapAllocator_SetAt(Object* object, uint32_t index, void* const* value)
{
    object->entries[index] = *value;
}

// @f4 0x1427d4d50  bsshader/BSFadeNode.h:279

// Sets or clears bit 32 of the flags at +0x108.
void BSFadeNode::SetMeshLODUseBoundScale(bool set)
{
    if (set) {
        m_uFlags |= 0x100000000ull;
    } else {
        m_uFlags &= ~0x100000000ull;
    }
}

// @f4 0x1427d4d80  bscore/BSTArray.inl:276
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_NiAVObject_BSTArrayHeapAllocator_begin_BSTreeNode(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}

// @f4 0x1427d4da0  bscore/BSTArray.inl:297
extern "C" uint64_t* BSTArray_NiAVObject_BSTArrayHeapAllocator_end_BSTreeNode(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x142b4ad60  bsshader/BSTreeNode.cpp:17
namespace ns_init_BSTreeNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTreeNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTreeNode type by name.  src: STRING "BSTreeNode"
void init_BSTreeNode_ms_RTTI()
{
    NiRTTI_ctor(&BSTreeNode_ms_RTTI, "BSTreeNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_BSTreeNode_ms_RTTI

// @f4 0x142c08990


extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* BSTreeNode_fLeafAnimDampenDistEnd;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fLeafAnimDampenDistEnd:Display" (the key of the setting at BSTreeNode_fLeafAnimDampenDistEnd)
void DestroyINIPrefSetting_fLeafAnimDampenDistEnd_Display()
{
	BSTreeNode_fLeafAnimDampenDistEnd = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSTreeNode_fLeafAnimDampenDistEnd));
	Setting_dtor(&BSTreeNode_fLeafAnimDampenDistEnd);
}

// @f4 0x142c089d0
namespace ns_atexit_BSTreeNode_fLeafAnimDampenDistStart {


extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* BSTreeNode_fLeafAnimDampenDistStart;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fLeafAnimDampenDistStart:Display" (the key of the setting at BSTreeNode_fLeafAnimDampenDistStart)
void DestroyINIPrefSetting_fLeafAnimDampenDistStart_Display()
{
	BSTreeNode_fLeafAnimDampenDistStart = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSTreeNode_fLeafAnimDampenDistStart));
	Setting_dtor(&BSTreeNode_fLeafAnimDampenDistStart);
}
}   // namespace ns_atexit_BSTreeNode_fLeafAnimDampenDistStart
