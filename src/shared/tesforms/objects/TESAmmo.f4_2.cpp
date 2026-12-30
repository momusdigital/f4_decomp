// Functions of shared/tesforms/objects/TESAmmo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14030e620  bscore/BSTArray.inl:1313
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class bhkPhysicsSystem;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSScrapArray<unsigned int>.
class Unknown_IndexArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_IndexArray(uint32_t count)
    {
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }
};

// bhkUtilFunctions::SystemIndexData.  src: PC_PDB_2019 bhkUtilFunctions::SystemIndexData
struct Unknown_Data {
    Unknown_Data() : pOldSystem(0), BodyIdxA(32) {}

    bhkPhysicsSystem* pOldSystem;
    Unknown_IndexArray BodyIdxA;
};

// A BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14030e620
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>::ConstructDefaultItems
    // src: PC_PDB_2019 0x14030e620
    void BSTArray_ConstructDefaultItems_bhkUtilFunctions(uint32_t aiStartIndex, uint32_t aiCount);
};

// Default-constructs aiCount items from aiStartIndex on.
void Unknown_Array::BSTArray_ConstructDefaultItems_bhkUtilFunctions(uint32_t aiStartIndex, uint32_t aiCount)
{
    Unknown_Data* item = static_cast<Unknown_Data*>(pBuffer) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (item) Unknown_Data;
        ++item;
    }
}
