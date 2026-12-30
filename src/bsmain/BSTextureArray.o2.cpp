// Functions of bsmain/BSTextureArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/ScrapHeap.h"

// @f4 0x141ce7a00  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_VirtualToPhysicalEntry {
void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// An array of 32-byte records, built on the stack or inside another object.
class RecordArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Builds the array with room for the requested number of records and returns it.
RecordArray* BSTArray_ctor_VirtualToPhysicalEntry(RecordArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->base, &reserve, aiReserveSize, 32);
    return array;
}
}   // namespace ns_BSTArray_ctor_VirtualToPhysicalEntry

// @f4 0x141ce7cb0  bsmain/BSTextureArray.cpp:533
namespace ns_BSTextureArray_MasterTexture_ctor {
struct BSReadWriteLock;
BSReadWriteLock BSReadWriteLock_ctor() throw();
struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  BSReadWriteLock() {}
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern bool BSBTreeFile_MemoryPager_AcquireRoot(void *self, void *&arpPage,
                          unsigned __int64 &aruiRootPageIndex,
                          unsigned int &aruiFresh) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, void *arFunctor,
                          unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern void BSBTreeFile_MemoryPager_ctor(void *self, unsigned a, unsigned b) throw();
extern bool BSGraphics_Renderer_IsFormatSRGB(unsigned int auiFormat) throw();

template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  BSTArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
  BSTArray(unsigned n) {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(&allocator);
    BSTArrayBase_InitialReserve(&count, &f, n, sizeof(T));
  }
};

struct BSTextureArray {
  struct Info {
    unsigned a, b, c, d;
    Info() {}
    Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d) {}
  };
  class Texture {
  protected:
    Texture(const Info &arInfo) throw();
  public:
    virtual ~Texture() throw();
    char pad[0x3a];
    unsigned char flag0 : 1;
    unsigned char isSRGB : 1;
    char pad2[0x1d];
  };
  struct PagerType {
    char b[8];
    PagerType() { BSBTreeFile_MemoryPager_ctor(this, 0, 0x800); }
  };
  struct Tree {
    struct Head { PagerType *pg; void *root; } head;
    unsigned __int64 rootIdx;
    unsigned h, n;
    Tree(PagerType *p) : rootIdx(0), h(0), n(0) {
      Head init = {p, 0};
      head = init;
      void *page = 0;
      unsigned fresh = 0;
      bool b = BSBTreeFile_MemoryPager_AcquireRoot(head.pg, page, rootIdx, fresh);
      head.root = page;
      if (fresh)
        *(unsigned *)((char *)page + 0x7fc) = 0x80000000;
      n += b;
    }
  };
  struct Cursor {
    unsigned __int64 a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13;
    void *b[3];
    unsigned __int64 c;
    Cursor()
        : a0(0), a1(0), a2(0), a3(0), a4(0), a5(0), a6(0), a7(0), a8(0), a9(0),
          a10(0), a11(0), a12(0), a13(0), c(0) { memset(b, 0, sizeof(b)); }
  };
  struct VirtualToPhysicalEntry {
    char b[32];
  };
  struct PhysicalEntry;
  class MasterTexture;
};

class BSTextureArray::MasterTexture : public BSTextureArray::Texture {
public:
  MasterTexture(const Info &arInfo);
  virtual ~MasterTexture() throw();
private:
  void Initialize() throw();
public:

  Cursor cursor;
  Info CreationInfo;
  PagerType Pg;
  Tree IDToVirtualTree;
  BSTArray<VirtualToPhysicalEntry> VirtualToPhysicalA;
  BSTArray<unsigned> VirtualPriorizedA;
  BSTArray<unsigned> VirtualAvailableA;
  PhysicalEntry *PhysicalEntryA;
  PhysicalEntry *pFree;
  PhysicalEntry *pLRU;
  MasterTexture *pNext;
  BSReadWriteLock Lock;
  unsigned uiTotalEntry;
  unsigned uiUsedSlices;
  bool bMappingPending;
};

static inline unsigned MaxEntries(BSTextureArray::Info i) {
  return 0x10000000u / ((i.a * i.b * 3) >> 1);
}

static inline unsigned Cap(unsigned m) { return m < 0x200 ? m : 0x200; }

// src: PC_PDB_2019 0x141ce7cb0
BSTextureArray::MasterTexture::MasterTexture(const Info &arInfo)
    : Texture(arInfo), CreationInfo(arInfo), IDToVirtualTree(&Pg),
      VirtualToPhysicalA(Cap(MaxEntries(arInfo))),
      VirtualPriorizedA(VirtualToPhysicalA.allocator.capacity),
      pFree(0), pLRU(0), pNext(0), Lock(BSReadWriteLock_ctor()),
      uiTotalEntry(Cap(MaxEntries(arInfo))), uiUsedSlices(0), bMappingPending(false) {
  isSRGB = BSGraphics_Renderer_IsFormatSRGB(arInfo.c);
  Initialize();
}
}   // namespace ns_BSTextureArray_MasterTexture_ctor

// @f4 0x141ce87c0  bsmain/BSTextureArray.cpp:974
namespace ns_BSTextureArray_MasterTextureDB_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureArray;
extern void BSTArrayBase_dtor(void*);
extern void BSTArrayHeapAllocator_dtor(void*);
extern void BSBTreeFile_MemoryPager_dtor(void*);
extern void BSTArray_dtor_BSTextureArray_MasterTexture(void*);

namespace BSTextureArray {

struct MasterTexture;

class MasterTextureDB {
public:
    struct Entry {
        uint64_t a;
        uint64_t b;
        uint64_t c;
    };

    struct CursorSlot {
        void* page;
        uint64_t reserved;
    };

    struct CursorType {
        uint64_t tree;
        CursorSlot slots[6];
        uint64_t extra;
        uint32_t indices[7];
        uint32_t depth;

        void Clear() {
            uint32_t i = depth;
            if (i != 0) {
                --i;
                do {
                    slots[i].page = 0;
                    indices[i] = 0;
                } while (i-- != 0);
                depth = 0;
            }
        }
    };

    struct PagerType {
        uint64_t vtable;
        uint64_t field08;
        uint64_t field10;
        uint64_t field18;
        uint64_t field20;
    };

    struct PermanentArray : BSTArrayHeapAllocator, BSTArrayBase {
    };

    struct PendingArray : BSTArrayHeapAllocator, BSTArrayBase {
        void Destroy() {
            if (data != 0) {
                Deallocate();
                size = 0;
            }
            BSTArrayBase_dtor(&size);
            BSTArrayHeapAllocator_dtor(&data);
        }
    };

    uint64_t singletonPad;
    CursorType Cursor;
    Entry LocalEntry;
    PagerType Pg;
    PermanentArray PermanentMasterA;
    PendingArray PendingMappingsA;
    BSSpinLock Lock;
    uint32_t uiTotalTextures;

    ~MasterTextureDB();
};

// src: PC_PDB_2019 0x141ce87c0
MasterTextureDB::~MasterTextureDB()
{
    Cursor.Clear();
    PendingMappingsA.Destroy();
    BSTArray_dtor_BSTextureArray_MasterTexture(&PermanentMasterA);
    BSBTreeFile_MemoryPager_dtor(&Pg);
    BSTSingletonSDMBase_pinstanceS_BSTextureArray = 0;
}

} // namespace BSTextureArray
}   // namespace ns_BSTextureArray_MasterTextureDB_dtor

// @f4 0x141ce8e20  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTextureArray_MasterTexture_BSScrapArrayAllocator_Add

// @f4 0x141ce8e80  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTextureArray_MasterTexture_BSTArrayHeapAllocator_Add

// @f4 0x141ce8ee0  bscore/BSTArray.inl:602
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned int u1c;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned int u1c;
};

unsigned int BSTArray_Add_BSTextureArray(Object* apThis, Arg1* apArg1)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x20);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	unsigned int v2 = (unsigned int)r0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u4 = apArg1->u4;
	v1->u8 = apArg1->u8;
	v1->uc = apArg1->uc;
	v1->u10 = apArg1->u10;
	v1->u18 = apArg1->u18;
	v1->u1c = apArg1->u1c;
	}
	return v2;
}

// @f4 0x141ce8f70  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSTextureArray_MasterTexture {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(&size);
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return this->data[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&this->data[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = this->data + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.




class BSTextureArray {
public:
    class MasterTexture;
};
class BSTextureArray::MasterTexture : public NiRefObject {
};

// src: PC_PDB_2019 0x141ce8f70
template uint32_t BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::Add(NiPointer<BSTextureArray::MasterTexture>&&);
}   // namespace ns_BSTArray_Add_BSTextureArray_MasterTexture

// @f4 0x141ce9350  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTextureArray_MasterTexture_BSScrapArrayAllocator {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture
class ScrapHeap;

// BSTArray<BSTextureArray::MasterTexture*, BSScrapArrayAllocator>
struct BSTextureArray_MasterTexturePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTextureArray_MasterTexturePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTextureArray_MasterTexture*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTextureArray_MasterTexture_BSScrapArrayAllocator

// @f4 0x141ce9390  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTextureArray {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture

// BSTArray<BSTextureArray::MasterTexture*, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTextureArray_MasterTexturePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTextureArray_MasterTexture*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTextureArray

// @f4 0x141ce93d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_VirtualToPhysicalEntry {
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntry;  // BSTextureArray::MasterTexture::VirtualToPhysicalEntry

// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTextureArray::MasterTexture::VirtualToPhysicalEntry) */);
}
}   // namespace ns_BSTArray_AddUninitialized_VirtualToPhysicalEntry

// @f4 0x141ce9410  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiPointer_BSTextureArray_MasterTexture {
struct NiPointerBSTextureArray_MasterTexture;  // NiPointer<BSTextureArray::MasterTexture>

// BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>
struct NiPointerBSTextureArray_MasterTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTextureArray_MasterTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTextureArray::MasterTexture>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiPointer_BSTextureArray_MasterTexture

// @f4 0x141cec630  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSTextureArray_MasterTexture {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSTextureArray_MasterTexture(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSTextureArray_MasterTexture(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSTextureArray_MasterTexture

// @f4 0x141cec670  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_VirtualToPhysicalEntry {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_VirtualToPhysicalEntry(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_VirtualToPhysicalEntry(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_InitialReserve_VirtualToPhysicalEntry

// @f4 0x141ceda80  bsmain/BSTextureArray.cpp:395
namespace ns_BSTextureArray_MasterTexture_RecycleVirtual {
struct Container_BSTextureArray_MasterTexture_RecycleVirtual {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t* data;
};

struct IDToVirtualEntry {
    void* ptr;
    uint32_t ID_uiDir;
    int32_t uiVirtualIndex;
};

struct IdArray_BSTextureArray_MasterTexture_RecycleVirtual : BSTArrayHeapAllocator, BSTArrayBase {
};

bool BSBTreeFile_BPTree_CursorGoto_MasterTexture(Container_BSTextureArray_MasterTexture_RecycleVirtual* container, void* sub, void* entry);
void BSBTreeFile_BPTree_CursorRemoveAt_BSTextureArray(Container_BSTextureArray_MasterTexture_RecycleVirtual* container, void* sub, IDToVirtualEntry* key);

void BSTextureArray_MasterTexture_RecycleVirtual(void* self, uint32_t auiIndex) {
    uint8_t* me = (uint8_t*)self;
    Container_BSTextureArray_MasterTexture_RecycleVirtual* container = (Container_BSTextureArray_MasterTexture_RecycleVirtual*)(me + 0x108);
    void* sub = me + 0x60;
    if (!BSBTreeFile_BPTree_CursorGoto_MasterTexture(container, sub, container->data + (uint64_t)auiIndex * 32)) {
        return;
    }
    {
        IDToVirtualEntry key;
        key.ptr = 0;
        key.ID_uiDir = 0;
        key.uiVirtualIndex = -1;
        BSBTreeFile_BPTree_CursorRemoveAt_BSTextureArray(container, sub, &key);
    }
    IdArray_BSTextureArray_MasterTexture_RecycleVirtual* array = (IdArray_BSTextureArray_MasterTexture_RecycleVirtual*)(me + 0x158);
    uint32_t index;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
        index = array->AddUninitialized(functor, array->capacity, 4);
    }
    if (index != 0xffffffff) {
        uint32_t* slot = (uint32_t*)array->data + index;
        if (slot) {
            *slot = auiIndex;
        }
    }
}
}   // namespace ns_BSTextureArray_MasterTexture_RecycleVirtual
