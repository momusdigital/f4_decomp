// Functions of shared/tempeffects/BSTempEffectParticle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "BSSoundHandle.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/EntryBase.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/IOTask.h"
#include "types/BSTempEffect.h"
#include "types/BGSImpactData.h"
#include "types/BGSDecalEmitter.h"
#include "types/NiNode.h"

// @f4 0x140734410  shared/tempeffects/BSTempEffectParticle.cpp:375
namespace ns_BSTempEffectParticle_dtor {
class NiNode;
class NiAVObject {
public:
  struct Operations {
    void (*Destroy)(NiAVObject *, unsigned);
    void (*DeleteThis)(NiAVObject *);
    void (*typeMethods[2])();
    NiNode *(*IsNode)(const NiAVObject *);
    void (*objectMethods[56])();
    void (*DetachChild)(NiNode *, NiAVObject *);
  } *operations;
  long m_uiRefCount;
  char objectState[28];
  NiNode *m_pkParent;
  void DecRefCount() {
    long refs = _InterlockedDecrement(&m_uiRefCount);
    if (!refs)
      operations->DeleteThis(this);
  }
};
class NiNode : public NiAVObject {};
class BGSParticleObjectCloneTask {
public:
  virtual ~BGSParticleObjectCloneTask();
  char taskState[40];
  long references;
};
template <class T> class NiPointer {
public:
  T *ptr;
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Reset() {
    T *old = ptr;
    if (old) {
      ptr = 0;
      old->DecRefCount();
    }
  }
};
template <> inline NiPointer<BGSParticleObjectCloneTask>::~NiPointer() {
  BGSParticleObjectCloneTask *task = ptr;
  if (task && !_InterlockedDecrement(&task->references))
    delete task;
}
struct ReleaseQueue {
  unsigned __int64 lock;
  EntryBase *head;
  EntryBase **tail;
};
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *apEntry);
extern void BSResource_EntryQueue_Push_NiNode(void *self, void *apEntry);
struct ModelDB {
  char resourceState[0x88700];
  struct {
    ReleaseQueue Buckets[512];
    volatile unsigned uiStep;
    void Push(EntryBase *entry, unsigned delay) {
      delay += uiStep;
      delay &= 511;
      BSResource_EntryQueue_Push_NiNode(&Buckets[delay], entry);
    }
  } ReleaseQueueData;
};
extern ModelDB *BSTSingletonSDMBase_pinstanceS_BSModelDB;
struct ModelHandleType {
  EntryBase *entry;
  ~ModelHandleType() {
    EntryBase *released = entry;
    if (released) {
      ModelDB *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
        db->ReleaseQueueData.Push(released, 511);
    }
  }
};
class BSTempEffectParticle : public BSTempEffect {
  NiPointer<NiAVObject> spParticleObject;
  NiPointer<BGSParticleObjectCloneTask> spCloneTask;
  ModelHandleType ModelHandle;
  NiPointer<NiNode> spParentNode;
  NiMatrix3 Rotation;
  NiPoint3 Position;
  float fScale;
  unsigned uiFlags;
  NiPointer<NiAVObject> spFollowObject;
  NiTransform kFollowOffset;
  BGSImpactData *pDecalImpactData;
  BGSDecalEmitter *pDecalEmitter;
  BSSoundHandle Sound1, Sound2;

public:
  virtual ~BSTempEffectParticle();
};
extern void BSTempEffectParticle_StopSounds(BSTempEffectParticle *self);
extern void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void *self, NiAVObject *ap3D);
extern bool TESObjectREFR_RemoveMasterParticleAddonNodes(NiNode *apNode);
extern void *BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

// src: PC_PDB_2019 0x140734410
BSTempEffectParticle::~BSTempEffectParticle() {
  BSTempEffectParticle_StopSounds(this);
  if (spParticleObject.ptr) {
    BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, spParticleObject.ptr);
    NiAVObject *particle = spParticleObject.ptr;
    NiNode *parent = particle->m_pkParent;
    if (parent)
      parent->operations->DetachChild(parent, particle);
    NiNode *node =
        spParticleObject.ptr->operations->IsNode(spParticleObject.ptr);
    if (node)
      TESObjectREFR_RemoveMasterParticleAddonNodes(node);
  }
  spParticleObject.Reset();
}
}   // namespace ns_BSTempEffectParticle_dtor

// @f4 0x140734b40  shared/tempeffects/BSTempEffectParticle.cpp:419
namespace ns_BSTempEffectParticle_PlaySequence {
// src: PC_PDB_2019 0x140734b40
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* pString;
};

class NiControllerSequence
{
public:
    bool Activate(char acPriority, bool abStartOver, float afWeight, float afEaseInTime, NiControllerSequence* apTimeSyncSeq, bool abTransition);
    char pad[0x4c];
    float fEndKeyTime; // +0x4c
};

class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& arName);
};



class BSTempEffectParticle : public BSTempEffect
{
public:
    NiPointer<NiObjectNET> spParticleObject; // +0x30
    void PlaySequence(const char* apcSequenceName);
};

void BSTempEffectParticle::PlaySequence(const char* apcSequenceName)
{
    if (spParticleObject)
    {
        NiControllerManager* pManager = NiControllerManager::GetNiControllerManager(spParticleObject);
        if (pManager)
        {
            NiControllerSequence* pSequence = pManager->GetSequenceByName(BSFixedString(apcSequenceName));
            if (pSequence)
            {
                pSequence->Activate(0, false, 1.0f, 0.0f, NULL, false);
                if (pSequence->fEndKeyTime > fLifetime)
                    fLifetime = pSequence->fEndKeyTime;
            }
        }
    }
}
}   // namespace ns_BSTempEffectParticle_PlaySequence

// @f4 0x140736450  bsresource/bsresourceutil.h:96
namespace ns_BSResource_Replicate_NiNode {
// addr: 0x140736450
// src: PC_PDB_2019 0x140736450
// src: public symbol name, PC_PDB_2019 0x140736450

// BSResource::Entry
struct LocalEntry
{
    uint8_t pad00[0xC];
    long iRefCount;
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LocalEntry* apEntry) throw();
void BSResource_EntryQueue_Push_NiNode(void* apThis, LocalEntry* apEntry) throw();

// BSResource::EntryQueue
struct LocalEntryQueue
{
    void* pItems[3];
    void Push(LocalEntry* apEntry) { BSResource_EntryQueue_Push_NiNode(this, apEntry); }
};

// BSResource::EntryDB for models
struct LocalEntryDB
{
    uint8_t pad00[0x88700];
    LocalEntryQueue kQueues[512];
    volatile uint32_t uiQueueIndex;
    LocalEntryQueue& GetQueue(uint32_t auiOffset)
    {
        uint32_t i = uiQueueIndex + auiOffset; return kQueues[i % 512];
    }
    void Release(LocalEntry* apEntry)
    {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        {
            GetQueue(511).Push(apEntry);
        }
    }
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// BSResource::RHandleType
class RHandle
{
public:
    RHandle() : pEntry(0) {}
    RHandle(LocalEntry* apEntry)
    {
        _InterlockedIncrement(&apEntry->iRefCount);
        pEntry = apEntry;
    }
    ~RHandle()
    {
        if (pEntry)
        {
            BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(pEntry);
        }
    }
    void Swap(RHandle& arRhs)
    {
        LocalEntry* pLhs = pEntry;
        LocalEntry* pRhs = arRhs.pEntry;
        if (pLhs != pRhs)
        {
            arRhs.pEntry = pLhs;
            pEntry = pRhs;
        }
    }
    LocalEntry* pEntry;
};

// BSResource
namespace LocalBSResource
{
    // Replicate
    void BSResource_Replicate_NiPointer(RHandle& arDest, const RHandle& arSource);
}

void LocalBSResource::BSResource_Replicate_NiPointer(RHandle& arDest, const RHandle& arSource)
{
    (arSource.pEntry ? RHandle(arSource.pEntry) : RHandle()).Swap(arDest);
}
}   // namespace ns_BSResource_Replicate_NiNode

// @f4 0x1407368e0  shared/tempeffects/BSTempEffectParticle.cpp:113



namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk00000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource {
    template <>
    inline RHandleType<ModelEntry, ModelDB>::~RHandleType() {
        ModelEntry* pEntry = this->pEntry;
        if (pEntry) {
            ModelDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
                pDB->aQueues[ruiPrev & 511].Push(pEntry);
            }
        }
    }
}


class BGSParticleObjectCloneTask : public IOTask {
public:
    virtual ~BGSParticleObjectCloneTask();

    BSResource::RHandleType<ModelEntry, ModelDB> ModelHandle;  // +0x40
    uint32_t uiFlags;                                          // +0x48
    NiPointer<NiAVObject> spClone;                             // +0x50
    uint32_t uiAdded;                                          // +0x58
};

// src: PC_PDB_2019 0x1407368e0
BGSParticleObjectCloneTask::~BGSParticleObjectCloneTask() {
}
