// Functions of game/ai/ActorValueStorage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "Modifiers.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"

// @f4 0x140e257e0  game/ai/ActorValueStorage.cpp:31
void** Modifiers_ctor_ActorValueStorage(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}

// @f4 0x140e25800  game/ai/ActorValueStorage.cpp:38
uint32_t *Modifiers_ctor_ActorValueStorage_2(uint32_t *destination, const uint32_t *source) {
  destination[0] = source[0];
  destination[1] = source[1];
  destination[2] = source[2];
  return destination;
}

// @f4 0x140e25820  game/ai/ActorValueStorage.cpp:47
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" TargetStruct* Modifiers_operator_assign(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;

    return dest;
}

// @f4 0x140e25880  game/ai/ActorValueStorage.cpp:67
// src: reasoned - sums the first three scalar float components in order.
float SumThreeFloatComponents(const float* values)
{
    __m128 sum = _mm_load_ss(values);
    sum = _mm_add_ss(sum, _mm_load_ss(values + 1));
    sum = _mm_add_ss(sum, _mm_load_ss(values + 2));
    return _mm_cvtss_f32(sum);
}

// @f4 0x140e258d0  game/ai/ActorValueStorage.cpp:91
// addr: 0x140e258d0
// src: public symbol name, PC_PDB_2019 0x140e258d0 Modifiers::SaveGame

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewPosition = iBufferPosition + auiSize;
        if (uiNewPosition > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        switch (auiSize)
        {
        case 1:
            Put(*static_cast<const unsigned char*>(apData), auiSize);
            break;
        case 2:
            Put(*static_cast<const unsigned short*>(apData), auiSize);
            break;
        case 4:
            Put(*static_cast<const unsigned int*>(apData), auiSize);
            break;
        default:
            BGSSaveGameBuffer_SaveVariableSizedValue_part(apData, auiSize, auiType, auiMeta);
            break;
        }
    }

    void SaveData(const float* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4)
            Put(*apData, auiSize);
        else
            BGSSaveGameBuffer_SaveVariableSizedValue_part(apData, auiSize, auiType, auiMeta);
    }

    void BGSSaveGameBuffer_SaveVariableSizedValue_part(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);   // SaveDataEndian

protected:
    void BGSSaveGameBuffer_ExpandBuffer(unsigned int auiNewSize);   // ExpandBuffer

    char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class LocalModifiers
{
public:
    void Modifiers_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    float fModifiers[3];
};

// Writes the modifier count followed by each modifier value.
void LocalModifiers::Modifiers_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    unsigned int icount = 3;
    apSaveGameBuffer->SaveData(&icount, sizeof(icount), 1, 0);
    for (unsigned int i = 0; i < 3; ++i)
        apSaveGameBuffer->SaveData(&fModifiers[i], sizeof(float), 1, 0);
}

// @f4 0x140e25980  game/ai/ActorValueStorage.cpp:101
namespace ns_Modifiers_LoadGame {


// The three actor value modifiers.  src: PC_PDB_2019 Modifiers
class Modifiers {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    float fModifiers[3];
};

// Reads the saved modifiers; any the save does not hold are cleared.  src: PC_PDB_2019 0x140e25980
void Modifiers::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t icount = 0;
    apLoadGameBuffer->LoadDataEndian(&icount, sizeof(icount), sizeof(icount));
    for (uint32_t i = 0; i < 3; ++i) {
        if (i < icount) {
            apLoadGameBuffer->LoadDataEndian(&fModifiers[i], sizeof(fModifiers[i]), sizeof(fModifiers[i]));
        } else {
            fModifiers[i] = 0.0f;
        }
    }
}
}   // namespace ns_Modifiers_LoadGame

// @f4 0x140e25a10  game/ai/ActorValueStorage.cpp:116
struct Self {
    void* f00;
    int f08;
};

// src: reasoned — clears a pointer and an int field
void Modifiers_Revert(Self* self)
{
    self->f00 = 0;
    self->f08 = 0;
}

// @f4 0x140e25a20  game/ai/ActorValueStorage.cpp:149
namespace ns_ActorValueStorage_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};


template <class Value>
struct ActorValueEntry {
    uint32_t formID;
    Value value;
};

class ActorValueStorage {
public:
    ActorValueStorage();

private:
    BSTArray<ActorValueEntry<float> > baseValues;
    BSTArray<ActorValueEntry<Modifiers> > modifiers;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x140e25a20
ActorValueStorage::ActorValueStorage() : lock(BSReadWriteLock()) {}
}   // namespace ns_ActorValueStorage_ctor

// @f4 0x140e25a70  game/ai/ActorValueStorage.cpp:154
extern void ActorValueStorage_ClearData(void);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void ActorValueStorage_dtor(int64_t *self)
{
  ActorValueStorage_ClearData();
  if (self[3] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 3));
    *(uint32_t *)(self + 5) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 5));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 3));
  if (*self != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}

// @f4 0x140e25af0  game/ai/ActorValueStorage.cpp:143
namespace ns_ActorValueStorage_IsEmpty {
struct ActorValueStorage
{
    uint8_t unk00[0x10];
    uint32_t BaseValuesA_iSize;
    uint8_t unk14[0x14];
    uint32_t ModifiersA_iSize;
};

extern "C" bool ActorValueStorage_IsEmpty(const ActorValueStorage* self)
{
    if (self->BaseValuesA_iSize == 0)
    {
        if (self->ModifiersA_iSize == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_ActorValueStorage_IsEmpty

// @f4 0x140e25b10  game/ai/ActorValueStorage.cpp:161
namespace ns_ActorValueStorage_GetBaseActorValue {
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock& l) : p(&l) { p->LockForRead(); }
    ~BSAutoReadLock() { if (p) p->UnlockRead(); }
    BSReadWriteLock* p;
};
struct AVTuple { uint32_t key; float value; };
struct AVIter { AVTuple* p; AVIter(AVTuple* q) : p(q) {} bool operator!=(const AVIter& o) const { return p != o.p; } AVIter& operator++() { ++p; return *this; } AVTuple& operator*() const { return *p; } };
struct AVArr : BSTArrayHeapAllocator, BSTArrayBase {
    AVIter begin() const { return AVIter(!size ? 0 : (AVTuple*)data); }
    AVIter end() const { return AVIter(!size ? 0 : (AVTuple*)data + size); }
};
struct ModArr : BSTArrayHeapAllocator, BSTArrayBase {};
class ActorValueInfo {
public:
    char pad[0x14];
    uint32_t formID;
    char pad2[0x184 - 0x18];
    float fDefaultValue;
};
class ActorValueStorage {
public:
    AVArr BaseValuesA;
    ModArr ModifiersA;
    mutable BSReadWriteLock AVLock;
    float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};
// src: PC_PDB_2019 0x140e25b10
float ActorValueStorage::GetBaseActorValue(const ActorValueInfo& arInfo) const
{
    BSAutoReadLock lock(AVLock);
    float result = arInfo.fDefaultValue;
    for (auto& t : BaseValuesA) {
        if (t.key == arInfo.formID) { result = t.value; break; }
    }
    return result;
}
}   // namespace ns_ActorValueStorage_GetBaseActorValue

// @f4 0x140e25ba0  game/ai/ActorValueStorage.cpp:330
namespace ns_ActorValueStorage_GetBaseValueAt {
// addr: 0x140e25ba0
// src: public symbol PC_PDB_2019 0x140e25ba0
// ActorValueStorage::GetBaseValueAt(arInfo, arResult)

class BSReadWriteLock;

// BSReadWriteLock::LockForRead, UnlockRead
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self);

class BSReadWriteLock
{
public:
    void LockForRead() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() { BSReadWriteLock_UnlockRead(this); }
};

struct BSAutoReadLock
{
    BSReadWriteLock* pLock;
    BSAutoReadLock(BSReadWriteLock& l) : pLock(&l) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
};

struct ActorValueInfo
{
    char pad[0x14];
    unsigned int formID;
};

struct BaseValue
{
    unsigned int key;
    float value;
};

struct BaseValueIter
{
    BaseValue* p;

    BaseValueIter() : p(0) {}
    bool operator!=(BaseValueIter o) const { return p != o.p; }
    BaseValueIter& operator++() { ++p; return *this; }
    BaseValue* operator->() const { return p; }
};

struct BaseValueArray
{
    BaseValue* data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;

    BaseValueIter begin()
    {
        BaseValueIter r;
        if (size) r.p = data;
        return r;
    }
    BaseValueIter end()
    {
        BaseValueIter r;
        if (size) r.p = data + size;
        return r;
    }
};

struct ActorValueStorage
{
    BaseValueArray baseValues;
    char pad[0x30 - 0x18];
    BSReadWriteLock AVLock;

    bool ActorValueStorage_GetBaseValueAt(const ActorValueInfo& arInfo, float& arResult);
};

bool ActorValueStorage::ActorValueStorage_GetBaseValueAt(const ActorValueInfo& arInfo, float& arResult)
{
    BSAutoReadLock guard(AVLock);
    bool found = false;
    BaseValueIter it = baseValues.begin();
    BaseValueIter end = baseValues.end();
    for (; it != end; ++it)
    {
        if (it->key == arInfo.formID)
        {
            arResult = it->value;
            found = true;
            break;
        }
    }
    return found;
}
}   // namespace ns_ActorValueStorage_GetBaseValueAt

// @f4 0x140e25ec0  game/ai/ActorValueStorage.cpp:179
namespace ns_ActorValueStorage_GetModifiers {

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

struct ReadLockGuard {
    BSReadWriteLock* lock;
    ReadLockGuard(BSReadWriteLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};


struct ModifierEntry {
    uint32_t avCode;
    Modifiers modifiers;
};

struct ModifierArray {
    ModifierEntry* entries;
    uint32_t capacity;
    uint32_t pad24;
    uint32_t count;
    uint8_t pad2C[4];

    inline ModifierEntry* Begin() const { return !count ? 0 : entries; }
    inline ModifierEntry* End() const { return !count ? 0 : entries + count; }
};

struct ActorValueInfo {
    uint8_t pad00[0x14];
    uint32_t avCode;
};

class ActorValueStorage {
public:
    uint8_t pad00[0x18];
    ModifierArray ModifiersA;
    BSReadWriteLock AVLock;

    Modifiers const* GetModifiers(ActorValueInfo const& arInfo) const;
};

// src: PC_PDB_2019 0x140e25ec0
Modifiers const* ActorValueStorage::GetModifiers(ActorValueInfo const& arInfo) const
{
    ReadLockGuard guard(const_cast<BSReadWriteLock*>(&AVLock));
    ModifierEntry* it = ModifiersA.Begin();
    ModifierEntry* end = ModifiersA.End();
    for (; it != end; ++it) {
        if (it->avCode == arInfo.avCode)
            return &it->modifiers;
    }
    return 0;
}
}   // namespace ns_ActorValueStorage_GetModifiers

// @f4 0x140e260a0  game/ai/ActorValueStorage.cpp:225
namespace ns_ActorValueStorage_DeleteModifiers {

__declspec(nothrow) void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

// src: reasoned name (a scoped write lock)
class WriteLockGuard {
public:
    __declspec(nothrow) explicit WriteLockGuard(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    __declspec(nothrow) ~WriteLockGuard()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }

private:
    BSReadWriteLock* lock;
};

// src: reasoned name (the thread's active allocation context)
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (restores the thread's allocation context)
class ScopedMemoryContext {
public:
    __declspec(nothrow) explicit ScopedMemoryContext(uint32_t context)
        : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    __declspec(nothrow) ~ScopedMemoryContext()
    {
        etMemContextS = previousContext;
    }

private:
    uint32_t previousContext;
};

// src: modding community (form ID layout)
class TESFileArray;
struct TESForm {
    void* unk00;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
};

// src: reasoned name (a record keyed by form ID)
struct FormEntry {
    uint32_t formID;
    uint32_t unk04;
    void* unk08;
};

// src: reasoned name (the heap array of form records)
class FormEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class Iterator {
    public:
        __declspec(nothrow) Iterator(FormEntry* entry) : entry(entry) {}
        __declspec(nothrow) ~Iterator() {}

        __declspec(nothrow) bool operator!=(Iterator other) const
        {
            return entry != other.entry;
        }

        __declspec(nothrow) FormEntry* operator->() const { return entry; }
        __declspec(nothrow) void operator++() { ++entry; }

        FormEntry* entry;
    };

    __declspec(nothrow) FormEntry* begin(uint32_t& count)
    {
        count = size;
        if (!count) {
            return 0;
        }
        return static_cast<FormEntry*>(data);
    }

    __declspec(nothrow) FormEntry* end(uint32_t count)
    {
        if (!count) {
            return 0;
        }
        return static_cast<FormEntry*>(data) + count;
    }

    __declspec(nothrow) bool hasNext(const Iterator* position, uint32_t count)
    {
        return position && *position != Iterator(end(count));
    }

    __declspec(nothrow) FormEntry* erase(FormEntry* position, uint32_t& remaining)
    {
        FormEntry* entries = static_cast<FormEntry*>(data);
        const uint32_t index = static_cast<uint32_t>(position - entries);
        if (remaining == 1) {
            if (entries) {
                static_cast<BSTArrayBase&>(*this).size = 0;
                remaining = size;
                return 0;
            }
        } else {
            MoveItems(entries, index, index + 1, remaining - index - 1, sizeof(FormEntry));
            --size;
        }
        remaining = size;
        if (!remaining) {
            return 0;
        }
        return static_cast<FormEntry*>(data) + index;
    }
};

// src: reasoned name (the write lock protects the record arrays)
class ActorValueStorage {
public:
    void ActorValueStorage_DeleteModifiers(const TESForm* form);

private:
    FormEntryArray BaseValuesA;
    FormEntryArray entries;
    BSReadWriteLock lock;
};

// src: reasoned behavior (erase every entry with the form's ID)
void ActorValueStorage::ActorValueStorage_DeleteModifiers(const TESForm* arInfo)
{
    WriteLockGuard guard(&lock);
    ScopedMemoryContext memoryGuard(101);
    uint32_t remaining;
    for (FormEntryArray::Iterator entry(entries.begin(remaining)); entries.hasNext(&entry, remaining);) {
        if (entry->formID == arInfo->formID) {
            entry.entry = entries.erase(entry.entry, remaining);
        } else {
            ++entry;
        }
    }
}
}   // namespace ns_ActorValueStorage_DeleteModifiers

// @f4 0x140e263a0  game/ai/ActorValueStorage.cpp:312
namespace ns_ActorValueStorage_LoadGame {
class BGSLoadFormBuffer;
// The per-thread heap lock flag (TLS offset 0x9c0).  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void LoadActorValueData_float(void* context, void* object);
extern "C" void LoadActorValueData_Modifiers(void* context, void* array);


// The object the write session touches.  src: reasoned name
struct ActorValueStorage
{
    uint8_t m_auGap00[0x18];
    uint64_t ModifiersA_pBuffer;       // 0x18
    uint8_t m_auGap20[0x10];
    BSReadWriteLock m_kLock;   // 0x30
    void LoadGame(BGSLoadFormBuffer* context);
};

// Saves and restores the thread heap flag.  src: reasoned name
struct ThreadFlagGuard
{
    int32_t m_uSaved;

    explicit ThreadFlagGuard(int32_t value) throw() : m_uSaved(etMemContextS)
    {
        etMemContextS = value;
    }
    ~ThreadFlagGuard() throw() { etMemContextS = m_uSaved; }
};

// Holds the write lock for the scope.  src: reasoned name
struct WriteLockGuard
{
    BSReadWriteLock* m_pLock;

    explicit WriteLockGuard(BSReadWriteLock* lock) throw() : m_pLock(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }
    ~WriteLockGuard() throw()
    {
        if (m_pLock)
            m_pLock->UnlockWrite();
    }
};

// src: reasoned name — rebuilds a cache under the write lock.
void ActorValueStorage::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    ThreadFlagGuard flag(0x65);
    WriteLockGuard lock(&m_kLock);

    LoadActorValueData_float(apLoadGameBuffer, this);
    LoadActorValueData_Modifiers(apLoadGameBuffer, &ModifiersA_pBuffer);
}
}   // namespace ns_ActorValueStorage_LoadGame

// @f4 0x140e26440  game/ai/ActorValueStorage.cpp:321
namespace ns_ActorValueStorage_Revert {
void ActorValueStorage_ClearData();

void ActorValueStorage_Revert(void)
{
    ActorValueStorage_ClearData();
    return;
}
}   // namespace ns_ActorValueStorage_Revert

// @f4 0x140e26450  game/ai/ActorValueStorage.cpp:387
namespace ns_ActorValueStorage_CopyFrom {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);   // acquire write lock
void ActorValueStorage_ClearData(void* target);            // release the target's arrays
void BSTArray_CopyTo_uint_float(const void* source, void* target);
void BSTArray_CopyTo_Modifiers(const void* sourceArray, void* targetArray);

// Keeps the lock pointer for the duration of the replacement.
struct LockRef {
    BSReadWriteLock* lock;
};

class SomeClass {
public:
    // src: reasoned name - copies both arrays under the write lock.
    void CopyArraysLocked(const SomeClass& other);

private:
    // First array (elements of eight bytes).
    void* array1Data;             // +0x00
    uint32_t array1Capacity;      // +0x08
    uint32_t array1Size;          // +0x0c
    uint32_t array1Unused10;      // +0x10
    uint32_t array1Unused14;      // +0x14
    // Second array (elements of sixteen bytes).
    void* array2Data;             // +0x18
    uint32_t array2Capacity;      // +0x20
    uint32_t array2Size;          // +0x24
    uint32_t array2Unused28;      // +0x28
    uint32_t array2Unused2c;      // +0x2c
    BSReadWriteLock lock;         // +0x30
};

void SomeClass::CopyArraysLocked(const SomeClass& arSource) {
    LockRef guard = {&this->lock};
    BSReadWriteLock_LockForWrite(guard.lock);
    ActorValueStorage_ClearData(this);
    BSTArray_CopyTo_uint_float(&arSource, this);
    BSTArray_CopyTo_Modifiers(&arSource.array2Data, &this->array2Data);
    if (guard.lock) {
        guard.lock->UnlockWrite();
    }
}
}   // namespace ns_ActorValueStorage_CopyFrom

// @f4 0x140e267c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorValueStorage_lambda_c51f2373_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ActorValueStorage_lambda_c51f2373_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorValueStorage_lambda_c51f2373_operator_call

// @f4 0x140e26850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorValueStorage_lambda_40c5c1bc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActorValueStorage_lambda_40c5c1bc_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActorValueStorage_lambda_40c5c1bc_operator_call

// @f4 0x140e26870  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorValueStorage_lambda_40c5c1bc_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140e26910  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator {
struct ArrayEntry;
struct AllocatorOperations;

struct EntryStorage
{
    ArrayEntry** entries;
    uint32_t capacity;
};

struct EntryArray : EntryStorage
{
    uint32_t size;
};

struct ArrayAllocator
{
    const AllocatorOperations* operations;
    EntryStorage* storage;
};

extern const AllocatorOperations BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
bool BSTArrayBase_SetAllocSize(uint32_t* size, ArrayAllocator* allocator, uint32_t capacity,
                   uint32_t required, uint32_t elementSize);

void AllocateSufficient_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator(EntryArray* arArray, uint32_t auiNumToAdd)
{
    const uint32_t required = arArray->size + auiNumToAdd;
    const uint32_t capacity = arArray->capacity;
    if (required > capacity)
    {
        ArrayAllocator allocator = { &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, arArray };
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, capacity, required, sizeof(ArrayEntry*));
    }
}
}   // namespace ns_AllocateSufficient_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator

// @f4 0x140e26950  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator {
// The same machine code as AllocateSufficient<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>(BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>&,uint) (0x1410146f0); the declarations below are named after that copy's types.

struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator(BSTTupleBhkCollisionQueryResultHandleFloatArray& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, 16  /* sizeof(BSTTuple<bhkCollisionQueryResultHandle,float>) */);
    }
}
}   // namespace ns_AllocateSufficient_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator

// @f4 0x140e26c30  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_Modifiers {
struct Modifiers {
    float fModifiers[3];
    Modifiers(const Modifiers& rhs) {
        fModifiers[0] = rhs.fModifiers[0];
        fModifiers[1] = rhs.fModifiers[1];
        fModifiers[2] = rhs.fModifiers[2];
    }
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<unsigned, Modifiers> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x140e26c30
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_Modifiers

// @f4 0x140e26d40  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSTTuple_float {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown_Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t count);

// A pair of 32-bit values.
struct Unknown_Item {
    Unknown_Item(const Unknown_Item& other) : first(other.first), second(other.second) {}
    Unknown_Item& operator=(const Unknown_Item& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    uint32_t first;
    uint32_t second;
};

// A position in an array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pairs on the heap allocator.
class Unknown_Array {
public:
    typedef Unknown_Item Item;

    Item* Data() const { return static_cast<Item*>(allocator.data); }

    Unknown_Iterator<Item> begin() const
    {
        Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<Item>(first);
    }
    Unknown_Iterator<Item> end() const
    {
        Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<Item>(last);
    }

    void Push(const Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Item(item);
        }
    }

    bool CopyTo(Unknown_Array& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown_Array::CopyTo(Unknown_Array& arDestArray) const
{
    if (arDestArray.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_SetSize(&arDestArray, base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        if (!BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSTTuple_float

// @f4 0x140e26ee0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_Modifiers {

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple& operator=(const BSTTuple& arSource)
    {
        if (&arSource != this) {
            first = arSource.first;
            second = arSource.second;
        }
        return *this;
    }

    T1 first;
    T2 second;
};

typedef BSTTuple<unsigned int, Modifiers> ModifierTuple;

struct BSTTupleUintModifiers;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class BSTTupleUintModifiersArray
{
public:
    uint32_t Add(const BSTTupleUintModifiers& arItem);
};

template <>
inline uint32_t BSTArray<ModifierTuple, BSTArrayHeapAllocator>::Add(const ModifierTuple& arItem)
{
    return reinterpret_cast<BSTTupleUintModifiersArray*>(this)->Add(
        reinterpret_cast<const BSTTupleUintModifiers&>(arItem));
}

// src: PC_PDB_2019 0x140e26ee0
template <>
template <>
bool BSTArray<ModifierTuple, BSTArrayHeapAllocator>::CopyTo<ModifierTuple, BSTArrayHeapAllocator>(BSTArray<ModifierTuple, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(ModifierTuple)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_Modifiers

// @f4 0x140e27370  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_ActorValueInfo {
// src: RTTI
class ActorValueInfo : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a ActorValueInfo; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_ActorValueInfo(Reader* reader, ActorValueInfo** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<ActorValueInfo*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_ActorValueInfo

// @f4 0x140e273d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_ctor

// @f4 0x140e274a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_dtor {
struct BSTTupleUintModifiers;  // BSTTuple<uint,Modifiers>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,Modifiers>, BSTArrayHeapAllocator>
struct BSTTupleUintModifiersArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintModifiersArray::BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_dtor

// @f4 0x140e275d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_Add {
// BSTTuple<uint,Modifiers>
struct BSTTupleUintModifiers {
    BSTTupleUintModifiers(const BSTTupleUintModifiers& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};

// BSTArray<BSTTuple<uint,Modifiers>, BSTArrayHeapAllocator>
struct BSTTupleUintModifiersArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUintModifiers& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintModifiersArray::Add(const BSTTupleUintModifiers& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintModifiers));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintModifiers*>(data)[index]) BSTTupleUintModifiers(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_Add

// @f4 0x140e27650  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Modifiers {
struct BSTTupleUintModifiers;  // BSTTuple<uint,Modifiers>

// BSTArray<BSTTuple<uint,Modifiers>, BSTArrayHeapAllocator>
struct BSTTupleUintModifiersArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintModifiersArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<uint,Modifiers>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Modifiers

// @f4 0x140e27690  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_Clear {
struct BSTTupleUintModifiers;  // BSTTuple<uint,Modifiers>

// BSTArray<BSTTuple<uint,Modifiers>, BSTArrayHeapAllocator>
struct BSTTupleUintModifiersArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintModifiersArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_Clear

// @f4 0x140e27740  game/ai/ActorValueStorage.cpp:273
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* src, uint32_t a, uint32_t b);

extern "C" void LoadValueData(void* self, uint8_t* src)
{
    uint64_t count = 3;
    do {
        BGSLoadGameBuffer_LoadDataEndian(self, src, 4, 4);
        src += 4;
    } while (--count);
}

// @f4 0x140e27790  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_MoveItems {
struct BSTTupleUintModifiers;  // BSTTuple<uint,Modifiers>

// BSTArray<BSTTuple<uint,Modifiers>, BSTArrayHeapAllocator>
struct BSTTupleUintModifiersArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintModifiersArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSTTuple<uint,Modifiers>) */);
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_MoveItems

// @f4 0x140e277e0  bscore/BSTArray.inl:1040
void BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140e27840  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_Remove {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_Remove(ArrayStorage* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 16);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_Remove

// @f4 0x140e278a0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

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

Iterator PointerArray::BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140e27940  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_RemoveAt {

// BSTTuple<unsigned int, Modifiers>  // src: PDB 1.10.155
struct BSTTuple {
    unsigned int First;
    Modifiers Second;
};

// BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {};

// BSTArrayIterator<BSTTuple<unsigned int, Modifiers>>  // src: PDB 1.10.155
struct BSTArrayIterator {
    BSTTuple* pCurrent;
};

// Element index from iterator and array.  // src: reasoned
struct ElementIndex {
    __int64 value;
    ElementIndex(const BSTArrayIterator& where, const BSTArray* array)
        : value(((char*)where.pCurrent - (char*)array->data) >> 4) {}
};

// BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>::RemoveAt  // src: PDB 1.10.155
// Removes the element at the given position and writes the position of its successor to the result,
// or null when the array became empty, and returns that result.
BSTArrayIterator* BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_RemoveAt(BSTArray* array, BSTArrayIterator* result, const BSTArrayIterator& aWhere)
{
    ElementIndex index(aWhere, array);
    uint32_t iSize = array->size;

    if (iSize == 1) {
        if (array->data) array->size = 0;
    } else {
        array->MoveItems(array->data, (uint32_t)index.value, (uint32_t)index.value + 1u, iSize - (uint32_t)index.value - 1u, 16u);
        --array->size;
    }
    if (array->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (BSTTuple*)((char*)array->data + 16 * (uint64_t)(uint32_t)index.value);
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140e279e0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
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
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140e27a70  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTTuple_Modifiers_BSTArrayIterator {
template<class A, class B> struct BSTTuple { A first; B second; };
typedef BSTTuple<unsigned, Modifiers> ModifierEntry;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ModifierEntry, BSTArrayHeapAllocator> ModifierEntryArray;
typedef BSTArrayIterator<ModifierEntry> ModifierEntryIterator;

template<>
// src: PC_PDB_2019 0x140e27a70
ModifierEntryIterator ModifierEntryArray::RemoveFast(ModifierEntryIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ModifierEntry));
    --size;
    return ModifierEntryIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTTuple_Modifiers_BSTArrayIterator

// @f4 0x140e27b00  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_Modifiers(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}

// @f4 0x140e27b80  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140e27bc0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_Modifiers {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_Modifiers(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_Modifiers(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_Modifiers

// @f4 0x140e27c00  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_SetSize

// @f4 0x140e27c90  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

struct Modifiers
{
    Modifiers() throw() { for (int i = 0; i < 3; ++i) afModifiers[i] = 0.0f; }
    float afModifiers[3];
};
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);
};

typedef BSTTuple<uint32_t, Modifiers> Entry;

// src: PC_PDB_2019 0x140e27c90
template <>
bool BSTArray<Entry, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Entry));
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(Entry));
            if (ok)
            {
                uint32_t count = aiNewSize - size;
                Entry* item = static_cast<Entry*>(data) + size;
                if (count)
                {
                    size_t i = count;
                    do
                    {
                        new (item) Entry;
                        ++item;
                    } while (--i);
                }
            }
        }
        else if (aiNewSize >= size)
        {
                uint32_t count = aiNewSize - size;
                Entry* item = static_cast<Entry*>(data) + size;
                if (count)
                {
                    size_t i = count;
                    do
                    {
                        new (item) Entry;
                        ++item;
                    } while (--i);
                }
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_Modifiers_BSTArrayHeapAllocator_SetSize

// @f4 0x142aa7cc0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorValueStorage();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ActorValueStorage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ActorValueStorage);
}

// @f4 0x142bdf3a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorValueStorage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorValueStorage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorValueStorage
