// src/f4staging/f4blk_140700000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x140700000
namespace f4m_140700000 {
// FUN_140700000: BGSProcedureSitSleepExecState destructor body. Stops the sit/sleep state,
// releases the furniture reference and unwinds to IProcedureTreeExecState.

class RefCountedObject
{
public:
    virtual ~RefCountedObject() throw();

    volatile long refCount;
};

struct ObjectRef
{
    ~ObjectRef() throw()
    {
        RefCountedObject* counted = object;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
            delete counted;
        }
    }

    RefCountedObject* object;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() throw() {}
};

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    virtual ~BGSProcedureSitSleepExecState() throw()
    {
        FUN_140700050();
    }

    void FUN_140700050() throw();
    void FUN_140700000();

    unsigned char pad08[0x10];
    ObjectRef furniture;
};

void BGSProcedureSitSleepExecState::FUN_140700000()
{
    this->BGSProcedureSitSleepExecState::~BGSProcedureSitSleepExecState();
}
}   // namespace f4m_140700000

// @f4 0x140700050
namespace f4m_140700050 {
// Object with a virtual table; slot 0x28 yields the lookup key.
struct KeyOwner;
struct KeyOwnerVtbl {
    char pad00[0x28];
    void* (*getKey)(KeyOwner* self);   // +0x28
};
struct KeyOwner {
    KeyOwnerVtbl* vtbl;   // +0x00
};

// Entry returned by the lookup; slot 0x10 finishes it with the owner.
struct Entry;
struct EntryVtbl {
    char pad00[0x10];
    void (*finish)(Entry* self, KeyOwner* owner);   // +0x10
};
struct Entry {
    EntryVtbl* vtbl;   // +0x00
};

// The manager whose current object is being dropped.  src: reasoned name
struct Manager {
    char     pad00[0x08];
    void*    field08;    // +0x08
    KeyOwner* current;   // +0x10
    char     pad18[0x08];
    uint8_t  field20;    // +0x20
};

void* FUN_1406bf130();
Entry* FUN_1406beae0(void* map, void* key);

// Clears the manager's current object and unregisters it from the global
// table.  src: reasoned name
void FUN_140700050(Manager* self)
{
    KeyOwner* owner = self->current;
    self->field08 = NULL;
    self->field20 = 1;

    if (owner) {
        void* key = owner->vtbl->getKey(owner);
        Entry* entry = FUN_1406beae0(FUN_1406bf130(), key);
        if (entry)
            entry->vtbl->finish(entry, owner);
    }

    self->current = NULL;
}
}   // namespace f4m_140700050

// @f4 0x1407000e0
namespace f4m_1407000e0 {
extern "C" int FUN_140db8920(void* self);
extern "C" void FUN_1407007c0(void* self, void* arg);
extern "C" void FUN_1407003d0(void* self, void* arg);

extern "C" void FUN_1407000e0(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300) == nullptr) {
        return;
    }
    int result = FUN_140db8920(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        FUN_1407007c0(self, arg);
        return;
    }
    FUN_1407003d0(self, arg);
}
}   // namespace f4m_1407000e0

// @f4 0x140700150
namespace f4m_140700150 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void FUN_140f3fe10(BGSSaveGameBuffer* buffer);                // constructor
    void FUN_140f3fe30();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
};

// src: RTTI (IAITarget)
class IAITarget : public IAITargetBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t GetUIDForData(const IPackageData* data) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (BSTEventSink<AttachReference::Event>)
class AttachReferenceEventSink
{
public:
    virtual ~AttachReferenceEventSink();
};

// src: PC_PDB_2019 (BSTEventSink<TESFurnitureEvent>)
class TESFurnitureEventSink
{
public:
    virtual ~TESFurnitureEventSink();
};

// src: PC_PDB_2019 (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState, public AttachReferenceEventSink, public TESFurnitureEventSink
{
public:
    // src: PC_PDB_2019 (BGSProcedureActivateExecState::ActivationCompletionInfo)
    struct ActivationCompletionInfo
    {
        void SaveGame(BGSSaveFormBuffer* buffer);
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    uint8_t DeferredPathHelper[0x30 - 0x18];                // 18
    IAITarget* pActivateItem;                               // 30
    TESBoundObject* pActivateObject;                        // 38
    const IAIWorldLocation* pLocation;                      // 40
    BSTSmartPointer<BSPathingRequest> spRequest;            // 48
    ActivationCompletionInfo* pCompletionInfo;              // 50
    int32_t iNumToActivate;                                 // 58
    float fActivateAnimTimer;                               // 5c
    bool bActivateAnim;                                     // 60
    bool bLocationIsExactForFurniture;                      // 61
    bool bCheckedIfCanMaintainSpeedAtGoal;                  // 62
    bool bWalkingEnterFailed;                               // 63
    bool bFailedPathingToFurniture;                         // 64
};

// src: PC_PDB_2019 (BGSProcedureSitSleepExecState)
class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    IAITarget* pFurniture;                                  // 08
    BGSProcedureActivateExecState* pActivateExecState;      // 10
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 18
    bool bSleep;                                            // 20
    bool bIgnoreReservations;                               // 21
};

// src: PC_PDB_2019 0x140700150
void BGSProcedureSitSleepExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    uint8_t uifurnDataUID = 0xff;
    if (apCustomData) {
        const BGSPackageDataList& list = apCustomData->PackageData;
        uifurnDataUID = list.GetUIDForData(pFurniture);
    }
    apSaveGameBuffer->Write(uifurnDataUID);
    apSaveGameBuffer->Write(bSleep);
    apSaveGameBuffer->Write(bIgnoreReservations);
    bool bactivateExecState = pActivateExecState != 0;
    apSaveGameBuffer->Write(bactivateExecState);
    if (bactivateExecState)
        pActivateExecState->SaveGame(apSaveGameBuffer, apCustomData);
}
}   // namespace f4m_140700150

// @f4 0x140700260
namespace f4m_140700260 {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class TESObjectREFR;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
};

// src: RTTI (IAITarget)
class IAITarget : public IAITargetBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float m_time;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

extern const BSFixedString DAT_145a030b8;      // type name of the activate exec state

// src: RTTI (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSProcedureSitSleepExecState)
class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    IAITarget* pFurniture;                                  // 08
    BGSProcedureActivateExecState* pActivateExecState;      // 10
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 18
    bool bSleep;                                            // 20
    bool bIgnoreReservations;                               // 21
};

// src: PC_PDB_2019 0x140700260
void BGSProcedureSitSleepExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    uint8_t uifurnDataUID = 0xff;
    apLoadGameBuffer->LoadDataEndian(&uifurnDataUID, sizeof(uifurnDataUID), sizeof(uifurnDataUID));
    pFurniture = 0;
    if (apCustomData)
        pFurniture = static_cast<IAITarget*>(apCustomData->PackageData.GetByUID(uifurnDataUID));
    apLoadGameBuffer->LoadDataEndian(&bSleep, sizeof(bSleep), sizeof(bSleep));
    if (apLoadGameBuffer->GetVersion() >= 0x29)
        apLoadGameBuffer->LoadDataEndian(&bIgnoreReservations, sizeof(bIgnoreReservations), sizeof(bIgnoreReservations));
    bool buseActivateExecState;
    apLoadGameBuffer->LoadDataEndian(&buseActivateExecState, sizeof(buseActivateExecState), sizeof(buseActivateExecState));
    if (buseActivateExecState) {
        IProcedureTreeExecState* state = 0;
        IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ProcedureTreeExecStateFactory>::QInstance().GetCreator(DAT_145a030b8);
        if (creator)
            state = creator->Create();
        pActivateExecState = static_cast<BGSProcedureActivateExecState*>(state);
        pActivateExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }
}
}   // namespace f4m_140700260

// @f4 0x1407003c0
namespace f4m_1407003c0 {
// src: RTTI
__int64 FUN_1406fff20(void*, void*);

// src: RTTI
class BGSProcedureSitSleepExecState
{
public:
    void* unk08;

    virtual __int64 FUN_1407003c0();
};

__int64 BGSProcedureSitSleepExecState::FUN_1407003c0()
{
    return FUN_1406fff20(this, unk08);
}
}   // namespace f4m_1407003c0
