// Functions of shared/pathfinding/searches/NavMeshSearchMultipleGoals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"

// @f4 0x14078cde0  shared/pathfinding/searches/NavMeshSearchMultipleGoals.cpp:27
// src: PC_PDB_2019 0x14078cde0
// NavMeshSearchMultipleGoals::~NavMeshSearchMultipleGoals() (Shared/Pathfinding/Searches/NavMeshSearchMultipleGoals.cpp):
// frees the goal node keys, then the navmesh search part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    ScrapHeap* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? Local : pHeap; }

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
        BSTArrayBase_dtor(this);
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
