// Functions of shared/tesforms/character/BGSSceneActionPackage in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "types/TESPackage.h"
#include "types/BGSLocation.h"
#include "types/TESObjectCELL.h"
#include "types/MiddleLowProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "types/HighProcessData.h"

// @f4 0x14059bc50  shared/tesforms/character/BGSSceneActionPackage.cpp:387
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSSceneActionPackage_Copy {
#define BSTARRAY_SPECIAL_MEMBERS

class TESPackage;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    bool SetAllocSize(uint32_t auiNewCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::SetAllocSize(kFunctor, this->capacity, auiNewCapacity, sizeof(T));
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    void PrepareCopy(const BSTArray& arOther)
    {
        Clear();
        uint32_t uiNewSize = this->size;
        uint32_t uiCap = this->capacity;
        uiNewSize += arOther.size;
        if (uiNewSize > uiCap)
            SetAllocSize(uiNewSize);
    }
};

class BGSSceneAction
{
public:
    virtual void VFunc0();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction* apCopy);

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t iFlags;
    bool bActive : 1;
    bool bActionComplete : 1;
    uint32_t iUniqueID : 30;
};

class BGSSceneActionPackage : public BGSSceneAction
{
public:
    virtual void Copy(BGSSceneAction* apCopy);

    uint32_t iCurrentPackIndex;
    BSTArray<TESPackage*, BSTArrayHeapAllocator> PackagesA;
};

// src: PC_PDB_2019 0x14059bc50
void BGSSceneActionPackage::Copy(BGSSceneAction* apCopy)
{
    BGSSceneAction::Copy(apCopy);
    BGSSceneActionPackage* pOther = static_cast<BGSSceneActionPackage*>(apCopy);
    PackagesA.PrepareCopy(pOther->PackagesA);
    for (uint32_t i = 0; i < pOther->PackagesA.size; ++i)
    {
        TESPackage* const* pItems = static_cast<TESPackage**>(pOther->PackagesA.data);
        uint32_t uiIndex = PackagesA.AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
        {
            TESPackage** pSlot = &static_cast<TESPackage**>(PackagesA.data)[uiIndex];
            if (pSlot)
                new (pSlot) TESPackage*(pItems[i]);
        }
    }
}
}   // namespace ns_BGSSceneActionPackage_Copy
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14059bd40  shared/tesforms/character/BGSSceneActionPackage.cpp:115
namespace ns_BGSSceneActionPackage_StartAction {
class Actor;
class BGSScene;
class TESObjectREFR;
class ActorValueInfo;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const;
};
class ActorValue {
public:
  char avData[0x278];
  ActorValueInfo *paralysis;
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern TESPackage *Actor_GetCurrentPackage(const Actor *self);
extern void AIProcess_ClearScriptHeadTrackTarget(AIProcess *self, Actor *apForActor);
extern void Actor_EndInterruptPackage(Actor *self, bool bNotRunOnceDialogue);
extern void Actor_EvaluatePackage(Actor *self, bool abImmediate, bool abResetAI);
extern bool BGSScene_QPlayerDialogueScene(const BGSScene *self);

class TESForm {
public:
  bool TestFormFlag(unsigned bit) const { return (formFlags >> bit) & 1; }
  virtual ~TESForm();
  char formData[8];
  unsigned formFlags, formID;
  unsigned short inGameFlags;
  unsigned char formType;
  char tail[5];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() {
    if (!(_InterlockedDecrement(&refCount) & 1023))
      DeleteThis();
  }
};
struct RefMethods {
  void *formMethods[192];
  bool (*IsDead)(const TESObjectREFR *, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x58 - 0x30];
  char avOwnerData[8];
  RefMethods *methods() const { return *reinterpret_cast<RefMethods *const *>(this); }
  bool IsDead(bool abNotEssential) const { return methods()->IsDead(this, abNotEssential); }
  const ActorValueOwner &GetActorValueOwner() const {
    return *reinterpret_cast<const ActorValueOwner *>(avOwnerData);
  }
  Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
  char actorHeader[0x130 - 0x60];
  unsigned stateFlags;
  char actorData[0x300 - 0x134];
  AIProcess *pCurrentProcess;
  char processState[0x43c - 0x308];
  unsigned char bEvaluateLocked : 1;
  char pad43d[3];
  unsigned uiPackageFlags;
};
inline Actor *TESObjectREFR::AsActor() { return formType == 65 ? static_cast<Actor *>(this) : 0; }
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(const ObjectHandle &h);
  void Set(T *value) {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
template <class T> NiPointer<T>::NiPointer(const ObjectHandle &h) : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
extern Actor *TESObjectREFR_pPlayerRefr;
class BGSScene {
public:
  char header[0xa8];
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  bool AllowsTemplateCamera() const {
    if (pTemplateScene)
      return BGSScene_QPlayerDialogueScene(pTemplateScene);
    return (uiFlags >> 5) & 1;
  }
};
class BGSSceneAction {
public:
  bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
  virtual ~BGSSceneAction();
  virtual bool Load(class TESFile *);
  virtual void InitItem(BGSScene *);
  virtual void OnDelete();
  virtual void ClearData();
  virtual void Copy(BGSSceneAction *);
  virtual bool QIsLooping() const;
  virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
  virtual int GetActionType() const;
  virtual bool QActionCanEnd() const;
  virtual bool IsPackageActive(BGSScene *, class TESPackage *, Actor *) const;
  virtual void LoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void Revert(class BGSLoadFormBuffer *);
  virtual void InitLoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void ResetActionData(BGSScene *);
  virtual void SetInput();
  virtual float GetActionPercentDone(const BGSScene *);
  virtual void StartAction(BGSScene *);
  virtual void EndAction(BGSScene *);
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID;
};
class BGSSceneActionPackage : public BGSSceneAction {
public:
  unsigned iCurrentPackIndex;
  void CalculateCurrentScenePackage(BGSScene *apParentScene, Actor *apActor);
  virtual void StartAction(BGSScene *);
};
static __forceinline bool IsParalyzed(const Actor *apActor) {
  ActorValueInfo *paralysis = BSTSingletonImplicit_ActorValue_QInstance().paralysis;
  return apActor->GetActorValueOwner().GetActorValue(*paralysis) > 0.0f;
}
// src: PC_PDB_2019 0x14059bd40
void BGSSceneActionPackage::StartAction(BGSScene *apParentScene) {
  bActive = true;
  NiPointer<TESObjectREFR> spref(apParentScene->pParentQuest->GetAliasedRef(iActorID));
  TESObjectREFR *ref = spref.ptr;
  if (ref) {
    Actor *actor = ref->AsActor();
    if (ref->IsDead(true) || ref->TestFormFlag(11) || ref->TestFormFlag(5) || !actor ||
        (actor->stateFlags & 0x1e0000) == 0x80000 ||
        IsParalyzed(actor))
      EndAction(apParentScene);
    else {
      TESPackage *oldPackage = Actor_GetCurrentPackage(actor);
      CalculateCurrentScenePackage(apParentScene, actor);
      TESPackage *newPackage = Actor_GetCurrentPackage(actor);
      if (TestFlag(7))
        actor->uiPackageFlags |= 0x10;
      else
        actor->uiPackageFlags &= ~0x10;
      if (actor->IsDead(true) || actor->TestFormFlag(11) || actor->TestFormFlag(5) || !actor->pCurrentProcess)
        EndAction(apParentScene);
      else if (actor == TESObjectREFR_pPlayerRefr) {
        if (newPackage && oldPackage != newPackage)
          AIProcess_ClearScriptHeadTrackTarget(actor->pCurrentProcess, actor);
      } else {
        if (apParentScene->AllowsTemplateCamera())
          Actor_EndInterruptPackage(actor, false);
        if (!actor->bEvaluateLocked)
          Actor_EvaluatePackage(actor, false, false);
      }
    }
  } else
    EndAction(apParentScene);
}
}   // namespace ns_BGSSceneActionPackage_StartAction

// @f4 0x14059bf80  shared/tesforms/character/BGSSceneActionPackage.cpp:339
namespace ns_BGSSceneActionPackage_UpdateAction {
class BGSScene;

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
    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void Virtual05(); virtual void Virtual06(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void Virtual32(); virtual void Virtual33(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further members are not used here)
// src: modding-community layout (its own virtual functions fill slots 4a and up of the primary virtual table;
// only the scene getter in slot 5c and IsDead in slot c0 are used here, the others carry their slot numbers)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b();
    // src: reasoned name (slot 5c: the scene the reference is currently in)
    virtual BGSScene* GetCurrentScene() const;
    virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (slot c0)
    virtual bool IsDead(bool abNotEssential) const;

    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

class AIProcess;

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t pSinksA_pBuffer;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t pPendingRegistersA_pBuffer;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t unk298;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t pPendingUnregistersA_pBuffer;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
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
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

// src: PC_PDB_2019 (PACKAGE_PROCEDURE_TYPE)
enum PACKAGE_PROCEDURE_TYPE
{
    PACKAGE_PROCEDURE_TYPE_FORCE_INT = 0x7fffffff
};

// src: PC_PDB_2019 (TESPackage: TESForm at 0, the procedure type at c0)
class TESPackage : public TESForm
{
public:
    uint64_t unk20;                         // 20  PACKAGE_DATA
    uint64_t unk28;                         // 28
    uint64_t pPackData;                         // 30  pPackData
    uint64_t pPackLoc;                         // 38  pPackLoc
    uint64_t pPackTarg;                         // 40  pPackTarg
    uint64_t pIdleCollection;                         // 48  pIdleCollection
    uint64_t unk50;                         // 50  packSched
    uint64_t unk58;                         // 58
    uint64_t packConditions_pHead;                         // 60  packConditions
    uint64_t pCombatStyle;                         // 68  pCombatStyle
    uint64_t pOwnerQuest;                         // 70  pOwnerQuest
    uint64_t OnBegin_pIdle;                         // 78  OnBegin
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t OnEnd_pIdle;                         // 90  OnEnd
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t OnChange_pIdle;                         // a8  OnChange
    uint64_t unkb0;                         // b0
    uint64_t unkb8;                         // b8
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE; // c0
};

// src: PC_PDB_2019 (ActorPackage)
class ActorPackage
{
public:
    BSSpinLock PackageLock;                 // 00
    TESPackage* pPackage;                   // 08
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e2a710 (AIProcess::GetPackageThatIsRunning)
    TESPackage* GetPackageThatIsRunning();
    int GetProcedureIndexRunning() const;   // src: PC_PDB_2019 0x140e2a740

    MiddleLowProcessData* pMiddleLow;                       // 00
    MiddleHighProcessData* pMiddleHigh;                      // 08
    HighProcessData* pHigh;                            // 10
    ActorPackage CurrentPackage;            // 18
};

// src: reasoned name (per procedure type, the kind of each of its steps; 0x37 marks the last step)
extern int* Procedure_Action[];

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t PhasesA_pBuffer;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t ActorsA_pBuffer;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t ActorFlagsA_pBuffer;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t ActorProgressionFlagsA_pBuffer;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t ActionsA_pBuffer;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
};

// src: PC_PDB_2019 (BSTArray<TESPackage*,BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
// src: reasoned names (the virtual functions this function calls, by slot)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Load(); virtual void InitItem(); virtual void OnDelete(); virtual void ClearData();
    virtual void Copy(); virtual void QIsLooping(); virtual void QFaceHeadTrackTarget(); virtual void GetActionType();
    virtual void QActionCanEnd(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void SetInput();
    virtual void GetActionPercentDone();
    virtual void StartAction(BGSScene* apScene);        // 12
    virtual void EndAction(BGSScene* apScene);          // 13
    virtual void CleanUpActionActor();
    virtual void UpdateAction(BGSScene* apParentScene); // 15

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

// src: PC_PDB_2019 (BGSSceneActionPackage; 0x40 bytes)
class BGSSceneActionPackage : public BGSSceneAction
{
public:
    virtual void UpdateAction(BGSScene* apParentScene);

    unsigned int iCurrentPackIndex;     // 20
    BSTArray<TESPackage*> PackagesA;    // 28
};

// src: PC_PDB_2019 0x14059bf80
void BGSSceneActionPackage::UpdateAction(BGSScene* apParentScene)
{
    // An action without packages has nothing to watch.
    if (PackagesA.size == 0)
        return;

    // Look up the reference that fills the action's alias.
    // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
    // GetSmartPointer is zeroed before the alias getter runs.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(apParentScene->pParentQuest->GetAliasedRef(iActorID)));
    if (!spref)
        return;

    // Only an actor runs packages.
    Actor* pActor = spref->formType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
    if (!pActor)
        return;

    TESPackage* pPackage = PackagesA[iCurrentPackIndex];
    AIProcess* pProcess = pActor->pCurrentProcess;
    if (pProcess && pPackage) {
        if (pPackage == pProcess->GetPackageThatIsRunning()) {
            // The actor runs the action's package: the action ends when the actor is dead or disabled, or when
            // the package has reached its last procedure step.
            // Q14: written as a nested test with the procedure type in a local and an early return; one condition
            // joined with || reads the procedure type after the procedure index call and swaps the registers of
            // the action and the actor.
            // Q14: the disabled flag (bit 11 of the form flags) is shifted down and cut to a byte before the bit
            // test; the plain shift and mask compiles to a different test.
            if (!pActor->IsDead(true) && !((uint8_t)(pActor->formFlags >> 11) & 1)) {
                PACKAGE_PROCEDURE_TYPE eType = pPackage->ePROCEDURE_TYPE;
                if (Procedure_Action[eType][pProcess->GetProcedureIndexRunning()] != 0x37)
                    return;
            }
            EndAction(apParentScene);
        } else if (pActor->GetCurrentScene() == apParentScene && pPackage != pProcess->CurrentPackage.pPackage) {
            // The actor is in this scene but runs another package: start the action again.
            // Q14: the completion flag is cleared only when it is set; cleared unconditionally the byte is
            // written back without the test.
            if (bActionComplete)
                bActionComplete = false;
            StartAction(apParentScene);
        }
    }
}
}   // namespace ns_BGSSceneActionPackage_UpdateAction

// @f4 0x14059c2d0  shared/tesforms/character/BGSSceneActionPackage.cpp:211
namespace ns_BGSSceneActionPackage_IsPackageActive {

class TESFileArray;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

struct SmartPtr {
    SmartPtr() : object(0) {}
    ~SmartPtr() { if (object) object->DecRefCount(); }

    TESObjectREFR* object;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& result);

inline SmartPtr GetSmartPointer(const ObjectRefHandle& handle)
{
    SmartPtr result;
    ResolveHandle(&handle.value, result);
    return result;
}

class TESQuest {
public:
    ObjectRefHandle GetAliasedRef(uint32_t aliasID) const;
};

class BGSScene {
public:
    char beforeParentQuest[0xa8];
    TESQuest* parentQuest;
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();

protected:
    uint32_t actorAliasID;
    char actionData[0x20 - 0xc];
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class BGSSceneActionPackage : public BGSSceneAction {
public:
    virtual bool IsPackageActive(BGSScene* scene, TESPackage* package, Actor* actor) const;

private:
    uint32_t currentPackageIndex;
    BSTArray<TESPackage*> packages;
};

// src: PC_PDB_2019 0x14059c2d0
bool BGSSceneActionPackage::IsPackageActive(BGSScene* apParentScene, TESPackage* apPackage, Actor* apActor) const
{
    bool active = false;
    if (packages.size && packages[currentPackageIndex] == apPackage) {
        const SmartPtr spref = GetSmartPointer(apParentScene->parentQuest->GetAliasedRef(actorAliasID));
        if (spref.object == apActor)
            active = true;
    }
    return active;
}
}   // namespace ns_BGSSceneActionPackage_IsPackageActive
