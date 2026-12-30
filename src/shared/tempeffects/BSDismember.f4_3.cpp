// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <Windows.h>
#include "BSTArray.h"
#include "NiPointer.h"
#include "types/NiNode.h"
#include "types/BSSubIndexTriShape.h"

// @f4 0x1402afa50  shared/tempeffects/BSDismember.cpp:823
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};





// BSTArray<NiPointer<BSSubIndexTriShape> >: its destructor is out of line in the game.
class BSSubIndexTriShapePtrArray;
void BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor(BSSubIndexTriShapePtrArray* array);

class BSSubIndexTriShapePtrArray
{
public:
    ~BSSubIndexTriShapePtrArray() { BSTArray_NiPointer_BSSubIndexTriShape_BSTArrayHeapAllocator_dtor(this); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSDismember {
struct DismemberCSData;
}

struct DISMEMBERMENT_CREATION_DATA
{
    ~DISMEMBERMENT_CREATION_DATA();

    char creationData[0xA0];
};

class BGSDismembermentManager
{
public:
    struct DismemberState
    {
        ~DismemberState();

        DISMEMBERMENT_CREATION_DATA CreationData;
        BSTArray<BSDismember::DismemberCSData*> PostProcessShapeDataArray;
        BSSubIndexTriShapePtrArray PostProcessDecalArray;
        NiPointer<NiNode> spPrevLimb;
        NiNode* pLimbRoot;
    };
};

// src: PC_PDB_2019 0x1402afa50
BGSDismembermentManager::DismemberState::~DismemberState()
{
}
