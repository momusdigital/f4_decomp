// Functions of bshavok/bhkRagdollPenetrationUtil in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>
#include <intrin.h>
#include "shared/hkaNpRagdollRaycastInterface.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"

// @f4 0x141db5380  bshavok/bhkRagdollPenetrationUtil.cpp:96
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_bhkRagdollPenetrationUtil_ctor {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141db5380 (function name)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_HAVOK_CONTROLLER = 0x38
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (the
// verified form of 0x141c95bc0 and 0x14031e300)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the default constructor, Clear with its
// parameter); Clear with its body as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (member, the constructor with the body of the game's own copy 0x14000d3e0)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (members, the constructor and Clear with the bodies of the game's own copies 0x1400e9b00 and
// 0x1411eb650)
class BSPrecisionTimer
{
public:
    BSPrecisionTimer() : iStartTime(0), iTargetTime(0) {}

    void Clear() { iTargetTime = 0; }

private:
    __int64 iStartTime;
    __int64 iTargetTime;
};

// src: PDB 1.10.155 (bases, members, the constructor and the virtual destructor); the world pointer and the
// collision group are not used here; a private stand-in until include/ has it
class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface, public BSIntrusiveRefCounted
{
public:
    class ConstrainedSystem;

    bhkRagdollPenetrationUtil();
    virtual ~bhkRagdollPenetrationUtil();

private:
    BSTArray<ConstrainedSystem*, BSTArrayHeapAllocator> ActiveSystems;
    uint8_t unknown028[0x8];
    BSPrecisionTimer DetectionTimer;
    uint8_t unknown040[0x4];
    unsigned int uiInitAttempts;
    bool bAttemptToInitializeNextUpdate;
};

// A ragdoll penetration helper with no constrained systems, its detection timer cleared and no initialization
// attempts yet; the systems' list is emptied in the Havok controller's memory context.
bhkRagdollPenetrationUtil::bhkRagdollPenetrationUtil()
    : uiInitAttempts(0),
      bAttemptToInitializeNextUpdate(false)
{
    AutoMemContext memContext(MC_HAVOK_CONTROLLER, false, __FILE__, __LINE__);
    ActiveSystems.Clear(true);
    DetectionTimer.Clear();
}
}   // namespace ns_bhkRagdollPenetrationUtil_ctor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141db5490  bshavok/bhkRagdollPenetrationUtil.cpp:301
namespace ns_bhkRagdollPenetrationUtil_Initialize {
struct ScopedMemoryContext {
  uint32_t saved;
  explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() { etMemContextS = saved; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  T *begin() { return static_cast<T *>(data); }
  unsigned QSize() const { return size; }
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage)
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs)
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena()
      : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0),
        uiSize(0) {}
  ~BSTObjectArena();

  bool empty() const { return uiSize == 0; }

  unsigned FindIndex(const T &value) const {
    unsigned index = 0;
    for (const_iterator it = begin(), last = end(); it != last; ++index, ++it)
      if (*it == value)
        return index;
    return ~0u;
  }

  const_iterator end() const {
    const T *pPos = pEnd;
    if (pTail &&
        reinterpret_cast<const char *>(pEnd) >=
            pTail->buffer + sizeof(pTail->buffer) &&
        pTail->pNext)
      pPos = reinterpret_cast<const T *>(pTail->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const {
    return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
  }

  template <class ArrayAllocator>
  bool CopyTo(BSTArray<T, ArrayAllocator> &arDestArray) const;

private:
  Page *AllocatePage() {
    Page *pPage = pFree;
    if (pPage)
      pFree = pPage->pNext;
    else
      pPage = static_cast<Page *>(this->Allocate(sizeof(Page)));
    if (pPage) {
      pPage->pNext = 0;
      *ppNext = pPage;
      ppNext = &pPage->pNext;
      return pPage;
    } else {
      return 0;
    }
  }

public:
  void push_back(const T &arItem) {
    if (!pTail || reinterpret_cast<char *>(pEnd) ==
                      pTail->buffer + sizeof(pTail->buffer)) {
      Page *pPage = AllocatePage();
      if (pPage)
        pTail = pPage;
      else
        pTail = 0;
      if (!pBegin)
        pBegin = reinterpret_cast<T *>(pPage);
      pEnd = reinterpret_cast<T *>(pPage);
    }
    ++uiSize;
    T *pItem = pEnd++;
    if (pItem)
      new (pItem) T(arItem);
  }

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};


class hkaSkeleton;
class bhkRagdollSystem : public NiRefObject {
public:
  const hkaSkeleton *GetSkeleton() const;
};


class hkaNpRagdollPenetrationDetector : public hkReferencedObject {
public:
  struct Setup {
    const hkaSkeleton *m_ragdollSkeleton;
    hkaNpRagdollRaycastInterface *m_raycastInterface;
    Setup();
  };
  struct Output {
    hkArray<int> m_penetrations;
  };
  enum BonePenetrationStatus { HK_NOP, HK_YESP };
  hkaNpRagdollPenetrationDetector(const Setup &setup);
  void resetBoneStates();

  Setup m_setup;
  hkUint32 m_numBonesInAabb;
  hkArray<BonePenetrationStatus> m_boneStates;
  hkBool m_ragdollIsOut;
};

extern float BSPrecisionTimer_fFrequencyMS;
class BSPrecisionTimer {
public:
  __int64 iStartTime;
  __int64 iTargetTime;
  static __int64 GetTimer();
  void Start(float afMilliseconds) {
    iStartTime = GetTimer();
    iTargetTime = static_cast<__int64>(afMilliseconds * BSPrecisionTimer_fFrequencyMS);
  }
};

extern Setting bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec;

class hknpBSWorld;
class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface {
public:
  struct ConstrainedSystem {
    NiAVObject *pRoot3d;
    NiPointer<bhkRagdollSystem> spRagdollSystem;
    hkaNpRagdollPenetrationDetector *pDetectionUtil;
    hkaNpRagdollPenetrationDetector::Output PenetratedBones;
    bool bPenetrating;

    ConstrainedSystem() : pRoot3d(0), pDetectionUtil(0), bPenetrating(true) {}
    ~ConstrainedSystem();
    void ClearRagdollBodyCollideFlags();
    static void *operator new(size_t size) {
      return MemoryManager::Instance().Allocate(size, 0, false);
    }
    static void operator delete(void *memory) {
      MemoryManager::Instance().Deallocate(memory, false);
    }
  };

  bool Initialize(NiAVObject *apRoot, int aiGroup);

  unsigned int uiRefCount;
  BSTArray<ConstrainedSystem *> ActiveSystems;
  const hknpBSWorld *pWorld;
  BSPrecisionTimer DetectionTimer;
  int iGroup;
  unsigned int uiInitAttempts;
  bool bAttemptToInitializeNextUpdate;
};

typedef BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>
    RagdollSystemArena;
typedef BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32> RootArena;
typedef BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *,
                       BSTObjectArenaScrapAlloc, 32>
    ConstrainedSystemArena;

struct RagdollSystemCollector {
  RagdollSystemArena &systemA;
  RootArena &rootA;
};
extern int BSVisit_TraverseScenegraphNPCollision_lambda_831599da(NiAVObject *apRoot,
                         const RagdollSystemCollector &arFunctor);

// src: PC_PDB_2019 0x141db5490
bool bhkRagdollPenetrationUtil::Initialize(NiAVObject *apRoot, int aiGroup) {
  ScopedMemoryContext context(0x38);
  iGroup = aiGroup;
  RagdollSystemArena systemA;
  RootArena rootA;
  RagdollSystemCollector collector = {systemA, rootA};
  BSVisit_TraverseScenegraphNPCollision_lambda_831599da(apRoot, collector);
  ConstrainedSystemArena newSystemA;
  const bool bNoSystems = systemA.empty();
  RootArena::const_iterator root = rootA.begin();
  for (RagdollSystemArena::const_iterator system = systemA.begin();
       system != systemA.end(); ++system, ++root) {
    ConstrainedSystem *pNewSystem = new ConstrainedSystem;
    pNewSystem->pRoot3d = *root;
    pNewSystem->spRagdollSystem = *system;
    newSystemA.push_back(pNewSystem);
    hkaNpRagdollPenetrationDetector::Setup setup;
    setup.m_ragdollSkeleton = (*system)->GetSkeleton();
    setup.m_raycastInterface = this;
    pNewSystem->pDetectionUtil = new hkaNpRagdollPenetrationDetector(setup);
    pNewSystem->pDetectionUtil->resetBoneStates();
    DetectionTimer.Start(bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec.uValue.f * 1000.0f);
  }
  for (unsigned i = 0; i < ActiveSystems.QSize(); ++i) {
    ConstrainedSystem **pSystems = ActiveSystems.begin();
    if (newSystemA.FindIndex(pSystems[i]) == ~0u)
      delete pSystems[i];
  }
  newSystemA.CopyTo(ActiveSystems);
  const bool bInitialized = ActiveSystems.QSize() != 0;
  bAttemptToInitializeNextUpdate = !bInitialized && bNoSystems;
  if (bAttemptToInitializeNextUpdate) {
    if (++uiInitAttempts > 5) {
      bAttemptToInitializeNextUpdate = false;
      uiInitAttempts = 0;
    }
  } else {
    uiInitAttempts = 0;
  }
  for (unsigned i = 0; i < ActiveSystems.QSize(); ++i)
    ActiveSystems[i]->ClearRagdollBodyCollideFlags();
  return bInitialized;
}
}   // namespace ns_bhkRagdollPenetrationUtil_Initialize

// @f4 0x141db5aa0  bshavok/bhkRagdollPenetrationUtil.cpp:118
namespace ns_bhkRagdollPenetrationUtil_Update {
class hknpBSWorld;
class hknpPhysicsSystem {
public:
  char systemState[0x18];
  hknpBSWorld *m_world;
  hkArray<hknpBodyId> m_bodyIds;
};
class bhkWorld {
public:
  char worldState[0x60];
  const hknpBSWorld *world;
};
class bhkPhysicsSystem {
public:
  char referencedState[0x18];
  hknpPhysicsSystem *spSystemInstance;
  hknpBSWorld *GetInstanceWorld() const { return spSystemInstance->m_world; }
  const bhkWorld *getBhkWorld() const;
  const hknpBSWorld *getWorld() const;
};
class hkaSkeleton {
public:
  char skeletonData[0x28];
  hkArray<void *> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  char referenceFloats[0x10];
  hkArray<void *> m_floatSlots;
  static int Aligned(int count) { return (count + 3) & ~3; }
  int GetPoseSize() const {
    return Aligned(m_bones.getSize()) * 100 +
           Aligned(m_floatSlots.getSize()) * 4;
  }
};
class hkaPose {
public:
  const hkaSkeleton *m_skeleton;
  hkArray<hkQsTransformf> m_localPose, m_modelPose;
  hkArray<unsigned> m_boneFlags;
  hkBool m_modelInSync, m_localInSync;
  hkArray<float> m_floatSlotValues;
  hkaPose(const hkaSkeleton *skel, void *buffer)
      : m_skeleton(skel),
        m_localPose((hkQsTransformf *)buffer, skel->m_bones.getSize(),
                    skel->m_bones.getSize()),
        m_modelPose(m_localPose.begin() + skel->m_bones.getSize(),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_boneFlags((unsigned *)(m_modelPose.begin() + skel->m_bones.getSize()),
                    skel->m_bones.getSize(), skel->m_bones.getSize()),
        m_modelInSync(false), m_localInSync(false),
        m_floatSlotValues(
            (float *)(m_boneFlags.begin() + skel->m_bones.getSize()),
            skel->m_floatSlots.getSize(),
            hkaSkeleton::Aligned(skel->m_floatSlots.getSize())) {
    setPoseLocalSpace(skel->m_referencePose);
  }
  void setPoseLocalSpace(const hkArrayBase<hkQsTransformf> &);
  ~hkaPose();
};
class bhkRagdollSystem : public bhkPhysicsSystem {
public:
  const hkaSkeleton *GetSkeleton() const;
  bool GetPoseWorldSpace(hkaPose &) const;
};
class bhkNPCollisionObject;
extern bhkNPCollisionObject *bhkNPCollisionObject_Getbhk_hknpBSWorld(const hknpBSWorld *,
                                           const hknpBodyId &);
extern bool bhkNPCollisionObject_IsBodyStaticOrKeyframed(const bhkNPCollisionObject *);
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_markForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
struct WorldLock {
  enum Mode { Read, Write, Disabled };
  const hknpBSWorld *world;
  Mode mode;
  WorldLock(const bhkWorld *owner, Mode requested) : mode(requested) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->world : 0;
      if (world) {
        if (requested == Read)
          hknpBSWorld_markForRead(world);
        else
          hknpBSWorld_markForWrite(world);
      }
    } else {
      mode = Disabled;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
class hkaNpRagdollPenetrationDetector {
public:
  struct Output {
    hkArray<int> hits;
  };
  char settings[0x28];
  enum BonePenetrationStatus { Clear, Penetrating };
  hkArray<BonePenetrationStatus> m_boneStates;
  const hkArray<BonePenetrationStatus> &getBoneStates() const {
    return m_boneStates;
  }
  void resetBoneStates();
  hkBool detectPenetration(const hkaPose &, Output &);
};
class BSPrecisionTimer {
public:
  __int64 iStartTime, iTargetTime;
  static __int64 GetTimer();
  __int64 Remaining() const {
    const __int64 now = GetTimer();
    return (iTargetTime - now) + iStartTime;
  }
};
extern float BSPrecisionTimer_fFrequencyMSRecip;
class bhkRagdollPenetrationUtil {
public:
  struct ConstrainedSystem {
    void *pRoot3d;
    NiPointer<bhkRagdollSystem> spRagdollSystem;
    hkaNpRagdollPenetrationDetector *pDetectionUtil;
    hkaNpRagdollPenetrationDetector::Output PenetratedBones;
    bool bPenetrating;
    void ClearRagdollBodyCollideFlags();
  };
  void *raycastInterface;
  unsigned references;
  struct Systems : BSTArrayHeapAllocator, BSTArrayBase {
    ConstrainedSystem *&operator[](unsigned index) const {
      return static_cast<ConstrainedSystem **>(data)[index];
    }
  } ActiveSystems;
  const hknpBSWorld *pWorld;
  BSPrecisionTimer DetectionTimer;
  int iGroup;
  unsigned uiInitAttempts;
  bool bAttemptToInitializeNextUpdate;
  void Clear();
  void Update();
};
struct PoseVisitor {
  const hkaSkeleton *&skeleton;
  hkaPose &pose;
};
struct PenetrationVisitor {
  const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus> &states;
  bhkRagdollPenetrationUtil *owner;
  unsigned &index;
  const hknpBSWorld *&world;
};
extern void bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_b0ca7cc4(bhkRagdollSystem *, bool,
                          const PoseVisitor &);
extern void bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_058319d3(bhkRagdollSystem *, bool,
                          const PenetrationVisitor &);

static __forceinline void UpdateBoneCollisions(bhkRagdollSystem *system, const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus> &states, bhkRagdollPenetrationUtil *owner, unsigned &ui, const hknpBSWorld *&pnpWorld) {
  PenetrationVisitor update = {states, owner, ui, pnpWorld};
  bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_058319d3(system, false, update);
}

// src: PC_PDB_2019 0x141db5aa0
void bhkRagdollPenetrationUtil::Update() {
  if (!ActiveSystems.size)
    return;
  if (DetectionTimer.Remaining() * BSPrecisionTimer_fFrequencyMSRecip > 0.0f) {
    for (unsigned ui = 0; ui < ActiveSystems.size; ++ui) {
      bool isStatic = false;
      bhkRagdollSystem *system = ActiveSystems[ui]->spRagdollSystem;
      hknpPhysicsSystem *instance = system->spSystemInstance;
      if (instance) {
        int keepGoing = 1;
        for (int i = 0; i < instance->m_bodyIds.getSize() && keepGoing == 1;
             ++i) {
          bhkNPCollisionObject *obj =
              bhkNPCollisionObject_Getbhk_hknpBSWorld(system->GetInstanceWorld(), instance->m_bodyIds[i]);
          if (obj) {
            isStatic = bhkNPCollisionObject_IsBodyStaticOrKeyframed(obj);
            keepGoing = !isStatic;
          }
        }
      }
      if (ActiveSystems[ui]->spRagdollSystem->getBhkWorld() && !isStatic &&
          ActiveSystems[ui]->bPenetrating) {
        ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
        const hkaSkeleton *pragdollSkeleton =
            ActiveSystems[ui]->spRagdollSystem->GetSkeleton();
        MemoryManager::AutoScrapBuffer scrapBuff(
            pragdollSkeleton->GetPoseSize(), 16);
        hkaPose ragdollPoseWS(pragdollSkeleton, scrapBuff.pPtr);
        ActiveSystems[ui]->spRagdollSystem->GetPoseWorldSpace(ragdollPoseWS);
        PoseVisitor buildPose = {pragdollSkeleton, ragdollPoseWS};
        bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_b0ca7cc4(ActiveSystems[ui]->spRagdollSystem, false, buildPose);
        const bool wasPenetrating = ActiveSystems[ui]->bPenetrating;
        {
          WorldLock lock(ActiveSystems[ui]->spRagdollSystem->getBhkWorld(),
                         WorldLock::Read);
          pWorld = ActiveSystems[ui]->spRagdollSystem->getWorld();
          ActiveSystems[ui]->bPenetrating =
              ActiveSystems[ui]->pDetectionUtil->detectPenetration(
                  ragdollPoseWS, ActiveSystems[ui]->PenetratedBones);
          pWorld = 0;
        }
        const hknpBSWorld *pnpWorld =
            ActiveSystems[ui]->spRagdollSystem->getWorld();
        if (ActiveSystems[ui]->bPenetrating) {
          const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>
              &states = ActiveSystems[ui]->pDetectionUtil->getBoneStates();
          WorldLock lock(ActiveSystems[ui]->spRagdollSystem->getBhkWorld(),
                         WorldLock::Write);
          UpdateBoneCollisions(ActiveSystems[ui]->spRagdollSystem, states, this, ui, pnpWorld);
        } else if (wasPenetrating) {
          ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
          ActiveSystems[ui]->ClearRagdollBodyCollideFlags();
        }
      } else if (ActiveSystems[ui]->spRagdollSystem->getWorld())
        ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
    }
  } else {
    for (unsigned ui = 0; ui < ActiveSystems.size; ++ui) {
      ActiveSystems[ui]->pDetectionUtil->resetBoneStates();
      ActiveSystems[ui]->ClearRagdollBodyCollideFlags();
    }
    Clear();
    iGroup = 0;
    uiInitAttempts = 0;
    bAttemptToInitializeNextUpdate = false;
  }
}
}   // namespace ns_bhkRagdollPenetrationUtil_Update

// @f4 0x141db6240  bshavok/bhkRagdollPenetrationUtil.cpp:483
namespace ns_bhkRagdollPenetrationUtil_Clear {
// src: PC_PDB_2019 0x141db6240

extern "C" __declspec(thread) int etMemContextS;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iOld; }
    int iOld;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t GetSize() const { return size; }
    void Clear()
    {
        if (data)
        {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
    }
};

class BSPrecisionTimer
{
public:
    void Reset() { uiElapsed = 0; }
    unsigned __int64 uiStart;
    unsigned __int64 uiElapsed;
};

class hknpBSWorld;

class bhkRagdollPenetrationUtil
{
public:
    class ConstrainedSystem
    {
    public:
        ~ConstrainedSystem();
        void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    };

    void Clear();

    void* vtable;
    unsigned int uiRefCount;
    BSTArray<ConstrainedSystem*> ActiveSystems;
    const hknpBSWorld* pWorld;
    BSPrecisionTimer DetectionTimer;
    int iGroup;
    unsigned int uiInitAttempts;
    bool bAttemptToInitializeNextUpdate;
};

void bhkRagdollPenetrationUtil::Clear()
{
    MemoryContextScope context(0x38);
    for (uint32_t i = 0; i < ActiveSystems.GetSize(); ++i)
    {
        delete ActiveSystems[i];
    }
    ActiveSystems.Clear();
    DetectionTimer.Reset();
}
}   // namespace ns_bhkRagdollPenetrationUtil_Clear

// @f4 0x141db6350  bshavok/bhkRagdollPenetrationUtil.cpp:66
namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_dtor {
// Marker slot in the Havok thread-local block.
extern __declspec(thread) unsigned int etMemContextS;

extern "C" void hkaNpRagdollPenetrationDetector_Output_dtor(void*);

struct TlsMarker {
    unsigned int saved;
    TlsMarker() : saved(etMemContextS) { etMemContextS = 0x38; }
    ~TlsMarker() { etMemContextS = saved; }
};

struct hkaNpRagdollPenetrationDetector {
    void** m_vtable;
    unsigned int m_memSizeAndRefCount;
};

struct bhkRagdollSystem {
    void** m_vtable;
    volatile long m_refCount;
};

struct PenetrationOutput {
    void* unk00;
    void* unk08;
};

namespace bhkRagdollPenetrationUtil {

struct ConstrainedSystem {
    void* pRoot3d;
    bhkRagdollSystem* spRagdollSystem;
    hkaNpRagdollPenetrationDetector* pDetectionUtil;
    PenetrationOutput PenetratedBones;
    bool bPenetrating;

    ~ConstrainedSystem();
};

// src: PC_PDB_2019 0x141db6350
ConstrainedSystem::~ConstrainedSystem()
{
    {
        TlsMarker marker;

        hkaNpRagdollPenetrationDetector* detector = pDetectionUtil;
        if (detector != nullptr && (unsigned short)(detector->m_memSizeAndRefCount >> 16) != 0)
        {
            while (true)
            {
                unsigned int oldCount = detector->m_memSizeAndRefCount;
                unsigned int diff = (oldCount - 1) ^ oldCount;
                unsigned int newCount = (diff & 0xffffu) ^ oldCount;
                if (_InterlockedCompareExchange((long*)&detector->m_memSizeAndRefCount,
                                                (long)newCount,
                                                (long)oldCount) == (long)oldCount)
                {
                    if ((unsigned short)newCount == 0)
                        ((void (*)(hkaNpRagdollPenetrationDetector*))detector->m_vtable[3])(detector);
                    break;
                }
            }
        }
    }

    hkaNpRagdollPenetrationDetector_Output_dtor(&PenetratedBones);

    bhkRagdollSystem* system = spRagdollSystem;
    if (system != nullptr)
    {
        long newRefCount = _InterlockedDecrement(&system->m_refCount);
        if (newRefCount == 0)
            ((void (*)(bhkRagdollSystem*))system->m_vtable[1])(system);
    }
}

}
}   // namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_dtor

// @f4 0x141db6400  bshavok/bhkRagdollPenetrationUtil.cpp:77
namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_ClearRagdollBodyCollideFlags {

class hkaNpRagdollPenetrationDetector;

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

// stand-in for the captureless lambda passed (as a temporary) to bhkPhysicsSystem::ForEachBody
struct ClearCollideFlagsFunctor
{
    ClearCollideFlagsFunctor() {}
};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;                    // src: PC_PDB_2019 0x141d83de0
    void ForEachBody(const ClearCollideFlagsFunctor& arFunc);    // ForEachBody<lambda>
};

class bhkRagdollSystem : public bhkPhysicsSystem
{
};

namespace bhkRagdollPenetrationUtil
{
    struct hkaNpRagdollPenetrationDetectorOutput
    {
        unsigned char data[0x10];
    };

    struct ConstrainedSystem
    {
        NiAVObject* pRoot3d;                                  // 00
        NiPointer<bhkRagdollSystem> spRagdollSystem;          // 08
        hkaNpRagdollPenetrationDetector* pDetectionUtil;      // 10
        hkaNpRagdollPenetrationDetectorOutput PenetratedBones; // 18
        bool bPenetrating;                                    // 28

        void ClearRagdollBodyCollideFlags();
    };

    // src: PC_PDB_2019 0x141db6400
    void ConstrainedSystem::ClearRagdollBodyCollideFlags()
    {
        if (spRagdollSystem)
        {
            bhkWorldLock lock(const_cast<hknpBSWorld*>(spRagdollSystem->getWorld()), bhkWorldLock::kWrite);
            spRagdollSystem->ForEachBody(ClearCollideFlagsFunctor());
        }
    }
}
}   // namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_ClearRagdollBodyCollideFlags
