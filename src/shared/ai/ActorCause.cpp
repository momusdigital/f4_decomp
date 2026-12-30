// Functions of shared/ai/ActorCause in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayIterator.h"
#include "TESForm.h"
#include "enums/BSContainer.h"

// @f4 0x140699820  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorCause_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActorCause_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ActorCause_lambda_3917b636_operator_call

// @f4 0x140699870  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorCause_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool ActorCause_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_ActorCause_lambda_4b841932_operator_call

// @f4 0x1406998c0  shared/ai/ActorCause.cpp:37
namespace ns_ActorCause_ctor {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern uint32_t iActorCauseIDCounter;
extern uint32_t kCauseLock;
extern uint32_t kCauseList_iAllocSize;
extern BSTArrayHeapAllocator kCauseList;
extern BSTArrayBase kCauseList_iSize;

struct ActorCause
{
    uint32_t hActor;
    float kOrigin_x;
    float kOrigin_y;
    float kOrigin_z;
    uint32_t iActorCauseID;
    uint32_t iRefCount;
};

ActorCause* ActorCause_ctor(ActorCause* effect)
{
    effect->hActor = 0;
    effect->kOrigin_x = NiPoint3_ZERO;
    effect->kOrigin_y = NiPoint3_ZERO_y;
    (&effect->kOrigin_z)[0] = NiPoint3_ZERO_z;
    effect->iRefCount = 0;

    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&kCauseLock, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    effect->iActorCauseID = iActorCauseIDCounter++;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&kCauseList);
    uint32_t slotIndex = kCauseList_iSize.AddUninitialized(functor, kCauseList_iAllocSize, 8);
    if (slotIndex != (uint32_t)-1) {
        ActorCause** elements = (ActorCause**)kCauseList.data;
        ActorCause** slot = &elements[slotIndex];
        if (slot != 0) {
            *slot = effect;
        }
    }
    _mm_mfence();
    _InterlockedExchange((long*)&kCauseLock, 0);
    return effect;
}
}   // namespace ns_ActorCause_ctor

// @f4 0x1406999d0  shared/ai/ActorCause.cpp:46
namespace ns_ActorCause_dtor {
struct ActorCause
{
    void* dispatch;
    void* registration;
    int32_t iActorCauseID;
};

struct ProcedureSettings
{
    uint8_t settingsHeader[0x360];
    uint32_t flags;

    bool ExcludeUnregistered() const
    {
        return (flags >> 1) & 1;
    }
};

extern ProcedureSettings* pSaveLoadGame;
extern volatile long kCauseLock;
extern ActorCause** kCauseList;
extern uint32_t kCauseList_iSize;

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
void BSTArrayBase_MoveItems(uint32_t* count, void* entries, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

void ActorCause_dtor(ActorCause* procedure)
{
    if (pSaveLoadGame->ExcludeUnregistered() && procedure->iActorCauseID == -1)
        return;

    uint32_t retries = 0;
    while (_InterlockedCompareExchange(&kCauseLock, 1, 0))
    {
        if (retries < 10000)
        {
            ++retries;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    uint32_t found = uint32_t(-1);
    const uint32_t count = kCauseList_iSize;
    uint32_t index = 0;
    if (count)
    {
        ActorCause** entries = kCauseList;
        ActorCause** cursor = entries;
        do
        {
            if (found != uint32_t(-1))
                break;
            if (*cursor == procedure)
                found = index;
            ++cursor;
            ++index;
        } while (index < count);

        if (found != uint32_t(-1))
        {
            const uint32_t available = count - found - 1;
            const uint32_t moveCount = available < 1 ? available : 1;
            BSTArrayBase_MoveItems(&kCauseList_iSize, entries, found, count - moveCount,
                          moveCount, sizeof(*entries));
            --kCauseList_iSize;
        }
    }

    _mm_mfence();
    _InterlockedExchange(&kCauseLock, 0);
}
}   // namespace ns_ActorCause_dtor

// @f4 0x140699ae0  shared/ai/ActorCause.cpp:68
namespace ns_ActorCause_ctor_Actor {
union NiPoint3 {
    uint32_t integer;
    float number;
};

struct ActorCause {
    uint32_t hActor;
    NiPoint3 first;
    NiPoint3 second;
    NiPoint3 third;
    uint32_t iActorCauseID;
    uint32_t iRefCount;
};

struct Actor {
    uint8_t unk00[0xd0];
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

extern uint32_t kCauseLock;
extern BSTArrayHeapAllocator kCauseList;
extern uint32_t kCauseList_iAllocSize;
extern BSTArrayBase kCauseList_iSize;
extern uint32_t iActorCauseIDCounter;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

uint32_t* Actor_GetActorHandle(Actor* source, uint32_t* out);

ActorCause* ActorCause_ctor_Actor(ActorCause* output, Actor* apActor)
{
    uint32_t zero = 0;
    output->hActor = zero;
    uint32_t scratch;

    if (apActor != 0) {
        output->first.integer = apActor->first;
        output->second.integer = apActor->second;
        output->third.integer = apActor->third;
        output->hActor = *Actor_GetActorHandle(apActor, &scratch);
    } else {
        output->first.number = NiPoint3_ZERO;
        output->second.number = NiPoint3_ZERO_y;
        output->third.number = NiPoint3_ZERO_z;
        output->hActor = BSUntypedPointerHandle_21_5_hNull;
    }

    output->iRefCount = zero;

    uint32_t spins = zero;
    while (_InterlockedCompareExchange(&kCauseLock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    uint32_t token = iActorCauseIDCounter;
    output->iActorCauseID = token;
    uint32_t capacity = kCauseList_iAllocSize;
    ++iActorCauseIDCounter;

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&kCauseList);
    uint32_t index = kCauseList_iSize.AddUninitialized(functor, capacity, 8);

    if (index != 0xFFFFFFFF) {
        void** items = static_cast<void**>(kCauseList.data);
        void** slot = &items[index];
        if (slot != 0)
            *slot = output;
    }

    _mm_mfence();
    _InterlockedExchange(&kCauseLock, zero);
    return output;
}
}   // namespace ns_ActorCause_ctor_Actor

// @f4 0x140699c30  shared/ai/ActorCause.cpp:90
namespace ns_ActorCause_IsValid {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;


struct HandleEntry
{
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool IsValid(const BSPointerHandle<T, UntypedHandle>& handle)
    {
        bool valid = false;
        const uint32_t index = handle.Index();
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        if ((entry.handle.value & HandleEntry::kInUse) && entry.handle.SameAge(handle))
            valid = entry.object->HandleIndex() == index;
        return valid;
    }
};

class ActorCause
{
public:
    bool IsValid();
private:
    BSPointerHandle<Actor, UntypedHandle> actorHandle;
};

// src: PC_PDB_2019 0x140699c30
bool ActorCause::IsValid()
{
    return BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(actorHandle);
}
}   // namespace ns_ActorCause_IsValid

// @f4 0x140699c80  shared/ai/ActorCause.cpp:116
namespace ns_ActorCause_Invalidate {
struct ActorCause;

struct ActorCause
{
	unsigned int hActor;
	float kOrigin_x;
	float kOrigin_y;
	float kOrigin_z;
    void Invalidate();
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void ActorCause::Invalidate()
{
	unsigned int v0 = BSUntypedPointerHandle_21_5_hNull;
	hActor = v0;
	kOrigin_x = NiPoint3_ZERO;
	kOrigin_y = NiPoint3_ZERO_y;
	float v1 = NiPoint3_ZERO_z;
	kOrigin_z = v1;
}
}   // namespace ns_ActorCause_Invalidate

// @f4 0x140699cc0  shared/ai/ActorCause.cpp:135
namespace ns_ActorCause_DecRefCount {
extern "C" void ActorCause_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct ActorCause {
    uint8_t unk00[0x14];
    volatile long refCount;
};

extern "C" void ActorCause_DecRefCount(ActorCause* self)
{
    if (_InterlockedDecrement(&self->refCount) == 0 && self != nullptr) {
        ActorCause_dtor(self);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
}
}   // namespace ns_ActorCause_DecRefCount

// @f4 0x140699e20  shared/ai/ActorCause.cpp:97
namespace ns_ActorCause_ClearActor {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, 4 bytes: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}

    uint32_t iBits;
};


class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (only the member this function calls)
class Actor {
public:
    ActorHandle GetActorHandle();
};

// The object a handle entry points to; the upper bits of its reference count hold its handle index.
// Field name is a guess (BSHandleRefObject).
struct HandleRefObject {
    void* vtable;
    uint32_t uiRefCount;
};

// One slot of the handle manager's table (bit 26 = in use, bits 21-25 = age). Field names are guesses.
struct HandleEntry {
    uint32_t uiBits;
    HandleRefObject* pObject;
};

// src: PC_PDB_2019 (class ActorCause, 24 bytes)
class ActorCause {
public:
    static void ClearActor(Actor* apActor);

    ActorHandle hActor;
    NiPoint3 kOrigin;
    int iActorCauseID;
    int iRefCount;
};


// The engine's array template (only what this function uses).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Guess (not the original form, see the give-up note): begin() written so the iterator stays in memory.
    BSTArrayIterator<T> begin() { BSTArrayIterator<T> kIter(0); kIter = BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data)); return kIter; }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes)
struct BSNonReentrantSpinLock {
    void Lock() {
        uint32_t uiSpins = 0;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            if (uiSpins < 10000) {
                ++uiSpins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }

    volatile long lLock;
};

extern BSNonReentrantSpinLock kCauseLock;   // ActorCause kCauseLock
extern BSTArray<ActorCause*, BSTArrayHeapAllocator> kCauseList;     // ActorCause kCauseList
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];            // handle manager entries
extern ActorHandle BSUntypedPointerHandle_21_5_hNull;              // the invalid handle
extern NiPoint3 NiPoint3_ZERO;                 // NiPoint3 zero

// The handle manager's inline check that a handle still names a live object (name is a guess; the bool it
// returns shows as sete/test in the target).
static inline bool IsHandleValid(const ActorHandle& ahHandle)
{
    const uint32_t uiIndex = ahHandle.iBits & 0x1fffff;
    const HandleEntry& kEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    if ((kEntry.uiBits & (1 << 26)) == 0 || ((ahHandle.iBits ^ kEntry.uiBits) & 0x3e00000) != 0)
        return false;
    return (kEntry.pObject->uiRefCount >> 11) == uiIndex;
}

// src: PC_PDB_2019 0x140699e20
void ActorCause::ClearActor(Actor* apActor)
{
    ActorHandle ahActor = apActor->GetActorHandle();
    kCauseLock.Lock();
    for (ActorCause* pCause : kCauseList) {
        if (IsHandleValid(pCause->hActor) && pCause->hActor.iBits == ahActor.iBits) {
            pCause->hActor = BSUntypedPointerHandle_21_5_hNull;
            pCause->kOrigin.x = NiPoint3_ZERO.x;
            pCause->kOrigin.y = NiPoint3_ZERO.y;
            pCause->kOrigin.z = NiPoint3_ZERO.z;
        }
    }
    kCauseLock.Unlock();
}
}   // namespace ns_ActorCause_ClearActor

// @f4 0x140699f60  shared/ai/ActorCause.cpp:160
namespace ns_ActorCause_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};



// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};


// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019
class ActorCause
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    ActorHandle hActor;         // 00
    NiPoint3 kOrigin;           // 04
    int32_t iActorCauseID;      // 10
    int32_t iRefCount;          // 14
};

// src: PC_PDB_2019 0x140699f60
void ActorCause::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(kOrigin);
    apSaveGameBuffer->Write(iActorCauseID);
    HandlePointer<Actor> spactor = LookupHandle(hActor);
    apSaveGameBuffer->SaveFormID(spactor.m_pointer, 0);
    if (spactor.m_pointer)
        spactor.m_pointer->DecRefHandle();
}
}   // namespace ns_ActorCause_SaveGame

// @f4 0x14069a080  shared/ai/ActorCause.cpp:170
namespace ns_ActorCause_LoadGame {
class ActorCause;
class BGSLoadGameBuffer;
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t a, uint32_t b);
extern "C" void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void* self, void* src);

extern "C" void ActorCause_LoadGame(ActorCause* self, BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, reinterpret_cast<uint8_t*>(self) + 4, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, reinterpret_cast<uint8_t*>(self) + 0x10, 4, 4);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, self);
}
}   // namespace ns_ActorCause_LoadGame

// @f4 0x14069a0e0  shared/ai/ActorCause.cpp:180
namespace ns_ActorCause_SaveActorCausesList {
// src: PC_PDB_2019 0x14069a0e0
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpin = 0;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
        {
            if (uiSpin < 10000)
            {
                ++uiSpin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
    long lLock;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    template <class T> void SaveData(T aValue)
    {
        unsigned int uiNewPos = uiPosition + sizeof(T);
        if (uiNewPos > uiBufferSize)
            ExpandBuffer(uiNewPos);
        *(T*)(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }
    void SaveVariableSizedValue(unsigned int auiValue);
protected:
    void ExpandBuffer(unsigned int auiNewSize);
public:
    char* pBuffer;              // +0x08
    unsigned int uiBufferSize;  // +0x10
    unsigned int uiPosition;    // +0x14
};

class ActorCause;
struct CauseList
{
    ActorCause** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

extern unsigned int iActorCauseIDCounter;            // ActorCause::iActorCauseIDCounter
extern BSNonReentrantSpinLock kCauseLock;  // ActorCause::kCauseLock
extern CauseList kCauseList;     // ActorCause::kCauseList

class ActorCause
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    static void SaveActorCausesList(BGSSaveGameBuffer* apSaveGameBuffer);
};

void ActorCause::SaveActorCausesList(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveData(iActorCauseIDCounter);
    kCauseLock.Lock();
    unsigned int uiCount = kCauseList.uiSize;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i)
        kCauseList.pData[i]->SaveGame(apSaveGameBuffer);
    kCauseLock.Unlock();
}
}   // namespace ns_ActorCause_SaveActorCausesList

// @f4 0x14069a1b0  shared/ai/ActorCause.cpp:191
namespace ns_ActorCause_LoadActorCausesList {
class BGSLoadGameBuffer;
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
    uint8_t pad5[0xb];
    unsigned char m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char iActorCauseIDCounter[];
void* BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void*, Object*);
Object* ActorCause_ctor(void*);
int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

class ActorCause
{
public:
    static void LoadActorCausesList(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14069a1b0
void ActorCause::LoadActorCausesList(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, iActorCauseIDCounter, 4, 4);
    int result2 = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (result2 != 0)
    {
        unsigned __int64 cur = (unsigned int)result2;
        do
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* result4 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x18, 0, 0);
            Object* value8;
            if (result4 != 0)
            {
                Object* result5 = ActorCause_ctor(result4);
                value8 = result5;
            }
            else
            {
                value8 = 0;
            }
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &value8->m4, 4 + 8, 4);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &value8->m10, 4, 4);
            BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, value8);
            cur = cur - 1;
        } while ((cur) != 0);
    }
}
}   // namespace ns_ActorCause_LoadActorCausesList

// @f4 0x14069a290  shared/ai/ActorCause.cpp:202
namespace ns_ActorCause_InitLoadActorCausesList {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class MemoryManager;
class BGSLoadGameBuffer;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();

class ActorCause {
public:
  ~ActorCause() throw();
  static void operator delete(void *apMem) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), apMem, false);
  }
  static void InitLoadActorCausesList(BGSLoadGameBuffer *);

  unsigned int hActor;
  float kOrigin[3];
  int iActorCauseID;
  int iRefCount;
};

struct CauseIterator {
  ActorCause **current;
  explicit CauseIterator(unsigned index);
  CauseIterator(const CauseIterator &rhs) : current(rhs.current) {}
  ~CauseIterator() {}
  CauseIterator &operator=(const CauseIterator &rhs) {
    if (this != &rhs)
      current = rhs.current;
    return *this;
  }
  bool operator!=(const CauseIterator &rhs) const { return current != rhs.current; }
};
extern long kCauseLock;
struct CauseArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  ActorCause **data() const { return static_cast<ActorCause **>(allocator.data); }
};
extern CauseArray kCauseList;
inline CauseIterator::CauseIterator(unsigned index) {
  current = !kCauseList.count.size ? 0 : kCauseList.data() + index;
}
enum VisitAction { StopVisit, ContinueVisit };
struct RemoveUnused {
  VisitAction operator()(ActorCause *&apCause, bool &remove) const {
    ActorCause *pCause = apCause;
    if (pCause->iRefCount <= 0) {
      pCause->iActorCauseID = -1;
      delete pCause;
      remove = true;
    } else {
      remove = false;
    }
    return ContinueVisit;
  }
};

// src: PC_PDB_2019 0x14069a290
void ActorCause::InitLoadActorCausesList(BGSLoadGameBuffer *) {
  unsigned spins = 0;
  while (_InterlockedCompareExchange(&kCauseLock, 1, 0)) {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
  _mm_mfence();
  RemoveUnused visit;
  VisitAction action = ContinueVisit;
  CauseIterator it(0);
  while (it != CauseIterator(kCauseList.count.size) && action == ContinueVisit) {
    bool remove;
    action = visit(*it.current, remove);
    if (remove) {
      unsigned index = static_cast<unsigned>(it.current - kCauseList.data());
      unsigned remaining = kCauseList.count.size - index - 1;
      unsigned moved = remaining < 1 ? remaining : 1;
      kCauseList.count.MoveItems(kCauseList.data(), index, kCauseList.count.size - moved, moved,
                                    sizeof(ActorCause *));
      --kCauseList.count.size;
      it = CauseIterator(index);
    } else {
      ++it.current;
    }
  }
  _mm_mfence();
  _InterlockedExchange(&kCauseLock, 0);
}
}   // namespace ns_ActorCause_InitLoadActorCausesList

// @f4 0x14069a420  shared/ai/ActorCause.cpp:225
extern "C" {
    void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
}

extern "C" {
    extern BSTArrayHeapAllocator kCauseList;
    extern uint32_t kCauseList_iSize;
}

void ActorCause_RevertActorCausesList()
{
    if (kCauseList.data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(&kCauseList);
        kCauseList_iSize = 0;
    }
}

// @f4 0x14069a450  shared/ai/ActorCause.cpp:204
namespace ns_ActorCause_lambda_f3fb1d81_operator_call {
struct Arg1;
struct Arg2;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

struct Arg2
{
	unsigned char u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void ActorCause_dtor(Arg1*);
void MemoryManager_UpdateInitState(void*, void*);

unsigned int ActorCause_lambda_f3fb1d81_operator_call(void*, Arg1* apCause, Arg2* arbShouldDelete)
{
	if ((int)apCause->u14 <= 0)
	{
	apCause->u10 = 0xffffffff;
	ActorCause_dtor(apCause);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(apCause, false);
	arbShouldDelete->u0 = 1;
	return BSContainer::Continue;
	}
	arbShouldDelete->u0 = 0;
	return BSContainer::Continue;
}
}   // namespace ns_ActorCause_lambda_f3fb1d81_operator_call

// @f4 0x14069a510  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActorCause_lambda_24b066c4_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x14069a590  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorCause_lambda_d476b42e_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActorCause_lambda_d476b42e_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ActorCause_lambda_d476b42e_operator_call

// @f4 0x14069a620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorCause_lambda_3136a55a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ActorCause_lambda_3136a55a_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActorCause_lambda_3136a55a_operator_call

// @f4 0x14069a640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorCause_lambda_3136a55a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool ActorCause_lambda_3136a55a_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActorCause_lambda_3136a55a_helper_func_cdecl

// @f4 0x14069a690  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorCause_lambda_e748ae03_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool ActorCause_lambda_e748ae03_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_ActorCause_lambda_e748ae03_operator_call

// @f4 0x14069a6e0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorCause_lambda_e748ae03_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14069a740  bscore/BSTArray.h:648
namespace ns_BSTArray_ConditionalRemove_ActorCause {
extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void ActorCause_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

struct ActorCause {
    uint8_t pad00[0x10];
    int32_t iField10;
    int32_t iRefCount;
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    ActorCause** Data() const { return static_cast<ActorCause**>(data); }

    ActorCause** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(ActorCause*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    ActorCause** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(ActorCause*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter {
    ActorCause** ptr;
    EndIter(const Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter() {}
};

// Iterates actor causes and destroys and removes unreferenced entries.
// src: PC_PDB_2019 0x14069a740
void Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    (void)aFunctor;
    ActorCause** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        ActorCause* p = *it;
        if (p->iRefCount <= 0) {
            p->iField10 = -1;
            ActorCause_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_ActorCause

// @f4 0x14069a8f0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ActorCause(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x14069a940  bscore/bstarrayalg.h:220
namespace ns_Find_ActorCause_BSTArrayHeapAllocator_ActorCause {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_ActorCause_BSTArrayHeapAllocator_ActorCause(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ActorCause_BSTArrayHeapAllocator_ActorCause

// @f4 0x14069a990  bscore/BSTArray.inl:43
namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ActorCause_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_ctor

// @f4 0x14069a9f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_dtor {
struct ActorCause;  // ActorCause
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ActorCause*, BSTArrayHeapAllocator>
struct ActorCausePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ActorCause_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ActorCausePtrArray::BSTArray_ActorCause_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_dtor

// @f4 0x14069aac0
namespace ns_ActorCause_scalar_deleting_dtor {
extern unsigned int MemoryManager_Instance_uiinitFence;      // pool state word
extern unsigned char MemoryManager_Instance_cbuffer[];   // pool lock storage

void ActorCause_dtor(void* self);
void MemoryManager_UpdateInitState(void* lock, void* state);
void MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);

// Notifies the object, then optionally registers it with the guarded pool;
// hands back the same pointer.
void* ActorCause_scalar_deleting_dtor(void* self, unsigned int flags)
{
    ActorCause_dtor(self);

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_ActorCause_scalar_deleting_dtor

// @f4 0x14069ab20  bscore/BSTArray.inl:584
namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_ActorCause_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_Add

// @f4 0x14069ab80  bscore/BSTArray.inl:731
namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_AddUninitialized {
struct ActorCause;  // ActorCause

// BSTArray<ActorCause*, BSTArrayHeapAllocator>
struct ActorCausePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActorCausePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ActorCause*));
}
}   // namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14069ac00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_Clear {
struct ActorCause;  // ActorCause

// BSTArray<ActorCause*, BSTArrayHeapAllocator>
struct ActorCausePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ActorCausePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_Clear

// @f4 0x14069ac30  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_ActorCause_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_DestructItems

// @f4 0x14069ac40  bscore/BSTArray.inl:865
int64_t BSTArray_ActorCause_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x14069ac50  shared/ai/ActorCause.h:55
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[20];
    int value;
};

// Reads the value through argument 1.
int ActorCause_GetRefCount(Owner* p) { return p->value; }

// @f4 0x14069ac60  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_MoveItems {
struct ActorCause;  // ActorCause

// BSTArray<ActorCause*, BSTArrayHeapAllocator>
struct ActorCausePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ActorCausePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(ActorCause*));
}
}   // namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_MoveItems

// @f4 0x14069ac90  bscore/BSTArray.inl:1040
void BSTArray_ActorCause_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x14069acf0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_ActorCause_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_ActorCause_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_RemoveAt

// @f4 0x14069ad90  bscore/BSTArray.inl:1121
namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_ActorCause_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_ActorCause_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_ActorCause_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x14069ae20  bscore/BSTArray.inl:1146
void BSTArray_ActorCause_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x142a553f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorCause {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorCause();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorCause() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorCause);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorCause

// @f4 0x142a55420  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorCause(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a55430  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorCause;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorCause(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorCause);
}

// @f4 0x142a55440  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorCause {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorCause;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorCause(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorCause);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorCause

// @f4 0x142a55450  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorCause {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorCause;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorCause(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorCause);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorCause

// @f4 0x142a55460  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ActorCause {
extern float DEG_1_ActorCause;
extern float real_41700000;
extern float DEG_15_ActorCause;

void init_DEG_15_ActorCause()
{
	DEG_15_ActorCause = real_41700000 * DEG_1_ActorCause;
}
}   // namespace ns_init_DEG_15_ActorCause

// @f4 0x142a55480  bscore/bscoremath.h:44
extern float DEG_TO_RAD_ActorCause;
extern float DEG_1_ActorCause;

void init_DEG_1_ActorCause()
{
    DEG_1_ActorCause = DEG_TO_RAD_ActorCause;
}

// @f4 0x142a554a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ActorCause[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorCause()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorCause, 0);
}

// @f4 0x142a554b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorCause {
extern float fHk2BSScaleSC_ActorCause;
extern float fBS2HkScaleSC_ActorCause;

float init_bhkConvert_fBS2HkScaleSC_ActorCause()
{
    fBS2HkScaleSC_ActorCause = 1.0f / fHk2BSScaleSC_ActorCause;
    return 1.0f / fHk2BSScaleSC_ActorCause;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorCause

// @f4 0x142a554d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorCause {
extern float DEG_15_ActorCause;
extern float fMaxAngleToConsiderForwardC_ActorCause;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorCause()
{
    fMaxAngleToConsiderForwardC_ActorCause = DEG_15_ActorCause;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorCause

// @f4 0x142a554f0  bspathfinding/MovementDefines.h:205
extern float DEG_1_ActorCause;
extern float fSmallAngleS_ActorCause;

void init_Movement_Constants_fSmallAngleS_ActorCause()
{
    fSmallAngleS_ActorCause = DEG_1_ActorCause;
}

// @f4 0x142a55510  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorCause {
extern float DEG_1_ActorCause;
extern float fSmallAngleSpeedS_ActorCause;

void init_Movement_Constants_fSmallAngleSpeedS_ActorCause()
{
    fSmallAngleSpeedS_ActorCause = DEG_1_ActorCause;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorCause

// @f4 0x142a55530  shared/ai/ActorCause.cpp:32
namespace ns_init_kCauseList {
extern unsigned char kCauseList[];
extern unsigned char kCauseList_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_kCauseList();

void init_kCauseList()
{
    BSTArrayHeapAllocator_ctor(kCauseList);
    BSTArrayBase_ctor(kCauseList_iSize);
    atexit_atonexit(atexit_kCauseList);
}
}   // namespace ns_init_kCauseList

// @f4 0x142a55560  shared/ai/ActorCause.cpp:31
namespace ns_init_kCauseLock {
extern uint8_t atexit_kCauseLock;
void* atexit_atonexit(void*);

void* init_kCauseLock(void) {
    return atexit_atonexit(&atexit_kCauseLock);
}
}   // namespace ns_init_kCauseLock

// @f4 0x142a55570  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_ActorCause;
extern float vBS2HkScaleSC_ActorCause;
extern float vBS2HkScaleSC_m128_f32_1_ActorCause;
extern float vBS2HkScaleSC_m128_f32_2_ActorCause;

void init_bhkConvert_vBS2HkScaleSC_ActorCause()
{
	vBS2HkScaleSC_ActorCause = fBS2HkScaleSC_ActorCause;
	vBS2HkScaleSC_m128_f32_1_ActorCause = fBS2HkScaleSC_ActorCause;
	vBS2HkScaleSC_m128_f32_2_ActorCause = fBS2HkScaleSC_ActorCause;
}

// @f4 0x142a555a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorCause {
extern float fHk2BSScaleSC_ActorCause;
extern float vHk2BSScaleSC_ActorCause;
extern float vHk2BSScaleSC_m128_f32_1_ActorCause;
extern float vHk2BSScaleSC_m128_f32_2_ActorCause;

void init_bhkConvert_vHk2BSScaleSC_ActorCause()
{
	vHk2BSScaleSC_ActorCause = fHk2BSScaleSC_ActorCause;
	vHk2BSScaleSC_m128_f32_1_ActorCause = fHk2BSScaleSC_ActorCause;
	vHk2BSScaleSC_m128_f32_2_ActorCause = fHk2BSScaleSC_ActorCause;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorCause

// @f4 0x142bb7ee0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bb7f40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorCause {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorCause()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorCause

// @f4 0x142bb7f50
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorCause()
{
}

// @f4 0x142bb7f60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorCause {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorCause()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorCause

// @f4 0x142bb7f70
namespace ns_atexit_kCauseList {
// A global BSTArray: the shared heap block followed by the element count.
struct GlobalArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

extern GlobalArray kCauseList;

void BSTArray_ActorCause_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit-time destructor of the global array: destroys the elements, frees the block, then runs the base destructors.
void atexit_kCauseList()
{
    if (kCauseList.data)
    {
        BSTArray_ActorCause_BSTArrayHeapAllocator_DestructItems(&kCauseList, 0, kCauseList.size);
        kCauseList.Deallocate();
        kCauseList.size = 0;
    }
    BSTArrayBase_dtor(&kCauseList);
    BSTArrayHeapAllocator_dtor(&kCauseList);
}
}   // namespace ns_atexit_kCauseList

// @f4 0x142bb7fd0
namespace ns_atexit_kCauseLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_kCauseLock()
{
}
}   // namespace ns_atexit_kCauseLock
