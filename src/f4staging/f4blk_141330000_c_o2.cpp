// src/f4staging/f4blk_141330000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x14133c170
namespace f4m_14133c170 {
extern char DAT_142d90b58;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14133c170(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d90b58;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14133c170

// @f4 0x14133c1f0
namespace f4m_14133c1f0 {
extern char DAT_142d90b88;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14133c1f0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d90b88;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14133c1f0

// @f4 0x14133c270
namespace f4m_14133c270 {
extern char DAT_142d90b70;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_14133c270(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d90b70;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14133c270

// @f4 0x14133c2f0
namespace f4m_14133c2f0 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d90b40;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_14133c2f0(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d90b40;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_14133c2f0

// @f4 0x14133c370
namespace f4m_14133c370 {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };

    struct StreamBuffer
    {
        char* pBuffer;
        unsigned __int64 uiSize;
        char* pCurrent;
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiBytes, const char* apData) throw();

    BSStorageDefs::ErrorCode FUN_140466520(unsigned __int64 auiBytes) throw();
    BSStorageDefs::ErrorCode FUN_140479de0(const char* apString, bool abWriteLength) throw();

    template <class T>
    __forceinline BSStorageDefs::ErrorCode WriteData(const T& aData) throw()
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = FUN_140466520(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        }
        else
        {
            eError = Write(sizeof(T), reinterpret_cast<const char*>(&aData));
        }
        return eError;
    }

    unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript
{
    class IVMSaveLoadInterface;
    class IHandleReaderWriter;
}

namespace GameScript
{
    namespace Internal
    {
        class EventRegistrationObjectList
        {
        public:
            bool FUN_141337da0(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                               const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) throw();
        };
    }

    bool SaveEmptySet(BSStorage& arStorage) throw();
}

struct RegistrationMapEntry
{
    BSFixedString kKey;
    GameScript::Internal::EventRegistrationObjectList* pValue;
    RegistrationMapEntry* pNext;
};

class RegistrationMap
{
public:
    typedef RegistrationMapEntry entry_type;

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEntry = apData;
                pEnd = apData + auiCapacity;
                while (!Done())
                    ++pEntry;
            }
        }
        const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }

        entry_type* pEntry;
        entry_type* pEnd;
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    template <class Functor>
    __forceinline void ForEach(Functor& arFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it.pEntry->kKey, it.pEntry->pValue);
    }

    unsigned int uiPad00;
    unsigned int uiPad04;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

struct CompareFunctor
{
};

struct SaveKeyFunctor
{
    bool operator()(const BSFixedString& aKey) const throw()
    {
        return pStorage->FUN_140479de0(aKey.QString(), true) == BSStorageDefs::kSuccess;
    }

    BSStorage* pStorage;
};

bool FUN_14133c370(const RegistrationMap& aMapToSave, const CompareFunctor& aCompareFunctor,
                   const SaveKeyFunctor& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) throw()
{
    unsigned int uiCount = aMapToSave.size();
    bool bSuccess = arStorage.WriteData(uiCount) == BSStorageDefs::kSuccess;
    if (bSuccess)
    {
        auto saveEntry = [&](const BSFixedString& aKey, GameScript::Internal::EventRegistrationObjectList* const& apValue)
            -> BSContainer::ForEachResult
        {
            bSuccess = bSuccess && aSaveKeyFunctor(aKey);
            if (apValue)
                bSuccess = bSuccess && apValue->FUN_141337da0(aSaveLoadInterface, aHandleReaderWriter, arStorage);
            else
                bSuccess = bSuccess && GameScript::SaveEmptySet(arStorage);
            return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
        };
        aMapToSave.ForEach(saveEntry);
    }
    return bSuccess;
}
}   // namespace f4m_14133c370

// @f4 0x14133c510
namespace f4m_14133c510 {
// The buffer a save stream writes into directly; its cursor is at +0x10.
struct SaveBuffer
{
	void* unk00;
	void* unk08;
	char* cursor;
};

// A save stream: writes go straight into the buffer when it is open, through virtual slot 5 otherwise.
struct SaveStream
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual int WriteRaw(uint32_t a_size, const void* a_data);

	void* unk08;
	SaveBuffer* buffer;
	bool direct;

	template <class T>
	int Write(const T& a_value);
};

int FUN_140466520(SaveStream* a_stream, uint32_t a_size);

template <class T>
int SaveStream::Write(const T& a_value)
{
	int result;
	if (direct && buffer)
	{
		result = FUN_140466520(this, sizeof(T));
		if (result == 0)
		{
			SaveBuffer* out = buffer;
			*reinterpret_cast<T*>(out->cursor) = a_value;
			out->cursor += sizeof(T);
		}
	}
	else
	{
		result = WriteRaw(sizeof(T), &a_value);
	}
	return result;
}

// The pool at +8: how many entries it can hold and how many are in use.
struct EntryPool
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t used;

	uint32_t FreeCount() const
	{
		return capacity - used;
	}
};

struct PoolOwner_14133c510
{
	void* unk00;
	EntryPool pool;

	bool FUN_14133c510(void* a_unused, void* a_entry, SaveStream* a_stream);
};

struct Entry;

void FUN_14133b160(EntryPool* a_pool, Entry* const& a_entry);

// Saves the number of free entries of the pool and, when that went through, hands the entry on to FUN_14133b160.
bool PoolOwner_14133c510::FUN_14133c510(void* a_unused, void* a_entry, SaveStream* a_stream)
{
	bool ok = a_stream->Write(pool.FreeCount()) == 0;
	if (ok)
		FUN_14133b160(&pool, static_cast<Entry*>(a_entry));
	return ok;
}
}   // namespace f4m_14133c510

// @f4 0x14133c5b0
namespace f4m_14133c5b0 {
struct FixedStr_14133c5b0 {
    void* pData;
};

struct RefObj_14133c5b0 {
    volatile long refCount;
};

struct SmartPtr_14133c5b0 {
    RefObj_14133c5b0* ptr;
    __forceinline SmartPtr_14133c5b0(const SmartPtr_14133c5b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void FUN_141b41d70(FixedStr_14133c5b0* dst, const FixedStr_14133c5b0* src);
void FUN_14133d640(SmartPtr_14133c5b0* dst, const SmartPtr_14133c5b0* src);
}

struct ScatterEntry_14133c5b0;
extern "C" void FUN_14133de00(ScatterEntry_14133c5b0* dst, ScatterEntry_14133c5b0* next, const FixedStr_14133c5b0* key, const SmartPtr_14133c5b0* value);

struct ScatterEntry_14133c5b0 {
    FixedStr_14133c5b0 key;
    SmartPtr_14133c5b0 value;
    ScatterEntry_14133c5b0* next;

    __forceinline ScatterEntry_14133c5b0(ScatterEntry_14133c5b0* nextEntry, const FixedStr_14133c5b0& newKey, const SmartPtr_14133c5b0& newValue)
        : value(newValue) {
        FUN_141b41d70(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap_14133c5b0 {
    void* pData;
    __forceinline FixedStrWrap_14133c5b0(const FixedStrWrap_14133c5b0& o) {
        FUN_141b41d70((FixedStr_14133c5b0*)this, (const FixedStr_14133c5b0*)&o);
    }
};

struct ScatterEntryB_14133c5b0 {
    FixedStrWrap_14133c5b0 key;
    SmartPtr_14133c5b0 value;
    ScatterEntryB_14133c5b0* next;

    __forceinline ScatterEntryB_14133c5b0(ScatterEntryB_14133c5b0* nextEntry, const FixedStrWrap_14133c5b0& newKey, const SmartPtr_14133c5b0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14133c5b0;
extern ScatterEntryB_14133c5b0* FUN_14133e2d0(ScatterTable_14133c5b0* table, ScatterEntryB_14133c5b0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14133c5b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB_14133c5b0* sentinel;
    bool SetAt(ScatterEntryB_14133c5b0* entries, uint32_t hash, const FixedStrWrap_14133c5b0* key, const SmartPtr_14133c5b0* value);
};

// src: PC_PDB_2019 0x14133c5b0
bool ScatterTable_14133c5b0::SetAt(ScatterEntryB_14133c5b0* entries, uint32_t hash, const FixedStrWrap_14133c5b0* key, const SmartPtr_14133c5b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB_14133c5b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB_14133c5b0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB_14133c5b0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_14133d640(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB_14133c5b0* freeEntry = FUN_14133e2d0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntryB_14133c5b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14133de00((ScatterEntry_14133c5b0*)freeEntry, (ScatterEntry_14133c5b0*)entry->next, (const FixedStr_14133c5b0*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB_14133c5b0), entry, sizeof(ScatterEntryB_14133c5b0));
                        home->next = freeEntry;
                        FUN_14133de00((ScatterEntry_14133c5b0*)entry, (ScatterEntry_14133c5b0*)sentinel, (const FixedStr_14133c5b0*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14133c5b0

// @f4 0x14133c730
namespace f4m_14133c730 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14133e870(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14133c5b0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14133c730(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14133c5b0(table, table->entries, keyHash, key, value, extra)) {
        FUN_14133e870(table);
    }
}
}   // namespace f4m_14133c730

// @f4 0x14133c960
namespace f4m_14133c960 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90ba8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3f5623e4 {
    explicit ScriptArrayCallbackImpl_3f5623e4(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90ba8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3f5623e4_ResetAlloc_14133c960(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3f5623e4));
    function->impl = new (block) ScriptArrayCallbackImpl_3f5623e4(*lambda);
}
}   // namespace f4m_14133c960

// @f4 0x14133caa0
namespace f4m_14133caa0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90be8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_756bd238 {
    explicit ScriptArrayCallbackImpl_756bd238(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90be8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_756bd238_ResetAlloc_14133caa0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_756bd238));
    function->impl = new (block) ScriptArrayCallbackImpl_756bd238(*lambda);
}
}   // namespace f4m_14133caa0

// @f4 0x14133cb40
namespace f4m_14133cb40 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90ba8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3f5623e4 {
    explicit ScriptArrayCallbackImpl_3f5623e4(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90ba8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3f5623e42efbb25feab69a80646642a1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3f5623e4_ResetAlloc_14133cb40(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3f5623e4));
    function->impl = new (block) ScriptArrayCallbackImpl_3f5623e4(*lambda);
}
}   // namespace f4m_14133cb40

// @f4 0x14133cc80
namespace f4m_14133cc80 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90be8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_756bd238 {
    explicit ScriptArrayCallbackImpl_756bd238(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90be8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_756bd23804314ebe6f44aa82db90dd5f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_756bd238_ResetAlloc_14133cc80(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_756bd238));
    function->impl = new (block) ScriptArrayCallbackImpl_756bd238(*lambda);
}
}   // namespace f4m_14133cc80

// @f4 0x14133cee0
namespace f4m_14133cee0 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* FUN_14133cee0(TargetObject* object, void* context, void** source)
{
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_14133cee0

// @f4 0x14133cf20
namespace f4m_14133cf20 {
void FUN_141b41d70(BSFixedString* string, const BSFixedString* source);

// An object whose reference count is its first field.
struct RefCounted {
    volatile long refCount;
};

// A counted reference to such an object.
struct RefCountedPointer {
    RefCounted* object;
};

struct NamedReference {
    NamedReference* FUN_14133cf20(void* owner, const BSFixedString& name, const RefCountedPointer& reference);

    BSFixedString name;
    RefCountedPointer reference;
    void* owner;
};

// Sets the entry up with a copy of the name, a new reference to the object, and the owner; returns the entry.
NamedReference* NamedReference::FUN_14133cf20(void* owner, const BSFixedString& name,
                                              const RefCountedPointer& reference)
{
    FUN_141b41d70(&this->name, &name);
    this->reference.object = reference.object;
    if (reference.object) {
        _InterlockedIncrement(&reference.object->refCount);
    }
    this->owner = owner;
    return this;
}
}   // namespace f4m_14133cf20
