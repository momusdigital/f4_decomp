// src/f4staging/f4blk_141470000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x141477030
namespace f4m_141477030 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_141475ab0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_141477030(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_141475ab0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141477030

// @f4 0x1414770b0
namespace f4m_1414770b0 {
// src: PC_PDB_2019 0x1414770b0

struct BSFixedString_1414770b0 {
    uint64_t data;
    const char* QString() const;
};

struct Entry_1414770b0 {
    BSFixedString_1414770b0 key;
    void* val;
    Entry_1414770b0* next;
};

struct Iter_1414770b0 {
    Entry_1414770b0* cur;
    Entry_1414770b0* end;

    Iter_1414770b0(Entry_1414770b0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_1414770b0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_1414770b0* entries;

    Iter_1414770b0 Begin() const {
        return Iter_1414770b0(entries, cap);
    }

    Entry_1414770b0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Holder_1414770b0 {
    uint8_t pad00[0x40];
    const char* name;
};

struct Visitor_1414770b0 {
    uint64_t f00;
    void* f08;
    void* f10;
    Holder_1414770b0* f18;
};

extern "C" {
const char* __fastcall FUN_141b41fe0(const BSFixedString_1414770b0* s);
void __fastcall FUN_141475890(void* obj, const char* name, const char* keyStr, uint64_t f00, void* f08, void* f10);
}

void FUN_1414770b0(Table_1414770b0* table, Visitor_1414770b0* vis) {
    Iter_1414770b0 it = table->Begin();
    Entry_1414770b0* end = table->End();
    while (it.cur != end) {
        if (it.cur->val) {
            const char* keyStr = FUN_141b41fe0(&it.cur->key);
            const char* name = vis->f18->name ? vis->f18->name : "";
            FUN_141475890(it.cur->val, name, keyStr, vis->f00, vis->f08, vis->f10);
        }
        it.Advance();
    }
}
}   // namespace f4m_1414770b0

// @f4 0x141477190
namespace f4m_141477190 {
int FUN_1414763f0(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_141477190(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_1414763f0(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_141477190

// @f4 0x141477230
namespace f4m_141477230 {
struct Obj_141477230 { volatile long refCount; };

struct Entry_141477230
{
    uint64_t key;                     // 0x00
    Obj_141477230* value;             // 0x08
    Entry_141477230* next;            // 0x10: null when the slot is empty
};

struct Table_141477230
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_141477230* sentinel;        // 0x10
};

void FUN_1414797b0(Obj_141477230* old);

bool FUN_141477230(Table_141477230* table, Entry_141477230* entries, uint32_t hash, const uint64_t* key, Obj_141477230** out)
{
    Entry_141477230* result = 0;
    if (entries)
    {
        Entry_141477230* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
    {
        Obj_141477230* value = result->value;
        Obj_141477230* old = *out;
        if (value != old)
        {
            if (value)
                _InterlockedIncrement(&value->refCount);
            *out = value;
            FUN_1414797b0(old);
        }
    }
    return found;
}
}   // namespace f4m_141477230

// @f4 0x141477500
namespace f4m_141477500 {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
//     BSTSmartPointer<GameScript::Internal::StatsEventList,...>, ...>>::KillTable
// src: PC_PDB_2019 0x141477500

extern unsigned char DAT_1438cc980[]; // MemoryManager instance buffer // src: PDB 1.10.155
extern unsigned DAT_1438cce00;        // MemoryManager instance init fence // src: PDB 1.10.155

void FUN_141b0f450(unsigned char* cbuffer, unsigned* initFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void FUN_141b0f2e0(unsigned char* cbuffer, void* block, bool aligned); // MemoryManager::Deallocate // src: PDB 1.10.155
void FUN_141b10fc0(BSTArrayBase* base);                           // BSTArrayBase::~BSTArrayBase // src: PDB 1.10.155
void FUN_141b11250(BSTArrayHeapAllocator* allocator);             // BSTArrayHeapAllocator::~BSTArrayHeapAllocator // src: PDB 1.10.155
void FUN_141478f00(void* array, bool abFreeMemory);               // BSTArray<...>::Clear // src: PDB 1.10.155
void FUN_141b41e60(void* str);                                    // BSFixedString::~BSFixedString // src: PDB 1.10.155

// BSFixedString holds a reference-counted string pool entry. // src: PDB 1.10.155
struct FixedString
{
    const char* data;
};

// BSTArray<BSTTuple<BSTSmartPointer<BSScript::Object,...>,int>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct StatsObjectArray
{
    BSTArrayHeapAllocator allocator; // +0
    BSTArrayBase count;              // +0x10
};

// GameScript::Internal::StatsEventList: an intrusive refcount followed by its objects. // src: PDB 1.10.155
struct StatsEventList
{
    volatile long m_uiRefCount; // +0
    StatsObjectArray Objects;   // +8
};

// BSTScatterTableEntry<BSFixedString,BSTSmartPointer<StatsEventList,...>,...> // src: PDB 1.10.155
struct TableEntry
{
    FixedString Key;          // +0
    StatsEventList* pValue;   // +8
    TableEntry* pNext;        // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct ScatterTable
{
    char pad0;               // +0
    unsigned int uiSize;     // +4
    unsigned int uiFree;     // +8
    unsigned int uiLastFree; // +0xC
    char pad10[0x10];
    TableEntry* pTable;      // +0x20
};

typedef void (*KillTableFunctor)(const FixedString* key, StatsEventList* const* value);

void FUN_141477500(ScatterTable* table, KillTableFunctor aFunctor, bool abFreeMemory)
{
    TableEntry* pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                aFunctor(&pTable->Key, &pTable->pValue);
                StatsEventList* pValue = pTable->pValue;
                pTable->pNext = nullptr;
                if (pValue != nullptr && _InterlockedDecrement(&pValue->m_uiRefCount) == 0)
                {
                    FUN_141478f00(&pValue->Objects, true);
                    FUN_141b10fc0(&pValue->Objects.count);
                    FUN_141b11250(&pValue->Objects.allocator);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(DAT_1438cc980, pValue, false);
                }
                FUN_141b41e60(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            TableEntry* pEntries = table->pTable;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pEntries, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_141477500

// @f4 0x141477930
namespace f4m_141477930 {
// The message object the engine keeps for a cached script error: a vtable
// pointer and the text the error was built from.  src: RTTI (the vtable this
// function installs is a CachedErrorMessageImpl instantiation).
struct CachedErrorMessage
{
    void* vtable;
    const char* text;
};

extern uint8_t DAT_142db5ca8[];

void FUN_14270a120(CachedErrorMessage* message);
void FUN_14270a140(CachedErrorMessage* message);
void FUN_14270a8f0(void* runtime, CachedErrorMessage* message, int kind);
void FUN_141b41ca0(uint64_t* reference);
void FUN_141b41e60(uint64_t* reference);

// src: reasoned name - builds a cached script error message for a piece of
// text and kind, then reports it to the script runtime on the current thread.
void ReportCachedScriptError(void* runtime, const char* text, int kind)
{
    CachedErrorMessage message;
    uint64_t reference[2];

    FUN_14270a120(&message);
    message.text = text;
    message.vtable = DAT_142db5ca8;
    FUN_141b41ca0(reference);
    FUN_14270a8f0(runtime, &message, kind);
    FUN_141b41e60(reference);
    FUN_14270a140(&message);
}
}   // namespace f4m_141477930

// @f4 0x1414779b0
namespace f4m_1414779b0 {
extern char DAT_142db5c90;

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

void FUN_1414779b0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db5c90;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1414779b0

// @f4 0x141477a30
namespace f4m_141477a30 {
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

extern char DAT_142db5c78;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_141477a30(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142db5c78;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_141477a30

// @f4 0x141477ab0
namespace f4m_141477ab0 {
// src: PC_PDB_2019 0x141477ab0

namespace BSContainer {
enum ForEachResult {
	kStop = 0,
	kContinue = 1
};
}

namespace BSStorageDefs {
enum ErrorCode {
	kNoError = 0
};
}

struct BSStorageStream {
	void* unk00;
	void* unk08;
	char* pWritePos;
};

class BSStorage {
public:
	virtual ~BSStorage();
	virtual void v08();
	virtual void v10();
	virtual void v18();
	virtual void v20();
	virtual BSStorageDefs::ErrorCode Write(uint64_t aNumBytes, const char* apBytes);


	template <class T>
	BSStorageDefs::ErrorCode WriteValue(const T& aValue)
	{
		BSStorageDefs::ErrorCode err;
		if (bUseStream && pStream) {
			err = PrepareStreamBuffer(sizeof(T));
			if (err == BSStorageDefs::kNoError) {
				BSStorageStream* pS = pStream;
				*(T*)pS->pWritePos = aValue;
				pS->pWritePos += sizeof(T);
			}
		} else {
			err = Write(sizeof(T), (const char*)&aValue);
		}
		return err;
	}

	void* unk08;
	BSStorageStream* pStream;
	bool bUseStream;

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t aNumBytes);
};

namespace BSScript {
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

namespace GameScript {
namespace Internal {
class StatsEventList {
public:
	bool Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;
};
}
}

template <class T>
class BSTSmartPointer {
public:
	T* pObject;
	T* get() const { return pObject; }
};

struct StatsEntry {
	BSFixedString key;
	BSTSmartPointer<GameScript::Internal::StatsEventList> value;
	StatsEntry* pNext;
};

class StatsMap {
public:
	uint32_t unk00;
	uint32_t unk04;
	uint32_t unk08;
	uint32_t uiCapacity;
	uint32_t uiFree;
	uint32_t unk14;
	void* unk18;
	void* unk20;
	StatsEntry* pEntries;

	uint32_t size() const { return uiCapacity - uiFree; }

	class const_iterator {
	public:
		const StatsEntry* pCur;
		const StatsEntry* pEnd;
		const_iterator(const StatsEntry* apEntries, uint32_t auiCapacity) : pCur(0), pEnd(0)
		{
			if (apEntries) {
				pCur = apEntries;
				pEnd = apEntries + auiCapacity;
				while (AtEmpty())
					++pCur;
			}
		}
		bool AtEmpty() const { return pCur < pEnd && !pCur->pNext; }
		const StatsEntry& operator*() const { return *pCur; }
		const_iterator& operator++()
		{
			do {
				++pCur;
			} while (pCur < pEnd && !pCur->pNext);
			return *this;
		}
	};

	const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
	const StatsEntry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

	template <class F>
	__forceinline BSContainer::ForEachResult ForEach(F& arFunctor) const
	{
		const_iterator it = begin();
		const StatsEntry* pEnd = end();
		BSContainer::ForEachResult result = BSContainer::kContinue;
		for (; it.pCur != pEnd && result == BSContainer::kContinue; ++it)
			result = arFunctor(*it);
		return result;
	}
};

struct CompareFunctor {
	char unk00;
};

struct SaveKeyFunctor {
	bool FUN_141475dc0(const StatsEntry& arEntry) const;
};

struct SaveEntryFunctor {
	bool& bResult;
	const SaveKeyFunctor& aSaveKeyFunctor;
	const BSScript::IVMSaveLoadInterface& aSaveLoadInterface;
	const BSScript::IHandleReaderWriter& aHandleReaderWriter;
	BSStorage& arStorage;

	__forceinline BSContainer::ForEachResult operator()(const StatsEntry& arEntry)
	{
		bResult = bResult && aSaveKeyFunctor.FUN_141475dc0(arEntry);
		if (arEntry.value.get()) {
			bResult = bResult && arEntry.value.get()->Save(aSaveLoadInterface, aHandleReaderWriter, arStorage);
		} else {
			bResult = bResult && arStorage.WriteValue<uint32_t>(0) == BSStorageDefs::kNoError;
		}
		return bResult ? BSContainer::kContinue : BSContainer::kStop;
	}
};

bool FUN_141477ab0(const StatsMap& aMapToSave, const CompareFunctor& aCompareFunctor, const SaveKeyFunctor& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage)
{
	uint32_t uiCount = aMapToSave.size();
	bool bResult = arStorage.WriteValue(uiCount) == BSStorageDefs::kNoError;
	if (bResult) {
		SaveEntryFunctor functor = { bResult, aSaveKeyFunctor, aSaveLoadInterface, aHandleReaderWriter, arStorage };
		aMapToSave.ForEach(functor);
	}
	return bResult;
}
}   // namespace f4m_141477ab0

// @f4 0x141477ca0
namespace f4m_141477ca0 {
struct FixedStr_141477ca0;
extern "C" void FUN_141b41d70(FixedStr_141477ca0* dst, const FixedStr_141477ca0* src);

struct FixedStr_141477ca0 {
    void* pData;
    __forceinline FixedStr_141477ca0(const FixedStr_141477ca0& o) { FUN_141b41d70(this, &o); }
};

struct RefObj_141477ca0 {
    volatile long refCount;
};

extern "C" {
void FUN_1414797b0(RefObj_141477ca0* obj);
}

struct SmartPtr_141477ca0 {
    RefObj_141477ca0* ptr;

    __forceinline SmartPtr_141477ca0& operator=(const SmartPtr_141477ca0& other) {
        RefObj_141477ca0* p = other.ptr;
        RefObj_141477ca0* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            FUN_1414797b0(old);
        }
        return *this;
    }

    __forceinline SmartPtr_141477ca0(const SmartPtr_141477ca0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141477ca0;
extern "C" void FUN_141478ff0(ScatterEntry_141477ca0* dst, ScatterEntry_141477ca0* next, const FixedStr_141477ca0* key, const SmartPtr_141477ca0* value);

struct ScatterEntry_141477ca0 {
    FixedStr_141477ca0 key;
    SmartPtr_141477ca0 value;
    ScatterEntry_141477ca0* next;

    __forceinline ScatterEntry_141477ca0(ScatterEntry_141477ca0* nextEntry, const FixedStr_141477ca0& newKey, const SmartPtr_141477ca0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141477ca0;
extern ScatterEntry_141477ca0* FUN_1414794f0(ScatterTable_141477ca0* table, ScatterEntry_141477ca0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_141477ca0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141477ca0* sentinel;
    bool SetAt(ScatterEntry_141477ca0* entries, uint32_t hash, const FixedStr_141477ca0* key, const SmartPtr_141477ca0* value);
};

// src: PC_PDB_2019 0x141477ca0
bool ScatterTable_141477ca0::SetAt(ScatterEntry_141477ca0* entries, uint32_t hash, const FixedStr_141477ca0* key, const SmartPtr_141477ca0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141477ca0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141477ca0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141477ca0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141477ca0* freeEntry = FUN_1414794f0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_141477ca0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_141478ff0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141477ca0), entry, sizeof(ScatterEntry_141477ca0));
                        home->next = freeEntry;
                        FUN_141478ff0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141477ca0

// @f4 0x141477e40
namespace f4m_141477e40 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1414796a0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141477ca0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141477e40(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141477ca0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1414796a0(table);
    }
}
}   // namespace f4m_141477e40

// @f4 0x141477f80
namespace f4m_141477f80 {
struct ScrapHeap;
struct MemoryManager;

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
// The vtable of the std::function implementation that holds this callback (RTTI: _Func_impl over a lambda, with a
// BSTThreadScrapSTLAllocator, taking a BSScrapArray<BSScript::Variable>&).
extern const void* const DAT_142db5cc8;

void FUN_141b0f450(MemoryManager* manager, int* state);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);
void* FUN_141b13f70(ScrapHeap* heap, unsigned int size, unsigned int alignment);

// The state captured by the callable the function object wraps.
struct ScriptArrayCallback
{
    void* first;
    void* second;
    void* third;
};

// The thread scrap allocator the implementation is created with.
struct ScrapAllocator
{
    ScrapAllocator()
    {
    }

    ~ScrapAllocator()
    {
    }
};

// The heap-allocated implementation a function object points to when its callable does not fit inline.
struct ScriptArrayCallbackImpl
{
    const void* vtable;
    ScriptArrayCallback callable;
    ScrapAllocator allocator;

    ScriptArrayCallbackImpl(const ScriptArrayCallback& source, const ScrapAllocator& sourceAllocator)
        : vtable(&DAT_142db5cc8), callable(source), allocator(sourceAllocator)
    {
    }
};

// A function object taking a script variable array: inline callable storage, then the implementation pointer.
struct ScriptArrayFunction
{
    void* space0;
    void* space1;
    void* space2;
    ScriptArrayCallbackImpl* impl;
};

// Stores a copy of the callback in a new implementation allocated from the thread's scrap heap.
void FUN_141477f80(ScriptArrayFunction* function, const ScriptArrayCallback& callback)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    void* memory = FUN_141b13f70(heap, sizeof(ScriptArrayCallbackImpl), 8);
    function->impl = new (memory) ScriptArrayCallbackImpl(callback, ScrapAllocator());
}
}   // namespace f4m_141477f80
