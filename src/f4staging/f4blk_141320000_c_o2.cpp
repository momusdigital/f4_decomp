// src/f4staging/f4blk_141320000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14132c060
namespace f4m_14132c060 {
// src: PC_PDB_2019 0x14132c060
//
// Iteration over the set of form IDs whose inventory event could not be handled. The table is a
// scatter table of 16-byte entries; empty slots are marked by a null link field. For every live
// entry the form is resolved and a cached error message naming that form is posted.

extern "C" char DAT_142d90188[];                  // cached-error-message vftable
extern "C" void FUN_14270a120(void* apMessage);   // BSScript::ICachedErrorMessage ctor
extern "C" void FUN_14270a140(void* apMessage);   // BSScript::ICachedErrorMessage dtor
extern "C" void FUN_141b41ca0(void* apString);    // BSFixedString ctor
extern "C" void FUN_141b41e60(void* apString);    // BSFixedString dtor
extern "C" void FUN_14270a8f0(void* apLogger, void const* apMessage, bool abError);

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

struct InventoryTableEntry {
    unsigned int key;
    unsigned int value;
    void* next;
};

class InventoryFormSetTable {
public:
    unsigned char pad0[4];
    unsigned int uiSize;
    unsigned char pad1[0x18];
    InventoryTableEntry* pTable;
};

static_assert(sizeof(InventoryTableEntry) == 16, "entry stride");
static_assert(sizeof(InventoryFormSetTable) == 40, "table layout");

// State the shim functor closes over.
struct InventoryErrorSource {
    void* m_logger;
    BSFixedString* m_text;
};

// The functor's captured values: the message text and the offending form.
struct InventoryErrorValues {
    void* m_text;
    TESForm* m_form;
};

// A cached error message: vtable, the values it formats with, and the output string.
struct CachedInventoryErrorMessage {
    void const* m_vtable;
    InventoryErrorValues const* m_values;
    BSFixedString m_msg;
};

struct InventoryEventForEachFunctor {
    InventoryErrorSource* m_source;
};

void FUN_14132c060(InventoryFormSetTable const* self, InventoryEventForEachFunctor const* aFunctor)
{
    InventoryTableEntry* p = 0;
    InventoryTableEntry* end1 = 0;
    if (self->pTable) {
        end1 = self->pTable + self->uiSize;
        p = self->pTable;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->next != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    InventoryTableEntry* end2 = self->pTable ? self->pTable + self->uiSize : 0;
    if (p == end2)
        return;

    do {
        void* pSrcLog = aFunctor->m_source;
        TESForm* pForm = TESForm::GetFormByNumericID(p->key);
        void* pText = ((void**)pSrcLog)[1];
        void* pTextData = *(void**)pText;
        pSrcLog = *(void**)pSrcLog;

        InventoryErrorValues kValues;
        kValues.m_text = pTextData;
        kValues.m_form = pForm;

        CachedInventoryErrorMessage kCached;
        FUN_14270a120(&kCached);
        kCached.m_values = &kValues;
        kCached.m_vtable = DAT_142d90188;
        FUN_141b41ca0(&kCached.m_msg);
        FUN_14270a8f0((void*)pSrcLog, &kCached, false);
        FUN_141b41e60(&kCached.m_msg);
        FUN_14270a140(&kCached);

        do { p += 1; } while (p < end1 && p->next == 0);
    } while (p != end2);
}
}   // namespace f4m_14132c060

// @f4 0x14132c170
namespace f4m_14132c170 {
extern "C" uint32_t FUN_141329800(void* visitor, uint32_t key);

struct _14132c170_Entry {
    uint32_t key;
    uint32_t padKey;
    _14132c170_Entry* next;
};

struct _14132c170_Iter {
    _14132c170_Entry* cur;
    _14132c170_Entry* end;

    _14132c170_Iter(_14132c170_Entry* entries, uint32_t cap) : cur(0), end(0) {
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

struct _14132c170_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _14132c170_Entry* entries;

    _14132c170_Iter Begin() const {
        return _14132c170_Iter(entries, cap);
    }

    _14132c170_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _14132c170_TraverseEntries(_14132c170_Table* table, void** visitorPtr) {
    _14132c170_Iter it = table->Begin();
    _14132c170_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_141329800(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_14132c170

// @f4 0x14132c210
namespace f4m_14132c210 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace GameScript {
// GameScript::WriteFormIDToSave  // src: modding community (Buffout 4 PDB)
bool FUN_141359470(BSStorage& storage, uint32_t formID);
}

// A hash table: a set of form ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormIDSet {
public:
    struct Entry {
        uint32_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<uint,BSTScatterTableDefaultHashPolicy,BSTScatterTableH  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14132c210(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1db04ca2823299075effd8511c5ece2a_: writes each form id until one fails (its type has no name in C++).
struct WriteFormIDs {
    BSContainer::ForEachResult operator()(const uint32_t& formID)
    {
        ok = ok && GameScript::FUN_141359470(storage, formID);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool& ok;
    BSStorage& storage;
};

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(uint32_t& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void FormIDSet::FUN_14132c210<SetForEachShimFunctor<WriteFormIDs>>(SetForEachShimFunctor<WriteFormIDs>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14132c210

// @f4 0x14132c2e0
namespace f4m_14132c2e0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_14132dc30(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_14132c2e0(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_14132dc30(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_14132c2e0

// @f4 0x14132c350
namespace f4m_14132c350 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_14132d950(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_14132c350(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_14132d950(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14132c350

// @f4 0x14132c410
namespace f4m_14132c410 {
extern char DAT_142d901b8;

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

void FUN_14132c410(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d901b8;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14132c410

// @f4 0x14132c490
namespace f4m_14132c490 {
extern char DAT_142d90188;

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

void FUN_14132c490(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d90188;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14132c490

// @f4 0x14132c510
namespace f4m_14132c510 {
extern char DAT_142d901d0;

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

void FUN_14132c510(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d901d0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_14132c510

// @f4 0x14132c590
namespace f4m_14132c590 {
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

extern char DAT_142d901a0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_14132c590(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d901a0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_14132c590

// @f4 0x14132c610
namespace f4m_14132c610 {
// BSScript::Object: only its reference-count increment is used here.
struct ScriptObject_14132c610 {
    void FUN_1426ed160() throw();   // BSScript::Object::IncRef
};

// The key: BSTSmartPointer<BSScript::Object>.
struct FixedStr_14132c610 {
    ScriptObject_14132c610* pData;
    __forceinline FixedStr_14132c610(const FixedStr_14132c610& o) : pData(o.pData) {
        if (o.pData) { o.pData->FUN_1426ed160(); }
    }
};

// GameScript::Internal::InventoryFilter: an intrusive count, then a set at +0x10 that its destructor tears down.
struct RefObj_14132c610 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
void FUN_1400ab2d0(uint64_t* m);   // the filter set's BSTScatterTableBase destructor
}

struct SmartPtr_14132c610 {
    RefObj_14132c610* ptr;

    __forceinline SmartPtr_14132c610& operator=(const SmartPtr_14132c610& other) {
        RefObj_14132c610* old = ptr;
        RefObj_14132c610* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_1400ab2d0(&old->member10);
                MemoryManager::Instance().Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr_14132c610(const SmartPtr_14132c610& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry_14132c610;
extern "C" void FUN_14132e470(ScatterEntry_14132c610* dst, ScatterEntry_14132c610* next, const FixedStr_14132c610* key, const SmartPtr_14132c610* value);

struct ScatterEntry_14132c610 {
    FixedStr_14132c610 key;
    SmartPtr_14132c610 value;
    ScatterEntry_14132c610* next;

    __forceinline ScatterEntry_14132c610(ScatterEntry_14132c610* nextEntry, const FixedStr_14132c610& newKey, const SmartPtr_14132c610& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14132c610;
extern ScatterEntry_14132c610* FUN_14132e900(ScatterTable_14132c610* table, ScatterEntry_14132c610* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14132c610 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14132c610* sentinel;
    bool SetAt(ScatterEntry_14132c610* entries, uint32_t hash, const FixedStr_14132c610* key, const SmartPtr_14132c610* value);
};

// src: PC_PDB_2019 0x14132c610 (sibling 0x14016e920 is the BSFixedString-keyed table)
bool ScatterTable_14132c610::SetAt(ScatterEntry_14132c610* entries, uint32_t hash, const FixedStr_14132c610* key, const SmartPtr_14132c610* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_14132c610* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14132c610(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14132c610* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14132c610* freeEntry = FUN_14132e900(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_14132c610* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14132e470(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14132c610), entry, sizeof(ScatterEntry_14132c610));
                        home->next = freeEntry;
                        FUN_14132e470(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14132c610

// @f4 0x14132c7e0
namespace f4m_14132c7e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14132ea90(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14132c610(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14132c7e0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14132c610(table, table->entries, keyHash, key, value, extra)) {
        FUN_14132ea90(table);
    }
}
}   // namespace f4m_14132c7e0

// @f4 0x14132c8c0
namespace f4m_14132c8c0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902a8;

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
struct ScriptArrayCallbackImpl_0bc23d5b {
    explicit ScriptArrayCallbackImpl_0bc23d5b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d902a8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_0bc23d5b_ResetAlloc_14132c8c0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_0bc23d5b));
    function->impl = new (block) ScriptArrayCallbackImpl_0bc23d5b(*lambda);
}
}   // namespace f4m_14132c8c0

// @f4 0x14132c960
namespace f4m_14132c960 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d901e8;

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
struct ScriptArrayCallbackImpl_3786e970 {
    explicit ScriptArrayCallbackImpl_3786e970(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d901e8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3786e970_ResetAlloc_14132c960(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3786e970));
    function->impl = new (block) ScriptArrayCallbackImpl_3786e970(*lambda);
}
}   // namespace f4m_14132c960

// @f4 0x14132ca00
namespace f4m_14132ca00 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902e8;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_ce7b2ef8 {
    explicit ScriptArrayCallbackImpl_ce7b2ef8(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&DAT_142d902e8), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_ce7b2ef8_ResetAlloc_14132ca00(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_ce7b2ef8));
    function->impl = new (block) ScriptArrayCallbackImpl_ce7b2ef8(*lambda);
}
}   // namespace f4m_14132ca00

// @f4 0x14132caa0
namespace f4m_14132caa0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90268;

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
struct ScriptArrayCallbackImpl_fde5815b {
    explicit ScriptArrayCallbackImpl_fde5815b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90268), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_fde5815b_ResetAlloc_14132caa0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_fde5815b));
    function->impl = new (block) ScriptArrayCallbackImpl_fde5815b(*lambda);
}
}   // namespace f4m_14132caa0

// @f4 0x14132cb40
namespace f4m_14132cb40 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern const void* const DAT_142d90228[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

struct BSTThreadScrapSTLAllocator {
    BSTThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

struct InventoryEventBinding {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
};

struct InventoryEventImpl {
    const void* vtable;
    InventoryEventBinding binding;
    uint8_t pad30[0x10];
};

struct InventoryEventFunction {
    void* storage[3];
    InventoryEventImpl* impl;
};

// src: PC_PDB_2019 0x14132cb40
void FUN_14132cb40(InventoryEventFunction* self, const InventoryEventBinding& _Val, BSTThreadScrapSTLAllocator _Ax)
{
    BSTThreadScrapSTLAllocator allocator;
    InventoryEventImpl* result = 0;
    void* block = allocator.allocate(sizeof(InventoryEventImpl));
    if (block) {
        result = new (block) InventoryEventImpl;
        result->vtable = DAT_142d90228;
        result->binding = _Val;
    }
    self->impl = result;
}
}   // namespace f4m_14132cb40

// @f4 0x14132cc10
namespace f4m_14132cc10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d902a8;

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
struct ScriptArrayCallbackImpl_0bc23d5b {
    explicit ScriptArrayCallbackImpl_0bc23d5b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d902a8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_0bc23d5b_ResetAlloc_14132cc10(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_0bc23d5b));
    function->impl = new (block) ScriptArrayCallbackImpl_0bc23d5b(*lambda);
}
}   // namespace f4m_14132cc10

// @f4 0x14132ccb0
namespace f4m_14132ccb0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d901e8;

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
struct ScriptArrayCallbackImpl_3786e970 {
    explicit ScriptArrayCallbackImpl_3786e970(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d901e8), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3786e970_ResetAlloc_14132ccb0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3786e970));
    function->impl = new (block) ScriptArrayCallbackImpl_3786e970(*lambda);
}
}   // namespace f4m_14132ccb0

// @f4 0x14132cdf0
namespace f4m_14132cdf0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d90268;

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
struct ScriptArrayCallbackImpl_fde5815b {
    explicit ScriptArrayCallbackImpl_fde5815b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_142d90268), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_fde5815b_ResetAlloc_14132cdf0(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_fde5815b));
    function->impl = new (block) ScriptArrayCallbackImpl_fde5815b(*lambda);
}
}   // namespace f4m_14132cdf0
