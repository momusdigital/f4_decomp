// Functions of game/ai/animation/BGSAnimationSystemUtils in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include "Actor.h"
#include <string.h>
#include "TESForm.h"
#include "types/TESRace.h"
#include "types/BGSBehaviorRootData.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "NiPoint3A.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "OBJ_REFR.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/BGSLocation.h"
#include "shared/NiTFlags.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "types/BGSKeyword.h"
#include "types/ScrapHeap.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/NiCamera.h"
#include "types/BGSAction.h"

// @f4 0x140f90350  game/ai/animation/BGSAnimationSystemUtils.cpp:192
namespace ns_BGSAnimationSystemUtils_InitSDM {
class BSFixedString;
namespace AnimationEventHandlers { void InitSDM(); }
namespace BSAnimationGraphVariableCacheNS { void InitSDM(BSFixedString const *, unsigned int); }
namespace BGSAnimationSystemUtils { void InitSDM(); }

extern uint8_t BSRagdollDriverInterface_vftable;
extern int64_t BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;
extern int64_t BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
extern int64_t BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface;
extern int64_t BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface;
extern int64_t BSTSingletonSDMBase_pinstanceS_BSResponse;
extern int64_t BSTSingletonSDMBase_pinstanceS_AnimationGraph;
extern uint8_t AnimationVariableIDNames_BGSAnimationSystemUtils;
extern int64_t BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface;
extern int64_t BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileManagerSingleton;
extern uint8_t BSTSingletonSDMOpStaticBuffer_AnimationGraph_QBuffer_cBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSDirectAtModifierInterface;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSAlignBoneModifierInterface;
extern uint8_t BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSPassByTargetTriggerModifierInterface;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSRagdollContactListenerModifierInterface;
extern const void *BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSResponse;
extern uint8_t * BSIRagdollDriverSingleton_pInstanceS;
extern int64_t BSIAlignBoneModifierSingleton_pInstanceS;
extern int64_t BSILookAtModifierSingleton_pInstanceS;
extern int64_t IAnimationClipLoaderSingleton_pInstance;
extern int64_t BSIDirectAtModifierSingleton_pInstanceS;
extern int64_t BSIPassByTargetTriggerModifierSingleton_pInstanceS;
extern int64_t BSIRagdollContactListenerModifierSingleton_pInstanceS;
extern __declspec(thread) uint32_t etMemContextS;
int64_t BSAlignBoneModifierInterface_ctor(uint8_t *);
int64_t BSLookAtModifierInterface_ctor(uint8_t *);

int64_t AnimationGraph_ctor(uint8_t *);
int64_t BSTObjectDictionary_ctor(uint8_t *);
void BSTSingletonSDMBase_InitSDM_IHandlerFunctor();
int64_t BSDirectAtModifierInterface_ctor(uint8_t *);
int64_t BSPassByTargetTriggerModifierInterface_ctor(uint8_t *);
int64_t BSRagdollContactListenerModifierInterface_ctor(uint8_t *);
int64_t AnimationFileManagerSingleton_ctor(uint8_t *);
uint8_t BSIRagdollDriverSingleton_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x140f90350
void BGSAnimationSystemUtils::InitSDM()
{
    MemoryContextScope ctx(0x73);
    if (BSTSingletonSDMBase_pinstanceS_AnimationGraph == 0) {
        BSTSingletonSDMBase_pinstanceS_AnimationGraph = AnimationGraph_ctor((uint8_t *)&BSTSingletonSDMOpStaticBuffer_AnimationGraph_QBuffer_cBuffer);
    }
    BSTSingletonSDMBase_InitSDM_IHandlerFunctor();
    AnimationEventHandlers::InitSDM();
    if (BSTSingletonSDMBase_pinstanceS_BSResponse == 0) {
        BSTSingletonSDMBase_pinstanceS_BSResponse = BSTObjectDictionary_ctor ((uint8_t *)&BSTSingletonSDMOpStaticBuffer_cBuffer_BSResponse);
    }
    if (BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface == 0) {
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface = BSDirectAtModifierInterface_ctor((uint8_t *)&BSTSingletonSDMOpStaticBuffer_cBuffer_BSDirectAtModifierInterface);
    }
    BSIDirectAtModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface;
    if (BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface == 0) {
        BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface = BSAlignBoneModifierInterface_ctor((uint8_t *)&BSTSingletonSDMOpStaticBuffer_cBuffer_BSAlignBoneModifierInterface);
    }
    BSIAlignBoneModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface;
    if (BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface == 0) {
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface = BSLookAtModifierInterface_ctor((uint8_t *)&BSTSingletonSDMOpStaticBuffer_BSLookAtModifierInterface_QBuffer_cBuffer);
    }
    BSILookAtModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface;
    if (BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface == 0) {
        BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface = BSPassByTargetTriggerModifierInterface_ctor ((uint8_t *)&BSTSingletonSDMOpStaticBuffer_cBuffer_BSPassByTargetTriggerModifierInterface);
    }
    BSIPassByTargetTriggerModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface;
    if (BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface == 0) {
        BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface = BSRagdollContactListenerModifierInterface_ctor ((uint8_t *)&BSTSingletonSDMOpStaticBuffer_cBuffer_BSRagdollContactListenerModifierInterface);
    }
    BSIRagdollContactListenerModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSRagdollContactListenerModifierInterface;
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton == 0) {
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton = AnimationFileManagerSingleton_ctor((uint8_t *)&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationFileManagerSingleton);
    }
    IAnimationClipLoaderSingleton_pInstance = BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
    BSAnimationGraphVariableCacheNS::InitSDM((BSFixedString const *)((uint8_t *)&AnimationVariableIDNames_BGSAnimationSystemUtils), 0x24);
    if (BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface == (uint8_t *)0x0) {
        BSIRagdollDriverSingleton_ctor((uint8_t *)&BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface = (uint8_t *)&BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer;
        BSTSingletonSDMOpStaticBuffer_BSRagdollDriverInterface_QBuffer_cBuffer = &BSRagdollDriverInterface_vftable;
    }
    BSIRagdollDriverSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;
}
}   // namespace ns_BGSAnimationSystemUtils_InitSDM

// @f4 0x140f90520  game/ai/animation/BGSAnimationSystemUtils.cpp:210
namespace ns_BGSAnimationSystemUtils_KillSDM {
extern __declspec(thread) uint32_t etMemContextS;

// The memory context this thread files its allocations under.  src: PC_PDB_2019 (enum name)
enum MEM_CONTEXT
{
    MC_UNK_73 = 0x73
};

// Files the thread's allocations under one memory context for the life of the scope.  src: PC_PDB_2019 (class name)
class AutoMemContext
{
public:
    // src: PC_PDB_2019 0x1400078e0
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

// src: PC_PDB_2019 (class name)
class AnimationGraph {
public:
    ~AnimationGraph();   // 0x140f8c390
};

// src: PC_PDB_2019 (class name)
class BSRagdollContactListenerModifierInterface {
public:
    static void KillSDM();   // 0x140f9bd00
};

// src: PC_PDB_2019 (class name)
class AnimationFileManagerSingleton {
public:
    static void KillSDM();   // 0x1416a6660
};

// A polymorphic animation-system singleton whose class is not known yet.
class UnkAnimationSingleton {
public:
    virtual ~UnkAnimationSingleton();
};

extern AnimationGraph* BSTSingletonSDMBase_pinstanceS_AnimationGraph;
extern UnkAnimationSingleton* BSTSingletonSDMBase_pinstanceS_IHandlerFunctor;
extern UnkAnimationSingleton* BSTSingletonSDMBase_pinstanceS_BSResponse;
extern UnkAnimationSingleton* BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface;
extern UnkAnimationSingleton* BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface;
extern UnkAnimationSingleton* BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface;
extern UnkAnimationSingleton* BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface;
extern UnkAnimationSingleton* BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface;
extern void* BSIDirectAtModifierSingleton_pInstanceS;
extern void* BSIAlignBoneModifierSingleton_pInstanceS;
extern void* BSILookAtModifierSingleton_pInstanceS;
extern void* BSIPassByTargetTriggerModifierSingleton_pInstanceS;
extern void* BSIRagdollDriverSingleton_pInstanceS;

namespace BGSAnimationSystemUtils {

// Tears down the animation system's singletons.
// src: PC_PDB_2019 0x140f90520
void KillSDM()
{
    AutoMemContext context(MC_UNK_73, false, 0, 0);

    if (BSTSingletonSDMBase_pinstanceS_AnimationGraph) {
        BSTSingletonSDMBase_pinstanceS_AnimationGraph->~AnimationGraph();
        BSTSingletonSDMBase_pinstanceS_AnimationGraph = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_IHandlerFunctor) {
        BSTSingletonSDMBase_pinstanceS_IHandlerFunctor->~UnkAnimationSingleton();
        BSTSingletonSDMBase_pinstanceS_IHandlerFunctor = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BSResponse) {
        BSTSingletonSDMBase_pinstanceS_BSResponse->~UnkAnimationSingleton();
        BSTSingletonSDMBase_pinstanceS_BSResponse = 0;
    }
    BSIDirectAtModifierSingleton_pInstanceS = 0;
    if (BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface) {
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface->~UnkAnimationSingleton();
        BSTSingletonSDMBase_pinstanceS_BSDirectAtModifierInterface = 0;
    }
    BSIAlignBoneModifierSingleton_pInstanceS = 0;
    if (BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface) {
        BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface->~UnkAnimationSingleton();
        BSTSingletonSDMBase_pinstanceS_BSAlignBoneModifierInterface = 0;
    }
    BSILookAtModifierSingleton_pInstanceS = 0;
    if (BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface) {
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface->~UnkAnimationSingleton();
        BSTSingletonSDMBase_pinstanceS_BSLookAtModifierInterface = 0;
    }
    BSIPassByTargetTriggerModifierSingleton_pInstanceS = 0;
    if (BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface) {
        BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface->~UnkAnimationSingleton();
        BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface = 0;
    }
    BSRagdollContactListenerModifierInterface::KillSDM();
    AnimationFileManagerSingleton::KillSDM();
    BSIRagdollDriverSingleton_pInstanceS = 0;
    if (BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface) {
        BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface->~UnkAnimationSingleton();
        BSTSingletonSDMBase_pinstanceS_BSRagdollDriverInterface = 0;
    }

}

}  // namespace BGSAnimationSystemUtils
}   // namespace ns_BGSAnimationSystemUtils_KillSDM

// @f4 0x140f90690  game/ai/animation/BGSAnimationSystemUtils.cpp:242
namespace ns_BGSAnimationSystemUtils_SaveActiveDynamicIdlesForActor {
class BSFixedString {
public:
  const char *pData;
  BSFixedString();
  ~BSFixedString();
  const char *QString() const;
};
class ScrapHeap;
class BSTObjectArenaScrapAllocBase {
public:
  ScrapHeap* pScrapHeap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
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

  unsigned size() const { return uiSize; }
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

private:
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned uiSize;
};
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>
    FilenameArena;

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long uiRefCount;
};
template <class T> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *pOld = pObject;
    if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
      delete pOld;
  }
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationStateImpl(bool);
  virtual bool GetAnimationGraphManagerImpl(
      BSTSmartPointer<BSAnimationGraphManager> &) const;
};
class Actor {
public:
  char pad0[0x48];
  IAnimationGraphManagerHolder animationGraphManagerHolder;
};
class BGSSaveGameBuffer {
public:
  void SaveString(const char *apString, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned, unsigned);
  template <class T> void Write(T aValue) {
    unsigned uiEnd = uiBufferPosition + sizeof(T);
    if (uiEnd > uiBufferSize)
      ExpandBuffer(uiEnd);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = uiEnd;
  }
  template <class T> void SaveData(const T *apData, unsigned auiSize) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), 0);
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  void *pVtable;
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};

struct SaveActiveIdles {
  BSFixedString *pProjectName;
  FilenameArena *pFilenames;
};
struct SaveActiveIdlesVisitor {
  SaveActiveIdles *pFunctor;
};
extern void BSAnimationGraphManager_VisitActiveGraph_lambda_27d4e7fb(BSAnimationGraphManager *,
                          SaveActiveIdlesVisitor &);

namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f90690
void SaveActiveDynamicIdlesForActor(const Actor &arActorC,
                                    BGSSaveGameBuffer *apSaveGameBuffer) {
  BSTSmartPointer<BSAnimationGraphManager> spmanager;
  FilenameArena dynamicFilenameA;
  BSFixedString projectName;
  if (arActorC.animationGraphManagerHolder.GetAnimationGraphManagerImpl(
          spmanager)) {
    SaveActiveIdles saveActiveIdles = {&projectName, &dynamicFilenameA};
    SaveActiveIdlesVisitor myhkbVisitor = {&saveActiveIdles};
    BSAnimationGraphManager_VisitActiveGraph_lambda_27d4e7fb(spmanager.pObject, myhkbVisitor);
  }
  apSaveGameBuffer->SaveString(projectName.QString(), 0);
  unsigned uinumIdle = dynamicFilenameA.size();
  apSaveGameBuffer->SaveData(&uinumIdle, 4);
  for (FilenameArena::const_iterator it = dynamicFilenameA.begin(),
                                     last = dynamicFilenameA.end();
       it != last; ++it)
    apSaveGameBuffer->SaveString((*it).QString(), 0);
}
} // namespace BGSAnimationSystemUtils
}   // namespace ns_BGSAnimationSystemUtils_SaveActiveDynamicIdlesForActor

// @f4 0x140f90cc0  game/ai/animation/BGSAnimationSystemUtils.cpp:320
namespace ns_BGSAnimationSystemUtils_SaveUnrecoverableSubgraphsForActor {
class AIProcess;



template <class T, class Alloc, uint32_t N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T Items[N];
        Page* pNext;
    };

    BSTObjectArena() :
        pHead(nullptr),
        ppTail(&pHead),
        pCurr(nullptr),
        pAvail(nullptr),
        pCurrAddPos(nullptr),
        pCurrHeadPos(nullptr),
        Size(0)
    {
    }
    ~BSTObjectArena();

    Page* pHead;          // +0x08
    Page** ppTail;        // +0x10
    Page* pCurr;          // +0x18
    Page* pAvail;         // +0x20
    T* pCurrAddPos;       // +0x28
    T* pCurrHeadPos;      // +0x30
    uint32_t Size;        // +0x38
};

typedef BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32> BehaviorRootArena;

class AIProcess
{
public:
    bool GetActiveButReleasedRootData(BehaviorRootArena& arRootDataA) const;
    bool GetLoadedButToBeReplacedRootData(BehaviorRootArena& arRootDataA) const;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const unsigned* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            unsigned uiValue = *apValues;
            unsigned uiEnd = iBufferPosition + sizeof(uiValue);
            if (uiEnd > iBufferSize)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned*>(Buffer + iBufferPosition) = uiValue;
            iBufferPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);

    unsigned char* Buffer;      // +0x08, pdb type BGSSaveLoadBuffer
    unsigned iBufferSize;       // +0x10
    unsigned iBufferPosition;   // +0x14
};

// The layouts of TESForm, TESObjectREFR and Actor (up to +300) are as in the
// other functions of this project; members not marked are reasoned names.
class TESBoundObject;
class TESFileArray;



template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};








class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class BGSInventoryList;


class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholder slots 0x250 to 0x480 (not used here).
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260();
    virtual void UnknownVirtual268(); virtual void UnknownVirtual270(); virtual void UnknownVirtual278();
    virtual void UnknownVirtual280(); virtual void UnknownVirtual288(); virtual void UnknownVirtual290();
    virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8(); virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8(); virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320();
    virtual void UnknownVirtual328(); virtual void UnknownVirtual330(); virtual void UnknownVirtual338();
    virtual void UnknownVirtual340(); virtual void UnknownVirtual348(); virtual void UnknownVirtual350();
    virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380();
    virtual void UnknownVirtual388(); virtual void UnknownVirtual390(); virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8(); virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8(); virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400(); virtual void UnknownVirtual408(); virtual void UnknownVirtual410();
    virtual void UnknownVirtual418(); virtual void UnknownVirtual420(); virtual void UnknownVirtual428();
    virtual void UnknownVirtual430(); virtual void UnknownVirtual438(); virtual void UnknownVirtual440();
    virtual void UnknownVirtual448(); virtual void UnknownVirtual450(); virtual void UnknownVirtual458();
    virtual void UnknownVirtual460(); virtual void UnknownVirtual468(); virtual void UnknownVirtual470();
    virtual void UnknownVirtual478(); virtual void UnknownVirtual480();
    // Name reasoned: the base version returns the race of the NPC base object,
    // the Actor version first checks the power armor race.
    virtual TESRace* GetVisualsRace() const;

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};




class bhkNonSupportContactEvent;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;


class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};


// Capture block of the two save lambdas in the source (buffer by reference, race by
// value); the type name is a guess, the callees are the arena ForEach instantiations.
struct SaveSubgraphsFunctor
{
    SaveSubgraphsFunctor(BGSSaveGameBuffer*& arpSaveGameBuffer, const TESRace* apRace) :
        ppSaveGameBuffer(&arpSaveGameBuffer),
        pRace(apRace)
    {
    }

    BGSSaveGameBuffer** ppSaveGameBuffer;   // name guessed
    const TESRace* pRace;                   // name guessed
};

void BSTObjectArena_ForEach_lambda_338fdea3(BehaviorRootArena& arRootDataA, const SaveSubgraphsFunctor& arFunctor);
void BSTObjectArena_ForEach_lambda_d31be99f(BehaviorRootArena& arRootDataA, const SaveSubgraphsFunctor& arFunctor);

namespace BGSAnimationSystemUtils
{
    void SaveUnrecoverableSubgraphsForActor(const Actor& arActorC, BGSSaveGameBuffer* apSaveGameBuffer);
}

// src: PC_PDB_2019 0x140f90cc0
void BGSAnimationSystemUtils::SaveUnrecoverableSubgraphsForActor(const Actor& arActorC, BGSSaveGameBuffer* apSaveGameBuffer)
{
    AIProcess* pProcess = arActorC.pCurrentProcess;
    const TESRace* pRace = arActorC.GetVisualsRace();
    BehaviorRootArena activeButReleasedBehaviorRootA;
    BehaviorRootArena loadedButToBeReplacedBehaviorRootA;
    if (pRace && pProcess) {
        pProcess->GetActiveButReleasedRootData(activeButReleasedBehaviorRootA);
        pProcess->GetLoadedButToBeReplacedRootData(loadedButToBeReplacedBehaviorRootA);
    }

    uint32_t numActiveButReleasedSubgraph = activeButReleasedBehaviorRootA.Size;
    apSaveGameBuffer->SaveData(&numActiveButReleasedSubgraph, 1, 0);
    BSTObjectArena_ForEach_lambda_338fdea3(activeButReleasedBehaviorRootA, SaveSubgraphsFunctor(apSaveGameBuffer, pRace));

    uint32_t numLoadedToBeReplacedSubgraph = loadedButToBeReplacedBehaviorRootA.Size;
    apSaveGameBuffer->SaveData(&numLoadedToBeReplacedSubgraph, 1, 0);
    BSTObjectArena_ForEach_lambda_d31be99f(loadedButToBeReplacedBehaviorRootA, SaveSubgraphsFunctor(apSaveGameBuffer, pRace));
}
}   // namespace ns_BGSAnimationSystemUtils_SaveUnrecoverableSubgraphsForActor

// @f4 0x140f90e10  game/ai/animation/BGSAnimationSystemUtils.cpp:372
namespace ns_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor {
// Loads two lists of named entries from a save buffer. Each entry has a name, a list of
// names and a flag byte (the second list also a 4-byte value, from version 0x27 on); only
// entries whose names are all valid are kept. Both lists are then handed to the owner.


void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArrayBase_dtor(void* base);

// Small array: the block is stored inline while the top bit of the capacity is set.
template <class T>
struct SmallArray_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor {
    uint32_t capacity;
    uint32_t pad04;
    T* data;
    uint32_t size;
    uint32_t pad14;

    T* Items() { return (capacity & 0x80000000) ? (T*)&data : data; }
    uint32_t IsInline() const { return capacity >> 31; }
    T* Data() { return IsInline() ? (T*)&data : data; }
    void Destroy()
    {
        if (IsInline() || data) {
            uint32_t count = size;
            T* item = Data();
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

template <class T>
struct PodArray_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor {
    uint32_t capacity;
    uint32_t pad04;
    T* data;
    uint32_t size;
    uint32_t pad14;
    ~PodArray_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor()
    {
        if ((capacity & 0x80000000) || data) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

template <class T>
struct NameArray_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor : SmallArray_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor<T> {
    ~NameArray_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor() { this->Destroy(); }
};

struct SubGraphData {
    SubGraphData();

    void* Identifier;
    PodArray_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor<uint64_t> listA;
    PodArray_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor<uint64_t> listB;
    NameArray_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor<BSFixedString> names;
    uint32_t eRole;
    uint32_t unk54;
    BSFixedString GraphName;
    void* unk60;
    uint8_t unk68[2];
    bool bFirst;
    uint8_t unk6B[5];
};

void SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2(SubGraphData* slot, SubGraphData* source);

struct EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor {
    SubGraphData entries[32];
    EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* next;
};


EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc* allocator, size_t size);
void BSTObjectArenaScrapAllocBase_dtor(BSTObjectArenaScrapAlloc* allocator);

struct EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor {
    BSTObjectArenaScrapAlloc allocator;
    EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* head;
    EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor** tail;
    EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* current;
    EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* freeBlocks;
    SubGraphData* nextSlot;
    EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* first;
    uint32_t count;

    EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor() : head(0), tail(&head), current(0), freeBlocks(0), nextSlot(0), first(0), count(0) {}
    ~EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor();

    void Add(SubGraphData* entry)
    {
        if (!current || nextSlot == current->entries + 32) {
            EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* block = freeBlocks;
            if (block)
                freeBlocks = block->next;
            else
                block = BSTObjectArenaScrapAlloc_Allocate(&allocator, sizeof(EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor));
            if (block) {
                EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor** link = &block->next;
                *link = 0;
                *tail = block;
                tail = link;
                current = block;
            } else {
                block = 0;
                current = 0;
            }
            first = first ? first : block;
            nextSlot = block->entries;
        }
        ++count;
        SubGraphData* placed = nextSlot++;
        if (placed)
            SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2(placed, entry);
    }
};
void BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* list, bool freeBlocks);

inline EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor::~EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor()
{
    BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(this, true);
    BSTObjectArenaScrapAllocBase_dtor(&allocator);
}


void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* out, uint32_t size, uint32_t elementSize);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer* buffer, BSFixedString* out);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetSize(SmallArray_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor<BSFixedString>* names, uint32_t count);
int BSFixedString_QLength(BSFixedString* name);
void ExtraDataList_SetSavedUnrecoverableSubgraphs(void* owner, EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* first, EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* second);

struct Owner_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor {
    void LoadGame(BGSLoadGameBuffer* buffer);

    uint8_t unk000[0x100];
    void* target;
};

void Owner_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor::LoadGame(BGSLoadGameBuffer* buffer)
{
    uint32_t numActiveButReleasedSubgraph = 0;
    BGSLoadGameBuffer_LoadDataEndian(buffer, &numActiveButReleasedSubgraph, 4, 4);
    EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor activeButReleasedSubgraphA;
    for (uint32_t i = 0; i < numActiveButReleasedSubgraph; ++i) {
        SubGraphData loadedData;
        BGSLoadGameBuffer_LoadStringA_BSFixedString(buffer, &loadedData.GraphName);
        uint32_t nameCount = 0;
        BGSLoadGameBuffer_LoadDataEndian(buffer, &nameCount, 4, 4);
        BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetSize(&loadedData.names, nameCount);
        bool valid = true;
        for (uint32_t j = 0; j < nameCount; ++j) {
            BGSLoadGameBuffer_LoadStringA_BSFixedString(buffer, &loadedData.names.Items()[j]);
            valid = valid && BSFixedString_QLength(&loadedData.names.Items()[j]) != 0;
        }
        BGSLoadGameBuffer_LoadDataEndian(buffer, &loadedData.bFirst, 1, 1);
        if (BSFixedString_QLength(&loadedData.GraphName) && loadedData.names.size && valid)
            activeButReleasedSubgraphA.Add(&loadedData);
    }
    uint32_t numloadedButToBeReplacedSubgraph = 0;
    EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor loadedButToBeReplacedBehaviorRootA;
    if (buffer->GetVersion() >= 0x27) {
        BGSLoadGameBuffer_LoadDataEndian(buffer, &numloadedButToBeReplacedSubgraph, 4, 4);
        for (uint32_t i = 0; i < numloadedButToBeReplacedSubgraph; ++i) {
            SubGraphData loadedData;
            uint32_t role = 0;
            BGSLoadGameBuffer_LoadDataEndian(buffer, &role, 4, 4);
            loadedData.eRole = role;
            BGSLoadGameBuffer_LoadStringA_BSFixedString(buffer, &loadedData.GraphName);
            uint32_t nameCount = 0;
            BGSLoadGameBuffer_LoadDataEndian(buffer, &nameCount, 4, 4);
            BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_SetSize(&loadedData.names, nameCount);
            bool valid = true;
            for (uint32_t j = 0; j < nameCount; ++j) {
                BGSLoadGameBuffer_LoadStringA_BSFixedString(buffer, &loadedData.names.Items()[j]);
                valid = valid && BSFixedString_QLength(&loadedData.names.Items()[j]) != 0;
            }
            BGSLoadGameBuffer_LoadDataEndian(buffer, &loadedData.bFirst, 1, 1);
            if (BSFixedString_QLength(&loadedData.GraphName) && loadedData.names.size && valid)
                loadedButToBeReplacedBehaviorRootA.Add(&loadedData);
        }
    }
    if (numActiveButReleasedSubgraph > 0 || numloadedButToBeReplacedSubgraph != 0)
        ExtraDataList_SetSavedUnrecoverableSubgraphs(target, &activeButReleasedSubgraphA, &loadedButToBeReplacedBehaviorRootA);
}
}   // namespace ns_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor

// @f4 0x140f91420  game/ai/animation/BGSAnimationSystemUtils.cpp:427
namespace ns_BGSAnimationSystemUtils_ApplyUnrecoverableSubgraphsForLoadedActor {
// Collects two entry lists from the owner's data, hands the second to the target and, when
// the first is not empty, runs a visitor that fills a third list; the owner's data then gets
// either that list or a reset.

struct PoolAllocator_BSTObjectArenaScrapAllocBase_ctor {
    PoolAllocator_BSTObjectArenaScrapAllocBase_ctor() throw();
    void* unk00;
};
void BSTObjectArenaScrapAllocBase_dtor(PoolAllocator_BSTObjectArenaScrapAllocBase_ctor* allocator) throw();

struct EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor;

struct EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor {
    PoolAllocator_BSTObjectArenaScrapAllocBase_ctor allocator;
    EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* head;
    EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor** tail;
    EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* current;
    EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* freeBlocks;
    void* nextSlot;
    EntryBlock_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* first;
    uint32_t count;

    EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor() : head(0), tail(&head), current(0), freeBlocks(0), nextSlot(0), first(0), count(0) {}
};

void BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* list, bool freeBlocks) throw();
void BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_dtor(EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* list) throw();

struct EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor : EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor {
    ~EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor()
    {
        BSTObjectArena_SubGraphData_BSTObjectArenaScrapAlloc_32_Clear(this, true);
        BSTObjectArenaScrapAllocBase_dtor(&allocator);
    }
};

struct EntryList3_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena : EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor {
    ~EntryList3_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena() { BSTObjectArena_SubgraphHandle_BSTObjectArenaScrapAlloc_32_dtor(this); }
};

struct VisitState_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena {
    EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* first;
    void* target;
    EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* third;
    uint32_t unk18;
    uint8_t unk1C;
    uint8_t found;
};

struct Visitor_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena {
    VisitState_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena* state;
};

class Entity_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena;
void BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena(Entity_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena* arg, Visitor_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena* visitor) throw();
bool ExtraDataList_GetSavedUnrecoverableSubgraphs(void* data, EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* first, EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* second) throw();
void AIProcess_ApplyLoadedButToBeReplacedRootData(void* target, void* owner, Entity_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena* arg, EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* second) throw();
void ExtraDataList_SetSavedActiveButReleasedSubgraphHandles(void* data, EntryListBase_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor* third) throw();
void ExtraDataList_ClearUnrecoverableSubgraphs(void* data) throw();

class Actor {
public:
    virtual void V0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V5();
    virtual void V6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void V50();
    virtual void V51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void V76();
    virtual void V77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void V112();
    virtual void V113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void V139();
    virtual void V140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void* GetVisualsRace() throw();
    void Update(Entity_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena* arg);

    uint8_t unk008[0xF8];
    void* spExtraList;
    uint8_t unk108[0x1F8];
    void* target;
};

void Actor::Update(Entity_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena* arAnimationGraphManagerC)
{
    EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor savedActiveButReleasedSubgraphDataA;
    EntryList_BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor savedLoadedButToBeReplacedSubgraphDataA;
    if (target) {
        if (ExtraDataList_GetSavedUnrecoverableSubgraphs(spExtraList, &savedActiveButReleasedSubgraphDataA, &savedLoadedButToBeReplacedSubgraphDataA)) {
            AIProcess_ApplyLoadedButToBeReplacedRootData(target, this, arAnimationGraphManagerC, &savedLoadedButToBeReplacedSubgraphDataA);
            EntryList3_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena savedActiveButReleasedSubgraphHandleA;
            bool found = false;
            if (GetVisualsRace() && savedActiveButReleasedSubgraphDataA.count) {
                VisitState_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena state;
                state.first = &savedActiveButReleasedSubgraphDataA;
                state.unk18 = 0;
                state.target = target;
                state.unk1C = 0;
                state.found = 0;
                state.third = &savedActiveButReleasedSubgraphHandleA;
                Visitor_BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena visitor;
                visitor.state = &state;
                BSAnimationGraphManager_ForEachAnimationGraph_BSTObjectArena(arAnimationGraphManagerC, &visitor);
                if (state.found)
                    found = true;
            }
            if (found)
                ExtraDataList_SetSavedActiveButReleasedSubgraphHandles(spExtraList, &savedActiveButReleasedSubgraphHandleA);
            else
                ExtraDataList_ClearUnrecoverableSubgraphs(spExtraList);
        }
    }
}
}   // namespace ns_BGSAnimationSystemUtils_ApplyUnrecoverableSubgraphsForLoadedActor

// @f4 0x140f91d20  game/ai/animation/BGSAnimationSystemUtils.cpp:732
namespace ns_BGSAnimationSystemUtils_GatherAnimationSubGraph {
template <class T> class BSScrapArray;
template <class T, unsigned int Count> class BSTSmallArray;

class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : int;
};




template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena : public Allocator {
public:
    BSTObjectArena() : firstBlock(0), tailLink(&firstBlock), lastBlock(0), freeBlocks(0), write(0), read(0), size(0) {}
    ~BSTObjectArena();

private:
    struct Block;
    Block* firstBlock;
    Block** tailLink;
    Block* lastBlock;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned int size;
};

class BSAnimationGraphManager {
public:
    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            vtable->destroy(this, 1);
    }

private:
    struct VTable {
        void (*destroy)(BSAnimationGraphManager*, unsigned int);
    };
    const VTable* vtable;
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (T* pointer = pPtr)
            pointer->DecRefCount();
    }

    T* pPtr;
};

class IAnimationGraphManagerHolder {
public:
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& manager) const {
        return vtable->getAnimationGraphManager(this, manager);
    }

private:
    struct VTable {
        void* precedingMethods[4];
        bool (*getAnimationGraphManager)(const IAnimationGraphManagerHolder*, BSTSmartPointer<BSAnimationGraphManager>&);
    };
    const VTable* vtable;
};

class Actor {
public:
    const TESRace* GetRace() const { return vtable->getRace(this); }
    const IAnimationGraphManagerHolder& GetGraphHolder() const { return graphHolder; }

private:
    struct VTable {
        void* precedingMethods[145];
        const TESRace* (*getRace)(const Actor*);
    };
    const VTable* vtable;
    unsigned char beforeGraphHolder[0x40];
    IAnimationGraphManagerHolder graphHolder;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> ProjectNames;
typedef BSTSmallArray<SubgraphIdentifier, 2> SubgraphIdentifiers;

struct GatherSubgraphRequest {
    const TESRace* const& race;
    const BGSAnimationSubGraphDataSingleton::Role& role;
    const Actor& actor;
    const BSScrapArray<const IKeywordFormBase*>& keywords;
    bool& matched;
    BSFixedString& projectName;
    ProjectNames& animationFiles;
    SubgraphIdentifiers& identifiers;
};

struct GatherSubgraphVisitor {
    const GatherSubgraphRequest& request;
};

extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2df9635(const BSAnimationGraphManager* manager, const GatherSubgraphVisitor& visitor);

namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f91d20
void GatherAnimationSubGraph(const Actor& actor, const BGSAnimationSubGraphDataSingleton::Role& areRole,
                             const BSScrapArray<const IKeywordFormBase*>& arTargetA, SubgraphIdentifiers& arSubGraphIDA) {
    const TESRace* prace = actor.GetRace();
    BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
    if (prace && actor.GetGraphHolder().GetAnimationGraphManager(spgraphManager)) {
        BSFixedString graphName;
        ProjectNames animationPathA;
        bool matched = false;
        const GatherSubgraphRequest graphVisitFunc = {prace, areRole, actor, arTargetA, matched, graphName, animationPathA, arSubGraphIDA};
        const GatherSubgraphVisitor myhkbVisitor = {graphVisitFunc};
        BSAnimationGraphManager_ForEachAnimationGraph_lambda_c2df9635(spgraphManager.pPtr, myhkbVisitor);
    }
}
}
}   // namespace ns_BGSAnimationSystemUtils_GatherAnimationSubGraph

// @f4 0x140f91e50  game/ai/animation/BGSAnimationSystemUtils.cpp:764
namespace ns_BGSAnimationSystemUtils_IsAnimationSubGraphLoaded {
enum IO_TASK_PRIORITY
{
};

struct SubgraphHandle;

// src: PC_PDB_2019 (BSTSmallArray<T,N>, reduced: inline storage for N elements, then the count)
template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocal;
    union
    {
        T* pHeap;
        char cLocal[16];
    };
    unsigned int uiSize;  // 18
};

// src: PC_PDB_2019 (BSAnimationGraphManager, reduced: intrusive reference count at +8)
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    volatile long iRefCount;  // 08
};

// The reference-count policy: the object keeps its own count and deletes itself at zero.
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T,RefCountPolicy>, reduced)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder, reduced)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;  // slot 4
};

// src: PC_PDB_2019 (Actor, reduced: TESObjectREFR's IAnimationGraphManagerHolder base sits at +0x48)
class ActorBasePart
{
public:
    virtual ~ActorBasePart();

    char unk08[0x48 - 0x08];
};

class Actor : public ActorBasePart, public IAnimationGraphManagerHolder
{
};

namespace AnimationSystemUtils
{
    bool IsAnimationSubGraphLoaded(const BSTSmartPointer<BSAnimationGraphManager>& arspManager,
        const BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleAC, const IO_TASK_PRIORITY& arePriorityC);
}

namespace BGSAnimationSystemUtils
{
    bool IsAnimationSubGraphLoaded(const Actor& arActorC, const BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleAC,
        const IO_TASK_PRIORITY& arePriorityC);

    // src: PC_PDB_2019 0x140f91e50
    bool IsAnimationSubGraphLoaded(const Actor& arActorC, const BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleAC,
        const IO_TASK_PRIORITY& arePriorityC)
    {
        BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
        bool bLoaded = arSubGraphHandleAC.uiSize == 0;
        if (!bLoaded)
        {
            if (arActorC.GetAnimationGraphManagerImpl(spgraphManager))
                bLoaded = AnimationSystemUtils::IsAnimationSubGraphLoaded(spgraphManager, arSubGraphHandleAC, arePriorityC);
        }
        return bLoaded;
    }
}
}   // namespace ns_BGSAnimationSystemUtils_IsAnimationSubGraphLoaded

// @f4 0x140f91ee0  game/ai/animation/BGSAnimationSystemUtils.cpp:840
namespace ns_BGSAnimationSystemUtils_ReleaseSubGraph {
inline long AtomicDecrement(volatile long* value)
{
    return _InterlockedDecrement(value);
}

struct BSAnimationGraphManager
{
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct IAnimationGraphManagerHolder
{
    virtual void v0();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool Get(BSAnimationGraphManager** out);
};

struct Arg
{
    char pad00[0x18];
    uint32_t count;                 // 0x18
};

struct Actor;

struct Visitor
{
    Arg* arg;
    Actor* owner;
    bool flag;
};

struct Callback
{
    Visitor* visitor;
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils(BSAnimationGraphManager* target, Callback* callback) throw();

struct Actor
{
    char pad00[0x48];
    IAnimationGraphManagerHolder provider;    // 0x48

    void BGSAnimationSystemUtils_ReleaseSubGraph(Arg* arg, bool flag);
};

struct TargetPtr
{
    TargetPtr() throw() : object(0) {}
    ~TargetPtr() throw()
    {
        BSAnimationGraphManager* held = object;
        if (held && AtomicDecrement(&held->refCount) == 0)
            held->Destroy(1);
    }

    BSAnimationGraphManager* object;
};

void Actor::BGSAnimationSystemUtils_ReleaseSubGraph(Arg* arg, bool abShouldPerformRelinkC)
{
    Callback myhkbVisitor;
    TargetPtr target;
    if (arg->count != 0 && provider.Get(&target.object))
    {
        Visitor myreleaser = { arg, this, abShouldPerformRelinkC };
        myhkbVisitor.visitor = &myreleaser;
        BSAnimationGraphManager_ForEachAnimationGraph_BGSAnimationSystemUtils(target.object, &myhkbVisitor);
    }
}
}   // namespace ns_BGSAnimationSystemUtils_ReleaseSubGraph

// @f4 0x140f91f80  game/ai/animation/BGSAnimationSystemUtils.cpp:776
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSAnimationSystemUtils_SwapSubGraphContainers {
#define BSTARRAY_SPECIAL_MEMBERS

struct Item
{
    void* p;
};

typedef Item Elem;

struct SmallItemArray : BSTSmallArrayHeapAllocator<16>, BSTArrayBase
{
    __forceinline uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    __forceinline Elem* QBuffer()
    {
        return (QAllocFlags() & 0x80000000) ? reinterpret_cast<Elem*>(ExtendedBuffer + 8)
                                            : *reinterpret_cast<Elem**>(ExtendedBuffer + 8);
    }
    void Swap(SmallItemArray& b);
    __forceinline void PushBack(Elem const& value)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(this);
            index = AddUninitialized(functor, QAllocFlags() & 0x7FFFFFFF, sizeof(Elem));
        }
        if (index != 0xFFFFFFFF)
        {
            Elem* slot = QBuffer() + index;
            if (slot)
                *slot = value;
        }
    }
};

template <class T>
__forceinline T BSMin(T x, T y)
{
    return x < y ? x : y;
}

template <class T>
__forceinline T BSMax(T x, T y)
{
    return x > y ? x : y;
}

void SmallItemArray::Swap(SmallItemArray& arSecondContainer)
{
    uint32_t minSize = BSMin(size, arSecondContainer.size);
    uint32_t maxSize = BSMax(size, arSecondContainer.size);

    for (uint32_t i = 0; i < minSize; ++i)
    {
        Elem* pB = arSecondContainer.QBuffer();
        Elem* pA = QBuffer();
        Elem tmp = pB[i];
        pB[i] = pA[i];
        pA[i] = tmp;
    }

    bool aBigger = size > arSecondContainer.size;
    for (uint32_t i = minSize; i < maxSize; ++i)
    {
        if (aBigger)
            arSecondContainer.PushBack(QBuffer()[i]);
        else
            PushBack(arSecondContainer.QBuffer()[i]);
    }

    for (uint32_t i = minSize; i < maxSize; ++i)
    {
        if (aBigger)
            --size;
        else
            --arSecondContainer.size;
    }
}
}   // namespace ns_BGSAnimationSystemUtils_SwapSubGraphContainers
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f921f0  game/ai/animation/BGSAnimationSystemUtils.cpp:1064
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSAnimationSystemUtils_RunActionOnActorGetFile {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arOther);

    const char* QString() const;
    uint32_t QLength() const;
    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};


template <class T, uint32_t N, class AllocPolicy>
class BSStringT {
public:
    BSStringT(const char* apString) : pData(0), sLength(0), sMaxLength(0) {
        Set(apString, 0);
    }
    ~BSStringT() {
        pData = 0;
    }

    bool Set(const char* apString, size_t aiLength);
    const char* Get() const { return pData ? pData : ""; }

    T pBuffer[N];
    T* pData;
    uint16_t sLength;
    uint16_t sMaxLength;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (Allocator::QBuffer()) {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    void DestructItems(uint32_t auiIndex, uint32_t auiCount) {
        T* pItem = static_cast<T*>(Allocator::QBuffer()) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pItem->~T();
            ++pItem;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apPtr) {
        if (apPtr) {
            apPtr->IncRefCount();
        }
    }

    template <class T>
    static void Release(T* apPtr) {
        if (apPtr && apPtr->DecRefCount() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        if (pObject) {
            RefCountPolicy::Release(pObject);
        }
    }

    T* pObject;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    void IncRefCount() {
        _InterlockedIncrement(&uiRefCount);
    }

    long DecRefCount() {
        return _InterlockedDecrement(&uiRefCount);
    }

    long uiRefCount;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
    virtual void IAnimationGraphManagerHolder_02();
    virtual void ModifyInitialAnimationStateImpl(bool abFirstPerson);
    virtual bool GetAnimationGraphManagerImpl(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arManager) const;

    bool GetAnimationGraphManager(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arManager) const {
        return GetAnimationGraphManagerImpl(arManager);
    }
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void TESForm_01();
    virtual void TESForm_02();
    virtual void TESForm_03();
    virtual void TESForm_04();
    virtual void TESForm_05();
    virtual void TESForm_06();
    virtual void TESForm_07();
    virtual void TESForm_08();
    virtual void TESForm_09();
    virtual void TESForm_0A();
    virtual void TESForm_0B();
    virtual void TESForm_0C();
    virtual void TESForm_0D();
    virtual void TESForm_0E();
    virtual void TESForm_0F();
    virtual void TESForm_10();
    virtual void TESForm_11();
    virtual void TESForm_12();
    virtual void TESForm_13();
    virtual void TESForm_14();
    virtual void TESForm_15();
    virtual void TESForm_16();
    virtual void TESForm_17();
    virtual void TESForm_18();
    virtual void TESForm_19();
    virtual void TESForm_1A();
    virtual void TESForm_1B();
    virtual void TESForm_1C();
    virtual void TESForm_1D();
    virtual void TESForm_1E();
    virtual void TESForm_1F();
    virtual void TESForm_20();
    virtual void TESForm_21();
    virtual void TESForm_22();
    virtual void TESForm_23();
    virtual void TESForm_24();
    virtual void TESForm_25();
    virtual void TESForm_26();
    virtual void TESForm_27();
    virtual void TESForm_28();
    virtual void TESForm_29();
    virtual void TESForm_2A();
    virtual void TESForm_2B();
    virtual void TESForm_2C();
    virtual void TESForm_2D();
    virtual void TESForm_2E();
    virtual void TESForm_2F();
    virtual void TESForm_30();
    virtual void TESForm_31();
    virtual void TESForm_32();
    virtual void TESForm_33();
    virtual void TESForm_34();
    virtual void TESForm_35();
    virtual void TESForm_36();
    virtual void TESForm_37();
    virtual void TESForm_38();
    virtual void TESForm_39();
    virtual void TESForm_3A();
    virtual void TESForm_3B();
    virtual void TESForm_3C();
    virtual void TESForm_3D();
    virtual void TESForm_3E();
    virtual void TESForm_3F();
    virtual void TESForm_40();
    virtual void TESForm_41();
    virtual void TESForm_42();
    virtual void TESForm_43();
    virtual void TESForm_44();
    virtual void TESForm_45();
    virtual void TESForm_46();
    virtual void TESForm_47();
    virtual void TESForm_48();
    virtual void TESForm_49();
    virtual void TESForm_4A();
    virtual void TESForm_4B();
    virtual void TESForm_4C();
    virtual void TESForm_4D();
    virtual void TESForm_4E();
    virtual void TESForm_4F();
    virtual void TESForm_50();
    virtual void TESForm_51();
    virtual void TESForm_52();
    virtual void TESForm_53();
    virtual void TESForm_54();
    virtual void TESForm_55();
    virtual void TESForm_56();
    virtual void TESForm_57();
    virtual void TESForm_58();
    virtual void TESForm_59();
    virtual void TESForm_5A();
    virtual void TESForm_5B();
    virtual void TESForm_5C();
    virtual void TESForm_5D();
    virtual void TESForm_5E();
    virtual void TESForm_5F();
    virtual void TESForm_60();
    virtual void TESForm_61();
    virtual void TESForm_62();
    virtual void TESForm_63();
    virtual void TESForm_64();
    virtual void TESForm_65();
    virtual void TESForm_66();
    virtual void TESForm_67();
    virtual void TESForm_68();
    virtual void TESForm_69();
    virtual void TESForm_6A();
    virtual void TESForm_6B();
    virtual void TESForm_6C();
    virtual void TESForm_6D();
    virtual void TESForm_6E();
    virtual void TESForm_6F();
    virtual void TESForm_70();
    virtual void TESForm_71();
    virtual void TESForm_72();
    virtual void TESForm_73();
    virtual void TESForm_74();
    virtual void TESForm_75();
    virtual void TESForm_76();
    virtual void TESForm_77();
    virtual void TESForm_78();
    virtual void TESForm_79();
    virtual void TESForm_7A();
    virtual void TESForm_7B();
    virtual void TESForm_7C();
    virtual void TESForm_7D();
    virtual void TESForm_7E();
    virtual void TESForm_7F();
    virtual void TESForm_80();
    virtual void TESForm_81();
    virtual void TESForm_82();
    virtual void TESForm_83();
    virtual void TESForm_84();
    virtual void TESForm_85();
    virtual void TESForm_86();
    virtual void TESForm_87();
    virtual void TESForm_88();
    virtual void TESForm_89();
    virtual void TESForm_8A();
    virtual void TESForm_8B();
    virtual void TESForm_8C();
    virtual void TESForm_8D();
    virtual bool IsInThirdPerson() const;

    uint64_t formPadding[8];
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {};

class PlayerCharacter : public Actor {};

extern PlayerCharacter* pPlayer_2;

class BGSKeyword {
public:
    enum KeywordType {
        kKeywordType_Furniture = 7,
        kKeywordType_Weapon = 13
    };
};

class TESIdleForm {
public:
    uint64_t headerPadding[11];
    BSFixedString animFileName;
};

class BGSActionData {
public:
    virtual ~BGSActionData();
    virtual void BGSActionData_01();
    virtual void BGSActionData_02();
    virtual void BGSActionData_03();
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    uint64_t actionInputData[4];
    BSFixedString sEvent;
    BSFixedString sEvent2;
    uint32_t uiUnk38;
    TESIdleForm* pUnk40;
    TESIdleForm* pTargetIdle;
    uint32_t uiUnk50;
    uint32_t uiUnk54;
    uint32_t uiActionFlags;
};

class TESActionData : public BGSActionData {};

namespace ActorUtils {
const BGSKeyword* GetKeywordForType(const Actor& arActor, BGSKeyword::KeywordType aeType);
}

extern "C" void GetDynamicIdleFullFilePath(
    const BSFixedString& arAnimFilePath,
    const Actor& arActor,
    BSStringT<char, 260, FixedLengthMemoryManagementPol>& arFullPath,
    const BGSKeyword* apKeyword1,
    const BGSKeyword* apKeyword2,
    bool abAllowActiveButReleasedRoots,
    BSScrapArray<BSFixedString>& arAnimationPathA,
    int32_t aiUnknown,
    bool abUnknown,
    void* apUnknown,
    bool abIsFirstPerson);

namespace {
bool RunActionOnActorHelper(
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arManager,
    TESActionData& arActionData,
    const BSFixedString& arAnimPath);
}

namespace BGSAnimationSystemUtils {
bool RunActionOnActorGetFile(
    Actor& arActor,
    TESActionData& arActionData,
    BSFixedString& arDynamicAnimationFilename,
    bool abAllowActiveButReleasedRoots);
}

// src: PC_PDB_2019 0x140f921f0
bool BGSAnimationSystemUtils::RunActionOnActorGetFile(
    Actor& arActor,
    TESActionData& arActionData,
    BSFixedString& arDynamicAnimationFilename,
    bool abAllowActiveButReleasedRoots) {
    bool bSuccess = false;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmanager;
    if (arActor.GetAnimationGraphManager(spmanager)) {
        arActionData.uiActionFlags = 1;
        if (arActionData.DoIt() && arActionData.sEvent.QLength()) {
            BSFixedString animFilePath(arActionData.pTargetIdle ? arActionData.pTargetIdle->animFileName
                                                                : BSFixedString::QEmptyString());
            BSStringT<char, 260, FixedLengthMemoryManagementPol> animOutPath(animFilePath.QString());
            const BGSKeyword* pKeyword1 =
                ActorUtils::GetKeywordForType(arActor, BGSKeyword::kKeywordType_Furniture);
            const BGSKeyword* pKeyword2 =
                ActorUtils::GetKeywordForType(arActor, BGSKeyword::kKeywordType_Weapon);
            BSScrapArray<BSFixedString> animationPathA;
            GetDynamicIdleFullFilePath(
                animFilePath,
                arActor,
                animOutPath,
                pKeyword1,
                pKeyword2,
                abAllowActiveButReleasedRoots,
                animationPathA,
                -1,
                false,
                0,
                &arActor == pPlayer_2 && !pPlayer_2->IsInThirdPerson());
            BSFixedString animFullFilePath(animOutPath.Get());
            if (RunActionOnActorHelper(spmanager, arActionData, animFullFilePath)) {
                arDynamicAnimationFilename = animFullFilePath;
                bSuccess = true;
            }
        }
    }
    return bSuccess;
}
}   // namespace ns_BGSAnimationSystemUtils_RunActionOnActorGetFile
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f925f0  game/ai/animation/BGSAnimationSystemUtils.cpp:1139
namespace ns_BGSAnimationSystemUtils_InitializeActorInstant {
namespace BSStringPool {
class Entry;
}


template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr) {
        if (apPtr && apPtr->DecRefCount() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount<T> >
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        if (pObject) {
            RefCountPolicy::Release(pObject);
        }
    }

    T* pObject;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    long DecRefCount() {
        return _InterlockedDecrement(&uiRefCount);
    }

    volatile long uiRefCount;
};

class NiPoint3;
struct BSAnimationUpdateData {
    BSAnimationUpdateData(float afDeltaTime)
        : pUnk08(0),
          pUnk10(0),
          usUnk18(0xffff),
          bUnk1A(false),
          bUnk1B(false),
          fDeltaTime(afDeltaTime),
          bUnk1C(true),
          bUnk1D(false) {}

    float fDeltaTime;
    NiPoint3* pUnk08;
    IPostAnimationChannelUpdateFunctor* pUnk10;
    uint16_t usUnk18;
    bool bUnk1A;
    bool bUnk1B;
    bool bUnk1C;
    bool bUnk1D;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void IAnimationGraphManagerHolder_01();
    virtual void IAnimationGraphManagerHolder_02();
    virtual void IAnimationGraphManagerHolder_03();
    virtual bool GetAnimationGraphManagerImpl(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount<BSAnimationGraphManager> >& arManager)
        const;

    bool GetAnimationGraphManager(
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount<BSAnimationGraphManager> >& arManager)
        const {
        return GetAnimationGraphManagerImpl(arManager);
    }

    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& arUpdateData);
    bool SetGraphVariable(const BSFixedString& arVariable, float afValue);
};

class NiUpdateData {
public:
    NiUpdateData(uint32_t auiFlags)
        : uiTime(0), pUnk08(0), uiFlags(auiFlags), uiUnk14(0), uiUnk18(0) {}

    union {
        float fTime;
        uint32_t uiTime;
    };
    NiCamera* pUnk08;
    uint32_t uiFlags;
    uint32_t uiUnk14;
    uint32_t uiUnk18;
};

class NiAVObject {
public:
    void UpdateSelected(NiUpdateData& arData);

    bool IsCulled() const {
        return flags.bCulled;
    }

    uint64_t pad00[0x21];
    struct {
        uint64_t bLow : 39;
        uint64_t bCulled : 1;
    } flags;
};

class TESForm {
public:
    virtual ~TESForm();
    virtual void TESForm_01();
    virtual void TESForm_02();
    virtual void TESForm_03();
    virtual void TESForm_04();
    virtual void TESForm_05();
    virtual void TESForm_06();
    virtual void TESForm_07();
    virtual void TESForm_08();
    virtual void TESForm_09();
    virtual void TESForm_0A();
    virtual void TESForm_0B();
    virtual void TESForm_0C();
    virtual void TESForm_0D();
    virtual void TESForm_0E();
    virtual void TESForm_0F();
    virtual void TESForm_10();
    virtual void TESForm_11();
    virtual void TESForm_12();
    virtual void TESForm_13();
    virtual void TESForm_14();
    virtual void TESForm_15();
    virtual void TESForm_16();
    virtual void TESForm_17();
    virtual void TESForm_18();
    virtual void TESForm_19();
    virtual void TESForm_1A();
    virtual void TESForm_1B();
    virtual void TESForm_1C();
    virtual void TESForm_1D();
    virtual void TESForm_1E();
    virtual void TESForm_1F();
    virtual void TESForm_20();
    virtual void TESForm_21();
    virtual void TESForm_22();
    virtual void TESForm_23();
    virtual void TESForm_24();
    virtual void TESForm_25();
    virtual void TESForm_26();
    virtual void TESForm_27();
    virtual void TESForm_28();
    virtual void TESForm_29();
    virtual void TESForm_2A();
    virtual void TESForm_2B();
    virtual void TESForm_2C();
    virtual void TESForm_2D();
    virtual void TESForm_2E();
    virtual void TESForm_2F();
    virtual void TESForm_30();
    virtual void TESForm_31();
    virtual void TESForm_32();
    virtual void TESForm_33();
    virtual void TESForm_34();
    virtual void TESForm_35();
    virtual void TESForm_36();
    virtual void TESForm_37();
    virtual void TESForm_38();
    virtual void TESForm_39();
    virtual void TESForm_3A();
    virtual void TESForm_3B();
    virtual void TESForm_3C();
    virtual void TESForm_3D();
    virtual void TESForm_3E();
    virtual void TESForm_3F();
    virtual void TESForm_40();
    virtual void TESForm_41();
    virtual void TESForm_42();
    virtual void TESForm_43();
    virtual void TESForm_44();
    virtual void TESForm_45();
    virtual void TESForm_46();
    virtual void TESForm_47();
    virtual void TESForm_48();
    virtual void TESForm_49();
    virtual void TESForm_4A();
    virtual void TESForm_4B();
    virtual void TESForm_4C();
    virtual void TESForm_4D();
    virtual void TESForm_4E();
    virtual void TESForm_4F();
    virtual void TESForm_50();
    virtual void TESForm_51();
    virtual void TESForm_52();
    virtual void TESForm_53();
    virtual void TESForm_54();
    virtual void TESForm_55();
    virtual void TESForm_56();
    virtual void TESForm_57();
    virtual void TESForm_58();
    virtual void TESForm_59();
    virtual void TESForm_5A();
    virtual void TESForm_5B();
    virtual void TESForm_5C();
    virtual void TESForm_5D();
    virtual void TESForm_5E();
    virtual void TESForm_5F();
    virtual void TESForm_60();
    virtual void TESForm_61();
    virtual void TESForm_62();
    virtual void TESForm_63();
    virtual void TESForm_64();
    virtual void TESForm_65();
    virtual void TESForm_66();
    virtual void TESForm_67();
    virtual void TESForm_68();
    virtual void TESForm_69();
    virtual void TESForm_6A();
    virtual void TESForm_6B();
    virtual void TESForm_6C();
    virtual void TESForm_6D();
    virtual void TESForm_6E();
    virtual void TESForm_6F();
    virtual void TESForm_70();
    virtual void TESForm_71();
    virtual void TESForm_72();
    virtual void TESForm_73();
    virtual void TESForm_74();
    virtual void TESForm_75();
    virtual void TESForm_76();
    virtual void TESForm_77();
    virtual void TESForm_78();
    virtual void TESForm_79();
    virtual void TESForm_7A();
    virtual void TESForm_7B();
    virtual void TESForm_7C();
    virtual void TESForm_7D();
    virtual void TESForm_7E();
    virtual void TESForm_7F();
    virtual void TESForm_80();
    virtual void TESForm_81();
    virtual void TESForm_82();
    virtual void TESForm_83();
    virtual void TESForm_84();
    virtual void TESForm_85();
    virtual void TESForm_86();
    virtual void TESForm_87();
    virtual void TESForm_88();
    virtual void TESForm_89();
    virtual void TESForm_8A();
    virtual void TESForm_8B();
    virtual NiAVObject* Get3D() const;

    uint64_t formPadding[8];
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {
public:
    bool IsForceUpdate() const {
        return uiFlags.bForceUpdate;
    }

    uint64_t actorPadding[0x7d];
    uint32_t uiPadding438;
    struct {
        uint32_t bLow : 17;
        uint32_t bForceUpdate : 1;
    } uiFlags;
};


class ActionInput {
public:
    enum ACTIONPRIORITY {
        kPriority_0 = 0,
        kPriority_1 = 1,
        kPriority_2 = 2
    };

    struct Data {
        union {
            uint32_t uiData;
            float fData;
            uint16_t us[2];
        };
        Data() {
            us[0] = 0;
            us[1] = 0;
        }
    };

    virtual ~ActionInput();

protected:
    ActionInput(
        ACTIONPRIORITY aePriority,
        TESObjectREFR* apRef,
        BGSAction* apAction,
        TESObjectREFR* apTargetRef,
        Data aData);

public:
    TESObjectREFR* pRef;
    TESObjectREFR* pTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data data;
};

class TESIdleForm;

class ActionOutput {
public:
    ActionOutput()
        : sEvent(),
          sEvent2(),
          uiUnk38(0),
          pUnk40(0),
          pTargetIdle(0),
          uiUnk50(0) {}

    ~ActionOutput() {}

    BSFixedString sEvent;
    BSFixedString sEvent2;
    uint32_t uiUnk38;
    TESIdleForm* pUnk40;
    TESIdleForm* pTargetIdle;
    uint32_t uiUnk50;
    uint32_t uiUnk54;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    BGSActionData(
        ACTIONPRIORITY aePriority,
        TESObjectREFR* apRef,
        BGSAction* apAction,
        TESObjectREFR* apTargetRef,
        Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData),
          ActionOutput(),
          uiActionFlags(0) {}

    virtual ~BGSActionData() {}
    virtual void BGSActionData_01();
    virtual void BGSActionData_02();
    virtual void BGSActionData_03();
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    uint32_t uiActionFlags;
};

class TESActionData : public BGSActionData {
public:
    TESActionData(
        ACTIONPRIORITY aePriority,
        TESObjectREFR* apRef,
        BGSAction* apAction,
        TESObjectREFR* apTargetRef = 0,
        Data aData = Data())
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData) {}

    virtual ~TESActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
};

namespace BSRandom {
float Float0To1();
}

extern BSFixedString randomClipStartTimePercentageSC;
extern uint32_t S23_BGSAnimationSystemUtils;
extern "C" void atexit_BGSAnimationSystemUtils_InitializeActorInstant_randomClipStartTimePercentageSC();
extern const BSFixedString FixedStrings_strWeaponDrawnSyncState;
extern "C" bool IAnimationGraphManagerHolder_SetGraphVariable_int(IAnimationGraphManagerHolder* apHolder, const BSFixedString& arVariable, int aiValue);
extern "C" BGSAction* AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();
extern "C" BGSAction* AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState();

namespace BGSAnimationSystemUtils {
bool InitializeActorInstant(Actor& arActor, bool abUpdate3d);
}

// src: PC_PDB_2019 0x140f925f0
bool BGSAnimationSystemUtils::InitializeActorInstant(Actor& arActor, bool abUpdate3d) {
    if ((S23_BGSAnimationSystemUtils & 1) == 0) {
        S23_BGSAnimationSystemUtils |= 1;
        new (&randomClipStartTimePercentageSC) BSFixedString("fRandomClipStartTimePercentage");
        atexit(atexit_BGSAnimationSystemUtils_InitializeActorInstant_randomClipStartTimePercentageSC);
    }
    bool bSuccess = true;
    BSTSmartPointer<BSAnimationGraphManager> spmanager;
    if (arActor.GetAnimationGraphManager(spmanager)) {
        IAnimationGraphManagerHolder_SetGraphVariable_int(&arActor, FixedStrings_strWeaponDrawnSyncState, 2);
        arActor.SetGraphVariable(randomClipStartTimePercentageSC, BSRandom::Float0To1());

        TESActionData instantActionData(
            ActionInput::kPriority_2, &arActor, AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState(), 0, ActionInput::Data());
        if (!instantActionData.DoIt()) {
            IAnimationGraphManagerHolder_SetGraphVariable_int(&arActor, FixedStrings_strWeaponDrawnSyncState, 0);
            TESActionData actionData(
                ActionInput::kPriority_2, &arActor, AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState(), 0, ActionInput::Data());
            bSuccess = actionData.DoIt();
        }

        BSAnimationUpdateData updateData(0.0001f);
        arActor.UpdateAnimationGraphManager(updateData);

        NiAVObject* p3D = arActor.Get3D();
        if (abUpdate3d && bSuccess && p3D && (!p3D->IsCulled() || arActor.IsForceUpdate())) {
            NiUpdateData niUpdateData(0x303);
            p3D->UpdateSelected(niUpdateData);
        }

        IAnimationGraphManagerHolder_SetGraphVariable_int(&arActor, FixedStrings_strWeaponDrawnSyncState, 0);
    }
    return bSuccess;
}
}   // namespace ns_BGSAnimationSystemUtils_InitializeActorInstant

// @f4 0x140f928e0  game/ai/animation/BGSAnimationSystemUtils.cpp:1194
namespace ns_BGSAnimationSystemUtils_CheckActorAfterLoadAndInitializeIfNecessary {
class BSAnimationGraphManager {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer that destroys the object when the count reaches zero.  src: modding community (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    ~NiPointer() {
        T* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }
    operator T*() const { return object; }

    T* object;
};

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetTarget(NiPointer<BSAnimationGraphManager>& target);
};

// Records that the visited target matched.
struct MatchFlag {
    bool* matched;
};

struct MatchVisitor {
    MatchFlag* flag;
};

class Process;

struct Actor {
    uint8_t unk00[0x48];
    IAnimationGraphManagerHolder source;
    uint8_t unk50[0x2b0];
    Process* process;
};

bool Actor_ShouldBeRagdolled(Actor* actor);
bool AIProcess_GetQueuedModifyInitialAnimationPose(Process* process);
void BSAnimationGraphManager_VisitActiveGraph_lambda_b74c0df3(BSAnimationGraphManager* target, MatchVisitor* visitor);
void BGSAnimationSystemUtils_InitializeActorInstant(Actor* actor, bool flag);

// When the actor is not excluded and its current target reports a match, flags the actor.
void BGSAnimationSystemUtils_CheckActorAfterLoadAndInitializeIfNecessary(Actor& actor) {
    Process* process = actor.process;
    NiPointer<BSAnimationGraphManager> spmanager;
    if (!Actor_ShouldBeRagdolled(&actor) && process && !AIProcess_GetQueuedModifyInitialAnimationPose(process) && actor.source.GetTarget(spmanager)) {
        bool matched = false;
        MatchFlag shouldInitialize = { &matched };
        MatchVisitor myhkbVisitor = { &shouldInitialize };
        BSAnimationGraphManager_VisitActiveGraph_lambda_b74c0df3(spmanager, &myhkbVisitor);
        if (matched) {
            BGSAnimationSystemUtils_InitializeActorInstant(&actor, true);
        }
    }
}
}   // namespace ns_BGSAnimationSystemUtils_CheckActorAfterLoadAndInitializeIfNecessary

// @f4 0x140f937c0  game/ai/animation/BGSAnimationSystemUtils.cpp:333
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSAnimationSystemUtils_lambda_338fdea3_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS


class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlags;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool IsLocal() const { return (capacityAndFlags >> 31) != 0; }

    union {
        void* pData;
        uint8_t aLocal[N];
    };
};

template <class T, uint32_t N = 1>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    T* GetBuffer() {
        return IsLocal() ? reinterpret_cast<T*>(aLocal) : static_cast<T*>(pData);
    }

    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : GetBuffer()); }
    iterator end() { return iterator(empty() ? 0 : GetBuffer() + size); }

    void Clear() {
        if (IsLocal() || pData) {
            T* buf = GetBuffer();
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                buf[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }

    ~BSTSmallArray() {
        Clear();
    }
};


struct SubGraphData {
    SubGraphData();
    ~SubGraphData() {
    }

    uint64_t Identifier_ulIdentifier;
    BSTSmallArray<uint64_t, 1> array0;
    BSTSmallArray<uint64_t, 1> array1;
    BSTSmallArray<BSFixedString, 1> otherPaths;
    uint32_t eRole;
    uint32_t unk54;
    BSFixedString name;
    uint64_t unk60;
    uint16_t OwnedRaceIndex;
    uint8_t bFirst;
    uint8_t unk6b;
    uint32_t unk6c;
};

class BGSSaveGameBuffer {
protected:
    void ExpandBuffer(uint32_t newSize);

public:
    void SaveString(const char* str, uint32_t len);

    void SaveData(const void* src, uint32_t len) {
        if (len == 1) {
            uint8_t val = *static_cast<const uint8_t*>(src);
            uint32_t newSize = size + 1;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            data[size] = val;
            size = newSize;
        } else if (len == 4) {
            uint32_t val = *reinterpret_cast<const uint32_t*>(src);
            uint32_t newSize = size + 4;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            *reinterpret_cast<uint32_t*>(data + size) = val;
            size = newSize;
        } else {
            uint32_t newSize = size + len;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            memcpy_s(data + size, capacity - size, src, len);
            size = newSize;
        }
    }

    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

class BGSAnimationSubGraphDataSingleton {
public:
    bool RetrieveSubGraphData(uint32_t id, const SubgraphIdentifier& identifier, SubGraphData& out) const;
};

extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

struct AnimationRootSource {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

struct AnimationRootData {
    uint64_t unk00;
    uint64_t unk08;
    SubgraphIdentifier identifier;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct LocalLambda {
    BGSSaveGameBuffer** buffer;
    AnimationRootSource* source;

    ForEachResult operator()(const AnimationRootData* arRootData) const;
};

// src: PC_PDB_2019 0x140f937c0 (the save lambda without the role; sibling 0x140f939d0 also saves it)
ForEachResult LocalLambda::operator()(const AnimationRootData* arRootData) const {
    SubGraphData dataToSave;
    BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->RetrieveSubGraphData(source->formID, arRootData->identifier, dataToSave);

    (*buffer)->SaveString(dataToSave.name.QString(), 0);

    uint32_t numAnimationPaths = dataToSave.otherPaths.size;
    (*buffer)->SaveData(&numAnimationPaths, sizeof(numAnimationPaths));

    BSTSmallArray<BSFixedString, 1>::iterator it = dataToSave.otherPaths.begin();
    BSTSmallArray<BSFixedString, 1>::iterator end = dataToSave.otherPaths.end();
    for (; it != end; ++it) {
        (*buffer)->SaveString(it->QString(), 0);
    }

    (*buffer)->SaveData(&dataToSave.bFirst, sizeof(dataToSave.bFirst));

    return kContinue;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_338fdea3_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f939d0  game/ai/animation/BGSAnimationSystemUtils.cpp:351
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSAnimationSystemUtils_lambda_d31be99f_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlags;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool IsLocal() const { return (capacityAndFlags >> 31) != 0; }

    union {
        void* pData;
        uint8_t aLocal[N];
    };
};

template <class T, uint32_t N = 1>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    T* GetBuffer() {
        return IsLocal() ? reinterpret_cast<T*>(aLocal) : static_cast<T*>(pData);
    }

    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : GetBuffer()); }
    iterator end() { return iterator(empty() ? 0 : GetBuffer() + size); }

    void Clear() {
        if (IsLocal() || pData) {
            T* buf = GetBuffer();
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                buf[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }

    ~BSTSmallArray() {
        Clear();
    }
};

struct SubgraphIdentifier {
    uint64_t ulIdentifier;
    uint64_t unk08;
    uint32_t unk10;
};

struct SubGraphData {
    SubGraphData();
    ~SubGraphData() {
    }

    uint64_t Identifier_ulIdentifier;
    BSTSmallArray<uint64_t, 1> array0;
    BSTSmallArray<uint64_t, 1> array1;
    BSTSmallArray<BSFixedString, 1> otherPaths;
    uint32_t eRole;
    uint32_t unk54;
    BSFixedString name;
    uint64_t unk60;
    uint16_t OwnedRaceIndex;
    uint8_t bFirst;
    uint8_t unk6b;
    uint32_t unk6c;
};

class BGSSaveGameBuffer {
protected:
    void ExpandBuffer(uint32_t newSize);

public:
    void SaveString(const char* str, uint32_t len);

    void SaveData(const void* src, uint32_t len) {
        if (len == 1) {
            uint8_t val = *static_cast<const uint8_t*>(src);
            uint32_t newSize = size + 1;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            data[size] = val;
            size = newSize;
        } else if (len == 4) {
            uint32_t val = *reinterpret_cast<const uint32_t*>(src);
            uint32_t newSize = size + 4;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            *reinterpret_cast<uint32_t*>(data + size) = val;
            size = newSize;
        } else {
            uint32_t newSize = size + len;
            if (newSize > capacity) {
                ExpandBuffer(newSize);
            }
            memcpy_s(data + size, capacity - size, src, len);
            size = newSize;
        }
    }

    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

class BGSAnimationSubGraphDataSingleton {
public:
    bool RetrieveSubGraphData(uint32_t id, const SubgraphIdentifier& identifier, SubGraphData& out) const;
};

extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

struct AnimationRootSource {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

struct AnimationRootData {
    uint64_t unk00;
    uint64_t unk08;
    SubgraphIdentifier identifier;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct lambda_d31be99fbe2e481d5d3d6764fbbcd177 {
    BGSSaveGameBuffer** buffer;
    AnimationRootSource* source;

    ForEachResult operator()(const AnimationRootData* arRootData) const;
};

// src: PC_PDB_2019 0x140f939d0
ForEachResult lambda_d31be99fbe2e481d5d3d6764fbbcd177::operator()(const AnimationRootData* arRootData) const {
    SubGraphData dataToSave;
    BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->RetrieveSubGraphData(source->formID, arRootData->identifier, dataToSave);

    uint32_t role = dataToSave.eRole;
    (*buffer)->SaveData(&role, sizeof(role));
    (*buffer)->SaveString(dataToSave.name.QString(), 0);

    uint32_t numAnimationPaths = dataToSave.otherPaths.size;
    (*buffer)->SaveData(&numAnimationPaths, sizeof(numAnimationPaths));

    BSTSmallArray<BSFixedString, 1>::iterator it = dataToSave.otherPaths.begin();
    BSTSmallArray<BSFixedString, 1>::iterator end = dataToSave.otherPaths.end();
    for (; it != end; ++it) {
        (*buffer)->SaveString(it->QString(), 0);
    }

    (*buffer)->SaveData(&dataToSave.bFirst, sizeof(dataToSave.bFirst));

    return kContinue;
}
}   // namespace ns_BGSAnimationSystemUtils_lambda_d31be99f_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f93fb0  game/ai/animation/BGSAnimationSystemUtils.cpp:880
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GetDynamicIdleFullFilePath {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// The race comes from the actor virtual dispatch before reading the process.
struct ActorMethods {
    void *preceding[145];
    TESRace *(*GetRace)(Actor *);
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    BSScrapArray() {}
    explicit BSScrapArray(unsigned count) {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(T));
    }
    T &operator[](unsigned i) { return static_cast<T *>(QBuffer())[i]; }
    __forceinline ~BSScrapArray() {
        T *item = static_cast<T *>(data);
        if (item) {
            if (size) {
                size_t count = size;
                do {
                    item->~T();
                    ++item;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
    }
};

extern const char str_empty[];
template <class Char, int N, class Policy> class BSStringT {
  public:
    Char buffer[N];
    Char *pString;
    unsigned short sLen, sMaxLen;
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    __forceinline BSStringT(const Char *text) : pString(0), sLen(0), sMaxLen(0) {
        size_t length = text ? strlen(text) : 0;
        size_t capacity = length + 1;
        if (capacity > sMaxLen) {
            pString = buffer;
            sMaxLen = N;
            if (capacity > sMaxLen)
                capacity = sMaxLen;
        }
        if (capacity <= length)
            length = capacity - 1;
        if (pString && text) {
            if (sMaxLen >= 1) {
                size_t bytes = sMaxLen < length ? sMaxLen : length;
                if (text + length > pString && pString + bytes > text)
                    memmove_s(pString, bytes, text, length);
                else
                    memcpy_s(pString, bytes, text, length);
                pString[length] = 0;
                sLen = static_cast<unsigned short>(length <= 65535 ? length : 65535);
            } else
                sLen = 0;
        }
    }
    ~BSStringT() { pString = 0; }
    const char *c_str() const { return pString ? pString : str_empty; }
    unsigned Length() const { return sLen == 65535 ? static_cast<unsigned>(strlen(pString)) : sLen; }
    bool Set(const Char *apString, size_t auiMaxLen = 0);
    BSStringT &operator+=(const Char *apString);
};
template <int N> class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
    typedef BSStringT<char, N, FixedLengthMemoryManagementPol> Base;

  public:
    BSStaticStringT() {}
    __forceinline explicit BSStaticStringT(const char *text) : Base(text) {}
};
typedef BSStaticStringT<260> Path;
typedef BSScrapArray<BSFixedString> PathArray;
class BGSAnimationSubGraphDataSingleton {
  public:
    bool RetrieveSubGraphData(unsigned auiRaceFormID, const SubgraphIdentifier &arIdentifier,
                              BSFixedString &arGraphName, PathArray &arAnimationPathA) const;
};
extern BGSAnimationSubGraphDataSingleton *BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

// The process is the receiver of GetSubGraphRootData.
extern bool AIProcess_GetSubGraphRootData(const AIProcess *, bool, BSScrapArray<BGSBehaviorRootData> &, bool);
namespace {
void StripPrefix(Path &, const BSFixedString &);
}

namespace FilePathUtilities {
bool NormPath(const char *, Path &, bool);
bool SplitPath(const char *, Path &, Path &);
} // namespace FilePathUtilities
namespace AnimationSystemUtils {
bool IsFileInHkxDB(const char *);
}
namespace DynamicIdleDataSingleton {
bool GetWildcardFilePath(const BSFixedString &, PathArray &, const Path &, size_t);
bool GetRandomFileName(TESObjectREFR &, PathArray &, Path &);
bool GetFilePath(const char *, TESObjectREFR &, Path &);
const char QReplaceSymbol();
const char QWildcardSymbol();
const BSFixedString &QSubgraphString();
const BSFixedString &QArchetypeString();
const BSFixedString &QDefaultArchetype();
const BSFixedString &QArchetypePrefix();
const BSFixedString &QFlavorString();
const BSFixedString &GetDefaultFlavor(const char *apSymbolReplace);
const BSFixedString &QFlavorPrefix();
} // namespace DynamicIdleDataSingleton

static inline int ComparePrefix(const char *path, size_t length, const char *token) {
    return _strnicmp(path, token, length);
}
namespace {
// src: PC_PDB_2019 0x140f93fb0
bool GetDynamicIdleFullFilePath(const BSFixedString &arsDirectory, Actor &arActor, Path &arOutPath,
                                const BGSKeyword *apArchetype, const BGSKeyword *apFlavor,
                                bool abAllowActiveButReleasedRoots, PathArray &arAnimationPathA,
                                int aiPathIndex, bool abAltAnimSearch, PathArray *apRandomAnimA,
                                bool abFirstC) {
    using namespace DynamicIdleDataSingleton;
    bool found = false;
    if (arsDirectory.QLength()) {
        const char *directory = arsDirectory.QString();
        const char *endDir = directory + arsDirectory.QLength();
        const char *symbol = strchr(directory, QReplaceSymbol());
        Path sparseDirectory;
        bool usedArchetype = false;
        bool morePaths = false;
        while (symbol && directory < endDir) {
            char pbuffer[260] = {0};
            strncpy_s(pbuffer, symbol - directory + 1, directory, symbol - directory);
            Path preString(pbuffer);
            sparseDirectory += preString.c_str();
            Path skeyword;
            size_t skip = 0;
            // Only a recognized token consumes the replacement marker.
            if (!ComparePrefix(symbol + 1, QSubgraphString().QLength(), QSubgraphString().QString())) {
                skip = QSubgraphString().QLength();
                ++symbol;
                if (aiPathIndex == -1) {
                    TESRace *race = (*reinterpret_cast<ActorMethods **>(&arActor))->GetRace(&arActor);
                    AIProcess *process = arActor.pCurrentProcess;
                    BSScrapArray<BGSBehaviorRootData> activeBehaviorRootA;
                    AIProcess_GetSubGraphRootData(process, true, activeBehaviorRootA, abAllowActiveButReleasedRoots);
                    BSFixedString fullGraphName;
                    unsigned index = -1;
                    BGSBehaviorRootData *root = static_cast<BGSBehaviorRootData *>(activeBehaviorRootA.data);
                    for (unsigned i = 0; i < activeBehaviorRootA.size && index == -1; ++i, ++root)
                        if (root->bFirstPerson == abFirstC)
                            index = i;
                    if (index < activeBehaviorRootA.size)
                        BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->RetrieveSubGraphData(race->iFormID,
                                                            activeBehaviorRootA[index].Identifier,
                                                            fullGraphName, arAnimationPathA);
                    aiPathIndex = 0;
                }
                if (aiPathIndex >= 0 && static_cast<unsigned>(aiPathIndex) < arAnimationPathA.size)
                    skeyword.Set(arAnimationPathA[aiPathIndex].QString());
                if (++aiPathIndex < static_cast<int>(arAnimationPathA.size))
                    morePaths = true;
                found = true;
            } else if (!ComparePrefix(symbol + 1, QArchetypeString().QLength(), QArchetypeString().QString())) {
                skip = QArchetypeString().QLength();
                ++symbol;
                if (apArchetype) {
                    skeyword.Set(apArchetype->GetFormEditorID());
                    usedArchetype = true;
                } else {
                    skeyword.Set(QDefaultArchetype().QString());
                }
                StripPrefix(skeyword, QArchetypePrefix());
                found = true;
            } else if (!ComparePrefix(symbol + 1, QFlavorString().QLength(), QFlavorString().QString())) {
                skip = QFlavorString().QLength();
                ++symbol;
                skeyword.Set(apFlavor ? apFlavor->GetFormEditorID() : GetDefaultFlavor(symbol).QString());
                StripPrefix(skeyword, QFlavorPrefix());
                found = true;
            }
            sparseDirectory += skeyword.c_str();
            directory = symbol + skip;
            symbol = strchr(directory, QReplaceSymbol());
        }
        if (directory < endDir) {
            Path tail;
            tail.Set(directory, endDir - directory);
            sparseDirectory += tail.c_str();
        }
        Path normalizedPath;
        FilePathUtilities::NormPath(sparseDirectory.c_str(), normalizedPath, true);
        const char *wildcard = strchr(normalizedPath.c_str(), QWildcardSymbol());
        if (wildcard) {
            found = false;
            Path sdir, swildCard;
            PathArray randomAnimA(6);
            if (FilePathUtilities::SplitPath(normalizedPath.c_str(), sdir, swildCard)) {
                sdir += "\\";
                BSFixedString fsdir(sdir.c_str());
                if (abAltAnimSearch) {
                    if (apRandomAnimA)
                        GetWildcardFilePath(fsdir, *apRandomAnimA, swildCard,
                                            wildcard - normalizedPath.c_str() - sdir.Length());
                } else if (GetWildcardFilePath(fsdir, randomAnimA, swildCard,
                                               wildcard - normalizedPath.c_str() - sdir.Length()) &&
                           morePaths) {
                    sdir += "alt_";
                    sdir += swildCard.c_str();
                    BSFixedString saltWildcard(sdir.c_str());
                    GetDynamicIdleFullFilePath(saltWildcard, arActor, arOutPath, apArchetype, apFlavor,
                                               abAllowActiveButReleasedRoots, arAnimationPathA, 0, true,
                                               &randomAnimA, abFirstC);
                }
                found = GetRandomFileName(arActor, randomAnimA, arOutPath);
            }
        } else if (!strrchr(normalizedPath.c_str(), '.')) {
            found = GetFilePath(normalizedPath.c_str(), arActor, arOutPath);
        } else if (found) {
            if (morePaths && !AnimationSystemUtils::IsFileInHkxDB(normalizedPath.c_str()))
                found = false;
            else
                arOutPath.Set(normalizedPath.c_str());
        } else
            usedArchetype = false;
        if (!found) {
            if (morePaths)
                found = GetDynamicIdleFullFilePath(arsDirectory, arActor, arOutPath, apArchetype, apFlavor,
                                                   abAllowActiveButReleasedRoots, arAnimationPathA, aiPathIndex,
                                                   abAltAnimSearch, apRandomAnimA, abFirstC);
            // The fallback writes the output, but its result does not replace the previous status.
            if (!found && usedArchetype)
                GetDynamicIdleFullFilePath(arsDirectory, arActor, arOutPath, 0, apFlavor,
                                           abAllowActiveButReleasedRoots, arAnimationPathA, aiPathIndex,
                                           abAltAnimSearch, apRandomAnimA, abFirstC);
        }
    }
    return found;
}
} // namespace
}   // namespace ns_GetDynamicIdleFullFilePath
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f95530  bscore/BSTObjectArena.h:401
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTObjectArena_ForEach_lambda_338fdea3 {
#define BSTARRAY_SPECIAL_MEMBERS


class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  void *QBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }

  unsigned int uiAllocSize : 31;
  unsigned int uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;
};

template <class T> struct SmallArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  ~SmallArray() {
    if (QBuffer()) {
      DestructItems(size);
      Deallocate();
      size = 0;
    }
  }
  void DestructItems(unsigned int auiCount) {
    T *pItem = static_cast<T *>(QBuffer());
    for (unsigned int i = 0; i < auiCount; ++i, ++pItem)
      pItem->~T();
  }
  T *begin() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer());
    return pItem;
  }
  T *end() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer()) + size;
    return pItem;
  }
};



struct SubGraphData {
  SubGraphData();

  SubgraphIdentifier Identifier;
  SmallArray<const BGSKeyword *> ActorKeywordA, TargetKeywordA;
  SmallArray<BSFixedString> AnimationPathA;
  unsigned int eRole;
  BSFixedString GraphName;
  unsigned int uiRank, uiOrder;
  unsigned short OwnedRaceIndex;
  bool bFirst;
};

struct BGSAnimationSubGraphDataSingleton {
  bool RetrieveSubGraphData(unsigned int auiRaceFormID, const SubgraphIdentifier &arIdentifier,
                            SubGraphData &arSubgraphData) const;
};

extern BGSAnimationSubGraphDataSingleton *BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveString(const char *apString, unsigned int aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int auiFlags);
  template <class T> __forceinline void Write(T aValue) {
    unsigned int uiEnd = iBufferPosition + sizeof(T);
    if (uiEnd > iBufferSize)
      ExpandBuffer(uiEnd);
    *reinterpret_cast<T *>(pBuffer + iBufferPosition) = aValue;
    iBufferPosition = uiEnd;
  }
  template <class T> __forceinline void SaveData(const T *apData, unsigned int auiSize = sizeof(T), unsigned int auiFlags = 0) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), auiFlags);
  }

protected:
  void ExpandBuffer(unsigned int auiMinSize);

public:
  char *pBuffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};


namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct SaveRootDataFunctor {
  BGSSaveGameBuffer *&pBuffer;
  const TESForm *pRace;

  __forceinline BSContainer::ForEachResult operator()(const BGSBehaviorRootData &arData) const {
    SubGraphData data;
    BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->RetrieveSubGraphData(pRace->iFormID, arData.Identifier, data);
    pBuffer->SaveString(data.GraphName.QString(), 0);
    unsigned int uiCount = data.AnimationPathA.size;
    pBuffer->SaveData(&uiCount);
    for (BSFixedString &path : data.AnimationPathA)
      pBuffer->SaveString(path.QString(), 0);
    pBuffer->SaveData(&data.bFirst);
    return BSContainer::kContinue;
  }
};

struct BehaviorRootArena {
  struct Page {
    char buffer[sizeof(BGSBehaviorRootData) * 32];
    Page *pNext;
  };

  void *pScrapHeap;
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
};

// BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>::ForEach<lambda_338fdea3...>, as a plain function.
// src: PC_PDB_2019 0x140f95530
BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_338fdea3(const BehaviorRootArena *self, const SaveRootDataFunctor &aFunctor) {
  BehaviorRootArena::Page *pPage = self->pHead;
  unsigned int uiRemaining = self->Size;
  char *pPos = self->pCurrHeadPos;
  char *pPageEnd = pPage->buffer + sizeof(pPage->buffer);
  while (uiRemaining) {
    --uiRemaining;
    if (aFunctor(*reinterpret_cast<BGSBehaviorRootData *>(pPos)) == BSContainer::kStop)
      return BSContainer::kStop;
    pPos += sizeof(BGSBehaviorRootData);
    if (pPos >= pPageEnd) {
      pPage = pPage->pNext;
      if (pPage) {
        pPos = pPage->buffer;
        pPageEnd = pPage->buffer + sizeof(pPage->buffer);
      }
    }
  }
  return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_338fdea3
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f958b0  bscore/BSTObjectArena.h:401
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTObjectArena_ForEach_lambda_d31be99f {
#define BSTARRAY_SPECIAL_MEMBERS


class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  void *QBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }

  unsigned int uiAllocSize : 31;
  unsigned int uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;
};

template <class T> struct SmallArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  ~SmallArray() {
    if (QBuffer()) {
      DestructItems(size);
      Deallocate();
      size = 0;
    }
  }
  void DestructItems(unsigned int auiCount) {
    T *pItem = static_cast<T *>(QBuffer());
    for (unsigned int i = 0; i < auiCount; ++i, ++pItem)
      pItem->~T();
  }
  T *begin() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer());
    return pItem;
  }
  T *end() {
    T *pItem;
    if (!size)
      pItem = 0;
    else
      pItem = static_cast<T *>(QBuffer()) + size;
    return pItem;
  }
};



struct SubGraphData {
  SubGraphData();

  SubgraphIdentifier Identifier;
  SmallArray<const BGSKeyword *> ActorKeywordA, TargetKeywordA;
  SmallArray<BSFixedString> AnimationPathA;
  unsigned int eRole;
  BSFixedString GraphName;
  unsigned int uiRank, uiOrder;
  unsigned short OwnedRaceIndex;
  bool bFirst;
};

struct BGSAnimationSubGraphDataSingleton {
  bool RetrieveSubGraphData(unsigned int auiRaceFormID, const SubgraphIdentifier &arIdentifier,
                            SubGraphData &arSubgraphData) const;
};

extern BGSAnimationSubGraphDataSingleton *BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveString(const char *apString, unsigned int aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int auiFlags);
  template <class T> __forceinline void Write(T aValue) {
    unsigned int uiEnd = iBufferPosition + sizeof(T);
    if (uiEnd > iBufferSize)
      ExpandBuffer(uiEnd);
    *reinterpret_cast<T *>(pBuffer + iBufferPosition) = aValue;
    iBufferPosition = uiEnd;
  }
  template <class T> __forceinline void SaveData(const T *apData, unsigned int auiSize = sizeof(T), unsigned int auiFlags = 0) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), auiFlags);
  }

protected:
  void ExpandBuffer(unsigned int auiMinSize);

public:
  char *pBuffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};


namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct SaveRootDataFunctor {
  BGSSaveGameBuffer *&pBuffer;
  const TESForm *pRace;

  __forceinline BSContainer::ForEachResult operator()(const BGSBehaviorRootData &arData) const {
    SubGraphData data;
    BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->RetrieveSubGraphData(pRace->iFormID, arData.Identifier, data);
    unsigned int eRole = data.eRole;
    pBuffer->SaveData(&eRole);
    pBuffer->SaveString(data.GraphName.QString(), 0);
    unsigned int uiCount = data.AnimationPathA.size;
    pBuffer->SaveData(&uiCount);
    for (BSFixedString &path : data.AnimationPathA)
      pBuffer->SaveString(path.QString(), 0);
    pBuffer->SaveData(&data.bFirst);
    return BSContainer::kContinue;
  }
};

struct BehaviorRootArena {
  struct Page {
    char buffer[sizeof(BGSBehaviorRootData) * 32];
    Page *pNext;
  };

  void *pScrapHeap;
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
};

// BSTObjectArena<BGSBehaviorRootData,BSTObjectArenaScrapAlloc,32>::ForEach<lambda_d31be99f...>, as a plain function.
// src: PC_PDB_2019 0x140f958b0
BSContainer::ForEachResult BSTObjectArena_ForEach_lambda_d31be99f(const BehaviorRootArena *self, const SaveRootDataFunctor &aFunctor) {
  BehaviorRootArena::Page *pPage = self->pHead;
  unsigned int uiRemaining = self->Size;
  char *pPos = self->pCurrHeadPos;
  char *pPageEnd = pPage->buffer + sizeof(pPage->buffer);
  while (uiRemaining) {
    --uiRemaining;
    if (aFunctor(*reinterpret_cast<BGSBehaviorRootData *>(pPos)) == BSContainer::kStop)
      return BSContainer::kStop;
    pPos += sizeof(BGSBehaviorRootData);
    if (pPos >= pPageEnd) {
      pPage = pPage->pNext;
      if (pPage) {
        pPos = pPage->buffer;
        pPageEnd = pPage->buffer + sizeof(pPage->buffer);
      }
    }
  }
  return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_d31be99f
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f96490  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_27d4e7fb {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationSystemUtils_VisithkbGraphFunctor_lambda_27d4e7fb_operator_call(void* target, uint64_t* entry);

struct BSAnimationGraphManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spBoundChannelA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spBumpedChannelA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* spGraphA_ExtendedBuffer_Core_Buffer;
        uint64_t localEntries[1];
    };
    uint32_t spGraphA_iSize;
    uint32_t unk54;
    uint64_t spSubManagersA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t EventQueueA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t VariableCache_VariableCacheA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t VariableCache_VariableQuickLookupA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t VariableCache_rLock;
    uint64_t VariableCache_spGraphToCacheFor;
    BSSpinLock lock;
    uint64_t slDependentManagerLock;
    uint32_t uiActiveGraph;
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_lambda_27d4e7fb(BSAnimationGraphManager* self, void* arFunctorC)
{
    ContextScope context(0x73);
    Locker locker(&self->lock);
    uint32_t index = self->uiActiveGraph;
    if (index < self->spGraphA_iSize) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->spGraphA_ExtendedBuffer_Core_Buffer;
        AnimationSystemUtils_VisithkbGraphFunctor_lambda_27d4e7fb_operator_call(arFunctorC, &entries[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_27d4e7fb

// @f4 0x140f96550  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_b74c0df3 {
extern __declspec(thread) uint32_t etMemContextS;  // the thread's memory-context id

// Saves the thread's memory-context id, sets a new one and restores it on exit.
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiSavedContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSavedContext; }

    uint32_t uiSavedContext;
};

class hkbCharacter;

namespace BSBehaviorGraphSwapUtils {
bool IsCharacterInReferencePoseState(hkbCharacter& arCharacter);
}

extern void* BShkbAnimationGraph_GraphTypeName;

class BShkbAnimationGraph {
public:
    uint8_t auiData[0x1c8];
    uint8_t kCharacter[8];  // +0x1C8: hkbCharacter

    hkbCharacter& GetCharacter() { return *reinterpret_cast<hkbCharacter*>(kCharacter); }
};

void** BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* apGraph);

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// Array with room for N elements inline (here N is 1, so the inline element shares pHeap's slot); bit 31 of the capacity word marks the inline storage.
template <class T, uint32_t N>
class BSTSmallArray {
public:
    uint32_t size() const { return uiSize; }
    const T* data() const { return (uiCapacity & 0x80000000) ? reinterpret_cast<const T*>(&pHeap) : pHeap; }
    const T& operator[](uint32_t auiIndex) const { return data()[auiIndex]; }

    uint32_t uiCapacity;  // +0x00
    uint32_t uiPad04;
    T* pHeap;             // +0x08, or the first inline element
    uint32_t uiSize;      // +0x10
};

class BSAnimationGraphEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};


class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    template <class T>
    void VisitActiveGraph(const T& arFunctorC) const;

    uint8_t auiData10[0x30];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;  // +0x40
    uint8_t auiData58[0x70];
    mutable BSSpinLock slUpdateLock;  // +0xC8
    BSSpinLock slDependentManagerLock;  // +0xD0
    uint32_t uiActiveGraph;  // +0xD8
    uint32_t uiGenerateDepth;  // +0xDC
};

// The closure of the lambda in the caller: captures the result by reference. Its call sets the result to
// whether the character is in its reference pose.
struct Unknown_Lambda {
    bool* pbResult;
};

namespace AnimationSystemUtils {
// Calls the wrapped functor with the character of a behavior graph (written out in VisitActiveGraph).
template <class F>
class VisithkbGraphFunctor {
public:
    F* pFunctor;
};
}

// src: PC_PDB_2019 0x140f96550
template <>
void BSAnimationGraphManager::VisitActiveGraph<AnimationSystemUtils::VisithkbGraphFunctor<Unknown_Lambda> >(const AnimationSystemUtils::VisithkbGraphFunctor<Unknown_Lambda>& arFunctorC) const
{
    MemoryContextScope kScope(0x73);
    BSAutoLock<BSSpinLock> kAutoLock(slUpdateLock);
    if (uiActiveGraph < spGraphA.size()) {
        const BSTSmartPointer<BShkbAnimationGraph>& rspGraph = spGraphA[uiActiveGraph];
        if (rspGraph) {
            if (*BShkbAnimationGraph_GetGraphTypeImpl(rspGraph) == BShkbAnimationGraph_GraphTypeName) {
                hkbCharacter& rCharacter = rspGraph->GetCharacter();
                Unknown_Lambda* pFunctor = arFunctorC.pFunctor;
                *pFunctor->pbResult = BSBehaviorGraphSwapUtils::IsCharacterInReferencePoseState(rCharacter);
            }
        }
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_b74c0df3

// @f4 0x140f96790  bsanimation/bstobjectdictionary.h:70
namespace ns_BSTObjectDictionary_ctor {
// src: PC_PDB_2019 0x140f96790
// BSTObjectDictionary<BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy> >,
//     BSFixedString, ResponseDefinitionMissPolicy, PreloadResponsesInitializationPolicy>::BSTObjectDictionary()
// (BGSAnimationSystemUtils.cpp): registers the singleton, constructs the empty definition map and its lock, then lets
// the initialization policy preload the responses.

class DoNothingUnhandledPolicy;
struct BSTSmartPointerIntrusiveRefCount;
struct BSTDefaultScatterTable;
struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 (BSResponse)
template <class Key, class Context, class Data, class UnhandledPolicy>
class BSResponse;

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefCountPolicy>
class BSTSmartPointer;

extern const unsigned int BSTScatterTableKernel_deadbeef_BSResponse;   // 0xdeadbeef: end-of-chain sentinel of this map type

// src: PC_PDB_2019 (BSTHashMap<K, V, BSTDefaultScatterTable>, reduced to its empty construction)
template <class Key, class Value, class Table>
class BSTHashMap
{
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiLastFree(0), pSentinel(&BSTScatterTableKernel_deadbeef_BSResponse), pEntries(0) {}

    char pad00[0x0c];
    unsigned int uiCapacity;   // 0c
    unsigned int uiFree;       // 10
    unsigned int uiLastFree;   // 14
    const void* pSentinel;     // 18
    char pad20[0x28 - 0x20];
    void* pEntries;            // 28
};

// src: PC_PDB_2019 (ResponseDefinitionMissPolicy<T, Key>)
template <class T, class Key>
class ResponseDefinitionMissPolicy
{
public:
    virtual ~ResponseDefinitionMissPolicy() {}
};

// src: PC_PDB_2019 (PreloadResponsesInitializationPolicy<T, Key>)
template <class T, class Key>
class PreloadResponsesInitializationPolicy
{
public:
    virtual ~PreloadResponsesInitializationPolicy() {}

protected:
    void Initialize(BSTHashMap<Key, T, BSTDefaultScatterTable>& arMap);
};

typedef BSTSmartPointer<BSResponse<BSFixedString, Actor, BSFixedString, DoNothingUnhandledPolicy>,
    BSTSmartPointerIntrusiveRefCount> ResponsePtr;

template <class T, class Key, template <class, class> class MissPolicy, template <class, class> class InitPolicy>
class BSTObjectDictionary;

typedef BSTObjectDictionary<ResponsePtr, BSFixedString, ResponseDefinitionMissPolicy, PreloadResponsesInitializationPolicy>
    ResponseDictionary;

extern ResponseDictionary* BSTSingletonSDMBase_pinstanceS_BSResponse;   // BSTSingletonSDM<ResponseDictionary>::pinstanceS

// src: PC_PDB_2019 (BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer>, reduced)
template <class T, class Op>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BSResponse = static_cast<T*>(this); }

    char bInitialized;   // 00
};

// BSSpinLock as the game constructs it (its inline constructor clears both fields; include/BSSpinLock.h has no
// constructor, so it is supplied here by a derived type with the same layout).
struct ConstructedSpinLock : public BSSpinLock
{
    ConstructedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T, class Key, template <class, class> class MissPolicy, template <class, class> class InitPolicy>
class BSTObjectDictionary :
    public BSTSingletonSDM<BSTObjectDictionary<T, Key, MissPolicy, InitPolicy>, BSTSingletonSDMOpStaticBuffer>,
    public MissPolicy<T, Key>,
    public InitPolicy<T, Key>
{
public:
    BSTObjectDictionary();

    BSTHashMap<Key, T, BSTDefaultScatterTable> mObjectDefinitions;   // 18
    ConstructedSpinLock slDefinitionLock;                            // 48
};

template <class T, class Key, template <class, class> class MissPolicy, template <class, class> class InitPolicy>
BSTObjectDictionary<T, Key, MissPolicy, InitPolicy>::BSTObjectDictionary()
{
    InitPolicy<T, Key>::Initialize(mObjectDefinitions);
}

template ResponseDictionary::BSTObjectDictionary();
}   // namespace ns_BSTObjectDictionary_ctor

// @f4 0x140f97cc0  game/ai/animation/BGSAnimationSystemUtils.cpp:488
namespace ns_SubBehaviorLoadingFunctor_operator_call {
struct SubgraphIdentifier;
class ScrapHeap;
class BShkbAnimationGraph;

namespace BSStringPool {
    class Entry;
}

namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue,
        SkipChildren
    };
}

enum SEX {
};

enum IO_TASK_PRIORITY {
};

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& aOther);
    BSFixedString(BSFixedString&& aOther);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

void SubgraphIdentifier_ctor_BSSubGraphDataTypes(struct SubgraphIdentifier* aIdentifier);   // SubgraphIdentifier::SubgraphIdentifier
void SubgraphHandle_ctor_BSSubGraphDataTypes(struct SubgraphHandle* aHandle);           // SubgraphHandle::SubgraphHandle

struct SubgraphIdentifier
{
    SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }

    unsigned __int64 ulIdentifier;
};

struct SubgraphHandle
{
    SubgraphHandle() { SubgraphHandle_ctor_BSSubGraphDataTypes(this); }

    unsigned __int64 ulHandle;
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple(const TFirst& aFirst, const TSecond& aSecond) : first(aFirst), second(aSecond) {}
    BSTTuple(const BSTTuple& aOther) : first(aOther.first), second(aOther.second) {}
    BSTTuple(BSTTuple&& aOther) : first(static_cast<TFirst&&>(aOther.first)), second(static_cast<TSecond&&>(aOther.second)) {}

    TFirst first;
    TSecond second;
};

struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

template <class T, class TAllocator, int Count>
class BSTObjectArena : public TAllocator
{
public:
    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

private:
    void* Reserve();

public:
    unsigned int Add(T&& aValue)
    {
        T* pValue = static_cast<T*>(Reserve());
        if (pValue)
            new (pValue) T(static_cast<T&&>(aValue));
        return 0;
    }

    struct Page
    {
        uint8_t unknown000[Count * sizeof(T)];
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
    uint32_t unknown03c;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> BSFixedStringArena;

template <int Count>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize & 0x7fffffff; }
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? inlineBuffer : pBuffer; }

    unsigned int uiAllocSize;
    uint32_t unknown004;
    union {
        void* pBuffer;
        uint8_t inlineBuffer[Count];
    };
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<TAllocator> allocatorFunctor(this);
        unsigned int index = AddUninitialized(allocatorFunctor, this->QAllocSize(), sizeof(T));
        if (index != static_cast<unsigned int>(-1))
        {
            T* pItem = static_cast<T*>(this->QBuffer()) + index;
            if (pItem)
                *pItem = aItem;
        }
        return index;
    }
};

template <class T, int Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<Count * static_cast<int>(sizeof(T))> >
{
};


class TESForm
{
public:
    virtual ~TESForm();

    unsigned int GetFormID() const { return formID; }

    uint8_t unknown008[0xc];
    unsigned int formID;
    uint8_t unknown018[0x8];
};

class TESRace : public TESForm
{
public:
    uint8_t unknown020[0x6d8 - 0x20];
};

class TESObjectREFRInterveningBases
{
public:
    virtual ~TESObjectREFRInterveningBases();

    uint8_t unknown028[0x28];
};

class TESObjectREFR : public TESForm, public TESObjectREFRInterveningBases, public IKeywordFormBase
{
public:
    uint8_t unknown058[0x110 - 0x58];
};

class Actor : public TESObjectREFR
{
public:
    SEX GetAnimationSex() const;
};

template <class T>
class BSScrapArray
{
public:
    uint8_t unknown000[0x18];
};

class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role
    {
    };

    bool GetMatchedSubGraphData(unsigned int aRaceFormID, const Role& aRole, const IKeywordFormBase& aKeywordForm, const BSScrapArray<IKeywordFormBase const*>& aTargetA, bool aThird, SubgraphIdentifier& aIdentifier, BSFixedString& aGraphName, BSFixedStringArena& aAnimationPathA) const;
};

class BSBehaviorGraphSwapSingleton
{
public:
    bool InitializeSubGraph(BShkbAnimationGraph& aAnimGraph, const BSFixedString& aGraphName, const BSFixedStringArena& aAnimationPathA, const BSFixedStringArena& aDynamicAnimationsA, const IO_TASK_PRIORITY& aPriority, SubgraphHandle& aHandle);
};

class BShkbAnimationGraphSwapData;

class BShkbAnimationGraph
{
public:
    uint8_t unknown000[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;
    uint8_t unknown03a8[0x3d0 - 0x3a8];
};

namespace InteractionUtils {
    bool GatherPreloadAnimations(const TESRace& aRace, const TESObjectREFR& aActor, const SubgraphIdentifier& aIdentifier, SEX aSex, bool aThird, BSFixedStringArena& aDynamicAnimationsA);
}

extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;   // the animation subgraph data singleton instance
extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;        // the behavior graph swap singleton instance

namespace {

    struct SubBehaviorLoadingFunctor
    {
        BSContainer::ForEachResult operator()(BShkbAnimationGraph& arAnimGraph);

        BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>& rIdleManagerRootsA;
        const TESRace& rRaceC;
        const BGSAnimationSubGraphDataSingleton::Role eRoleC;
        const Actor& rActorC;
        const BSScrapArray<IKeywordFormBase const*>& rTargetAC;
        const IO_TASK_PRIORITY ePriorityC;
        BSTSmallArray<SubgraphHandle, 2>& rHandleContainer;
        BSTSmallArray<SubgraphIdentifier, 2>& rIDContainer;
        bool bThird;
        bool bSuccess;
    };

}

// src: PC_PDB_2019 0x140f97cc0
BSContainer::ForEachResult SubBehaviorLoadingFunctor::operator()(BShkbAnimationGraph& arAnimGraph)
{
    if (arAnimGraph.pSwapData)
    {
        BSFixedString graphName;
        BSFixedStringArena animationPathA;
        SubgraphIdentifier identifier;

        if (BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->GetMatchedSubGraphData(rRaceC.GetFormID(), eRoleC, rActorC, rTargetAC, !bThird, identifier, graphName, animationPathA))
        {
            BSFixedStringArena dynamicAnimationsToLoadA;

            if (static_cast<unsigned int>(eRoleC) <= 1)
                InteractionUtils::GatherPreloadAnimations(rRaceC, rActorC, identifier, rActorC.GetAnimationSex(), !bThird, dynamicAnimationsToLoadA);

            SubgraphHandle subgraphHandle;

            if (BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->InitializeSubGraph(arAnimGraph, graphName, animationPathA, dynamicAnimationsToLoadA, ePriorityC, subgraphHandle))
            {
                bSuccess = true;
                rHandleContainer.Add(subgraphHandle);
                rIDContainer.Add(identifier);
                rIdleManagerRootsA.Add(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>(BSTTuple<BSFixedString, bool>(graphName, !bThird), identifier));
            }
        }
    }

    bThird = false;
    return BSContainer::Continue;
}
}   // namespace ns_SubBehaviorLoadingFunctor_operator_call
