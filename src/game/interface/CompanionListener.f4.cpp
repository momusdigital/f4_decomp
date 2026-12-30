// Functions of game/interface/CompanionListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/HandleManager.h"
#include "BSTEventSink.h"
#include "types/BGSDialogueBranch.h"
#include "types/TESTopic.h"
#include "types/TESPackage.h"
#include "types/IMultiActivateUser.h"

// @f4 0x1409ffbe0  game/interface/CompanionListener.cpp:112
namespace ns_CompanionListener_OnButtonRelease {
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() {
        if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
            DeleteThis();
    }
};
template <class T> class NiPointer {
public:
    T* pObject;
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pold = pObject;
        if (pold != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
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
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Virtual005();
    virtual void Virtual006();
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
    virtual void Virtual050();
    virtual void Virtual051();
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
    virtual void Virtual076();
    virtual void Virtual077();
    virtual bool IsTalking();
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor;
enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};
enum ContainerMenuMode {};

class AIProcess {
public:
    bool ProcessGreet(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
    TESPackage* GetCommandPackage() const;
    void QueueDialogueToSay(Actor* apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESTopic* apTopic, TESObjectREFR* apTarget);
};

class Actor : public TESObjectREFR {
public:
    void SetCommandState(bool abFlag, bool abWorkShopCommandMode);
    char pad30[0x300 - 0x30];
    AIProcess* currentProcess;
};

class PlayerCharacter : public Actor {
public:
    void SetActorDoingPlayerCommand(Actor* apActor);
    bool ActivatePickRef();
};

class ContainerMenu {
public:
    static void OpenContainerMenu(TESObjectREFR& arContainer, ContainerMenuMode aeMode, bool aContainerAnimatingOpen);
};

class MultiActivateManager {
public:
    enum BUTTON_INDEX {};
};


class CompanionListener : public IMultiActivateUser {
public:
    virtual void OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex);
    const char* pCommandText;
    char _IsEnabled[0x18];
};

extern BSPointerHandle<TESObjectREFR> CompanionListener_CurrCompanion;
extern PlayerCharacter* pPlayer_2;

static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->formType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// src: PC_PDB_2019 0x1409ffbe0
void CompanionListener::OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(CompanionListener_CurrCompanion, spref);
    if (spref) {
        switch (aIndex) {
        case 3: {
            pPlayer_2->SetActorDoingPlayerCommand(0);
            Actor* pactor = AsActor(spref);
            if (pactor)
                pactor->SetCommandState(false, false);
        }
        // fall through
        case 0:
            pPlayer_2->ActivatePickRef();
            break;
        case 1: {
            Actor* pactor = AsActor(spref);
            if (pactor) {
                pactor->SetCommandState(false, false);
                if (pactor->currentProcess && !pactor->currentProcess->GetCommandPackage())
                    pPlayer_2->currentProcess->QueueDialogueToSay(pPlayer_2, (DIALOGUE_TYPE)1, (DIALOGUE_SUBTYPE)11, 0, pactor);
            }
            break;
        }
        case 2: {
            Actor* pactor = AsActor(spref);
            pPlayer_2->SetActorDoingPlayerCommand(0);
            if (pactor) {
                pactor->SetCommandState(false, false);
                if (!pactor->IsTalking() && pactor->currentProcess->ProcessGreet(pactor, (DIALOGUE_TYPE)4, (DIALOGUE_SUBTYPE)23, pPlayer_2, 0, false, false, false, false))
                    break;
            }
            ContainerMenu::OpenContainerMenu(*spref, (ContainerMenuMode)3, false);
            break;
        }
        }
    }
}
}   // namespace ns_CompanionListener_OnButtonRelease

// @f4 0x140a00870  bscore/BSTGlobalEvent.h:112
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class CompanionMenuEnabled;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<CompanionMenuEnabled>* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<CompanionMenuEnabled> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<CompanionMenuEnabled> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled = static_cast<BSTGlobalEvent::EventSource<CompanionMenuEnabled>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<CompanionMenuEnabled>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
