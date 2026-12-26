// src/f4staging/f4blk_1410c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1410c7030
namespace f4m_1410c7030 {
class CombatBehaviorThread;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace TupleUtils
{
    template <class T1, class T2>
    struct FirstObjectSortingFunctor
    {
        int operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
        {
            if (a.first > b.first)
                return 1;
            if (b.first > a.first)
                return -1;
            return 0;
        }
    };
}

typedef BSTTuple<unsigned int, CombatBehaviorThread* > KnowledgeTuple;
typedef TupleUtils::FirstObjectSortingFunctor<unsigned int, CombatBehaviorThread* > KnowledgeFunctor;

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

// src: PC_PDB_2019 0x1410c7030
template <>
unsigned int FindFirstGreaterEqualSorted<KnowledgeTuple, KnowledgeFunctor, BSTArrayHeapAllocator, KnowledgeTuple>(const BSTArray<KnowledgeTuple, BSTArrayHeapAllocator>& arArray, const KnowledgeTuple& arKey, const KnowledgeFunctor& arFunctor, bool& arbFoundExact)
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
}   // namespace f4m_1410c7030

// @f4 0x1410c70d0
namespace f4m_1410c70d0 {
struct Entry_1410c70d0 {
    uint64_t a;
    uint64_t b;
};

struct Arr_1410c70d0 {
    Entry_1410c70d0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

bool FUN_1410c70d0(Arr_1410c70d0* arr, const uint64_t* key) {
    uint32_t size = arr->base.size;
    int32_t idx = -1;
    for (uint32_t i = 0; i < size && idx == -1; ++i) {
        if (*key == arr->data[i].b) {
            idx = (int32_t)i;
        }
    }
    if (idx != -1) {
        if (arr->base.size == 1) {
            if (arr->data) {
                arr->base.size = 0;
            }
        } else {
            arr->base.MoveItems(arr->data, (uint32_t)idx, (uint32_t)idx + 1, arr->base.size - (uint32_t)idx - 1, sizeof(Entry_1410c70d0));
            arr->base.size--;
        }
    }
    return idx != -1;
}
}   // namespace f4m_1410c70d0

// @f4 0x1410c7170
namespace f4m_1410c7170 {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FUN_1410c6fb0(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void FUN_1410c73d0(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t FUN_1410c7170(SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_1410c6fb0(entries, entry, compare);
    if (index != -1)
        FUN_1410c73d0(entries, index, entry);
    return index;
}
}   // namespace f4m_1410c7170

// @f4 0x1410c71b0
namespace f4m_1410c71b0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1410c71b0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1410c71b0

// @f4 0x1410c71d0
namespace f4m_1410c71d0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1410c71d0: construct the array allocator and base, then return it.
void* FUN_1410c71d0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410c71d0

// @f4 0x1410c7240
namespace f4m_1410c7240 {
struct BSTTupleUintCombatBehaviorThread;  // BSTTuple<uint,CombatBehaviorThread*>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,CombatBehaviorThread*>, BSTArrayHeapAllocator>
struct BSTTupleUintCombatBehaviorThreadArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1410c7240();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintCombatBehaviorThreadArray::FUN_1410c7240()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1410c7240

// @f4 0x1410c72d0
namespace f4m_1410c72d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorResource;

void FUN_1410c58a0(CombatBehaviorResource* object);  // CombatBehaviorResource's destructor

// src: RTTI (slot 0 of CombatBehaviorResource's vtable, .?AVCombatBehaviorResource@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorResource* object, unsigned int flags)
{
    FUN_1410c58a0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410c72d0

// @f4 0x1410c7330
namespace f4m_1410c7330 {
struct BSTTupleUintCombatBehaviorThread;  // BSTTuple<uint,CombatBehaviorThread*>

// BSTArray<BSTTuple<uint,CombatBehaviorThread*>, BSTArrayHeapAllocator>
struct BSTTupleUintCombatBehaviorThreadArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintCombatBehaviorThreadArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<uint,CombatBehaviorThread*>) */);
}
}   // namespace f4m_1410c7330

// @f4 0x1410c7370
namespace f4m_1410c7370 {
struct BSTTupleUintCombatBehaviorThread;  // BSTTuple<uint,CombatBehaviorThread*>

// BSTArray<BSTTuple<uint,CombatBehaviorThread*>, BSTArrayHeapAllocator>
struct BSTTupleUintCombatBehaviorThreadArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintCombatBehaviorThreadArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1410c7370

// @f4 0x1410c73d0
namespace f4m_1410c73d0 {
struct Item16_1410c73d0
{
    uint32_t unk00;             
    uint32_t unk04;             
    uint64_t unk08;             
};

struct HeapPointerArray_1410c73d0 : BSTArrayHeapAllocator
{
    BSTArrayBase count;         
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool FUN_1410c73d0(HeapPointerArray_1410c73d0* array, uint32_t position, const Item16_1410c73d0* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    bool inserted = FUN_141b10e10(&array->count, allocator, static_cast<void**>(array->data),
                                  array->capacity, position, sizeof(Item16_1410c73d0));
    if (inserted)
    {
        Item16_1410c73d0* slot = static_cast<Item16_1410c73d0*>(array->data) + position;
        if (slot != 0)
        {
            slot->unk00 = value->unk00;
            slot->unk08 = value->unk08;
        }
    }
    return inserted;
}
}   // namespace f4m_1410c73d0

// @f4 0x1410c7450
namespace f4m_1410c7450 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1410c7450(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_1410c7450(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_1410c7450

// @f4 0x1410c7490
namespace f4m_1410c7490 {
struct BSTTupleUintCombatBehaviorThread;  // BSTTuple<uint,CombatBehaviorThread*>

// BSTArray<BSTTuple<uint,CombatBehaviorThread*>, BSTArrayHeapAllocator>
struct BSTTupleUintCombatBehaviorThreadArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintCombatBehaviorThreadArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<uint,CombatBehaviorThread*>) */);
}
}   // namespace f4m_1410c7490

// @f4 0x1410c7500
namespace f4m_1410c7500 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void FUN_1410c7500(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1410c7500

// @f4 0x1410c7570
namespace f4m_1410c7570 {
// The same machine code as BSTArray<BSTTuple<BGSKeyword*,bool>,BSTArrayHeapAllocator>::SetSize(uint) (0x1400dd3a0); the declarations below are named after that copy's types.

struct BSTTupleBGSKeywordBool;  // BSTTuple<BGSKeyword*,bool>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool FUN_1410c7570(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSKeywordBoolArray::FUN_1410c7570(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSKeyword*,bool>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1410c7570

// @f4 0x1410c7670
namespace f4m_1410c7670 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c7670(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c7670

// @f4 0x1410c76c0
namespace f4m_1410c76c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c76c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410c76c0

// @f4 0x1410c7710
namespace f4m_1410c7710 {
class CombatBehaviorTreeNode;
class CombatBehaviorController;

void FUN_141b10d00(BSTArrayBase* apArray);     // BSTArrayBase::BSTArrayBase

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray()
    {
        this->capacity = 0x80000000;
        FUN_141b10d00(this);
    }
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

class CombatBehaviorStack {
public:
    CombatBehaviorStack() : pBuffer(0), uiSize(0) {}

    void* pBuffer;
    uint64_t uiSize;
};

template <class T>
class CombatFlagsT {
public:
    CombatFlagsT() : iFlags(0) {}

    T iFlags;
};

class CombatBehaviorController {
public:
    uint8_t ResourceMap[0x30];
    uint8_t ThreadArray[0x18];
    uint8_t CurrentThreadStack[0x18];
    class CombatBehaviorThread* pDefaultThread;     // 0x60
    void* pCombatController;                        // 0x68
    uint32_t uiNextThreadID;                        // 0x70

    uint32_t GetNextThreadID() { return uiNextThreadID++; }
};

class CombatBehaviorThread {
public:
    enum STATUS { STATUS_NONE = 0 };
    enum STATE { STATE_NONE = 0, STATE_READY = 2 };

    struct ObjectPtr {
        ObjectPtr() : pObject(0), uiType(0) {}

        void* pObject;
        uint32_t uiType;
    };

    CombatBehaviorThread(CombatBehaviorController* apController, CombatBehaviorThread* apParentThread);
    void AddChildThread(CombatBehaviorThread* apThread);

    CombatBehaviorStack Stack;                                                      // 0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;    // 0x010
    uint32_t uiStackPosition;                                                       // 0x120
    ObjectPtr ContextPtr;                                                           // 0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // 0x140
    STATUS eStatus;                                                                 // 0x148
    STATE eState;                                                                   // 0x14c
    CombatFlagsT<int> Flags;                                                        // 0x150
    uint32_t uiThreadID;                                                            // 0x154
    CombatBehaviorController* pController;                                          // 0x158
    CombatBehaviorThread* pParentThread;                                            // 0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // 0x168
};

// src: PC_PDB_2019 0x1410c7710
CombatBehaviorThread::CombatBehaviorThread(CombatBehaviorController* apController, CombatBehaviorThread* apParentThread)
    : uiStackPosition(0),
      pCurrentNode(0),
      pPreviousNode(0),
      eStatus(STATUS_NONE),
      eState(STATE_READY),
      pController(apController),
      pParentThread(apParentThread)
{
    uiThreadID = apController->GetNextThreadID();
    if (pParentThread) {
        pParentThread->AddChildThread(this);
        ContextPtr = pParentThread->ContextPtr;
    }
}
}   // namespace f4m_1410c7710

// @f4 0x1410c7810
namespace f4m_1410c7810 {
// src: PC_PDB_2019 0x1410c7810
// Small arrays keep their elements inline when bit 31 of the capacity is set;
// otherwise the field at +8 is a pointer to the heap block.  src: RTTI
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlags;
    uint32_t reserved;
    union {
        void* heapData;
        uint8_t inlineData[32];
    };
};

// src: RTTI
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
};

// src: RTTI
template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    void Remove(uint32_t index, uint32_t count);

    BSTArrayBase base;
};

class CombatBehaviorStack {
public:
    void* data;
    uint8_t rest[8];
};

class FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    uint8_t remainingInline[0xE0];
    BSTArrayBase base;
    uint8_t padding[4];
};

class CombatBehaviorController;

// src: PC_PDB_2019 0x1410c7810
class CombatBehaviorThread {
public:
    ~CombatBehaviorThread();

    CombatBehaviorStack Stack;
    FrameArray StackFrameArray;
    uint32_t uiStackPosition;
    uint8_t gap[0x34];
    CombatBehaviorController* pController;
    CombatBehaviorThread* pParentThread;
    BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32> > ChildThreadArray;
};

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    void Deallocate(void* block, bool freeImmediately);
};

struct MemoryManagerInit : MemoryManager {
    static void Init(char* buffer, uint32_t* fence) { UpdateInitState(buffer, fence); }
};

extern "C" {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b10fc0(void* base);
}

CombatBehaviorThread::~CombatBehaviorThread()
{
    CombatBehaviorThread* parent = pParentThread;
    if (parent) {
        BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32> >& children = parent->ChildThreadArray;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < children.base.size && index == 0xFFFFFFFFu; ++i) {
            CombatBehaviorThread** elements = (children.capacityAndFlags & 0x80000000u)
                ? reinterpret_cast<CombatBehaviorThread**>(children.inlineData)
                : reinterpret_cast<CombatBehaviorThread**>(children.heapData);
            if (elements[i] == this)
                index = i;
        }
        if (index != 0xFFFFFFFFu)
            children.Remove(index, 1);
    }

    BSTArray<CombatBehaviorThread*, BSTSmallArrayHeapAllocator<32> >& children = ChildThreadArray;
    if ((children.capacityAndFlags & 0x80000000u) ? children.inlineData
                                                   : children.heapData) {
        children.Deallocate();
        children.base.size = 0;
    }
    FUN_141b10fc0(&children.base);

    FrameArray& frames = this->StackFrameArray;
    if ((frames.allocator.capacityAndFlags & 0x80000000u) ? frames.allocator.inlineData
                                                           : frames.allocator.heapData) {
        frames.allocator.Deallocate();
        frames.base.size = 0;
    }
    FUN_141b10fc0(&frames.base);

    void* stack = Stack.data;
    if (DAT_1438cce00 != 2)
        MemoryManagerInit::Init(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(stack, false);
}
}   // namespace f4m_1410c7810

// @f4 0x1410c7930
namespace f4m_1410c7930 {
// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    void FUN_140d06d40(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);
};

// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    T* GetData() const { return (this->m_capacity & 0x80000000) != 0 ? (T*)this->m_local : (T*)this->m_heap; }
    T& operator[](uint32_t index) const { return GetData()[index]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;
    virtual void vf08();
    virtual void vf09();
    // src: reasoned name (slot 10, updates the context object the node keeps on the thread's stack)
    virtual void UpdateContext(CombatBehaviorThread* thread, void* context) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 (CombatBehaviorStack)
class CombatBehaviorStack
{
public:
    // src: reasoned name (the stack's memory block)
    char* pBuffer;              // 00
    uint8_t pad08[0x0c - 0x08];
    // src: reasoned name (used size of the stack)
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    // src: PC_PDB_2019 (CombatBehaviorThread::ObjectPtr)
    struct ObjectPtr
    {
        // src: reasoned name (the thread whose stack holds the object)
        CombatBehaviorThread* pThread;      // 00
        // src: reasoned name (the stack frame of the object)
        uint32_t uiFrame;                   // 08

        // src: reasoned name (the node that owns the object)
        const CombatBehaviorTreeNode* GetNode() const { return pThread->StackFrameArray[uiFrame].first; }
        // src: reasoned name (the object's memory on the thread's stack)
        void* GetObject() const { return pThread->Stack.pBuffer + pThread->StackFrameArray[uiFrame].second; }
    };

    bool StartUpdate();

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    ObjectPtr ContextPtr;                                                       // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                   // 168
};

// src: PC_PDB_2019 0x1410c7930
bool CombatBehaviorThread::StartUpdate()
{
    const bool update = (Flags.m_flags & 3) == 0;
    Flags.ClearFlag(2);
    CombatBehaviorThread* context = ContextPtr.pThread;
    if (update && context && !context->Flags.IsFlagSet(2) && context->eStatus != 2) {
        ContextPtr.GetNode()->UpdateContext(context, ContextPtr.GetObject());
        context->Flags.m_flags |= context->eStatus == 2 ? 0xc : 4;
    }
    return update;
}
}   // namespace f4m_1410c7930

// @f4 0x1410c79f0
namespace f4m_1410c79f0 {
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BSFixedString;
class CombatBehaviorController;


enum MEM_CONTEXT
{
    MC_AI_COMBAT = 0x71
};



extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;


class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = memContext;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};


template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& arFirst, const TSecond& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOther) : First(arOther.First), Second(arOther.Second) {}
    BSTTuple& operator=(const BSTTuple& arOther)
    {
        First = arOther.First;
        Second = arOther.Second;
        return *this;
    }

    TFirst First;    
    TSecond Second;  
};



class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};


template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};



template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int QSize() const { return size; }

    void RemoveLast() { --size; }
    bool QEmpty() const { return size == 0; }   // src: reasoned
    T& QLast() { return (*this)[size - 1]; }   // src: reasoned

    template <class TFirst, class TSecond>
    unsigned int Add(TFirst aP0, TSecond aP1);
};


template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};


class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;     
    unsigned int uiBufferSize;  
    unsigned int uiSize;        
};

class CombatBehaviorThread;


class CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode();

    virtual ~CombatBehaviorTreeNode();
    virtual const BSFixedString& GetName() const;
    virtual void Enter(CombatBehaviorThread*) const;
    virtual void Exit(CombatBehaviorThread*) const;
    virtual void Update(CombatBehaviorThread* apThread) const;
    virtual void Abort(CombatBehaviorThread* apThread) const;
    virtual void SaveGame(CombatBehaviorThread*, BGSSaveFormBuffer*) const;
    virtual void LoadGame(CombatBehaviorThread*, BGSLoadFormBuffer*) const;
    virtual bool Validate(const CombatBehaviorTreeNode*) const;
    virtual const BSFixedString& GetType() const = 0;

    uint8_t unknown008[0x20];
};


template <class T>
class CombatFlagsT
{
public:
    bool Check(int aFlags) const { return (Flags & aFlags) != 0; }

    T Flags;  
};



class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;   
        unsigned int uiStackIndex;       
    };

    enum STATUS
    {
        NORMAL = 0,
        FAILED = 1,
        ABORTED = 2,
        STATUS_COUNT = 3
    };

    enum STATE
    {
        ASCENDING = 0,
        UPDATING = 1,
        DESCENDING = 2,
        RESTARTING = 3
    };

    enum FLAGS
    {
        PAUSED = 1,
        SUSPENDED = 2,
        CONTEXT_UPDATED = 4,
        CONTEXT_ABORTED = 8
    };

    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }

    bool Update() throw();
    void Ascend();
    void Resume();

    CombatBehaviorStack Stack;                                                     
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16> StackFrameArray;  
    unsigned int uiStackPosition;                                                  
    uint32_t unknown124;                                                           
    ObjectPtr ContextPtr;                                                          
    const CombatBehaviorTreeNode* pCurrentNode;                                    
    const CombatBehaviorTreeNode* pPreviousNode;                                   
    STATUS eStatus;                                                                
    STATE eState;                                                                  
    CombatFlagsT<int> Flags;                                                       
    unsigned int uiThreadID;                                                       
    CombatBehaviorController* pController;                                         
    CombatBehaviorThread* pParentThread;                                           
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                      
};


// src: PC_PDB_2019 0x1410c79f0
bool CombatBehaviorThread::Update() throw()
{
    AutoMemContext memContext(MC_AI_COMBAT, false, __FILE__, __LINE__);

    if (eState == DESCENDING && eStatus != ABORTED)
    {
        uiStackPosition = Stack.uiSize;
        StackFrameArray.Add(pCurrentNode, uiStackPosition);
        eState = UPDATING;
        pCurrentNode->Enter(this);
    }

    if (eState == UPDATING && !QFlag(PAUSED | SUSPENDED))
    {
        if (eStatus != ABORTED)
            pCurrentNode->Update(this);
        else
            pCurrentNode->Abort(this);
    }

    bool bRestarting = eState == RESTARTING;

    if (eState == ASCENDING || bRestarting)
    {
        eState = UPDATING;
        pPreviousNode->Exit(this);

        StackFrameArray.RemoveLast();
        uiStackPosition = !StackFrameArray.QEmpty() ? StackFrameArray.QLast().Second : 0;

        if (bRestarting)
        {
            const CombatBehaviorTreeNode* pRestartNode = pPreviousNode;
            eState = DESCENDING;
            pPreviousNode = pCurrentNode;
            pCurrentNode = pRestartNode;
        }
    }
    else if (eState == DESCENDING && eStatus == ABORTED)
    {
        Ascend();
        eState = UPDATING;
    }
    else if (eState == UPDATING)
    {
        pPreviousNode = pCurrentNode;
    }

    if (StackFrameArray.QSize() == 0 && !bRestarting)
    {
        pCurrentNode = 0;
        if (pParentThread)
            pParentThread->Resume();
    }

    return pCurrentNode == pPreviousNode || pCurrentNode == 0 || bRestarting;
}
}   // namespace f4m_1410c79f0

// @f4 0x1410c7be0
namespace f4m_1410c7be0 {
void FUN_1410c7be0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
    if (!(value1 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x140) = value1;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
        *reinterpret_cast<uint32_t*>(arg1 + 0x14c) = 0;
        *reinterpret_cast<uint64_t*>(arg1 + 0x138) = value3;
    }
}
}   // namespace f4m_1410c7be0

// @f4 0x1410c7c10
namespace f4m_1410c7c10 {
struct Object;

struct Object
{
	char pad00[0x138];
	unsigned __int64 u138;
	unsigned __int64 u140;
	char pad148[0x4];
	unsigned int u14c;
};



void FUN_1410c7c10(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u138;
	apThis->u14c = 0;
	apThis->u138 = auiArg1;
	apThis->u140 = v0;
}
}   // namespace f4m_1410c7c10

// @f4 0x1410c7c40
namespace f4m_1410c7c40 {
struct FUN_1410c7c40_Struct {
    uint8_t unk00[0x138];
    void* unk138;
    void* unk140;
    uint32_t unk148;
    uint32_t unk14c;
};

extern "C" void FUN_1410c7c40(FUN_1410c7c40_Struct* self, uint32_t index)
{
    void* p = self->unk138;

    if (p != nullptr)
    {
        self->unk140 = p;
        void** array = *reinterpret_cast<void***>(reinterpret_cast<uintptr_t>(p) + 0x18);
        self->unk138 = array[index];
        self->unk14c = 2;
    }
}
}   // namespace f4m_1410c7c40

// @f4 0x1410c7c80
namespace f4m_1410c7c80 {
struct Object;

struct Object
{
	char pad00[0x138];
	unsigned __int64 u138;
	unsigned __int64 u140;
	char pad148[0x4];
	unsigned int u14c;
};



void FUN_1410c7c80(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u138;
	apThis->u14c = 2;
	apThis->u138 = auiArg1;
	apThis->u140 = v0;
}
}   // namespace f4m_1410c7c80

// @f4 0x1410c7cb0
namespace f4m_1410c7cb0 {
struct FUN_1410c7cb0_Struct {
    uint8_t unk000[0x138];
    void* unk138;
    void* unk140;
    uint8_t unk148[0x4];
    uint32_t unk14c;
};

extern "C" void FUN_1410c7cb0(FUN_1410c7cb0_Struct* self)
{
    void* p = self->unk138;
    if (p != nullptr) {
        self->unk140 = p;
        void* next = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10);
        self->unk14c = 0;
        self->unk138 = next;
    }
    self->unk14c = 3;
}
}   // namespace f4m_1410c7cb0

// @f4 0x1410c7cf0
namespace f4m_1410c7cf0 {
struct TargetStruct
{
    uint8_t unk00[0x138];
    void* unk138;
    uint64_t unk140;
};

struct CompareStruct
{
    uint8_t unk00[0x10];
    uint64_t unk10;
};

extern "C" bool FUN_1410c7cf0(TargetStruct* self)
{
    CompareStruct* comp = (CompareStruct*)self->unk138;
    if (comp != nullptr)
    {
        if (comp->unk10 == self->unk140)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_1410c7cf0

// @f4 0x1410c7d20
namespace f4m_1410c7d20 {
struct Object;
struct Type1_140;

struct Object
{
	char pad00[0x138];
	unsigned __int64 u138;
	Type1_140* p140;
};

struct Type1_140
{
	char pad00[0x10];
	unsigned __int64 u10;
};



unsigned char FUN_1410c7d20(Object* apThis)
{
	unsigned __int64 v0 = apThis->u138;
	if (v0)
	{
	Type1_140* v1 = apThis->p140;
	if (v1)
	{
	if (v0 == v1->u10)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_1410c7d20

// @f4 0x1410c7d50
namespace f4m_1410c7d50 {
struct Node
{
    uint8_t unknown000[0x160];
    Node* unknown160;
};

bool FUN_1410c7d50(Node* object, Node* target)
{
    Node* current = object->unknown160;
    if (current != 0)
    {
        do
        {
            if (current == target)
                break;
            current = current->unknown160;
        } while (current != 0);
    }
    return current == target;
}
}   // namespace f4m_1410c7d50

// @f4 0x1410c7d80
namespace f4m_1410c7d80 {
inline bool HasBehaviorAncestor(const void *node, const void *ancestor) {
  const uint8_t *current = *reinterpret_cast<const uint8_t *const *>(
      static_cast<const uint8_t *>(node) + 0x160);
  while (current && current != ancestor)
    current = *reinterpret_cast<const uint8_t *const *>(current + 0x160);
  return current == ancestor;
}

// src: reasoned relation between behavior nodes and their ancestor chains.
bool AreBehaviorNodesRelated(const void *first, const void *second) {
  if (second == first || HasBehaviorAncestor(first, second) ||
      HasBehaviorAncestor(second, first))
    return true;
  return false;
}
}   // namespace f4m_1410c7d80

// @f4 0x1410c7de0
namespace f4m_1410c7de0 {
// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    void FUN_140d06d40(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);
};

// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 (CombatBehaviorStack)
class CombatBehaviorStack
{
public:
    uint8_t pad00[0x0c];
    // src: reasoned name (used size of the stack)
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void Resume();

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    uint8_t ChildThreadArray[0x198 - 0x168];                                    // 168
};

// src: PC_PDB_2019 0x1410c7de0
void CombatBehaviorThread::Resume()
{
    if (Flags.IsFlagSet(0) || DAT_146a8c8f0 != this) {
        Flags.ClearFlag(0);
        if (!Flags.IsFlagSet(1))
            pController->QueueThread(this);
    }
}
}   // namespace f4m_1410c7de0

// @f4 0x1410c7e40
namespace f4m_1410c7e40 {
uint64_t FUN_1410bff20(uint64_t, uint64_t);
uint64_t FUN_1410c8190();

extern __declspec(thread) uint64_t DAT_146a8c8f0;

void FUN_1410c7e40(uint64_t arg1)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x148);
    if (!(value61 == 2)) {
        FUN_1410c8190();
    }
    const uint8_t value231 = *reinterpret_cast<const uint8_t*>(arg1 + 0x150);
    if (!((value231 & 1) != 0)) {
        const uint64_t value561 = DAT_146a8c8f0;
        if (!(value561 == arg1)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x150) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x150) & 0xfffffffeu);
            const uint32_t value691 = *reinterpret_cast<const uint32_t*>(arg1 + 0x150);
            if (!((static_cast<uint8_t>((value691 >> 1)) & 1) != 0)) {
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(arg1 + 0x158);
                FUN_1410bff20(value811, arg1);
            }
        }
    } else {
        *reinterpret_cast<uint32_t*>(arg1 + 0x150) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x150) & 0xfffffffeu);
        const uint32_t value691 = *reinterpret_cast<const uint32_t*>(arg1 + 0x150);
        if (!((static_cast<uint8_t>((value691 >> 1)) & 1) != 0)) {
            const uint64_t value811 = *reinterpret_cast<const uint64_t*>(arg1 + 0x158);
            FUN_1410bff20(value811, arg1);
        }
    }
}
}   // namespace f4m_1410c7e40

// @f4 0x1410c7ec0
namespace f4m_1410c7ec0 {
struct Node {
    char pad[0x150]; unsigned int flags; char pad2[0x14];
    unsigned int childFlags; char pad3[4]; union { Node** heap; Node* local[4]; }; unsigned int childCount;
    void FUN_1410c7ec0();
};
void Node::FUN_1410c7ec0() {
    flags |= 2;
    for (unsigned int i = 0; i < childCount; ++i) {
        Node** d = (childFlags & 0x80000000) ? local : heap;
        d[i]->FUN_1410c7ec0();
    }
}
}   // namespace f4m_1410c7ec0

// @f4 0x1410c7f30
namespace f4m_1410c7f30 {
// src: PC_PDB_2019 (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    void FUN_140d06d40(BSFixedString& string);     // loads a pooled string

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormData)
class BGSLoadFormData
{
public:
    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

// src: symbol map (SaveGameWarning)
void SaveGameWarning(const char* format, ...);

// src: symbol map (BSTSmallArrayHeapAllocator<N>); the local buffer is used while bit 31 of the capacity word is set
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t m_capacity;        // 00
    union {
        void* m_heap;
        uint8_t m_local[N];
    };                          // 08
};

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);
};

// src: symbol map (BSTSmallArray<T, N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    T* GetData() const { return (this->m_capacity & 0x80000000) != 0 ? (T*)this->m_local : (T*)this->m_heap; }
    T& operator[](uint32_t index) const { return GetData()[index]; }
};

// src: symbol map (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: symbol map (CombatFlagsT<T>)
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (bit index test)
    bool IsFlagSet(uint32_t bit) const { return (m_flags & (1 << bit)) != 0; }
    // src: reasoned name
    void ClearFlag(uint32_t bit) { m_flags &= ~(1 << bit); }

    T m_flags;
};

class CombatBehaviorThread;

// src: RTTI (CombatBehaviorTreeNode)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    // src: reasoned name (slot 7, loads the node's state for the thread)
    virtual void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer) const;

    CombatBehaviorTreeNode* FindChild(const BSFixedString& name) const;

    BSFixedString Name;                 // 08
    CombatBehaviorTreeNode* pParent;    // 10
};

// src: symbol map (CombatBehaviorTreeManager)
class CombatBehaviorTreeManager
{
public:
    CombatBehaviorTreeNode* FindRootNode(const BSFixedString& name) const;
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: symbol map (CombatBehaviorController)
class CombatBehaviorController
{
public:
    void QueueThread(CombatBehaviorThread* thread);
    void RemoveThread(CombatBehaviorThread* thread);
};

// the TLS slot that holds the behavior thread being loaded or run (real name unknown)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 (CombatBehaviorStack)
class CombatBehaviorStack
{
public:
    uint8_t pad00[0x0c];
    // src: reasoned name (used size of the stack)
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    void Resume();
    void Unsuspend();

    CombatBehaviorStack Stack;                                                  // 00
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, uint32_t>, 16> StackFrameArray; // 10
    uint32_t uiStackPosition;                                                   // 120
    uint8_t ContextPtr[0x10];                                                   // 128
    const CombatBehaviorTreeNode* pCurrentNode;                                 // 138
    const CombatBehaviorTreeNode* pPreviousNode;                                // 140
    uint32_t eStatus;                                                           // 148
    uint32_t eState;                                                            // 14c
    CombatFlagsT<int> Flags;                                                    // 150
    uint32_t uiThreadID;                                                        // 154
    CombatBehaviorController* pController;                                      // 158
    CombatBehaviorThread* pParentThread;                                        // 160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                   // 168
};

// src: PC_PDB_2019 0x1410c7f30
void CombatBehaviorThread::Unsuspend()
{
    if (pParentThread && pParentThread->Flags.IsFlagSet(1))
        return;
    Flags.ClearFlag(1);
    for (uint32_t i = 0; i < ChildThreadArray.size; ++i)
        ChildThreadArray[i]->Unsuspend();
    if (!Flags.IsFlagSet(0))
        pController->QueueThread(this);
}
}   // namespace f4m_1410c7f30

// @f4 0x1410c7fd0
namespace f4m_1410c7fd0 {
// The object carries a small tri-state counter at offset 0x148; values above 1 are terminal.
struct FlagOwner {
    char padding[0x148];
    uint32_t state;
};

// FUN_1410c7fd0: while the state counter is still 0 or 1, replace it with the boolean argument.
// src: reasoned name from the two-state guard on the field at 0x148
void FUN_1410c7fd0(FlagOwner* owner, bool value) {
    if (owner->state <= 1) {
        owner->state = value ? 1u : 0u;
    }
}
}   // namespace f4m_1410c7fd0

// @f4 0x1410c7ff0
namespace f4m_1410c7ff0 {
struct Entry_1410c7ff0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Container_1410c7ff0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t flags;                  
    uint32_t unk14;
    Entry_1410c7ff0* inlineEntries;  
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint32_t count;                  
};

bool FUN_1410c7ff0(Container_1410c7ff0* container, void* value)
{
    uint32_t count = container->count;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        Entry_1410c7ff0* entries;
        if (container->flags & 0x80000000u)
            entries = (Entry_1410c7ff0*)&container->inlineEntries;
        else
            entries = container->inlineEntries;
        if ((uint64_t)value == entries[i].unk00)
            index = i;
    }
    return index != ~0u;
}
}   // namespace f4m_1410c7ff0
