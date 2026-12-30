// Functions of bspathfinding/BSNavmeshObstacleData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1424fb140  bspathfinding/BSNavmeshObstacleData.cpp:82
// The live count that NiRefObject's destructor drops.
extern "C" long NiRefObject_ms_uiObjects;

// The destructor of BSTArrayBase and the destructor of BSTArrayHeapAllocator are not
// declared in the image, so they are called by placeholder as free functions.
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T, class Allocator>
struct BSTArray {
    Allocator allocator;
    BSTArrayBase base;

    ~BSTArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class NiRefObject {
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    unsigned int uiRefCount;
};

class BSNavmeshObstacleCoverData : public NiRefObject {
public:
    virtual ~BSNavmeshObstacleCoverData();

    BSTArray<struct BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1424fb140
BSNavmeshObstacleCoverData::~BSNavmeshObstacleCoverData()
{
}
