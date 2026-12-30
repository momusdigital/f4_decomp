// Functions of game/ai/animation/BGSAnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include <stdlib.h>
#include "shared/SubgraphHandle.h"
#include "IKeywordFormBase.h"
#include "shared/SubgraphIdentifier.h"
#include "AIProcess.h"
#include "BSScrapArray.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "TESObjectREFR.h"
#include "types/BSAnimationGraphManager.h"
#include "types/ScrapHeap.h"

// @f4 0x140f917c0  game/ai/animation/BGSAnimationSystemUtils.cpp:554
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSubGraphDataSingleton_BSScrapArray {
// BGSAnimationSystemUtils::RequestAnimationSubGraph: asks the actor's animation graph manager to visit its graphs
// and collects subgraph requests for the actor's current process.

class MiddleHighProcess;
struct ChunkIter;

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t unk04;
    union {
        void* heap;
        char buffer[N];
    };
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTObjectArenaScrapAllocBase_ctor(void* allocBase);


template <class T>
struct BSTSmallArrayLocal {
    BSTSmallArrayHeapAllocator<16> alloc;
    BSTArrayBase base;
    BSTSmallArrayLocal() {
        alloc.capacity = 0;
        alloc.isLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    ~BSTSmallArrayLocal() {
        if (alloc.isLocal || alloc.heap) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&alloc);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

template <class T> struct BSScrapArray { void* a; void* b; uint32_t c; };
typedef BSTSmallArrayLocal<SubgraphHandle> SubgraphHandleArray;

struct BSAnimationGraphManager {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct SpGraphManager {
    BSAnimationGraphManager* p;
    SpGraphManager() : p(0) {}
    ~SpGraphManager() {
        BSAnimationGraphManager* obj = p;
        if (obj && _InterlockedDecrement((long*)&obj->refCount) == 0)
            obj->DeleteThis(1);
    }
};

struct IAnimationGraphManagerHolder {
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManager(SpGraphManager& out);
};


struct ChunkIter {
    uint8_t allocBase[8];
    void* head;
    void** tail;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    ChunkIter() {
        BSTObjectArenaScrapAllocBase_ctor(this);
        head = 0;
        tail = &head;
        unk18 = 0;
        unk20 = 0;
        unk28 = 0;
        unk30 = 0;
        unk38 = 0;
    }
};
void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaScrapAlloc(ChunkIter* iter, void* process);
void BSTObjectArena_dtor_BSTTuple_BSFixedString_bool_SubgraphIdentifier(ChunkIter* iter);

struct ChunkQueue : ChunkIter {
    ~ChunkQueue() { BSTObjectArena_dtor_BSTTuple_BSFixedString_bool_SubgraphIdentifier(this); }
};

class Actor {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void Unk4C();
    virtual void Unk4D();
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
    virtual void Unk70();
    virtual void Unk71();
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
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual AIProcess* GetMiddleHighProcess();
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    IAnimationGraphManagerHolder graphHolder;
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
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t pSinksA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    AIProcess* pCurrentProcess;
};

struct VisitFunctor {
    ChunkIter* queue;
    AIProcess* process;
    uint32_t role;
    Actor* actor;
    const BSScrapArray<const IKeywordFormBase*>* targets;
    uint32_t priority;
    SubgraphHandleArray* handles;
    SubgraphHandleArray* ids;
    bool first;
    bool result;
};

struct VisitRef { VisitFunctor* f; };

void BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor(BSAnimationGraphManager* mgr, VisitRef* visitor);

namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f917c0
bool RequestAnimationSubGraph(const Actor& arActorC, const uint32_t& areRole, const BSScrapArray<const IKeywordFormBase*>& arTargetA, const uint32_t& arePriorityC, SubgraphHandleArray& arSubGraphHandleA)
{
    SpGraphManager spgraphManager;
    SubgraphHandleArray subGraphIDA;
    Actor* actor = (Actor*)&arActorC;
    if (actor->graphHolder.GetAnimationGraphManager(spgraphManager)) {
        BSAnimationGraphManager* mgr = spgraphManager.p;
        AIProcess* process = actor->GetMiddleHighProcess();
        if (process) {
            bool r;
            {
                ChunkQueue queue;
                VisitFunctor f;
                f.queue = &queue;
                f.process = process;
                f.role = areRole;
                f.actor = actor;
                f.targets = &arTargetA;
                f.priority = arePriorityC;
                f.handles = &arSubGraphHandleA;
                f.ids = &subGraphIDA;
                f.first = true;
                f.result = false;
                VisitRef ref;
                ref.f = &f;
                BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor(mgr, &ref);
                r = f.result;
                if (r && actor->pCurrentProcess)
                    BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaScrapAlloc(&queue, actor->pCurrentProcess);
            }
            if (r)
                return true;
        }
    }
    return false;
}
}
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSubGraphDataSingleton_BSScrapArray

// @f4 0x140f91980  game/ai/animation/BGSAnimationSystemUtils.cpp:570
namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BSAnimationGraphManager {
enum IO_TASK_PRIORITY {};
namespace BGSAnimationSubGraphDataSingleton { enum Role {}; }

extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[]; // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char buffer[16];
  };
};

struct ScrapFunctor { const void *const *vtable; void *allocator; };

extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, ScrapFunctor &arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase *self, ScrapFunctor &arFunctor, unsigned int auiAllocSize, unsigned int auiElemSize) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self) throw();

template <class T> struct BSScrapArray {
  BSScrapArrayAllocator a;
  BSTArrayBase b;
  BSScrapArray() throw() {
    a.heap = 0;
    a.data = 0;
    a.capacity = 0;
    BSTArrayBase_ctor(&b);
    ScrapFunctor f;
    f.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    f.allocator = &a;
    BSTArrayBase_InitialReserve(&b, f, 1, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (a.data) {
      BSScrapArrayAllocator_Deallocate(&a);
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
  }
  void push_back(const T &v) throw() {
    ScrapFunctor f;
    f.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    f.allocator = &a;
    T *p = &static_cast<T *>(a.data)[BSTArrayBase_AddUninitialized(&b, f, a.capacity, sizeof(T))];
    if (p)
      *p = v;
  }
};

template <class T, unsigned N> struct BSTSmallArray {
  BSTSmallArrayHeapAllocatorCore a;
  BSTArrayBase b;
  BSTSmallArray() throw() {
    a.capacity = 0;
    a.local = 1;
    BSTArrayBase_ctor(&b);
  }
  ~BSTSmallArray() throw() {
    if (a.local ? a.buffer : a.heap) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(&a);
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
  }
};

template <class A, class B> struct BSTTuple { A first; B second; };

class ChunkQueue : private BSTObjectArenaScrapAllocBase {
public:
  typedef BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> Value;
  struct Page { Value entries[32]; Page *next; };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  ChunkQueue() throw()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0), size(0) {}
  ~ChunkQueue() throw();
};

class Actor;
struct ActorVtbl {
  void *pad[145];
  void *(*GetSubGraphOwner)(const Actor *);
};
class Actor {
public:
  ActorVtbl *vtbl;
  char pad[0x2f8];
  AIProcess *currentProcess;
};

struct SubBehaviorLoadingFunctor {
  ChunkQueue *pIdleManagerRoots;
  void *pOwner;
  BGSAnimationSubGraphDataSingleton::Role eRole;
  const Actor *pActor;
  BSScrapArray<const IKeywordFormBase *> *pTargetA;
  IO_TASK_PRIORITY ePriority;
  BSTSmallArray<SubgraphHandle, 2> *pSubGraphHandleA;
  BSTSmallArray<SubgraphIdentifier, 2> *pSubGraphIDA;
  bool bFirst;
  bool bSuccess;
};
template <class F> struct VisithkbGraphFunctor { F *pFunctor; };

extern void BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor(const BSAnimationGraphManager *self, const VisithkbGraphFunctor<SubBehaviorLoadingFunctor> &arFunctorC) throw();
extern void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaScrapAlloc(ChunkQueue &arIdleManagerRoots, AIProcess &arMiddleHighProcess) throw();

namespace BGSAnimationSystemUtils {
// src: PC_PDB_2019 0x140f91980
bool RequestAnimationSubGraph(const Actor &arActorC, const BSAnimationGraphManager &arAnimationGraphManager,
                              const BGSAnimationSubGraphDataSingleton::Role &areRole, const IKeywordFormBase &arTarget,
                              const IO_TASK_PRIORITY &arePriorityC, BSTSmallArray<SubgraphHandle, 2> &arSubGraphHandleA) {
  BSScrapArray<const IKeywordFormBase *> targetA;
  targetA.push_back(&arTarget);
  BSTSmallArray<SubgraphIdentifier, 2> subGraphIDA;
  bool bResult = false;
  void *pOwner = arActorC.vtbl->GetSubGraphOwner(&arActorC);
  if (pOwner) {
    ChunkQueue idleManagerRoots;
    SubBehaviorLoadingFunctor functor;
    functor.pIdleManagerRoots = &idleManagerRoots;
    functor.pOwner = pOwner;
    functor.eRole = areRole;
    functor.pActor = &arActorC;
    functor.pTargetA = &targetA;
    functor.ePriority = arePriorityC;
    functor.pSubGraphHandleA = &arSubGraphHandleA;
    functor.pSubGraphIDA = &subGraphIDA;
    functor.bFirst = true;
    functor.bSuccess = false;
    VisithkbGraphFunctor<SubBehaviorLoadingFunctor> visitor;
    visitor.pFunctor = &functor;
    BSAnimationGraphManager_ForEachAnimationGraph_SubBehaviorLoadingFunctor(&arAnimationGraphManager, visitor);
    bResult = functor.bSuccess;
    if (bResult && arActorC.currentProcess)
      BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaScrapAlloc(idleManagerRoots, *arActorC.currentProcess);
  }
  return bResult;
}
} // namespace BGSAnimationSystemUtils
}   // namespace ns_BGSAnimationSystemUtils_RequestAnimationSubGraph_BSAnimationGraphManager

// @f4 0x140f92a20  game/ai/animation/BGSAnimationSystemUtils.cpp:1238
namespace ns_BGSAnimationSystemUtils_NotifySinksAnimEvent {
// BSTArray.h does not declare these BSTArrayBase members yet.
void BSTArrayBase_ctor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount, uint32_t auiItemSize);
void BSTArrayBase_dtor(BSTArrayBase* apArray);


// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t auiReserve)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->pData) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->pData)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

namespace BSStringPool { struct Entry; }
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};


// Field names and types from PC_PDB_2019; the constructor form is a guess (the holder pointer is stored as its id).
struct BSAnimationGraphEvent {
    BSAnimationGraphEvent(const TESObjectREFR* apHolder, const BSFixedString& arTag, const BSFixedString& arPayload)
        : uiHolderIDC(reinterpret_cast<__int64>(apHolder)), TagC(arTag), PayloadC(arPayload)
    {
    }

    const __int64 uiHolderIDC;
    const BSFixedString TagC;
    const BSFixedString PayloadC;
};

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

namespace AnimationSystemUtils {
template <class Event>
struct GetEventSourcePointersFunctor {
    GetEventSourcePointersFunctor(BSScrapArray<BSTEventSource<Event>*>& arEventSourceA) : rEventSourceA(arEventSourceA), bSuccessful(false) {}

    BSScrapArray<BSTEventSource<Event>*>& rEventSourceA;
    bool bSuccessful;
};
}

class BSAnimationGraphManager {
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace AnimationSystemUtils {
// Collects the event sources of every graph of the manager; false when there is none.
template <class Event>
bool GetEventSourcePointers(const BSTSmartPointer<BSAnimationGraphManager>& aspManager, BSScrapArray<BSTEventSource<Event>*>& arEventSourceA)
{
    if (!aspManager) {
        return false;
    }
    GetEventSourcePointersFunctor<Event> functor(arEventSourceA);
    aspManager->ForEachAnimationGraph(functor);
    return functor.bSuccessful;
}
}

namespace BGSAnimationSystemUtils {
bool NotifySinksAnimEvent(const BSTSmartPointer<BSAnimationGraphManager>& aspGraph, const char* apEvent, const char* apPayload, const TESObjectREFR* apRef);
}

// src: PC_PDB_2019 0x140f92a20
bool BGSAnimationSystemUtils::NotifySinksAnimEvent(const BSTSmartPointer<BSAnimationGraphManager>& aspGraph, const char* apEvent, const char* apPayload, const TESObjectREFR* apRef)
{
    bool bResult = false;
    if (aspGraph) {
        BSScrapArray<BSTEventSource<BSAnimationGraphEvent>*> psourceA(2);
        if (AnimationSystemUtils::GetEventSourcePointers(aspGraph, psourceA)) {
            for (uint32_t i = 0; i < psourceA.size; ++i) {
                psourceA[i]->Notify(BSAnimationGraphEvent(apRef, BSFixedString(apEvent), BSFixedString(apPayload)));
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BGSAnimationSystemUtils_NotifySinksAnimEvent
