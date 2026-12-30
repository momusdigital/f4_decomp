// Functions of game/ai/BGSPlayerMusicChanger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "shared/BSIMusicType.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"

// @f4 0x140e8ff20  game/ai/BGSPlayerMusicChanger.cpp:47
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};



// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    // src: f4decomp_symbols.json (TESForm::GetFormByNumericID)
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// A music type form.  src: PC_PDB_2019 BGSMusicType (bases TESForm, BSIMusicType at 0x20)
class BGSMusicType : public TESForm, public BSIMusicType {
};

// A cell.  src: RTTI (TESObjectCELL); form type 0x3f
class TESObjectCELL : public TESForm {
public:
    // src: PC_PDB_2019 0x1403b50f0
    BGSMusicType* GetMusicType();
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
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

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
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

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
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

// Sent about an actor.  src: PC_PDB_2019 BGSActorEvent
struct BGSActorEvent {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
};

// Sent when an actor enters or leaves a cell.  src: PC_PDB_2019 BGSActorCellEvent
struct BGSActorCellEvent : public BGSActorEvent {
    // The value names are not known; 0 is the one that changes the music.
    enum CELL_EVENT_TYPE {
        CELL_EVENT_TYPE_0 = 0
    };

    unsigned int uiCellID;
    CELL_EVENT_TYPE eType;
};

struct BGSActorDeathEvent;

// A message to the music system.  src: PC_PDB_2019 BSMusicEvent
struct BSMusicEvent {
    // The value names are not known; 0 is sent for the new music, 1 for the music it replaces.
    enum MUSIC_MESSAGE_TYPE {
        MUSIC_MESSAGE_TYPE_0 = 0,
        MUSIC_MESSAGE_TYPE_1 = 1
    };

    BSMusicEvent(BSIMusicType* apMusicType, MUSIC_MESSAGE_TYPE aeMsgType, const char* apDebugMessage)
        : pMusicType(apMusicType), eMsgType(aeMsgType), pDebugMessage(apDebugMessage) {}

    // src: f4decomp_symbols.json (BSMusicEvent::ProcessEvent)
    static void ProcessEvent(const BSMusicEvent& arEvent);

    BSIMusicType* pMusicType;
    const MUSIC_MESSAGE_TYPE eMsgType;
    const char* pDebugMessage;
};


// Changes the music when the player enters a cell.  src: PC_PDB_2019 BGSPlayerMusicChanger
class BGSPlayerMusicChanger : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSActorDeathEvent>,
                              public BSTSingletonImplicit<BGSPlayerMusicChanger> {
public:
    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& aEvt, BSTEventSource<BGSActorCellEvent>*);

    Actor* pPlayer;
    BGSMusicType* pLastCellMusic;
};

// When the player enters a cell with other music, stops the old music and starts the cell's.
// src: PC_PDB_2019 0x140e8ff20
BSEventNotifyControl BGSPlayerMusicChanger::ProcessEvent(const BGSActorCellEvent& aEvt, BSTEventSource<BGSActorCellEvent>*)
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aEvt.hActor, spactor);
    if (aEvt.eType == BGSActorCellEvent::CELL_EVENT_TYPE_0 && pPlayer && pPlayer == spactor) {
        TESForm* pForm = TESForm::GetFormByNumericID(aEvt.uiCellID);
        if (pForm && pForm->formType == 0x3f) {
            BGSMusicType* pMusic = static_cast<TESObjectCELL*>(pForm)->GetMusicType();
            if (pMusic != pLastCellMusic) {
                if (pLastCellMusic) {
                    BSMusicEvent::ProcessEvent(BSMusicEvent(pLastCellMusic, BSMusicEvent::MUSIC_MESSAGE_TYPE_1, ""));
                }
                if (pMusic) {
                    BSMusicEvent::ProcessEvent(BSMusicEvent(pMusic, BSMusicEvent::MUSIC_MESSAGE_TYPE_0, ""));
                }
                pLastCellMusic = pMusic;
            }
        }
    }
    return BSEventNotify_Continue;
}
