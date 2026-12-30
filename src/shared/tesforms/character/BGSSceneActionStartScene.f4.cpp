// Functions of shared/tesforms/character/BGSSceneActionStartScene in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "shared/BGSSceneAction.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "types/BGSScene.h"
#include "types/TESConditionItem.h"
#include "types/STARTSCENEACTIONDATA.h"
#include "types/TESTopicInfo.h"

// @f4 0x1402c8460  shared/tesforms/character/BGSSceneActionStartScene.cpp:31
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSSceneActionStartScene_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

extern char BGSSceneActionStartScene_vftable[];
extern __declspec(thread) volatile int etMemContextS;

struct BGSSceneAction {
    void* vtable;
    int32_t iActorID;
    int32_t mC;
    uint8_t pad10[0x4];
    uint8_t m14;
    uint8_t pad15[0x3];
    uint32_t m18;

    BGSSceneAction() {
        m14 &= 0xfc;
        m18 &= 0xc0000000;
        vtable = (void*)&BGSSceneActionStartScene_vftable;
        iActorID = -1;
        *(uint64_t*)((uint8_t*)this + 0xc) = 0;
    }
};

struct BGSSceneActionStartScene : public BGSSceneAction {
    class ScenesAType : public BSTArrayHeapAllocator, public BSTArrayBase {
    public:
        ScenesAType() : BSTArrayHeapAllocator(), BSTArrayBase() {}
    } ScenesA;
    BGSScene* pScene;
    uint16_t usSceneStartPhase;
    bool bEndSceneSayGreeting;

    BGSSceneActionStartScene();
};

BGSSceneActionStartScene::BGSSceneActionStartScene() {
    pScene = 0;
    usSceneStartPhase = 0;
    bEndSceneSayGreeting = false;
    etMemContextS = etMemContextS;
}
}   // namespace ns_BGSSceneActionStartScene_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1402c8680  shared/tesforms/character/BGSSceneActionStartScene.cpp:43
namespace ns_BGSSceneActionStartScene_Load {
enum CHUNK_ID {
  CHUNK_ANAM = 0x4d414e41,
  CHUNK_HTID = 0x44495448,
  CHUNK_CITC = 0x43544943,
  CHUNK_STSC = 0x43535453,
  CHUNK_SSPN = 0x4e505353,
  CHUNK_LCEP = 0x5045434c,
  CHUNK_INTT = 0x54544e49,
  CHUNK_ACTV = 0x56544341
};

class TESFile {
public:
  bool NextChunk();
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *, unsigned);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *);
  void *Allocate(unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired);

public:
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
  static void *Allocate(unsigned __int64 aSize) { return GetSingleton()->Allocate(aSize, 0, false); }
};

class TESCondition {
public:
  TESCondition();
  void LoadCompact(TESFile *apFile);
  TESConditionItem* pHead;
};

class TESQuest;
struct STARTSCENEACTIONDATA {
  STARTSCENEACTIONDATA() {
    pScene = 0;
    usStartPhase = 0;
    pUnk10 = 0;
  }
  static void *operator new(size_t aSize) { return MemoryManager::Allocate(aSize); }
  BGSScene *pScene;
  unsigned short usStartPhase;
  TESQuest* pUnk10;
  TESCondition StartSceneConditions;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HeapFunctor {
  const void *const *table;
  BSTArrayHeapAllocator *allocator;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Add(const T &item) {
    HeapFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.table = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff)
      new (static_cast<T *>(data) + index) T(item);
  }
};

class BGSSceneAction {
public:
  virtual ~BGSSceneAction();
  virtual bool Load(TESFile *apFile);
  char pad8[0x18];
};

class BGSSceneActionStartScene : public BGSSceneAction {
public:
  BSTArray<STARTSCENEACTIONDATA *> ScenesA;
  BGSScene *pScene;
  unsigned short usSceneStartPhase;
  bool bEndSceneSayGreeting;
  virtual bool Load(TESFile *apFile);
};

// src: PC_PDB_2019 0x1402c8680
bool BGSSceneActionStartScene::Load(TESFile *apFile) {
  bool bResult = BGSSceneAction::Load(apFile);
  STARTSCENEACTIONDATA *pData = 0;
  bool bMore = true;
  while (bMore && bResult) {
    apFile->NextChunk();
    switch (apFile->GetTESChunk()) {
    case CHUNK_ANAM:
      bMore = false;
      break;
    case CHUNK_STSC:
    case CHUNK_LCEP: {
      unsigned int iid = 0;
      bResult = apFile->GetChunkData(&iid, 4);
      BGSScene *pScene = reinterpret_cast<BGSScene *>(static_cast<size_t>(iid));
      if (pScene) {
        pData = new STARTSCENEACTIONDATA;
        pData->pScene = pScene;
        ScenesA.Add(pData);
      }
      break;
    }
    case CHUNK_INTT:
    case CHUNK_ACTV:
      if (pData)
        bResult = apFile->GetChunkData(&pData->usStartPhase, 2);
      break;
    case CHUNK_CITC:
      if (pData)
        pData->StartSceneConditions.LoadCompact(apFile);
      break;
    case CHUNK_HTID:
      bEndSceneSayGreeting = true;
      break;
    case CHUNK_SSPN:
      continue;
    }
  }
  return bResult;
}
}   // namespace ns_BGSSceneActionStartScene_Load

// @f4 0x1402c8880  shared/tesforms/character/BGSSceneActionStartScene.cpp:338
namespace ns_BGSSceneActionStartScene_Copy {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* Unknown_Allocate(MemoryManager& manager, size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    return manager.Allocate(size, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESQuest;

// A list of conditions.  src: f4decomp_symbols.json (TESCondition constructor, TESCondition::Copy)
class TESCondition {
public:
    TESCondition();
    void Copy(const TESCondition* apOther, TESForm* apNewOwner);

    TESConditionItem* pHead;
};

// One scene a start-scene action starts.  src: PC_PDB_2019 (STARTSCENEACTIONDATA)
struct STARTSCENEACTIONDATA {
    STARTSCENEACTIONDATA()
    {
        pScene = nullptr;
        usSceneStartPhase = 0;
        pParentQuest = nullptr;
    }

    void Copy(const STARTSCENEACTIONDATA& arOther)
    {
        pScene = arOther.pScene;
        usSceneStartPhase = arOther.usSceneStartPhase;
        pParentQuest = arOther.pParentQuest;
        SceneConditions.Copy(&arOther.SceneConditions, reinterpret_cast<TESForm*>(pParentQuest));
    }

    BGSScene* pScene;
    uint16_t usSceneStartPhase;
    TESQuest* pParentQuest;
    TESCondition SceneConditions;
};

// A BSTArray<STARTSCENEACTIONDATA*>.  src: PC_PDB_2019 (BGSSceneActionStartScene::ScenesA)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    STARTSCENEACTIONDATA*& operator[](uint32_t index) { return static_cast<STARTSCENEACTIONDATA**>(data)[index]; }

    void Add(STARTSCENEACTIONDATA* item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(STARTSCENEACTIONDATA*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<STARTSCENEACTIONDATA**>(data) + index) STARTSCENEACTIONDATA*(item);
        }
    }
};

// ClearArray<STARTSCENEACTIONDATA, BSTArrayHeapAllocator>.  src: f4decomp_symbols.json
void ClearArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator(Unknown_Array& arArray, bool abDelete);

// A scene action.  src: RTTI (BGSSceneAction), f4decomp_symbols.json (BGSSceneAction::Copy)
class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual void Copy(BGSSceneAction* apCopy);

    void* unk08;
    void* unk10;
    void* unk18;
};

// The scene action that starts other scenes.  src: RTTI, PC_PDB_2019 (BGSSceneActionStartScene)
class BGSSceneActionStartScene : public BGSSceneAction {
public:
    virtual void Copy(BGSSceneAction* apCopy);

    Unknown_Array ScenesA;
    BGSScene* pScene;
    uint16_t usSceneStartPhase;
    bool bEndSceneSayGreeting;
};

// Copies another start-scene action: the base data, every scene with its conditions, and the greeting flag.
// src: PC_PDB_2019 0x1402c8880
void BGSSceneActionStartScene::Copy(BGSSceneAction* apCopy)
{
    BGSSceneAction::Copy(apCopy);
    BGSSceneActionStartScene* pCopy = static_cast<BGSSceneActionStartScene*>(apCopy);
    ClearArray_STARTSCENEACTIONDATA_BSTArrayHeapAllocator(ScenesA, true);
    for (uint32_t i = 0; i < pCopy->ScenesA.size; ++i) {
        STARTSCENEACTIONDATA* pData = new (Unknown_Allocate(MemoryManager_Instance_cbuffer, sizeof(STARTSCENEACTIONDATA))) STARTSCENEACTIONDATA;
        pData->Copy(*pCopy->ScenesA[i]);
        ScenesA.Add(pData);
    }
    bEndSceneSayGreeting = pCopy->bEndSceneSayGreeting;
}
}   // namespace ns_BGSSceneActionStartScene_Copy

// @f4 0x1402c89e0  shared/tesforms/character/BGSSceneActionStartScene.cpp:122
namespace ns_BGSSceneActionStartScene_FindScene {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};



// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
// Q14: keeps the NiPointer as a member; derived from NiPointer, the looked-up reference is loaded into its saved
// register before the scene's quest is picked for the conditions instead of after it.
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};


// src: PC_PDB_2019 (ConditionCheckParams; its stack frame keeps 0x70 bytes for the object)
struct ConditionCheckParams
{
    // src: PC_PDB_2019 0x14072a770
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);

    TESObjectREFR* pActionRef;  // 00
    TESObjectREFR* pTargetRef;  // 08
    uint64_t pScopeQuest;             // 10
    uint64_t pScopeEvent;             // 18
    uint64_t pScopeActor;             // 20
    uint64_t pRunningPackageData;             // 28
    uint64_t pObjectTemplateItem;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;   // src: PC_PDB_2019 0x14072afe0

    TESConditionItem* pHead;                // 00  first condition of the list
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (STARTSCENEACTIONDATA)
// src: reasoned layout (the scene, its start phase, the quest whose alias is tested, the conditions)
struct STARTSCENEACTIONDATA
{
    BGSScene* pScene;               // 00
    unsigned short usPhase;         // 08
    TESQuest* pQuest;               // 10
    TESCondition Conditions;        // 18
};

// src: PC_PDB_2019 (BGSSceneActionStartScene; 0x48 bytes)
class BGSSceneActionStartScene : public BGSSceneAction
{
public:
    void FindScene();

    BSTArray<STARTSCENEACTIONDATA*> ScenesA;    // 20
    BGSScene* pScene;                           // 38
    unsigned short usSceneStartPhase;           // 40
    bool bEndSceneSayGreeting;                  // 42
};

// src: PC_PDB_2019 0x1402c89e0
void BGSSceneActionStartScene::FindScene()
{
    // Walk the candidate scenes until one is chosen.
    for (unsigned int i = 0; !pScene && i < ScenesA.GetSize(); ++i) {
        STARTSCENEACTIONDATA* pData = ScenesA[i];
        // Look up the reference that fills this action's alias in the candidate's quest.
        // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
        // GetSmartPointer saves other registers and builds a shorter function.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pData->pQuest->GetAliasedRef(iActorID)));
        // Run the candidate's conditions on that reference; the quest is passed only when a scene is set.
        ConditionCheckParams conditionParams(spref, 0, pData->pScene ? pData->pQuest : 0);
        if (pData->Conditions.IsTrue(conditionParams)) {
            // The conditions hold: this scene starts, at its own phase.
            pScene = pData->pScene;
            usSceneStartPhase = pData->usPhase;
        }
    }
}
}   // namespace ns_BGSSceneActionStartScene_FindScene

// @f4 0x1402c8af0  shared/tesforms/character/BGSSceneActionStartScene.cpp:137
namespace ns_BGSSceneActionStartScene_StartAction {
class Actor;
class BGSScene;
class BGSSceneActionStartScene;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T operator[](unsigned int index) const
    {
        return static_cast<const T*>(Allocator::data)[index];
    }
};


struct BSHandleEntry
{
    unsigned int uiHandleInfo;
    unsigned int pad04;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual void UnresolvedSlot90();
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void StopCurrentDialogue(bool abForce);
    float GetDistanceFromPoint(const NiPoint3& arPoint) const;
};

class Actor : public TESObjectREFR
{
public:
    bool StartGreetingPlayer(TESTopicInfo* apTopicInfo, bool abGreeting);
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    ~BSPointerHandle() {}
    const unsigned int* GetHandle() const { return &handle.uiHandle; }
    Handle handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arSmartPointer)
{
    unsigned int uiHandle = arHandle.handle.uiHandle;
    if (uiHandle != 0)
    {
        unsigned int uiIndex = uiHandle & 0x1fffff;
        unsigned int uiAge = uiHandle & 0x3e00000;
        BSHandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pRef = pEntry->pObject;
        TESObjectREFR* pObj = pRef ? static_cast<TESObjectREFR*>(pRef) : 0;
        arSmartPointer = pObj;
        unsigned int uiInfo = pEntry->uiHandleInfo;
        if (((uiInfo >> 26) & 1) == 0 || (uiInfo & 0x3e00000) != uiAge || (arSmartPointer->m_uiRefCount >> 11) != uiIndex)
        {
            arSmartPointer = 0;
        }
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

struct RefSmartPointer : public NiPointer<TESObjectREFR>
{
    explicit RefSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
    {
        m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, *this);
    }
};

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAlias) const;
};

class BGSScenePhase
{
public:
    void RunEndScript(BGSScene* apScene, unsigned int auiPhaseIndex);

    char pad00[0x10];
    unsigned short usFlags;
};

extern TESObjectREFR* pPlayer_2;
extern const float real_3f800000;
bool BGSScene_QPlayerDialogueScene(BGSScene* apScene);

template <class T, class Owner> class NiTFlags {
public:
    void SetBit(T mask) { m_uFlags |= mask; }
    void ClearBit(T mask) { m_uFlags &= ~mask; }
    T m_uFlags;
};
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    bool GetOnlyStartSceneActionActiveInPhase(BGSSceneActionStartScene* apAction);
    unsigned int GetActorCount() const;
    float GetMaxDialogueDistance();
    NiPoint3 FindSceneCenterPoint(bool abUseCurrentActors);
    void ResetAllSceneActions();
    void SetSceneActive(bool abActive);

    bool IsPlayerDialogue()
    {
        if (pTemplateScene)
            return BGSScene_QPlayerDialogueScene(pTemplateScene);
        return static_cast<bool>((uiFlags >> 5) & 1);
    }

    bool IgnoresDialogueDistance() const
    {
        if (pTemplateScene)
            return static_cast<bool>((pTemplateScene->uiFlags >> 6) & 1);
        return static_cast<bool>((uiFlags >> 6) & 1);
    }

    void RequestEnd() { m_uFlags.SetBit(0x100000); }

    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    char pad48[0x60];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    char padBC[0x10];
    unsigned int iCurrentActivePhase;
    unsigned int iStartPhase;
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void UnresolvedSlot1();
    virtual void UnresolvedSlot2();
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual void UnresolvedSlot5();
    virtual void UnresolvedSlot6();
    virtual void UnresolvedSlot7();
    virtual void UnresolvedSlot8();
    virtual void UnresolvedSlot9();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void StartAction(BGSScene* apParentScene);
    virtual void EndAction(BGSScene* apParentScene);

    unsigned int uiActorID;
    char pad0C[4];
    unsigned int uiFlags;
    char pad14[0xc];
};

class BGSSceneActionStartScene : public BGSSceneAction
{
public:
    virtual void StartAction(BGSScene* apParentScene);
    void FindScene();

    BSTArray<STARTSCENEACTIONDATA*> ScenesA;
    BGSScene* pScene;
    unsigned short usSceneStartPhase;
    bool bEndSceneSayGreeting;
};

// src: PC_PDB_2019 0x1402c8af0
void BGSSceneActionStartScene::StartAction(BGSScene* apParentScene)
{
    if (static_cast<bool>((uiFlags >> 14) & 1) && !apParentScene->GetOnlyStartSceneActionActiveInPhase(this))
        return;

    EndAction(apParentScene);

    const unsigned int phaseIndex = apParentScene->iCurrentActivePhase;
    if (phaseIndex < apParentScene->PhasesA.size)
    {
        BGSScenePhase* phase = apParentScene->PhasesA[phaseIndex];
        if (phase && !static_cast<bool>((phase->usFlags >> 1) & 1))
            phase->RunEndScript(apParentScene, phaseIndex);
    }

    if (bEndSceneSayGreeting)
    {
        apParentScene->RequestEnd();
        const unsigned int actorID = uiActorID;
        RefSmartPointer spref(apParentScene->pParentQuest->GetAliasedRef(actorID));
        if (spref)
        {
            Actor* actor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
            if (actor)
            {
                actor->StopCurrentDialogue(true);
                actor->StartGreetingPlayer(0, true);
            }
        }
    }
    else
    {
        FindScene();
        const unsigned int startPhase = usSceneStartPhase;
        if (pScene)
        {
            const unsigned int actorCount = apParentScene->GetActorCount();
            const float maxDistance = apParentScene->GetMaxDialogueDistance();
            BGSScene* const scene = pScene;
            const float distanceLimit = (static_cast<float>(actorCount) + real_3f800000) * maxDistance;
            if (scene->IsPlayerDialogue() && !scene->IgnoresDialogueDistance())
            {
                const TESObjectREFR* player = pPlayer_2;
                if (player->GetDistanceFromPoint(scene->FindSceneCenterPoint(true)) > distanceLimit)
                    return;
            }

            BGSScene* const nextScene = pScene;
            if (apParentScene != nextScene)
                apParentScene->RequestEnd();

            pScene->ResetAllSceneActions();
            pScene = nextScene;
            nextScene->m_uFlags.ClearBit(4u);
            pScene->SetSceneActive(true);
            pScene->iStartPhase = startPhase;
        }
    }
}
}   // namespace ns_BGSSceneActionStartScene_StartAction
