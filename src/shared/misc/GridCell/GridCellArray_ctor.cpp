#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"
#include <string.h>

// src: PC_PDB_2019 0x1401d2b20

extern SettingT<INIPrefSettingCollection> uGridsToLoad;

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* memoryManager, uint32_t* initState);
void* MemoryManager_Allocate(void* memoryManager, size_t size, uint32_t alignment, bool aligned);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void SettingHandlerMap_SettingUpdated(const Setting& setting);

struct GameHeap
{
};

static const GameHeap gameHeap = GameHeap();

inline void* operator new[](size_t size, GameHeap)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline void operator delete[](void*, GameHeap)
{
}

struct GridCell;


template <class T>
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class GridArray
{
public:
    GridArray();
    virtual void Detach(uint32_t x, uint32_t y);

    int32_t iWorldX;
    int32_t iWorldY;
    uint32_t uiLength;
};

class GridCellArray : public GridArray
{
public:
    struct QueuedAttach
    {
        uint32_t x;
        uint32_t y;
    };
    struct QueuedDetach
    {
        uint32_t x;
        uint32_t y;
    };

    GridCellArray();
    virtual void Detach(uint32_t x, uint32_t y);

    GridCell** pGridCellA;
    uint32_t CellAttachDetachQueueDisabled;
    HeapArray<QueuedAttach> QueuedAttachA;
    HeapArray<QueuedDetach> QueuedDetachA;
    NiPoint3 WorldCenter;
    bool bLandAttached;
};

GridCellArray::GridCellArray()
{
    uint32_t& gridsToLoad = uGridsToLoad.uValue.u;
    if (gridsToLoad < 5)
    {
        gridsToLoad = 5;
        SettingHandlerMap_SettingUpdated(uGridsToLoad);
    }
    else if ((gridsToLoad & 1) == 0)
    {
        ++gridsToLoad;
        SettingHandlerMap_SettingUpdated(uGridsToLoad);
    }
    uiLength = uGridsToLoad.uValue.u;
    pGridCellA = new (gameHeap) GridCell*[uGridsToLoad.uValue.u * uGridsToLoad.uValue.u];
    memset(pGridCellA, 0, sizeof(GridCell*) * uiLength * uiLength);
    memset(&WorldCenter, 0, sizeof(WorldCenter));
    CellAttachDetachQueueDisabled = 0;
    bLandAttached = false;
}
