// Functions of shared/distantterrain/BGSDistantObjectBlock in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BaseFormComponent.h"
#include "NiBound.h"
#include "NiTransform.h"
#include <intrin.h>
#include <new>
#include "NiExtraData.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "NiObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "BSNonReentrantSpinLock.h"
#include "shared/NiTNewInterface.h"
#include "types/BGSTerrainNode.h"
#include "types/NiNode.h"
#include "types/BSTriShape.h"
#include "types/BSDistantObjectInstanceDataBlock.h"
#include "NiAVObject.h"
#include "types/NiCamera.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSMeshLODTriShape.h"
#include "types/BSGeometrySegmentData.h"
#include "types/NiShadeProperty.h"
#include "types/BGSDistantObjectBlock.h"

// @f4 0x1407a7010  shared/distantterrain/BGSDistantObjectBlock.cpp:586
namespace ns_BGSBtoDB_DBTraits_Create {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned uiPrevious;
  explicit MemoryContext(unsigned auiContext) : uiPrevious(etMemContextS) {
    etMemContextS = auiContext;
  }
  ~MemoryContext() { etMemContextS = uiPrevious; }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
void MemoryManager_Deallocate(MemoryManager *, void *, bool);

struct HeapObject {
  static void *operator new(size_t auiSize) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiSize, 0, false);
  }
  static void operator delete(void *apMem) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apMem, false);
  }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RM = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pObject;
};
namespace BSResource {
class Stream;
}

class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
};
class BSResourceNiBinaryStream : public NiBinaryStream {
public:
  BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream> &arpStream,
                           bool abWritable, bool abBuffered);
  virtual ~BSResourceNiBinaryStream();
  char pad08[0x30 - 0x08];
};


void BSTScatterTableBase_dtor_NiObjectNET(void *apTable);
struct BSStreamObjectRefMap : public HeapObject {
  void *pTraits;
  char kTable[0x30];
  ~BSStreamObjectRefMap() { BSTScatterTableBase_dtor_NiObjectNET(kTable); }
};

class NiStream {
public:
  NiStream();
  virtual ~NiStream();
  char pad08[0x6f8 - 0x08];
};
class BSStream : public NiStream {
public:
  BSStream() { pRefMap = 0; }
  virtual ~BSStream() {
    if (pRefMap)
      delete pRefMap;
    pRefMap = 0;
  }
  bool Load(const char *apFileName, NiBinaryStream *apStream);
  BSStreamObjectRefMap *pRefMap;
  NiPointer<NiRefObject> spPending;
};

class NiTexture;
class BSDistantObjectInstanceRenderer {
public:
  static BSDistantObjectInstanceRenderer &QInstance();
  void SetTextures(NiTexture *apDiffuse, NiTexture *apNormal,
                   NiTexture *apSpecular);
};
int BSTextureDB_WaitFor(const void *arHandle, bool abFlush);

class BGSDistantObjectBlock : public HeapObject {
public:
  BGSDistantObjectBlock(BGSTerrainNode *apNode, BSStream &arStream);
  void *pad00[5];
  bool bLoaded;
};

namespace BGSBtoDB {
struct DBTraits {
  class ArgsType {
  public:
    BGSTerrainNode *pNode;
    void *pad08;
    void *spDiffuse;
    void *spNormal;
    void *spSpecular;
    NiTexture *QDiffuse() const;
    NiTexture *QNormal() const;
    NiTexture *QSpecular() const;
  };
  static void Create(BSTSmartPointer<BSResource::Stream> &arpStream,
                     const char *apNameText, const ArgsType &arArgs,
                     BGSDistantObjectBlock *&arResult);
};

// src: PC_PDB_2019 0x1407a7010
void DBTraits::Create(BSTSmartPointer<BSResource::Stream> &arpStream,
                      const char *apNameText, const ArgsType &arArgs,
                      BGSDistantObjectBlock *&arResult) {
  MemoryContext kContext(84);
  BSResourceNiBinaryStream nibinaryStream(arpStream, true, false);
  BSStream kstream;
  BSTextureDB_WaitFor(&arArgs.spDiffuse, true);
  BSTextureDB_WaitFor(&arArgs.spNormal, true);
  BSTextureDB_WaitFor(&arArgs.spSpecular, true);
  BSDistantObjectInstanceRenderer::QInstance().SetTextures(
      arArgs.QDiffuse(), arArgs.QNormal(), arArgs.QSpecular());
  if (kstream.Load(apNameText, &nibinaryStream)) {
    arResult = new BGSDistantObjectBlock(arArgs.pNode, kstream);
    arResult->bLoaded = true;
  }
}
}
}   // namespace ns_BGSBtoDB_DBTraits_Create

// @f4 0x1407a72a0  shared/distantterrain/BGSDistantObjectBlock.cpp:626
namespace ns_BGSBtoDB_InitSDM {
// The memory context of the current thread.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of a scope under a memory context.
struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~Unknown_ContextScope() { etMemContextS = previousContext; }

    uint32_t previousContext;
};


namespace BSResource {
    class Location;

    // The database of one kind of resource entry.  src: PC_PDB_2019 BSResource::IEntryDB
    class IEntryDB {
    public:
        struct PostFlushNotify;

        // src: PC_PDB_2019 BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>
        struct NotifyQueue {
            BSNonReentrantSpinLock Lock;
            PostFlushNotify* pHead;
            PostFlushNotify** ppTail;
        };

        // src: PC_PDB_2019 BSResource::EntryBucketQueue<BSResource::IEntryDB::PostFlushNotify,8>
        struct NotifyBucketQueue {
            NotifyQueue Buckets[8];
            uint32_t uiStep;
        };

        virtual ~IEntryDB();

        NotifyBucketQueue PostFlushNotifyQueue;
    };

    // The part of an entry database shared by all its types.  src: PC_PDB_2019 BSResource::EntryDBBaseUtil
    struct __declspec(align(128)) EntryDBBaseUtil {
        Location* pRootLocation;
        uint32_t ResourcePriorityBase;
        bool bAllowDeadLoadSkipping;
    };

    // src: f4decomp_symbols.json
    void GetLocationRoot(Location*& arpLocation, bool abAllowDefault);
    void RegisterDBForExtension(uint32_t auiExtension, IEntryDB* apDB);
}

// BSResource::EntryDB<BGSBtoDB::DBTraits>, the database of distant object blocks.
// src: PC_PDB_2019 0x1407aa5e0 (its constructor)
class Derived : public BSResource::IEntryDB, public BSResource::EntryDBBaseUtil {
public:
    Derived();
};

namespace BGSBtoDB {
    void InitSDM();
}

// The database singleton, its storage and its file extension.
extern Derived* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern Derived BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtoDB;
extern uint32_t BtoID_uiExt;

// Creates the database of distant object blocks under the root location and registers it for its extension.
// src: PC_PDB_2019 0x1407a72a0
void BGSBtoDB::InitSDM()
{
    Unknown_ContextScope context(0x54);
    BSResource::Location* proot;
    BSResource::GetLocationRoot(proot, false);
    if (!BSTSingletonSDMBase_pinstanceS_BGSBtoDB) {
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSBtoDB) Derived;
    }
    BSTSingletonSDMBase_pinstanceS_BGSBtoDB->pRootLocation = proot;
    BSResource::RegisterDBForExtension(BtoID_uiExt, BSTSingletonSDMBase_pinstanceS_BGSBtoDB);
}
}   // namespace ns_BGSBtoDB_InitSDM

// @f4 0x1407a7330  shared/distantterrain/BGSDistantObjectBlock.cpp:638
namespace ns_BGSBtoDB_KillSDM {
namespace BSResource
{
    class IEntryDB
    {
    public:
        virtual ~IEntryDB();
    };

    bool UnregisterDBExtension(uint32_t uiExtension, IEntryDB*& rpDB);
}

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// One bucket of BSResource::EntryBucketQueue: a spin flag and a singly linked list of entries.
struct BGSBtoDBEntryBucket
{
    uint32_t uiLock;
    void* pHead;
    void** ppTail;
};

// BSResource::EntryBucketQueue<Entry<BGSDistantObjectBlock*, ...>, 128>: Process takes the next bucket in turn.
struct BGSBtoDBEntryBucketQueue
{
    BGSBtoDBEntryBucket kBuckets[128];
    uint32_t uiNextBucket;
};

// The BSResource::EntryDBBase<...> part of the singleton (the queue's lambda calls its ReleaseEntry).
// Only the queue's offset is known.
struct BGSBtoDBEntryDBBase
{
    uint8_t ucUnknown0[0x14600]; // not used here
    BGSBtoDBEntryBucketQueue kReleaseQueue;
};

// The pdb names the singleton BSResource::EntryDB<BGSBtoDB::DBTraits>::pInstance.
struct BGSBtoDBEntryDB : public BSResource::IEntryDB
{
    uint8_t ucUnknown08[0xf8];   // not used here
    BGSBtoDBEntryDBBase kBase;
};

// The lambda passed to EntryBucketQueue::Process captures the EntryDBBase pointer only.
struct BGSBtoDBReleaseLambda
{
    BGSBtoDBEntryDBBase* pBase;
};

extern uint32_t BtoID_uiExt;
extern BGSBtoDBEntryDB* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

// EntryBucketQueue<..., 128>::Process<lambda>
void BSResource_EntryBucketQueue_Process_lambda_102c47dd(BGSBtoDBEntryBucketQueue* pQueue, const BGSBtoDBReleaseLambda& rLambda);

namespace BGSBtoDB
{
    void KillSDM();
}

// src: PC_PDB_2019 0x1407a7330
void BGSBtoDB::KillSDM()
{
    MemoryContextScope kContext(84);

    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(BtoID_uiExt, pDB);

    BGSBtoDBEntryDBBase* pBase = &BSTSingletonSDMBase_pinstanceS_BGSBtoDB->kBase;
    BGSBtoDBReleaseLambda kLambda = { pBase };
    for (int i = 0; i < 128; i++)
        BSResource_EntryBucketQueue_Process_lambda_102c47dd(&pBase->kReleaseQueue, kLambda);

    // The singleton is destroyed in place, not deleted.
    if (BSTSingletonSDMBase_pinstanceS_BGSBtoDB)
    {
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB->~BGSBtoDBEntryDB();
        BSTSingletonSDMBase_pinstanceS_BGSBtoDB = 0;
    }
}
}   // namespace ns_BGSBtoDB_KillSDM

// @f4 0x1407a7700  shared/distantterrain/BGSDistantObjectBlock.cpp:91
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSDistantObjectBlock_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1407a7700

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};




template <class T>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();

    uint32_t GetSize() const { return m_uiSize; }
    T& GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiSize;
    uint32_t m_uiESize;
    uint32_t m_uiGrowBy;
};

class BSStream {
public:
    uint32_t GetObjectCount() const { return kTopObjects.GetSize(); }
    NiObject* GetObjectAt(uint32_t uiIndex) const { return kTopObjects.GetAt(uiIndex); }

    char pad000[0x358];
    NiTLargeArray<NiPointer<NiObject> > kTopObjects;   // 358
};

class BSDistantObjectInstanceRenderer {
public:
    static BSDistantObjectInstanceRenderer& QInstance();
    uint32_t AddBlock(BSTriShape* apShape, BSDistantObjectInstanceDataBlock* apBlock);
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void Add(const T& arItem)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<A> kFunctor(this);
            uiIndex = AddUninitialized(kFunctor, A::capacity, sizeof(T));
        }
        T* pSlot = (T*)A::data + uiIndex;
        if (pSlot)
            *pSlot = arItem;
    }
};

extern int uiTotalBlocksCreated;
extern int uiTotalAdds;


class BGSDistantObjectBlock {
public:
    BGSDistantObjectBlock(BGSTerrainNode* apNode, BSStream& arLoadedStream);

    BGSTerrainNode* pNode;                                       // 00
    NiPointer<NiNode> spNode;                                    // 08
    BSTArray<unsigned int, BSTArrayHeapAllocator> pInstanceGroups;   // 10
    bool bDoneLoading;                                           // 28
    bool bAttached;                                              // 29
    bool bPrepared;                                              // 2A
};

BGSDistantObjectBlock::BGSDistantObjectBlock(BGSTerrainNode* apNode, BSStream& arLoadedStream)
    : pNode(apNode), bDoneLoading(false), bAttached(false), bPrepared(false)
{
    ++uiTotalBlocksCreated;
    MemoryContextScope Context(0x54);
    if (arLoadedStream.GetObjectAt(0)->IsNode())
        spNode = (NiNode*)arLoadedStream.GetObjectAt(0);
    uint32_t uiCount = (arLoadedStream.GetObjectCount() - 1) / 2;
    for (uint32_t i = 1; i <= uiCount; i += 2) {
        NiPointer<BSTriShape> spShape = (BSTriShape*)arLoadedStream.GetObjectAt(i);
        NiPointer<BSDistantObjectInstanceDataBlock> spBlock = (BSDistantObjectInstanceDataBlock*)arLoadedStream.GetObjectAt(i + 1);
        pInstanceGroups.Add(BSDistantObjectInstanceRenderer::QInstance().AddBlock(spShape, spBlock));
        ++uiTotalAdds;
    }
}
}   // namespace ns_BGSDistantObjectBlock_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407a79a0  shared/distantterrain/BGSDistantObjectBlock.cpp:315
namespace ns_BGSDistantObjectBlock_Detach {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern uint32_t uiTotalBlocksAttached;                      // uiTotalBlocksAttached

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
};


struct BGSTerrainNode
{
    char pad00[0x40];
    uint32_t uiFlags;       // 0x40
};

class LODObjectRoot
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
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
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void v60();
    virtual void AddRemove(NiNode* apNode);     // 0x1e8
};

LODObjectRoot* BGSTerrainManager_GetLODObjectRootForLevel(uint32_t auiLevel);
void BSPreCulledObjects_RemoveVisibilityCallBackForObj_(NiAVObject* apObj);

class BGSDistantObjectBlock
{
public:
    void Detach();

private:
    void RemoveInstanceGroups();

public:

    BGSTerrainNode* pNode;      // 0x00
    NiNode* spNode;             // 0x08
    char pad10[0x18];
    bool bDoneLoading;          // 0x28
    bool bAttached;             // 0x29
    bool bPrepared;             // 0x2a
};

// src: PC_PDB_2019 0x1407a79a0
void BGSDistantObjectBlock::Detach()
{
    if (bAttached)
    {
        --uiTotalBlocksAttached;
        if (spNode)
            BSPreCulledObjects_RemoveVisibilityCallBackForObj_(spNode);
    }
    ScopedMemoryContext scope(0x54);
    if (spNode)
    {
        if (BGSTerrainManager_GetLODObjectRootForLevel((pNode->uiFlags >> 21) & 0x3fc))
            BGSTerrainManager_GetLODObjectRootForLevel((pNode->uiFlags >> 21) & 0x3fc)->AddRemove(spNode);
    }
    RemoveInstanceGroups();
    bAttached = false;
}
}   // namespace ns_BGSDistantObjectBlock_Detach

// @f4 0x1407a7ae0  shared/distantterrain/BGSDistantObjectBlock.cpp:354
namespace ns_BGSDistantObjectBlock_Attach {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& a, const T2& b) throw() : first(a), second(b) {}
    T1 first;
    T2 second;
};

class NiUpdateData
{
public:
    NiUpdateData() throw() : fTime(0.0f), pCamera(0), pVisibility(0), uiFlags(0) {}
    float fTime;
    NiCamera* pCamera;
    void* pVisibility;
    uint32_t uiFlags;
};

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);

    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03(); virtual void v04();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip();
    virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms();
    virtual void PreAttachUpdate(); virtual void PostAttachUpdate(); virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (0x1d0)
};

class NiNode : public NiAVObject
{
};


namespace BSPreCulledObjects
{
    void AddVisibilityCallBackForObj(NiAVObject* apObj, const BSTTuple<void (*)(void*, bool), void*>& arCallback);
}

class BGSTerrainManager
{
public:
    char pad00[0x28];
    uint32_t uiCurrentLevel;    // 0x28
};

class BGSTerrainNode
{
public:
    void UpdateBlockVisibility();
    uint32_t GetLODLevel() const { return (uiFlags >> 21) & 0x3fc; }

    BGSTerrainManager* pManager;    // 0x00
    char pad08[0x40 - 0x08];
    uint32_t uiFlags;               // 0x40
};

NiNode* BGSTerrainManager_GetLODObjectRootForLevel(uint32_t auiLevel);    // BGSTerrainManager::GetLODObjectRootForLevel

extern NiAVObject* BGSTerrainManager_spLODObjectRoot;
extern uint32_t uiTotalBlocksAttached;      // uiTotalBlocksAttached

class BGSDistantObjectBlock
{
public:
    void Attach();

private:
    void Prepare();
    static void UpdateInstanceBlockVisibility(void* apThis, bool abVisible);

    BGSTerrainNode* pNode;                  // 0x00
    NiPointer<NiNode> spNode;               // 0x08
    char pInstanceGroups[0x18];             // 0x10 BSTArray<unsigned int>
    bool bDoneLoading;                      // 0x28
    bool bAttached;                         // 0x29
    bool bPrepared;                         // 0x2a
};

// src: PC_PDB_2019 0x1407a7ae0
void BGSDistantObjectBlock::Attach()
{
    ScopedMemoryContext kContext(0x54);
    if (!bAttached)
    {
        BGSTerrainManager_GetLODObjectRootForLevel(pNode->GetLODLevel())->AttachChild(spNode, true);
        Prepare();
        BGSTerrainNode* pTerrainNode = pNode;
        if (pTerrainNode->GetLODLevel() == pTerrainNode->pManager->uiCurrentLevel)
            pTerrainNode->UpdateBlockVisibility();
        NiUpdateData updateData;
        BGSTerrainManager_spLODObjectRoot->Update(updateData);
        bAttached = true;
        ++uiTotalBlocksAttached;
        if (spNode)
        {
            BSTTuple<void (*)(void*, bool), void*> callback(&UpdateInstanceBlockVisibility, this);
            BSPreCulledObjects::AddVisibilityCallBackForObj(spNode, callback);
        }
    }
}
}   // namespace ns_BGSDistantObjectBlock_Attach

// @f4 0x1407a7e20  shared/distantterrain/BGSDistantObjectBlock.cpp:464
namespace ns_BGSDistantObjectBlock_UpdateToggles {
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSSubIndexTriShape;
class NiStream;
class NiCloningProcess;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
struct NiUpdateData;

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

private:
    const char* data;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* AsNode() const;
    virtual NiNode* AsNode();
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual BSTriShape* AsTriShape();
    virtual BSDynamicTriShape* AsDynamicTriShape();
    virtual BSMeshLODTriShape* AsMeshLODTriShape();
    virtual NiObject* QueryType12();
    virtual BSSubIndexTriShape* AsSubIndexTriShape();
    virtual NiObject* QueryType14();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

template <class T>
class NiPointer
{
public:
    T* get() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

class NiIntegerExtraData : public NiExtraData
{
public:
    int GetValue() const { return m_iValue; }

private:
    int m_iValue;
};




class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void ApplyTransform(const void* rotation, const void* translation, bool onLeft);
    virtual void VisitObjects(void* visitor);
    virtual void SetMaterialNeedsUpdate(bool value);
    virtual void SetDefaultMaterialNeedsUpdate(bool value);
    virtual void SetAppCulled(bool culled);

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class BSSubIndexTriShape : public NiAVObject {};


template <class T, class Allocator>
class NiTArray
{
public:
    virtual ~NiTArray();
    unsigned int GetEffectiveSize() const { return m_usESize; }
    const T& operator[](unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};

class NiNode : public NiAVObject
{
public:
    unsigned int GetChildCount() const { return m_kChildren.GetEffectiveSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren[index].get(); }

private:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};


class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    enum { kReference = 0x40, kInitiallyDisabled = 1 << 11 };
    static TESForm* GetFormByNumericID(unsigned int formID);
    unsigned char GetFormType() const { return formType; }
    bool IsDisabled() const { return (formFlags & kInitiallyDisabled) != 0; }

private:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

namespace BSCoreMessage
{
void Assert(const char* format, ...);
}


class BGSDistantObjectBlock
{
public:
    void UpdateToggles();

private:
    BGSTerrainNode* m_pTerrainNode;
    NiPointer<NiNode> m_spNode;
};

extern const char str_ToggleRefID[];  // ToggleRefID extra-data name.
extern const char str_LOD_toggle_parent_x_is_invalid_Regenerat[];  // Invalid toggle parent diagnostic.
extern const char str_LOD_toggle_parent_x_could_not_be_found_R[];  // Missing toggle parent diagnostic.

// src: PC_PDB_2019 0x1407a7e20
void BGSDistantObjectBlock::UpdateToggles()
{
    unsigned int index = 0;
    const NiNode* root = m_spNode.get();
    unsigned int count = root->GetChildCount();
    if (count) {
        do {
            BSSubIndexTriShape* mesh;
            if (index < count) {
                const NiAVObject* object = root->GetAt(index);
                mesh = object->AsNode()->GetAt(0)->AsSubIndexTriShape();
            } else {
                mesh = 0;
            }
            NiExtraData* extra = mesh->GetExtraData(BSFixedString(str_ToggleRefID));
            if (extra) {
                const unsigned int formID = static_cast<NiIntegerExtraData*>(extra)->GetValue();
                TESForm* form = TESForm::GetFormByNumericID(formID);
                if (form) {
                    if (form->GetFormType() == TESForm::kReference) {
                        const bool disabled = form->IsDisabled();
                        mesh->SetAppCulled(disabled);
                    } else {
                        BSCoreMessage::Assert(str_LOD_toggle_parent_x_is_invalid_Regenerat, formID);
                    }
                } else {
                    BSCoreMessage::Assert(str_LOD_toggle_parent_x_could_not_be_found_R, formID);
                }
            }
            root = m_spNode.get();
            ++index;
            count = root->GetChildCount();
        } while (index < count);
    }
}
}   // namespace ns_BGSDistantObjectBlock_UpdateToggles

// @f4 0x1407a8330  shared/distantterrain/BGSDistantObjectBlock.cpp:396
namespace ns_BGSDistantObjectBlock_Prepare {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned n) : previous(etMemContextS) { etMemContextS = n; }
  ~MemoryContext() { etMemContextS = previous; }
};

class NiUpdateData {
public:
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  NiCamera* camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};

class BSGeometry;
class BSShaderProperty;
class BSFadeNode;
class NiNode;

struct NiAVObjectMethods {
  const void *m00[4];
  NiNode *(*IsNode)(void *);
  const void *m05[2];
  BSFadeNode *(*IsFadeNode)(void *);
  const void *m08[5];
  BSGeometry *(*IsGeometry)(void *);
  const void *m0e[45];
  BSGeometrySegmentData *(*GetSegmentData)(void *);
};

class NiAVObject {
public:
  NiAVObjectMethods *methods;
  NiNode *IsNode() { return methods->IsNode(this); }
  BSFadeNode *IsFadeNode() { return methods->IsFadeNode(this); }
  BSGeometry *IsGeometry() { return methods->IsGeometry(this); }
  void Update(NiUpdateData &arData);
};

class NiNode : public NiAVObject {
public:
  char pad08[0x128 - 0x08];
  NiAVObject **m_pBase;
  char pad130[4];
  unsigned short m_usSize;
  unsigned short GetArrayCount() const { return m_usSize; }
  NiAVObject *GetAt(unsigned i) const { return m_pBase[i]; }
};

class BSFadeNode : public NiNode {
public:
  char pad138[0x148 - 0x138];
  unsigned uiPrepared;
};

struct BSShaderPropertyMethods {
  const void *m00[42];
  void (*SetupGeometry)(BSShaderProperty *, BSGeometry *);
  const void *m2b[13];
  NiShadeProperty *(*Clone)(BSShaderProperty *, BSGeometry *, void *, bool);
};
class BSShaderProperty {
public:
  BSShaderPropertyMethods *methods;
  void SetFlag(unsigned aiFlag, bool abSetFlag);
};

class BSGeometry : public NiAVObject {
public:
  char pad08[0x138 - 0x08];
  BSShaderProperty *pShaderProperty;
  BSGeometrySegmentData *GetSegmentData() {
    return methods->GetSegmentData(this);
  }
  void AttachProperty(NiShadeProperty *apProp);
};

class BGSTerrainNode {
public:
  char pad00[0x40];
  unsigned uiLODLevel;
};


class BGSDistantObjectBlock {
public:
  BGSTerrainNode *pNode;
  NiPointer<NiNode> spNode;
  char pInstanceGroups[0x18];
  bool bDoneLoading;
  bool bAttached;
  bool bPrepared;

  void UpdateToggles();

private:
  void Prepare();
};

// src: PC_PDB_2019 0x1407a8330
void BGSDistantObjectBlock::Prepare() {
  MemoryContext context(0x54);
  if (!bPrepared && spNode) {
    for (unsigned i = 0; i < spNode->GetArrayCount(); ++i) {
      BSFadeNode *pFade =
          i < spNode->GetArrayCount() ? spNode->GetAt(i)->IsFadeNode() : 0;
      pFade->uiPrepared = 1;
      BSGeometry *pGeom =
          i < spNode->GetArrayCount()
              ? spNode->GetAt(i)->IsNode()->GetAt(0)->IsGeometry()
              : 0;
      if (!pGeom)
        return;
      pGeom->GetSegmentData()->EnableAllSegments();
      BSShaderProperty *pShader = pGeom->pShaderProperty;
      NiShadeProperty *pClone = pShader->methods->Clone(pShader, pGeom, 0, true);
      if (pClone) {
        pShader = reinterpret_cast<BSShaderProperty *>(pClone);
        pGeom->AttachProperty(pClone);
      }
      if ((pNode->uiLODLevel & 0x7f800000) == 0x800000)
        pShader->SetFlag(9, true);
      pShader->methods->SetupGeometry(pShader, pGeom);
      NiUpdateData foo;
      pGeom->Update(foo);
      UpdateToggles();
    }
    NiUpdateData upd;
    spNode->Update(upd);
    bPrepared = true;
  }
}
}   // namespace ns_BGSDistantObjectBlock_Prepare

// @f4 0x1407ab0e0  shared/distantterrain/BGSDistantObjectBlock.h:53
namespace ns_BGSBtoDB_DBTraits_ArgsType_dtor {
// src: PC_PDB_2019 0x1407ab0e0

class BGSTerrainNode;
class NiTexture;


namespace BSTextureDB
{
struct DBTraits
{
};
} // namespace BSTextureDB

namespace BSResource
{
struct EntryBase
{

};

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <typename T>
class EntryDB;

template <typename Traits, typename DB>
struct EntryDBTraits
{
    struct CArgs
    {
    };
};

template <typename Data, typename Args>
class Entry : public EntryBase
{
};

template <typename EntryType>
class EntryQueue
{
public:
    void Push(EntryType* apEntry);

    BSSpinLock lock;
    EntryType* first;
    EntryType** tail;
};

typedef Entry<
    NiPointer<NiTexture>,
    EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs>
    TextureEntry;

struct ReleaseQueue
{
    EntryQueue<TextureEntry> queues[64];
    uint32_t uiCurQueue;

    void Push(TextureEntry* apEntry)
    {
        const uint32_t& previous = uiCurQueue + 63;
        queues[previous & 0x3f].Push(apEntry);
    }
};

template <>
class EntryDB<BSTextureDB::DBTraits>
{
public:
    uint64_t databaseState[0x80 / sizeof(uint64_t)];
    uint64_t entryCache[0x80 / sizeof(uint64_t)];
    uint64_t entryStreamer[0x22600 / sizeof(uint64_t)];
    ReleaseQueue releaseQueue;

    void Release(TextureEntry* apEntry)
    {
        if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        {
            releaseQueue.Push(apEntry);
        }
    }
};

template <typename EntryType, typename DBType>
struct RHandleType
{
    EntryType* pEntry;

    ~RHandleType();
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource
{
template <>
inline RHandleType<TextureEntry, EntryDB<BSTextureDB::DBTraits> >::~RHandleType()
{
    if (pEntry)
    {
        BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(pEntry);
    }
}
} // namespace BSResource

namespace BGSBtoDB
{
namespace DBTraits
{
class ArgsType
{
public:
    ~ArgsType();

    BGSTerrainNode* pNode;
    int iCellX;
    int iCellY;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Diffuse;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Normal;
    BSResource::RHandleType<BSResource::TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Specular;
};
} // namespace DBTraits
} // namespace BGSBtoDB


BGSBtoDB::DBTraits::ArgsType::~ArgsType()
{
}
}   // namespace ns_BGSBtoDB_DBTraits_ArgsType_dtor

// @f4 0x1407ac220  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock(void* queue);
extern void BSResource_Streamer_ScheduleRequest_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* aTable[0x400];
    uint8_t padTable[0x8000];
    uint8_t kQueue[0xa400];
    LightLock kLock;
    uint8_t padLock[0x94];
    StreamRequest* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1407ac220
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(kLock);
    bool bScheduled = false;

    for (StreamRequest* pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSDistantObjectBlock(kQueue)) {
        _mm_mfence();
        Entry* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_BGSDistantObjectBlock(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3ff);
                uint32_t slot = 0x400;
                uint32_t probes = 0x400;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3ff;
                    --probes;
                } while (slot == 0x400);
                bScheduled = true;
                StreamRequest** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock

// @f4 0x1407ac750  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSBtoDB {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

namespace BGSBtoDB {
struct DBTraits {
    struct ArgsType {
        uint64_t a[5];
        __forceinline ArgsType() { a[0]=0; a[1]=0; a[2]=0; a[3]=0; a[4]=0; }
        ~ArgsType();
    };
};
}

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        BGSBtoDB::DBTraits::ArgsType userArgs;
        BSFixedString name;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BGSDistantObjectBlock*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BGSBtoDB::DBTraits>>, 512> streamer;
    uint8_t unk101[83456 - 0x101];
    EntryBucketQueue<EntryT, 128> loadQueue;

    void EmptyLoadQueue();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits>>>::EmptyLoadQueue() {
    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits>>::CArgs ArgsT;
    ArgsT cargs;
    while (EntryT* entry = streamer.PopBestRequest(cargs)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSBtoDB

// @f4 0x1407ac940  bsresource/BSResourceEntryDB.h:768
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BGSBtoDB {
class BSFixedString {
public:
    void* pData;
    BSFixedString();
    ~BSFixedString();
};

namespace BGSBtoDB {
    struct DBTraits {
        class ArgsType {
        public:
            BGSTerrainNode* pNode;
            void* pUnk08;
            void* pUnk10;
            void* pUnk18;
            void* pUnk20;
            ArgsType() : pNode(0), pUnk08(0), pUnk10(0), pUnk18(0), pUnk20(0) {}
            ~ArgsType();
        };
    };
}

namespace BSResource {
    struct EntryBase {};
    class IEntryDB;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {
            typename D::ArgsType kArgs;
            BSFixedString strName;
        };
    };

    template <class T, class A> class Entry : public EntryBase {};

    struct EntryDBBaseUtil {
        enum TryFailAction { TFA_FAIL = 0, TFA_REQUEUE = 1 };
        static TryFailAction ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> aQueues[N];
        uint32_t uiQueueIndex;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
    };

    template <class H, uint32_t N> class Streamer;

    template <class Traits> class EntryDBBase;
}

typedef BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> > BtoTraits;
typedef BSResource::Entry<BGSDistantObjectBlock*, BtoTraits::CArgs> BtoEntry;

namespace BSResource {
    template <> class Streamer<RHandleType<BtoEntry, EntryDB<BGSBtoDB::DBTraits> >, 512> {
    public:
        uint8_t unk000[0x14500];
        BtoEntry* PopMatchingEntry(const BtoEntry* apEntry, BtoTraits::CArgs& arArgs);
    };

    template <> class EntryDBBase<BtoTraits> : public EntryDBBaseUtil {
    public:
        uint64_t unk0;
        uint64_t unk8;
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
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint8_t ECache[0x80];
        Streamer<RHandleType<BtoEntry, EntryDB<BGSBtoDB::DBTraits> >, 512> EStreamer;
        EntryBucketQueue<BtoEntry, 128> ReleaseQueue;
    protected:
        void ForceLoadEntry(BtoEntry* apEntry, IEntryDB& arIEntryDB);
    private:
        bool LoadEntryFromQueue(BtoEntry* apEntry, const BtoTraits::CArgs& arArgs, bool abFlag);
    };
}

// src: PC_PDB_2019 0x1407ac940
void BSResource::EntryDBBase<BtoTraits>::ForceLoadEntry(BtoEntry* apEntry, IEntryDB& arIEntryDB) {
    BtoTraits::CArgs cargs;
    if (EStreamer.PopMatchingEntry(apEntry, cargs)) {
        LoadEntryFromQueue(apEntry, cargs, false);
    } else if (ForceWaitAction(apEntry, arIEntryDB) == TFA_REQUEUE) {
        // The ring slot before the current one; kept as add/and like the shipped code.
        const uint64_t& ruiPrev = ReleaseQueue.uiQueueIndex + 127;
        ReleaseQueue.aQueues[ruiPrev & 127].Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BGSBtoDB

// @f4 0x1407ace30  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSBtoDB {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource


namespace BGSBtoDB {
struct DBTraits {
    typedef BGSDistantObjectBlock* DataType;
    class ArgsType {
    public:
        BGSTerrainNode* pNode;
        int32_t iCellX;
        int32_t iCellY;
        void* hDiffuse;
        void* hNormal;
        void* hSpecular;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BGSBtoDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[10400];
    EntryBucketQueue<EntryType, 128> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1407ace30
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BGSBtoDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSBtoDB

// @f4 0x1407ad1e0  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_BGSDistantObjectBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;

    inline StreamRequest* GetRight() { return pRight; }
    inline StreamRequest* GetParent() { return (StreamRequest*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest* GetLeft() { return pLeft; }
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::Entry* BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest* pReq, BSResource::CArgs* apArgs);
extern void BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest*& arpDeadHead) throw();

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x14400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1407ad1e0
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSDistantObjectBlock(this, &pdead);
            if (pReq) {
                pResult = BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(this, pReq, arArgsResult);
                if (pReq == pBestNode) {
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_BGSDistantObjectBlock

// @f4 0x1407ad370  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtoDB {
// Pops streamer requests of at least the given priority and loads them until one load fails to complete
// or the streamer has nothing left; returns whether any request was popped.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

class NiTexture;


namespace BSResource
{
    template <class T, class Args>
    class Entry
    {
    public:
        typedef Args Args_t;

        uint64_t unk00;
    };

    template <class EntryType, class DB>
    class RHandleType
    {
    public:
        typedef EntryType Entry_t;

        RHandleType() : pEntry(0) {}
        ~RHandleType();

        EntryType* pEntry;
    };

    template <class HandleType, int SIZE>
    class Streamer
    {
    public:
        typedef typename HandleType::Entry_t Entry_t;
        typedef typename Entry_t::Args_t Args_t;

        Entry_t* PopRequestIfSameOrBetter(uint32_t aPriority, Args_t& args);

        uint64_t unk00;
    };

    template <class DBTraitsType>
    class EntryDB;

    template <class DBTraitsType, class DB>
    struct EntryDBTraits
    {
        typedef DBTraitsType DBTraits;
        typedef typename DBTraitsType::Value_t Value_t;

        struct CArgs : public DBTraitsType::ArgsType
        {
            BSFixedString name;
        };

        typedef Entry<Value_t, CArgs> Entry_t;
        typedef RHandleType<Entry_t, DB> Handle_t;
    };

    struct EntryDBBaseUtil
    {
        uint64_t unk00;
        uint64_t unk08;
    };

    template <class Traits>
    struct EntryDBBase : public EntryDBBaseUtil, public Traits::DBTraits
    {
        typedef typename Traits::Entry_t Entry_t;
        typedef typename Traits::CArgs CArgs;

    protected:
        bool PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);

    private:
        bool LoadEntryFromQueue(Entry_t* entry, const CArgs& args, bool abSkipIfBusy);

    public:
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        uint64_t unk0C0;
        uint64_t unk0C8;
        uint64_t unk0D0;
        uint64_t unk0D8;
        uint64_t unk0E0;
        uint64_t unk0E8;
        uint64_t unk0F0;
        uint64_t unk0F8;
        Streamer<typename Traits::Handle_t, 512> EStreamer;  // 0x100
    };
}

namespace BSTextureDB
{
    struct DBTraits
    {
        typedef NiPointer<NiTexture> Value_t;

        class ArgsType;
    };
}

namespace BGSBtoDB
{
    typedef BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::Handle_t
        TextureHandle;

    struct DBTraits
    {
        typedef BGSDistantObjectBlock* Value_t;

        class ArgsType
        {
        public:
            ArgsType() : pNode(0), iCellX(0), iCellY(0) {}
            // src: PC_PDB_2019 0x1407ab0e0
            ~ArgsType();

            BGSTerrainNode* pNode;
            int iCellX;
            int iCellY;
            TextureHandle Diffuse;
            TextureHandle Normal;
            TextureHandle Specular;
        };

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
        uint64_t unk60;
        uint64_t unk68;
    };
}

// src: PC_PDB_2019 0x1407ad370
template <class Traits>
bool BSResource::EntryDBBase<Traits>::PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy)
{
    CArgs cargs;
    Entry_t* entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool popped = entry != 0;
    if (popped && !LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
        while ((entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs)) != 0) {
            if (LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
                break;
            }
        }
    }
    return popped;
}

template bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> > >::
    PopIfSameOrBetter(uint32_t aPriority, bool abSkipIfBusy);
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BGSBtoDB

// @f4 0x1407ad590  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSDistantObjectBlock {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;

    inline StreamRequest* GetRight() { return pRight; }
    inline StreamRequest* GetParent() { return (StreamRequest*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest* GetLeft() { return pLeft; }
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::Entry* BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest* pReq, BSResource::CArgs* apArgs);
extern void BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(void* streamer, BSResource::StreamRequest*& arpDeadHead) throw();

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x14400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1407ad590
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t aPriority, CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSDistantObjectBlock(this, &pdead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= aPriority) {
                pResult = BSResource_Streamer_AcquireEntry_BGSDistantObjectBlock(this, pReq, arArgsResult);
                if (pReq == pBestNode) {
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSDistantObjectBlock(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSDistantObjectBlock(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSDistantObjectBlock

// @f4 0x1407ad8c0  shared/distantterrain/BGSDistantObjectBlock.h:68
namespace ns_BGSBtoDB_DBTraits_ArgsType_QDiffuse {
class NiTexture : public NiObject
{
};


namespace BSResource
{
    struct EntryBase
    {
        uint64_t uiField00;
        uint32_t uiField08;
        uint32_t uiFlags;
        uint64_t uiField10;
        uint64_t uiField18;

        bool QReady() const
        {
            uint32_t uiState = uiFlags & 0x70000000u;
            return uiState == 0x30000000u || uiState == 0x40000000u;
        }
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T Data;
    };

    template <class EntryT>
    struct RHandleType
    {
        EntryT* volatile pEntry;

        bool QReady() const
        {
            EntryT* p = pEntry;
            return p && p->QReady();
        }
    };
}

namespace BGSBtoDB
{
    namespace DBTraits
    {
        class ArgsType
        {
        public:
            NiTexture* QDiffuse() const;

            void* pNode;
            int iCellX;
            int iCellY;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Diffuse;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Normal;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Specular;
        };
    }
}

// src: PC_PDB_2019 0x1407ad8c0
NiTexture* BGSBtoDB::DBTraits::ArgsType::QDiffuse() const
{
    return Diffuse.QReady() ? Diffuse.pEntry->Data : NiPointer<NiTexture>();
}
}   // namespace ns_BGSBtoDB_DBTraits_ArgsType_QDiffuse

// @f4 0x1407ada20  shared/distantterrain/BGSDistantObjectBlock.h:69
namespace ns_BGSBtoDB_DBTraits_ArgsType_QNormal {
class NiTexture : public NiObject
{
};


namespace BSResource
{
    struct EntryBase
    {
        uint64_t uiField00;
        uint32_t uiField08;
        uint32_t uiFlags;
        uint64_t uiField10;
        uint64_t uiField18;

        bool QReady() const
        {
            uint32_t uiState = uiFlags & 0x70000000u;
            return uiState == 0x30000000u || uiState == 0x40000000u;
        }
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T Data;
    };

    template <class EntryT>
    struct RHandleType
    {
        EntryT* volatile pEntry;

        bool QReady() const
        {
            EntryT* p = pEntry;
            return p && p->QReady();
        }
    };
}

namespace BGSBtoDB
{
    namespace DBTraits
    {
        class ArgsType
        {
        public:
            NiTexture* QDiffuse() const;
            NiTexture* QNormal() const;
            NiTexture* QSpecular() const;

            void* pNode;
            int iCellX;
            int iCellY;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Diffuse;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Normal;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Specular;
        };
    }
}

// src: PC_PDB_2019 0x1407ada20
NiTexture* BGSBtoDB::DBTraits::ArgsType::QNormal() const
{
    return Normal.QReady() ? Normal.pEntry->Data : NiPointer<NiTexture>();
}
}   // namespace ns_BGSBtoDB_DBTraits_ArgsType_QNormal

// @f4 0x1407adbb0  shared/distantterrain/BGSDistantObjectBlock.h:70
namespace ns_BGSBtoDB_DBTraits_ArgsType_QSpecular {
class NiTexture : public NiObject
{
};


namespace BSResource
{
    struct EntryBase
    {
        uint64_t uiField00;
        uint32_t uiField08;
        uint32_t uiFlags;
        uint64_t uiField10;
        uint64_t uiField18;

        bool QReady() const
        {
            uint32_t uiState = uiFlags & 0x70000000u;
            return uiState == 0x30000000u || uiState == 0x40000000u;
        }
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T Data;
    };

    template <class EntryT>
    struct RHandleType
    {
        EntryT* volatile pEntry;

        bool QReady() const
        {
            EntryT* p = pEntry;
            return p && p->QReady();
        }
    };
}

namespace BGSBtoDB
{
    namespace DBTraits
    {
        class ArgsType
        {
        public:
            NiTexture* QDiffuse() const;
            NiTexture* QNormal() const;
            NiTexture* QSpecular() const;

            void* pNode;
            int iCellX;
            int iCellY;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Diffuse;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Normal;
            BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture> > > Specular;
        };
    }
}

// src: PC_PDB_2019 0x1407adbb0
NiTexture* BGSBtoDB::DBTraits::ArgsType::QSpecular() const
{
    return Specular.QReady() ? Specular.pEntry->Data : NiPointer<NiTexture>();
}
}   // namespace ns_BGSBtoDB_DBTraits_ArgsType_QSpecular

// @f4 0x1407adf00  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_BGSDistantObjectBlock {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSBtoDB { struct DBTraits { struct ArgsType { uint8_t unk00[0x28]; ~ArgsType(); }; }; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSBtoDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSBtoDB::DBTraits> {
public:
    uint8_t unk00[0x14700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x2200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSBtoDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BGSBtoDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x2000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x2200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequest(ReqT* apReq);
};
}

// src: PC_PDB_2019 0x1407adf00
template <>
void BSResource::Streamer<BSResource::TargetHandle, 512>::ReleaseRequest(
    BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest* apReq)
{
    ReleaseRequestImpl(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_BGSDistantObjectBlock

// @f4 0x1407adfc0  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSBtoDB { struct DBTraits { struct ArgsType { uint8_t unk00[0x28]; ~ArgsType(); }; }; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSBtoDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSBtoDB::DBTraits> {
public:
    uint8_t unk00[0x14700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x2200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSBtoDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BGSBtoDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x2000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x2200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x1407adfc0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 512>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_BGSDistantObjectBlock

// @f4 0x1407ae7c0  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_BGSDistantObjectBlock {
namespace BSStringPool { class Entry; }

class BGSDistantObjectBlock;

namespace BGSBtoDB {
    struct DBTraits {
        // Layout unknown; only the 40-byte size is used here (the copy is out of line).
        struct ArgsType {
            unsigned long long auiUnknown[5];   // meaning unknown
        };
    };
}

class StreamBase {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            CArgs(const CArgs& arOther);

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> > BtoTraits;

    template<class Value>
    class Entry<Value, BtoTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        StreamBase* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<BGSDistantObjectBlock*, BtoTraits::CArgs>, EntryDB<BGSBtoDB::DBTraits> > ObjectHandle;

    template<>
    class __declspec(align(128)) Streamer<ObjectHandle, 512> {
    public:
        typedef StreamerTraits<ObjectHandle, 512>::StreamRequest StreamRequest;
        typedef BtoTraits::CArgs CArgs;

        bool Request(Entry<BGSDistantObjectBlock*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[1024];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 512, 0> Queue;
        CArgs CArgsA[512];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1407ae7c0
bool BSResource::Streamer<BSResource::ObjectHandle, 512>::Request(Entry<BGSDistantObjectBlock*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSResource_Streamer_Request_BGSDistantObjectBlock
