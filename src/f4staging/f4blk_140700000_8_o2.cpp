// src/f4staging/f4blk_140700000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140708100
namespace f4m_140708100 {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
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

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString DAT_1458cd130;
extern const BSFixedString DAT_1458cd138;
extern const BSFixedString DAT_1458cd148;
extern const BSFixedString DAT_1458cd158;
extern const BSFixedString DAT_1458cd168;

// src: PC_PDB_2019 0x140708100
void UnitTestBGSProcedureTreeFactory()
{
    IProcedureTreeItem* pItem = CreateProcedureTreeItem(DAT_1458cd130);
    delete pItem;
    pItem = CreateProcedureTreeItem(DAT_1458cd138);
    delete pItem;
    pItem = CreateProcedureTreeItem(DAT_1458cd148);
    delete pItem;
    pItem = CreateProcedureTreeItem(DAT_1458cd158);
    delete pItem;
    pItem = CreateProcedureTreeItem(DAT_1458cd168);
    delete pItem;
}
}   // namespace f4m_140708100

// @f4 0x1407083f0
namespace f4m_1407083f0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1407083f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1407083f0

// @f4 0x140708470
namespace f4m_140708470 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140708470(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140708470

// @f4 0x140708500
namespace f4m_140708500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140708500(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140708500

// @f4 0x140708520
namespace f4m_140708520 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140708520(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140708520

// @f4 0x140708570
namespace f4m_140708570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140708570(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140708570

// @f4 0x1407085c0
namespace f4m_1407085c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407085c0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407085c0

// @f4 0x140708660
namespace f4m_140708660 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140708660(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140708660

// @f4 0x1407086a0
namespace f4m_1407086a0 {
void FUN_1400115b0(void* apArg1);

int FUN_1407086a0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1407086a0

// @f4 0x1407086e0
namespace f4m_1407086e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1407086e0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1407086e0

// @f4 0x140708710
namespace f4m_140708710 {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool FUN_141b10f40(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void FUN_140708710(PointerArray* array, uint32_t additionalCount)
{
    uint32_t requested = array->size + additionalCount;
    if (requested > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, sizeof(void*));
    }
}
}   // namespace f4m_140708710

// @f4 0x140708820
namespace f4m_140708820 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride10FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 4 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140708820

// @f4 0x140708870
namespace f4m_140708870 {
class IProcedureTreeExecState;

class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(this->data)[auiIndex];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& arLeft, const T& arRight) const {
        if (arLeft.iIndex > arRight.iIndex) {
            return 1;
        }
        if (arRight.iIndex <= arLeft.iIndex) {
            return 0;
        }
        return -1;
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    unsigned int uiFound = 0xFFFFFFFFu;
    if (arArray.size == 0) {
        uiFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<unsigned int>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<unsigned int>(iLow);
        }
    }
    return uiFound;
}

// src: PC_PDB_2019 0x140708870
template unsigned int FindFirstGreaterEqualSorted<
    BGSProcedureTreeSimultaneousExecState::ChildInfo,
    ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>,
    BSTArrayHeapAllocator,
    BGSProcedureTreeSimultaneousExecState::ChildInfo>(
    const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray,
    const BGSProcedureTreeSimultaneousExecState::ChildInfo& arValue,
    const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor);
}   // namespace f4m_140708870

// @f4 0x1407088f0
namespace f4m_1407088f0 {
class IProcedureTreeExecState;
class BGSProcedureTreeSimultaneousExecState
{
public:
    struct ChildInfo
    {
        bool operator>(const ChildInfo& arOther) const { return iIndex > arOther.iIndex; }
        unsigned int iIndex;
        IProcedureTreeExecState* pExecState;
    };
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x1407088f0
template <>
unsigned int FindFirstGreaterEqualSorted<BGSProcedureTreeSimultaneousExecState::ChildInfo, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>, BSTArrayHeapAllocator, BGSProcedureTreeSimultaneousExecState::ChildInfo>(const BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>& arArray, const BGSProcedureTreeSimultaneousExecState::ChildInfo& arKey, const ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_1407088f0

// @f4 0x140708990
namespace f4m_140708990 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_140708990(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_140708990

// @f4 0x140708a10
namespace f4m_140708a10 {
class SortedArray;
struct ArrayEntry;

extern int32_t FUN_140708870(const SortedArray* entries, const ArrayEntry& entry);
extern void FUN_140708ff0(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_140708a10(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FUN_140708870(entries, entry);
    if (index != -1)
        FUN_140708ff0(entries, index, entry);
    return index;
}
}   // namespace f4m_140708a10

// @f4 0x140708a50
namespace f4m_140708a50 {
class IProcedureTreeExecState;
class BGSProcedureTreeSimultaneousExecState {
public:
    struct ChildInfo {
        unsigned iIndex;
        IProcedureTreeExecState* pExecState;
        bool operator>(const ChildInfo& other) const { return iIndex > other.iIndex; }
    };
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void FUN_140708ff0(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140708a50
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.FUN_140708ff0(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>&, const BGSProcedureTreeSimultaneousExecState::ChildInfo&);
}   // namespace f4m_140708a50

// @f4 0x140708af0
namespace f4m_140708af0 {
struct Condition;
struct ProcedureDispatch;
struct ConditionList {
    Condition* first;
};

extern const ProcedureDispatch DAT_142cef788;
extern const ProcedureDispatch DAT_142cf96e8;

ConditionList* FUN_14072aa00(ConditionList* conditions);

struct TypedProcedureItem {
    const ProcedureDispatch* dispatch;
    ConditionList conditions;

    TypedProcedureItem* FUN_140708af0();
};

TypedProcedureItem* TypedProcedureItem::FUN_140708af0()
{
    dispatch = &DAT_142cef788;
    FUN_14072aa00(&conditions);
    dispatch = &DAT_142cf96e8;
    return this;
}
}   // namespace f4m_140708af0

// @f4 0x140708b50
namespace f4m_140708b50 {
// Object with the vtable pointer at 0 and a stored member at 0x8.
struct ImplObject {
    void* vtable;
    char storage_0008;
};

extern char DAT_142cef788;
extern char DAT_142cef648;
void FUN_14072aa20(void* storage);

// Destroys the stored member, then leaves the object with the base vtable.
void FUN_140708b50(ImplObject* object) {
    object->vtable = &DAT_142cef788;
    FUN_14072aa20(&object->storage_0008);
    object->vtable = &DAT_142cef648;
}
}   // namespace f4m_140708b50

// @f4 0x140708c50
namespace f4m_140708c50 {
extern const void* const DAT_142cef788[];
void FUN_14072aa20(void* subobject);
extern const void* const DAT_142cef648[];
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BGSTypedItemOfBGSProcedureTreeProcedure; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSTypedItemOfBGSProcedureTreeProcedure(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cef788;
    FUN_14072aa20(static_cast<unsigned char*>(object) + 8);
    *static_cast<const void* const**>(object) = DAT_142cef648;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140708c50

// @f4 0x140708cc0
namespace f4m_140708cc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cef648[];
extern unsigned char DAT_142cef788[];
extern unsigned char DAT_142cf9788[];
extern unsigned char DAT_1438cc980[];
void* FUN_14072aa20(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140708cc0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cf9788;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    apArg1->m0 = DAT_142cef788;
    FUN_14072aa20(&apArg1->m8);
    apArg1->m0 = DAT_142cef648;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140708cc0

// @f4 0x140708d50
namespace f4m_140708d50 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_140708d50(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_140708d50

// @f4 0x140708db0
namespace f4m_140708db0 {
class BGSProcedureTreeProcedure;

bool FUN_140708db0(const BGSProcedureTreeProcedure*)
{
    return true;
}
}   // namespace f4m_140708db0

// @f4 0x140708dc0
namespace f4m_140708dc0 {
struct Entry
{
    uint32_t first;
    uint8_t unknown004[4];
    uint64_t second;
};

struct Container
{
    Entry* entries;
};

void FUN_140708dc0(Container* container, uint32_t index, uint32_t count)
{
    Entry* entry = &container->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != nullptr)
        {
            entry->first = 0;
            entry->second = 0;
        }
        ++entry;
    }
}
}   // namespace f4m_140708dc0

// @f4 0x140708df0
namespace f4m_140708df0 {
class BSFixedString;
class FactoryManager_140708df0;

class FactoryCreator_140708df0
{
public:
    virtual ~FactoryCreator_140708df0();
    virtual void* Create();
};

FactoryManager_140708df0* FUN_1406bf210();
FactoryCreator_140708df0* FUN_140708f40(FactoryManager_140708df0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140708df0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140708df0* creator = FUN_140708f40(FUN_1406bf210(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140708df0

// @f4 0x140708e40
namespace f4m_140708e40 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_140708e40(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140708e40

// @f4 0x140708ea0
namespace f4m_140708ea0 {
// A node of the bucket chains: a 64-bit key, a 64-bit value, and the next node.
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

// The table the lookup runs on.  The fields are the ones the listing reaches.
struct HashTable
{
    uint8_t unk00[4];
    uint32_t count;      // +0x04
    uint8_t unk08[8];
    HashNode* end;       // +0x10
    uint8_t unk18[0x300];
    HashNode* data;      // +0x318
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

bool FUN_140708ea0(HashTable* table, const uint64_t* key, uint64_t* result)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashNode* found = 0;
    HashNode* data = table->data;
    if (data)
    {
        size_t mask = table->count - 1;
        HashNode* entry = &data[hash & mask];
        if (entry && entry->next)
        {
            uint64_t want = *key;
            do
            {
                if (entry->key == want)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *result = found->value;
    return ok;
}
}   // namespace f4m_140708ea0

// @f4 0x140708f40
namespace f4m_140708f40 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140708f40 { uint64_t key; void* value; Entry_140708f40* next; };

struct Table_140708f40 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140708f40* sentinel;
    uint8_t pad18[0x300];
    Entry_140708f40* entries;

    __forceinline Entry_140708f40* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_140708f40* result = 0;
        if (entries) {
            Entry_140708f40* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140708f40 {
    uint8_t pad0[0x8];
    Table_140708f40 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140708f40(Owner_140708f40* table, const uint64_t& key)
{
    void* value = 0;
    Entry_140708f40* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140708f40

// @f4 0x140708ff0
namespace f4m_140708ff0 {
// FUN_140708ff0: inserts a 16-byte element at a given index of an engine array.
// src: RTTI (?$BSTArrayAllocatorFunctor@VBSTArrayHeapAllocator@@@@6B@)

struct ArrayElement {
    void* first;
    void* second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140708ff0(ElementArray* array, uint32_t index, const ArrayElement& value)
{
    void* data = array->allocator.data;
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = FUN_141b10e10(&array->base, &functor, data, capacity, index, sizeof(ArrayElement));
    if (inserted) {
        ArrayElement* slot = static_cast<ArrayElement*>(array->allocator.data) + index;
        if (slot)
            *slot = value;
    }
    return inserted;
}
}   // namespace f4m_140708ff0
