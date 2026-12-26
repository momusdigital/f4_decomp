// src/f4staging/f4blk_140780000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14078cde0
namespace f4m_14078cde0 {
// src: PC_PDB_2019 0x14078cde0
// NavMeshSearchMultipleGoals::~NavMeshSearchMultipleGoals() (Shared/Pathfinding/Searches/NavMeshSearchMultipleGoals.cpp):
// frees the goal node keys, then the navmesh search part.

// BSTArrayBase destructor (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    void* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BSNavmeshSearch, reduced; its destructor is out of line)
class BSNavmeshSearch
{
public:
    virtual ~BSNavmeshSearch();

    char unk008[0x1b8 - 0x008];
};

// src: PC_PDB_2019 (NavMeshSearchMultipleGoals)
class NavMeshSearchMultipleGoals : public BSNavmeshSearch
{
public:
    virtual ~NavMeshSearchMultipleGoals();

    BSScrapArray<unsigned int> GoalNodeKeys;   // 1b8
};

NavMeshSearchMultipleGoals::~NavMeshSearchMultipleGoals()
{
}
}   // namespace f4m_14078cde0
