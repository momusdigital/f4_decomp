// Functions of game/ai/PlayerRegionState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include "TESForm.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include "BSTEventSource.h"
#include "BSPointerHandle.h"
#include "types/BGSActorCellEvent.h"
#include "types/BGSMusicType.h"
#include "types/TESWeather.h"
#include "types/TESRegion.h"
#include "types/BGSSaveFormBuffer.h"

// @f4 0x140f01910  game/ai/PlayerRegionState.cpp:55
namespace ns_PlayerRegionState_ctor {
class PlayerRegionState;
class TESDataHandler;
struct BGSHotloadCompletedEvent;

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;       // TESDataHandler* pinstanceS
extern PlayerRegionState* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;    // PlayerRegionState* pinstanceS

template <class T> class BSTEventSource;


template <class T>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<T>* apSink);
};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>
{
};


template <class T>
struct BSTSingletonSDMOpStaticBufferData
{
};

template <class Traits, class T>
struct BSTSingletonSDMBase : public Traits, public BSTSingletonSDMOpStaticBufferData<T>
{
};

template <class T, class Policy>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy>, T>
{
public:
    BSTSingletonSDM() throw();
};

struct BSTSingletonSDMOpStaticBuffer;

template <>
inline BSTSingletonSDM<PlayerRegionState, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM() throw();

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

struct LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
    LocalBSTArray() throw() {}
};

class PlayerRegionState : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSHotloadCompletedEvent>, public BSTSingletonSDM<PlayerRegionState, BSTSingletonSDMOpStaticBuffer>
{
public:
    struct Data
    {
        Data() : pUnk30(0), pUnk38(0), uiUnk40(0), usUnk48(0) {}

        LocalBSTArray kArrayA;     // 0x00
        LocalBSTArray kArrayB;     // 0x18
        void* pUnk30;                   // 0x30
        void* pUnk38;                   // 0x38
        uint32_t uiUnk40;               // 0x40
        uint32_t uiPad44;               // 0x44 (not touched)
        uint16_t usUnk48;               // 0x48
    };

    PlayerRegionState(BSTEventSource<BGSActorCellEvent>* apSource);
    virtual ~PlayerRegionState();
    virtual int ProcessEvent(const BGSActorCellEvent& arEvent, BSTEventSource<BGSActorCellEvent>* apSource);
    virtual int ProcessEvent(const BGSHotloadCompletedEvent& arEvent, BSTEventSource<BGSHotloadCompletedEvent>* apSource);

    Data MyData;                                    // 0x18
    BSReadWriteLock MyDataLock;                     // 0x68
    BSTEventSource<BGSActorCellEvent>* pSource;     // 0x70
};

template <>
inline BSTSingletonSDM<PlayerRegionState, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM() throw()
{
    BSTSingletonSDMBase_pinstanceS_PlayerRegionState = static_cast<PlayerRegionState*>(this);
}

// src: PC_PDB_2019 0x140f01910
PlayerRegionState::PlayerRegionState(BSTEventSource<BGSActorCellEvent>* apSource)
    : pSource(apSource)
{
    if (pSource)
        pSource->RegisterSink(this);
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->RegisterSink(this);
}
}   // namespace ns_PlayerRegionState_ctor

// @f4 0x140f01a80  game/ai/PlayerRegionState.cpp:221
namespace ns_PlayerRegionState_ProcessEvent_BGSActorCellEvent {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};


// Locks a BSReadWriteLock for writing through the engine's scoped guard.
template <class T>
struct Unknown_WritePolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};



// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A (16 bytes, no fields of its own)
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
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

// A cell.  src: RTTI (TESObjectCELL); form type 0x3f
class TESObjectCELL : public TESForm {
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

// A BSTArray of pointers on the heap allocator.
template <class T>
struct Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void clear()
    {
        if (data) {
            size = 0;
        }
    }
};

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR (first fields)
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // event sinks and interfaces
    const void* const* activeGraphSinkVtable;
    const void* const* animationGraphSinkVtable;
    const void* const* inventoryListSinkVtable;
    const void* const* animationGraphHolderVtable;
    const void* const* keywordFormBaseVtable;
    const void* const* actorValueOwnerVtable;
    // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    BSSpinLock actorValueSourceLock;
    Unknown_Array<void*> actorValueSinks;
    Unknown_Array<void*> actorValuePendingRegisters;
    Unknown_Array<void*> actorValuePendingUnregisters;
    int8_t actorValueNotifying;
    TESObjectCELL* parentCell;
    OBJ_REFR data;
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

    T* operator->() const { return m_pObject; }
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

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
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
    // The value names are not known; 0 is the one that updates the region state.
    enum CELL_EVENT_TYPE {
        CELL_EVENT_TYPE_0 = 0
    };

    unsigned int uiCellID;
    CELL_EVENT_TYPE eType;
};

struct BGSHotloadCompletedEvent;
class TESRegionSound;
class TESRegion;

// src: PC_PDB_2019 BSTSingletonSDMOpStaticBuffer
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
};

// src: PC_PDB_2019 BSTSDMTraits
template <class T>
struct BSTSDMTraits {
};

// src: PC_PDB_2019 BSTSingletonSDMBase
template <class Traits, class Buffer>
struct BSTSingletonSDMBase : public Traits, public Buffer {
};

// src: PC_PDB_2019 BSTSingletonSDM
template <class T, template <class> class Buffer>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T>, Buffer<T> > {
};

// The player's region state.  src: PC_PDB_2019 PlayerRegionState
class PlayerRegionState : public BSTEventSink<BGSActorCellEvent>, public BSTEventSink<BGSHotloadCompletedEvent>,
                          public BSTSingletonSDM<PlayerRegionState, BSTSingletonSDMOpStaticBuffer> {
public:
    // src: PC_PDB_2019 PlayerRegionState::Data
    struct Data {
        Unknown_Array<TESRegionSound*> RegionSoundsA;
        Unknown_Array<TESRegion*> BorderRegions;
        TESRegion* pLastKnownWeatherRegion;
        BGSMusicType* pLastKnownRegionMusic;
        float OcclusionAccuracy;
        float LODMult;
        bool bPlayerCellFullyBorderContained;
        bool bLastTestInBorderRegion;
    };

    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& aEvt, BSTEventSource<BGSActorCellEvent>*);

    // src: f4decomp_symbols.json (PlayerRegionState::DetermineRegionStateFromLocation)
    static void DetermineRegionStateFromLocation(TESObjectCELL& arCell, const NiPoint3& arLocation, Data& arData);

    Data MyData;
    BSReadWriteLock MyDataLock;
    BSTEventSource<BGSActorCellEvent>* pSource;
};

// Updates the region state when the player's actor enters a cell; otherwise clears it.
// src: PC_PDB_2019 0x140f01a80
BSEventNotifyControl PlayerRegionState::ProcessEvent(const BGSActorCellEvent& aEvt, BSTEventSource<BGSActorCellEvent>*)
{
    Unknown_ContextScope scope(0x66);
    BSAutoLock<BSReadWriteLock, Unknown_WritePolicy> guard(MyDataLock);
    if (aEvt.eType == BGSActorCellEvent::CELL_EVENT_TYPE_0) {
        TESForm* pForm = TESForm::GetFormByNumericID(aEvt.uiCellID);
        TESObjectCELL* pCell = pForm->formType == 0x3f ? static_cast<TESObjectCELL*>(pForm) : nullptr;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aEvt.hActor, spactor);
        if (pCell && spactor) {
            DetermineRegionStateFromLocation(*pCell, spactor->data.Location, MyData);
        }
    } else {
        MyData.RegionSoundsA.clear();
        MyData.bPlayerCellFullyBorderContained = false;
        MyData.bLastTestInBorderRegion = false;
        MyData.BorderRegions.clear();
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_PlayerRegionState_ProcessEvent_BGSActorCellEvent

// @f4 0x140f01b90  game/ai/PlayerRegionState.cpp:254
namespace ns_PlayerRegionState_ProcessEvent_BGSHotloadCompletedEvent {
class TESObjectCELL;
class TESRegion;

// src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1,
};


// src: PC_PDB_2019 (BSTEventSink<Event>)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

struct BGSActorCellEvent;
struct BGSHotloadCompletedEvent;



// Scoped write lock.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Empties the array and keeps its block.
    void Clear()
    {
        if (Allocator::data)
            size = 0;
    }
};

// src: PC_PDB_2019 (PlayerCharacter: parent cell at 0xb8, position at 0xd0)
class PlayerCharacter
{
public:
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    const NiPoint3& GetPosition() const { return kPosition; }

    char cData[0xb8];
    TESObjectCELL* pParentCell;
    char cData0C0[0x10];
    NiPoint3 kPosition;
};

extern PlayerCharacter* pPlayer_2;   // the player

// src: PC_PDB_2019 (PlayerRegionState, 120 bytes)
class PlayerRegionState : public BSTEventSink<BGSActorCellEvent>,
                          public BSTEventSink<BGSHotloadCompletedEvent>,
                          public BSTSingletonSDM<PlayerRegionState, BSTSingletonSDMOpStaticBuffer>
{
public:
    // The regions the player stands in (layout from the code: two region lists, two region pointers and two flags).
    struct Data
    {
        BSTArray<TESRegion*> Regions;
        BSTArray<TESRegion*> WeatherRegions;
        TESRegion* pMapRegion;
        TESRegion* pSoundRegion;
        char cData40[8];
        unsigned short usFlags;
    };

    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& arEvent, BSTEventSource<BGSActorCellEvent>* apSource);
    virtual BSEventNotifyControl ProcessEvent(const BGSHotloadCompletedEvent& arEvent, BSTEventSource<BGSHotloadCompletedEvent>* apSource);

    static void DetermineRegionStateFromLocation(TESObjectCELL& arCell, const NiPoint3& arLocation, Data& arData);

    Data MyData;
    BSReadWriteLock MyDataLock;
    BSTEventSource<BGSActorCellEvent>* pSource;
};

// After a hotload, rebuilds the region state from the player's cell and position.
// src: PC_PDB_2019 0x140f01b90
BSEventNotifyControl PlayerRegionState::ProcessEvent(const BGSHotloadCompletedEvent&, BSTEventSource<BGSHotloadCompletedEvent>*)
{
    BSAutoWriteLock kLock(MyDataLock);
    MyData.Regions.Clear();
    MyData.WeatherRegions.Clear();
    MyData.pMapRegion = 0;
    MyData.pSoundRegion = 0;
    MyData.usFlags = 0;
    PlayerCharacter* pPlayer = pPlayer_2;
    TESObjectCELL* pCell = pPlayer ? pPlayer->GetParentCell() : 0;
    if (pCell)
        DetermineRegionStateFromLocation(*pCell, pPlayer->GetPosition(), MyData);
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_PlayerRegionState_ProcessEvent_BGSHotloadCompletedEvent

// @f4 0x140f01c70  game/ai/PlayerRegionState.cpp:309
namespace ns_PlayerRegionState_CurrentBorderRegionPointTest {

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct ArgPair {
    uint32_t* ptr;
    uint8_t flag;
};

struct Obj0f01c70 {
    uint8_t unk00[0x30];
    uint8_t sub30[0x31];
    uint8_t b61;
    uint8_t unk62[6];
    BSReadWriteLock lock68;
};

extern void TESRegionPoint_ctor_NiPoint3(uint32_t* out);
extern void BSTArray_ForEach_TESRegion(void* sub, ArgPair* pair);

// src: PC_PDB_2019 0x140f01c70
uint8_t LocalFn(Obj0f01c70* self) {
    uint32_t tmp;
    TESRegionPoint_ctor_NiPoint3(&tmp);
    ArgPair isectTest;
    isectTest.ptr = &tmp;
    isectTest.flag = 0;
    uint8_t res;
    {
        ScopedReadLock guard(&self->lock68);
        BSTArray_ForEach_TESRegion(self->sub30, &isectTest);
        res = isectTest.flag;
        self->b61 = res;
    }
    return res;
}
}   // namespace ns_PlayerRegionState_CurrentBorderRegionPointTest

// @f4 0x140f01cf0  game/ai/PlayerRegionState.cpp:322
namespace ns_PlayerRegionState_SaveGame {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct TESRegion
{
    char pad00[0x38];
    TESRegion* pCurrentWeather;
};

void BGSSaveGameBuffer_SaveFormID_TESForm(void* target, TESRegion* object, int flags);

struct ScopedLock
{
    ScopedLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};

struct PlayerRegionState
{
    char pad00[0x48];
    TESRegion* MyData_pLastKnownWeatherRegion;
    char pad50[0x18];
    void* MyDataLock;
    void SaveGame(BGSSaveFormBuffer* arg);
};

void PlayerRegionState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    ScopedLock lock((void*)&MyDataLock);

    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, MyData_pLastKnownWeatherRegion, 0);

    TESRegion* object = MyData_pLastKnownWeatherRegion;
    if (object != 0)
        object = object->pCurrentWeather;
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, object, 0);
}
}   // namespace ns_PlayerRegionState_SaveGame

// @f4 0x140f01d60  game/ai/PlayerRegionState.cpp:331
namespace ns_PlayerRegionState_LoadGame {
extern "C" void BSReadWriteLock_LockForWrite(BSSpinLock*);extern "C" void BSReadWriteLock_UnlockWrite(BSSpinLock*);
struct Guard{BSSpinLock* lock;Guard(BSSpinLock* p):lock(p){BSReadWriteLock_LockForWrite(p);}~Guard(){if(lock)BSReadWriteLock_UnlockWrite(lock);}};
TESForm* TESForm_GetFormByNumericID(unsigned);
struct BGSLoadFormBuffer{void BGSLoadGameBuffer_LoadFormID(unsigned*);};
template<class T>T* ReadForm(BGSLoadFormBuffer* b){unsigned id=0;b->BGSLoadGameBuffer_LoadFormID(&id);return dynamic_cast<T*>(TESForm_GetFormByNumericID(id));}
struct PlayerRegionState{char fields[0x48];TESRegion* region;char rest50[0x18];BSSpinLock lock;void PlayerRegionState_LoadGame(BGSLoadFormBuffer*);};
void PlayerRegionState::PlayerRegionState_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer){Guard guard(&lock);region=ReadForm<TESRegion>(apLoadGameBuffer);TESWeather* weather=ReadForm<TESWeather>(apLoadGameBuffer);if(region&&weather)region->SetCurrentWeather(weather);}
}   // namespace ns_PlayerRegionState_LoadGame
