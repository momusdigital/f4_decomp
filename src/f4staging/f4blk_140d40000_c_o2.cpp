// src/f4staging/f4blk_140d40000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140d4c030
namespace f4m_140d4c030 {
extern unsigned char DAT_145aa5340[];
extern unsigned char DAT_145aa5348[];
extern unsigned char DAT_145aa5358[];
extern void* DAT_145a057e0;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_140d4c030()
{
    DAT_145a057e0 = DAT_145aa5340;
    FUN_141b10fd0(DAT_145aa5348);
    FUN_141b10d00(DAT_145aa5358);
    return DAT_145aa5340;
}
}   // namespace f4m_140d4c030

// @f4 0x140d4c240
namespace f4m_140d4c240 {
extern unsigned char DAT_145ab3ab0[];
union LockStorage {
    volatile uint64_t whole;
    volatile uint32_t parts[2];
};
extern LockStorage DAT_145ab3ab4;
extern volatile uint32_t DAT_145ab3ab8;
extern unsigned char DAT_145ab3ac0[];
extern unsigned char DAT_145ab3ad0[];
extern unsigned char DAT_145ab3ad8[];
extern unsigned char DAT_145ab3ae8[];
extern volatile void* DAT_145a6ad70;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_140d4c240(void)
{
    uint8_t* buffer = (uint8_t*)DAT_145ab3ab0;
    DAT_145ab3ab4.parts[0] = 0;
    DAT_145a6ad70 = buffer;
    DAT_145ab3ab8 = 0;
    (void)DAT_145ab3ab4.whole;
    FUN_141b10fd0((void*)DAT_145ab3ac0);
    FUN_141b10d00((void*)DAT_145ab3ad0);
    FUN_141b10fd0((void*)DAT_145ab3ad8);
    FUN_141b10d00((void*)DAT_145ab3ae8);
    return buffer;
}
}   // namespace f4m_140d4c240

// @f4 0x140d4c2b0
namespace f4m_140d4c2b0 {
extern unsigned char DAT_145ab3af0[];
extern unsigned char DAT_145ab3af8[];
extern unsigned char DAT_145ab3b08[];
extern void* DAT_145a6bd90;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_140d4c2b0()
{
    DAT_145a6bd90 = DAT_145ab3af0;
    FUN_141b10fd0(DAT_145ab3af8);
    FUN_141b10d00(DAT_145ab3b08);
    return DAT_145ab3af0;
}
}   // namespace f4m_140d4c2b0

// @f4 0x140d4c400
namespace f4m_140d4c400 {
extern int DAT_1438cce04;
extern int DAT_145abd6f0;
extern unsigned char DAT_145abd6d0[];
extern unsigned char DAT_145abd6d8[];
extern unsigned char DAT_145abd6e8[];
extern unsigned char DAT_145abd6f8[];
extern void* DAT_1458d0ae0;
void FUN_140d44f70(void*);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_140d4c400()
{
    DAT_1458d0ae0 = DAT_145abd6d0;
    FUN_141b10fd0(DAT_145abd6d8);
    FUN_141b10d00(DAT_145abd6e8);
    DAT_145abd6f0 = DAT_1438cce04;
    FUN_140d44f70(DAT_145abd6f8);
    return DAT_145abd6d0;
}
}   // namespace f4m_140d4c400

// @f4 0x140d4c490
namespace f4m_140d4c490 {
// A reference-counted engine object: the vtable, then the shared count.
// src: reasoned name (??_7NiRefObject@@6B@: deleting destructor, DeleteThis)
struct NiRefObject {
    virtual void Unknown0();
    virtual void Release();
    long refCount;  // 0x08
};

// The module singletons cleared at shutdown.  src: reasoned name
extern "C" NiRefObject* DAT_145a544b8;
extern "C" NiRefObject* DAT_145a544d0;
extern "C" NiRefObject* DAT_145a544d8;
extern "C" NiRefObject* DAT_145a544c0;

// Drops the global's reference and clears the slot.  src: reasoned name
static inline void ReleaseSlot(NiRefObject*& slot)
{
    NiRefObject* object = slot;
    if (object != NULL) {
        slot = NULL;
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
            object->Release();
    }
}

void FUN_140d4c490()
{
    ReleaseSlot(DAT_145a544b8);
    ReleaseSlot(DAT_145a544d0);
    ReleaseSlot(DAT_145a544d8);
    ReleaseSlot(DAT_145a544c0);
}
}   // namespace f4m_140d4c490

// @f4 0x140d4c530
namespace f4m_140d4c530 {
// Reference: saved FNV singleton material teardown. Target singleton independently bound; concrete type unknown.
struct Child {virtual ~Child();};extern Child* DAT_1459db980;
void FUN_140d4c530(){delete DAT_1459db980;DAT_1459db980=0;}
}   // namespace f4m_140d4c530

// @f4 0x140d4c570
namespace f4m_140d4c570 {
extern "C" void FUN_140d469a0(void* arg1);

extern "C" {
    extern uint64_t DAT_1459d75c8;
}

extern "C" void FUN_140d4c570(void* self)
{
    
    
    
    
    
    FUN_140d469a0((uint8_t*)self + 8);
    DAT_1459d75c8 = 0;
}
}   // namespace f4m_140d4c570

// @f4 0x140d4c630
namespace f4m_140d4c630 {
void FUN_140d471b0(char*);
void FUN_140d47280(char*);
extern char* DAT_1458ceb20;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d4c630(char* arg0)
{
    FUN_140d47280((arg0 + 0x48));
    FUN_140d471b0((arg0 + 0x18));
    DAT_1458ceb20 = 0;
}
}   // namespace f4m_140d4c630

// @f4 0x140d4c660
namespace f4m_140d4c660 {
extern "C" void FUN_141b10fc0(void*);
extern "C" void FUN_141b11250(void*);
extern "C" uint64_t DAT_145a057e0;

struct SubObj {
    BSTArrayHeapAllocator alloc;     // 0x00
    uint32_t lock;                   // 0x10
};

struct AllocatorPool {
    char pad0[8];                    // 0x00
    SubObj sub;                      // 0x08
};

void FUN_140d4c660(AllocatorPool* pool) {
    SubObj* s = &pool->sub;
    if (s->alloc.data != nullptr) {
        s->alloc.Deallocate();
        s->lock = 0;
    }
    FUN_141b10fc0(&s->lock);
    FUN_141b11250(&s->alloc);
    DAT_145a057e0 = 0;
}
}   // namespace f4m_140d4c660

// @f4 0x140d4c870
namespace f4m_140d4c870 {
extern "C" void FUN_140d46cc0(void* arg1);

extern "C" {
    extern uint64_t DAT_145a675a0;
}

extern "C" void FUN_140d4c870(void* self)
{
    
    
    
    
    
    FUN_140d46cc0((uint8_t*)self + 8);
    DAT_145a675a0 = 0;
}
}   // namespace f4m_140d4c870

// @f4 0x140d4c8b0
namespace f4m_140d4c8b0 {
// Resets the array's size field.  src: reasoned name
void FUN_141b10fc0(uint32_t* size);

// Destroys the array allocator.  src: reasoned name
void FUN_141b11250(void* array);

// Global array pointer cleared when the array is released.  src: reasoned name
extern "C" void* DAT_145a6bd90;

// Heap array of pointers.  src: reasoned name
struct PointerArray {
    BSTArrayHeapAllocator allocator;   // +0
    uint32_t size;                     // +0x10
    uint32_t pad014;
};

// Object holding the array at +8.  src: reasoned name
struct ArrayOwner {
    char pad000[8];
    PointerArray array;     // +8
};

// Releases the object's array and clears the global.  src: reasoned name
void FUN_140d4c8b0(ArrayOwner* self)
{
    PointerArray* array = &self->array;
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->size = 0;
    }
    FUN_141b10fc0(&array->size);
    FUN_141b11250(array);
    DAT_145a6bd90 = 0;
}
}   // namespace f4m_140d4c8b0

// @f4 0x140d4c900
namespace f4m_140d4c900 {
// FUN_140d4c900: tears down the given object, the one DAT_145a6ab60 points to: destroys it in place (its array's block
// goes back to its allocator) and clears the pointer. The array uses include/ BSTArray.h; its base
// destructors (0x141b10fc0, 0x141b11250 in BSTArray.h's list) are called as placeholders; the object is a private
// stand-in in own words.

void FUN_141b10fc0(BSTArrayBase* base);                 // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ItemRegistry
{
    uint8_t unknown000[0x8];
    HeapArray items;
};

extern ItemRegistry* DAT_145a6ab60;

void FUN_140d4c900(ItemRegistry* registry)
{
    registry->~ItemRegistry();
    DAT_145a6ab60 = 0;
}
}   // namespace f4m_140d4c900

// @f4 0x140d4ca50
namespace f4m_140d4ca50 {
struct SubtitleEntry;

struct SubtitleArray
{
    SubtitleEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct SubtitleDisplayEventSource
{
    const void* dispatch;
};

struct SubtitleManager
{
    const void* dispatch;
    SubtitleArray subtitles;
    void* displayContext;
    SubtitleDisplayEventSource displayEvents;
};

extern SubtitleManager* DAT_1458d0ae0;
void FUN_140d478b0(SubtitleDisplayEventSource* events);
void FUN_140d463d0(SubtitleArray* subtitles);

void FUN_140d4ca50(SubtitleManager* manager)
{
    FUN_140d478b0(&manager->displayEvents);
    FUN_140d463d0(&manager->subtitles);
    DAT_1458d0ae0 = 0;
}
}   // namespace f4m_140d4ca50

// @f4 0x140d4cb00
namespace f4m_140d4cb00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140d4cb00(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_140d4cb00

// @f4 0x140d4cbb0
namespace f4m_140d4cbb0 {
class BSFixedString;
extern void FUN_141b41e60(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { FUN_141b41e60(this); }
private:
    const char* data;
};

class MovementControllerActiveSetDescription {
public:
    struct Description {
        BSFixedString firstName;
        BSFixedString secondName;
        unsigned char remainingData[16];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4cbb0
void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    typedef MovementControllerActiveSetDescription::Description Item;
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    Item* first = static_cast<Item*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_140d4cbb0

// @f4 0x140d4cc10
namespace f4m_140d4cc10 {
class BSFixedString;
extern void FUN_141b41e60(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { FUN_141b41e60(this); }
private:
    const char* data;
};

class MovementControllerActiveSetDescription {
public:
    struct Description {
        BSFixedString firstName;
        BSFixedString secondName;
        unsigned char remainingData[16];
    };
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4cc10
void BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount) {
    typedef MovementControllerActiveSetDescription::Description Item;
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    Item* first = static_cast<Item*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_140d4cc10

// @f4 0x140d4cc70
namespace f4m_140d4cc70 {
void FUN_141b427e0(void* str); // destroys a fixed string

// src: reasoned (a 32-byte entry named at 0x08)
struct Entry_140d4cc70
{
    uint64_t key;     // 0x00
    uint8_t  name[8]; // 0x08
    uint64_t unk10[2];
};

// src: reasoned
struct EntryArray_140d4cc70
{
    void FUN_140d4cc70(uint32_t start, uint32_t count);

    Entry_140d4cc70* data; // 0x00
};

// Destroys the names of count entries from the start index.
void EntryArray_140d4cc70::FUN_140d4cc70(uint32_t start, uint32_t count)
{
    Entry_140d4cc70* entry = &data[start];
    for (uint32_t i = 0; i < count; ++i, ++entry)
    {
        FUN_141b427e0(entry->name);
    }
}
}   // namespace f4m_140d4cc70

// @f4 0x140d4cce0
namespace f4m_140d4cce0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);

class BSInputEnableLayer {
public:
    unsigned FUN_141b22460();

    static void operator delete(void* ptr) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && previous->FUN_141b22460() == 0)
            delete previous;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template <class T, class Allocator>
// src: PC_PDB_2019 0x140d4cce0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>,
                       BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace f4m_140d4cce0

// @f4 0x140d4cd60
namespace f4m_140d4cd60 {
void FUN_141b41e60(BSFixedString* item);

class BSFixedStringArray {
public:
    void FUN_140d4cd60(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::FUN_140d4cd60(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            FUN_141b41e60(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140d4cd60

// @f4 0x140d4cdb0
namespace f4m_140d4cdb0 {
void FUN_141b41e60(BSFixedString* item);

class BSFixedStringArray {
public:
    void FUN_140d4cdb0(uint32_t first, uint32_t count);

    uint32_t capacity;
    uint32_t size;
    void* heapBlock;
};

void BSFixedStringArray::FUN_140d4cdb0(uint32_t first, uint32_t count)
{
    BSFixedString* base = (capacity & 0x80000000u) != 0
        ? (BSFixedString*)((char*)this + 8)
        : (BSFixedString*)heapBlock;

    uint64_t index = first;
    BSFixedString* item = &base[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            FUN_141b41e60(item);
            item++;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140d4cdb0

// @f4 0x140d4ce00
namespace f4m_140d4ce00 {
class BSFixedString;
extern void FUN_141b41e60(BSFixedString*);

class BSFixedString {
public:
    ~BSFixedString() throw() { FUN_141b41e60(this); }
private:
    const char* data;
};

class HelpMessageManager {
public:
    class Data {
        unsigned char prefix[8];
        BSFixedString firstString;
        BSFixedString secondString;
        BSFixedString thirdString;
        unsigned char suffix[32];
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140d4ce00
void BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef HelpMessageManager::Data Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace f4m_140d4ce00

// @f4 0x140d4ce70
namespace f4m_140d4ce70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_140d4ce70()
{
}
}   // namespace f4m_140d4ce70

// @f4 0x140d4ce80
namespace f4m_140d4ce80 {
struct BSPackedTask;

template <class T> class BSTCommonMessageQueue;

// src: RTTI (slot 6 of BSTCommonMessageQueue<BSPackedTask>'s vtable); the function's name is not known. It returns false.
bool FUN_140d4ce80(BSTCommonMessageQueue<BSPackedTask>* object)
{
    return false;
}
}   // namespace f4m_140d4ce80

// @f4 0x140d4ce90
namespace f4m_140d4ce90 {
class ScrapHeap
{
public:
    void FUN_141b14580(void* memory);
};

struct BSPackedTask
{
    uint64_t data[16];
};

struct BSPackedTaskNode
{
    BSPackedTaskNode* next;  // 00
    BSPackedTask value;      // 08
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& message);
    virtual bool TryPush(const T& message);
    virtual bool Pop(T& message);
    virtual bool TryPop(T& message);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    BSSpinLock lock;  // 08
};

template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    virtual bool DoTryPush(const T& message);
    virtual bool DoTryPop(T& message);

    ScrapHeap* scrapHeap;     // 10
    BSPackedTaskNode* head;   // 18
};

// Takes the first queued task, if any, and returns its node to the scrap heap.
// src: RTTI (vtable slot 6 of BSTCommonScrapHeapMessageQueue<BSPackedTask>); DoTryPop is a reasoned name, the
// non-locking pop that TryPop forwards to.
template <>
bool BSTCommonScrapHeapMessageQueue<BSPackedTask>::DoTryPop(BSPackedTask& message)
{
    BSPackedTaskNode* node = head;
    if (node) {
        message = node->value;
        head = node->next;
        scrapHeap->FUN_141b14580(node);
        return true;
    }
    return false;
}
}   // namespace f4m_140d4ce90

// @f4 0x140d4cf50
namespace f4m_140d4cf50 {
struct BSPackedTask;

template <class T> class BSTCommonMessageQueue;

// src: RTTI (slot 5 of BSTCommonMessageQueue<BSPackedTask>'s vtable); the function's name is not known. It returns false.
bool FUN_140d4cf50(BSTCommonMessageQueue<BSPackedTask>* object)
{
    return false;
}
}   // namespace f4m_140d4cf50

// @f4 0x140d4cf60
namespace f4m_140d4cf60 {
extern "C" void* FUN_141b13f70(void* self, uint32_t size, uint32_t align);
extern "C" void* FUN_142936d38(void* dst, int val, size_t size);

struct Cls_140d4cf60 {
    uint8_t unk00[0x10];
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Node_140d4cf60 {
    Node_140d4cf60* next;
    uint8_t data[0x80];
};

extern "C" bool FUN_140d4cf60(Cls_140d4cf60* self, const void* src)
{
    Node_140d4cf60* node = static_cast<Node_140d4cf60*>(FUN_141b13f70(self->unk10, 0x88, 8));
    if (node != nullptr) {
        node->next = nullptr;
        FUN_142936d38(node->data, 0, 0x80);
    }
    memcpy(node->data, src, 0x80);
    if (self->unk18 == nullptr) {
        self->unk20 = &self->unk18;
    }
    void** tail = static_cast<void**>(self->unk20);
    *tail = node;
    node->next = nullptr;
    self->unk20 = node;
    return true;
}
}   // namespace f4m_140d4cf60
