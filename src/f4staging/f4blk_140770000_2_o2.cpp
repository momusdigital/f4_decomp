// src/f4staging/f4blk_140770000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x140772080
namespace f4m_140772080 {
class SortedArray;

extern int32_t FUN_14076e490(const SortedArray* entries, const uint64_t& entry);
extern void FUN_140775220(SortedArray* entries, uint32_t index, const uint64_t& entry);

int32_t FUN_140772080(SortedArray* entries, const uint64_t& entry)
{
    const int32_t index = FUN_14076e490(entries, entry);
    if (index != -1)
        FUN_140775220(entries, index, entry);
    return index;
}
}   // namespace f4m_140772080

// @f4 0x1407720c0
namespace f4m_1407720c0 {
class BSNavmeshInfo;
typedef const BSNavmeshInfo* NavmeshInfoPointer;

class ScrapHeap;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void FUN_140775220(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x1407720c0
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
        arArray.FUN_140775220(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<NavmeshInfoPointer, BSScrapArrayAllocator>&, const NavmeshInfoPointer&);
}   // namespace f4m_1407720c0

// @f4 0x140772170
namespace f4m_140772170 {
extern "C" void FUN_14249c410(void* self);
extern "C" void* DAT_142cff770;

struct BSPathfindingTemporary_140772170 {
    void* vtable;
    volatile long refCount;
};

extern "C" BSPathfindingTemporary_140772170* FUN_140772170(BSPathfindingTemporary_140772170* self)
{
    FUN_14249c410(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &DAT_142cff770;
    _InterlockedIncrement(&self->refCount);
    return self;
}
}   // namespace f4m_140772170

// @f4 0x1407721b0
namespace f4m_1407721b0 {
extern unsigned char DAT_142cff728[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void FUN_14077b570(void* object);

Object* FUN_1407721b0(Object* object)
{
    FUN_14077b570(object);
    object->unknown000 = DAT_142cff728;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace f4m_1407721b0

// @f4 0x1407721e0
namespace f4m_1407721e0 {
extern unsigned char DAT_142cff788[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void FUN_14078e5e0(void* object);

Object* FUN_1407721e0(Object* object)
{
    FUN_14078e5e0(object);
    object->unknown000 = DAT_142cff788;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace f4m_1407721e0

// @f4 0x140772210
namespace f4m_140772210 {
extern unsigned char DAT_142cff6d8[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void FUN_1407985f0(void* object);

Object* FUN_140772210(Object* object)
{
    FUN_1407985f0(object);
    object->unknown000 = DAT_142cff6d8;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace f4m_140772210

// @f4 0x140772240
namespace f4m_140772240 {
void FUN_140772300(void* apThis);

void* FUN_140772240(void* apThis)
{
	FUN_140772300(apThis);
	return apThis;
}
}   // namespace f4m_140772240

// @f4 0x140772260
namespace f4m_140772260 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140772260 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140772260* FUN_140772260();
};

extern void FUN_141b10d00(void*);

Cls140772260* Cls140772260::FUN_140772260()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140772260

// @f4 0x140772290
namespace f4m_140772290 {
void FUN_140772420(void* apThis);

void* FUN_140772290(void* apThis)
{
	FUN_140772420(apThis);
	return apThis;
}
}   // namespace f4m_140772290

// @f4 0x1407722b0
namespace f4m_1407722b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407722b0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1407722b0* FUN_1407722b0();
};

extern void FUN_141b10d00(void*);

Cls1407722b0* Cls1407722b0::FUN_1407722b0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1407722b0

// @f4 0x1407722e0
namespace f4m_1407722e0 {
void FUN_1407724e0(void* apThis);

void* FUN_1407722e0(void* apThis)
{
	FUN_1407724e0(apThis);
	return apThis;
}
}   // namespace f4m_1407722e0

// @f4 0x140772300
namespace f4m_140772300 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall FUN_141b10d00(void* scrap);
    bool __fastcall FUN_141b10d50(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _140772300_Functor {
    void* vtbl;
    void* target;
};

struct _140772300_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _140772300_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_140772300_Arr* __fastcall _140772300_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&size);
    _140772300_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (FUN_141b10d50(&size, &fn, (a > b) ? a : b, 4)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_140772300

// @f4 0x140772390
namespace f4m_140772390 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140772390 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140772390* FUN_140772390();
};

extern void FUN_141b10d00(void*);

Cls140772390* Cls140772390::FUN_140772390()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140772390

// @f4 0x1407723c0
namespace f4m_1407723c0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace f4m_1407723c0

// @f4 0x140772420
namespace f4m_140772420 {
extern "C" void FUN_141b10d00(void* self);
extern "C" bool FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c49db8;

struct BSScrapArrayAllocator_140318750 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

struct Functor_140318750 {
    void* vtable;
    void* allocator;
};

extern "C" BSScrapArrayAllocator_140318750* FUN_140772420(BSScrapArrayAllocator_140318750* self, uint32_t capacity, uint32_t size)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(&self->size);
    Functor_140318750 functor;
    functor.vtable = &DAT_142c49db8;
    uint32_t allocCount = capacity > size ? capacity : size;
    self->size = 0;
    functor.allocator = self;
    bool ok = FUN_141b10d50(&self->size, &functor, allocCount, 0x18);
    if (ok && size != 0) {
        self->size = size;
    }
    return self;
}
}   // namespace f4m_140772420

// @f4 0x1407724b0
namespace f4m_1407724b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407724b0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1407724b0* FUN_1407724b0();
};

extern void FUN_141b10d00(void*);

Cls1407724b0* Cls1407724b0::FUN_1407724b0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1407724b0

// @f4 0x1407724e0
namespace f4m_1407724e0 {
extern "C" {
    extern void* DAT_142c49db8[];
    void __fastcall FUN_141b10d00(void* scrap);
    bool __fastcall FUN_141b10d50(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _1407724e0_Functor {
    void* vtbl;
    void* target;
};

struct _1407724e0_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _1407724e0_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_1407724e0_Arr* __fastcall _1407724e0_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&size);
    _1407724e0_Functor fn;
    fn.vtbl = DAT_142c49db8;
    size = 0;
    fn.target = this;
    if (FUN_141b10d50(&size, &fn, (a > b) ? a : b, 32)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace f4m_1407724e0

// @f4 0x140772590
namespace f4m_140772590 {
void FUN_140772620(void* apThis);

void* FUN_140772590(void* apThis)
{
	FUN_140772620(apThis);
	return apThis;
}
}   // namespace f4m_140772590

// @f4 0x1407725c0
namespace f4m_1407725c0 {
void FUN_140772620(void*);

void* FUN_1407725c0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140772620(ptr);
    return apArg1;
}
}   // namespace f4m_1407725c0

// @f4 0x1407725e0
namespace f4m_1407725e0 {
void FUN_140772620(void*);

void* FUN_1407725e0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140772620(ptr);
    return apArg1;
}
}   // namespace f4m_1407725e0

// @f4 0x140772600
namespace f4m_140772600 {
void FUN_140772620(void* apThis);

void* FUN_140772600(void* apThis)
{
	FUN_140772620(apThis);
	return apThis;
}
}   // namespace f4m_140772600

// @f4 0x140772620
namespace f4m_140772620 {
extern char DAT_143744554;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_140772620(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_143744554;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_140772620

// @f4 0x140772ad0
namespace f4m_140772ad0 {
// src: PDB 1.10.155
struct PathingCoverLocation
{
    void *__vftable;                // 0x00
    BSPathingLocation CellLoc;      // 0x08
    NiPoint3 LeftVertex;            // 0x38
    NiPoint3 RightVertex;           // 0x44
    NiPoint3 EdgeDirection;         // 0x50
    unsigned __int8 cCoverHeight;   // 0x5c
    bool bStandCover;               // 0x5d
    bool bHigherThanCrouch;         // 0x5e
    bool bLeftEdgeOpen;             // 0x5f
    bool bRightEdgeOpen;            // 0x60
    unsigned __int8 cEdge;          // 0x61
    unsigned __int8 cState;         // 0x62
};

extern const unsigned char DAT_142cff6b0[];
void FUN_142488de0(BSPathingLocation *self, const BSPathingLocation *that);

// PathingCoverLocation::PathingCoverLocation  // src: PDB 1.10.155
PathingCoverLocation *FUN_140772ad0(PathingCoverLocation *self, const PathingCoverLocation *that)
{
    const BSPathingLocation *thatCell = that != nullptr
        ? (const BSPathingLocation *)((const char *)that + 8)
        : nullptr;
    FUN_142488de0((BSPathingLocation *)((char *)self + 8), thatCell);
    self->__vftable = (void *)DAT_142cff6b0;
    self->LeftVertex.x = that->LeftVertex.x;
    self->LeftVertex.y = that->LeftVertex.y;
    self->LeftVertex.z = that->LeftVertex.z;
    self->RightVertex.x = that->RightVertex.x;
    self->RightVertex.y = that->RightVertex.y;
    self->RightVertex.z = that->RightVertex.z;
    self->EdgeDirection.x = that->EdgeDirection.x;
    self->EdgeDirection.y = that->EdgeDirection.y;
    self->EdgeDirection.z = that->EdgeDirection.z;
    self->cCoverHeight = that->cCoverHeight;
    self->bStandCover = that->bStandCover;
    self->bHigherThanCrouch = that->bHigherThanCrouch;
    self->bLeftEdgeOpen = that->bLeftEdgeOpen;
    self->bRightEdgeOpen = that->bRightEdgeOpen;
    self->cEdge = that->cEdge;
    self->cState = that->cState;
    return self;
}
}   // namespace f4m_140772ad0

// @f4 0x140772bf0
namespace f4m_140772bf0 {
struct Object;
class Type1_140;

struct Member148_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	volatile long u8;
	char pad0c[0x134];
	Type1_140* p140;
	Member148_Object k148;
};

class Type1_140
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* DAT_142cff788[];
void FUN_1424891c0(void*);
void FUN_14077b5a0(Object*);

void FUN_140772bf0(Object* apThis)
{
	apThis->pVtable = DAT_142cff788;
	_InterlockedDecrement(&apThis->u8);
	FUN_1424891c0(&apThis->k148);
	Type1_140* v0 = apThis->p140;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	FUN_14077b5a0(apThis);
}
}   // namespace f4m_140772bf0

// @f4 0x140772c50
namespace f4m_140772c50 {
extern "C" void* DAT_142cff6d8;
extern "C" void FUN_1424891c0(void* self);
extern "C" void FUN_14077b5a0(void* self);

struct RefCounted_140772c50 {
    void* vtable;
    volatile long refCount;
};

struct Cls_140772c50 {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[0x134];
    void* ptr140;
    uint8_t unk148[0x148];
};

extern "C" void FUN_140772c50(Cls_140772c50* self)
{
    self->vtable = &DAT_142cff6d8;
    _InterlockedDecrement(&self->refCount);
    FUN_1424891c0(self->unk148);
    RefCounted_140772c50* p = static_cast<RefCounted_140772c50*>(self->ptr140);
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    FUN_14077b5a0(self);
}
}   // namespace f4m_140772c50

// @f4 0x140772cb0
namespace f4m_140772cb0 {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<float, BSScrapArrayAllocator>
struct FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140772cb0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void FloatArrayScrap::FUN_140772cb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140772cb0

// @f4 0x140772ce0
namespace f4m_140772ce0 {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140772ce0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSFastNavmeshEdgeHandleArrayScrap::FUN_140772ce0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140772ce0

// @f4 0x140772d10
namespace f4m_140772d10 {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>
struct BSFastNavmeshTriLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140772d10();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSFastNavmeshTriLocationArrayScrap::FUN_140772d10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140772d10

// @f4 0x140772d40
namespace f4m_140772d40 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140772d40();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140772d40()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140772d40

// @f4 0x140772d70
namespace f4m_140772d70 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedEntry {
    void* key;
    RefCountedObject* value;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

void FUN_140772d70(RefCountedArray* array)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedEntry* entry = static_cast<RefCountedEntry*>(array->allocator.data);
            do {
                RefCountedObject* object = entry->value;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_140772d70

// @f4 0x140772df0
namespace f4m_140772df0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140772df0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140772df0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140772df0

// @f4 0x140772e20
namespace f4m_140772e20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140772e20();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140772e20()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140772e20
