// Functions of bsplatform/BSCreationClubManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <chrono>
#include <stdarg.h>
#include <stdlib.h>
#include <type_traits>
#include "BSTArray.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"

// @f4 0x1425c3f60  bsplatform/BSCreationClubManager.cpp:62
// src: PC_PDB_2019 0x1425c3f60
// BSPlatform::BSCreationClubManager::BSCreationClubManager(apParent, apAccountManager) (BSPlatform/BSCreationClubManager.cpp)

// BSTArrayHeapAllocator::BSTArrayHeapAllocator / ~BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase / ~BSTArrayBase
void BSTArrayHeapAllocator_ctor(void* apAllocator);
void BSTArrayHeapAllocator_dtor(void* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// The allocator and count bases with their (out-of-line) constructors.
template <class Allocator>
struct BSTArrayAllocatorPart : Allocator
{
    BSTArrayAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
    ~BSTArrayAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

struct BSTArrayBasePart : BSTArrayBase
{
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayAllocatorPart<Allocator>, public BSTArrayBasePart
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>, reduced)

namespace BSPlatform
{
    class BSBethesdaPlatform;
    class BSBNetAccountManager;

    // src: PC_PDB_2019 (BSPlatform::BSCreationClubManager)
    class BSCreationClubManager
    {
    public:
        BSCreationClubManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager);

        BSBethesdaPlatform* pParent;                                                   // 00
        BSBNetAccountManager* pAccountManager;                                         // 08
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol> > CachedCategories;   // 10
    };

    BSCreationClubManager::BSCreationClubManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager)
        : pParent(apParent), pAccountManager(apAccountManager)
    {
    }
}
