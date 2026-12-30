// Functions of bsplatform/BSBNetAccountInfo in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <cstdint>
#include <float.h>
#include <stdint.h>
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include "havok_base.h"

// @f4 0x14256bd40  bsplatform/BSBNetAccountInfo.cpp:33
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPlatform_BSBNetAccountInfo_ctor {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors and destructors
// and the functor's const members, which the game's code uses.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14256bd40 (function name)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

// src: PDB 1.10.155 (the string's memory policy, an empty base)
template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (base, members, the constructor from a string, the destructor and Set with their parameters);
// the constructor with the body of the game's own copy 0x140156dd0; a private stand-in until include/ has it
template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    BSStringT(const Character* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
    ~BSStringT();

    bool Set(const Character* apString, unsigned __int64 auiMaxLen);

private:
    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor with its reserve size,
// InitialReserve and its parameter); the constructor with the body of the game's own copy in this object
// (0x14256c0a0), InitialReserve as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }

private:
    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }
};

namespace BSPlatform
{
// src: PDB 1.10.155 (members, the default constructor); a private stand-in until include/ has it
class BSBNetAccountInfo
{
public:
    BSBNetAccountInfo();

private:
    BSStringT<char, -1, DynamicMemoryManagementPol> sEmailAddress;
    BSStringT<char, -1, DynamicMemoryManagementPol> sUsername;
    bool bNewsOptIn;
    bool bCoppaCompliant;
    BSTArray<int, BSTArrayHeapAllocator> AcceptedLegalDocuments;
};

// An account with no e-mail address or user name, no news opt-in, not COPPA compliant, and room for ten accepted
// legal documents.
BSBNetAccountInfo::BSBNetAccountInfo()
    : sEmailAddress(""),
      sUsername(""),
      bNewsOptIn(false),
      bCoppaCompliant(false),
      AcceptedLegalDocuments(10)
{
}
}
}   // namespace ns_BSPlatform_BSBNetAccountInfo_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14256be00  bsplatform/BSBNetAccountInfo.cpp:41
namespace ns_BSPlatform_BSBNetAccountInfo_AcceptLegalDocument {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
    FunctorScope(A* apAllocator) : functor(apAllocator) {}
    ~FunctorScope() { functor.allocator = 0; }
    BSTArrayAllocatorFunctor<A> functor;
};

// The element store is reserved while the functor lives; the item is written after it is gone.
static __forceinline uint32_t Reserve(BSTArrayHeapAllocator* apAllocator, BSTArrayBase* apBase)
{
    FunctorScope<BSTArrayHeapAllocator> scope(apAllocator);
    return apBase->AddUninitialized(scope.functor, apAllocator->capacity, 4);
}

namespace BSPlatform {
class BSBNetAccountInfo {
public:
    void AcceptLegalDocument(int aiDocumentId);
    char pad0[0x28];
    typedef struct {
        void* data;
        uint32_t capacity;
        char pad_c[4];
        BSTArrayBase base;
    } Array;
    Array AcceptedLegalDocuments;
};
}

// src: PC_PDB_2019 0x14256be00
void BSPlatform::BSBNetAccountInfo::AcceptLegalDocument(int aiDocumentId)
{
    typedef struct { uint32_t v; } I; I i; i.v = 0;
    typedef struct { uint32_t v; } N; N n; n.v = AcceptedLegalDocuments.base.size;
    if (n.v != 0) {
        typedef struct { int* p; } P; P d; d.p = (int*)AcceptedLegalDocuments.data;
        do { if (d.p[i.v] == aiDocumentId) return; ++i.v; } while (i.v < n.v);
    }
    BSPlatform::BSBNetAccountInfo::Array* a = &AcceptedLegalDocuments;
    BSTArrayHeapAllocator* alloc = (BSTArrayHeapAllocator*)a;
    uint32_t index = Reserve(alloc, &a->base);
    if (index == 0xffffffff) return;
    int* item = (int*)a->data + index;
    if (item) *item = aiDocumentId;
}
}   // namespace ns_BSPlatform_BSBNetAccountInfo_AcceptLegalDocument

// @f4 0x14256be90  bsplatform/BSBNetAccountInfo.cpp:64
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void BSTArray_int_BSTArrayHeapAllocator_CopyTo_int_BSTArrayHeapAllocator(void*);

void BSPlatform_BSBNetAccountInfo_GetAcceptedLegalDocuments(Object* apArg1)
{
    BSTArray_int_BSTArrayHeapAllocator_CopyTo_int_BSTArrayHeapAllocator(&apArg1->m28);
}

// @f4 0x14256bea0  bsplatform/BSBNetAccountInfo.cpp:72
namespace ns_BSPlatform_BSBNetAccountInfo_Clear {
// src: PC_PDB_2019 0x14256bea0
// void BSPlatform::BSBNetAccountInfo::Clear() (BSPlatform/BSBNetAccountInfo.cpp): empties the account details.

extern const char str_empty[];   // ""

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>)
template <class T, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    bool Set(const T* string, uint64_t maxLength = 0);

    T* pString;         // 00
    uint16_t sLen;      // 08
    uint16_t sMaxLen;   // 0a
};

// The heap array of accepted legal documents (BSTArray<int, BSTArrayHeapAllocator>).
struct IntArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear(bool abFreeMemory)
    {
        if (data) {
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

// src: PC_PDB_2019 (BSPlatform::BSBNetAccountInfo)
class BSBNetAccountInfo
{
public:
    void Clear();

    BSStringT<char, -1, DynamicMemoryManagementPol> sEmailAddress;   // 00
    BSStringT<char, -1, DynamicMemoryManagementPol> sUsername;       // 10
    bool bNewsOptIn;                                                 // 20
    bool bCoppaCompliant;                                            // 21
    IntArray AcceptedLegalDocuments;                        // 28
};

void BSBNetAccountInfo::Clear()
{
    sEmailAddress.Set(str_empty);
    sUsername.Set(str_empty);
    bNewsOptIn = false;
    bCoppaCompliant = false;
    AcceptedLegalDocuments.Clear(true);
}

}   // namespace BSPlatform
}   // namespace ns_BSPlatform_BSBNetAccountInfo_Clear

// @f4 0x14256bf00  bsplatform/BSBNetAccountInfo.cpp:87
// Answers whether the 16-bit count at offset 0x8 is non-zero and the flag at offset 0x21 is set.
bool BSPlatform_BSBNetAccountInfo_ValidForQuickCreate(const char* object)
{
    return *reinterpret_cast<const unsigned short*>(object + 0x8) != 0 && object[0x21] != 0;
}

// @f4 0x14256c130  bscore/BSTArray.inl:1486
namespace ns_BSTArray_int_BSTArrayHeapAllocator_InitialReserve {
extern bool BSTArrayBase_InitialReserve(BSTArrayBase& self, const BSTArrayBase::IAllocatorFunctor& functor, unsigned int aiReserveSize, unsigned int aiItemSize);

extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct BSTArrayAllocatorFunctor
{
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;

    BSTArrayAllocatorFunctor(BSTArrayHeapAllocator* apAllocator) : vtable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(apAllocator) {}
    ~BSTArrayAllocatorFunctor()
    {
        vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    }
};

class BSTArrayIntHeapAllocatorReserve : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool InitialReserve(unsigned int aiReserveSize);
};

// src: PC_PDB_2019 0x14256c130
bool BSTArrayIntHeapAllocatorReserve::InitialReserve(unsigned int aiReserveSize)
{
    BSTArrayAllocatorFunctor functor(this);
    return BSTArrayBase_InitialReserve(*(BSTArrayBase*)((uint8_t*)this + 0x10), *(const BSTArrayBase::IAllocatorFunctor*)&functor, aiReserveSize, 4u);
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_InitialReserve

// @f4 0x14256c180  bscore/BSTArray.inl:451
namespace ns_BSTArray_int_BSTArrayHeapAllocator_SetAllocSize {
// bool BSTArray<int,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)
// src: PC_PDB_2019 0x14256c180
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t allocSize, uint32_t itemSize); // BSTArrayBase::SetAllocSize

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor() { functor.allocator = 0; }
};

struct Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool BSTArray_int_BSTArrayHeapAllocator_SetAllocSize(uint32_t allocSize);
};

bool Array::BSTArray_int_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    Functor f(&allocator);
    return BSTArrayBase_SetAllocSize(&base, f.functor, allocator.capacity, aiAllocSize, 4);
}
}   // namespace ns_BSTArray_int_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14256c1d0  bscore/BSTArray.inl:276
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_int_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}

// @f4 0x14256c1f0  bscore/BSTArray.inl:297
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* BSTArray_int_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {

        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];

        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}

// @f4 0x142b40be0  bscore/bscoremath.h:46
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_10_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_10_BSBNetAccountInfo()
{
    DEG_10_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 10.0f;
}

// @f4 0x142b40c00  bscore/bscoremath.h:53
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_120_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_120_BSBNetAccountInfo()
{
    DEG_120_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 120.0f;
}

// @f4 0x142b40c20  bscore/bscoremath.h:54
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_135_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_135_BSBNetAccountInfo()
{
    DEG_135_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 135.0f;
}

// @f4 0x142b40c40  bscore/bscoremath.h:55
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_150_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_150_BSBNetAccountInfo()
{
    DEG_150_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 150.0f;
}

// @f4 0x142b40c60  bscore/bscoremath.h:47
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_15_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_15_BSBNetAccountInfo()
{
    DEG_15_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 15.0f;
}

// @f4 0x142b40c80  bscore/bscoremath.h:56
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_180_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_180_BSBNetAccountInfo()
{
    DEG_180_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 180.0f;
}

// @f4 0x142b40ca0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSBNetAccountInfo;
extern float DEG_1_BSBNetAccountInfo;

void init_DEG_1_BSBNetAccountInfo()
{
    DEG_1_BSBNetAccountInfo = DEG_TO_RAD_BSBNetAccountInfo;
}

// @f4 0x142b40cc0  bscore/bscoremath.h:57
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_270_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_270_BSBNetAccountInfo()
{
    DEG_270_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 270.0f;
}

// @f4 0x142b40ce0  bscore/bscoremath.h:48
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_30_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_30_BSBNetAccountInfo()
{
    DEG_30_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 30.0f;
}

// @f4 0x142b40d00  bscore/bscoremath.h:58
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_360_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_360_BSBNetAccountInfo()
{
    DEG_360_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 360.0f;
}

// @f4 0x142b40d20  bscore/bscoremath.h:49
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_45_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_45_BSBNetAccountInfo()
{
    DEG_45_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 45.0f;
}

// @f4 0x142b40d40  bscore/bscoremath.h:45
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_5_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_5_BSBNetAccountInfo()
{
    DEG_5_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 5.0f;
}

// @f4 0x142b40d60  bscore/bscoremath.h:50
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_60_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_60_BSBNetAccountInfo()
{
    DEG_60_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 60.0f;
}

// @f4 0x142b40d80  bscore/bscoremath.h:51
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_75_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_75_BSBNetAccountInfo()
{
    DEG_75_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 75.0f;
}

// @f4 0x142b40da0  bscore/bscoremath.h:52
extern float DEG_1_BSBNetAccountInfo;
extern float DEG_90_BSBNetAccountInfo;

// Derives one global setting from another at startup.
void init_DEG_90_BSBNetAccountInfo()
{
    DEG_90_BSBNetAccountInfo = DEG_1_BSBNetAccountInfo * 90.0f;
}
