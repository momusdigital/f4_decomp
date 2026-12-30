// Functions of facegen/TriFileIO in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "types/ShortVert.h"

// @f4 0x142935bd0
namespace ns_CSArray_short_ctor {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

// The heap block base of the array, constructed first and destroyed if a later base throws.
struct ArrayHeapGuard : BSTArrayHeapAllocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T>
class CSArray : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    CSArray() {}
};

// src: PC_PDB_2019 0x142935bd0
template class CSArray<unsigned int>;
}   // namespace ns_CSArray_short_ctor

// @f4 0x142935c00
namespace ns_CSArray_unsigned_int_ctor {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

// The heap block base of the array, constructed first and destroyed if a later base throws.
struct ArrayHeapGuard : BSTArrayHeapAllocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T>
class CSArrayCopy : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    CSArrayCopy() {}
};

// src: PC_PDB_2019 0x142935c00
template class CSArrayCopy<unsigned int>;
}   // namespace ns_CSArray_unsigned_int_ctor

// @f4 0x142935f70  bscore/BSTArray.inl:1313
namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_ConstructDefaultItems {
void BSFixedString_ctor(void* name);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

// Interned name handle.
struct MorphName {
    MorphName() { BSFixedString_ctor(this); }
    void* entry;
};

// Heap block of a morph's vertex array.
struct MorphAllocator : BSTArrayHeapAllocator {
    MorphAllocator() { BSTArrayHeapAllocator_ctor(this); }
    ~MorphAllocator();
};

// Element count of a morph's vertex array.
struct MorphCount : BSTArrayBase {
    MorphCount() { BSTArrayBase_ctor(this); }
    ~MorphCount();
};

// Vertex offsets of one morph.
struct MorphVertexArray : MorphAllocator, MorphCount {
};

// One difference morph read from a tri file.
struct MorphHead {
    MorphHead() : state(2) {}
    ~MorphHead();

    MorphName name;
    uint8_t state;
};

struct FffTriDiffMorphS : MorphHead {
    FffTriDiffMorphS() { state = 0; }

    MorphVertexArray vertices;
    float scale;
    uint32_t vertexCount;
    void* vertexIndices;
};

// Array of difference morphs.
struct FffTriDiffMorphArray : MorphAllocator, MorphCount {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x142935f70
void FffTriDiffMorphArray::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    FffTriDiffMorphS* ploc = static_cast<FffTriDiffMorphS*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        new (ploc) FffTriDiffMorphS;
        ++ploc;
    }
}
}   // namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x142936120  bscore/BSTArray.inl:1486
namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_InitialReserve {
// src: PC_PDB_2019 0x142936120
// bool BSTArray<ShortVert,BSScrapArrayAllocator>::InitialReserve(unsigned int aiReserveSize)


// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);



template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	bool InitialReserve(unsigned int aiReserveSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSScrapArrayAllocator)), functor, aiReserveSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<ShortVert, BSScrapArrayAllocator>::InitialReserve(unsigned int);
}   // namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_InitialReserve

// @f4 0x142936350  bscore/BSTArray.inl:380
namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_SetSize {
// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (shared code, called by placeholder as
// BSTArray.h says)
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

// The name as the morph holds it; its destructor only passes on.
struct MorphName {
    BSFixedString sText;

    ~MorphName() {}
};

// The two base destructors of a BSTArray, as real destructors (BSTArray.h does not declare them yet).
struct BSTArrayHeapAllocatorBase : public BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_dtor(this); }
};
struct BSTArrayBaseBase : public BSTArrayBase {
    ~BSTArrayBaseBase() { BSTArrayBase_dtor(this); }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArray2 : public BSTArrayHeapAllocatorBase, public BSTArrayBaseBase {
public:
    ~BSTArray2()
    {
        if (data) {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
    }
};

// One difference morph of a FaceGen tri file.  src: PC_PDB_2019 (class name).  Reasoned fields.
struct FffTriDiffMorphS {
    MorphName sName;
    float fScale;
    float fData0C;
    BSTArray2<unsigned short> kVertices;
    uint64_t uiData28;
    uint64_t uiData30;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x142936350
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            const unsigned int uiCount = size;
            T* pItem = static_cast<T*>(this->data);
            for (unsigned int i = 0; i < uiCount; ++i) { pItem->~T(); ++pItem; }
            this->size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        else bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        if (bResult) ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (bResult) size = aiNewSize;
    return bResult;
}

template bool BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_SetSize

// @f4 0x142936480  bscore/BSTArray.inl:380
namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_SetSize {
// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (shared code, called by placeholder as
// BSTArray.h says)
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

// The name as the morph holds it; its destructor only passes on.
struct MorphName {
    BSFixedString sText;

    ~MorphName() {}
};

// The two base destructors of a BSTArray, as real destructors (BSTArray.h does not declare them yet).
struct BSTArrayHeapAllocatorBase : public BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_dtor(this); }
};
struct BSTArrayBaseBase : public BSTArrayBase {
    ~BSTArrayBaseBase() { BSTArrayBase_dtor(this); }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArray2 : public BSTArrayHeapAllocatorBase, public BSTArrayBaseBase {
public:
    ~BSTArray2()
    {
        if (data) {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
    }
};

// One stat morph of a FaceGen tri file.  src: PC_PDB_2019 (class name).  Reasoned fields.
struct FffTriStatMorphS {
    MorphName sName;
    float fScale;
    float fData0C;
    uint64_t uiData10;
    BSTArray2<unsigned short> kVertices;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x142936480
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            {
            const unsigned int uiCount = size;
            T* pItem = static_cast<T*>(this->data);
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
              }
            }
            this->size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (!bResult) {
            goto tail_p2;
        }
        ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    size = aiNewSize;
    tail_p2:
    return bResult;
}

template bool BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_SetSize
