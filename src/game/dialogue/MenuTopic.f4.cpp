// Functions of game/dialogue/MenuTopic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "shared/IAIWorldLocation.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSLocation.h"
#include "types/BGSAnimationSequencer.h"
#include "types/TESTopicInfo.h"
#include "types/DialogueResponse.h"
#include "types/BSInputEnableLayer.h"
#include "types/BGSSaveLoadGame.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSScene.h"
#include "enums/SCENE_ACTION_PLAYER_RESPONSE_TYPE.h"

// @f4 0x140ca2d00  game/dialogue/MenuTopic.cpp:670
namespace ns_MenuTopicManager_SetCanSkip {

class TESFileArray;




template <unsigned int IndexBits, unsigned int GenerationBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

template <class T> class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& result);
};

class ScopedDialogueActor {
public:
    explicit ScopedDialogueActor(TESObjectREFR* actor) : actor(actor) {}
    ~ScopedDialogueActor()
    {
        if (actor)
            actor->DecRefCount();
    }
    TESObjectREFR* get() const { return actor; }

private:
    TESObjectREFR* actor;
};

class BGSScene {
public:
    void SetDialogueSkippable() { flags |= kDialogueSkippable; }
    void ClearDialogueSkippable() { flags &= ~kDialogueSkippable; }

private:
    enum { kDialogueSkippable = 0x400 };
    char beforeFlags[0xb8];
    uint32_t flags;
};

class PlayerCharacter {
public:
    BGSScene* GetCurrentScene() { return dispatch->getCurrentScene(this); }
    void StartDialogueRotation(TESObjectREFR* target, bool force);
    void EnableDialogueSkipInput() { dialogueInputFlags |= 0x20; }

private:
    struct Dispatch {
        void* beforeGetCurrentScene[0x2e0 / sizeof(void*)];
        BGSScene* (*getCurrentScene)(PlayerCharacter*);
    };
    const Dispatch* dispatch;
    char beforeDialogueInputFlags[0xe00 - sizeof(void*)];
    uint8_t dialogueInputFlags;
};

class MenuTopicManager {
public:
    void SetCanSkip(bool canSkip);

private:
    char beforeDialogueActor[0x14];
    BSPointerHandle<TESObjectREFR> dialogueActorHandle;
    char beforeCanSkip[0x4e - 0x18];
    bool bCanSkip;
    char beforeSkipInputEnabled[0x53 - 0x4f];
    bool bSkipInputEnabled;
    char beforeButtonsVisible[0x55 - 0x54];
    bool bDialogueButtonsVisible;
};

namespace DialogueMenuUtils {
void HideButtons();
}
extern "C" PlayerCharacter* pPlayer_2;
extern "C" MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern "C" SettingT<INISettingCollection> bDialogueSwingCameraNewPlayerInput; // src: STRING "bDialogueSwingCameraNewPlayerInput:Dialogue"

// src: PC_PDB_2019 0x140ca2d00
void MenuTopicManager::SetCanSkip(bool abSkip)
{
    if (abSkip) {
        NiPointer<TESObjectREFR> spspeaker;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(dialogueActorHandle, spspeaker);
        ScopedDialogueActor actor(spspeaker.get());
        if (actor.get() && !bCanSkip && bDialogueSwingCameraNewPlayerInput.uValue.b)
            pPlayer_2->StartDialogueRotation(nullptr, false);
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bSkipInputEnabled = true;
        if (pPlayer_2->GetCurrentScene())
            pPlayer_2->GetCurrentScene()->SetDialogueSkippable();
        bCanSkip = abSkip;
        pPlayer_2->EnableDialogueSkipInput();
        return;
    }
    if (BGSScene* scene = pPlayer_2->GetCurrentScene())
        scene->ClearDialogueSkippable();
    bCanSkip = false;
    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bSkipInputEnabled = false;
    if (bDialogueButtonsVisible)
        DialogueMenuUtils::HideButtons();
    bDialogueButtonsVisible = false;
}
}   // namespace ns_MenuTopicManager_SetCanSkip

// @f4 0x140ca2e30  game/dialogue/MenuTopic.cpp:733
namespace ns_MenuTopicManager_TryToInterruptDialogueLine {
class BSHandleRefObject : public NiRefObject {
public:
    void IncRef() { IncRefCount(); }
    void DecRef() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(count & 0x3ff))
            DeleteThis();
    }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h);
  ~NiPointer() {
    if (ptr)
      ptr->DecRef();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRef();
      ptr = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
  NiPointer& operator=(const NiPointer& other) {
    if (other.ptr != ptr) {
      T* old = ptr;
      if (other.ptr) other.ptr->IncRef();
      ptr = other.ptr;
      if (old) old->DecRef();
    }
    return *this;
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned int)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

template <class T> NiPointer<T>::NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h) : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}


class BGSScene;
class AIProcess;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual class BGSLocation * GetEditorLocation() const;
    virtual bool GetEditorLocation(class NiPoint3 &,class NiPoint3 &,class TESForm * &,class TESForm *);
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(class BGSLocation *);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool,bool,class TESTopicInfo *);
    virtual void AddDynamicIdleCRC(unsigned int);
    virtual void GetPreviousDynamicIdleCRCS(unsigned int *,unsigned int) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual class BGSAnimationSequencer * GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual class TESPackage * CheckForCurrentAliasPackage();
    virtual class BGSScene * GetCurrentScene() const;
    virtual void SetCurrentScene(class BGSScene *);
    virtual bool UpdateInDialogue(class DialogueResponse *,bool);
    virtual class BGSDialogueBranch * GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(class BGSDialogueBranch *);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
};
class Actor : public TESObjectREFR {
public:
    char referenceAndActorData[0x2d0];
    AIProcess* pCurrentProcess;
};
enum DIALOGUE_SUBTYPE : int;
enum DIALOGUE_TYPE { kMiscDialogue = 7 };
typedef BSPointerHandle<TESObjectREFR> RefHandle;
class BGSScene { public: RefHandle GetLastSpeaker(); };
class AIProcess {
public:
    bool ProcessGreet(Actor*, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR*, BGSDialogueBranch*, bool, bool, bool, bool);
};
extern bool AIProcess_GetDonotInterruptAnimation(const AIProcess*);
extern void AIProcess_QueueDialogueInterrupt(AIProcess*, bool);
namespace BSRandom { float Float(float, float); }
extern Actor* pPlayer_2;
extern float fAICanInterruptGreetingTimer_uValue_str, fAIRandomChancePlayerInterrupt_uValue_str;
class MenuTopicManager {
public:
    char eventInterfaces[0x14];
    RefHandle hSpeaker, hLastSpeaker;
    BSInputEnableLayer* pInputLayer;
    float fReLookTimer, fNotInMenuTimer, fRestartMenuOnFocus, fMenuStart, fButtonShowTimer;
    NiPoint3 CenterPoint;
    unsigned uiNumRefsInScene;
    bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV, bLeaveMenuOpen, bShowhelpbutton;
    bool bNeedEnterDialogueAction, bAllowInput;
    void TryToInterruptDialogueLine(DIALOGUE_SUBTYPE);
};

// src: PC_PDB_2019 0x140ca2e30
void MenuTopicManager::TryToInterruptDialogueLine(DIALOGUE_SUBTYPE esubtype) {
    if (bAllowInput || fAICanInterruptGreetingTimer_uValue_str > fMenuStart)
        return;
    RefHandle speaker = hSpeaker;
    NiPointer<TESObjectREFR> spref(speaker);
    if (spref) {
        BGSScene* scene = spref->GetCurrentScene();
        if (scene) {
            NiPointer<TESObjectREFR> spspeak(scene->GetLastSpeaker());
            if (spspeak)
                spref = spspeak;
            if (pPlayer_2->IsTalking()) {
                pPlayer_2->FadeCurrentDialogue();
            } else {
                Actor* actor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.ptr) : 0;
                if (actor && (!actor->pCurrentProcess || AIProcess_GetDonotInterruptAnimation(actor->pCurrentProcess))) {
                    if (actor->pCurrentProcess)
                        AIProcess_QueueDialogueInterrupt(actor->pCurrentProcess, true);
                } else {
                    if (!(BSRandom::Float(0.0f, 100.0f) > fAIRandomChancePlayerInterrupt_uValue_str))
                        pPlayer_2->pCurrentProcess->ProcessGreet(pPlayer_2, kMiscDialogue, esubtype, spref, 0, false, false, false, false);
                    spref->FadeCurrentDialogue();
                    if (actor && actor->pCurrentProcess)
                        AIProcess_QueueDialogueInterrupt(actor->pCurrentProcess, false);
                }
            }
        }
    }
}
}   // namespace ns_MenuTopicManager_TryToInterruptDialogueLine

// @f4 0x140ca3160  game/dialogue/MenuTopic.cpp:701
namespace ns_MenuTopicManager_OnMenuButtonPress {
// src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t uiRefCount;
};

// The low 10 bits of the count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// src: RTTI (BaseFormComponent)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// What the reference's slot 0x5c virtual returns; only its flags word is touched here.
struct RefVirtualResult {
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint32_t uiFlags;
};

// src: RTTI (TESForm)
class TESForm : public BaseFormComponent {
public:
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
    virtual RefVirtualResult* GetCurrentScene();

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t unk30[0x2d0];
};

class AIProcess;
class Actor;

enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE {};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
public:
    AIProcess* currentProcess;  // +0x300
};

// src: RTTI (PlayerCharacter)
class PlayerCharacter : public Actor {
public:
    // src: PC_PDB_2019 0x140eb8c50
    void SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE aType);
};

// src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    // src: PC_PDB_2019 0x140e3a4d0
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aType, DIALOGUE_SUBTYPE aSubtype, TESObjectREFR* apTarget,
        BGSDialogueBranch* apBranch, bool a1, bool a2, bool a3, bool a4);
};

// src: PC_PDB_2019 DialogueMenuUtils
namespace DialogueMenuUtils {
    // src: PC_PDB_2019 0x1412ba200
    void HideButtons();
}

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}

    unsigned int iBits;
};


// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: PC_PDB_2019 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

// src: PC_PDB_2019 MenuTopicManager (the base sub-objects are stood in by the leading members)
class MenuTopicManager {
public:
    void* pMenuOpenCloseSinkVtbl;  // +0x00
    void* pPositionPlayerSinkVtbl;  // +0x08
    uint32_t unk10;
    RefHandle hSpeaker;  // +0x14
    RefHandle hLastSpeaker;  // +0x18
    BSInputEnableLayer* pInputLayer;  // +0x20
    float fReLookTimer;  // +0x28
    float fNotInMenuTimer;  // +0x2c
    float fRestartMenuOnFocus;  // +0x30
    float fMenuStart;  // +0x34
    float fButtonShowTimer;  // +0x38
    float CenterPoint[3];  // +0x3c
    uint32_t uiNumRefsInScene;  // +0x48
    bool bMenuOpen;  // +0x4c
    bool bShutMenu;  // +0x4d
    bool bCanSkip;  // +0x4e
    bool bShuttingDown;  // +0x4f
    bool bMenuSlow;  // +0x50
    bool bDoneFOV;  // +0x51
    bool bLeaveMenuOpen;  // +0x52
    bool bShowhelpbutton;  // +0x53
    bool bNeedEnterDialogueAction;  // +0x54
    bool bAllowInput;  // +0x55

    // src: PC_PDB_2019 0x140ca2e30
    void TryToInterruptDialogueLine(DIALOGUE_SUBTYPE aSubtype);
    void OnMenuButtonPress(SCENE_ACTION_PLAYER_RESPONSE_TYPE aType);
};

// MenuTopicManager::pinstanceS
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
// The player.
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140ca3160
void MenuTopicManager::OnMenuButtonPress(SCENE_ACTION_PLAYER_RESPONSE_TYPE aType)
{
    NiPointer<TESObjectREFR> spref;
    const RefHandle hRef = hSpeaker;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spref);
    {
        NiPointer<TESObjectREFR> spSpeaker;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hSpeaker, spSpeaker);
    }

    DIALOGUE_SUBTYPE eSubtype = (DIALOGUE_SUBTYPE)0x73;
    switch (aType) {
    case SAPR_POSITIVE:
        eSubtype = (DIALOGUE_SUBTYPE)0x71;
        break;
    case SAPR_NEGATIVE:
        eSubtype = (DIALOGUE_SUBTYPE)0x72;
        break;
    case SAPR_NEUTRAL:
        eSubtype = (DIALOGUE_SUBTYPE)0x73;
        break;
    case SAPR_QUESTION:
        eSubtype = (DIALOGUE_SUBTYPE)0x74;
        break;
    }

    if (!bAllowInput) {
        TryToInterruptDialogueLine(eSubtype);
    } else if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bAllowInput) {
        pPlayer_2->SetLastDialogueInput(aType);
        RefVirtualResult* pResult = pPlayer_2->GetCurrentScene();
        if (pResult) {
            pResult->uiFlags &= ~0x400;
        }
        bCanSkip = false;
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bShowhelpbutton = false;
        if (bAllowInput) {
            DialogueMenuUtils::HideButtons();
        }
        bAllowInput = false;
    } else {
        pPlayer_2->currentProcess->ProcessGreet(pPlayer_2, (DIALOGUE_TYPE)7, eSubtype, spref, nullptr, false, false, false, false);
    }
}
}   // namespace ns_MenuTopicManager_OnMenuButtonPress

// @f4 0x140ca3f50  game/dialogue/MenuTopic.cpp:576
namespace ns_MenuTopicManager_SpeakerShutMenu {
// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSScene;
class TESTopicInfo;

// src: PC_PDB_2019 (TESForm)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void Unk260();
    virtual void Unk268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual bool SetDialoguewithPlayer(bool abFlag, bool abForce, TESTopicInfo* apInfo);
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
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
    virtual void Unk380();
    virtual void Unk388();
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
    virtual void Unk458();
    virtual void Unk460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk508();
    virtual void Unk510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk598();
    virtual void Unk5A0();
    virtual void Unk5A8();
    virtual void Unk5B0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual bool IsInCombat() const;

    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

class TESObjectREFR;

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


class TESTopicInfo;
class Actor;

// src: PC_PDB_2019 (BGSScene)
class BGSScene
{
public:
    // The walk-away flag, inherited from the template scene.
    bool QPlayerDialogueScene() const;
    void SetPlayerWalkAway(bool abWalkAway);
    void StartWalkAway();

    char pad000[0x28];
    unsigned int m_uFlags;
    char pad02c[0x84];
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void ClearDialogHeadTrackTarget(Actor* apActor, bool abClearAll);
    bool CheckforNewPackage(Actor* apActor, bool abForce);
    void ClearCurrentDataforProcess(Actor* apActor);
    const IAIWorldLocation* GetSandboxLocation() const;
    void SetProcedureEvalTimer(float afTime);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void ResetGreetingTimer();
    void ForceDetect(Actor* apTarget, bool abForce, float afTime);
    bool IsInSittingSleepingState(bool abCheckFurniture);

    char pad030[0x2a0];
    unsigned int m_uFlags;
    char pad2d4[0x2c];
    AIProcess* pCurrentProcess;
    char pad308[0x138];
    unsigned int uiFlags2;
};


namespace DialogueMenuUtils
{
void CloseMenu();
}

// src: PC_PDB_2019 (MenuTopicManager)
class MenuTopicManager
{
public:
    void SpeakerShutMenu(TESObjectREFR* apRef, BGSScene* apCurrentScene, bool abShutMenu);

private:
    void ClearData();

public:
    char pad000[0x14];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSpeaker;
    char pad018[0x34];
    bool bMenuOpen;
    char pad04d[0x2];
    bool bShuttingDown;
    char pad050[0x3];
    bool bShowhelpbutton;
    char pad054[0x2];
    bool b3rdPersonCameraReady;
};

extern Actor* pPlayer_2;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern BGSSaveLoadGame* pSaveLoadGame;
// How long the speaker keeps track of the player after the menu closes.
extern const float real_bf800000;

// src: PC_PDB_2019 0x140ca3f50
void MenuTopicManager::SpeakerShutMenu(TESObjectREFR* apRef, BGSScene* apCurrentScene, bool abShutMenu)
{
    BGSScene* pPlayerScene = pPlayer_2->GetCurrentScene();
    if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
        return;
    if (pPlayerScene && apCurrentScene != pPlayerScene && apCurrentScene)
        return;

    b3rdPersonCameraReady = false;
    NiPointer<TESObjectREFR> spspeaker;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hSpeaker, spspeaker);
    if (!spspeaker)
        return;

    spspeaker->SetDialoguewithPlayer(false, false, 0);
    pPlayer_2->pCurrentProcess->ClearDialogHeadTrackTarget(pPlayer_2, false);

    Actor* pActor = 0;
    if (apRef)
        pActor = (apRef->cFormType == 0x41) ? static_cast<Actor*>(apRef) : 0;
    if (!pActor)
        pActor = (spspeaker->cFormType == 0x41) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spspeaker)) : 0;

    if (!static_cast<bool>((pSaveLoadGame->iGlobalFlags >> 1) & 1) && pActor && pActor->pCurrentProcess && !static_cast<bool>((pActor->iFormFlags >> 11) & 1)
        && !static_cast<bool>((pActor->iFormFlags >> 5) & 1))
    {
        pActor->m_uFlags &= ~0x1000;
        pActor->ResetGreetingTimer();
        pActor->ForceDetect(pPlayer_2, false, real_bf800000);
        if (!pActor->IsInCombat() && !static_cast<bool>((pActor->uiFlags2 >> 4) & 1) && pActor->pCurrentProcess->CheckforNewPackage(pActor, true))
        {
            pActor->pCurrentProcess->ClearCurrentDataforProcess(pActor);
            if (!pActor->IsInSittingSleepingState(false) || !pActor->pCurrentProcess->GetSandboxLocation())
                pActor->pCurrentProcess->SetProcedureEvalTimer(0.0f);
        }
    }

    if (pPlayerScene)
    {
        BGSScene* pTemplate = pPlayerScene->pTemplateScene;
        bool bWalkAway = pTemplate ? pTemplate->QPlayerDialogueScene() : ((pPlayerScene->uiFlags >> 5) & 1) != 0;
        if (bWalkAway)
        {
            bool bNoWalkAwayDialogue = pTemplate ? static_cast<bool>((pTemplate->uiFlags >> 6) & 1) : static_cast<bool>((pPlayerScene->uiFlags >> 6) & 1);
            if (!bNoWalkAwayDialogue)
            {
                if (!static_cast<bool>((pPlayerScene->m_uFlags >> 9) & 1))
                    pPlayerScene->SetPlayerWalkAway(true);
                pPlayerScene->StartWalkAway();
            }
        }
    }

    ClearData();
    if (abShutMenu)
    {
        DialogueMenuUtils::CloseMenu();
        bShuttingDown = true;
        bShowhelpbutton = false;
    }
}
}   // namespace ns_MenuTopicManager_SpeakerShutMenu

// @f4 0x140ca46e0  game/dialogue/MenuTopic.cpp:156
namespace ns_MenuTopicManager_FinishLoadGame {
// src: PC_PDB_2019 0x140ca46e0 (function name, local name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, slots, bases, layouts)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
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

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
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

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};


// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};


// src: PDB 1.10.155 (bases, slots 74 to 91, GetCurrentScene and SetCurrentScene in slots 92 and 93)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (the response this function sets, with its value)
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE
{
    SAPR_NONE = 4
};

// src: PDB 1.10.155 (base, SetLastDialogueInput)
class PlayerCharacter : public Actor
{
public:
    void SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE aeInput);
};

// pPlayer (src: PDB 1.10.155), the global pointer to the player, not named in the shared map
extern NiPointer<PlayerCharacter> pPlayer_2;

// src: PDB 1.10.155 (members, FinishLoadGame; the size, 0x60)
class MenuTopicManager
{
public:
    void FinishLoadGame(BGSLoadGameBuffer*);

private:
    uint8_t unknown000[0x14];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSpeaker;
    uint8_t unknown018[0x34];
    bool bMenuOpen;
    uint8_t unknown04d[0x13];
};

// After a load with the dialogue menu open, clears the player's last dialogue input and gives the player the scene the
// speaker is in; with no speaker left, the menu counts as closed. The load buffer is unnamed in the PDB and unused.
void MenuTopicManager::FinishLoadGame(BGSLoadGameBuffer*)
{
    if (bMenuOpen)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > speaker(hSpeaker);
        pPlayer_2->SetLastDialogueInput(SAPR_NONE);
        if (speaker)
            pPlayer_2->SetCurrentScene(speaker->GetCurrentScene());
        else
            bMenuOpen = false;
    }
}
}   // namespace ns_MenuTopicManager_FinishLoadGame

// @f4 0x142a9ab70  game/dialogue/MenuTopic.cpp:50
namespace ns_init_bDialogueActiveRefRequired {
// src: PC_PDB_2019 0x142a9ab70: bDialogueActiveRefRequired. One definition, two functions: its dynamic initializer 0x142a9ab70 and its atexit
// destructor 0x142bd7360.
SettingT<INISettingCollection> bDialogueActiveRefRequired("bDialogueActiveRefRequired:Dialogue", true);
}   // namespace ns_init_bDialogueActiveRefRequired

// @f4 0x142a9abd0  game/dialogue/MenuTopic.cpp:52
// src: PC_PDB_2019 0x142a9abd0: bDialogueSwingCameraNewPlayerInput. One definition, two functions: its dynamic initializer 0x142a9abd0 and its atexit
// destructor 0x142bd73a0.
SettingT<INISettingCollection> bDialogueSwingCameraNewPlayerInput("bDialogueSwingCameraNewPlayerInput:Dialogue", false);

// @f4 0x142a9ac30  game/dialogue/MenuTopic.cpp:51
namespace ns_init_bDialogueUseFrustrumCheckNotPick {
// src: PC_PDB_2019 0x142a9ac30: bDialogueUseFrustrumCheckNotPick. One definition, two functions: its dynamic initializer 0x142a9ac30 and its atexit
// destructor 0x142bd73e0.
SettingT<INISettingCollection> bDialogueUseFrustrumCheckNotPick("bDialogueUseFrustrumCheckNotPick:Dialogue", true);
}   // namespace ns_init_bDialogueUseFrustrumCheckNotPick

// @f4 0x142bd7360
// src: PC_PDB_2019 0x142a9ab70: bDialogueActiveRefRequired. One definition, two functions: its dynamic initializer 0x142a9ab70 and its atexit
// destructor 0x142bd7360.
SettingT<INISettingCollection> bDialogueActiveRefRequired("bDialogueActiveRefRequired:Dialogue", true);

// @f4 0x142bd73a0
namespace ns_atexit_bDialogueSwingCameraNewPlayerInput {
// src: PC_PDB_2019 0x142a9abd0: bDialogueSwingCameraNewPlayerInput. One definition, two functions: its dynamic initializer 0x142a9abd0 and its atexit
// destructor 0x142bd73a0.
SettingT<INISettingCollection> bDialogueSwingCameraNewPlayerInput("bDialogueSwingCameraNewPlayerInput:Dialogue", false);
}   // namespace ns_atexit_bDialogueSwingCameraNewPlayerInput

// @f4 0x142bd73e0
// src: PC_PDB_2019 0x142a9ac30: bDialogueUseFrustrumCheckNotPick. One definition, two functions: its dynamic initializer 0x142a9ac30 and its atexit
// destructor 0x142bd73e0.
SettingT<INISettingCollection> bDialogueUseFrustrumCheckNotPick("bDialogueUseFrustrumCheckNotPick:Dialogue", true);
