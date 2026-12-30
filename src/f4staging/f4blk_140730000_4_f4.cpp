// src/f4staging/f4blk_140730000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140734410
namespace f4m_140734410 {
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
struct EntryBase;
struct ReleaseQueue {
  unsigned __int64 lock;
  EntryBase *head;
  EntryBase **tail;
};
extern bool FUN_141b6e100(void *apEntry);
extern void FUN_14000e6f0(void *self, void *apEntry);
struct ModelDB {
  char resourceState[0x88700];
  struct {
    ReleaseQueue Buckets[512];
    volatile unsigned uiStep;
    void Push(EntryBase *entry, unsigned delay) {
      delay += uiStep;
      delay &= 511;
      FUN_14000e6f0(&Buckets[delay], entry);
    }
  } ReleaseQueueData;
};
extern ModelDB *DAT_1458cd0a0;
struct ModelHandleType {
  EntryBase *entry;
  ~ModelHandleType() {
    EntryBase *released = entry;
    if (released) {
      ModelDB *db = DAT_1458cd0a0;
      if (FUN_141b6e100(released))
        db->ReleaseQueueData.Push(released, 511);
    }
  }
};
class BSTempEffect {
public:
  virtual ~BSTempEffect();
  char effectState[40];
};
struct __declspec(align(16)) NiMatrix3 {
  float m_pEntry[3][4];
};
struct NiTransform {
  NiMatrix3 rotation;
  NiPoint3 translation;
  float scale;
};
class BGSImpactData;
class BGSDecalEmitter;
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
extern void FUN_140734d70(BSTempEffectParticle *self);
extern void FUN_1427af590(void *self, NiAVObject *ap3D);
extern bool FUN_1403f6440(NiNode *apNode);
extern void *DAT_1458d0aa8;

// src: PC_PDB_2019 0x140734410
BSTempEffectParticle::~BSTempEffectParticle() {
  FUN_140734d70(this);
  if (spParticleObject.ptr) {
    FUN_1427af590(DAT_1458d0aa8, spParticleObject.ptr);
    NiAVObject *particle = spParticleObject.ptr;
    NiNode *parent = particle->m_pkParent;
    if (parent)
      parent->operations->DetachChild(parent, particle);
    NiNode *node =
        spParticleObject.ptr->operations->IsNode(spParticleObject.ptr);
    if (node)
      FUN_1403f6440(node);
  }
  spParticleObject.Reset();
}
}   // namespace f4m_140734410

// @f4 0x140734b40
namespace f4m_140734b40 {
// src: PC_PDB_2019 0x140734b40
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* pString;
};

class NiObjectNET;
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

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    char pad08[0x08];
    float fLifetime; // +0x10
    char pad14[0x1c];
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
}   // namespace f4m_140734b40
