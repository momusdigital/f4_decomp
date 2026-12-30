// Functions of shared/misc/BGSDecalManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "BSTArray.h"
#include <string.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <cstdint>
#include <cstring>
#include <DirectXMath.h>
#include <dxgiformat.h>
#include <immintrin.h>
#include "shared/Bucket.h"
#include "shared/DispatchObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedRef.h"
#include "shared/Point3.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefBase.h"
#include "shared/SourceStruct.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/TwoPointers.h"
#include "shared/RefCounted.h"
#include "shared/Part.h"
#include "NiPointer.h"
#include "shared/BSTMessageQueue.h"
#include "NiAVObject.h"
#include "fields/BSTriShape.h"
#include "fields/BGSImpactData.h"
#include "fields/BGSDecalNode.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x140180530  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDecalManager_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDecalManager_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDecalManager_lambda_3917b636_operator_call

// @f4 0x140180580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDecalManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDecalManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDecalManager_lambda_4b841932_operator_call

// @f4 0x1401805f0  bsmain/Setting.h:704
namespace ns_BGSDecalManager_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSDecalManager_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_BGSDecalManager_lambda_b4f61d57_operator_call

// @f4 0x140180650  bsmain/Setting.h:728
namespace ns_BGSDecalManager_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int BGSDecalManager_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* apSetting)
{
    if (apSetting)
        *state->result &= state->checker->Check(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_BGSDecalManager_lambda_8070c6ed_operator_call

// @f4 0x140180690  shared/misc/BGSDecalManager.cpp:396
namespace ns_BGSDecalManager_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

extern __declspec(thread) uint32_t etMemContextS;
extern const void* BSTCommonStaticMessageQueue_vftable_BGSDecalManager[];

// The lock-free ring behind the static message queue.
struct PendingDecalRing;
PendingDecalRing* BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(void* ring);

struct DecalArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// BSTCommonStaticMessageQueue<BGSDecalManager::PendingSkinnedDecal, 128>  src: RTTI
struct PendingSkinnedDecalQueue {
    const void* const* vtable;
    __declspec(align(128)) uint8_t storage[0x2000];
    PendingDecalRing* ring;

    void Construct() {
        vtable = BSTCommonStaticMessageQueue_vftable_BGSDecalManager;
        ring = storage ? (BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(storage), reinterpret_cast<PendingDecalRing*>(storage)) : 0;
    }
};

struct DecalSlots {
    uint32_t slots[63];
};

// The decal manager singleton; its constructor registers the instance first.  src: RTTI
struct BGSDecalManager {
    uint8_t singleton;
    uint32_t uiDecalsThisFrame;
    uint32_t uiSkinnedDecalsThisFrame;
    uint32_t uiDecalCount;
    uint32_t uiSkinnedDecalCount;
    PendingSkinnedDecalQueue pendingSkinnedDecals;
    DecalArray unk2180;
    DecalArray unk2198;
    uint32_t uiDecalNodeARemoveIter;
    DecalArray unk21B8;
    uint32_t uiNextDecalWriteIdx;
    DecalArray unk21D8;
    DecalSlots unk21F0;

    BGSDecalManager* BGSDecalManager_ctor();
};

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

BGSDecalManager* BGSDecalManager::BGSDecalManager_ctor() {
    BSTSingletonSDMBase_pinstanceS_BGSDecalManager = this;
    uiDecalsThisFrame = 0;
    uiSkinnedDecalsThisFrame = 0;
    uiDecalCount = 0;
    uiSkinnedDecalCount = 0;
    pendingSkinnedDecals.Construct();
    unk2180.Construct();
    unk2198.Construct();
    uiDecalNodeARemoveIter = 0;
    unk21B8.Construct();
    uiNextDecalWriteIdx = 0;
    unk21D8.Construct();
    uint32_t savedContext = etMemContextS;
    memset(&unk21F0, 0, sizeof(unk21F0));
    etMemContextS = savedContext;
    return this;
}
}   // namespace ns_BGSDecalManager_ctor

// @f4 0x1401807a0  shared/misc/BGSDecalManager.cpp:584
namespace ns_BGSDecalManager_dtor {
extern const void* const BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

void BGSDecalManager_RemoveAllDecals_bool(void* object, int mode);
void BSTArray_ForEach_BGSDecalEmitter(void* array, void* local);
void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor(void* component);
void BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor(void* component);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct MessageQueue
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSDecalManager
{
    uint8_t unk000[0x80];
    const void* const* vtable;
    uint8_t unk088[0x2078];
    void* PendingSkinnedDecalAttachQueue_pLLQueue;
    uint8_t unk2108[0x78];
    MessageQueue DecalEmitterA;
    uint8_t unk21a8[0x10];
    uint8_t unk21b8[0x10];
    uint8_t unk21c8[0x10];
};

void BGSDecalManager_dtor(BGSDecalManager* manager)
{
    BGSDecalManager_RemoveAllDecals_bool(manager, 0);

    MessageQueue* queue = (MessageQueue*)((uint8_t*)manager + 0x2180);
    uint32_t local;
    BSTArray_ForEach_BGSDecalEmitter(queue, &local);

    if (queue->allocator.data != 0) {
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }

    BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor((uint8_t*)manager + 0x21d8);
    BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor((uint8_t*)manager + 0x21b8);
    BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor((uint8_t*)manager + 0x2198);

    if (queue->allocator.data != 0) {
        queue->allocator.Deallocate();
        queue->base.size = 0;
    }

    BSTArrayBase_dtor(&queue->base);
    BSTArrayHeapAllocator_dtor(queue);

    manager->PendingSkinnedDecalAttachQueue_pLLQueue = 0;
    manager->vtable = BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable;
    BSTSingletonSDMBase_pinstanceS_BGSDecalManager = 0;
}
}   // namespace ns_BGSDecalManager_dtor

// @f4 0x140180a10  shared/misc/BGSDecalManager.cpp:918
namespace ns_BGSDecalManager_AddDecalEmitter {
struct BGSDecalEmitter;

struct BGSDecalManager {
    uint8_t pad00[0x2180];
    BSTArrayHeapAllocator DecalEmitterA_allocator;
    BSTArrayBase DecalEmitterA_base;
    uint8_t pad21a8[0x18];

    void AddDecalEmitter(BGSDecalEmitter* apEmitter);
};

extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, void* functor, uint32_t capacity, uint32_t elemSize);

// src: PC_PDB_2019 0x140180a10
void BGSDecalManager::AddDecalEmitter(BGSDecalEmitter* apEmitter)
{
    if (!apEmitter)
        return;

    BGSDecalManager* manager = this;
    void* functor[2];
    functor[0] = const_cast<void*>(static_cast<const void*>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable));
    functor[1] = &manager->DecalEmitterA_allocator;

    BSTArrayHeapAllocator* allocator = &manager->DecalEmitterA_allocator;
    uint32_t index = BSTArrayBase_AddUninitialized(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(allocator) + 0x10), functor, allocator->capacity, 8);
    if (index != 0xFFFFFFFF) {
        BGSDecalEmitter** slot = reinterpret_cast<BGSDecalEmitter**>(allocator->data) + index;
        if (slot)
            *slot = apEmitter;
    }
}
}   // namespace ns_BGSDecalManager_AddDecalEmitter

// @f4 0x1401817b0  shared/misc/BGSDecalManager.cpp:1174
namespace ns_BGSDecalManager_InitializeSkinnedDecal {
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class BSRenderPass;
class BSTempEffect;
class TESObjectREFR;


class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};


template <class T, class C>
class NiTFlags
{
public:
    T Flags;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

template <class T>
class NiTNewInterface;

template <class T, class A>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    unsigned int GetEffectiveSize() const { return m_usESize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

class BSFadeNode : public NiNode
{
};

class NiProperty : public NiObjectNET
{
};

class NiShadeProperty : public NiProperty
{
};

class BSShaderProperty : public NiShadeProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* pPassList;
    };

    BSFadeNode* GetFadeNode() const { return pFadeNode; }

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
};

class BSGeometry : public NiAVObject
{
public:
    BSShaderProperty* GetShaderProperty() const
    {
        return static_cast<BSShaderProperty*>(static_cast<NiProperty*>(spProperties[1]));
    }

    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class BSTriShape : public BSGeometry
{
};

class BGSDecalNode : public NiNode
{
public:
    unsigned int GetOldestSkinnedDecalCreationFrameIndex(unsigned int& ruiCreationTime);
    void FadeSkinnedDecalAtIndex(unsigned int uiIndex);

    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> DecalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> DecalCreationFrameA;
    bool bSkinnedNode;
};

class DECAL_CREATION_DATA
{
public:
    NiMatrix3 kProjection;
    NiPoint3A pOrigin;
    NiPoint3A pDirection;
    NiPoint3A pSurfaceNormal;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hObjRefr;
    NiPointer<NiAVObject> spAVObj;
};

// BGSDecalNode::ms_RTTI (no map entry).
extern "C" const NiRTTI BGSDecalNode_ms_RTTI;
// BGSDecalManager::iMaxSkinDecalPerActor (map entry is not a valid C++ spelling).
extern SettingT<INISettingCollection> BGSDecalManager_iMaxSkinDecalPerActor;

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData);
    BGSDecalNode* FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
    BGSDecalNode* CreateDecalNode(NiNode* apRoot, bool abSkinnedNode);

private:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData, BGSDecalNode* apDecalNode, BSTriShape* apShape);
};

// src: PC_PDB_2019 0x1401817b0
void BGSDecalManager::InitializeSkinnedDecal(DECAL_CREATION_DATA& arDecalData)
{
    BSTriShape* pShape = arDecalData.spAVObj->IsTriShape();
    BSShaderProperty* pShaderProp = pShape ? pShape->GetShaderProperty() : 0;
    // Q14: inline GetFadeNode() in the ternary preserves the unthreaded null check before the FindBGSDecalNode guard.
    NiNode* pRoot = pShaderProp ? pShaderProp->GetFadeNode() : 0;
    BGSDecalNode* pDecalNode = 0;
    if (pRoot)
        pDecalNode = FindBGSDecalNode(pRoot, true);
    if (!pDecalNode)
        pDecalNode = CreateDecalNode(pRoot, true);

    if (pDecalNode->m_kChildren.GetEffectiveSize() >= BGSDecalManager_iMaxSkinDecalPerActor.uValue.u)
    {
        unsigned int creationTime;
        pDecalNode->FadeSkinnedDecalAtIndex(pDecalNode->GetOldestSkinnedDecalCreationFrameIndex(creationTime));
    }

    const uint32_t uiPreviousContext = etMemContextS;
    etMemContextS = 0x21;
    InitializeSkinnedDecal(arDecalData, pDecalNode, pShape);
    etMemContextS = uiPreviousContext;
}

// @f4-second-body 0x140181a30
BGSDecalNode* BGSDecalManager::FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    BGSDecalNode* pDecalNode = 0;
    if (apRoot)
    {
        for (unsigned int i = 0; i < apRoot->m_kChildren.GetSize(); ++i)
        {
            if (pDecalNode)
                break;
            NiAVObject* pChild = apRoot->m_kChildren.GetAt(i);
            if (pChild && pChild->GetRTTI() == &BGSDecalNode_ms_RTTI)
            {
                pDecalNode = static_cast<BGSDecalNode*>(pChild);
                if ((abSkinnedNode && !pDecalNode->bSkinnedNode) || (!abSkinnedNode && pDecalNode->bSkinnedNode))
                    pDecalNode = 0;
            }
        }
    }
    return pDecalNode;
}
}   // namespace ns_BGSDecalManager_InitializeSkinnedDecal

// @f4 0x1401819f0  shared/misc/BGSDecalManager.cpp:600
namespace ns_BGSDecalManager_UpdateDecals {
struct Table
{
    char data[0x20];
};

struct BGSDecalManager
{
    char pad00[4];
    uint32_t uiDecalsThisFrame;                 // 0x04
    uint32_t uiSkinnedDecalsThisFrame;                // 0x08
    char pad0c[0x2180 - 0x0c];
    Table DecalEmitterA;          // 0x2180
    void UpdateDecals();
};

void BSTArray_ConditionalRemove_lambda_71b4343a(Table* table, BGSDecalManager** out, bool flag) throw();
void BGSDecalManager_UpdateDecalNodeA(BGSDecalManager* self) throw();

inline void Reset(BGSDecalManager* self)
{
    self->uiDecalsThisFrame = 0;
    self->uiSkinnedDecalsThisFrame = 0;
    BGSDecalManager* result;
    BSTArray_ConditionalRemove_lambda_71b4343a(&self->DecalEmitterA, &result, true);
}

void BGSDecalManager::UpdateDecals()
{
    Reset(this);
    BGSDecalManager_UpdateDecalNodeA(this);
}
}   // namespace ns_BGSDecalManager_UpdateDecals

// @f4 0x140181a30  shared/misc/BGSDecalManager.cpp:782
namespace ns_BGSDecalManager_FindBGSDecalNode {
// src: PC_PDB_2019 0x140181a30
extern "C" const char BGSDecalNode_ms_RTTI[];

class NiAVObject {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual const void* GetRTTI() const;
};

class BGSDecalNode : public NiAVObject {
public:
    char pad[0x168];
    bool bSkinnedNode;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T>
class NiTObjectArray {
public:
    void* _vptr;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned short _pad16;
};

class NiNode : public NiAVObject {
public:
    char pad[0x118];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BGSDecalManager {
public:
    BGSDecalNode* FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
};

BGSDecalNode* BGSDecalManager::FindBGSDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    BGSDecalNode* result = 0;
    if (apRoot)
    {
        for (unsigned int i = 0; i < apRoot->m_kChildren.m_usESize && !result; ++i)
        {
            BGSDecalNode* node = (BGSDecalNode*)apRoot->m_kChildren.m_pBase[i].m_pObject;
            if (node && node->GetRTTI() == &BGSDecalNode_ms_RTTI)
            {
                result = node;
                if ((abSkinnedNode && !node->bSkinnedNode) || (!abSkinnedNode && node->bSkinnedNode))
                    result = 0;
            }
        }
    }
    return result;
}
}   // namespace ns_BGSDecalManager_FindBGSDecalNode

// @f4 0x140181b10  shared/misc/BGSDecalManager.cpp:935
namespace ns_BGSDecalManager_CreateDecalNode {
class NiNode;
class BSTempEffect;
class BGSDecalEmitter;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);
extern "C" void* MemoryManager_Allocate(char* buffer, size_t size, unsigned int alignment, bool zeroInit);
class BGSDecalNode;
extern "C" BGSDecalNode* BGSDecalNode_ctor(void* memory, NiNode* apRoot, bool abSkinnedNode);
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* array, void* allocatorFunctor, unsigned int capacity, unsigned int elementSize);


class BGSDecalNode : public NiRefObject
{
public:
    BGSDecalNode(NiNode* apRoot, bool abSkinnedNode);
};

class BGSDecalManager
{
public:
    BGSDecalNode* CreateDecalNode(NiNode* apRoot, bool abSkinnedNode);

private:
    bool singletonInitialized;
    unsigned int uiDecalsThisFrame;
    unsigned int uiSkinnedDecalsThisFrame;
    unsigned int uiDecalCount;
    unsigned int uiSkinnedDecalCount;
    __declspec(align(128)) uint8_t PendingSkinnedDecalAttachQueue[8448];
    uint8_t DecalEmitterA[24];
    uint8_t DecalNodeA[24];
};

// src: PC_PDB_2019 0x140181b10
BGSDecalNode* BGSDecalManager::CreateDecalNode(NiNode* apRoot, bool abSkinnedNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 384, 16, true);
    BGSDecalNode* node;
    if (memory)
    {
        node = BGSDecalNode_ctor(memory, apRoot, abSkinnedNode);
        if (node)
            node->IncRefCount();
    }
    else
    {
        node = nullptr;
    }

    uint8_t* array = (uint8_t*)&DecalNodeA;
    void* allocatorFunctor[2];
    allocatorFunctor[0] = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    allocatorFunctor[1] = array;
    unsigned int index = BSTArrayBase_AddUninitialized(array + 0x10, allocatorFunctor, *(uint32_t*)(array + 8), 8);
    BGSDecalNode** slot = (BGSDecalNode**)(*(uint8_t**)array + (size_t)index * 8);
    if (slot)
    {
        *slot = node;
        if (node)
            node->IncRefCount();
        *slot = node;
    }
    if (node)
        node->DecRefCount();

    return node;
}
}   // namespace ns_BGSDecalManager_CreateDecalNode

// @f4 0x140181c00  shared/misc/BGSDecalManager.cpp:1484
namespace ns_BGSDecalManager_RemoveDecal_bool {
extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueRemoveDecal(void*);

void BGSDecalManager_RemoveDecal_bool()
{
    TaskQueueInterface_QueueRemoveDecal(TaskQueueInterface_pInstance);
}
}   // namespace ns_BGSDecalManager_RemoveDecal_bool

// @f4 0x140181c20  shared/misc/BGSDecalManager.cpp:1288
namespace ns_BGSDecalManager_RemoveStaticDecalsIntersecting {
struct TESObjectREFR;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, TESObjectREFR* reference);
void* TESObjectREFR_GetMultiBound(uint32_t* handle);

struct TESObjectREFR
{
    virtual void unk00(), unk08(), unk10(), unk18(), unk20(), unk28(), unk30(), unk38();
    virtual void unk40(), unk48(), unk50(), unk58(), unk60(), unk68(), unk70(), unk78();
    virtual void unk80(), unk88(), unk90(), unk98(), unka0(), unka8(), unkb0(), unkb8();
    virtual void unkc0(), unkc8(), unkd0(), unkd8(), unke0(), unke8(), unkf0(), unkf8();
    virtual void unk100(), unk108(), unk110(), unk118(), unk120(), unk128(), unk130(), unk138();
    virtual void unk140(), unk148(), unk150(), unk158(), unk160(), unk168(), unk170(), unk178();
    virtual void unk180(), unk188(), unk190(), unk198(), unk1a0(), unk1a8(), unk1b0(), unk1b8();
    virtual void unk1c0(), unk1c8(), unk1d0(), unk1d8(), unk1e0(), unk1e8(), unk1f0(), unk1f8();
    virtual void unk200(), unk208(), unk210(), unk218(), unk220(), unk228(), unk230(), unk238();
    virtual void unk240(), unk248(), unk250(), unk258(), unk260(), unk268(), unk270(), unk278();
    virtual void unk280(), unk288(), unk290(), unk298(), unk2a0(), unk2a8(), unk2b0(), unk2b8();
    virtual void unk2c0(), unk2c8(), unk2d0(), unk2d8(), unk2e0(), unk2e8(), unk2f0(), unk2f8();
    virtual void unk300(), unk308(), unk310(), unk318(), unk320(), unk328(), unk330(), unk338();
    virtual void unk340(), unk348(), unk350(), unk358(), unk360(), unk368(), unk370(), unk378();
    virtual void unk380(), unk388(), unk390(), unk398(), unk3a0(), unk3a8(), unk3b0(), unk3b8();
    virtual void unk3c0(), unk3c8(), unk3d0(), unk3d8(), unk3e0(), unk3e8(), unk3f0(), unk3f8();
    virtual void unk400(), unk408(), unk410(), unk418(), unk420(), unk428(), unk430(), unk438();
    virtual void unk440(), unk448(), unk450(), unk458();
    virtual void* unk460();
    uint8_t padding[0x20];
    uint32_t m_uiRefCount;
};

struct Holder
{
    TESObjectREFR* reference;
};

struct BGSDecalManager
{
    uint8_t unk00[0x21b8];
    void* kDecalA_pBuffer;
    void RemoveStaticDecalsIntersecting(Holder* holder);
};

struct HandlePair
{
    void* first;
    void* second;
};

void BSTArray_ConditionalRemove_lambda_b048149b(void* component, HandlePair* pair, bool flag);

void BGSDecalManager::RemoveStaticDecalsIntersecting(Holder* arspRef)
{
    TESObjectREFR* ref = arspRef->reference;
    uint32_t handle;
    if (ref != 0 && (ref->m_uiRefCount & 0x3ff) == 0)
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);

    HandlePair pair;
    pair.first = TESObjectREFR_GetMultiBound(&handle);
    pair.second = arspRef->reference->unk460();

    BSTArray_ConditionalRemove_lambda_b048149b(&kDecalA_pBuffer, &pair, true);
}
}   // namespace ns_BGSDecalManager_RemoveStaticDecalsIntersecting

// @f4 0x140181ca0  shared/misc/BGSDecalManager.cpp:1547
namespace ns_BGSDecalManager_RemoveAllDecals_bool {
struct NiNode {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61(__int64);
};
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};

extern "C" void BSTArray_ConditionalRemove_BGSDecalNode(__int64, __int64, unsigned char);
extern "C" void BSTArray_ForEach_BGSDecalEmitter(__int64, __int64);
extern "C" void BGSDecalManager_RemoveAllDecals();
extern "C" void BGSDecalManager_RemoveAllPermanentDecals(__int64);
extern "C" void BSTArrayHeapAllocator_Deallocate(__int64);
extern "C" __int64 BSFadeNode_FindParentFadeNode(__int64);
extern "C" bool BSFadeNode_UpdateGeomArray(void*, unsigned int);
extern "C" void* memset(void*, int, size_t);

void BGSDecalManager_RemoveAllDecals_bool(__int64 self, bool abSkipPermanent)
{
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1025;
    __int64 v1039;
    unsigned int v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    __int64 parentFadeNode;
    __int64 v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    unsigned int v1088;
    __int64 v1089;
    __int64 v1103;
    __int64 v1104;
    __int64 v1119;
    unsigned int v1120;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1137;
    __int64 v1153;
    __int64 v1154;
    __int64 v1168;
    __int64 v1182;
    unsigned int v1183;
    {
      unsigned int v1184;
      char v_lh1;
      char v_lh0;
      __int64 t11;
      int t13;
      __int64 t20;
      int t22;
      __int64 t29;
      int t31;
      v1007 = (unsigned int)((unsigned int)0);
      v1008 = (unsigned int)((unsigned char)(abSkipPermanent));
      v1009 = (__int64)((__int64)(self));
      *(__int64*)((char*)((__int64)(self)) + 4) = (__int64)(v1007);
      *(__int64*)((char*)((__int64)(self)) + 12) = (__int64)(v1007);
      BGSDecalManager_RemoveAllDecals();
      if ((unsigned char)(v1008) != (unsigned char)0) {
          v1023 = (__int64)(v1009 + (__int64)8600);
          v1024 = (__int64)((__int64)&v_lh1);
          v1025 = (unsigned char)((unsigned char)1);
          BSTArray_ConditionalRemove_BGSDecalNode((__int64)(v1023), (__int64)(v1024), (unsigned char)(v1025));
      } else {
          v1039 = (__int64)(v1009);
          BGSDecalManager_RemoveAllPermanentDecals((__int64)(v1039));
          v1053 = (unsigned int)((unsigned int)(v1007));
          if ((unsigned int)*(int*)((char*)(v1009) + 8616) > (unsigned int)(v1007)) {
              do {
                  v1054 = (__int64)(*(__int64*)((char*)(v1009) + 8600));
                  v1055 = (unsigned int)(v1053);
                  v1056 = (__int64)(*(__int64*)((char*)(v1054) + (v1055)*8));
                  if (v1056 != (__int64)0) {
                      v1057 = (__int64)(*(__int64*)((char*)(v1056) + 40));
                      if (v1057 != (__int64)0) {
                          parentFadeNode = (__int64)BSFadeNode_FindParentFadeNode((__int64)(v1057));
                          v1071 = (__int64)(parentFadeNode);
                          if (parentFadeNode != (__int64)0) {
                              t11 = (__int64)((__int64)&*(int*)((char*)(parentFadeNode) + 8));
                              t13 = (int)_InterlockedIncrement((long*)(t11));
                          }
                          v1072 = (__int64)(*(__int64*)((char*)(v1056) + 40));
                          v1073 = (__int64)(v1056);
                          v1074 = (__int64)(*(__int64*)((char*)(v1072)));
                          ((NiNode*)(v1072))->s61((__int64)(v1073));
                          if (v1071 != (__int64)0) {
                              *(__int64*)((char*)(v1071) + 264) &= (__int64)(-1073741825);
                              v1088 = (unsigned int)((int)(-1));
                              v1089 = (__int64)(v1071);
                              BSFadeNode_UpdateGeomArray((void*)(v1089), 0xffffffffu);
                              t20 = (__int64)((__int64)&*(int*)((char*)(v1071) + 8));
                              t22 = (int)_InterlockedDecrement((long*)(t20));
                              if (t22 == (int)0) {
                                  v1103 = (__int64)(*(__int64*)((char*)(v1071)));
                                  v1104 = (__int64)(v1071);
                                  ((void (*)(__int64))(*(__int64*)((char*)(v1103) + 8)))((__int64)(v1104));
                              }
                          }
                      }
                  }
                  v1053 = (unsigned int)(v1053 + (unsigned int)1);
              } while (v1053 < (unsigned int)*(int*)((char*)(v1009) + 8616));
          }
          v1119 = (__int64)(*(__int64*)((char*)(v1009) + 8600));
          if (v1119 != (__int64)0) {
              v1120 = (unsigned int)(*(int*)((char*)(v1009) + 8616));
              if (v1120 != (unsigned int)0) {
                  v1121 = (unsigned int)(v1120);
                  do {
                      v1122 = (__int64)(*(__int64*)((char*)(v1119)));
                      if (v1122 != (__int64)0) {
                          t29 = (__int64)((__int64)&*(int*)((char*)(v1122) + 8));
                          t31 = (int)_InterlockedDecrement((long*)(t29));
                          if (t31 == (int)0) {
                              v1123 = (__int64)(*(__int64*)((char*)(v1122)));
                              ((NiRefObject*)(v1122))->s1();
                          }
                      }
                      v1119 = (__int64)(v1119 + (__int64)8);
                      v1121 = (__int64)(v1121 - (__int64)1);
                  } while (v1121 != (__int64)0);
              }
              v1137 = (__int64)(v1009 + (__int64)8600);
              BSTArrayHeapAllocator_Deallocate((__int64)(v1137));
              *(int*)((char*)(v1009) + 8616) = (int)((unsigned int)(v1007));
          }
      }
      v1153 = (__int64)((__int64)&v_lh0);
      v1154 = (__int64)(v1009 + (__int64)8576);
      BSTArray_ForEach_BGSDecalEmitter((__int64)(v1154), (__int64)(v1153));
      if ((__int64)*(__int64*)((char*)(v1009) + 8576) != v1007) {
          v1168 = (__int64)(v1009 + (__int64)8576);
          BSTArrayHeapAllocator_Deallocate((__int64)(v1168));
          *(int*)((char*)(v1009) + 8592) = (int)((unsigned int)(v1007));
      }
      v1182 = (__int64)(v1009 + (__int64)8688);
      v1183 = (unsigned int)((unsigned int)0);
      v1184 = (unsigned int)((int)252);
    }
    memset((void*)(v1009 + 8688), 0, 0xfc);
}
}   // namespace ns_BGSDecalManager_RemoveAllDecals_bool

// @f4 0x140181e20  shared/misc/BGSDecalManager.cpp:1592
namespace ns_BGSDecalManager_RemoveAllDecalsFrom3D {
class BGSDecalNode;

class NiNode
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void* GetObjectOwner();         // slot 6

    char pad08[0x20];
    NiNode* pParent;                        // 0x28
};

struct Property
{
    char pad00[0x48];
    void* pOwner;                           // 0x48
};

class BSGeometry : public NiNode
{
public:
    char pad30[0x138 - 0x30];
    Property* pSkinProperty;      // 0x138
    void* spSkinInstance;                   // 0x140
};

void BGSDecalNode_RemoveTempDecals(BGSDecalNode* node, const BSGeometry* apGeom);

class BGSDecalManager
{
public:
    BGSDecalNode* FindBGSDecalNode(NiNode* apNode, bool abSkinned);
    void RemoveAllDecalsFrom3D(const BSGeometry* apGeom);
};

// src: PC_PDB_2019 0x140181e20
void BGSDecalManager::RemoveAllDecalsFrom3D(const BSGeometry* apGeom)
{
    if (apGeom)
    {
        bool bSkinned = apGeom->spSkinInstance != 0;
        NiNode* pNode;
        if (bSkinned)
        {
            void* pOwner = apGeom->pSkinProperty;
            if (pOwner)
                pOwner = apGeom->pSkinProperty->pOwner;
            pNode = apGeom->pParent;
            while (pNode && pNode->GetObjectOwner() != pOwner)
                pNode = pNode->pParent;
        }
        else
        {
            pNode = apGeom->pParent;
        }
        if (pNode)
        {
            BGSDecalNode* pDecalNode = FindBGSDecalNode(pNode, bSkinned);
            if (pDecalNode)
                BGSDecalNode_RemoveTempDecals(pDecalNode, apGeom);
        }
    }
}
}   // namespace ns_BGSDecalManager_RemoveAllDecalsFrom3D

// @f4 0x140181ee0  shared/misc/BGSDecalManager.cpp:1636
namespace ns_BGSDecalManager_RemoveAllDecalsFromCell {
struct Local8;
struct BGSDecalManager;

struct Local8
{
	void* p0;
};

struct Member2180_Object
{
	char data[0x38];
};

struct Member21b8_Object
{
	char data[0x20];
};

struct Member21d8_Object
{
	char data[0x8];
};

struct BGSDecalManager
{
	char pad00[0x2180];
	Member2180_Object DecalEmitterA;
	Member21b8_Object kDecalA;
	Member21d8_Object kPermanentDecalA;
    void RemoveAllDecalsFromCell(unsigned __int64 auiArg1);
};

void BSTArray_ConditionalRemove_lambda_c8617226(void*, void*, unsigned char);
void BSTArray_ConditionalRemove_lambda_1a4c5243(void*, void*, unsigned char);
void BSTArray_ConditionalRemove_lambda_5b5d2d1a(void*, void*, unsigned char);

void BGSDecalManager::RemoveAllDecalsFromCell(unsigned __int64 apCell)
{
	Local8 kLocal8;
	kLocal8.p0 = &apCell;
	BSTArray_ConditionalRemove_lambda_c8617226(&kDecalA, &kLocal8, 1);
	kLocal8.p0 = &apCell;
	BSTArray_ConditionalRemove_lambda_1a4c5243(&kPermanentDecalA, &kLocal8, 1);
	kLocal8.p0 = &apCell;
	BSTArray_ConditionalRemove_lambda_5b5d2d1a(&DecalEmitterA, &kLocal8, 1);
}
}   // namespace ns_BGSDecalManager_RemoveAllDecalsFromCell

// @f4 0x140181f60  shared/misc/BGSDecalManager.cpp:1680
namespace ns_BGSDecalManager_FadeOldestSkinnedDecal {
struct Item;

int BGSDecalNode_GetOldestSkinnedDecalCreationFrameIndex(Item* item, uint32_t* key);
void BGSDecalNode_FadeSkinnedDecalAtIndex(Item* item, int value);

struct BGSDecalManager {
    char pad[0x2198];
    Item** DecalNodeA_pBuffer;
    uint32_t DecalNodeA_iAllocSize;
    uint32_t pad2;
    uint32_t DecalNodeA_iSize;

    Item** begin() { return DecalNodeA_iSize == 0 ? 0 : DecalNodeA_pBuffer; }
    Item** end() { return DecalNodeA_iSize == 0 ? 0 : DecalNodeA_pBuffer + DecalNodeA_iSize; }
    void FadeOldestSkinnedDecal();
};

void BGSDecalManager::FadeOldestSkinnedDecal() {
    Item* best = 0;
    int bestValue = 0;
    uint32_t bestKey = 0xffffffff;
    Item** it = begin();
    Item** last = end();
    for (; it != last; ++it) {
        uint32_t creationFrame = 0xffffffff;
        int value = BGSDecalNode_GetOldestSkinnedDecalCreationFrameIndex(*it, &creationFrame);
        if (creationFrame < bestKey) {
            best = *it;
            bestKey = creationFrame;
            bestValue = value;
        }
    }
    if (best)
        BGSDecalNode_FadeSkinnedDecalAtIndex(best, bestValue);
}
}   // namespace ns_BGSDecalManager_FadeOldestSkinnedDecal

// @f4 0x140182510  shared/misc/BGSDecalManager.cpp:663
namespace ns_BGSDecalManager_IsValidDecalImpact {
struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
};

extern "C" bool BGSDecalManager_IsValidDecalImpact(TESObjectREFR* apCollidee)
{
    uint8_t result = reinterpret_cast<uint8_t (*)(TESObjectREFR*)>(
        *reinterpret_cast<uint64_t*>(apCollidee->unk00 + 0x188))(apCollidee);
    bool flag = (result == 0);
    if (flag) {
        uint8_t* ptr = reinterpret_cast<uint8_t*>(apCollidee->data_pObjectReference);
        uint32_t value = ptr[0x1A];
        if (value == 0x2D || value == 0x33) {
            flag = false;
        }
    }
    return flag;
}
}   // namespace ns_BGSDecalManager_IsValidDecalImpact

// @f4 0x140182560  shared/misc/BGSDecalManager.cpp:2160
namespace ns_BGSDecalManager_GetDecal {
class BGSDecalManager;
void* BGSDecalManager_GetDecal(const BGSDecalManager* owner, void** apEffect)
{
    return apEffect[7];
}
}   // namespace ns_BGSDecalManager_GetDecal

// @f4 0x140182570  shared/misc/BGSDecalManager.cpp:1496
namespace ns_BGSDecalManager_DoRemoveDecal {
struct NiRefObject;

struct NiRefObject
{
    virtual void vf0();
    int m_uiRefCount;
    virtual void* vf1();
};

__declspec(noalias) void* BGSDecalManager_RemoveDecal_NiPointer(void*, void*, int);
extern "C" __declspec(noalias) void* BGSDecalManager_RemovePermanentDecal(void*, void*, int);

static __forceinline void Help_1(NiRefObject*& tmp)
{
    if (tmp != 0)
    {
        if ((_InterlockedDecrement((long*)&tmp->m_uiRefCount)) == 0)
        {
            tmp->vf1();
        }
    }
}

static __forceinline void Help_2(NiRefObject*& tmp)
{
    tmp = 0;
}

void BGSDecalManager_DoRemoveDecal(void* __restrict apArg1, unsigned int uiDecalID, bool abPermanent)
{
    union { NiRefObject* tmp; unsigned char pad_1[8]; };
    Help_2(tmp);
    if ((uint8_t)abPermanent != 0)
    {
        BGSDecalManager_RemovePermanentDecal(apArg1, &tmp, uiDecalID);
    }
    else
    {
        BGSDecalManager_RemoveDecal_NiPointer(apArg1, &tmp, uiDecalID);
    }
    Help_1(tmp);
}
}   // namespace ns_BGSDecalManager_DoRemoveDecal

// @f4 0x1401825f0  shared/misc/BGSDecalManager.cpp:1205
namespace ns_BGSDecalManager_InitializeSkinnedDecal_BGSDecalNode {
class BGSDecalManager;
class BSTempEffect;
class BSTriShape;
class MemoryManager;
void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
class BGSDecalManager {
    friend void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
private:
    void QueueSkinnedDecal(BSTempEffect *, BSTriShape *);
};
class MemoryManager {
    friend void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern float BGSDecalManager_fDecalLifetime_uValue_str;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t FixedStrings_strSkinnedDecalNode;

uint64_t BSTempEffectGeometryDecal_ctor_DECAL_CREATION_DATA(uint8_t *, uint8_t *, float, uint8_t *);

uint8_t NiObjectNET_SetName(uint64_t, uint64_t *);
uint64_t NiNode_ctor(uint8_t *, uint32_t);

inline uint32_t decref_43(int64_t * v2, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*v2);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void BGSDecalManager_InitializeSkinnedDecal(uint8_t *self,uint8_t *arDecalData,uint8_t *apDecalNode, uint8_t *apGeom)
{
    uint8_t *v1;
    int64_t *v2;
    int64_t *v3;
    uint8_t *this_00;
    uint8_t *dATA;
    uint8_t *this_01;
    uint64_t v5;

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0xd0, 0, false)));
    v5 = 0;
    if (this_00 != (uint8_t *)0x0) {
        dATA = (uint8_t *)BSTempEffectGeometryDecal_ctor_DECAL_CREATION_DATA(this_00,arDecalData,BGSDecalManager_fDecalLifetime_uValue_str,apGeom);
        if (dATA != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(dATA + 8));
        }
    }
    else {
        dATA = (uint8_t *)0x0;
    }
    if (*(int64_t *)(arDecalData + 0xa8) == 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_01 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x140, 0x10, true)));
        if (this_01 != (uint8_t *)0x0) {
            v5 = NiNode_ctor(this_01,0);
        }
        *(uint64_t *)(arDecalData + 0xa8) = v5;
        NiObjectNET_SetName(v5,(uint64_t *)(&FixedStrings_strSkinnedDecalNode));
        (*(void (**)(uint8_t *, uint64_t, bool))(*(int64_t *)apDecalNode + 0x1d0))(apDecalNode,*(uint64_t *)(arDecalData + 0xa8),true);
    }
    v2 = *(int64_t **)(arDecalData + 0xa8);
    v3 = *(int64_t **)(dATA + 0x60);
    if (v3 != v2) {
        if (v2 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v2 + 1));
        }
        *(int64_t **)(dATA + 0x60) = v2;
        if (v3 != (int64_t *)0x0) {
            v2 = v3 + 1;
            decref_43(v2, v3);
        }
    }
    ((BGSDecalManager *)(self))->QueueSkinnedDecal((BSTempEffect *)(dATA), (BSTriShape *)(apGeom));
    v1 = dATA + 8;
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)dATA + 8))(dATA);
    }
    return;
}
}   // namespace ns_BGSDecalManager_InitializeSkinnedDecal_BGSDecalNode

// @f4 0x140182760  shared/misc/BGSDecalManager.cpp:1231
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual __int64 Unk_3B();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual __int64 Unk_3B();
};
struct VObject4 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
};
struct VObject5 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64);
};
struct VObject6 {
    virtual void Unk_00();
    virtual void Unk_01();
};
struct VObject7 {
    virtual void Unk_00();
    virtual void Unk_01();
};

void BGSDecalManager_QueueSkinnedDecal(__int64 obj, __int64 obj2, __int64 obj3)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int unused;
    } locals;
    __int64 ptr2;
    __int64 value;
    __int64 ptr4;
    unsigned int triangleCount;
    __int64 ptr5;
    __int64 ptr6;
    __int64 value3;
    __int64 ptr8;
    __int64 ptr9;
    __int64 ptr10;
    int interlockedDecrement;
    __int64 ptr11;
    int interlockedDecrement2;
    __int64 ptr12;
    int interlockedDecrement3;
    __int64 ptr = 0;
    locals.first = ptr;
    locals.second = ptr;
    if (obj2 != 0) {
        ptr8 = (__int64)(int*)(obj2 + 8);
        _InterlockedIncrement((long*)ptr8);
        ptr = locals.second;
        locals.first = obj2;
    }
    if (ptr != obj3) {
        ptr2 = ptr;
        if (obj3 != 0) {
            ptr9 = (__int64)(int*)(obj3 + 8);
            _InterlockedIncrement((long*)ptr9);
        }
        ptr = obj3;
        locals.second = obj3;
        if (ptr2 != 0) {
            ptr10 = (__int64)(int*)(ptr2 + 8);
            interlockedDecrement = _InterlockedDecrement((long*)ptr10);
            if (interlockedDecrement == 0) {
                *(__int64*)ptr2;
                ((VObject*)ptr2)->Unk_01();
            }
            ptr = locals.second;
        }
    }
    if (obj2 != 0) {
        if (*(__int64*)(obj2 + 0x60) != 0) {
            if (obj3 != 0) {
                if (*(__int64 *)&((fields::BSTriShape *)obj3)->spSkinInstance_m_pObject != 0) {
                    *(__int64*)obj3;
                    value = ((VObject2*)obj3)->Unk_3B();
                    if (value != 0) {
                        *(__int64*)obj3;
                        ptr4 = ((VObject3*)obj3)->Unk_3B();
                        triangleCount = *(int *)&((fields::BSTriShape *)obj3)->TriangleCount;
                        if ((unsigned int)*(int*)(ptr4 + 0x34) <= triangleCount) {
                            ptr5 = locals.first;
                            *(__int64*)ptr5;
                            ((VObject4*)ptr5)->Unk_28();
                            ptr6 = obj + 128;
                            value3 = (__int64)&locals;
                            *(__int64*)ptr6;
                            locals.third = 2;
                            ((VObject5*)ptr6)->Unk_02(value3);
                        }
                    }
                    ptr = locals.second;
                }
            }
        }
    }
    if (ptr != 0) {
        ptr11 = (__int64)(int*)(ptr + 8);
        interlockedDecrement2 = _InterlockedDecrement((long*)ptr11);
        if (interlockedDecrement2 == 0) {
            *(__int64*)ptr;
            ((VObject6*)ptr)->Unk_01();
        }
    }
    __int64 ptr7 = locals.first;
    if (ptr7 != 0) {
        ptr12 = (__int64)(int*)(ptr7 + 8);
        interlockedDecrement3 = _InterlockedDecrement((long*)ptr12);
        if (interlockedDecrement3 == 0) {
            *(__int64*)ptr7;
            ((VObject7*)ptr7)->Unk_01();
        }
    }
}

// @f4 0x140182880  shared/misc/BGSDecalManager.cpp:631
namespace ns_BGSDecalManager_UpdateDecalNodeA {
class NiNode;
class BGSDecalNode : public NiRefObject
{
public:
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    NiNode* pParent;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }

    void EraseFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiRemaining = this->size - auiIndex - auiCount;
        uint32_t uiMoveCount = (uiRemaining < auiCount) ? uiRemaining : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            (*this)[auiIndex + i].~T();
        this->MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        this->size -= auiCount;
    }
};

class BGSDecalManager
{
private:
    void UpdateDecalNodeA();

    uint8_t unk00[0x2198];
    BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator> DecalNodeA;
    uint32_t uiDecalNodeARemoveIter;
};

// src: PC_PDB_2019 0x140182880
void BGSDecalManager::UpdateDecalNodeA()
{
    uint32_t uiCount = DecalNodeA.size;
    if (uiCount)
    {
        uint32_t uiIndex = uiDecalNodeARemoveIter;
        uint32_t uiLimit = (uiCount > 16) ? 16 : uiCount;
        uint32_t uiLastIndex = uiCount - 1;
        uint32_t uiIter = 0;
        do
        {
            if (uiIndex > uiLastIndex)
                uiIndex = 0;

            if (!DecalNodeA[uiIndex]->pParent)
            {
                DecalNodeA.EraseFast(uiIndex, 1);
                --uiCount;
                --uiLastIndex;
                if (uiCount < uiLimit)
                    uiLimit = uiCount;
            }
            else
            {
                ++uiIndex;
            }
            ++uiIter;
        } while (uiIter < uiLimit);
        uiDecalNodeARemoveIter = uiIndex;
    }
}
}   // namespace ns_BGSDecalManager_UpdateDecalNodeA

// @f4 0x1401829a0  shared/misc/BGSDecalManager.cpp:2092
namespace ns_BGSDecalManager_FindDecal {
// src: PC_PDB_2019 0x1401829a0

struct BSTempEffect {
    virtual void Unk0();
    virtual void Destroy();
    volatile long refCount;
    uint8_t pad0[0x1c];
    uint32_t uiEffectID;

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&refCount);
        if (newRefCount == 0) Destroy();
    }
};

struct NiPointerD {
    BSTempEffect* m_pObject;
    NiPointerD& operator=(BSTempEffect* object) {
        BSTempEffect* previous = m_pObject;
        if (previous != object) {
            if (object) object->IncRefCount();
            m_pObject = object;
            if (previous) previous->DecRefCount();
        }
        return *this;
    }
};

struct ArrayD {
    BSTempEffect** data;
    uint8_t pad0[8];
    uint32_t count;
    uint8_t pad1[4];
};

struct BGSDecalManager {
    uint8_t pad0[0x21b8];
    ArrayD kDecalA;
    uint32_t uiNextDecalWriteIdx;
    uint8_t pad1[4];
    ArrayD kPermanentDecalA;
};

bool FindDecal(BGSDecalManager* self, NiPointerD& arTempEffect, unsigned int uiEffectID, bool abPermanent)
{
    ArrayD* arr = abPermanent ? &self->kPermanentDecalA : &self->kDecalA;
    uint32_t i = 0;
    bool found = false;
    for (; i < arr->count && !found; ++i) {
        BSTempEffect* p = self->kPermanentDecalA.data[i];
        if (p->uiEffectID == uiEffectID) {
            arTempEffect = p;
            found = true;
        }
    }
    return found;
}
}   // namespace ns_BGSDecalManager_FindDecal

// @f4 0x140182a40  shared/misc/BGSDecalManager.cpp:2112
namespace ns_BGSDecalManager_RemoveDecal_NiPointer {
class NiRTTI;


class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};


class TESObjectCELL;

// Field names are inferred from construction and update.
class BSTempEffect : public NiObject
{
public:
    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned int uiEffectID;
};

namespace BSDeferredDecal
{
    // Only the field read here has a known place; the rest are not used here.
    class BSDFDecal : public NiRefObject
    {
    public:
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
        uint64_t uiUnknown60;   // meaning unknown
        uint64_t uiUnknown68;   // meaning unknown
        uint64_t uiUnknown70;   // meaning unknown
        uint64_t uiUnknown78;   // meaning unknown
        uint64_t uiUnknown80;   // meaning unknown
        uint64_t uiUnknown88;   // meaning unknown
        uint64_t uiUnknown90;   // meaning unknown
        uint64_t uiUnknown98;   // meaning unknown
        uint64_t uiUnknownA0;   // meaning unknown
        uint64_t uiUnknownA8;   // meaning unknown
        uint64_t uiUnknownB0;   // meaning unknown
        uint64_t uiUnknownB8;   // meaning unknown
        float fUnknownC0;          // meaning unknown (set to 1.0 by the constructor)
        unsigned short usUnknownC4; // meaning unknown (a constructor argument)
    };
}

extern NiRTTI BSTempEffectScreenSpaceDecal_ms_RTTI;    // BSTempEffectScreenSpaceDecal::ms_RTTI (class in an anonymous namespace)

namespace
{
    class BSTempEffectScreenSpaceDecal : public BSTempEffect
    {
    public:
        bool bUnknown30;                               // meaning unknown
        NiPointer<BSDeferredDecal::BSDFDecal> spDecal;   // name is a guess
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

class BGSDecalEmitter;
class BGSDecalNode;

template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned int uiUnknown00;   // meaning unknown
};

class BSTSingletonSDMOpStaticBuffer;


template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    // Storage the lockless queue object is constructed into (placement new in the manager's constructor).
    __declspec(align(128)) char cQueueBuffer[0x2000];
    void* pQueue;
};

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    struct PendingSkinnedDecal;

private:
    bool RemoveDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID);

public:
    BSDeferredDecal::BSDFDecal* GetDecal(BSTempEffect* apEffect) const
    {
        return static_cast<BSTempEffectScreenSpaceDecal*>(apEffect)->spDecal;
    }

public:
    unsigned int uiDecalsThisFrame;
    unsigned int uiSkinnedDecalsThisFrame;
    unsigned int uiDecalCount;
    unsigned int uiSkinnedDecalCount;
    BSTCommonStaticMessageQueue<PendingSkinnedDecal, 128> PendingSkinnedDecalAttachQueue;
    BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator> DecalEmitterA;
    BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator> DecalNodeA;
    unsigned int uiDecalNodeARemoveIter;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kDecalA;
    unsigned int uiNextDecalWriteIdx;
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kPermanentDecalA;
    unsigned int uiDynamicObjects[63];   // a real array in the class (252 bytes)
};

// src: PC_PDB_2019 0x140182a40
bool BGSDecalManager::RemoveDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID)
{
    bool bRemoved = false;
    for (uint32_t i = 0; i < kDecalA.size && !bRemoved; ++i)
    {
        BSTempEffect* pEffect = kDecalA[i];
        if (pEffect->uiEffectID == uiEffectID)
        {
            if (pEffect->GetRTTI() == &BSTempEffectScreenSpaceDecal_ms_RTTI)
            {
                unsigned short usIndex = GetDecal(pEffect)->usUnknownC4;
                bool bCounted = GetDecal(pEffect) && usIndex != 0;
                if (bCounted && usIndex > 1)
                {
                    unsigned int uiIndex = (usIndex >> 1) - 1;
                    --uiDynamicObjects[uiIndex];
                }
            }
            arTempEffect = pEffect;
            kDecalA.Remove(i, 1);
            bRemoved = true;
        }
    }
    return bRemoved;
}
}   // namespace ns_BGSDecalManager_RemoveDecal_NiPointer

// @f4 0x140182b50  shared/misc/BGSDecalManager.cpp:2144
namespace ns_BGSDecalManager_RemovePermanentDecal {
class TESObjectCELL;

class BSTempEffect : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        long lCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    float fLifetime;           // 0x10
    TESObjectCELL* pCell;      // 0x18
    float fAge;                // 0x20
    bool bInitialized;         // 0x24
    unsigned int uiEffectID;   // 0x28
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(data)[uiIndex]; }
    uint32_t QSize() const { return size; }
    void Remove(uint32_t uiIndex, uint32_t uiCount);
};

struct PendingSkinnedDecalQueue
{
    char storage[0x2100];
};

class BGSDecalManager
{
public:
    unsigned int uiSingletonFlag;              // 0x0
    unsigned int uiDecalsThisFrame;            // 0x4
    unsigned int uiSkinnedDecalsThisFrame;     // 0x8
    unsigned int uiDecalCount;                 // 0xc
    unsigned int uiSkinnedDecalCount;          // 0x10
    char unk14[0x6c];                          // 0x14
    PendingSkinnedDecalQueue PendingSkinnedDecalAttachQueue;   // 0x80
    BSTArray<void*, BSTArrayHeapAllocator> DecalEmitterA;      // 0x2180
    BSTArray<void*, BSTArrayHeapAllocator> DecalNodeA;         // 0x2198
    unsigned int uiDecalNodeARemoveIter;                       // 0x21b0
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kDecalA;            // 0x21b8
    unsigned int uiNextDecalWriteIdx;                                            // 0x21d0
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> kPermanentDecalA;   // 0x21d8
    unsigned int uiDynamicObjects[63];                                           // 0x21f0

private:
    bool RemovePermanentDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID);
};

// src: PC_PDB_2019 0x140182b50
bool BGSDecalManager::RemovePermanentDecal(NiPointer<BSTempEffect>& arTempEffect, unsigned int uiEffectID)
{
    bool bRemoved = false;
    for (unsigned int i = 0; i < kPermanentDecalA.QSize() && !bRemoved; ++i)
    {
        BSTempEffect* pEffect = kPermanentDecalA[i];
        if (pEffect->uiEffectID == uiEffectID)
        {
            arTempEffect = pEffect;
            kPermanentDecalA.Remove(i, 1);
            bRemoved = true;
        }
    }
    return bRemoved;
}
}   // namespace ns_BGSDecalManager_RemovePermanentDecal

// @f4 0x140182c10  shared/misc/BGSDecalManager.cpp:1105
namespace ns_BGSDecalManager_UpdateDecalLighting {
// Picks a stencil reference for a dynamic object's decals (reusing the one already on its geometry, or the first
// free slot) and pushes it to every lighting shader in the object's scene graph.

class NiRTTI;
class NiNode;
class BSGeometry;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;   // 0x10
    virtual void Unk18();
    virtual NiNode* IsNode();                // 0x20
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();        // 0x40
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;
    unsigned short m_usSize;   // 0x12

    T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x118];
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x120
};

class BSShaderProperty
{
public:
    virtual ~BSShaderProperty();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;   // 0x10
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    void UpdateStencilRef(unsigned short ausStencilRef);

    char pad008[0xda];
    unsigned short usStencilRef;   // 0xe2
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;   // BSLightingShaderProperty's RTTI

class BSGeometry : public NiAVObject
{
public:
    char pad008[0x130];
    BSShaderProperty* spShaderProperty;   // 0x138
};

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

// The two scene-graph visitors (lambdas in the original).
struct FindStencilRef_
{
    unsigned short* pStencilRef;
    unsigned int* puiIndex;
};

struct SetStencilRef_
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        BSShaderProperty* pProperty = apGeometry->spShaderProperty;
        bool bLighting = pProperty ? pProperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI : false;
        if (bLighting)
        {
            BSLightingShaderProperty* pLighting = static_cast<BSLightingShaderProperty*>(pProperty);
            if (pLighting->usStencilRef != *pStencilRef)
            {
                pLighting->usStencilRef = *pStencilRef;
                pLighting->UpdateStencilRef(*pStencilRef);
            }
        }
        return BSVisit::BSVISIT_CONTINUE;
    }

    unsigned short* pStencilRef;
};

// BSVisit::TraverseScenegraphGeometries for each visitor.
BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_25264f67(NiAVObject* apObject, FindStencilRef_& arFunctor);
BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_09e6c714(NiAVObject* apObject, SetStencilRef_& arFunctor);

inline BSVisit::BSVisitControl TraverseSetStencilRef_(NiAVObject* apObject, SetStencilRef_& arFunctor)
{
    BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
    if (apObject)
    {
        BSGeometry* pGeometry = apObject->IsGeometry();
        if (pGeometry)
            return arFunctor(pGeometry);
        NiNode* pNode = apObject->IsNode();
        if (pNode)
        {
            unsigned int uiCount = pNode->m_kChildren.m_usSize;
            for (unsigned int i = 0; i < uiCount && eResult != BSVisit::BSVISIT_STOP; ++i)
                eResult = BSVisit_TraverseScenegraphGeometries_lambda_09e6c714(pNode->m_kChildren.GetAt(i), arFunctor);
        }
    }
    return eResult;
}

class BGSDecalManager
{
public:
    void UpdateDecalLighting(NiAVObject& arAVObject, unsigned short& arStencilRef);

    char pad0000[0x21f0];
    unsigned int uiDynamicObjects[63];   // 0x21f0
};

// src: PC_PDB_2019 0x140182c10
void BGSDecalManager::UpdateDecalLighting(NiAVObject& arAVObject, unsigned short& arStencilRef)
{
    arStencilRef = 1;
    unsigned int uiindex = 0xffffffff;
    FindStencilRef_ find = { &arStencilRef, &uiindex };
    BSVisit_TraverseScenegraphGeometries_lambda_25264f67(&arAVObject, find);
    if (uiindex == 0xffffffff)
    {
        for (unsigned int i = 0; i < 63; ++i)
        {
            if (!uiDynamicObjects[i])
            {
                uiindex = i;
                arStencilRef = static_cast<unsigned short>(i * 2 + 3);
                break;
            }
        }
    }
    if (uiindex != 0xffffffff)
        ++uiDynamicObjects[uiindex];

    SetStencilRef_ set = { &arStencilRef };
    TraverseSetStencilRef_(&arAVObject, set);
}
}   // namespace ns_BGSDecalManager_UpdateDecalLighting

// @f4 0x140182d90  shared/misc/BGSDecalManager.cpp:1316
namespace ns_BGSDecalEmitter_ctor {
class BGSImpactData;
class BSTempEffectParticle;
struct BGSDecalEmitter {
    uint32_t iDecalsToEmit;
    uint8_t bFinished;
    uint8_t unk05;
    uint16_t unk06;
    void* pDecalImpactData;
    void* spParticleData;
};

extern "C" BGSDecalEmitter* BGSDecalEmitter_ctor(BGSDecalEmitter* self, BSTempEffectParticle* apParticleData, BGSImpactData* apImpactData, int aiNumDecals)
{
    self->spParticleData = nullptr;

    if (apParticleData != nullptr)
    {
        _InterlockedIncrement((long*)((uint8_t*)apParticleData + 8));
        self->spParticleData = apParticleData;
    }

    self->pDecalImpactData = apImpactData;
    self->iDecalsToEmit = aiNumDecals;
    self->bFinished = 0;

    return self;
}
}   // namespace ns_BGSDecalEmitter_ctor

// @f4 0x140182dc0  shared/misc/BGSDecalManager.cpp:1324
namespace ns_BGSDecalEmitter_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_3c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BGSDecalEmitter_dtor(uint64_t self)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x10) = 0;
        const uint32_t atomicValue301 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue301 != 0)) {
            const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<NiRefObject*>(value131)->Invoke();
        }
    }
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value421 == 0)) {
        const uint32_t atomicValue511 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value421)->value));
        if (!(atomicValue511 != 0)) {
            const uint64_t value571 = *reinterpret_cast<const uint64_t*>(value421);
            reinterpret_cast<DispatchInterface_3c*>(value421)->Invoke();
        }
    }
}
}   // namespace ns_BGSDecalEmitter_dtor

// @f4 0x140183860  shared/misc/BGSDecalManager.cpp:2024
namespace ns_BGSDecalGroup_RemoveAllDecals {
// src: PC_PDB_2019 0x140183860

class TaskQueueInterface
{
public:
    void QueueRemoveDecal(unsigned int uiDecal, bool abPermanent);
};

// The engine's dynamic array: the allocator's block, then the element count.
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    // Frees the element block and forgets the contents.
    void Release()
    {
        if (this->data)
        {
            BSTArrayHeapAllocator::Deallocate();
            this->size = 0;
        }
    }
};

struct DECAL_CREATION_DATA;

class BGSDecalGroup
{
public:
    void RemoveAllDecals();

private:
    bool bPermanentGroup;   // +0x00
    bool bManualSaveLoad;   // +0x01
    char m_pad02[0x06];     // +0x02

    BSTArray<unsigned int, BSTArrayHeapAllocator> kDecalGroupA;                 // +0x08
    BSTArray<DECAL_CREATION_DATA*, BSTArrayHeapAllocator> PendingDecalsA;       // +0x20
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

// Queues every decal of this group for removal and frees the group's list.
void BGSDecalGroup::RemoveAllDecals()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSDecalManager != 0)
    {
        for (unsigned int i = 0; i < kDecalGroupA.size; ++i)
            TaskQueueInterface_pInstance->QueueRemoveDecal(((unsigned int*)kDecalGroupA.data)[i],
                bPermanentGroup);
    }

    kDecalGroupA.Release();
}
}   // namespace ns_BGSDecalGroup_RemoveAllDecals

// @f4 0x1401838d0  shared/misc/BGSDecalManager.cpp:2039
// Does nothing (an empty override or callback).
void BGSDecalGroup_SaveDecalGroup()
{
}

// @f4 0x1401838e0  shared/misc/BGSDecalManager.cpp:2069
namespace ns_BGSDecalGroup_LoadDecalGroup {
// Does nothing (an empty override or callback).
void BGSDecalGroup_LoadDecalGroup()
{
}
}   // namespace ns_BGSDecalGroup_LoadDecalGroup

// @f4 0x1401838f0  shared/misc/BGSDecalManager.cpp:611
namespace ns_BGSDecalManager_lambda_71b4343a_operator_call {
struct UpdateVisitor;
struct UpdateOwner;
struct UpdateEvent;

struct UpdateState
{
    uint8_t updateScratch[0xe8];
    UpdateEvent* pendingEvent;
};
struct UpdateEvent
{
    int32_t remainingUpdates;
    bool completed;
    UpdateOwner* owner;
    UpdateState* state;
};

void BGSDecalEmitter_Update(UpdateEvent* event);
void BGSDecalEmitter_scalar_deleting_dtor(UpdateEvent* event, uint32_t flags);

int BGSDecalManager_lambda_71b4343a_operator_call(UpdateVisitor* visitor, UpdateEvent** pemitter, bool* abRemove)
{
    if (*pemitter)
    {
        BGSDecalEmitter_Update(*pemitter);
        if ((*pemitter)->completed)
        {
            (*pemitter)->state->pendingEvent = 0;
            if (*pemitter)
                BGSDecalEmitter_scalar_deleting_dtor(*pemitter, 1);
            *abRemove = true;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSDecalManager_lambda_71b4343a_operator_call

// @f4 0x140183950  shared/misc/BGSDecalManager.cpp:625
namespace ns_BGSDecalManager_lambda_71b4343a_helper_func_cdecl {
extern "C" void BGSDecalEmitter_Update(void* self);
extern "C" void BGSDecalEmitter_scalar_deleting_dtor(void* self, int flag);

struct Cls {
    void* ptr;
};

extern "C" int BGSDecalManager_lambda_71b4343a_helper_func_cdecl(Cls* pemitter, uint8_t* abRemove)
{
    void* p = pemitter->ptr;
    if (p != nullptr) {
        BGSDecalEmitter_Update(p);
        void* q = pemitter->ptr;
        if (*(reinterpret_cast<uint8_t*>(q) + 4) != 0) {
            void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x10);
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(r) + 0xe8) = 0;
            void* s = pemitter->ptr;
            if (s != nullptr) {
                BGSDecalEmitter_scalar_deleting_dtor(s, 1);
            }
            *abRemove = 1;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSDecalManager_lambda_71b4343a_helper_func_cdecl

// @f4 0x1401839e0  shared/misc/BGSDecalManager.cpp:959
namespace ns_BGSDecalManager_lambda_021bdc3a_operator_call {
struct LocalC
{
    char pad0[0xa0];
    __m128 pos;         // 0xa0
    float radiusA;      // 0xb0
    float radiusB;      // 0xb4
    char pad1[0xc4 - 0xb8];
    uint16_t count;     // 0xc4
};

struct LocalB
{
    char pad[0x38];
    LocalC* target;
};

struct LocalA
{
    char pad0[0x30];
    __m128 pos;         // 0x30
    char pad1[0x8c - 0x40];
    float rA;           // 0x8c
    float rB;           // 0x90
    char pad2[0xb8 - 0x94];
    float divisor;      // 0xb8
    char pad3[0xe0 - 0xbc];
    uint8_t flag;       // 0xe0
};

struct Closure
{
    LocalA* a;
    bool* result;

    int BGSDecalManager_lambda_021bdc3a_operator_call(LocalB* b);
};

static float Max_(float a, float b) { return a > b ? a : b; }
int Closure::BGSDecalManager_lambda_021bdc3a_operator_call(LocalB* apDecal)
{
    LocalC* c = apDecal->target;
    if (c)
    {
        LocalA* self = a;
        if ((c->count > 0) == self->flag)
        {
            float radiusB2 = Max_(c->radiusA, c->radiusB);
            __m128 deltaSquared = _mm_sub_ps(self->pos, c->pos);
            deltaSquared = _mm_mul_ps(deltaSquared, deltaSquared);
            float r2 = Max_(self->rA, self->rB);
            float lim = (r2 + radiusB2) * (r2 + radiusB2) / self->divisor;
            float dist = deltaSquared.m128_f32[0] + deltaSquared.m128_f32[1] + deltaSquared.m128_f32[2];
            if (!(dist > lim)) { *result = 0; return BSContainer::Stop; }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSDecalManager_lambda_021bdc3a_operator_call

// @f4 0x140183ac0  shared/misc/BGSDecalManager.cpp:1113
namespace ns_BGSDecalManager_lambda_25264f67_operator_call {
extern uint8_t BSLightingShaderProperty_ms_RTTI;

class ShaderProperty
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual const void* GetRTTI() const;

    uint8_t pad08[0xE2 - 0x08];
    uint16_t count;
};

struct Leaf
{
    uint8_t pad000[0x138];
    ShaderProperty* shaderProperty;
};

struct Captures
{
    uint16_t* count;
    uint32_t* last;
};

// src: PC_PDB_2019 0x140183ac0
int BGSDecalManager_lambda_25264f67_operator_call(void* self, Leaf* apGeometry)
{
    Captures* captures = (Captures*)self;
    ShaderProperty* property = apGeometry->shaderProperty;
    bool sameType = false;
    if (property)
    {
        sameType = property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI;
    }
    if (sameType && property->count > 1)
    {
        *captures->count = property->count;
        *captures->last = (*captures->count >> 1) - 1;
        return BSVisit::Stop;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BGSDecalManager_lambda_25264f67_operator_call

// @f4 0x140183b50  shared/misc/BGSDecalManager.cpp:1153
namespace ns_BGSDecalManager_lambda_09e6c714_operator_call {
struct NiRTTI;

extern NiRTTI BSLightingShaderProperty_ms_RTTI;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
};

class BSLightingShaderProperty : public NiObject
{
public:
    uint8_t unk08[0xda];
    uint16_t uiStencilRef;
};

struct VisitedObject
{
    uint8_t unk000[0x138];
    BSLightingShaderProperty* target;
};

void BSLightingShaderProperty_UpdateStencilRef(BSLightingShaderProperty* target, uint16_t passIndex);

inline bool IsExactKindOf(const NiRTTI& rtti, const NiObject* object)
{
    bool result = false;
    if (object)
        result = object->GetRTTI() == &rtti;
    return result;
}

struct SetPassIndexVisitor
{
    const uint16_t* passIndex;

    int BGSDecalManager_lambda_09e6c714_operator_call(VisitedObject* object);
};

int SetPassIndexVisitor::BGSDecalManager_lambda_09e6c714_operator_call(VisitedObject* apGeometry)
{
    BSLightingShaderProperty* target = apGeometry->target;
    if (IsExactKindOf(BSLightingShaderProperty_ms_RTTI, target) && target->uiStencilRef != *passIndex)
    {
        target->uiStencilRef = *passIndex;
        BSLightingShaderProperty_UpdateStencilRef(target, *passIndex);
    }
    return BSVisit::Continue;
}
}   // namespace ns_BGSDecalManager_lambda_09e6c714_operator_call

// @f4 0x140183d80  shared/misc/BGSDecalManager.cpp:1640
namespace ns_BGSDecalManager_lambda_c8617226_operator_call {
extern "C" void* BSTempEffectScreenSpaceDecal_ms_RTTI;

struct BGSDecalManager_lambda_c8617226_operator_call_Obj {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct BGSDecalManager_lambda_c8617226_operator_call_Src {
    void** vtable;
};

extern "C" int32_t BGSDecalManager_lambda_c8617226_operator_call(BGSDecalManager_lambda_c8617226_operator_call_Src* self, BGSDecalManager_lambda_c8617226_operator_call_Obj* peffect, uint8_t* abRemove)
{
    if (peffect != nullptr) {
        void** vtable = peffect->vtable;
        typedef void* (*GetTypeFn)(void*);
        void* type = reinterpret_cast<GetTypeFn>(vtable[2])(peffect);
        if (type == &BSTempEffectScreenSpaceDecal_ms_RTTI) {
            void** srcVtable = self->vtable;
            void* expected = srcVtable[0];
            if (peffect->unk18 == expected) {
                *abRemove = 1;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSDecalManager_lambda_c8617226_operator_call

// @f4 0x140183e00  shared/misc/BGSDecalManager.cpp:1652
namespace ns_BGSDecalManager_lambda_1a4c5243_operator_call {
extern "C" void* BSTempEffectScreenSpaceDecal_ms_RTTI;

struct BGSDecalManager_lambda_c8617226_operator_call_Obj {
    void** vtable;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct BGSDecalManager_lambda_c8617226_operator_call_Src {
    void** vtable;
};

extern "C" int32_t BGSDecalManager_lambda_1a4c5243_operator_call(BGSDecalManager_lambda_c8617226_operator_call_Src* self, BGSDecalManager_lambda_c8617226_operator_call_Obj* peffect, uint8_t* abRemove)
{
    if (peffect != nullptr) {
        void** vtable = peffect->vtable;
        typedef void* (*GetTypeFn)(void*);
        void* type = reinterpret_cast<GetTypeFn>(vtable[2])(peffect);
        if (type == &BSTempEffectScreenSpaceDecal_ms_RTTI) {
            void** srcVtable = self->vtable;
            void* expected = srcVtable[0];
            if (peffect->unk18 == expected) {
                *abRemove = 1;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSDecalManager_lambda_1a4c5243_operator_call

// @f4 0x140183e80  shared/misc/BGSDecalManager.cpp:1664
namespace ns_BGSDecalManager_lambda_5b5d2d1a_operator_call {
extern "C" void BGSDecalEmitter_scalar_deleting_dtor(void* self, int flag);

struct Cls {
    void* unk00;
    uint8_t unk08[0x08];
    void* unk10;
    uint8_t unk18[0xd0];
    uint64_t unkE8;
};

extern "C" int BGSDecalManager_lambda_5b5d2d1a_operator_call(void** self, Cls* pemitter, uint8_t* abRemove)
{
    Cls* r10 = pemitter;
    if (pemitter != nullptr) {
        void* r9 = pemitter->unk10;
        if (r9 != nullptr) {
            void* v = *self;
            void* v2 = *static_cast<void**>(v);
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r9) + 0x18) == v2) {
                *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(r9) + 0xe8) = 0;
                BGSDecalEmitter_scalar_deleting_dtor(r10, 1);
                *abRemove = 1;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSDecalManager_lambda_5b5d2d1a_operator_call

// @f4 0x140183ef0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDecalManager_lambda_144a85a2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDecalManager_lambda_144a85a2_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDecalManager_lambda_144a85a2_operator_call

// @f4 0x140183f70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDecalManager_lambda_e90f5a9a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDecalManager_lambda_e90f5a9a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDecalManager_lambda_e90f5a9a_operator_call

// @f4 0x140184040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDecalManager_lambda_87099b0d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDecalManager_lambda_87099b0d_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDecalManager_lambda_87099b0d_operator_call

// @f4 0x140184090  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDecalManager_lambda_87099b0d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDecalManager_lambda_87099b0d_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDecalManager_lambda_87099b0d_helper_func_cdecl

// @f4 0x140184110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDecalManager_lambda_e22655ed_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSDecalManager_lambda_e22655ed_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSDecalManager_lambda_e22655ed_operator_call

// @f4 0x140184130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDecalManager_lambda_e22655ed_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSDecalManager_lambda_e22655ed_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSDecalManager_lambda_e22655ed_helper_func_cdecl

// @f4 0x140184160  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSTempEffect {
struct BSTempEffectScreenSpaceDecal {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(BSTempEffectScreenSpaceDecal* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    BSTempEffectScreenSpaceDecal* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSTempEffect(RefArray* array, BSTempEffectScreenSpaceDecal* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTempEffect

// @f4 0x1401841d0  game/savegame/BGSSaveLoadGlobalFunc.h:55


struct Source;
struct RawHolder {
    NiRefObject* object;
    uint64_t extra;
};
bool BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(Source* source, RawHolder* result);

// Fetches the object into result.
bool BSLoadGameAVObject_NiAVObject(Source* source, NiPointer<NiRefObject>& result) {
    RawHolder holder;
    holder.object = 0;
    bool found = BSLoadGameAVObject_BGSLoadGameBuffer_NiAVObject(source, &holder);
    result = holder.object;
    return found;
}

// @f4 0x140184240  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BGSDecalEmitter_BSTArrayHeapAllocator {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach_BGSDecalEmitter(RecordArray* array, DestroyFunctor* functor);

void ClearArray_BGSDecalEmitter_BSTArrayHeapAllocator(RecordArray* array, bool abFreeMemory)
{
    DestroyFunctor functor;
    BSTArray_ForEach_BGSDecalEmitter(array, &functor);
    if (array->heap.data) {
        if (abFreeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BGSDecalEmitter_BSTArrayHeapAllocator

// @f4 0x140184ea0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_021bdc3a {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


// The placement a temporary decal effect was created with; only the members the overlap test reads (names assumed).
struct DecalPlacement
{
    unsigned char aucUnknown00[0xa0];   // +0x00
    __m128 kPosition;                   // +0xa0
    float fWidth;                       // +0xb0
    float fHeight;                      // +0xb4
    unsigned char aucUnknownB8[0x0c];   // +0xb8
    unsigned short usSubTextures;       // +0xc4
};

// src: PC_PDB_2019 (BSTempEffect: the manager's temporary effects; the decal placement pointer at 0x38 is assumed)
class BSTempEffect : public NiRefObject
{
public:
    unsigned char aucUnknown10[0x28];   // +0x10
    DecalPlacement* pPlacement;         // +0x38
};

// The decal being placed, compared against the existing ones (names assumed).
struct DECAL_CREATION_DATA
{
    unsigned char aucUnknown00[0x30];   // +0x00
    __m128 kPosition;                   // +0x30
    unsigned char aucUnknown40[0x4c];   // +0x40
    float fDecalWidth;                       // +0x8c
    float fDecalHeight;                      // +0x90
    unsigned char aucUnknown94[0x24];   // +0x94
    float fPlacementRadius;                     // +0xb8
    unsigned char aucUnknownBC[0x24];   // +0xbc
    bool bDynamic;               // +0xe0
};

struct DecalOverlapLambda;
static BSContainer::ForEachResult BGSDecalManager_lambda_021bdc3a_operator_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect);

// Closure of the overlap test lambda: the query and the "may place" result.
struct DecalOverlapLambda
{
    BSContainer::ForEachResult operator()(BSTempEffect* apEffect) const { return BGSDecalManager_lambda_021bdc3a_operator_call(this, apEffect); }

    const DECAL_CREATION_DATA* pQuery;   // +0x00
    bool* pbCanPlace;           // +0x08
};

// src: RTTI (BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>; only the iteration this file needs)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }

    // Calls the functor on each item until it returns something other than Continue.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }

    T* pData;                 // +0x00
    unsigned int uiCapacity;  // +0x08
    unsigned int uiPad0C;     // +0x0c
    unsigned int uiSize;      // +0x10
};

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<lambda> for the decal overlap lambda: the
// array is the first parameter, then the lambda.
// src: PC_PDB_2019 0x140184ea0
BSContainer::ForEachResult BSTArray_ForEach_lambda_021bdc3a(const BSTArray<NiPointer<BSTempEffect> >& arArray, const DecalOverlapLambda& functor)
{
    return arArray.ForEach(functor);
}

// The lambda body: stops at the first existing decal that overlaps the query.
static BSContainer::ForEachResult BGSDecalManager_lambda_021bdc3a_operator_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect)
{
    const DecalPlacement* pPlacement = apEffect->pPlacement;
    if (pPlacement)
    {
        const DECAL_CREATION_DATA* pQuery = apLambda->pQuery;
        if ((pPlacement->usSubTextures > 0) == pQuery->bDynamic)
        {
            const float fExtent = pPlacement->fWidth > pPlacement->fHeight ? pPlacement->fWidth : pPlacement->fHeight;
            __m128 kDelta = _mm_sub_ps(pQuery->kPosition, pPlacement->kPosition);
            kDelta = _mm_mul_ps(kDelta, kDelta);
            float afDelta[4];
            _mm_storeu_ps(afDelta, kDelta);
            const float fQueryExtent = pQuery->fDecalWidth > pQuery->fDecalHeight ? pQuery->fDecalWidth : pQuery->fDecalHeight;
            const float fReach = fQueryExtent + fExtent;
            const float fLimit = fReach * fReach / pQuery->fPlacementRadius;
            if (!(afDelta[1] + afDelta[0] + afDelta[2] > fLimit))
            {
                *apLambda->pbCanPlace = false;
                return BSContainer::kStop;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_021bdc3a

// @f4 0x140184f00  shared/misc/BGSDecalManager.h:346
namespace ns_BGSDecalManager_ForEachDecal_lambda_021bdc3a {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


// The placement a temporary decal effect was created with; only the members the overlap test reads (names assumed).
struct DecalPlacement
{
    unsigned char aucUnknown00[0xa0];   // +0x00
    __m128 kPosition;                   // +0xa0
    float fWidth;                       // +0xb0
    float fHeight;                      // +0xb4
    unsigned char aucUnknownB8[0x0c];   // +0xb8
    unsigned short usSubTextures;       // +0xc4
};

// src: PC_PDB_2019 (BSTempEffect: the manager's temporary effects; the decal placement pointer at 0x38 is assumed)
class BSTempEffect : public NiRefObject
{
public:
    unsigned char aucUnknown10[0x28];   // +0x10
    DecalPlacement* pPlacement;         // +0x38
};

// The decal being placed, compared against the existing ones (names assumed).
struct DecalQuery
{
    unsigned char aucUnknown00[0x30];   // +0x00
    __m128 kPosition;                   // +0x30
    unsigned char aucUnknown40[0x4c];   // +0x40
    float fWidth;                       // +0x8c
    float fHeight;                      // +0x90
    unsigned char aucUnknown94[0x24];   // +0x94
    float fSpacing;                     // +0xb8
    unsigned char aucUnknownBC[0x24];   // +0xbc
    bool bHasSubTextures;               // +0xe0
};

struct DecalOverlapLambda;
static BSContainer::ForEachResult BGSDecalManager_lambda_021bdc3a_operator_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect);

// Closure of the overlap test lambda: the query and the "may place" result.
struct DecalOverlapLambda
{
    BSContainer::ForEachResult operator()(BSTempEffect* apEffect) const { return BGSDecalManager_lambda_021bdc3a_operator_call(this, apEffect); }

    const DecalQuery* pQuery;   // +0x00
    bool* pbCanPlace;           // +0x08
};

// src: RTTI (BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>; only the iteration this file needs)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }

    // Calls the functor on each item until it returns something other than Continue.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }

    T* pData;                 // +0x00
    unsigned int uiCapacity;  // +0x08
    unsigned int uiPad0C;     // +0x0c
    unsigned int uiSize;      // +0x10
};

class BGSDecalManager
{
public:
    unsigned char aucUnknown000[0x21b8];          // +0x00
    BSTArray<NiPointer<BSTempEffect> > kDecals;   // +0x21b8

    template <class FUNCTOR>
    void ForEachDecal(const FUNCTOR& arFunctor) const;
};

// src: PC_PDB_2019 0x140184f00
template <>
void BGSDecalManager::ForEachDecal<DecalOverlapLambda>(const DecalOverlapLambda& arFunctor) const
{
    kDecals.ForEach(arFunctor);
}

// The lambda body: stops at the first existing decal that overlaps the query.
static BSContainer::ForEachResult BGSDecalManager_lambda_021bdc3a_operator_call(const DecalOverlapLambda* apLambda, BSTempEffect* apEffect)
{
    const DecalPlacement* pPlacement = apEffect->pPlacement;
    if (pPlacement)
    {
        const DecalQuery* pQuery = apLambda->pQuery;
        if ((pPlacement->usSubTextures > 0) == pQuery->bHasSubTextures)
        {
            const float fExtent = pPlacement->fWidth > pPlacement->fHeight ? pPlacement->fWidth : pPlacement->fHeight;
            __m128 kDelta = _mm_sub_ps(pQuery->kPosition, pPlacement->kPosition);
            kDelta = _mm_mul_ps(kDelta, kDelta);
            float afDelta[4];
            _mm_storeu_ps(afDelta, kDelta);
            const float fQueryExtent = pQuery->fWidth > pQuery->fHeight ? pQuery->fWidth : pQuery->fHeight;
            const float fReach = fQueryExtent + fExtent;
            const float fLimit = fReach * fReach / pQuery->fSpacing;
            if (!(afDelta[1] + afDelta[0] + afDelta[2] > fLimit))
            {
                *apLambda->pbCanPlace = false;
                return BSContainer::kStop;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSDecalManager_ForEachDecal_lambda_021bdc3a

// @f4 0x140184f50  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_DoAddDecal {
struct TraversalVisitor;

int DoAddDecal_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoAddDecal(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = DoAddDecal_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoAddDecal(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_DoAddDecal

// @f4 0x140185020  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_09e6c714 {
class Unknown_Node;
class Unknown_Leaf;

// A scene-graph object: slot 4 returns it as a node with children, slot 8 as a leaf.
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Unknown_Node* AsNode();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual Unknown_Leaf* AsLeaf();
};

typedef unsigned short ChildCount;
typedef NiAVObject* ChildPointer;

// A node with an array of children and a 16-bit child count.
class Unknown_Node {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    ChildPointer* unk128;
    short unk130;
    ChildCount unk132;
};

// Called for every leaf; a result of 1 stops the walk.
int BGSDecalManager_lambda_09e6c714_operator_call(void* context, Unknown_Leaf* leaf);

// Visits every leaf under object; stops as soon as a visit returns 1.
int BSVisit_TraverseScenegraphGeometries_lambda_09e6c714(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        Unknown_Leaf* leaf = apAVObject->AsLeaf();
        if (leaf) {
            result = BGSDecalManager_lambda_09e6c714_operator_call(visitor, leaf);
        } else {
            Unknown_Node* node = apAVObject->AsNode();
            if (node) {
                unsigned int count = node->unk132;
                for (unsigned int i = 0; i < count && result != 1; ++i) {
                    NiAVObject* child = node->unk128[i];
                    result = BSVisit_TraverseScenegraphGeometries_lambda_09e6c714(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_09e6c714

// @f4 0x1401850e0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_25264f67 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BGSDecalManager_lambda_25264f67_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_25264f67(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BGSDecalManager_lambda_25264f67_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_25264f67(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_25264f67

// @f4 0x1401851f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_ctor

// @f4 0x140185210  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_ctor

// @f4 0x140185230  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_ctor

// @f4 0x140185310  bssystem/BSTMessageQueue.h:237
namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_ctor {
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(void* self);
extern "C" void* BSTCommonStaticMessageQueue_vftable_BGSDecalManager;

struct BSTCommonStaticMessageQueue {
    void* vtable;
    uint8_t unk08[0x2078];
    void* unk2080;
};

extern "C" BSTCommonStaticMessageQueue* BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_ctor(BSTCommonStaticMessageQueue* self)
{
    void* inner = reinterpret_cast<uint8_t*>(self) + 0x80;
    self->vtable = &BSTCommonStaticMessageQueue_vftable_BGSDecalManager;
    if (inner != nullptr) {
        BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(inner);
        self->unk2080 = inner;
    } else {
        self->unk2080 = nullptr;
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_ctor

// @f4 0x1401853b0  shared/tempeffects/BSTempEffect.h:89
namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_ctor {
uint64_t ITempEffectFactory_RegisterFactory(uint8_t, uint64_t);

extern unsigned char ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable[];

uint64_t ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable);
    ITempEffectFactory_RegisterFactory(2, self);
    return self;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_ctor

// @f4 0x140185500
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSDecalManager {
void BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BGSDecalManager(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BGSDecalManager

// @f4 0x140185520  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager {
class BGSDecalManager {
public:
    struct PendingSkinnedDecal {
        void* geometry;
        void* decal;
        unsigned char parameters[8];
        PendingSkinnedDecal() : geometry(0), decal(0) {}
    };
};
extern void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager(void* self, void* apElement);

namespace BSTLocklessQueue {
template<class T, int Capacity, int Mode>
class PtrMultiProdCons {
    __declspec(align(64)) T* QueueA[Capacity];
    volatile unsigned uiQueueStart;
    char startIsolation[124];
    volatile unsigned uiQueueFetched;
    char fetchedIsolation[124];
    volatile unsigned uiQueueEnd;
    char endIsolation[124];
    volatile unsigned uiQueueAlloced;
    char allocationIsolation[124];

public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
};
template<class Queue, class T, int Count, int Mode> class ObjQueueBase {
    T ObjectA[Count];
    __declspec(align(128)) Queue Queued;
    Queue Free;
    ObjQueueBase();
};
typedef PtrMultiProdCons<BGSDecalManager::PendingSkinnedDecal, 256, 0> PointerQueue;

template <>
// src: PC_PDB_2019 0x140185520
ObjQueueBase<PointerQueue, BGSDecalManager::PendingSkinnedDecal, 128, 0>::ObjQueueBase() {
    for (unsigned i = 0; i < 128; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager(&Free, &ObjectA[i]);
}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSDecalManager

// @f4 0x140185710  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDecalManager {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDecalManager();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDecalManager()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSDecalManager

// @f4 0x140185760  bsmain/Setting.h:998
namespace ns_SettingT_INIPrefSettingCollection_ctor_int {
extern "C" {
    extern void* SettingT_INIPrefSettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_INIPrefSettingCollection_InitCollection();
}

struct Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" Coll* SettingT_INIPrefSettingCollection_pCollection;

struct Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    Setting(void* a2, uint32_t a3);
};

Setting::Setting(void* apID, uint32_t aiValue)
    : defVal(apID), name(aiValue), vtbl(SettingT_INIPrefSettingCollection_vftable)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Register(this);
    etMemContextS = saved;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_ctor_int

// @f4 0x1401857e0  bsmain/Setting.h:1004
namespace ns_SettingT_INIPrefSettingCollection_ctor_uint {
extern "C" {
    extern void* SettingT_INIPrefSettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_INIPrefSettingCollection_InitCollection();
}

struct Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" Coll* SettingT_INIPrefSettingCollection_pCollection;

struct Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    Setting(void* a2, uint32_t a3);
};

Setting::Setting(void* apID, uint32_t aiValue)
    : defVal(apID), name(aiValue), vtbl(SettingT_INIPrefSettingCollection_vftable)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Register(this);
    etMemContextS = saved;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_ctor_uint

// @f4 0x140185860  bsmain/BSMultiBoundAABB.h:53
namespace ns_BSMultiBoundAABB_ctor_NiPoint3 {
struct BoundsVTable;

struct __declspec(align(16)) NiPoint3A
{
    Point3 position;
};

struct __declspec(align(16)) MultiBoundShape
{
    const BoundsVTable* vtable;
    uint32_t referenceCount;
    uint64_t boundFlags;
    uint32_t updateCount;
};

struct BSMultiBoundAABB : MultiBoundShape
{
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

extern const BoundsVTable BSMultiBoundAABB_vftable;
void BSMultiBoundShape_ctor(MultiBoundShape* bounds);

BSMultiBoundAABB* BSMultiBoundAABB_ctor_NiPoint3(BSMultiBoundAABB* box, const Point3& arCenter, const Point3& arHalfExtents)
{
    BSMultiBoundShape_ctor(box);
    box->vtable = &BSMultiBoundAABB_vftable;
    box->Center.position = arCenter;
    box->HalfExtents.position = arHalfExtents;
    return box;
}
}   // namespace ns_BSMultiBoundAABB_ctor_NiPoint3

// @f4 0x1401858c0  bsmain/BSMultiBoundOBB.h:53
namespace ns_BSMultiBoundOBB_ctor_NiPoint3 {
// A 3x3 rotation stored as three 16-byte rows.  src: modding community
__declspec(align(16)) struct NiMatrix3
{
    float entry[3][4];
};

extern const void* BSMultiBoundAABB_vftable[];  // BSMultiBoundAABB vtable  src: RTTI
extern const void* BSMultiBoundOBB_vftable[];  // BSMultiBoundOBB vtable  src: RTTI

void BSMultiBoundShape_ctor(void* shape);

// An oriented bounding box for a multibound.  src: RTTI
struct BSMultiBoundOBB
{
    const void* const* vtable;
    uint64_t unk08;
    uint32_t kCullResult;
    uint32_t unk14;
    uint64_t unk18;
    NiPoint3 center;
    float unk2c;
    NiPoint3 size;
    float unk3c;
    NiMatrix3 rotation;

    BSMultiBoundOBB* BSMultiBoundOBB_ctor_NiPoint3(const NiPoint3& boxCenter, const NiPoint3& boxSize, const NiMatrix3& boxRotation);
};

// Builds the box: the shape base, then the axis-aligned part (center and size), then the rotation.
BSMultiBoundOBB* BSMultiBoundOBB::BSMultiBoundOBB_ctor_NiPoint3(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, const NiMatrix3& arAxis)
{
    BSMultiBoundShape_ctor(this);
    vtable = BSMultiBoundAABB_vftable;
    center.x = arCenter.x;
    center.y = arCenter.y;
    center.z = arCenter.z;
    size.x = arHalfExtents.x;
    size.y = arHalfExtents.y;
    size.z = arHalfExtents.z;
    vtable = BSMultiBoundOBB_vftable;
    _mm_store_ps(rotation.entry[0], _mm_load_ps(arAxis.entry[0]));
    _mm_store_ps(rotation.entry[1], _mm_load_ps(arAxis.entry[1]));
    _mm_store_ps(rotation.entry[2], _mm_load_ps(arAxis.entry[2]));
    return this;
}
}   // namespace ns_BSMultiBoundOBB_ctor_NiPoint3

// @f4 0x140185950  shared/misc/BGSDecalManager.cpp:134
namespace ns_BSTempEffectScreenSpaceDecal_ctor_BSDeferredDecal {
struct DECAL_CREATION_DATA;
struct BSTempEffectScreenSpaceDecal;
struct BSDFDecal;
struct NiRefObject;

class TESObjectCELL;
struct DECAL_CREATION_DATA
{
    uint8_t pad0[0x98];
    TESObjectCELL* pParentCell; // +0x98
    uint8_t pada0[0x2d];
    unsigned char bPermanent; // +0xcd
    uint8_t padce[0xe];
    float fDecalLifetime; // +0xdc
};

struct BSTempEffectScreenSpaceDecal
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    NiRefObject* m38; // +0x38
};

struct BSDFDecal
{
    uint8_t pad0[0x8];
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};


extern unsigned char BSTempEffectScreenSpaceDecal_vftable[];
extern void* BSShaderManager_St;
void BSTempEffect_ctor_TESObjectCELL(void*, void*, float);
void ShadowSceneNode_AddDecal(void*, void*);

void* BSTempEffectScreenSpaceDecal_ctor_BSDeferredDecal(BSTempEffectScreenSpaceDecal* apThis, BSDFDecal* apDecal, const DECAL_CREATION_DATA& arDecalData)
{
    BSTempEffect_ctor_TESObjectCELL(apThis, arDecalData.pParentCell, arDecalData.fDecalLifetime);
    apThis->m0 = BSTempEffectScreenSpaceDecal_vftable;
    apThis->m30 = arDecalData.bPermanent;
    (&apThis->m38)[0] = 0;
    ShadowSceneNode_AddDecal(BSShaderManager_St, apDecal);
    if ((void*)apThis->m38 != apDecal)
    {
        NiRefObject* value5 = apThis->m38;
        if (apDecal != 0)
        {
            void* value4 = apThis->m38;
            _InterlockedIncrement((long*)&apDecal->m_uiRefCount);
            value5 = (NiRefObject*)value4;
        }
        apThis->m38 = (NiRefObject*)apDecal;
        if (value5 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value5->m_uiRefCount);
            if (count0 == 0)
            {
                value5->vf1();
            }
        }
    }
    return apThis;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_ctor_BSDeferredDecal

// @f4 0x1401859f0  shared/misc/BGSDecalManager.cpp:130
namespace ns_BSTempEffectScreenSpaceDecal_ctor_BGSDecalManager {
struct BSTempEffectScreenSpaceDecal
{
	void** pVtable;
	char pad08[0x28];
	unsigned char u30;
	char pad31[0x7];
	unsigned __int64 u38;
};
extern void* BSTempEffectScreenSpaceDecal_vftable[];
void BSTempEffect_ctor(BSTempEffectScreenSpaceDecal* apThis);

BSTempEffectScreenSpaceDecal* BSTempEffectScreenSpaceDecal_ctor_BGSDecalManager(BSTempEffectScreenSpaceDecal* apThis)
{
	BSTempEffect_ctor(apThis);
	apThis->pVtable = BSTempEffectScreenSpaceDecal_vftable;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_ctor_BGSDecalManager

// @f4 0x140185a20  shared/misc/BGSDecalManager.h:94
namespace ns_DECAL_CREATION_DATA_ctor {
// src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    float x;
    float y;
    float z;
};
// One row of a rotation.  src: reasoned (four floats, as CommonLibF4's NiMatrix3 rows)
struct NiPoint4 {
    NiPoint4& operator=(const NiPoint4& row)
    {
        Set(row.x, row.y, row.z, row.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};
// A rotation: three rows of four floats.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& mat)
    {
        for (int i = 0; i < 3; ++i)
            rows[i] = mat.rows[i];
        return *this;
    }
    NiPoint4 rows[3];
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (Gamebryo)
class NiColor {
public:
    NiColor() : r(0), g(0), b(0) {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
    float r;
    float g;
    float b;
};
// NiPoint3::ZERO and NiMatrix3::IDENTITY.  src: modding community (Gamebryo)
extern const NiPoint3 NiPoint3_ZERO;
extern const NiMatrix3 NiMatrix3_IDENTITY;

// A handle to a reference.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct RefHandle {
    RefHandle() : iHandle(0) {}
    RefHandle& operator=(const RefHandle& other) { iHandle = other.iHandle; return *this; }
    uint32_t iHandle;
};
// The empty handle.  src: reasoned
extern const RefHandle BSUntypedPointerHandle_21_5_hNull;

class NiNode;
class BGSTextureSet;
class TESObjectCELL;
// What a new decal is placed on and how it looks.  src: PC_PDB_2019 (class name, field names and types; NiPoint3A
// written as NiPoint3 and its padding)
class DECAL_CREATION_DATA {
public:
    // src: PC_PDB_2019 (bound name)
    DECAL_CREATION_DATA();

    NiMatrix3 kProjection;                 // +00
    NiPoint3 pOrigin;                      // +30
    float fOriginPad;
    NiPoint3 pDirection;                   // +40
    float fDirectionPad;
    NiPoint3 pSurfaceNormal;               // +50
    float fSurfaceNormalPad;
    RefHandle hObjRefr;                    // +60
    NiPointer<NiAVObject> spAVObj;         // +68
    NiNode* pClone;                        // +70
    BGSTextureSet* pTexSet;                // +78
    BGSTextureSet* pTexSet2;               // +80
    int iIndex;                            // +88
    float fDecalWidth;                     // +8C
    float fDecalHeight;                    // +90
    float fDecalDepth;                     // +94
    TESObjectCELL* pParentCell;            // +98
    float fParallaxOcclusionScale;         // +A0
    NiNode* pSkinnedDecalNode;             // +A8
    float fSpecular;                       // +B0
    float fDecalEpsilon;                   // +B4
    float fPlacementRadius;                // +B8
    NiColor fVertexColor;                  // +BC
    unsigned int iBodyParts;               // +C8
    unsigned char cSubTex;                 // +CC
    bool bPermanent;                       // +CD
    bool bParallaxOcclusionShadows;        // +CE
    bool bAlphaTesting;                    // +CF
    bool bAlphaBlending;                   // +D0
    bool bMultiplicativeBlending;          // +D1
    unsigned char ucParallaxOcclusionMaxPasses;   // +D2
    bool bModelSpace;                      // +D3
    bool bForceFade;                       // +D4
    bool bTwoSided;                        // +D5
    bool bPreprocessed;                    // +D6
    bool bManualSaveLoad;                  // +D7
    unsigned int uiSceneGraphIndex;        // +D8
    float fDecalLifetime;                  // +DC
    bool bDynamic;                         // +E0
    bool bUseGbufferNormal;                // +E1
};

// Builds empty decal data: no reference or object, the identity projection, white, and the default sizes.
// src: PC_PDB_2019 0x140185a20
DECAL_CREATION_DATA::DECAL_CREATION_DATA()
{
    pOrigin = NiPoint3_ZERO;
    pDirection = NiPoint3_ZERO;
    pSurfaceNormal = NiPoint3_ZERO;
    hObjRefr = BSUntypedPointerHandle_21_5_hNull;
    pClone = 0;
    pTexSet = 0;
    pTexSet2 = 0;
    iIndex = -1;
    fDecalWidth = 0;
    fDecalHeight = 0;
    fDecalDepth = 0;
    kProjection = NiMatrix3_IDENTITY;
    fVertexColor = NiColor(1.0f, 1.0f, 1.0f);
    cSubTex = 0;
    bPermanent = false;
    bParallaxOcclusionShadows = true;
    bAlphaTesting = true;
    pParentCell = 0;
    fParallaxOcclusionScale = 0;
    bMultiplicativeBlending = false;
    ucParallaxOcclusionMaxPasses = 0;
    bModelSpace = false;
    bForceFade = false;
    pSkinnedDecalNode = 0;
    bAlphaBlending = false;
    fSpecular = 4.0f;
    fDecalEpsilon = 15.0f;
    fPlacementRadius = 16.0f;
    bTwoSided = false;
    bPreprocessed = false;
    iBodyParts = 0;
    bManualSaveLoad = false;
    uiSceneGraphIndex = 0;
    fDecalLifetime = 30.0f;
    bDynamic = false;
    bUseGbufferNormal = true;
}
}   // namespace ns_DECAL_CREATION_DATA_ctor

// @f4 0x140185c10  shared/misc/BGSDecalManager.cpp:695
extern uint8_t BGSDecalManager_bForceAllDecals_uValue_str;

uint64_t DoAddDecal_ctor(uint64_t self, uint64_t arDecalData, uint64_t abForceAdd, uint64_t auiSkinnedDecalsThisFrame)
{
    *reinterpret_cast<uint64_t*>(self) = arDecalData;
    *reinterpret_cast<uint32_t*>(self + 0x8) = static_cast<uint32_t>(auiSkinnedDecalsThisFrame);
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    const uint8_t value4 = BGSDecalManager_bForceAllDecals_uValue_str;
    *reinterpret_cast<uint8_t*>(self + 0x10) = (static_cast<uint8_t>(static_cast<uint32_t>(value4)) | static_cast<uint8_t>(abForceAdd));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arDecalData + 0xd8);
    *reinterpret_cast<uint8_t*>(self + 0x11) = static_cast<uint8_t>(value6 > 0);
    return self;
}

// @f4 0x140185c40  shared/tempeffects/BSTempEffect.h:70
namespace ns_ITempEffectFactory_ctor {
extern const char ITempEffectFactory_vftable[];

DispatchObject* ITempEffectFactory_ctor(DispatchObject* self)
{
    self->dispatch = ITempEffectFactory_vftable;
    return self;
}
}   // namespace ns_ITempEffectFactory_ctor

// @f4 0x140185c50  gamebryo/corelibs/nimain/NiColor.inl:18
namespace ns_NiColor_ctor {
// Three floats.
struct Point3
{
	float m_x;  // 00
	float m_y;  // 04
	float m_z;  // 08
};

// Makes a point of the three coordinates (returned by value).
Point3 NiColor_ctor(float fR, float fG, float fB)
{
	Point3 result;
	result.m_x = fR;
	result.m_y = fG;
	result.m_z = fB;
	return result;
}
}   // namespace ns_NiColor_ctor

// @f4 0x140185c70
namespace ns_BGSDecalManager_PendingSkinnedDecal_ctor {
// Copies a pair of counted references and a 32-bit value from a_source, adding a reference to each object.


struct CountedRef
{
	void Assign(const CountedRef& a_rhs)
	{
		ptr = a_rhs.ptr;
		RefCounted* object = a_rhs.ptr;
		if (object)
			_InterlockedIncrement(&object->refCount);
		ptr = object;
	}

	RefCounted* ptr;  // 00
};

struct PendingSkinnedDecal
{
	PendingSkinnedDecal* BGSDecalManager_PendingSkinnedDecal_ctor(const PendingSkinnedDecal& a_source);

	CountedRef first;   // 00
	CountedRef second;  // 08
	uint32_t value;     // 10
};

PendingSkinnedDecal* PendingSkinnedDecal::BGSDecalManager_PendingSkinnedDecal_ctor(const PendingSkinnedDecal& a_source)
{
	first.Assign(a_source.first);
	second.Assign(a_source.second);
	value = a_source.value;
	return this;
}
}   // namespace ns_BGSDecalManager_PendingSkinnedDecal_ctor

// @f4 0x140185cb0
TwoPointers* BGSDecalManager_PendingSkinnedDecal_ctor_2(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x140185cc0  shared/misc/BGSDecalManager.cpp:1509
namespace ns_RemoveTempDecalNodeFunctor_ctor {
// Returns the object itself.
void* RemoveTempDecalNodeFunctor_ctor(void* self) { return self; }
}   // namespace ns_RemoveTempDecalNodeFunctor_ctor

// @f4 0x140185cd0  WindowsKits/8.0/include/um/directxmath.h:365
namespace ns_DirectX_XMMATRIX_ctor_m128 {
struct XMMATRIX
{
    __m128 rows[4];
};

XMMATRIX* DirectX_XMMATRIX_ctor_m128(XMMATRIX* result, const __m128& R0, const __m128& R1, const __m128& R2, const __m128& R3)
{
    result->rows[0] = R0;
    result->rows[1] = R1;
    result->rows[2] = R2;
    result->rows[3] = R3;
    return result;
}
}   // namespace ns_DirectX_XMMATRIX_ctor_m128

// @f4 0x140185d00  WindowsKits/8.0/include/um/directxmath.h:364
// Returns the object itself.
void* DirectX_XMMATRIX_ctor_BGSDecalManager(void* self) { return self; }

// @f4 0x140185d10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_dtor {
struct BGSDecalEmitter;  // BGSDecalEmitter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSDecalEmitterPtrArray::BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_dtor

// @f4 0x140185d50  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_dtor

// @f4 0x140185dc0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_dtor

// @f4 0x140185ef0  shared/tempeffects/BSTempEffect.h:96
namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_dtor {
uint64_t ITempEffectFactory_UnregisterFactory(uint8_t);

extern unsigned char ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable[];
extern unsigned char ITempEffectFactory_vftable[];

uint64_t ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable);
    ITempEffectFactory_UnregisterFactory(2);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
    return reinterpret_cast<uintptr_t>(ITempEffectFactory_vftable);
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_dtor

// @f4 0x140185fe0
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BGSDecalManager {
struct NiRefObject {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

inline uint32_t DecRefCount(NiRefObject* object) {
    uint32_t count = _InterlockedDecrement(&object->refCount);
    if (count == 0) object->DeleteThis();
    return count;
}

struct PendingSkinnedDecal {
    NiRefObject* a;
    NiRefObject* b;
    uint64_t pad;
};

struct Table {
    PendingSkinnedDecal elems[128];
    void BSTLocklessQueue_ObjQueueBase_dtor_BGSDecalManager();
};

void Table::BSTLocklessQueue_ObjQueueBase_dtor_BGSDecalManager() {
    PendingSkinnedDecal* p = elems + 128;
    for (int i = 127; i >= 0; --i) {
        --p;
        NiRefObject* o = p->b;
        if (o) DecRefCount(o);
        o = p->a;
        if (o) DecRefCount(o);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BGSDecalManager

// @f4 0x1401860a0  shared/misc/BGSDecalManager.cpp:140
namespace ns_BSTempEffectScreenSpaceDecal_dtor {
// A reference-counted object; the count sits after the vtable pointer.  src: reasoned name
class NiRefObject {
public:
    virtual void Destroy();     // vtable +0
    virtual void Release();     // vtable +8
    volatile long refCount;     // +0x08
};

// A screen-space decal effect.  src: reasoned name
struct BSTempEffectScreenSpaceDecal {
    void* vtable;           // +0x00
    char pad08[0x30];
    NiRefObject* payload;     // +0x38
};

// The decal vtable.  src: RTTI
extern "C" char BSTempEffectScreenSpaceDecal_vftable[];

// The decal manager.  src: reasoned name
extern "C" void* BSShaderManager_St;

extern "C" void ShadowSceneNode_RemoveDecal(void* manager, NiRefObject* payload);
extern "C" void BSTempEffect_dtor(void* self);

// Releases the decal's payload and then destroys the base object.
void BSTempEffectScreenSpaceDecal_dtor(BSTempEffectScreenSpaceDecal* self)
{
    NiRefObject* payload = self->payload;
    self->vtable = BSTempEffectScreenSpaceDecal_vftable;
    if (payload != NULL)
        ShadowSceneNode_RemoveDecal(BSShaderManager_St, payload);

    NiRefObject* current = self->payload;
    if (current != NULL) {
        long count = _InterlockedDecrement(&current->refCount);
        if (count == 0)
            current->Release();
    }

    BSTempEffect_dtor(self);
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_dtor

// @f4 0x140186120  gamebryo/corelibs/nimain/NiObject.h:164
namespace ns_NiObject_dtor {
struct NiObject {
    void* m_vt;
};
extern "C" char NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void NiObject_dtor(NiObject* self) { self->m_vt = &NiRefObject_vftable; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace ns_NiObject_dtor

// @f4 0x140186140
namespace ns_BGSDecalManager_PendingSkinnedDecal_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; BGSDecalManager_PendingSkinnedDecal_dtor releases both, the second first.
struct PendingSkinnedDecal
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void BGSDecalManager_PendingSkinnedDecal_dtor();
};

void PendingSkinnedDecal::BGSDecalManager_PendingSkinnedDecal_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_BGSDecalManager_PendingSkinnedDecal_dtor

// @f4 0x140186190  bsshader/ShadowSceneNode.h:83
namespace ns_BSDeferredDecal_BSDFDecal_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSDeferredDecal_BSDFDecal_operator_new(uint64_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_BSDeferredDecal_BSDFDecal_operator_new

// @f4 0x1401861e0  bsmain/BSMultiBoundAABB.h:49
namespace ns_BSMultiBoundAABB_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSMultiBoundAABB_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_BSMultiBoundAABB_operator_delete

// @f4 0x140186250  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSDeferredDecal_BSDFDecal_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSDeferredDecal_BSDFDecal_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSDeferredDecal_BSDFDecal_operator_assign

// @f4 0x140186290  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSTempEffect_operator_assign_BGSDecalManager(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x1401862d0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSTempEffect_operator_assign_BGSDecalManager_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSTempEffect_operator_assign_BGSDecalManager_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSTempEffect_operator_assign_BGSDecalManager_2

// @f4 0x140186310  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSTempEffectParticle_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSTempEffectParticle_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSTempEffectParticle_operator_assign

// @f4 0x140186350  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_BSTriShape_operator_assign_BGSDecalManager {
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSTriShape_operator_assign_BGSDecalManager(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_BSTriShape_operator_assign_BGSDecalManager

// @f4 0x140186390  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSTriShape_operator_assign_BGSDecalManager_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSTriShape_operator_assign_BGSDecalManager_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSTriShape_operator_assign_BGSDecalManager_2

// @f4 0x1401863e0  gamebryo/corelibs/nimain/NiPoint3.h:232
// Four floats held as one 16-byte vector.
struct Quad
{
	__m128 m_value;  // 00

	Quad* NiPoint3A_operator_assign(const Quad& a_other);
};

// Copies the other vector and returns this.
Quad* Quad::NiPoint3A_operator_assign(const Quad& a_other)
{
	m_value = a_other.m_value;
	return this;
}

// @f4 0x1401863f0
namespace ns_BGSDecalManager_PendingSkinnedDecal_operator_assign {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;      // 0x08
};

struct Pointer
{
    NiRefObject* object;

    void Assign(NiRefObject* other)
    {
        NiRefObject* old = object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old)
            {
                if (AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }

    void AssignFrom(const Pointer& src)
    {
        NiRefObject* old = object;
        NiRefObject* other = src.object;
        if (old != other)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old)
            {
                if (AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }
};

struct Pair
{
    Pointer first;        // 0x00
    Pointer second;       // 0x08
    uint32_t value;                 // 0x10

    Pair* BGSDecalManager_PendingSkinnedDecal_operator_assign(const Pair* other);
};

//@@BODY
Pair* Pair::BGSDecalManager_PendingSkinnedDecal_operator_assign(const Pair* other)
{
    first.Assign(other->first.object);
    second.AssignFrom(other->second);
    value = other->value;
    return this;
}
}   // namespace ns_BGSDecalManager_PendingSkinnedDecal_operator_assign

// @f4 0x140186630  WindowsKits/8.0/include/um/directxmathmatrix.inl:3102
namespace ns_DirectX_XMMATRIX_operator_mul {
void DirectX_XMMatrixMultiply(void*, void*);

void* DirectX_XMMATRIX_operator_mul(void* apArg1, void* apArg2)
{
    DirectX_XMMatrixMultiply(apArg2, apArg1);
    return apArg2;
}
}   // namespace ns_DirectX_XMMATRIX_operator_mul

// @f4 0x140186690  gamebryo/corelibs/nimain/NiPoint3.h:261
// src: Havok hkVector4 (returned through memory)
struct LocalHkVector4
{
    LocalHkVector4 NiPoint3A_operator_sub() const; // negated copy
    __m128 quad;
};

LocalHkVector4 LocalHkVector4::NiPoint3A_operator_sub() const
{
    LocalHkVector4 result;
    result.quad = _mm_sub_ps(_mm_setzero_ps(), quad);
    return result;
}

// @f4 0x1401866a0  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_BGSDecalEmitter_operator_call {
class NiRefObject
{
public:
    virtual void v0();
    virtual void Destroy() throw();
    volatile long count;        // 0x08
};

struct RefPtr
{
    NiRefObject* value;

    void Reset() throw()
    {
        NiRefObject* old = value;
        if (old)
        {
            value = 0;
            if (_InterlockedDecrement(&old->count) == 0)
                old->Destroy();
        }
    }
    ~RefPtr() throw()
    {
        NiRefObject* old = value;
        if (old && _InterlockedDecrement(&old->count) == 0)
            old->Destroy();
    }
};

struct Entry
{
    char pad00[0x10];
    RefPtr ref;       // 0x10
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Owner
{
    int BSContainer_ArrayElementDeleter_BGSDecalEmitter_operator_call(Entry* entry);
};

int Owner::BSContainer_ArrayElementDeleter_BGSDecalEmitter_operator_call(Entry* apThing)
{
    if (apThing)
    {
        apThing->ref.Reset();
        apThing->~Entry();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(apThing, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_BGSDecalEmitter_operator_call

// @f4 0x140186730  shared/misc/BGSDecalManager.cpp:698
namespace ns_DoAddDecal_operator_call {
// 0x140186730


class IntrusiveSharedObject {
public:
    virtual ~IntrusiveSharedObject();
};

class IntrusiveObjectPtr {
public:
    IntrusiveSharedObject* ptr;
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* rhs);
};

class DECAL_CREATION_DATA {
public:
    char pad00[0x68];
    IntrusiveObjectPtr target;
    char pad70[0x68];
    unsigned int targetIndex;
};

class BGSDecalManager {
public:
    void InitializeSkinnedDecal(DECAL_CREATION_DATA& data);
};

struct NiRTTI {};
extern NiRTTI BGSDecalNode_ms_RTTI;
extern NiRTTI BSFaceGenNiNode_ms_RTTI;
extern bool BGSDecalManager_bAllowDecalsOnAlpha_uValue_str;
extern unsigned int BGSDecalManager_iMaxSkinDecalsPerFrame_uValue_str;
extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

struct ShaderProp {
    char pad00[0x30];
    uint64_t flags;
};

struct AlphaProp {
    char pad00[0x28];
    uint16_t flags;
    bool GetAlphaTesting() const { return ((flags >> 9) & 1) != 0; }
    bool GetAlphaBlending() const { return (flags & 1) != 0; }
};

class NiAVObject : public IntrusiveSharedObject {
public:
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void v18();
    virtual void v20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    char pad08[8];
    BSFixedString name;
    char pad18[0xF0];
    uint64_t flags;
    char pad110[0x20];
    AlphaProp* alphaProp;
    ShaderProp* shaderProp;
    void* skinInstance;

    bool GetAppCulled() const { return (flags & 1) != 0; }
    bool GetFlag10() const { return ((flags >> 10) & 1) != 0; }
};

struct DecalVisitor {
    DECAL_CREATION_DATA* data;
    unsigned int decalCount;
    unsigned int geomCount;
    bool ignoreLimit;
    bool matchIndex;
};

extern "C" unsigned int DoAddDecal_operator_call(DecalVisitor* self, NiAVObject* apAVObject) {
    unsigned int result = 0;
    if (apAVObject->GetAppCulled() || apAVObject->GetFlag10() ||
        apAVObject->GetRTTI() == &BGSDecalNode_ms_RTTI || apAVObject->GetRTTI() == &BSFaceGenNiNode_ms_RTTI) {
        result = 2;
    } else if (apAVObject->IsTriShape() && !apAVObject->IsDynamicTriShape() &&
               std::strncmp(apAVObject->name.QString(), "MeatCuff_", 9) != 0 &&
               std::strncmp(apAVObject->name.QString(), "Stump_", 6) != 0) {
        ++self->geomCount;
        if (self->matchIndex && self->geomCount != self->data->targetIndex) {
            return BSVisit::Continue;
        }
        ShaderProp* shader = apAVObject->shaderProp;
        AlphaProp* alpha = apAVObject->alphaProp;
        if (!shader || !(((shader->flags & 0xFFFFFFFFULL) & 0x4000000ULL) > 0)) {
            if (alpha && (alpha->GetAlphaTesting() || alpha->GetAlphaBlending()) && !BGSDecalManager_bAllowDecalsOnAlpha_uValue_str) {
                return BSVisit::Continue;
            }
            self->data->target = apAVObject;
            if (apAVObject->skinInstance) {
                if (self->decalCount < BGSDecalManager_iMaxSkinDecalsPerFrame_uValue_str || self->ignoreLimit) {
                    BSTSingletonSDMBase_pinstanceS_BGSDecalManager->InitializeSkinnedDecal(*self->data);
                    ++self->decalCount;
                } else {
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_DoAddDecal_operator_call

// @f4 0x1401868d0  shared/misc/BGSDecalManager.cpp:1512
namespace ns_RemoveTempDecalNodeFunctor_operator_call {
struct NiNodeVTable {
    char pad[0x1e8];
    void (*DetachChild_2)(void* aParent, void* aChild);
};

struct NiNode {
    NiNodeVTable* vtable;
};

struct FadeNodeVTable {
    char pad[8];
    void (*DeleteThis)(void* aNode);
};

struct BSFadeNode {
    FadeNodeVTable* vtable;        // 0x00
    long m_uiRefCount;                      // 0x08
    char pad0[0x108 - 0x0C];                // 0x0C
    unsigned __int64 m_uFlags;              // 0x108
};

struct BGSDecalNode {
    void* vtable;                           // 0x00
    char pad0[0x28 - 0x08];                 // 0x08
    NiNode* m_pkParent;           // 0x28
    char pad1[0x150 - 0x30];                // 0x30
    int m_iDecalSize;                       // 0x150
};

struct NiPointerDecalNode {
    BGSDecalNode* m_pObject;      // 0x00
};

extern "C" {
    void BGSDecalNode_RemoveTempDecals(void* aObject, void* aSecond);
    void* BSFadeNode_FindParentFadeNode(void* aObject);
    void BSFadeNode_UpdateGeomArray(void* aFadeNode, unsigned int aFlags);
}

// RemoveTempDecalNodeFunctor_operator_call  // src: PC_PDB_2019 0x1401868d0
// Removes temporary decals from a node and detaches it from its parent.
int RemoveTempDecalNodeFunctor_operator_call(void* aThis, const NiPointerDecalNode& arNodePtr, bool& arbShouldDelete)
{
    BGSDecalNode* m_pObject = arNodePtr.m_pObject;
    if (m_pObject == nullptr)
        return BSContainer::Continue;
    if (m_pObject->m_pkParent != nullptr) {
        BGSDecalNode_RemoveTempDecals(m_pObject, nullptr);
        if (arNodePtr.m_pObject->m_iDecalSize != 0)
            return BSContainer::Continue;
        BSFadeNode* parentFadeNode = (BSFadeNode*)BSFadeNode_FindParentFadeNode(arNodePtr.m_pObject);
        if (parentFadeNode != nullptr)
            _InterlockedIncrement(&parentFadeNode->m_uiRefCount);
        NiNode* parent = arNodePtr.m_pObject->m_pkParent;
        parent->vtable->DetachChild_2(parent, arNodePtr.m_pObject);
        if (parentFadeNode != nullptr) {
            parentFadeNode->m_uFlags &= ~0x40000000ULL;
            BSFadeNode_UpdateGeomArray(parentFadeNode, 0xFFFFFFFFu);
        }
        arbShouldDelete = true;
        unsigned int newRefCount = 0;
        if (parentFadeNode != nullptr && (newRefCount = _InterlockedDecrement(&parentFadeNode->m_uiRefCount)) == 0) {
            parentFadeNode->vtable->DeleteThis(parentFadeNode);
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    arbShouldDelete = true;
    return BSContainer::Continue;
}
}   // namespace ns_RemoveTempDecalNodeFunctor_operator_call

// @f4 0x140186990
namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BGSDecalManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_dtor_BGSDecalManager(void** self, uint32_t flags) {
    self[0x2080 / 8] = nullptr;
    self[0] = BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BGSDecalManager

// @f4 0x1401869f0
namespace ns_BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTMessageQueue_BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor

// @f4 0x140186a40
namespace ns_ConcreteTempEffectFactory_scalar_deleting_dtor_BSTempEffectScreenSpaceDecal {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ITempEffectFactory_UnregisterFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ConcreteTempEffectFactory_scalar_deleting_dtor_BSTempEffectScreenSpaceDecal(Object* apArg1, int apArg2)
{
    apArg1->m0 = ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable;
    ITempEffectFactory_UnregisterFactory(2, apArg2);
    apArg1->m0 = ITempEffectFactory_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ConcreteTempEffectFactory_scalar_deleting_dtor_BSTempEffectScreenSpaceDecal

// @f4 0x140186ab0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BGSDecalNode_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_BGSDecalNode_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BGSDecalNode_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140186b20
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSTempEffect_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
#endif

NiRefObject** NiPointer_BSTempEffect_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->refCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BSTempEffect_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140186b90
namespace ns_BGSDecalEmitter_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void MemoryManager_Deallocate(void* pool, void* block, bool aligned);

class BSTempEffectParticle
{
public:
    virtual void DeleteThis0() throw();
    virtual void DeleteThis() throw();

    volatile long refCount;
};

class NiPointer
{
public:
    BSTempEffectParticle* ptr;
};

class BGSImpactData;
class BGSDecalEmitter
{
public:
    int iDecalsToEmit;
    bool bFinished;
    BGSImpactData* pDecalImpactData;
    NiPointer spParticleData;
};

// src: PC_PDB_2019 0x140186b90
void* BGSDecalEmitter_scalar_deleting_dtor(BGSDecalEmitter* obj, unsigned int flags)
{
    BSTempEffectParticle* particle = obj->spParticleData.ptr;
    if (particle) {
        obj->spParticleData.ptr = nullptr;
        long count0 = _InterlockedDecrement(&particle->refCount);
        if (count0 == 0)
            particle->DeleteThis();
    }

    particle = obj->spParticleData.ptr;
    if (particle) {
        if (_InterlockedDecrement(&particle->refCount) == 0)
            particle->DeleteThis();
    }

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, false);
    }
    return obj;
}
}   // namespace ns_BGSDecalEmitter_scalar_deleting_dtor

// @f4 0x140186c20
namespace ns_BSMultiBoundAABB_scalar_deleting_dtor {
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* BSMultiBoundAABB_scalar_deleting_dtor(void* self, uint8_t flags)
{
    *(void**)self = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, true);
    }
    return self;
}
}   // namespace ns_BSMultiBoundAABB_scalar_deleting_dtor

// @f4 0x140186c80
namespace ns_BSMultiBoundOBB_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }
};

NiRefObject* BSMultiBoundOBB_scalar_deleting_dtor(NiRefObject* object, unsigned int flags)
{
    object->NiRefObject::~NiRefObject();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, true);
    }
    return object;
}
}   // namespace ns_BSMultiBoundOBB_scalar_deleting_dtor

// @f4 0x140186ce0
namespace ns_BSTempEffectScreenSpaceDecal_scalar_deleting_dtor {
extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern void* BSShaderManager_St;
extern const void* const BSTempEffectScreenSpaceDecal_vftable[];
}

struct NiRefObject
{
    virtual void unk00();
    virtual void unk08();

    long m_uiRefCount;
};

struct BSTempEffectScreenSpaceDecal
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCell;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    NiRefObject* effect;
};

void ShadowSceneNode_RemoveDecal(void* manager, NiRefObject* effect);
void BSTempEffect_dtor(BSTempEffectScreenSpaceDecal* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

void* BSTempEffectScreenSpaceDecal_scalar_deleting_dtor(BSTempEffectScreenSpaceDecal* object, uint32_t flags)
{
    NiRefObject* effect = object->effect;

    object->vtable = BSTempEffectScreenSpaceDecal_vftable;

    if (effect)
        ShadowSceneNode_RemoveDecal(BSShaderManager_St, effect);

    NiRefObject* handle = object->effect;
    if (handle && _InterlockedDecrement(&handle->m_uiRefCount) == 0)
        handle->unk08();

    BSTempEffect_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_scalar_deleting_dtor

// @f4 0x140186d70
namespace ns_ITempEffectFactory_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char ITempEffectFactory_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ITempEffectFactory_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &ITempEffectFactory_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ITempEffectFactory_scalar_deleting_dtor

// @f4 0x140186dc0
namespace ns_BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor {
struct PendingSkinnedDecal;
struct BSTriShape;
struct BSTempEffect;

struct PendingSkinnedDecal
{
    BSTempEffect* m0; // +0x0
    BSTriShape* m8; // +0x8
};

struct BSTriShape
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct BSTempEffect
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor(PendingSkinnedDecal* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        BSTriShape* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        BSTempEffect* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSDecalManager_PendingSkinnedDecal_scalar_deleting_dtor

// @f4 0x140186eb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Add

// @f4 0x140186f10  bscore/BSTArray.inl:602
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Add {
// The allocator functor passed to BSTArrayBase::AddUninitialized. // src: PDB 1.10.155
struct DecalArrayAllocatorFunctor {
    const void* vftable;
    void* owner;
};

struct BGSDecalNode { // src: PDB 1.10.155
    char pad[8];
    volatile long refCount; // +8 m_uiRefCount
};

// NiPointer<BGSDecalNode> keeps its object pointer in the first field. // src: PDB 1.10.155
struct NiPointerDecalNode {
    BGSDecalNode* object;
};

// BSTArray<NiPointer<BGSDecalNode>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct DecalNodeArray {
    NiPointerDecalNode* buffer; // +0x00 pBuffer
    unsigned int allocSize;     // +0x08 iAllocSize
    unsigned int pad;           // +0x0c
    char base;                  // +0x10 BSTArrayBase
};

extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[]; // allocator functor vftable

unsigned int BSTArrayBase_AddUninitialized(void* base, void* functor, unsigned int allocSize, unsigned int elemSize); // src: PDB 1.10.155

unsigned int BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Add(DecalNodeArray* array, NiPointerDecalNode* amValue) // src: PDB 1.10.155
{
    DecalArrayAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.owner = array;
    unsigned int index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->allocSize, 8u);
    goto checkSlot;
checkSlot:
    if (NiPointerDecalNode* elem = &array->buffer[index]) {
        elem->object = amValue->object;
        BGSDecalNode* object = amValue->object;
        if (object)
            _InterlockedIncrement(&object->refCount);
        elem->object = object;
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Add

// @f4 0x140186f80  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* apElement)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = apElement;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager

// @f4 0x140187030  shared/misc/BGSDecalManager.h:500
namespace ns_BGSDecalGroup_AddDecalID {
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

struct BGSDecalGroup {
    uint8_t unk00[8];
    void* kDecalGroupA_pBuffer;
    uint32_t kDecalGroupA_iAllocSize;
    uint32_t pad14;
    uint32_t kDecalGroupA_iSize;
};

extern "C" void BGSDecalGroup_AddDecalID(BGSDecalGroup* self, uint32_t auiDecalID)
{
    uint32_t capacity = self->kDecalGroupA_iAllocSize;
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 8;
    uint32_t index;
    {
        struct {
            void* vtable;
            void* allocator;
        } functor;
        functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = base;
        index = BSTArrayBase_AddUninitialized(reinterpret_cast<BSTArrayBase*>(base + 0x10), reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), capacity, 4);
    }
    if (index != 0xFFFFFFFFU) {
        uint32_t* items = *reinterpret_cast<uint32_t**>(base);
        uint32_t* slot = items + index;
        if (slot != nullptr) {
            *slot = auiDecalID;
        }
    }
}
}   // namespace ns_BGSDecalGroup_AddDecalID

// @f4 0x140187090  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_AddUninitialized {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSDecalEmitterPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSDecalEmitter*));
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1401870d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBGSDecalNode;  // NiPointer<BGSDecalNode>

// BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
struct NiPointerBGSDecalNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBGSDecalNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BGSDecalNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140187110  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBSTempEffect;  // NiPointer<BSTempEffect>

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct NiPointerBSTempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTempEffectArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTempEffect>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140187160  shared/tempeffects/BSTempEffect.h:130
// Does nothing (an empty override or callback).
void BSTempEffect_Attach()
{
}

// @f4 0x140187170  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Clear {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSDecalEmitterPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Clear

// @f4 0x1401871a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Clear

// @f4 0x140187220  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Clear

// @f4 0x1401872a0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDecalManager {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDecalManager: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDecalManager();

    uint64_t         table[0x100];  // 000
    Bucket buckets[4];    // 800
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDecalManager()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSDecalManager

// @f4 0x140187310  shared/tempeffects/BSTempEffect.h:104
namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_Create {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, bool aligned, uint32_t extra);
extern "C" void BSTempEffect_ctor(void* object);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

// The screen space decal vtable.
// src: RTTI (?7BSTempEffectScreenSpaceDecal)
extern "C" void* BSTempEffectScreenSpaceDecal_vftable[];

// The object this factory builds.
// src: reasoned name
struct ScreenSpaceDecal {
    void* vtable;       // +0x00
    char pad8[0x28];
    uint8_t flag30;     // +0x30
    char pad31[7];
    void* value38;      // +0x38
};

// Allocates and initialises a screen space decal.
// src: reasoned name
ScreenSpaceDecal* CreateScreenSpaceDecal()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScreenSpaceDecal* decal =
        static_cast<ScreenSpaceDecal*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ScreenSpaceDecal), false, 0));
    if (decal != NULL) {
        BSTempEffect_ctor(decal);
        decal->flag30 = 0;
        decal->vtable = BSTempEffectScreenSpaceDecal_vftable;
        decal->value38 = NULL;
        return decal;
    }
    return NULL;
}
}   // namespace ns_ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_Create

// @f4 0x140187390  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_DestructItems(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x1401873e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_DestructItems(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_DestructItems

// @f4 0x140187430  shared/tempeffects/BSTempEffect.h:131
class BSTempEffect;

// src: RTTI and CommonLibF4 declaration order, BSTempEffect::Detach, slot 0x2A.
extern "C" void BSTempEffect_Detach(BSTempEffect*)
{
}

// @f4 0x140187440  bscore/bstlocklessqueue.h:352
namespace ns_BSTLocklessQueue_ObjQueueBase_FreeObject_BGSDecalManager {
struct Object;

struct Object
{
    uint8_t pad0[0x1600];
    unsigned char m8; // +0x8
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager(void*);

void BSTLocklessQueue_ObjQueueBase_FreeObject_BGSDecalManager(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager(&apArg1->m8);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_FreeObject_BGSDecalManager

// @f4 0x140187450  shared/tempeffects/BSTempEffect.h:150
namespace ns_BSTempEffect_GetAge {
// src: reasoned name (reads a float member). A small object that keeps a float
// at offset 0x20.
struct BSTempEffect {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCell;
    float fAge;
    float GetAge();
};

// Returns the float at offset 0x20.
float BSTempEffect::GetAge()
{
    return fAge;
}
}   // namespace ns_BSTempEffect_GetAge

// @f4 0x140187460  shared/tesforms/gameplay/BGSImpactData.h:176
namespace ns_BGSImpactData_GetAlphaBlending {
struct BGSImpactData
{
	char pad00[0xb5];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
    bool GetAlphaBlending() const;
};

bool BGSImpactData::GetAlphaBlending() const
{
	return ucField;
}
}   // namespace ns_BGSImpactData_GetAlphaBlending

// @f4 0x140187470  shared/tesforms/gameplay/DecalData.h:112
namespace ns_DecalData_GetAlphaBlending {
struct DecalData
{
	char pad00[0x1d];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
    bool GetAlphaBlending() const;
};

bool DecalData::GetAlphaBlending() const
{
	return ucField;
}
}   // namespace ns_DecalData_GetAlphaBlending

// @f4 0x140187480  gamebryo/corelibs/nimain/NiAlphaProperty.inl:35
namespace ns_NiAlphaProperty_GetAlphaBlending {
struct NiAlphaProperty
{
    bool NiAlphaProperty_GetAlphaBlending() const;

    uint8_t unk00[0x28];
    uint16_t m_uFlags; // 0x28
};

// Whether flag bit 0 is set.
bool NiAlphaProperty::NiAlphaProperty_GetAlphaBlending() const
{
    return (m_uFlags & 1) != 0;
}
}   // namespace ns_NiAlphaProperty_GetAlphaBlending

// @f4 0x140187490  shared/tesforms/gameplay/BGSImpactData.h:184
namespace ns_BGSImpactData_GetAlphaTesting {
struct BGSImpactData
{
	char pad00[0xb5];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
    bool GetAlphaTesting() const;
};

bool BGSImpactData::GetAlphaTesting() const
{
	return ucField;
}
}   // namespace ns_BGSImpactData_GetAlphaTesting

// @f4 0x1401874a0  shared/tesforms/gameplay/DecalData.h:116
namespace ns_DecalData_GetAlphaTesting {
struct DecalData
{
	char pad00[0x1d];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
    bool GetAlphaTesting() const;
};

bool DecalData::GetAlphaTesting() const
{
	return ucField;
}
}   // namespace ns_DecalData_GetAlphaTesting

// @f4 0x1401874b0  gamebryo/corelibs/nimain/NiAlphaProperty.inl:72
namespace ns_NiAlphaProperty_GetAlphaTesting {
// An object with packed flags at +0x28.  src: reasoned name
struct NiAlphaProperty {
    char unknown000[0x28];
    uint16_t m_uFlags;

    uint32_t NiAlphaProperty_GetAlphaTesting() const;
};

// The 1-bit field at bit 9.
uint32_t NiAlphaProperty::NiAlphaProperty_GetAlphaTesting() const
{
    return (m_uFlags >> 9) & 1;
}
}   // namespace ns_NiAlphaProperty_GetAlphaTesting

// @f4 0x1401874c0  gamebryo/corelibs/nimain/NiAVObject.inl:28
namespace ns_NiAVObject_GetAppCulled {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt108By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[66]) & 0x1;
}
}   // namespace ns_NiAVObject_GetAppCulled

// @f4 0x1401874d0  bscore/BSTArray.inl:481
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_GetAt {
struct Object
{
    uint32_t* BSTArray_unsigned_int_BSTArrayHeapAllocator_GetAt(uint32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object::BSTArray_unsigned_int_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex) const
{
    return &items[aiIndex];
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_GetAt

// @f4 0x1401874e0  bscore/BSTArray.inl:481
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_GetAt {
// BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_GetAt

// @f4 0x1401874f0  gamebryo/corelibs/nimain/niflags.h:48
bool NiTFlags_unsigned_short_NiProperty_GetBit(const unsigned short* flags, unsigned short mask)
{
    return (*flags & mask) != 0;
}

// @f4 0x140187500  gamebryo/corelibs/nimain/NiAlphaProperty.h:41
namespace ns_NiAlphaProperty_GetBit {
// src: REASONED tests whether any selected bits of the field are set.
bool WordAt28HasMaskBits(const uint16_t* fields, uint16_t uMask) {
    return (fields[20] & uMask) != 0;
}
}   // namespace ns_NiAlphaProperty_GetBit

// @f4 0x140187510  shared/tempeffects/BSTempEffect.h:154
namespace ns_BSTempEffect_GetCell {
class TESObjectCELL;
struct BSTempEffect {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TESObjectCELL* pCell;
    TESObjectCELL* GetCell();
};

TESObjectCELL* BSTempEffect::GetCell() {
    return pCell;
}
}   // namespace ns_BSTempEffect_GetCell

// @f4 0x140187520  shared/tempeffects/BSTempEffect.h:143
namespace ns_BSTempEffect_GetClearWhenCellIsUnloaded {
class BSTempEffect;

// src: RTTI and CommonLibF4 declaration order, BSTempEffect::GetClearWhenCellIsUnloaded, slot 0x2E.
extern "C" bool BSTempEffect_GetClearWhenCellIsUnloaded(const BSTempEffect*)
{
    return true;
}
}   // namespace ns_BSTempEffect_GetClearWhenCellIsUnloaded

// @f4 0x140187530  gamebryo/corelibs/nimain/NiMatrix3.h:246
namespace ns_NiMatrix3_GetCol {
// src: Havok hkVector4
struct NiPoint3A
{
    __m128 quad;
};

// Reasoned: an array of vectors; copies vector i out.
struct NiMatrix3
{
    void NiMatrix3_GetCol(uint32_t index, NiPoint3A& out) const;

    NiPoint3A items[1];
};

void NiMatrix3::NiMatrix3_GetCol(uint32_t uiCol, NiPoint3A& col) const
{
    col.quad = items[uiCol].quad;
}
}   // namespace ns_NiMatrix3_GetCol

// @f4 0x140187540  shared/tesforms/gameplay/BGSImpactData.h:164
namespace ns_BGSImpactData_GetDecalAngleThreshold {
// src: reasoned name (reads a float member). A small object that keeps a float
// at offset 0x58.
struct BGSImpactData {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk48;
    uint64_t unk50;
    float Data_fAngleThreshold;
    float GetDecalAngleThreshold();
};

// Returns the float at offset 0x58.
float BGSImpactData::GetDecalAngleThreshold()
{
    return Data_fAngleThreshold;
}
}   // namespace ns_BGSImpactData_GetDecalAngleThreshold

// @f4 0x140187550  shared/tesforms/gameplay/BGSImpactData.h:207
namespace ns_BGSImpactData_GetDecalColor {
struct BGSImpactData {
    char m_pad[0xb8];
    int DData_Data_iColor;
    int GetDecalColor();
};

int BGSImpactData::GetDecalColor() { return DData_Data_iColor; }
}   // namespace ns_BGSImpactData_GetDecalColor

// @f4 0x140187560  shared/tesforms/gameplay/DecalData.h:136
namespace ns_DecalData_GetDecalColor {
// Stand-in for the pointed-to type until include/ defines it.
struct DecalData {
    uint8_t unknown0[32];
    int Data_iColor;
    int GetDecalColor();
};

// Reads the value through argument 1.
int DecalData::GetDecalColor() { return Data_iColor; }
}   // namespace ns_DecalData_GetDecalColor

// @f4 0x140187570  shared/tesforms/gameplay/BGSImpactData.h:144
float BGSImpactData_GetDecalMaxWidth(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}

// @f4 0x140187580  shared/tesforms/gameplay/DecalData.h:88
namespace ns_DecalData_GetDecalMaxWidth {
// The object this getter reads: a float at +0x04.
struct DecalData
{
    uint32_t Data_fDecalMinWidth; // 00
    float Data_fDecalMaxWidth;    // 04
    float GetDecalMaxWidth();
};

float DecalData::GetDecalMaxWidth()
{
    return Data_fDecalMaxWidth;
}
}   // namespace ns_DecalData_GetDecalMaxWidth

// @f4 0x140187590  shared/tesforms/gameplay/BGSImpactData.h:140
namespace ns_BGSImpactData_GetDecalMinWidth {
struct BGSImpactData {
    char m_pad_0x0[0x98];
    float DData_Data_fDecalMinWidth;
    float GetDecalMinWidth();
};

float BGSImpactData::GetDecalMinWidth() { return DData_Data_fDecalMinWidth; }
}   // namespace ns_BGSImpactData_GetDecalMinWidth

// @f4 0x1401875a0  shared/tesforms/gameplay/DecalData.h:84
namespace ns_DecalData_GetDecalMinWidth {
struct DecalData {
    float Data_fDecalMinWidth;
    float GetDecalMinWidth();
};

float DecalData::GetDecalMinWidth() {
    return Data_fDecalMinWidth;
}
}   // namespace ns_DecalData_GetDecalMinWidth

// @f4 0x1401875b0  shared/tesforms/gameplay/BGSImpactData.h:192
namespace ns_BGSImpactData_GetDecalParallaxPasses {
// movzx eax, byte ptr [rcx + 0xb4]. // src: reasoned name

unsigned char BGSImpactData_GetDecalParallaxPasses(void* self, void* a2)
{
    return ((fields::BGSImpactData *)self)->DData_Data_cParallaxPasses;
}
}   // namespace ns_BGSImpactData_GetDecalParallaxPasses

// @f4 0x1401875c0  shared/tesforms/gameplay/DecalData.h:132
namespace ns_DecalData_GetDecalParallaxPasses {
struct DecalData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t Data_fParallaxScale;
    uint8_t Data_cParallaxPasses;
    unsigned int GetDecalParallaxPasses();
};

unsigned int DecalData::GetDecalParallaxPasses() {
    return Data_cParallaxPasses;
}
}   // namespace ns_DecalData_GetDecalParallaxPasses

// @f4 0x1401875d0  shared/tesforms/gameplay/BGSImpactData.h:188
namespace ns_BGSImpactData_GetDecalParallaxScale {
struct BGSImpactData {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    long long unkA0, unkA8;
    float DData_Data_fParallaxScale; // 0xB0
    float GetDecalParallaxScale();
};

// src: reasoned â€” reads the float member at +0xB0.
float BGSImpactData::GetDecalParallaxScale()
{
    return DData_Data_fParallaxScale;
}
}   // namespace ns_BGSImpactData_GetDecalParallaxScale

// @f4 0x1401875e0  shared/tesforms/gameplay/DecalData.h:128
// Returns the float stored at offset 0x18 of the object.
float DecalData_GetDecalParallaxScale(float* self)
{
    return self[6];
}

// @f4 0x1401875f0  shared/tesforms/gameplay/BGSImpactData.h:160
namespace ns_BGSImpactData_GetDecalShininess {
struct BGSImpactData {
    char m_pad_0x0[0xac];
    float DData_Data_fShininess;
    float GetDecalShininess();
};

float BGSImpactData::GetDecalShininess() { return DData_Data_fShininess; }
}   // namespace ns_BGSImpactData_GetDecalShininess

// @f4 0x140187600  shared/tesforms/gameplay/DecalData.h:104
namespace ns_DecalData_GetDecalShininess {
// Returns the float stored at offset 0x14 of the object.
float DecalData_GetDecalShininess(float* self)
{
    return self[5];
}
}   // namespace ns_DecalData_GetDecalShininess

// @f4 0x140187610  shared/tesforms/gameplay/BGSImpactData.h:217
namespace ns_BGSImpactData_GetDecalTextureSet {
class BGSTextureSet;
struct BGSImpactData {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    BGSTextureSet* pDecalTextureSet;
    BGSTextureSet* GetDecalTextureSet();
};

BGSTextureSet* BGSImpactData::GetDecalTextureSet() {
    return pDecalTextureSet;
}
}   // namespace ns_BGSImpactData_GetDecalTextureSet

// @f4 0x140187620  shared/tesforms/gameplay/DecalData.h:120
namespace ns_DecalData_GetDoNotSubdivide {
struct DecalData
{
	char pad00[0x1d];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
    bool GetDoNotSubdivide() const;
};

bool DecalData::GetDoNotSubdivide() const
{
	return ucField;
}
}   // namespace ns_DecalData_GetDoNotSubdivide

// @f4 0x140187630  shared/misc/BGSDecalManager.h:472
namespace ns_BGSDecalEmitter_GetFinished {
struct BGSDecalEmitter {
    uint32_t iDecalsToEmit;
    uint8_t bFinished;
    unsigned int GetFinished();
};

unsigned int BGSDecalEmitter::GetFinished() {
    return bFinished;
}
}   // namespace ns_BGSDecalEmitter_GetFinished

// @f4 0x140187640  bsmain/bspointerhandlesmartpointer.h:88
namespace ns_BSPointerHandleSmartPointer_GetHandle {
uint64_t BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint64_t BSPointerHandleSmartPointer_GetHandle(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x28);
        if (!((value2 & 0x3ff) != 0)) {
            const uint32_t value3 = BSUntypedPointerHandle_21_5_hNull;
            *reinterpret_cast<uint32_t*>(arg2) = value3;
            return arg2;
        }
        const uint64_t callResult1 = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(arg2, value1);
        return arg2;
    }
    const uint64_t callResult1 = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(arg2, value1);
    return arg2;
}
}   // namespace ns_BSPointerHandleSmartPointer_GetHandle

// @f4 0x1401876d0  shared/tempeffects/BSTempEffect.h:139
namespace ns_BSTempEffect_GetManagerHandlesSaveLoad {
class BSTempEffect;

// src: RTTI and CommonLibF4 declaration order, BSTempEffect::GetManagerHandlesSaveLoad, slot 0x2D.
extern "C" bool BSTempEffect_GetManagerHandlesSaveLoad(const BSTempEffect*)
{
    return true;
}
}   // namespace ns_BSTempEffect_GetManagerHandlesSaveLoad

// @f4 0x1401876e0  shared/tesforms/gameplay/BGSImpactData.h:180
namespace ns_BGSImpactData_GetMultiplicativeBlending {
struct BGSImpactData
{
	char pad00[0xb5];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
    bool GetMultiplicativeBlending() const;
};

bool BGSImpactData::GetMultiplicativeBlending() const
{
	return ucField;
}
}   // namespace ns_BGSImpactData_GetMultiplicativeBlending

// @f4 0x1401876f0  gamebryo/corelibs/nimain/NiAVObject.inl:97
namespace ns_NiAVObject_GetNoDecals {
// Stand-in for the object whose flags word is examined (src: offset 0x108 field, bit 10).
struct NiAVObject {
    char pad[0x108];
    uint64_t m_uFlags;
    bool GetNoDecals();
};

bool NiAVObject::GetNoDecals() {
    return ((m_uFlags >> 10) & 1) != 0;
}
}   // namespace ns_NiAVObject_GetNoDecals

// @f4 0x140187700  shared/misc/BGSDecalManager.cpp:177
namespace ns_BSTempEffectScreenSpaceDecal_GetOrigin {

struct BSDFDecal {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t spDynamicObject;  // 60
    uint64_t pMultibound;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    Part part;  // A0
};

struct BSTempEffectScreenSpaceDecal {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    BSDFDecal* inner;  // 38

    Part* BSTempEffectScreenSpaceDecal_GetOrigin();
};

Part* BSTempEffectScreenSpaceDecal::BSTempEffectScreenSpaceDecal_GetOrigin()
{
    return &inner->part;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_GetOrigin

// @f4 0x140187710  shared/tempeffects/BSTempEffectParticle.h:78
namespace ns_BSTempEffectParticle_GetParticleObject {
class NiAVObject;
struct BSTempEffectParticle {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCell;
    uint64_t unk20;
    uint64_t unk28;
    NiAVObject* spParticleObject;
    NiAVObject* GetParticleObject();
};

NiAVObject* BSTempEffectParticle::GetParticleObject() {
    return spParticleObject;
}
}   // namespace ns_BSTempEffectParticle_GetParticleObject

// @f4 0x140187720  shared/tesforms/gameplay/BGSImpactData.h:168
// Returns the float stored at offset 0x5c of the object.
float BGSImpactData_GetPlacementRadius(float* self)
{
    return self[23];
}

// @f4 0x140187730  bsmain/BSMultiBoundAABB.h:42
namespace ns_BSMultiBoundAABB_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSMultiBoundAABB_ms_RTTI;

class BSMultiBoundAABB {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundAABB::GetRTTI() const
{
    return &BSMultiBoundAABB_ms_RTTI;
}
}   // namespace ns_BSMultiBoundAABB_GetRTTI

// @f4 0x140187740  bsmain/BSMultiBoundOBB.h:44
namespace ns_BSMultiBoundOBB_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSMultiBoundOBB_ms_RTTI;

class BSMultiBoundOBB {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundOBB::GetRTTI() const
{
    return &BSMultiBoundOBB_ms_RTTI;
}
}   // namespace ns_BSMultiBoundOBB_GetRTTI

// @f4 0x140187750  shared/misc/BGSDecalManager.cpp:127
namespace ns_BSTempEffectScreenSpaceDecal_GetRTTI {
extern void* BSTempEffectScreenSpaceDecal_ms_RTTI;

// Returns the address of the global slot BSTempEffectScreenSpaceDecal_ms_RTTI.
void** BSTempEffectScreenSpaceDecal_GetRTTI()
{
    return &BSTempEffectScreenSpaceDecal_ms_RTTI;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_GetRTTI

// @f4 0x140187760  shared/tesforms/gameplay/BGSImpactData.h:221
namespace ns_BGSImpactData_GetSecondaryDecalTextureSet {
class BGSTextureSet;
struct BGSImpactData {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pDecalTextureSet;
    BGSTextureSet* pDecalTextureSet2;
    BGSTextureSet* GetSecondaryDecalTextureSet();
};

BGSTextureSet* BGSImpactData::GetSecondaryDecalTextureSet() {
    return pDecalTextureSet2;
}
}   // namespace ns_BGSImpactData_GetSecondaryDecalTextureSet

// @f4 0x140187770  shared/misc/BGSDecalManager.cpp:169
namespace ns_BSTempEffectScreenSpaceDecal_GetType {
class BSTempEffect;
enum class TEMP_EFFECT_TYPE : int;

// src: RTTI and CommonLibF4, BSTempEffectScreenSpaceDecal::GetType, slot 0x2F.
extern "C" TEMP_EFFECT_TYPE BSTempEffectScreenSpaceDecal_GetType(const BSTempEffect*)
{
    return static_cast<TEMP_EFFECT_TYPE>(2);  // kDecal
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_GetType

// @f4 0x140187780  shared/misc/BGSDecalManager.cpp:178
namespace ns_BSTempEffectScreenSpaceDecal_GetWidth {
struct BSDFDecal
{
    uint8_t unk00[0xB0];
    float fDecalWidth; // 0xB0
};

struct BSTempEffectScreenSpaceDecal
{
    float BSTempEffectScreenSpaceDecal_GetWidth() const;

    uint8_t unk00[0x38];
    BSDFDecal* inner; // 0x38
};

// Returns the inner object's value.
float BSTempEffectScreenSpaceDecal::BSTempEffectScreenSpaceDecal_GetWidth() const
{
    return inner->fDecalWidth;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_GetWidth

// @f4 0x140187790  gamebryo/corelibs/nimain/NiAVObject.inl:370
namespace ns_NiAVObject_GetWorldBound {
    struct NiAVObject { char m_pad[1];
    NiAVObject* GetWorldBound();
};
NiAVObject* NiAVObject::GetWorldBound() { return (NiAVObject*)(this + 0xb0); }
}   // namespace ns_NiAVObject_GetWorldBound

// @f4 0x1401877a0  bshavok/bhkconvert.h:94
namespace ns_HK2NI_m128 {
// A vector scale applied to a four-float value.  src: reasoned name
extern "C" __m128 vHk2BSScaleSC_BGSDecalManager;

extern "C" __m128 HK2NI_m128(const __m128* avBS)
{
    return _mm_mul_ps(*avBS, vHk2BSScaleSC_BGSDecalManager);
}
}   // namespace ns_HK2NI_m128

// @f4 0x1401877b0  bshavok/bhkconvert.h:134
namespace ns_HK2NI_NiPoint3A {
// src: Havok hkVector4 (returned through memory)
struct NiPoint3A
{
    __m128 quad;
};

extern const __m128 vHk2BSScaleSC_BGSDecalManager; // a global scale vector

// Reasoned: a vector scaled by the global scale.
NiPoint3A HK2NI_NiPoint3A(const NiPoint3A& arhkV)
{
    NiPoint3A result;
    result.quad = _mm_mul_ps(arhkV.quad, vHk2BSScaleSC_BGSDecalManager);
    return result;
}
}   // namespace ns_HK2NI_NiPoint3A

// @f4 0x1401877d0  bshavok/bhkconvert.h:147
namespace ns_HK2NINS_NiPoint3A {
// Four floats held as one 16-byte vector.
struct hkVector4f
{
	__m128 m_value;  // 00

	hkVector4f* HK2NINS_NiPoint3A(const hkVector4f& a_other);
};

// Copies the other vector and returns this.
hkVector4f* hkVector4f::HK2NINS_NiPoint3A(const hkVector4f& arhkV)
{
	m_value = arhkV.m_value;
	return this;
}
}   // namespace ns_HK2NINS_NiPoint3A

// @f4 0x1401877e0  shared/tempeffects/BSTempEffect.h:193
// Does nothing (an empty override or callback).
void BSTempEffect_HandleDeferredDeleteImpl()
{
}

// @f4 0x1401877f0  shared/tesforms/gameplay/BGSImpactData.h:172
// BGSImpactData_HasParallaxShadows: returns bit 0 of the flag byte at +0xB5.

struct FlaggedRecord
{
    bool BGSImpactData_HasParallaxShadows() const;

    unsigned char pad00[0xb5];
    bool flag0 : 1;
};

bool FlaggedRecord::BGSImpactData_HasParallaxShadows() const
{
    return flag0;
}

// @f4 0x140187800  shared/tesforms/gameplay/DecalData.h:108
namespace ns_DecalData_HasParallaxShadows {
struct DecalData {
    void* f000; void* f008; void* f010; int f018; char f01c;
    unsigned char Data_cFlags;
    bool HasParallaxShadows();
};

// src: reasoned - low bit of the byte at 0x1d
bool DecalData::HasParallaxShadows()
{
    if (Data_cFlags & 1)
        return true;
    return false;
}
}   // namespace ns_DecalData_HasParallaxShadows

// @f4 0x140187810  shared/tempeffects/BSTempEffect.h:129
namespace ns_BSTempEffect_Initialize {
struct BSTempEffect {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCell;
    uint32_t fAge;
    uint8_t bInitialized;
};

void BSTempEffect_Initialize(BSTempEffect* self) {
    self->bInitialized = 1;
}
}   // namespace ns_BSTempEffect_Initialize

// @f4 0x140187820  shared/tempeffects/BSTempEffect.h:121
int BSTempEffect_IsBhkBlendCollisionObject()
{
    return 0;
}

// @f4 0x140187830  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsBhkLimitedHingeConstraint {
// src: RTTI - virtual function slot 24 of BSTempEffectScreenSpaceDecal; returns zero.
int BSTempEffect_IsBhkLimitedHingeConstraint()
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsBhkLimitedHingeConstraint

// @f4 0x140187840  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsBhkNiCollisionObject {
// Screen-space decal temporary effect (src: RTTI). Only the virtual this
// function needs is declared here.
class BSTempEffect
{
public:
	virtual int BSTempEffect_IsBhkNiCollisionObject();
};

// Stub override: returns zero.
int BSTempEffect::BSTempEffect_IsBhkNiCollisionObject()
{
	return 0;
}
}   // namespace ns_BSTempEffect_IsBhkNiCollisionObject

// @f4 0x140187850  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsBhkRigidBody {
// A temporary screen-space decal effect.  src: RTTI (class key)
class BSTempEffectScreenSpaceDecal {
public:
    // Virtual slot 23, not yet modelled with the rest of the vtable.  src: RTTI (vtable)
    virtual int BSTempEffect_IsBhkRigidBody();
};

int BSTempEffectScreenSpaceDecal::BSTempEffect_IsBhkRigidBody() {
    return 0;
}
}   // namespace ns_BSTempEffect_IsBhkRigidBody

// @f4 0x140187860  shared/tempeffects/BSTempEffect.h:121
// Reports that the feature is unavailable.
int BSTempEffect_IsDynamicTriShape()
{
    return 0;
}

// @f4 0x140187870  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsExactKindOf_BGSDecalManager {
struct TypeInfo; struct BSTempEffect { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType(); bool BSTempEffect_IsExactKindOf_BGSDecalManager(const TypeInfo* type); };
bool BSTempEffect::BSTempEffect_IsExactKindOf_BGSDecalManager(const TypeInfo* pkRTTI) { return GetType()==pkRTTI; }
}   // namespace ns_BSTempEffect_IsExactKindOf_BGSDecalManager

// @f4 0x140187890  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsExactKindOf_BGSDecalManager_2 {
struct TypeInfo; struct BSTempEffect { virtual void slot0(); virtual void slot1(); virtual const TypeInfo* GetType() const; };
bool BSTempEffect_IsExactKindOf_BGSDecalManager_2(const TypeInfo* pkRTTI,const BSTempEffect* pkObject) { if(!pkObject) return false; return pkObject->GetType()==pkRTTI; }
}   // namespace ns_BSTempEffect_IsExactKindOf_BGSDecalManager_2

// @f4 0x1401878c0  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsFadeNode {
class BSTempEffect;

int BSTempEffect_IsFadeNode(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsFadeNode

// @f4 0x1401878d0  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsGeometry {
class BSTempEffect;

int BSTempEffect_IsGeometry(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsGeometry

// @f4 0x1401878e0  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsLight {
class BSTempEffect;

int BSTempEffect_IsLight(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsLight

// @f4 0x1401878f0  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsLinesGeom {
class BSTempEffect;

int BSTempEffect_IsLinesGeom(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsLinesGeom

// @f4 0x140187900  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsMultiBoundNode {
class BSTempEffect;

int BSTempEffect_IsMultiBoundNode(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsMultiBoundNode

// @f4 0x140187910  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsNiGeometry {
class BSTempEffect;

int BSTempEffect_IsNiGeometry(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsNiGeometry

// @f4 0x140187920  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsNiTriBasedGeom {
class BSTempEffect;

int BSTempEffect_IsNiTriBasedGeom(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsNiTriBasedGeom

// @f4 0x140187930  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsNiTriShape {
class BSTempEffect;

int BSTempEffect_IsNiTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsNiTriShape

// @f4 0x140187940  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsNode_BGSDecalManager {
class BSTempEffect;

int BSTempEffect_IsNode_BGSDecalManager(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsNode_BGSDecalManager

// @f4 0x140187950  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsNode_BGSDecalManager_2 {
class BSTempEffect;

int BSTempEffect_IsNode_BGSDecalManager_2(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsNode_BGSDecalManager_2

// @f4 0x140187960  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsParticleSystem {
class BSTempEffect;

int BSTempEffect_IsParticleSystem(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsParticleSystem

// @f4 0x140187970  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsParticlesGeom {
class BSTempEffect;

int BSTempEffect_IsParticlesGeom(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsParticlesGeom

// @f4 0x140187980  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsSegmentedTriShape {
class BSTempEffect;

int BSTempEffect_IsSegmentedTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsSegmentedTriShape

// @f4 0x140187990  shared/misc/BGSDecalNode.h:59
// movzx eax, byte ptr [rcx + 0x170]. // src: reasoned name

unsigned char BGSDecalNode_IsSkinnedDecalNode(void* self, void* a2)
{
    return *(unsigned char *)&((fields::BGSDecalNode *)self)->bSkinnedNode;
}

// @f4 0x1401879a0  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsSubIndexTriShape {
class BSTempEffect;

int BSTempEffect_IsSubIndexTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsSubIndexTriShape

// @f4 0x1401879b0  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsSwitchNode {
class BSTempEffect;

int BSTempEffect_IsSwitchNode(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsSwitchNode

// @f4 0x1401879c0  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsTriShape {
class BSTempEffect;

int BSTempEffect_IsTriShape(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsTriShape

// @f4 0x1401879d0  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsTriStrips {
class BSTempEffect;

int BSTempEffect_IsTriStrips(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsTriStrips

// @f4 0x1401879e0  shared/misc/BGSDecalManager.cpp:174
namespace ns_BSTempEffectScreenSpaceDecal_IsValidDecal {
// BSTempEffectScreenSpaceDecal_IsValidDecal: whether the pointer at +0x38 is set.
// src: reasoned (name unknown)
struct BSTempEffectScreenSpaceDecal {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    void*    value;  // 38

    bool BSTempEffectScreenSpaceDecal_IsValidDecal();
};

bool BSTempEffectScreenSpaceDecal::BSTempEffectScreenSpaceDecal_IsValidDecal()
{
    return value != 0;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_IsValidDecal

// @f4 0x1401879f0  shared/tempeffects/BSTempEffect.h:121
namespace ns_BSTempEffect_IsbhkNPCollisionObject {
class BSTempEffect;

int BSTempEffect_IsbhkNPCollisionObject(const BSTempEffect*)
{
    return 0;
}
}   // namespace ns_BSTempEffect_IsbhkNPCollisionObject

// @f4 0x140187f70  gamebryo/corelibs/nimain/NiMatrix3.inl:529
namespace ns_NiMatrix3_MakeZRotation {
struct NiPoint4 {
    DirectX::XMVECTOR value;
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
    void MakeZRotation(float fAngle);
};
static_assert(sizeof(NiMatrix3) == 48, "NiMatrix3 layout");

extern const __m128 DirectX_g_XMIdentityR2; // Unit Z
extern const __m128 DirectX_g_XMNegateX; // Negate X

// src: PC_PDB_2019 0x140187f70
void NiMatrix3::MakeZRotation(float fAngle)
{
    float sine, cosine;
    DirectX::XMScalarSinCos(&sine, &cosine, -fAngle);
    const __m128 x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    const __m128 y = _mm_mul_ps(_mm_shuffle_ps(x, x, _MM_SHUFFLE(3, 2, 0, 1)), DirectX_g_XMNegateX);
    const NiMatrix3 result = { x, y, DirectX_g_XMIdentityR2 };
    *this = result;
}
}   // namespace ns_NiMatrix3_MakeZRotation

// @f4 0x140187fe0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_MoveItems {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSDecalEmitterPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSDecalEmitter*));
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_MoveItems

// @f4 0x140188010  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBGSDecalNode;  // NiPointer<BGSDecalNode>

// BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
struct NiPointerBGSDecalNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBGSDecalNodeArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<BGSDecalNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x140188040  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBSTempEffect;  // NiPointer<BSTempEffect>

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct NiPointerBSTempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSTempEffectArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<BSTempEffect>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_MoveItems

// @f4 0x140188070  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDecalManager {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSDecalManager

// @f4 0x140188120  bssystem/BSTMessageQueue.h:298
namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Pop {
extern "C" bool BSTCommonStaticMessageQueue_TryPop_BGSDecalManager(void* self, void* message);
// src: PC_PDB_2019 0x140188120
bool BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Pop(void* self, void* aMessage) { return BSTCommonStaticMessageQueue_TryPop_BGSDecalManager(self, aMessage); }
}   // namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Pop

// @f4 0x140188130  bscore/bstlocklessqueue.h:354
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BGSDecalManager {
struct Object;

struct Object
{
    uint8_t pad0[0xc00];
    unsigned char m8; // +0x8
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_BGSDecalManager(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager(&apArg1->m8);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BGSDecalManager

// @f4 0x140188140  bssystem/BSTMessageQueue.h:270
namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Push {
class PendingSkinnedDecalQueue;
extern void BSTCommonStaticMessageQueue_TryPush_BGSDecalManager(PendingSkinnedDecalQueue* queue);

void BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Push(PendingSkinnedDecalQueue* queue)
{
    BSTCommonStaticMessageQueue_TryPush_BGSDecalManager(queue);
}
}   // namespace ns_BSTCommonStaticMessageQueue_BGSDecalManager_PendingSkinnedDecal_128_Push

// @f4 0x140188150  bscore/BSTArray.inl:367
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_QAllocSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_QAllocSize(Owner* p) { return p->value; }
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_QAllocSize

// @f4 0x140188160  bsresource/bsresourceentry.h:151
namespace ns_BSResource_Entry_QData_NiPointer {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSResource_Entry_QData_NiPointer(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_BSResource_Entry_QData_NiPointer

// @f4 0x140188170  shared/misc/BGSDecalNode.h:80
namespace ns_BGSDecalNode_QDecalA {
    struct BGSDecalNode { char m_pad[1];
    BGSDecalNode* QDecalA();
};
BGSDecalNode* BGSDecalNode::QDecalA() { return (BGSDecalNode*)(this + 0x140); }
}   // namespace ns_BGSDecalNode_QDecalA

// @f4 0x140188180  bsshader/ShadowSceneNode.h:90
namespace ns_BSDeferredDecal_BSDFDecal_QDecalDepth {
struct BSDFDecal {
    char m_pad_0x0[0xb8];
    float fDecalDepth;
    float QDecalDepth();
};

float BSDFDecal::QDecalDepth() { return fDecalDepth; }
}   // namespace ns_BSDeferredDecal_BSDFDecal_QDecalDepth

// @f4 0x140188190  shared/tesforms/gameplay/BGSImpactData.h:212
namespace ns_BGSImpactData_QDecalDoNotSubdivide {
struct BGSImpactData
{
	char pad00[0xb5];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
    bool QDecalDoNotSubdivide() const;
};

bool BGSImpactData::QDecalDoNotSubdivide() const
{
	return ucField;
}
}   // namespace ns_BGSImpactData_QDecalDoNotSubdivide

// @f4 0x1401881a0  bsshader/ShadowSceneNode.h:89
namespace ns_BSDeferredDecal_BSDFDecal_QDecalHeight {
struct BSDFDecal {
    char m_pad_0x0[0xb4];
    float fDecalHeight;
    float QDecalHeight();
};

float BSDFDecal::QDecalHeight() { return fDecalHeight; }
}   // namespace ns_BSDeferredDecal_BSDFDecal_QDecalHeight

// @f4 0x1401881b0  shared/tempeffects/BSTempEffectGeometryDecal.h:139
namespace ns_BSTempEffectGeometryDecal_QDecalParent {
class NiNode;
struct BSTempEffectGeometryDecal {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pCell;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pCSData;
    uint64_t hBaseTexture;
    uint64_t spDecalGeometry;
    uint64_t spGeometry;
    uint64_t pOldIndex;
    uint64_t spParent;
    NiNode* spDecalParent;
    NiNode* QDecalParent();
};

NiNode* BSTempEffectGeometryDecal::QDecalParent() {
    return spDecalParent;
}
}   // namespace ns_BSTempEffectGeometryDecal_QDecalParent

// @f4 0x1401881c0  bsshader/ShadowSceneNode.h:88
namespace ns_BSDeferredDecal_BSDFDecal_QDecalWidth {
struct BSDFDecal {
    char m_pad_0x0[0xb0];
    float fDecalWidth;
    float QDecalWidth();
};

float BSDFDecal::QDecalWidth() { return fDecalWidth; }
}   // namespace ns_BSDeferredDecal_BSDFDecal_QDecalWidth

// @f4 0x1401881d0  shared/misc/BGSDecalManager.cpp:175
namespace ns_BSTempEffectScreenSpaceDecal_QDynamic {
struct BSTempEffectScreenSpaceDecal
{
    uint8_t unk00[0x38];
    void* unk38;
};

struct SubStruct
{
    uint8_t unk00[0xc4];
    uint16_t unk1c4;
};

extern "C" uint8_t BSTempEffectScreenSpaceDecal_QDynamic(BSTempEffectScreenSpaceDecal* self)
{
    if (self->unk38 != nullptr)
    {
        if (static_cast<SubStruct*>(self->unk38)->unk1c4 > 0)
        {
            return 1;
        }
    }

    return 0;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_QDynamic

// @f4 0x1401881f0  shared/misc/BGSDecalManager.cpp:182
void *BSTempEffectScreenSpaceDecal_QDynamicObject(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x38);
  return *reinterpret_cast<void *const *>(static_cast<char *>(nested) + 0x60);
}

// @f4 0x140188200  shared/tempeffects/BSTempEffect.h:157
namespace ns_BSTempEffect_QEffectID {
// Stand-in for the pointed-to type until include/ defines it.
struct BSTempEffect {
    uint8_t unknown0[40];
    int uiEffectID;
    int QEffectID();
};

// Reads the value through argument 1.
int BSTempEffect::QEffectID() { return uiEffectID; }
}   // namespace ns_BSTempEffect_QEffectID

// @f4 0x140188210  bsresource/BSResourceID.h:69
namespace ns_BSResource_FileID_QExt {
// Stand-in for the pointed-to type until include/ defines it.
struct FileID {
    uint8_t unknown0[4];
    int uiExt;
    int QExt();
};

// Reads the value through argument 1.
int FileID::QExt() { return uiExt; }
}   // namespace ns_BSResource_FileID_QExt

// @f4 0x140188220  bsshader/BSShaderProperty.h:403
namespace ns_BSShaderProperty_QFadeNode {
class BSFadeNode;
struct BSShaderProperty {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList;
    uint64_t kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    const BSFadeNode* QFadeNode();
};

const BSFadeNode* BSShaderProperty::QFadeNode() {
    return pFadeNode;
}
}   // namespace ns_BSShaderProperty_QFadeNode

// @f4 0x140188230  bscore/bstsingleton.h:98
namespace ns_BSTSingletonSDMBase_QInitialized_BGSDecalManager {
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

bool BSTSingletonSDMBase_QInitialized_BGSDecalManager()
{
    return BSTSingletonSDMBase_pinstanceS_BGSDecalManager != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_BGSDecalManager

// @f4 0x140188240  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

void* BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
}
}   // namespace ns_BSTSingletonSDM_BGSDecalManager_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x140188250  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_BGSDecalManager {
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

void* BSTSingletonSDMBase_QInstance_BGSDecalManager()
{
    return BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BGSDecalManager

// @f4 0x140188260  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSDecalManager {
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_BGSDecalManager[];

void* BSTSingletonSDMBase_QInstancePtr_BGSDecalManager()
{
    return BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSDecalManager

// @f4 0x140188270  gamebryo/corelibs/nimain/NiTexture.h:144
namespace ns_NiTexture_QIsSRGB {
struct NiTexture
{
	char pad00[0x42];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
    bool QIsSRGB() const;
};

bool NiTexture::QIsSRGB() const
{
	return ucField;
}
}   // namespace ns_NiTexture_QIsSRGB

// @f4 0x140188280  bsmain/BSMultiBoundAABB.h:89
namespace ns_BSMultiBoundAABB_QMultiBoundRadius {
struct BSMultiBoundAABB {
    uint8_t unknown000[0x30];
    __m128 unknown030;
};

extern __m128 DirectX_g_XMInfinity;

__m128 BSMultiBoundAABB_QMultiBoundRadius(const BSMultiBoundAABB* object)
{
    __m128 source = object->unknown030;
    __m128 squared = _mm_mul_ps(source, source);
    __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x66);
    squared = _mm_add_ss(squared, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
    squared = _mm_add_ss(squared, shuffled);
    __m128 limit = DirectX_g_XMInfinity;
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0x00));
    __m128 difference = _mm_cmpneq_ps(limit, length);
    return _mm_and_ps(difference, length);
}
}   // namespace ns_BSMultiBoundAABB_QMultiBoundRadius

// @f4 0x1401882b0  shared/tesforms/gameplay/DecalData.h:124
namespace ns_DecalData_QMultiplicativeBlending {
// Stand-in for the object this reads; the flags byte is split into named bit fields.
struct DecalData {
    uint8_t field_0[0x1d];
    uint8_t lowNibble : 4;
    uint8_t flagBit4 : 1;
    uint8_t highBits : 3;
    uint8_t QMultiplicativeBlending();
};

// Returns bit 4 of the flags byte.
uint8_t DecalData::QMultiplicativeBlending() {
    return flagBit4;
}
}   // namespace ns_DecalData_QMultiplicativeBlending

// @f4 0x1401882c0  bsshader/ShadowSceneNode.h:87
namespace ns_BSDeferredDecal_BSDFDecal_QOrigin {
    struct BSDFDecal { char m_pad[1];
    BSDFDecal* QOrigin();
};
BSDFDecal* BSDFDecal::QOrigin() { return (BSDFDecal*)(this + 0xa0); }
}   // namespace ns_BSDeferredDecal_BSDFDecal_QOrigin

// @f4 0x1401882d0  shared/misc/BGSDecalManager.h:474
namespace ns_BGSDecalEmitter_QParticleData {
class BSTempEffectParticle;
struct BGSDecalEmitter {
    uint64_t unk00;
    uint64_t pDecalImpactData;
    BSTempEffectParticle* spParticleData;
    const BSTempEffectParticle* QParticleData();
};

const BSTempEffectParticle* BGSDecalEmitter::QParticleData() {
    return spParticleData;
}
}   // namespace ns_BGSDecalEmitter_QParticleData

// @f4 0x1401882e0  bsshader/ShadowSceneNode.h:91
namespace ns_BSDeferredDecal_BSDFDecal_QProjection {
struct BSDFDecal {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t spDynamicObject;
    uint64_t pMultibound;
    uint8_t unk70;
    void* QProjection();
};

void* BSDFDecal::QProjection() {
    return &unk70;
}
}   // namespace ns_BSDeferredDecal_BSDFDecal_QProjection

// @f4 0x1401882f0  gamebryo/corelibs/nimain/BSGeometry.h:114
namespace ns_BSGeometry_QSkinInstance {
struct BSGeometry {
    char m_pad_0x0[0x140];
    void* spSkinInstance;
    void* QSkinInstance();
};

void* BSGeometry::QSkinInstance() { return spSkinInstance; }
}   // namespace ns_BSGeometry_QSkinInstance

// @f4 0x140188300  shared/misc/GlobalFunc.h:528
namespace ns_FixedStrings_QSkinnedDecalNode {
// src: reasoned name

extern unsigned char FixedStrings_strSkinnedDecalNode[];

void* FixedStrings_QSkinnedDecalNode()
{
    return FixedStrings_strSkinnedDecalNode;
}
}   // namespace ns_FixedStrings_QSkinnedDecalNode

// @f4 0x140188310  bsshader/shaders/BSLightingShaderProperty.h:632
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAtE2(const uint16_t* fields) {
    return fields[113];
}

// @f4 0x140188320  shared/misc/BGSDecalManager.cpp:180
namespace ns_BSTempEffectScreenSpaceDecal_QStencilRef {
struct BSTempEffectScreenSpaceDecal;
struct BSDFDecal;

struct BSTempEffectScreenSpaceDecal
{
	char pad00[0x38];
	BSDFDecal* p38;
    unsigned int QStencilRef();
};

struct BSDFDecal
{
	char pad00[0xc4];
	unsigned short uiStencilRef;
};

unsigned int BSTempEffectScreenSpaceDecal::QStencilRef()
{

	return p38->uiStencilRef;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_QStencilRef

// @f4 0x140188330  gamebryo/corelibs/nimain/BSGeometrySegmentData.h:253
namespace ns_BSGeometrySegmentData_QTotalNumPrimitives {
// Stand-in for the pointed-to type until include/ defines it.
struct BSGeometrySegmentData {
    uint8_t unknown0[52];
    int uiTotalNumPrimitives;
    int QTotalNumPrimitives();
};

// Reads the value through argument 1.
int BSGeometrySegmentData::QTotalNumPrimitives() { return uiTotalNumPrimitives; }
}   // namespace ns_BSGeometrySegmentData_QTotalNumPrimitives

// @f4 0x140188340  gamebryo/corelibs/nimain/BSTriShape.h:41
namespace ns_BSTriShape_QTriangleCount {
struct BSTriShape {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    unsigned int TriangleCount;
    unsigned int QTriangleCount();
};

unsigned int BSTriShape::QTriangleCount()
{
    return TriangleCount;
}
}   // namespace ns_BSTriShape_QTriangleCount

// @f4 0x140188350  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BGSDecalNode_Release {
extern "C" long _InterlockedDecrement(long* addend);

class BGSDecalNode
{
public:
    virtual void unknown000();
    virtual void unknown008();
    long m_uiRefCount;
};

void NiPointer_BGSDecalNode_Release(void* context, BGSDecalNode* apObject)
{
    if (apObject != NULL)
    {
        if (_InterlockedDecrement(&apObject->m_uiRefCount) == 0)
            apObject->unknown008();
    }
}
}   // namespace ns_NiPointer_BGSDecalNode_Release

// @f4 0x140188370  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BSDeferredDecal_BSDFDecal_Release {
// NiPointer_BSDeferredDecal_BSDFDecal_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class BSDFDecal {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSDeferredDecal_BSDFDecal_Release(BSDFDecal* a_object);
};

void Object::NiPointer_BSDeferredDecal_BSDFDecal_Release(BSDFDecal* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->Unk01();
    }
}
}   // namespace ns_NiPointer_BSDeferredDecal_BSDFDecal_Release

// @f4 0x140188390  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BSTempEffect_Release {
// NiPointer_BSTempEffect_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class BSTempEffect {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSTempEffect_Release(BSTempEffect* a_object);
};

void Object::NiPointer_BSTempEffect_Release(BSTempEffect* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->Unk01();
    }
}
}   // namespace ns_NiPointer_BSTempEffect_Release

// @f4 0x1401883b0  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BSTempEffectGeometryDecal_Release {
// NiPointer_BSTempEffectGeometryDecal_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class BSTempEffectGeometryDecal {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSTempEffectGeometryDecal_Release(BSTempEffectGeometryDecal* a_object);
};

void Object::NiPointer_BSTempEffectGeometryDecal_Release(BSTempEffectGeometryDecal* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->Unk01();
    }
}
}   // namespace ns_NiPointer_BSTempEffectGeometryDecal_Release

// @f4 0x1401883d0  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BSTempEffectParticle_Release {
// NiPointer_BSTempEffectParticle_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class BSTempEffectParticle {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSTempEffectParticle_Release(BSTempEffectParticle* a_object);
};

void Object::NiPointer_BSTempEffectParticle_Release(BSTempEffectParticle* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->Unk01();
    }
}
}   // namespace ns_NiPointer_BSTempEffectParticle_Release

// @f4 0x1401883f0  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BSTriShape_Release {
// NiPointer_BSTriShape_Release: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class BSTriShape {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object {
    uint64_t unk00;  // 00

    void NiPointer_BSTriShape_Release(BSTriShape* a_object);
};

void Object::NiPointer_BSTriShape_Release(BSTriShape* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->refCount) == 0) {
        apObject->Unk01();
    }
}
}   // namespace ns_NiPointer_BSTriShape_Release

// @f4 0x140188410  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Remove {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* data;             // +0x00
    uint32_t unk08;         // Q4 debt
    uint32_t unk0c;         // Q4 debt
    BSTArrayBase f10;       // +0x10 (size at +0x10)

    void BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Remove(uint32_t p2, uint32_t p3);
};

void Cls::BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == f10.size) {
        if (data != 0) {
            f10.size = 0;
        }
    } else {
        f10.MoveItems(data, aiIndex, aiIndex + aiHowMany, f10.size - aiIndex - aiHowMany, 8);
        f10.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_Remove

// @f4 0x140188470  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Remove {

// src: RTTI (class key)
class BGSDecalNode : public NiRefObject {
};


// BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
struct NiPointerBGSDecalNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140188470
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBGSDecalNodeArray::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        if (data) {
            NiPointer<BGSDecalNode>* items = (NiPointer<BGSDecalNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BGSDecalNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BGSDecalNode>* items = (NiPointer<BGSDecalNode>*)data + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; i++) {
            items[i].~NiPointer<BGSDecalNode>();
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(NiPointer<BGSDecalNode>));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_Remove

// @f4 0x140188550  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Remove {

// src: RTTI (class key)
class BSTempEffect : public NiRefObject {
};


// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct NiPointerBSTempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140188550
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSTempEffectArray::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        if (data) {
            NiPointer<BSTempEffect>* items = (NiPointer<BSTempEffect>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSTempEffect>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSTempEffect>* items = (NiPointer<BSTempEffect>*)data + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; i++) {
            items[i].~NiPointer<BSTempEffect>();
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(NiPointer<BSTempEffect>));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Remove

// @f4 0x140188630  shared/misc/BGSDecalManager.h:364
namespace ns_BGSDecalManager_RemoveAllDecals {
// A reference-counted entry in the teardown list.  src: reasoned name
struct RefObject {
    void** m_vptr;          // 0x00
    volatile long m_iRefs;  // 0x08
};

// The host whose entry list is torn down: the pointer block at +0x21b8 and the
// entry count at +0x21c8.  src: reasoned name
struct Host {
    uint8_t m_pad00[0x21b8];  // 0x0000
    RefObject** m_ppEntries;  // 0x21b8
    uint8_t m_pad20[0x08];    // 0x21c0
    uint32_t m_uiCount;       // 0x21c8
};

// Releases every entry and clears the list.  src: reasoned name
void Host_ClearEntries(Host* self)
{
    RefObject** entries = self->m_ppEntries;
    if (!entries)
        return;

    uint32_t count = self->m_uiCount;
    if (count) {
        size_t remaining = count;
        do {
            RefObject* entry = *entries;
            if (entry) {
                long refs = _InterlockedDecrement(&entry->m_iRefs);
                if (refs == 0)
                    ((void (*)(RefObject*))entry->m_vptr[1])(entry);
            }
            ++entries;
        } while (--remaining);
    }
    self->m_uiCount = 0;
}
}   // namespace ns_BGSDecalManager_RemoveAllDecals

// @f4 0x1401886a0  shared/misc/BGSDecalManager.h:365
namespace ns_BGSDecalManager_RemoveAllPermanentDecals {
struct BGSDecalManager;
struct Object2;
struct Object3;
struct NiRefObject;

struct BGSDecalManager
{
    uint8_t pad0[0x21d8];
    unsigned char m21d8; // +0x21d8
    void RemoveAllPermanentDecals();
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1();
    int m_uiRefCount; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object2*);

void BGSDecalManager::RemoveAllPermanentDecals()
{
    Object2* sub = (Object2*)&m21d8;
    Object3* value10 = (Object3*)sub->m0;
    if (sub->m0 != 0)
    {
        Object3* value8 = (Object3*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value10 = value8;
    }
}
}   // namespace ns_BGSDecalManager_RemoveAllPermanentDecals

// @f4 0x140188710  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1401887b0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveAt {
class BGSDecalNode;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1401887b0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<BGSDecalNode> > BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BGSDecalNode> >);
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140188820  bscore/BSTArray.inl:1076
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveAt {
class BSTempEffect;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140188820
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<BSTempEffect> > BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BSTempEffect> >);
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140188890  bscore/BSTArray.inl:1121
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140188920  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_uint {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSDecalEmitterPtrArray::BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BGSDecalEmitter*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x140188980  bscore/BSTArray.inl:1121
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr {
    ~SmartPtr()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr* ptr;
};

struct SmartPtrArray {
    Iterator EraseUnordered(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr* Data() { return static_cast<SmartPtr*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::EraseUnordered(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140188a40  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveFast_uint {
extern "C" long _InterlockedDecrement(long volatile* value);


template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BGSDecalNode : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140188a40
void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<BGSDecalNode> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x140188ae0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr {
    ~SmartPtr()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr* ptr;
};

struct SmartPtrArray {
    Iterator BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr* Data() { return static_cast<SmartPtr*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140188ba0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast_uint {
extern "C" long _InterlockedDecrement(long volatile* value);


template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BSTempEffect : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140188ba0
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<BSTempEffect> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x140188c40  shared/misc/BGSDecalManager.cpp:191
namespace ns_BSTempEffectScreenSpaceDecal_SaveGame {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *self, class TESForm const *apForm, unsigned int aiUnusuedMetaDataArg);
extern unsigned int NiTexture_QLoadLevel();
extern bool BSGraphics_Renderer_IsTextureCubeMap(void *self, class NiTexture *apTexture);
extern void BGSSaveGameBuffer_SaveData_NiMatrix3(BGSSaveGameBuffer *self, class NiMatrix3 const *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveData_NiPoint3A(BGSSaveGameBuffer *self, class NiPoint3A const *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
extern void BSSaveGameAVObject(class BGSSaveGameBuffer *apSaveGameBuffer, class NiAVObject const *apObject, bool aIgnoreDecal, bool aIgnoreSkinnedDecal, unsigned int aiUnusuedMetaDataArg);
extern char BSGraphics_gRenderer[];

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize, unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BSTempEffect {
public:
  virtual ~BSTempEffect();
  char pad08[0x10];
  class TESForm *form;
};
extern void BSTempEffect_SaveGame(BSTempEffect *self, BGSSaveGameBuffer *apSaveGameBuffer);

class NiTexture {
public:
  char pad[0x42];
  unsigned char flags;
};

struct DecalTexture {
  unsigned width, height, depth;
  char pad0c[0x14];
  NiTexture *texture;
};

struct DecalInfo {
  char pad00[0x10];
  DecalTexture *textures[10];
  class NiAVObject *object;
  char pad68[8];
  char matrix[0x30];
  char point[0x10];
  float f0, f1, f2;
  float fbc, fc0;
  unsigned short wc4;
  unsigned char bc6, bc7, bc8, bc9, bca, bcb, bcc;
};

class TESForm {
public:
  char pad[0x44];
  unsigned char formType;
};

namespace {
class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
  char pad20[0x10];
  bool flag;
  char pad31[7];
  DecalInfo *info;
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
};
}

// src: PC_PDB_2019 0x140188c40
void BSTempEffectScreenSpaceDecal::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
  BSTempEffect_SaveGame(this, apSaveGameBuffer);
  BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, form, 0);
  apSaveGameBuffer->SaveData(&flag, 1);
  for (unsigned i = 0; i < 10; ++i) {
    bool isValidDecal = info->textures[i] && info->textures[i]->texture;
    apSaveGameBuffer->SaveData(&isValidDecal, 1);
    if (isValidDecal) {
      DecalTexture *decal = info->textures[i];
      unsigned w0 = decal->width, h0 = decal->height, d0 = decal->depth;
      unsigned dir = d0, file = w0, ext = h0;
      apSaveGameBuffer->SaveData(&dir, 4);
      apSaveGameBuffer->SaveData(&file, 4);
      apSaveGameBuffer->SaveData(&ext, 4);
      NiTexture *validTexture = info->textures[i]->texture;
      unsigned loadLevel = NiTexture_QLoadLevel();
      apSaveGameBuffer->SaveData(&loadLevel, 4);
      bool isSRGB = (validTexture->flags >> 1) & 1;
      apSaveGameBuffer->SaveData(&isSRGB, 1);
      bool isCubeMap = BSGraphics_Renderer_IsTextureCubeMap(BSGraphics_gRenderer, validTexture);
      apSaveGameBuffer->SaveData(&isCubeMap, 1);
    }
  }
  bool isValidInfo = info && form && form->formType == 8;
  apSaveGameBuffer->SaveData(&isValidInfo, 1);
  if (isValidInfo) {
    BGSSaveGameBuffer_SaveData_NiMatrix3(apSaveGameBuffer, (NiMatrix3 *)info->matrix, 0x30, 0);
    BGSSaveGameBuffer_SaveData_NiPoint3A(apSaveGameBuffer, (NiPoint3A *)info->point, 0x10, 0);
    BSSaveGameAVObject(apSaveGameBuffer, info->object, true, true, 0);
    float width = info->f0;
    float f1 = info->f1;
    float depth = info->f2;
    apSaveGameBuffer->SaveData(&width, 4);
    apSaveGameBuffer->SaveData(&f1, 4);
    apSaveGameBuffer->SaveData(&depth, 4);
    apSaveGameBuffer->SaveData(&info->bc6, 1);
    apSaveGameBuffer->SaveData(&info->wc4, 2);
    apSaveGameBuffer->SaveData(&info->fc0, 4);
    apSaveGameBuffer->SaveData(&info->bc8, 1);
    apSaveGameBuffer->SaveData(&info->bc9, 1);
    apSaveGameBuffer->SaveData(&info->bca, 1);
    apSaveGameBuffer->SaveData(&info->bcb, 1);
    apSaveGameBuffer->SaveData(&info->bcc, 1);
    apSaveGameBuffer->SaveData(&info->fbc, 4);
    apSaveGameBuffer->SaveData(&info->bc7, 1);
  }
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_SaveGame

// @f4 0x140189170  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140189240  shared/tempeffects/BSTempEffect.h:176
// Does nothing (an empty override or callback).
void BSTempEffect_SetInterfaceEffect()
{
}

// @f4 0x140189250  bsshader/shaders/BSLightingShaderProperty.h:638
void BSLightingShaderProperty_SetStencilRef(void* self, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(self) + 0xe2) = value;
}

// @f4 0x140189260  shared/misc/BGSDecalManager.cpp:181
namespace ns_BSTempEffectScreenSpaceDecal_SetStencilRef {
// src: REASONED writes the provided value through the stored pointer.
void SetNestedWordAt38OffsetC4(uint16_t* const* fields, uint16_t aRef) {
    fields[7][98] = aRef;
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_SetStencilRef

// @f4 0x140189270  bscore/bstlocklessqueue.h:215
// Does nothing (an empty override or callback).
void BSTLocklessQueue_PtrMultiProdCons_Sync_BGSDecalManager()
{
}

// @f4 0x140189280  bssystem/BSTMessageQueue.h:279
namespace ns_BSTCommonStaticMessageQueue_TryPop_BGSDecalManager {
// The part of a reference-counted object's vtable this function uses.
// src: reasoned name
struct RefVtable
{
    void* m_pUnused;                    // +0x00
    void (*m_pRelease)(void* aSelf);    // +0x08
};

// One reference-counted object.  src: reasoned name
struct RefObject
{
    RefVtable* m_pVtable;     // +0x00
    volatile long m_refCount; // +0x08
};

// The record that is released again after the call.  src: reasoned name
struct FoundRecord
{
    RefObject* m_pFirst;   // +0x00
    RefObject* m_pSecond;  // +0x08
};

// The owner that holds the game object.  src: reasoned name
struct RealmOwner
{
    char pad0[0x2080];
    char* m_pField2080;  // +0x2080
};

void* BSTLocklessQueue_PtrMultiProdCons_Next_BGSDecalManager(void* aContainer);
void BGSDecalManager_PendingSkinnedDecal_operator_assign(void* aArg, void* aFound);
void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager(void* aContainer, void* aFound);

// Registers the value with the found record and releases the record again.
// src: reasoned name
bool BSTCommonStaticMessageQueue_TryPop_BGSDecalManager(RealmOwner* self, void* aMessage)
{
    FoundRecord* found;
    if (self->m_pField2080 != NULL)
        found = (FoundRecord*)BSTLocklessQueue_PtrMultiProdCons_Next_BGSDecalManager(self->m_pField2080 + 0xc00);
    else
        found = NULL;

    bool ok = found != NULL;
    if (ok)
    {
        BGSDecalManager_PendingSkinnedDecal_operator_assign(aMessage, found);

        long delta = -1;
        RefObject* second = found->m_pSecond;
        if (second)
        {
            long old = _InterlockedExchangeAdd(&second->m_refCount, delta);
            if (--old == 0)
                second->m_pVtable->m_pRelease(second);
        }
        RefObject* first = found->m_pFirst;
        if (first)
        {
            long count = _InterlockedDecrement(&first->m_refCount);
            if (count == 0)
                first->m_pVtable->m_pRelease(first);
        }

        BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager(self->m_pField2080 + 0x1600, found);
    }
    return ok;
}
}   // namespace ns_BSTCommonStaticMessageQueue_TryPop_BGSDecalManager

// @f4 0x140189330  bssystem/BSTMessageQueue.h:253
namespace ns_BSTCommonStaticMessageQueue_TryPush_BGSDecalManager {


class BSTempEffect : public NiRefObject {
};
class BSTriShape : public NiRefObject {
};

namespace BGSDecalManager {
    enum PendingSkinnedDecalState : int;

    // src: PC_PDB_2019
    struct PendingSkinnedDecal {
        NiPointer<BSTempEffect> spTempEffect;
        NiPointer<BSTriShape> spTargetGeom;
        PendingSkinnedDecalState ePendingState;
    };
}

typedef BGSDecalManager::PendingSkinnedDecal PendingSkinnedDecal;

// BSTLocklessQueue::PtrMultiProdCons<PendingSkinnedDecal, 256, 0>::Next / ::Add (bound in the shared symbol map)
PendingSkinnedDecal* BSTLocklessQueue_PtrMultiProdCons_Next_BGSDecalManager(void* queue);
void BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager(void* queue, PendingSkinnedDecal* element);

// BSTLocklessQueue::ObjMultiProdCons<PendingSkinnedDecal, 128, 0>: object pool, a queue of filled objects and a
// queue of free ones.  Reasoned layout.
struct PendingSkinnedDecalPool {
    uint8_t Objects[0xc00];
    uint8_t QueuedA[0x1600 - 0xc00];
    uint8_t FreeA[0x100];
};


// src: PC_PDB_2019
template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool TryPush(const T& aMessage);

    uint8_t pad08[0x80 - 0x08];
    char QueueBuffer[8192];
    PendingSkinnedDecalPool* pLLQueue;
};

// src: PC_PDB_2019 0x140189330
template <>
bool BSTCommonStaticMessageQueue<PendingSkinnedDecal, 128>::TryPush(const PendingSkinnedDecal& aMessage)
{
    PendingSkinnedDecal* slot = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDecalManager(pLLQueue->FreeA);
    bool pushed = slot != nullptr;
    if (pushed) {
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSDecalManager(pLLQueue->QueuedA, new (slot) PendingSkinnedDecal(aMessage));
    }
    return pushed;
}
}   // namespace ns_BSTCommonStaticMessageQueue_TryPush_BGSDecalManager

// @f4 0x140189920  WindowsKits/8.0/include/um/directxmathmatrix.inl:864
#pragma push_macro("NDEBUG")
#pragma push_macro("XMMatrixDeterminant")
namespace ns_DirectX_XMMatrixDeterminant {
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif
#define XMMatrixDeterminant XMMatrixDeterminant_header
#undef XMMatrixDeterminant

// src: PC_PDB_2019 0x140189920
// src: DirectXMath mar2013 DirectXMathMatrix.inl, XMMatrixDeterminant (SSE path; MIT licence, Microsoft Corporation)

using namespace DirectX;

extern const XMVECTORF32 DirectX_XMMatrixDeterminant_Sign;

namespace DirectX
{

XMVECTOR XMMatrixDeterminant(CXMMATRIX M)
{
    XMVECTOR V0 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[2]);
    XMVECTOR V1 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[3]);
    XMVECTOR V2 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[2]);
    XMVECTOR V3 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[3]);
    XMVECTOR V4 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[2]);
    XMVECTOR V5 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[3]);

    XMVECTOR P0 = XMVectorMultiply(V0, V1);
    XMVECTOR P1 = XMVectorMultiply(V2, V3);
    XMVECTOR P2 = XMVectorMultiply(V4, V5);

    V0 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[2]);
    V1 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[3]);
    V2 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[2]);
    V3 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[3]);
    V4 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[2]);
    V5 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[3]);

    P0 = XMVectorNegativeMultiplySubtract(V0, V1, P0);
    P1 = XMVectorNegativeMultiplySubtract(V2, V3, P1);
    P2 = XMVectorNegativeMultiplySubtract(V4, V5, P2);

    V0 = XMVectorSwizzle<XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_W, XM_SWIZZLE_Z>(M.r[1]);
    V1 = XMVectorSwizzle<XM_SWIZZLE_Z, XM_SWIZZLE_Z, XM_SWIZZLE_Y, XM_SWIZZLE_Y>(M.r[1]);
    V2 = XMVectorSwizzle<XM_SWIZZLE_Y, XM_SWIZZLE_X, XM_SWIZZLE_X, XM_SWIZZLE_X>(M.r[1]);

    XMVECTOR S = XMVectorMultiply(M.r[0], DirectX_XMMatrixDeterminant_Sign.v);
    XMVECTOR R = XMVectorMultiply(V0, P0);
    R = XMVectorNegativeMultiplySubtract(V1, P1, R);
    R = XMVectorMultiplyAdd(V2, P2, R);

    return XMVector4Dot(S, R);
}

}
}   // namespace ns_DirectX_XMMatrixDeterminant
#pragma pop_macro("NDEBUG")
#pragma pop_macro("XMMatrixDeterminant")

// @f4 0x140189a20  WindowsKits/8.0/include/um/directxmathmatrix.inl:645
#pragma push_macro("NDEBUG")
#pragma push_macro("XMMatrixInverse")
namespace ns_DirectX_XMMatrixInverse {
#define NDEBUG 1
#define XMMatrixInverse XMMatrixInverse_header
#undef XMMatrixInverse

// src: PC_PDB_2019 0x140189a20
// src: DirectXMath mar2013 DirectXMathMatrix.inl, XMMatrixInverse (SSE path; MIT licence, Microsoft Corporation)

using namespace DirectX;

extern const XMVECTORF32 DirectX_g_XMOne;

namespace DirectX
{

XMMATRIX XMMatrixInverse(XMVECTOR* pDeterminant, CXMMATRIX M)
{
    XMMATRIX MT = XMMatrixTranspose(M);
    XMVECTOR V00 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(1,1,0,0));
    XMVECTOR V10 = XM_PERMUTE_PS(MT.r[3],_MM_SHUFFLE(3,2,3,2));
    XMVECTOR V01 = XM_PERMUTE_PS(MT.r[0],_MM_SHUFFLE(1,1,0,0));
    XMVECTOR V11 = XM_PERMUTE_PS(MT.r[1],_MM_SHUFFLE(3,2,3,2));
    XMVECTOR V02 = _mm_shuffle_ps(MT.r[2], MT.r[0],_MM_SHUFFLE(2,0,2,0));
    XMVECTOR V12 = _mm_shuffle_ps(MT.r[3], MT.r[1],_MM_SHUFFLE(3,1,3,1));

    XMVECTOR D0 = _mm_mul_ps(V00,V10);
    XMVECTOR D1 = _mm_mul_ps(V01,V11);
    XMVECTOR D2 = _mm_mul_ps(V02,V12);

    V00 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(3,2,3,2));
    V10 = XM_PERMUTE_PS(MT.r[3],_MM_SHUFFLE(1,1,0,0));
    V01 = XM_PERMUTE_PS(MT.r[0],_MM_SHUFFLE(3,2,3,2));
    V11 = XM_PERMUTE_PS(MT.r[1],_MM_SHUFFLE(1,1,0,0));
    V02 = _mm_shuffle_ps(MT.r[2],MT.r[0],_MM_SHUFFLE(3,1,3,1));
    V12 = _mm_shuffle_ps(MT.r[3],MT.r[1],_MM_SHUFFLE(2,0,2,0));

    V00 = _mm_mul_ps(V00,V10);
    V01 = _mm_mul_ps(V01,V11);
    V02 = _mm_mul_ps(V02,V12);
    D0 = _mm_sub_ps(D0,V00);
    D1 = _mm_sub_ps(D1,V01);
    D2 = _mm_sub_ps(D2,V02);
    // V11 = D0Y,D0W,D2Y,D2Y
    V11 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(1,1,3,1));
    V00 = XM_PERMUTE_PS(MT.r[1], _MM_SHUFFLE(1,0,2,1));
    V10 = _mm_shuffle_ps(V11,D0,_MM_SHUFFLE(0,3,0,2));
    V01 = XM_PERMUTE_PS(MT.r[0], _MM_SHUFFLE(0,1,0,2));
    V11 = _mm_shuffle_ps(V11,D0,_MM_SHUFFLE(2,1,2,1));
    // V13 = D1Y,D1W,D2W,D2W
    XMVECTOR V13 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(3,3,3,1));
    V02 = XM_PERMUTE_PS(MT.r[3], _MM_SHUFFLE(1,0,2,1));
    V12 = _mm_shuffle_ps(V13,D1,_MM_SHUFFLE(0,3,0,2));
    XMVECTOR V03 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(0,1,0,2));
    V13 = _mm_shuffle_ps(V13,D1,_MM_SHUFFLE(2,1,2,1));

    XMVECTOR C0 = _mm_mul_ps(V00,V10);
    XMVECTOR C2 = _mm_mul_ps(V01,V11);
    XMVECTOR C4 = _mm_mul_ps(V02,V12);
    XMVECTOR C6 = _mm_mul_ps(V03,V13);

    // V11 = D0X,D0Y,D2X,D2X
    V11 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(0,0,1,0));
    V00 = XM_PERMUTE_PS(MT.r[1], _MM_SHUFFLE(2,1,3,2));
    V10 = _mm_shuffle_ps(D0,V11,_MM_SHUFFLE(2,1,0,3));
    V01 = XM_PERMUTE_PS(MT.r[0], _MM_SHUFFLE(1,3,2,3));
    V11 = _mm_shuffle_ps(D0,V11,_MM_SHUFFLE(0,2,1,2));
    // V13 = D1X,D1Y,D2Z,D2Z
    V13 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(2,2,1,0));
    V02 = XM_PERMUTE_PS(MT.r[3], _MM_SHUFFLE(2,1,3,2));
    V12 = _mm_shuffle_ps(D1,V13,_MM_SHUFFLE(2,1,0,3));
    V03 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(1,3,2,3));
    V13 = _mm_shuffle_ps(D1,V13,_MM_SHUFFLE(0,2,1,2));

    V00 = _mm_mul_ps(V00,V10);
    V01 = _mm_mul_ps(V01,V11);
    V02 = _mm_mul_ps(V02,V12);
    V03 = _mm_mul_ps(V03,V13);
    C0 = _mm_sub_ps(C0,V00);
    C2 = _mm_sub_ps(C2,V01);
    C4 = _mm_sub_ps(C4,V02);
    C6 = _mm_sub_ps(C6,V03);

    V00 = XM_PERMUTE_PS(MT.r[1],_MM_SHUFFLE(0,3,0,3));
    // V10 = D0Z,D0Z,D2X,D2Y
    V10 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(1,0,2,2));
    V10 = XM_PERMUTE_PS(V10,_MM_SHUFFLE(0,2,3,0));
    V01 = XM_PERMUTE_PS(MT.r[0],_MM_SHUFFLE(2,0,3,1));
    // V11 = D0X,D0W,D2X,D2Y
    V11 = _mm_shuffle_ps(D0,D2,_MM_SHUFFLE(1,0,3,0));
    V11 = XM_PERMUTE_PS(V11,_MM_SHUFFLE(2,1,0,3));
    V02 = XM_PERMUTE_PS(MT.r[3],_MM_SHUFFLE(0,3,0,3));
    // V12 = D1Z,D1Z,D2Z,D2W
    V12 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(3,2,2,2));
    V12 = XM_PERMUTE_PS(V12,_MM_SHUFFLE(0,2,3,0));
    V03 = XM_PERMUTE_PS(MT.r[2],_MM_SHUFFLE(2,0,3,1));
    // V13 = D1X,D1W,D2Z,D2W
    V13 = _mm_shuffle_ps(D1,D2,_MM_SHUFFLE(3,2,3,0));
    V13 = XM_PERMUTE_PS(V13,_MM_SHUFFLE(2,1,0,3));

    V00 = _mm_mul_ps(V00,V10);
    V01 = _mm_mul_ps(V01,V11);
    V02 = _mm_mul_ps(V02,V12);
    V03 = _mm_mul_ps(V03,V13);
    XMVECTOR C1 = _mm_sub_ps(C0,V00);
    C0 = _mm_add_ps(C0,V00);
    XMVECTOR C3 = _mm_add_ps(C2,V01);
    C2 = _mm_sub_ps(C2,V01);
    XMVECTOR C5 = _mm_sub_ps(C4,V02);
    C4 = _mm_add_ps(C4,V02);
    XMVECTOR C7 = _mm_add_ps(C6,V03);
    C6 = _mm_sub_ps(C6,V03);

    C0 = _mm_shuffle_ps(C0,C1,_MM_SHUFFLE(3,1,2,0));
    C2 = _mm_shuffle_ps(C2,C3,_MM_SHUFFLE(3,1,2,0));
    C4 = _mm_shuffle_ps(C4,C5,_MM_SHUFFLE(3,1,2,0));
    C6 = _mm_shuffle_ps(C6,C7,_MM_SHUFFLE(3,1,2,0));
    C0 = XM_PERMUTE_PS(C0,_MM_SHUFFLE(3,1,2,0));
    C2 = XM_PERMUTE_PS(C2,_MM_SHUFFLE(3,1,2,0));
    C4 = XM_PERMUTE_PS(C4,_MM_SHUFFLE(3,1,2,0));
    C6 = XM_PERMUTE_PS(C6,_MM_SHUFFLE(3,1,2,0));
    // Get the determinate
    XMVECTOR vTemp = XMVector4Dot(C0,MT.r[0]);
    if (pDeterminant != nullptr)
        *pDeterminant = vTemp;
    vTemp = _mm_div_ps(DirectX_g_XMOne,vTemp);
    XMMATRIX mResult;
    mResult.r[0] = _mm_mul_ps(C0,vTemp);
    mResult.r[1] = _mm_mul_ps(C2,vTemp);
    mResult.r[2] = _mm_mul_ps(C4,vTemp);
    mResult.r[3] = _mm_mul_ps(C6,vTemp);
    return mResult;
}

}
}   // namespace ns_DirectX_XMMatrixInverse
#pragma pop_macro("NDEBUG")
#pragma pop_macro("XMMatrixInverse")

// @f4 0x140189d30  WindowsKits/8.0/include/um/directxmathmatrix.inl:228
namespace ns_DirectX_XMMatrixMultiply {
// src: PC_PDB_2019 0x140189d30

namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
};

__forceinline __m128 SplatX(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)); }
__forceinline __m128 SplatY(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)); }
__forceinline __m128 SplatZ(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)); }
__forceinline __m128 SplatW(__m128 v) { return _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 3)); }

__forceinline __m128 MulRow(__m128 vW, const XMMATRIX& M2)
{
    const __m128 vX = SplatX(vW);
    const __m128 vY = SplatY(vW);
    const __m128 vZ = SplatZ(vW);
    vW = SplatW(vW);
    return _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(vX, M2.r[0]), _mm_mul_ps(vZ, M2.r[2])),
        _mm_add_ps(_mm_mul_ps(vW, M2.r[3]), _mm_mul_ps(vY, M2.r[1])));
}

XMMATRIX XMMatrixMultiply(XMMATRIX const& M1, XMMATRIX const& M2)
{
    XMMATRIX mResult;
    mResult.r[0] = MulRow(M1.r[0], M2);
    mResult.r[1] = MulRow(M1.r[1], M2);
    mResult.r[2] = MulRow(M1.r[2], M2);
    mResult.r[3] = MulRow(M1.r[3], M2);
    return mResult;
}
}
}   // namespace ns_DirectX_XMMatrixMultiply

// @f4 0x140189f00  WindowsKits/8.0/include/um/directxmathmatrix.inl:1453
namespace ns_DirectX_XMMatrixRotationZ {
struct RotationMatrix
{
    __m128 xAxis;
    __m128 yAxis;
    __m128 zAxis;
    __m128 translation;
};

void DirectX_XMScalarSinCos(float* sine, float* cosine, float angle);

RotationMatrix* DirectX_XMMatrixRotationZ(RotationMatrix* matrix, float Angle)
{
    float SinAngle;
    float cosine;
    DirectX_XMScalarSinCos(&SinAngle, &cosine, Angle);

    const __m128 xAxis = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(SinAngle));
    const __m128 yAxis = _mm_mul_ps(_mm_shuffle_ps(xAxis, xAxis, _MM_SHUFFLE(3, 2, 0, 1)),
                                  _mm_setr_ps(-1.0f, 1.0f, 1.0f, 1.0f));
    matrix->xAxis = xAxis;
    matrix->yAxis = yAxis;
    matrix->zAxis = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    matrix->translation = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);
    return matrix;
}
}   // namespace ns_DirectX_XMMatrixRotationZ

// @f4 0x14018a040  WindowsKits/8.0/include/um/directxmathmisc.inl:750
namespace ns_DirectX_XMQuaternionRotationMatrix {
// DirectXMath: quaternion from the rotation part of a matrix (SSE path).

namespace DirectX
{
    struct XMMATRIX
    {
        __m128 r[4];
    };

    __m128 XMQuaternionRotationMatrix(const XMMATRIX& M);
}

extern const __m128 DirectX_g_XMZero;  // g_XMZero
extern const __m128 DirectX_g_XMOne;  // g_XMOne
extern const __m128 DirectX_XMQuaternionRotationMatrix_XMPMMP;  // XMPMMP { +1, -1, -1, +1 }
extern const __m128 DirectX_XMQuaternionRotationMatrix_XMMPMP;  // XMMPMP { -1, +1, -1, +1 }
extern const __m128 DirectX_XMQuaternionRotationMatrix_XMMMPP;  // XMMMPP { -1, -1, +1, +1 }

// src: PC_PDB_2019 0x14018a040
__m128 DirectX::XMQuaternionRotationMatrix(const XMMATRIX& M)
{
    __m128 r0 = M.r[0];  // (r00, r01, r02, 0)
    __m128 r1 = M.r[1];  // (r10, r11, r12, 0)
    __m128 r2 = M.r[2];  // (r20, r21, r22, 0)

    __m128 r00 = _mm_shuffle_ps(r0, r0, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 r11 = _mm_shuffle_ps(r1, r1, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 r22 = _mm_shuffle_ps(r2, r2, _MM_SHUFFLE(2, 2, 2, 2));

    // x^2 >= y^2 equivalent to r11 - r00 <= 0
    __m128 r11mr00 = _mm_sub_ps(r11, r00);
    __m128 x2gey2 = _mm_cmple_ps(r11mr00, DirectX_g_XMZero);

    // z^2 >= w^2 equivalent to r11 + r00 <= 0
    __m128 r11pr00 = _mm_add_ps(r11, r00);
    __m128 z2gew2 = _mm_cmple_ps(r11pr00, DirectX_g_XMZero);

    // x^2 + y^2 >= z^2 + w^2 equivalent to r22 <= 0
    __m128 x2py2gez2pw2 = _mm_cmple_ps(r22, DirectX_g_XMZero);

    // (+r00, -r00, -r00, +r00)
    __m128 t0 = _mm_mul_ps(DirectX_XMQuaternionRotationMatrix_XMPMMP, r00);
    // (-r11, +r11, -r11, +r11)
    __m128 t1 = _mm_mul_ps(DirectX_XMQuaternionRotationMatrix_XMMPMP, r11);
    // (-r22, -r22, +r22, +r22)
    __m128 t2 = _mm_mul_ps(DirectX_XMQuaternionRotationMatrix_XMMMPP, r22);

    // (4*x^2, 4*y^2, 4*z^2, 4*w^2)
    __m128 x2y2z2w2 = _mm_add_ps(t0, t1);
    x2y2z2w2 = _mm_add_ps(t2, x2y2z2w2);
    x2y2z2w2 = _mm_add_ps(x2y2z2w2, DirectX_g_XMOne);

    // (r01, r02, r12, r11)
    t0 = _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(1, 2, 2, 1));
    // (r10, r10, r20, r21)
    t1 = _mm_shuffle_ps(r1, r2, _MM_SHUFFLE(1, 0, 0, 0));
    // (r10, r20, r21, r10)
    t1 = _mm_shuffle_ps(t1, t1, _MM_SHUFFLE(1, 3, 2, 0));
    // (4*x*y, 4*x*z, 4*y*z, unused)
    __m128 xyxzyz = _mm_add_ps(t0, t1);

    // (r21, r20, r10, r10)
    t0 = _mm_shuffle_ps(r2, r1, _MM_SHUFFLE(0, 0, 0, 1));
    // (r12, r12, r02, r01)
    t1 = _mm_shuffle_ps(r1, r0, _MM_SHUFFLE(1, 2, 2, 2));
    // (r12, r02, r01, r12)
    t1 = _mm_shuffle_ps(t1, t1, _MM_SHUFFLE(1, 3, 2, 0));
    // (4*x*w, 4*y*w, 4*z*w, unused)
    __m128 xwywzw = _mm_sub_ps(t0, t1);
    xwywzw = _mm_mul_ps(DirectX_XMQuaternionRotationMatrix_XMMPMP, xwywzw);

    // (4*x^2, 4*y^2, 4*x*y, unused)
    t0 = _mm_shuffle_ps(x2y2z2w2, xyxzyz, _MM_SHUFFLE(0, 0, 1, 0));
    // (4*z^2, 4*w^2, 4*z*w, unused)
    t1 = _mm_shuffle_ps(x2y2z2w2, xwywzw, _MM_SHUFFLE(0, 2, 3, 2));
    // (4*x*z, 4*y*z, 4*x*w, 4*y*w)
    t2 = _mm_shuffle_ps(xyxzyz, xwywzw, _MM_SHUFFLE(1, 0, 2, 1));

    // (4*x*x, 4*x*y, 4*x*z, 4*x*w)
    __m128 tensor0 = _mm_shuffle_ps(t0, t2, _MM_SHUFFLE(2, 0, 2, 0));
    // (4*y*x, 4*y*y, 4*y*z, 4*y*w)
    __m128 tensor1 = _mm_shuffle_ps(t0, t2, _MM_SHUFFLE(3, 1, 1, 2));
    // (4*z*x, 4*z*y, 4*z*z, 4*z*w)
    __m128 tensor2 = _mm_shuffle_ps(t2, t1, _MM_SHUFFLE(2, 0, 1, 0));
    // (4*w*x, 4*w*y, 4*w*z, 4*w*w)
    __m128 tensor3 = _mm_shuffle_ps(t2, t1, _MM_SHUFFLE(1, 2, 3, 2));

    // Select the row of the tensor-product matrix that has the largest magnitude.
    t0 = _mm_and_ps(x2gey2, tensor0);
    t1 = _mm_andnot_ps(x2gey2, tensor1);
    t0 = _mm_or_ps(t0, t1);
    t1 = _mm_and_ps(z2gew2, tensor2);
    t2 = _mm_andnot_ps(z2gew2, tensor3);
    t1 = _mm_or_ps(t1, t2);
    t0 = _mm_and_ps(x2py2gez2pw2, t0);
    t1 = _mm_andnot_ps(x2py2gez2pw2, t1);
    t2 = _mm_or_ps(t0, t1);

    // Normalize the row (XMVector4Length). The row is a nonzero multiple of a unit quaternion.
    __m128 lengthSq = _mm_mul_ps(t2, t2);
    __m128 temp = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(3, 2, 3, 2));
    lengthSq = _mm_add_ps(lengthSq, temp);
    lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(1, 0, 0, 0));
    temp = _mm_shuffle_ps(temp, lengthSq, _MM_SHUFFLE(3, 3, 0, 0));
    lengthSq = _mm_add_ps(lengthSq, temp);
    lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 length = _mm_sqrt_ps(lengthSq);
    return _mm_div_ps(t2, length);
}
}   // namespace ns_DirectX_XMQuaternionRotationMatrix

// @f4 0x14018a2e0  gamebryo/corelibs/nimain/NiMatrix3.h:240
namespace ns_NiMatrix3_XMStore {
struct __declspec(align(16)) Value
{
    uint32_t elements[12];
};

void NiMatrix3_XMStore(Value* destination, const Value* arSource)
{
    *destination = *arSource;
}
}   // namespace ns_NiMatrix3_XMStore

// @f4 0x14018a350  WindowsKits/8.0/include/um/directxmathvector.inl:9477
// Returns the dot product of two four-component float vectors.  src: reasoned name
float Dot(const __m128& a, const __m128& b)
{
    __m128 products = _mm_mul_ps(a, b);
    __m128 partial = _mm_shuffle_ps(b, products, _MM_SHUFFLE(1, 0, 0, 0));
    partial = _mm_add_ps(partial, products);
    __m128 total = _mm_shuffle_ps(products, partial, _MM_SHUFFLE(0, 3, 0, 0));
    total = _mm_add_ps(total, partial);
    return _mm_cvtss_f32(_mm_shuffle_ps(total, total, 0xAA));
}

// @f4 0x14018a370  WindowsKits/8.0/include/um/directxmathvector.inl:9832
namespace ns_DirectX_XMVector4Length {
__m128 DirectX_XMVector4Length(__m128* V)
{
    __m128 value = _mm_load_ps((float*)V);
    value = _mm_mul_ps(value, value);
    __m128 swapped = _mm_shuffle_ps(value, value, 0xee);
    value = _mm_add_ps(value, swapped);
    value = _mm_shuffle_ps(value, value, 0x40);
    swapped = _mm_shuffle_ps(swapped, value, 0xf0);
    value = _mm_add_ps(value, swapped);
    value = _mm_shuffle_ps(value, value, 0xaa);
    return _mm_sqrt_ps(value);
}
}   // namespace ns_DirectX_XMVector4Length

// @f4 0x14018a3a0  WindowsKits/8.0/include/um/directxmathvector.inl:482
void DirectX_XMVectorGetXPtr(float* x, const __m128* V)
{
    __m128 v = *V;
    *x = v.m128_f32[0];
}

// @f4 0x14018a3b0  WindowsKits/8.0/include/um/directxmathvector.inl:418
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned char pad02;
    unsigned char pad03;
    float unk04;
};

float DirectX_XMVectorGetY(C* self)
{
    return self->unk04;
}

// @f4 0x14018a3c0  WindowsKits/8.0/include/um/directxmathvector.inl:432
namespace ns_DirectX_XMVectorGetZ {
// Returns the float stored at offset 0x08 of the object.
float DirectX_XMVectorGetZ(float* V)
{
    return V[2];
}
}   // namespace ns_DirectX_XMVectorGetZ

// @f4 0x14018a3d0  WindowsKits/8.0/include/um/directxmathvector.inl:2932
// Reasoned: a * b + c on four floats.
__m128 DirectX_XMVectorMultiplyAdd(const __m128& a, const __m128& b, const __m128& c)
{
    return _mm_add_ps(_mm_mul_ps(a, b), c);
}

// @f4 0x14018a3e0  WindowsKits/8.0/include/um/directxmathvector.inl:2708
namespace ns_DirectX_XMVectorNegate {
__m128 DirectX_XMVectorNegate(const __m128* V) {
    return _mm_sub_ps(_mm_setzero_ps(), *V);
}
}   // namespace ns_DirectX_XMVectorNegate

// @f4 0x14018a3f0  WindowsKits/8.0/include/um/directxmathvector.inl:2988
// Reasoned: c - a * b on four floats.
__m128 DirectX_XMVectorNegativeMultiplySubtract(const __m128& a, const __m128& b, const __m128& c)
{
    return _mm_sub_ps(c, _mm_mul_ps(a, b));
}

// @f4 0x14018a400  WindowsKits/8.0/include/um/directxmathvector.inl:2624
namespace ns_DirectX_XMVectorOrInt {
// Bitwise-ors two 128-bit values and returns the result.
// src: reasoned name

__m128i VectorOr(const __m128i* V1, const __m128i* V2)
{
    return _mm_or_si128(_mm_load_si128(V1), _mm_load_si128(V2));
}
}   // namespace ns_DirectX_XMVectorOrInt

// @f4 0x14018a410  WindowsKits/8.0/include/um/directxmathvector.inl:1431
// Lane select: the second value's bits where the mask is set, the first value's elsewhere.
__m128 DirectX_XMVectorSelect(const __m128& a_first, const __m128& a_second, const __m128& a_mask)
{
	return _mm_or_ps(_mm_andnot_ps(a_mask, a_first), _mm_and_ps(a_second, a_mask));
}

// @f4 0x14018a430  WindowsKits/8.0/include/um/directxmathvector.inl:273
namespace ns_DirectX_XMVectorSplatW {
__m128 DirectX_XMVectorSplatW(const __m128* V)
{
    __m128 components = *V;
    return _mm_shuffle_ps(components, components, _MM_SHUFFLE(3, 3, 3, 3));
}
}   // namespace ns_DirectX_XMVectorSplatW

// @f4 0x14018a440  Havok/physics/physics/collide/query/hknpCollisionResult.inl:60
struct hknpCollisionResult;
// Returns the object itself.
void* hknpCollisionResult_asRayCast(void* self) { return self; }

// @f4 0x14018a450  bscore/BSTArray.inl:286
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_begin

// @f4 0x14018a470  bscore/BSTArray.inl:286
namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_begin

// @f4 0x14018a490  bscore/BSTArray.inl:286
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager

// @f4 0x14018a4b0  bscore/BSTArray.inl:276
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager_2 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager_2(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_begin_BGSDecalManager_2

// @f4 0x14018a4d0  bscore/BSTArray.inl:308
namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_end {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct RootObj {
    unsigned long long base;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int index;            // 0x10
};

unsigned long long* BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_end(RootObj* src, unsigned long long* dst)
{
    if (src->index == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->base);
    *dst = reinterpret_cast<unsigned long long>(cells + src->index);
    return dst;
}
}   // namespace ns_BSTArray_BGSDecalEmitter_BSTArrayHeapAllocator_end

// @f4 0x14018a500  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_NiPointer_BGSDecalNode_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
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

// @f4 0x14018a530  bscore/BSTArray.inl:308
namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_end_BGSDecalManager {
extern "C" uint64_t* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_end_BGSDecalManager(SourceStruct* self, uint64_t* dest) {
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
}   // namespace ns_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_end_BGSDecalManager

// @f4 0x14018a560  bscore/BSTArray.inl:297
extern "C" uint64_t* BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_end_BGSDecalManager_2(SourceStruct* self, uint64_t* dest) {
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

// @f4 0x14018a590  Havok/physics/physics/collide/query/hknpCollisionResult.inl:105
namespace ns_hknpRayCastQueryResult_getBodyId {
// hknpRayCastQueryResult_getBodyId: returns the 32-bit handle at +0x40 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct hknpRayCastQueryResult {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t m_queryBodyInfo_m_shapeUserData;  // 38
    uint32_t m_hitBodyInfo_m_bodyId;  // 40

    Handle hknpRayCastQueryResult_getBodyId();
};

Handle hknpRayCastQueryResult::hknpRayCastQueryResult_getBodyId()
{
    return Handle(m_hitBodyInfo_m_bodyId);
}
}   // namespace ns_hknpRayCastQueryResult_getBodyId

// @f4 0x14018a5a0  Havok/physics/physics/collide/query/hknpCollisionResult.inl:77
namespace ns_hknpRayCastQueryResult_getPosition {
struct hknpRayCastQueryResult;
// Returns the object itself.
void* hknpRayCastQueryResult_getPosition(void* self) { return self; }
}   // namespace ns_hknpRayCastQueryResult_getPosition

// @f4 0x14018a5b0  gamebryo/corelibs/nimain/nismartpointer.h:191
namespace ns_NiPointer_BSTempEffect_getPtr {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSTempEffect_getPtr(Owner* p) { return p->value; }
}   // namespace ns_NiPointer_BSTempEffect_getPtr

// @f4 0x14018a5c0  Havok/physics/physics/collide/query/hknpCollisionResult.inl:82
namespace ns_hknpRayCastQueryResult_getSurfaceNormal {
struct hknpRayCastQueryResult {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* getSurfaceNormal();
};

void* hknpRayCastQueryResult::getSurfaceNormal() {
    return &unk10;
}
}   // namespace ns_hknpRayCastQueryResult_getSurfaceNormal

// @f4 0x1429ad850  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager

// @f4 0x1429ad880  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDecalManager(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429ad890  bscore/bstsingleton.h:138
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSDecalManager {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSDecalManager

// @f4 0x1429ad8e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDecalManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDecalManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDecalManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDecalManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDecalManager

// @f4 0x1429ad8f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDecalManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDecalManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDecalManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDecalManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDecalManager

// @f4 0x1429ad900  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDecalManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDecalManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDecalManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDecalManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDecalManager

// @f4 0x1429ad910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDecalManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDecalManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDecalManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDecalManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDecalManager

// @f4 0x1429ad920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDecalManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDecalManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDecalManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDecalManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDecalManager

// @f4 0x1429ad930  shared/misc/BGSDecalManager.cpp:106
namespace ns_init_BGSDecalManager_bAllowDecalsOnAlpha {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bAllowDecalsOnAlpha;   // INISetting "bAllowDecalsOnAlpha:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_bAllowDecalsOnAlpha();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowDecalsOnAlpha:Decals": registers it with the INISettingCollection.
// src: STRING "bAllowDecalsOnAlpha:Decals" (the key of the setting at BGSDecalManager_bAllowDecalsOnAlpha)
void InitINISetting_bAllowDecalsOnAlpha_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_bAllowDecalsOnAlpha);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_bAllowDecalsOnAlpha);
}
}   // namespace ns_init_BGSDecalManager_bAllowDecalsOnAlpha

// @f4 0x1429ad990  shared/misc/BGSDecalManager.cpp:102
namespace ns_init_BGSDecalManager_bDecalMultithreaded {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bDecalMultithreaded;   // INISetting "bDecalMultithreaded:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_bDecalMultithreaded();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDecalMultithreaded:Decals": registers it with the INISettingCollection.
// src: STRING "bDecalMultithreaded:Decals" (the key of the setting at BGSDecalManager_bDecalMultithreaded)
void InitINISetting_bDecalMultithreaded_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_bDecalMultithreaded);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_bDecalMultithreaded);
}
}   // namespace ns_init_BGSDecalManager_bDecalMultithreaded

// @f4 0x1429ad9f0  shared/misc/BGSDecalManager.cpp:103
namespace ns_init_BGSDecalManager_bDecals {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bDecals;   // INISetting "bDecals:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_bDecals();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bDecals:Decals" (the key of the setting at BGSDecalManager_bDecals)
void InitINISetting_bDecals_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_bDecals);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_bDecals);
}
}   // namespace ns_init_BGSDecalManager_bDecals

// @f4 0x1429ada50  shared/misc/BGSDecalManager.cpp:105
namespace ns_init_BGSDecalManager_bForceAllDecals {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bForceAllDecals;   // INISetting "bForceAllDecals:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_bForceAllDecals();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceAllDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bForceAllDecals:Decals" (the key of the setting at BGSDecalManager_bForceAllDecals)
void InitINISetting_bForceAllDecals_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_bForceAllDecals);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_bForceAllDecals);
}
}   // namespace ns_init_BGSDecalManager_bForceAllDecals

// @f4 0x1429adab0  shared/misc/BGSDecalManager.cpp:104
namespace ns_init_BGSDecalManager_bSkinnedDecals {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_bSkinnedDecals;   // INISetting "bSkinnedDecals:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_bSkinnedDecals();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bSkinnedDecals:Decals": registers it with the INISettingCollection.
// src: STRING "bSkinnedDecals:Decals" (the key of the setting at BGSDecalManager_bSkinnedDecals)
void InitINISetting_bSkinnedDecals_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_bSkinnedDecals);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_bSkinnedDecals);
}
}   // namespace ns_init_BGSDecalManager_bSkinnedDecals

// @f4 0x1429adb10  shared/misc/BGSDecalManager.cpp:87
namespace ns_init_BGSDecalManager_fDecalLifetime {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting BGSDecalManager_fDecalLifetime;
void DestroyINISetting_fDecalLifetime_Display();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDecalLifetime:Display"
void InitINISetting_fDecalLifetime_Display()
{
    INISettingCollection::Register(&BGSDecalManager_fDecalLifetime, 30.0f);
    atexit_atonexit(DestroyINISetting_fDecalLifetime_Display);
}
}   // namespace ns_init_BGSDecalManager_fDecalLifetime

// @f4 0x1429adb80  shared/misc/BGSDecalManager.cpp:90
namespace ns_init_BGSDecalManager_iMaxDecals {

struct INIPrefSettingCollection
{
    virtual ~INIPrefSettingCollection();
    virtual void Register(Setting& setting);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern Setting BGSDecalManager_iMaxDecals;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_INIPrefSettingCollection_InitCollection();
void atexit_BGSDecalManager_iMaxDecals();
int32_t atexit_atonexit(void (*cleanup)());

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

int32_t init_BGSDecalManager_iMaxDecals()
{
    AllocationContext context;
    context.Enter(0x63);
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Register(BGSDecalManager_iMaxDecals);
    context.Leave();
    return atexit_atonexit(atexit_BGSDecalManager_iMaxDecals);
}
}   // namespace ns_init_BGSDecalManager_iMaxDecals

// @f4 0x1429adbe0  shared/misc/BGSDecalManager.cpp:88
namespace ns_init_BGSDecalManager_iMaxDecalsPerFrame {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting BGSDecalManager_iMaxDecalsPerFrame;   // INIPrefSetting "iMaxDecalsPerFrame:Display"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_BGSDecalManager_iMaxDecalsPerFrame();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "iMaxDecalsPerFrame:Display": registers it with the INIPrefSettingCollection.
// src: STRING "iMaxDecalsPerFrame:Display" (the key of the setting at BGSDecalManager_iMaxDecalsPerFrame)
void InitINIPrefSetting_iMaxDecalsPerFrame_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&BGSDecalManager_iMaxDecalsPerFrame);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_iMaxDecalsPerFrame);
}
}   // namespace ns_init_BGSDecalManager_iMaxDecalsPerFrame

// @f4 0x1429adc40  shared/misc/BGSDecalManager.cpp:91


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSDecalManager_iMaxSkinDecalPerActor;   // INISetting "uMaxSkinDecalPerActor:Decals"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSDecalManager_iMaxSkinDecalPerActor();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uMaxSkinDecalPerActor:Decals": registers it with the INISettingCollection.
// src: STRING "uMaxSkinDecalPerActor:Decals" (the key of the setting at BGSDecalManager_iMaxSkinDecalPerActor)
void InitINISetting_uMaxSkinDecalPerActor_Decals()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSDecalManager_iMaxSkinDecalPerActor);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSDecalManager_iMaxSkinDecalPerActor);
}

// @f4 0x1429adca0  shared/misc/BGSDecalManager.cpp:100
namespace ns_init_BGSDecalManager_iMaxSkinDecals {
extern __declspec(thread) int32_t etMemContextS;
struct RegistryEntry;
extern RegistryEntry BGSDecalManager_iMaxSkinDecals;

struct Registry
{
    virtual void Clear() = 0;
    virtual void Register(RegistryEntry* entry) = 0;
};
extern Registry* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void atexit_BGSDecalManager_iMaxSkinDecals();
int atexit_atonexit(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

int init_BGSDecalManager_iMaxSkinDecals()
{
    AllocationContextScope context;
    context.Enter(0x63);
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&BGSDecalManager_iMaxSkinDecals);
    context.Leave();
    return atexit_atonexit(atexit_BGSDecalManager_iMaxSkinDecals);
}
}   // namespace ns_init_BGSDecalManager_iMaxSkinDecals

// @f4 0x1429add00  shared/misc/BGSDecalManager.cpp:89
namespace ns_init_BGSDecalManager_iMaxSkinDecalsPerFrame {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Open();
    virtual void Insert(IniSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern IniSetting BGSDecalManager_iMaxSkinDecalsPerFrame;
extern IniSettingCollection* SettingT_INIPrefSettingCollection_pCollection;

void SettingT_INIPrefSettingCollection_InitCollection();
void atexit_BGSDecalManager_iMaxSkinDecalsPerFrame();
int atexit_atonexit(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave()
    {
        etMemContextS = previous;
    }
};

int init_BGSDecalManager_iMaxSkinDecalsPerFrame()
{
    AllocationContextScope allocation;
    allocation.Enter(0x63);
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Insert(&BGSDecalManager_iMaxSkinDecalsPerFrame);
    allocation.Leave();
    return atexit_atonexit(atexit_BGSDecalManager_iMaxSkinDecalsPerFrame);
}
}   // namespace ns_init_BGSDecalManager_iMaxSkinDecalsPerFrame

// @f4 0x1429add60  shared/misc/BGSDecalManager.cpp:379
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSTempEffectScreenSpaceDecal_ms_RTTI;
extern uint8_t BSTempEffect_ms_RTTI;
}

// src: string BSTempEffectScreenSpaceDecal; registers this Gamebryo type.
void RegisterType_BSTempEffectScreenSpaceDecal()
{
    NiRTTI_ctor(&BSTempEffectScreenSpaceDecal_ms_RTTI, "BSTempEffectScreenSpaceDecal", &BSTempEffect_ms_RTTI);
}

// @f4 0x1429add80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSDecalManager {
extern float DEG_1_BGSDecalManager;
extern float DEG_15_BGSDecalManager;

// Derives one global setting from another at startup.
void init_DEG_15_BGSDecalManager()
{
    DEG_15_BGSDecalManager = DEG_1_BGSDecalManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSDecalManager

// @f4 0x1429adda0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSDecalManager {
extern float DEG_TO_RAD_BGSDecalManager;
extern float DEG_1_BGSDecalManager;

void init_DEG_1_BGSDecalManager()
{
    DEG_1_BGSDecalManager = DEG_TO_RAD_BGSDecalManager;
}
}   // namespace ns_init_DEG_1_BGSDecalManager

// @f4 0x1429addc0  shared/misc/BGSDecalManager.cpp:943
namespace ns_init_DecalDataLock {
extern unsigned char DecalDataLock[];
extern unsigned char atexit_DecalDataLock[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_DecalDataLock()
{
    InitializeCriticalSection(&DecalDataLock);
    atexit_atonexit((void (*)())&atexit_DecalDataLock);
}
}   // namespace ns_init_DecalDataLock

// @f4 0x1429addf0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSDecalManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDecalManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSDecalManager, 0);
}

// @f4 0x1429ade00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDecalManager {
extern float fHk2BSScaleSC_BGSDecalManager;
extern float fBS2HkScaleSC_BGSDecalManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSDecalManager()
{
    fBS2HkScaleSC_BGSDecalManager = 1.0f / fHk2BSScaleSC_BGSDecalManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDecalManager

// @f4 0x1429ade20  shared/misc/BGSDecalManager.cpp:107
namespace ns_init_fDecalLODStart {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fDecalLODStart;
void DestroyINISetting_fDecalLOD0_Display();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDecalLOD0:Display"
void InitINISetting_fDecalLOD0_Display()
{
    INISettingCollection::Register(&fDecalLODStart, 800.0f);
    atexit_atonexit(DestroyINISetting_fDecalLOD0_Display);
}
}   // namespace ns_init_fDecalLODStart

// @f4 0x1429ade90  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDecalManager {
extern float DEG_15_BGSDecalManager;
extern float fMaxAngleToConsiderForwardC_BGSDecalManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDecalManager()
{
    fMaxAngleToConsiderForwardC_BGSDecalManager = DEG_15_BGSDecalManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDecalManager

// @f4 0x1429adeb0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSDecalManager {
extern float DEG_1_BGSDecalManager;
extern float fSmallAngleS_BGSDecalManager;

void init_Movement_Constants_fSmallAngleS_BGSDecalManager()
{
    fSmallAngleS_BGSDecalManager = DEG_1_BGSDecalManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSDecalManager

// @f4 0x1429aded0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDecalManager {
extern float DEG_1_BGSDecalManager;
extern float fSmallAngleSpeedS_BGSDecalManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSDecalManager()
{
    fSmallAngleSpeedS_BGSDecalManager = DEG_1_BGSDecalManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDecalManager

// @f4 0x1429ae030  shared/misc/BGSDecalManager.cpp:382
namespace ns_init_sDecalTempEffectFactory {
extern unsigned char sDecalTempEffectFactory[];
void ITempEffectFactory_RegisterFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sDecalTempEffectFactory();

void init_sDecalTempEffectFactory()
{
    ITempEffectFactory_RegisterFactory(2, sDecalTempEffectFactory);
    atexit_atonexit(atexit_sDecalTempEffectFactory);
}
}   // namespace ns_init_sDecalTempEffectFactory

// @f4 0x1429ae060  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDecalManager {
extern "C" float fBS2HkScaleSC_BGSDecalManager;
extern "C" float vBS2HkScaleSC_BGSDecalManager;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSDecalManager;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSDecalManager;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSDecalManager()
{
    float v = fBS2HkScaleSC_BGSDecalManager;
    vBS2HkScaleSC_BGSDecalManager = v;
    vBS2HkScaleSC_m128_f32_1_BGSDecalManager = v;
    vBS2HkScaleSC_m128_f32_2_BGSDecalManager = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDecalManager

// @f4 0x1429ae090  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDecalManager {
extern "C" float fHk2BSScaleSC_BGSDecalManager;
extern "C" float vHk2BSScaleSC_BGSDecalManager;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSDecalManager;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSDecalManager;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSDecalManager()
{
    float v = fHk2BSScaleSC_BGSDecalManager;
    vHk2BSScaleSC_BGSDecalManager = v;
    vHk2BSScaleSC_m128_f32_1_BGSDecalManager = v;
    vHk2BSScaleSC_m128_f32_2_BGSDecalManager = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDecalManager

// @f4 0x142b58940
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDecalManager

// @f4 0x142b589a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDecalManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDecalManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDecalManager

// @f4 0x142b589b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDecalManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDecalManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSDecalManager

// @f4 0x142b589c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDecalManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDecalManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDecalManager

// @f4 0x142b589d0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSDecalManager()
{
}

// @f4 0x142b589e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDecalManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDecalManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDecalManager

// @f4 0x142b589f0
namespace ns_atexit_BGSDecalManager_bAllowDecalsOnAlpha {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bAllowDecalsOnAlpha:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bAllowDecalsOnAlpha;

// Exit-time destructor of the INI setting "bAllowDecalsOnAlpha:Decals".  src: STRING "bAllowDecalsOnAlpha:Decals" (the setting's key)
void DestroyINISetting_bAllowDecalsOnAlpha_Decals()
{
    BGSDecalManager_bAllowDecalsOnAlpha.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_bAllowDecalsOnAlpha

// @f4 0x142b58a30
namespace ns_atexit_BGSDecalManager_bDecalMultithreaded {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDecalMultithreaded:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bDecalMultithreaded;

// Exit-time destructor of the INI setting "bDecalMultithreaded:Decals".  src: STRING "bDecalMultithreaded:Decals" (the setting's key)
void DestroyINISetting_bDecalMultithreaded_Decals()
{
    BGSDecalManager_bDecalMultithreaded.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_bDecalMultithreaded

// @f4 0x142b58a70
namespace ns_atexit_BGSDecalManager_bDecals {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bDecals;

// Exit-time destructor of the INI setting "bDecals:Decals".  src: STRING "bDecals:Decals" (the setting's key)
void DestroyINISetting_bDecals_Decals()
{
    BGSDecalManager_bDecals.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_bDecals

// @f4 0x142b58ab0
namespace ns_atexit_BGSDecalManager_bForceAllDecals {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bForceAllDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bForceAllDecals;

// Exit-time destructor of the INI setting "bForceAllDecals:Decals".  src: STRING "bForceAllDecals:Decals" (the setting's key)
void DestroyINISetting_bForceAllDecals_Decals()
{
    BGSDecalManager_bForceAllDecals.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_bForceAllDecals

// @f4 0x142b58af0
namespace ns_atexit_BGSDecalManager_bSkinnedDecals {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bSkinnedDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_bSkinnedDecals;

// Exit-time destructor of the INI setting "bSkinnedDecals:Decals".  src: STRING "bSkinnedDecals:Decals" (the setting's key)
void DestroyINISetting_bSkinnedDecals_Decals()
{
    BGSDecalManager_bSkinnedDecals.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_bSkinnedDecals

// @f4 0x142b58b30
namespace ns_atexit_BGSDecalManager_fDecalLifetime {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDecalLifetime:Display".
extern SettingT<INISettingCollection> BGSDecalManager_fDecalLifetime;

// Exit-time destructor of the INI setting "fDecalLifetime:Display".  src: STRING "fDecalLifetime:Display" (the setting's key)
void DestroyINISetting_fDecalLifetime_Display()
{
    BGSDecalManager_fDecalLifetime.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_fDecalLifetime

// @f4 0x142b58b70
namespace ns_atexit_BGSDecalManager_iMaxDecals {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "uMaxDecals:Decals" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSDecalManager_iMaxDecals;

void SettingDestructor_uMaxDecals_Decals()
{
    BGSDecalManager_iMaxDecals = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&BGSDecalManager_iMaxDecals);

    Setting_dtor(&BGSDecalManager_iMaxDecals);
}
}   // namespace ns_atexit_BGSDecalManager_iMaxDecals

// @f4 0x142b58bb0
namespace ns_atexit_BGSDecalManager_iMaxDecalsPerFrame {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "iMaxDecalsPerFrame:Display" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSDecalManager_iMaxDecalsPerFrame;

void SettingDestructor_iMaxDecalsPerFrame_Display()
{
    BGSDecalManager_iMaxDecalsPerFrame = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&BGSDecalManager_iMaxDecalsPerFrame);

    Setting_dtor(&BGSDecalManager_iMaxDecalsPerFrame);
}
}   // namespace ns_atexit_BGSDecalManager_iMaxDecalsPerFrame

// @f4 0x142b58bf0
namespace ns_atexit_BGSDecalManager_iMaxSkinDecalPerActor {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uMaxSkinDecalPerActor:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_iMaxSkinDecalPerActor;

// Exit-time destructor of the INI setting "uMaxSkinDecalPerActor:Decals".  src: STRING "uMaxSkinDecalPerActor:Decals" (the setting's key)
void DestroyINISetting_uMaxSkinDecalPerActor_Decals()
{
    BGSDecalManager_iMaxSkinDecalPerActor.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_iMaxSkinDecalPerActor

// @f4 0x142b58c30
namespace ns_atexit_BGSDecalManager_iMaxSkinDecals {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uMaxSkinDecals:Decals".
extern SettingT<INISettingCollection> BGSDecalManager_iMaxSkinDecals;

// Exit-time destructor of the INI setting "uMaxSkinDecals:Decals".  src: STRING "uMaxSkinDecals:Decals" (the setting's key)
void DestroyINISetting_uMaxSkinDecals_Decals()
{
    BGSDecalManager_iMaxSkinDecals.~SettingT();
}
}   // namespace ns_atexit_BGSDecalManager_iMaxSkinDecals

// @f4 0x142b58c70
namespace ns_atexit_BGSDecalManager_iMaxSkinDecalsPerFrame {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "iMaxSkinDecalsPerFrame:Display" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *BGSDecalManager_iMaxSkinDecalsPerFrame;

void SettingDestructor_iMaxSkinDecalsPerFrame_Display()
{
    BGSDecalManager_iMaxSkinDecalsPerFrame = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&BGSDecalManager_iMaxSkinDecalsPerFrame);

    Setting_dtor(&BGSDecalManager_iMaxSkinDecalsPerFrame);
}
}   // namespace ns_atexit_BGSDecalManager_iMaxSkinDecalsPerFrame

// @f4 0x142b58cb0
namespace ns_atexit_DecalDataLock {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DecalDataLock;

void atexit_DecalDataLock()
{
    DeleteCriticalSection(&DecalDataLock);
}
}   // namespace ns_atexit_DecalDataLock

// @f4 0x142b58cc0
namespace ns_atexit_fDecalLODStart {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDecalLOD0:Display".
extern SettingT<INISettingCollection> fDecalLODStart;

// Exit-time destructor of the INI setting "fDecalLOD0:Display".  src: STRING "fDecalLOD0:Display" (the setting's key)
void DestroyINISetting_fDecalLOD0_Display()
{
    fDecalLODStart.~SettingT();
}
}   // namespace ns_atexit_fDecalLODStart

// @f4 0x142b58dc0
namespace ns_atexit_sDecalTempEffectFactory {
extern unsigned char ITempEffectFactory_vftable[];
extern unsigned char ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable[];
extern void* sDecalTempEffectFactory;
void ITempEffectFactory_UnregisterFactory(unsigned char);

void* atexit_sDecalTempEffectFactory()
{
    sDecalTempEffectFactory = ConcreteTempEffectFactory_BSTempEffectScreenSpaceDecal_2_vftable;
    ITempEffectFactory_UnregisterFactory(2);
    sDecalTempEffectFactory = ITempEffectFactory_vftable;
    return ITempEffectFactory_vftable;
}
}   // namespace ns_atexit_sDecalTempEffectFactory
