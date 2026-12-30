// Functions of shared/misc/GridCell in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/SearchValue.h"
#include "shared/GridArray.h"
#include "types/TESObjectCELL.h"
#include "types/GridCell.h"
#include "types/RunAnimationsParams.h"
#include "types/TESObjectLAND.h"
#include "types/GridCellArray.h"

// @f4 0x1401d2c30  shared/misc/GridCell.cpp:73
namespace ns_GridCellArray_dtor {
struct MemoryManager;
struct GridCell;
struct GridCellArray;

struct GridSettings
{
    uint8_t settingsHeader[0x100d];
    bool releaseSharedCells;
};

struct ArraySize
{
    uint32_t count;
};

struct GridEntries
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    ArraySize size;
};

struct GridCellArray
{
    const void* dispatch;
    uint32_t width;
    uint32_t height;
    uint64_t gridOrigin;
    GridCell** cells;
    void* cellState;
    GridEntries activeEntries;
    GridEntries pendingEntries;
};

extern const void* GridCellArray_vftable[];
extern GridSettings* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void GridArray_dtor(GridCellArray* grid);
void GridArray_KillAll(GridCellArray* grid);
void TESObjectCELL_KillStatics();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSTArrayHeapAllocator_Deallocate(GridEntries* entries);
void BSTArrayBase_dtor(ArraySize* size);
void BSTArrayHeapAllocator_dtor(GridEntries* entries);

inline void DestroyEntries(GridEntries& entries)
{
    if (entries.entries)
    {
        BSTArrayHeapAllocator_Deallocate(&entries);
        entries.size.count = 0;
    }
    BSTArrayBase_dtor(&entries.size);
    BSTArrayHeapAllocator_dtor(&entries);
}

void GridCellArray_dtor(GridCellArray* grid)
{
    grid->dispatch = GridCellArray_vftable;
    GridArray_KillAll(grid);
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->releaseSharedCells)
        TESObjectCELL_KillStatics();

    GridCell** cells = grid->cells;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cells, false);

    DestroyEntries(grid->pendingEntries);
    DestroyEntries(grid->activeEntries);
    return GridArray_dtor(grid);
}
}   // namespace ns_GridCellArray_dtor

// @f4 0x1401d2d00  shared/misc/GridCell.cpp:85
namespace ns_GridCellArray_Get {
class TESObjectCELL;

struct GridCellArray
{
    virtual ~GridCellArray();
    int32_t centerX;
    int32_t centerY;
    uint32_t length;
    TESObjectCELL** cells;

    TESObjectCELL** GridCellArray_Get(uint32_t x, uint32_t y) const;
};

TESObjectCELL** GridCellArray::GridCellArray_Get(uint32_t aiX, uint32_t aiY) const
{
    if (aiX < length && aiY < length)
        return &cells[aiX * length + aiY];
    return nullptr;
}
}   // namespace ns_GridCellArray_Get

// @f4 0x1401d2d30  shared/misc/GridCell.cpp:102
class DispatchInterface1401d2d30_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};

void GridCellArray_Set_GridCell(uint64_t self, uint64_t aiX, uint64_t aiY, uint64_t apGridCell)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    if (!(static_cast<uint32_t>(aiX) >= value1)) {
        if (!(static_cast<uint32_t>(aiY) >= value1)) {
            if (!(apGridCell == 0)) {
                const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x18);
                const uint64_t value3 = *reinterpret_cast<const uint64_t*>(apGridCell);
                *reinterpret_cast<uint64_t*>(value2 + (static_cast<uint64_t>(((static_cast<uint32_t>(aiX) * value1) + static_cast<uint32_t>(aiY))) * 8)) = value3;
                return;
            }
            const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
            reinterpret_cast<DispatchInterface1401d2d30_26*>(self)->Invoke();
            return;
        }
        return;
    }
    return;
}

// @f4 0x1401d2d70  shared/misc/GridCell.cpp:124
struct Self
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();

    uint8_t  m_auGap08[8];
    uint32_t m_uWidth10;
    uint8_t  m_auGap14[4];
    void**   m_pData18;
};

void GridCellArray_Set_TESObjectCELL(Self* self, uint32_t x, uint32_t y, void* value)
{
    if (value)
    {
        void** p = (x < self->m_uWidth10 && y < self->m_uWidth10)
                 ? &self->m_pData18[x * self->m_uWidth10 + y]
                 : NULL;
        *p = value;
    }
    else
    {
        self->V6();
    }
}

// @f4 0x1401d2db0  shared/misc/GridCell.cpp:139
namespace ns_GridCellArray_GetAttached {
struct TESObjectCELL {
    uint8_t pad00[0x44];
    uint8_t cellState;
};

struct CellGrid {
    uint32_t length;
    TESObjectCELL** cells;

    TESObjectCELL** GetSlot(uint32_t x, uint32_t y)
    {
        if (x < length && y < length) {
            return &cells[y + length * x];
        }
        return 0;
    }
};

struct GridCellArray {
    uint8_t pad00[0x10];
    CellGrid grid;
    bool GetAttached(uint32_t x, uint32_t y);
};

bool GridCellArray::GetAttached(uint32_t aiX, uint32_t aiY)
{
    TESObjectCELL* cell = *grid.GetSlot(aiX, aiY);
    if (cell != 0) {
        return cell->cellState == 8;
    }
    return false;
}
}   // namespace ns_GridCellArray_GetAttached

// @f4 0x1401d2df0  shared/misc/GridCell.cpp:151
struct Cell_1401d2df0
{
    char pad00[0x44];
    uint8_t state;              // 0x44
};

struct Grid_1401d2df0
{
    char pad00[0x10];
    uint32_t dimension;         // 0x10
    char pad14[4];
    Cell_1401d2df0** cells;     // 0x18

    bool GridCellArray_HasAllCellsLoaded();
};

bool Grid_1401d2df0::GridCellArray_HasAllCellsLoaded()
{
    uint32_t count = dimension * dimension;
    bool ready = true;
    for (uint32_t i = 0; i < count && ready; ++i)
    {
        Cell_1401d2df0* cell = cells[i];
        if (!cell || cell->state != 4)
            ready = false;
    }
    return ready;
}

// @f4 0x1401d2e40  shared/misc/GridCell.cpp:167
namespace ns_GridCellArray_HasPendingAttachDetach {
struct GridCellArray
{
    uint8_t unknown000[0x38];
    uint32_t QueuedAttachA_iSize;
    uint8_t unknown03c[0x14];
    uint32_t QueuedDetachA_iSize;
    bool HasPendingAttachDetach();
};

bool GridCellArray::HasPendingAttachDetach()
{
    if (QueuedDetachA_iSize == 0 && QueuedAttachA_iSize == 0)
        return false;
    return true;
}
}   // namespace ns_GridCellArray_HasPendingAttachDetach

// @f4 0x1401d2e60  shared/misc/GridCell.cpp:191
void GridArray_Init();
void TESObjectCELL_InitStatics();

void GridCellArray_Init(void*, uint8_t value2)
{
    GridArray_Init();
    if (value2 != 0) {
        TESObjectCELL_InitStatics();
    }
}

// @f4 0x1401d2e90  shared/misc/GridCell.cpp:206
namespace ns_GridCellArray_KillAll {
// Kills every cell of the grid as any grid array does, then the cells' statics while the data handler is clearing its data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESDataHandler); clearingData after CommonLibF4 TESDataHandler.h
class TESDataHandler
{
public:
    unsigned char unknown000[0x100D];
    bool clearingData;   // 100D
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::singleton (src: CommonLibF4 TESDataHandler.h id 711558; F4SE GameData.cpp)

void TESObjectCELL_KillStatics();   // kills the cells' statics

// src: RTTI (GridArray)
class GridArray
{
public:
    virtual ~GridArray();
    void GridArray_KillAll();   // the grid array's own KillAll
};

// src: RTTI (GridCellArray)
class GridCellArray : public GridArray
{
public:
    void GridCellArray_KillAll();
};

void GridCellArray::GridCellArray_KillAll()
{
    GridArray::GridArray_KillAll();
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->clearingData)
        TESObjectCELL_KillStatics();
}
}   // namespace ns_GridCellArray_KillAll

// @f4 0x1401d2ec0  shared/misc/GridCell.cpp:221
struct GridPosition {
    float x;
    float y;
    float z;
};

struct GridMover {
    uint8_t unk00[0x58];
    GridPosition position;
    bool moving;
};

bool GridArray_SetCenter(GridMover* mover, int32_t cellX, int32_t cellY);
void TESObjectCELL_MoveExteriorWorld(GridPosition* position);

// Moves to the given cell (4096 units per cell); false when the cell did not change.
bool GridCellArray_SetCenter(GridMover* mover, int32_t cellX, int32_t cellY) {
    if (GridArray_SetCenter(mover, cellX, cellY)) {
        mover->position.x = static_cast<float>(cellX << 12);
        mover->position.y = static_cast<float>(cellY << 12);
        mover->position.z = 0.0f;
        TESObjectCELL_MoveExteriorWorld(&mover->position);
        mover->moving = false;
        return true;
    }
    return false;
}

// @f4 0x1401d30c0  shared/misc/GridCell.cpp:274
namespace ns_GridCellArray_ClearItem {
// Clears a cell slot of the grid (no bounds: a null slot) and the flag at +0x64.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (GridArray)
class GridArray
{
public:
    virtual ~GridArray();

    unsigned char unknown008[0x8];
};

// src: RTTI (GridCellArray); its fields are named by their offset
class GridCellArray : public GridArray
{
public:
    // The slot of a cell, or null outside the grid.
    TESObjectCELL** GetCellSlot(uint32_t x, uint32_t y)
    {
        if (x < iDimension && y < iDimension)
            return &pGridCellA[x * iDimension + y];
        return NULL;
    }

    void ClearItem(uint32_t x, uint32_t y);

    uint32_t iDimension;          // 010
    TESObjectCELL** pGridCellA;   // 018
    unsigned char unknown020[0x44];
    bool bLandAttached;              // 064
};

void GridCellArray::ClearItem(uint32_t aiX, uint32_t aiY)
{
    *GetCellSlot(aiX, aiY) = NULL;
    bLandAttached = false;
}
}   // namespace ns_GridCellArray_ClearItem

// @f4 0x1401d3100  shared/misc/GridCell.cpp:289
namespace ns_GridCellArray_MoveItem {
// GridCell holds the loaded cell bound to one slot of the world grid.

// GridArray owns the grid dimensions and the virtual interface of the grid.
class GridArray {
public:
    virtual void Virtual0() = 0;
    virtual void DetachAll() = 0;
    virtual void KillAll() = 0;
    virtual void SetCenter() = 0;
    virtual void Shift() = 0;
    virtual void Detach() = 0;
    virtual void AttachCell(unsigned aiX, unsigned aiY) = 0;

    uint64_t pCellData;
    uint32_t uiGridSize;
};

class GridCellArray : public GridArray {
public:
    virtual void MoveItem(unsigned aiX1, unsigned aiY1, unsigned aiX2, unsigned aiY2);

    GridCell* pGridCellA;
    uint32_t CellAttachDetachQueueDisabled;
};

// src: PC_PDB_2019 0x1401d3100
void GridCellArray::MoveItem(unsigned aiX1, unsigned aiY1, unsigned aiX2, unsigned aiY2)
{
    const unsigned size = uiGridSize;
    GridCell* pSource;
    if (aiX1 < size && aiY1 < size)
        pSource = &pGridCellA[aiX1 * size + aiY1];
    else
        pSource = 0;

    if (aiX2 >= size || aiY2 >= size)
        return;

    if (pSource)
        pGridCellA[aiX2 * size + aiY2] = *pSource;
    else
        AttachCell(aiX2, aiY2);
}
}   // namespace ns_GridCellArray_MoveItem

// @f4 0x1401d3160  shared/misc/GridCell.cpp:299
namespace ns_GridCellArray_SwapItem {


// src: RTTI, base of GridCellArray
class GridArray
{
public:
    virtual ~GridArray();
    virtual void DetachAll();
    virtual void KillAll();
    virtual void SetCenter();
    virtual void Shift();
    virtual void Slot05();
    virtual void Detach(unsigned int x, unsigned int y); // src: PC_PDB_2019 0x1401d2f40
    virtual void MoveItem(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2); // src: PC_PDB_2019 0x1401d3100
    virtual void SwapItem(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2);

protected:
    int centerX; // src: reasoned, grid center coordinates
    int centerY;
    unsigned int gridLength; // src: reasoned, coordinate bound and row stride
};

// src: PC_PDB_2019, GridCellArray layout and Get declaration
class GridCellArray : public GridArray
{
public:
    void Detach(unsigned int x, unsigned int y) override; // src: PC_PDB_2019 0x1401d2f40
    void SwapItem(unsigned int aiX1, unsigned int aiY1, unsigned int aiX2, unsigned int aiY2) override;

private:
    GridCell* Get(unsigned int x, unsigned int y) const
    {
        if (x < gridLength && y < gridLength)
            return &pGridCellA[gridLength * x + y];
        return nullptr;
    }

    void Set(unsigned int x, unsigned int y, const GridCell* item) // src: reasoned, assigns or detaches the cell at a grid coordinate
    {
        if (x < gridLength && y < gridLength)
        {
            if (item)
                pGridCellA[gridLength * x + y] = *item;
            else
                Detach(x, y);
        }
    }

    GridCell* pGridCellA;
};

// src: PC_PDB_2019 0x1401d3160
void GridCellArray::SwapItem(unsigned int aiX1, unsigned int aiY1, unsigned int aiX2, unsigned int aiY2)
{
    const GridCell first = *Get(aiX1, aiY1);
    // Q14: Guard the second lookup with the column bound.
    const GridCell* second = aiX2 < gridLength ? Get(aiX2, aiY2) : nullptr;
    Set(aiX1, aiY1, second);
    Set(aiX2, aiY2, &first);
}
}   // namespace ns_GridCellArray_SwapItem

// @f4 0x1401d3320  shared/misc/GridCell.cpp:337
namespace ns_GridCellArray_UpdateDistantLandBlending {
struct GridCellArray {
    uint8_t unk00[0x10];
    uint32_t iDimension;
    uint8_t unk14[4];
    void** pGridCellA;
    void UpdateDistantLandBlending();
};

void* TESObjectCELL_GetLand(void* object);
void TESObjectLAND_InitDistantTextureBlending(void* object);

void GridCellArray::UpdateDistantLandBlending()
{
    uint32_t size = iDimension;
    for (uint32_t row = 0; row < size; ++row)
    {
        for (uint32_t col = 0; col < size; ++col)
        {
            uint32_t count = iDimension;
            if (row >= count || col >= count)
                continue;
            void** cell = &pGridCellA[row * count + col];
            if (cell == 0)
                continue;
            void* object = *cell;
            if (object == 0)
                continue;
            TESObjectLAND_InitDistantTextureBlending(TESObjectCELL_GetLand(object));
        }
    }
}
}   // namespace ns_GridCellArray_UpdateDistantLandBlending

// @f4 0x1401d33a0  shared/misc/GridCell.cpp:358
namespace ns_GridCellArray_RunReferenceMovement {
// One grid slot.  src: reasoned name
struct GridNode;

// The square grid: the edge count at +0x10 and the row-major cell array at
// +0x18.  src: reasoned name
struct GridCellArray
{
    char pad00[0x10];
    uint32_t iDimension;   // +0x10
    char pad14[4];
    GridNode** pGridCellA; // +0x18

    // Returns the addressed cell slot, or NULL when either index is out of
    // range.  src: reasoned name
    GridNode** Get(uint32_t iRow, uint32_t iColumn)
    {
        if (iRow >= iDimension || iColumn >= iDimension)
            return NULL;
        return &pGridCellA[iRow * iDimension + iColumn];
    }
    void RunReferenceMovement(void* pArg);
};

// Applies the grid node to the argument.  src: reasoned name
extern "C" void TESObjectCELL_RunReferenceMovement(GridNode* pNode, void* pArg);

// Visits every populated cell of the square grid.  src: reasoned name
void GridCellArray::RunReferenceMovement(void* arOutRefsToMoveToNewSpacesA)
{
    for (uint32_t iRow = 0; iRow < iDimension; ++iRow)
    {
        for (uint32_t iColumn = 0; iColumn < iDimension; ++iColumn)
        {
            GridNode** ppCell = Get(iRow, iColumn);
            if (ppCell != NULL && *ppCell != NULL)
                TESObjectCELL_RunReferenceMovement(*ppCell, arOutRefsToMoveToNewSpacesA);
        }
    }
}
}   // namespace ns_GridCellArray_RunReferenceMovement

// @f4 0x1401d35d0  shared/misc/GridCell.cpp:420
namespace ns_GridCellArray_UpdateManagedNodes {
struct GridCell;
struct TaskQueue;

void TESObjectCELL_UpdateManagedNodes(GridCell* cell, float delta);
void BSJobs_JobList_AddJob(TaskQueue* queue, void (*task)(GridCell*), GridCell* cell, void* extra);
void UpdateManagedNodesJob_address(GridCell* cell);

// Square grid of cell pointers.
struct GridCellArray
{
    uint8_t pad00[0x10];
    uint32_t iDimension;  // 0x10
    uint32_t pad14;
    GridCell** pGridCellA;    // 0x18

    GridCell** GetCell(uint32_t row, uint32_t column) const
    {
        return (row < iDimension && column < iDimension) ? &pGridCellA[row * iDimension + column] : 0;
    }

    void GridCellArray_UpdateManagedNodes(float delta, TaskQueue* queue);
};

// Updates every cell, either directly or by queueing the update task.
void GridCellArray::GridCellArray_UpdateManagedNodes(float afTime, TaskQueue* apJobList)
{
    uint32_t count = iDimension;
    for (uint32_t row = 0; row < count; ++row)
    {
        for (uint32_t column = 0; column < count; ++column)
        {
            GridCell* cell = *GetCell(row, column);
            if (cell)
            {
                if (apJobList)
                    BSJobs_JobList_AddJob(apJobList, UpdateManagedNodesJob_address, cell, 0);
                else
                    TESObjectCELL_UpdateManagedNodes(cell, afTime);
            }
        }
    }
}
}   // namespace ns_GridCellArray_UpdateManagedNodes

// @f4 0x1401d3690  shared/misc/GridCell.cpp:458
namespace ns_GridCellArray_RunAnimations {
// src: PC_PDB_2019 0x1401d3690



struct GridCell
{
	TESObjectCELL* pCell;
};

class GridArray
{
public:
	void* pUnknown0;
	void* pUnknown8;
	unsigned int iGridSize;
	unsigned int iUnknown14;
};

class GridCellArray : public GridArray
{
public:
	void RunAnimations(const RunAnimationsParams& arParams) const;

	const GridCell* Get(unsigned int aiX, unsigned int aiY) const
	{
		if (aiX >= iGridSize || aiY >= iGridSize) {
			return 0;
		}
		return &pGridCellA[aiX * iGridSize + aiY];
	}

	GridCell* pGridCellA;
};

void GridCellArray::RunAnimations(const RunAnimationsParams& arParams) const
{
	for (unsigned int uiX = 0; uiX < iGridSize; uiX++) {
		for (unsigned int uiY = 0; uiY < iGridSize; uiY++) {
			TESObjectCELL* pCell = Get(uiX, uiY)->pCell;
			if (pCell) {
				pCell->RunAnimations(arParams);
			}
		}
	}
}
}   // namespace ns_GridCellArray_RunAnimations

// @f4 0x1401d3720  shared/misc/GridCell.cpp:477
namespace ns_GridCellArray_ShowLandBorders {



class GridCellArray : public GridArray
{
public:
    TESObjectCELL** ppCells;  // +0x18

    TESObjectCELL** GetCellPtr(unsigned int x, unsigned int y)
    {
        if (x < uiDimension && y < uiDimension)
            return &ppCells[x * uiDimension + y];
        return 0;
    }
    void ShowLandBorders(bool abShow);
};

void GridCellArray::ShowLandBorders(bool abShow)
{
    for (unsigned int x = 0; x < uiDimension; ++x)
    {
        for (unsigned int y = 0; y < uiDimension; ++y)
        {
            TESObjectCELL* pCell = *GetCellPtr(x, y);
            if (pCell && pCell->cCellState == 8)
            {
                TESObjectLAND* pLand = pCell->GetLand();
                if (pLand)
                    pLand->DrawLandBorder(abShow, 0);
            }
        }
    }
}
}   // namespace ns_GridCellArray_ShowLandBorders

// @f4 0x1401d38a0  shared/misc/GridCell.cpp:600


void GridCellArray_PerformQueuedCellAttachDetach(GridCellArray*, unsigned char);

void GridCellArray::EnableQueuedCellAttachDetach(bool auiArg1)
{
	if ((unsigned char)auiArg1)
	{
	--CellAttachDetachQueueDisabled;
	return;
	}
	if (!CellAttachDetachQueueDisabled)
	{
	GridCellArray_PerformQueuedCellAttachDetach(this, 1);
	}
	++CellAttachDetachQueueDisabled;
}

// @f4 0x1401d3b90  shared/misc/GridCell.cpp:724
namespace ns_GridCellArray_ReleaseCell {

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return static_cast<T*>(this->data); }

    template <class K>
    uint32_t Find(const K& item)
    {
        uint32_t count = size;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
            if (begin()[i] == item) {
                found = i;
            }
        }
        return found;
    }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (this->data) {
                size = 0;
            }
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator, class K>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const K& arValue);


// src: PC_PDB_2019 (class name)
class GridArray {
public:
    virtual ~GridArray();
    virtual void KillAll();
    virtual bool SetCenter(int32_t x, int32_t y);
    virtual void Shift(int32_t x, int32_t y);  // src: reasoned name
    virtual void MoveItem(uint32_t fromX, uint32_t fromY, uint32_t toX, uint32_t toY);  // src: reasoned name
    virtual void SwapItem(uint32_t aX, uint32_t aY, uint32_t bX, uint32_t bY);  // src: reasoned name
    virtual void ClearItem(uint32_t x, uint32_t y);  // src: reasoned name

    int32_t iWorldX;  // src: reasoned name
    int32_t iWorldY;  // src: reasoned name
    uint32_t uiDimension;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class GridCellArray : public GridArray {
public:
    class QueuedAttach {
    public:
        TESObjectCELL* pCell;  // src: reasoned name
        uint64_t unk08;
        bool operator==(TESObjectCELL* apCell) const { return pCell == apCell; }
    };
    class QueuedDetach {
    public:
        TESObjectCELL* pCell;  // src: reasoned name
        uint64_t unk08;
        bool operator==(TESObjectCELL* apCell) const { return pCell == apCell; }
    };

    GridCell* GetCell(uint32_t x, uint32_t y)
    {
        if (x < uiDimension && y < uiDimension) {
            return &pGridCellA[x * uiDimension + y];
        }
        return 0;
    }

    void ReleaseCell(TESObjectCELL* apCell);

    GridCell* pGridCellA;
    uint32_t CellAttachDetachQueueDisabled;
    BSTArray<QueuedAttach, BSTArrayHeapAllocator> QueuedAttachA;
    BSTArray<QueuedDetach, BSTArrayHeapAllocator> QueuedDetachA;
};

extern BSSpinLock AttachDetachQueueLock;  // AttachDetachQueueLock

// src: PC_PDB_2019 0x1401d3b90
void GridCellArray::ReleaseCell(TESObjectCELL* apCell)
{
    // The queues and the grid are searched with a copy; the parameter itself is handed to RemoveFirstEqual.
    TESObjectCELL* pCell = apCell;
    AttachDetachQueueLock.Lock();
    if (QueuedAttachA.size) {
        RemoveFirstEqual(QueuedAttachA, apCell);
    }
    if (QueuedDetachA.size) {
        uint32_t found = QueuedDetachA.Find(pCell);
        if (found != 0xFFFFFFFF) {
            QueuedDetachA.RemoveAt(found);
        }
    }
    for (uint32_t x = 0; x < uiDimension; ++x) {
        for (uint32_t y = 0; y < uiDimension; ++y) {
            if (GetCell(x, y)->pCell == pCell) {
                ClearItem(x, y);
            }
        }
    }
    AttachDetachQueueLock.Unlock();
}
}   // namespace ns_GridCellArray_ReleaseCell

// @f4 0x1401d3cf0  shared/misc/GridCell.cpp:178
extern const float fCellAppTime;

void UpdateManagedNodesJob(TESObjectCELL* cell)
{
    if (cell)
        cell->UpdateManagedNodes(fCellAppTime);
}

// @f4 0x1401d3d10  shared/misc/GridCell.cpp:624
namespace ns_GridCell_lambda_ecdd78d9_operator_call {
uint64_t TESObjectCELL_AttachToWorld(uint64_t, uint64_t);
uint64_t TESObjectCELL_AttachModels(uint64_t, uint8_t);
uint64_t TESObjectCELL_RegisterCombinedObjectVisibility(uint64_t);

extern uint64_t tes_2;

uint64_t GridCell_lambda_ecdd78d9_operator_call(uint64_t self, uint64_t apCell)
{
    const uint64_t value1 = tes_2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    TESObjectCELL_AttachToWorld(apCell, value2);
    TESObjectCELL_AttachModels(apCell, 1);
    return TESObjectCELL_RegisterCombinedObjectVisibility(apCell);
}
}   // namespace ns_GridCell_lambda_ecdd78d9_operator_call

// @f4 0x1401d3d50  shared/misc/GridCell.cpp:632
namespace ns_GridCell_lambda_ecdd78d9_helper_func_cdecl {
uint64_t TESObjectCELL_AttachToWorld(uint64_t, uint64_t);
uint64_t TESObjectCELL_AttachModels(uint64_t, uint8_t);
uint64_t TESObjectCELL_RegisterCombinedObjectVisibility(uint64_t);

extern uint64_t tes_2;

uint64_t GridCell_lambda_ecdd78d9_helper_func_cdecl(uint64_t apCell)
{
    const uint64_t value1 = tes_2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    TESObjectCELL_AttachToWorld(apCell, value2);
    TESObjectCELL_AttachModels(apCell, 1);
    return TESObjectCELL_RegisterCombinedObjectVisibility(apCell);
}
}   // namespace ns_GridCell_lambda_ecdd78d9_helper_func_cdecl

// @f4 0x1401d3db0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GridCell_lambda_56d7cc77_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool GridCell_lambda_56d7cc77_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_GridCell_lambda_56d7cc77_operator_call

// @f4 0x1401d3e30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_GridCell_lambda_b5814f10_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool GridCell_lambda_b5814f10_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_GridCell_lambda_b5814f10_operator_call

// @f4 0x1401d3f00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GridCell_lambda_d5cb1a2a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GridCell_lambda_d5cb1a2a_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_GridCell_lambda_d5cb1a2a_operator_call

// @f4 0x1401d3f50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GridCell_lambda_d5cb1a2a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GridCell_lambda_d5cb1a2a_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_GridCell_lambda_d5cb1a2a_helper_func_cdecl

// @f4 0x1401d3fd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GridCell_lambda_700ae992_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool GridCell_lambda_700ae992_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_GridCell_lambda_700ae992_operator_call

// @f4 0x1401d3ff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_GridCell_lambda_700ae992_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool GridCell_lambda_700ae992_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_GridCell_lambda_700ae992_helper_func_cdecl

// @f4 0x1401d4020  bscore/bstarrayalg.h:351
namespace ns_AddUnique_GridCellArray_QueuedAttach_BSTArrayHeapAllocator {
struct QueuedAttach
{
    void* pCell;
    void* value;
};

struct KeyedArray
{
    QueuedAttach* data;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    uint32_t Find(const QueuedAttach& entry) const
    {
        uint32_t found = UINT32_MAX;
        uint32_t index = 0;
        for (; index < size && found == UINT32_MAX; ++index)
        {
            if (data[index].pCell == entry.pCell)
                found = index;
        }
        return found;
    }
};

uint32_t BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_Add(KeyedArray* entries, QueuedAttach* entry);

uint32_t AddUnique_GridCellArray_QueuedAttach_BSTArrayHeapAllocator(KeyedArray* arArray, QueuedAttach* arValue)
{
    uint32_t found = arArray->Find(*arValue);
    if (found == UINT32_MAX)
        found = BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_Add(arArray, arValue);
    return found;
}
}   // namespace ns_AddUnique_GridCellArray_QueuedAttach_BSTArrayHeapAllocator

// @f4 0x1401d4080  bscore/bstarrayalg.h:351
namespace ns_AddUnique_GridCellArray_QueuedDetach_BSTArrayHeapAllocator {
// Keyed slot: the key and its value.
struct KeyedSlot
{
    void* key;
    void* value;  // 0x08
};

// Array of keyed slots.
struct KeyedSlotArray
{
    KeyedSlot* data;
    uint64_t capacity;  // 0x08
    uint32_t size;      // 0x10

    int Find(void* const& key) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size && index == -1; ++i)
        {
            if (data[i].key == key)
                index = i;
        }
        return index;
    }

    int AddUnique_GridCellArray_QueuedDetach_BSTArrayHeapAllocator(void* const& key);
};

int BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_Add(KeyedSlotArray* slots, void* const& key);

// Index of the slot with the key, adding one when there is none.
int KeyedSlotArray::AddUnique_GridCellArray_QueuedDetach_BSTArrayHeapAllocator(void* const& arValue)
{
    int index = Find(arValue);
    if (index == -1)
        index = BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_Add(this, arValue);
    return index;
}
}   // namespace ns_AddUnique_GridCellArray_QueuedDetach_BSTArrayHeapAllocator

// @f4 0x1401d4140  bscore/bstarrayalg.h:197
namespace ns_Find_QueuedAttach_TESObjectCELL {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_QueuedAttach_TESObjectCELL(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (; aiStartIndex < count; ++aiStartIndex)
    {
        if (result != -1)
            break;
        if (arArray->entries[aiStartIndex].value == arValue->value)
            result = (int)aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_QueuedAttach_TESObjectCELL

// @f4 0x1401d4190  bscore/bstarrayalg.h:197
struct ArrayKey;

struct KeyEntry
{
    ArrayKey* key;
    void* value;
};

struct KeyArray
{
    KeyEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

uint32_t Find_GridCellArray_QueuedAttach_ArrayEqualFunctor(const KeyArray* array, ArrayKey* const* key, uint32_t first)
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = first; index < array->count && found == UINT32_MAX; ++index)
    {
        if (array->entries[index].key == *key)
            found = index;
    }

    return found;
}

// @f4 0x1401d41e0  bscore/bstarrayalg.h:220
namespace ns_Find_GridCellArray_QueuedAttach_BSTArray {
struct Entry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_GridCellArray_QueuedAttach_BSTArray(SearchArray* arArray, SearchValue* arValue)
{
    int found = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (arArray->entries[i].value == arValue->value)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_GridCellArray_QueuedAttach_BSTArray

// @f4 0x1401d4230  bscore/bstarrayalg.h:197
namespace ns_Find_GridCellArray_QueuedDetach_ArrayEqualFunctor {
struct KeyedEntry
{
    const void* key;
    void* value;
};

struct KeyedArray
{
    const KeyedEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

uint32_t Find_GridCellArray_QueuedDetach_ArrayEqualFunctor(const KeyedArray* arArray, const void* const& arValue, uint32_t aiStartIndex)
{
    uint32_t found = UINT32_MAX;
    const uint32_t count = arArray->count;
    for (uint32_t index = aiStartIndex; index < count && found == UINT32_MAX; ++index)
    {
        if (arArray->entries[index].key == arValue)
        {
            found = index;
        }
    }
    return found;
}
}   // namespace ns_Find_GridCellArray_QueuedDetach_ArrayEqualFunctor

// @f4 0x1401d4280  bscore/bstarrayalg.h:220
namespace ns_Find_GridCellArray_QueuedDetach_BSTArray {
struct Entry
{
    void* key;
    void* value;
};

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t Find_GridCellArray_QueuedDetach_BSTArray(Array* arArray, void** arValue)
{
    uint32_t result = 0xffffffff;
    for (uint32_t i = 0; i < arArray->base.size && result == 0xffffffff; ++i)
    {
        if (((Entry*)arArray->data)[i].key == *arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_GridCellArray_QueuedDetach_BSTArray

// @f4 0x1401d42d0  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_GridCellArray_QueuedAttach_ArrayEqualFunctor_TESObjectCELL {
// RemoveFirstEqual_GridCellArray_QueuedAttach_ArrayEqualFunctor_TESObjectCELL: removes the pair whose key is the given one from an array of key/value pairs and says whether one was
// there: the first matching pair is found, and the pairs after it move down one place (an array of one pair is just
// emptied). The array uses include/ BSTArray.h; the pair is a private stand-in in own words.

struct KeyValuePair
{
    void* key;
    void* value;
};

struct PairArray
{
    bool RemoveFirstEqual_GridCellArray_QueuedAttach_ArrayEqualFunctor_TESObjectCELL(void* const& key);

    uint32_t Find(void* const& key) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<KeyValuePair*>(allocator.data)[i].key == key)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(KeyValuePair));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool PairArray::RemoveFirstEqual_GridCellArray_QueuedAttach_ArrayEqualFunctor_TESObjectCELL(void* const& arValue)
{
    uint32_t index = Find(arValue);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_GridCellArray_QueuedAttach_ArrayEqualFunctor_TESObjectCELL

// @f4 0x1401d4370  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_GridCellArray_QueuedAttach {
// Removes the first 16-byte entry whose key equals *key from a BSTArray; returns whether one was found.
// src: reasoned name unknown; kept as the placeholder.

struct ArrayEntry {
    void* key;
    void* value;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool RemoveFirstEqual_GridCellArray_QueuedAttach(EntryArray* arArray, void* const* arValue)
{
    int index = -1;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == -1; ++i) {
        if (static_cast<ArrayEntry*>(arArray->allocator.data)[i].key == *arValue)
            index = i;
    }
    if (index != -1) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data)
                arArray->base.size = 0;
        } else {
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, arArray->base.size - index - 1, sizeof(ArrayEntry));
            --arArray->base.size;
        }
    }
    return index != -1;
}
}   // namespace ns_RemoveFirstEqual_GridCellArray_QueuedAttach

// @f4 0x1401d4410  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_GridCellArray_QueuedDetach_ArrayEqualFunctor {
// RemoveFirstEqual_GridCellArray_QueuedDetach_ArrayEqualFunctor: removes the pair whose key is the given one from an array of key/value pairs and says whether one was
// there: the first matching pair is found, and the pairs after it move down one place (an array of one pair is just
// emptied). The array uses include/ BSTArray.h; the pair is a private stand-in in own words.

struct KeyValuePair
{
    void* key;
    void* value;
};

struct PairArray
{
    bool RemoveFirstEqual_GridCellArray_QueuedDetach_ArrayEqualFunctor(void* const& key);

    uint32_t Find(void* const& key) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<KeyValuePair*>(allocator.data)[i].key == key)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(KeyValuePair));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool PairArray::RemoveFirstEqual_GridCellArray_QueuedDetach_ArrayEqualFunctor(void* const& arValue)
{
    uint32_t index = Find(arValue);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_GridCellArray_QueuedDetach_ArrayEqualFunctor

// @f4 0x1401d44b0  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_GridCellArray_QueuedDetach {
// RemoveFirstEqual_GridCellArray_QueuedDetach: removes the pair whose key is the given one from an array of key/value pairs and says whether one was
// there: the first matching pair is found, and the pairs after it move down one place (an array of one pair is just
// emptied). The array uses include/ BSTArray.h; the pair is a private stand-in in own words.

struct KeyValuePair
{
    void* key;
    void* value;
};

struct PairArray
{
    bool RemoveFirstEqual_GridCellArray_QueuedDetach(void* const& key);

    uint32_t Find(void* const& key) const
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<KeyValuePair*>(allocator.data)[i].key == key)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
            Clear();
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(KeyValuePair));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool PairArray::RemoveFirstEqual_GridCellArray_QueuedDetach(void* const& arValue)
{
    uint32_t index = Find(arValue);
    if (index != 0xFFFFFFFF)
        RemoveAt(index);
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_GridCellArray_QueuedDetach

// @f4 0x1401d4550  bscore/BSTArray.inl:43
namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_ctor

// @f4 0x1401d4570  bscore/BSTArray.inl:43
namespace ns_BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_ctor

// @f4 0x1401d45f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_dtor {
struct GridCellArray_QueuedAttach;  // GridCellArray::QueuedAttach
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedAttachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GridCellArray_QueuedAttachArray::BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_dtor

// @f4 0x1401d4630  bscore/BSTArray.inl:155
namespace ns_BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_dtor {
struct GridCellArray_QueuedDetach;  // GridCellArray::QueuedDetach
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedDetachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GridCellArray_QueuedDetachArray::BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_dtor

// @f4 0x1401d47a0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void GridCellArray_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* GridCellArray_scalar_deleting_dtor(void* object, uint32_t flags)
{
    GridCellArray_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1401d4800  bscore/BSTArray.inl:584
namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_Add {
// The stored pair.
struct QueuedAttach {
    uint64_t pCell;
    uint64_t value;
};

// A BSTArray of 16-byte entries: the heap block followed by the element count.
struct EntryArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Appends a copy of the entry, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_Add(EntryArray* array, const QueuedAttach* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    uint32_t index = array->base.AddUninitialized(allocator, array->heap.capacity, sizeof(QueuedAttach));
    if (index != uint32_t(-1)) {
        QueuedAttach* slot = static_cast<QueuedAttach*>(array->heap.data) + index;
        if (slot)
            *slot = *aValue;
    }
    return index;
}
}   // namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_Add

// @f4 0x1401d4870  bscore/BSTArray.inl:584
namespace ns_BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name
struct QueuedDetach
{
    void* pCell;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_Add(PairEntryArray* array, const QueuedDetach& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(aValue));
    if (index != uint32_t(-1))
        ::new (static_cast<QueuedDetach*>(array->data) + index) QueuedDetach(aValue);
    return index;
}
}   // namespace ns_BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_Add

// @f4 0x1401d48e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_QueuedAttach {
struct GridCellArray_QueuedAttach;  // GridCellArray::QueuedAttach

// BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedAttachArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GridCellArray_QueuedAttachArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GridCellArray::QueuedAttach) */);
}
}   // namespace ns_BSTArray_AddUninitialized_QueuedAttach

// @f4 0x1401d4920  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_QueuedDetach {
struct GridCellArray_QueuedDetach;  // GridCellArray::QueuedDetach

// BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedDetachArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GridCellArray_QueuedDetachArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GridCellArray::QueuedDetach) */);
}
}   // namespace ns_BSTArray_AddUninitialized_QueuedDetach

// @f4 0x1401d4960  bscore/BSTArray.inl:1188
namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_Clear {
struct GridCellArray_QueuedAttach;  // GridCellArray::QueuedAttach

// BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedAttachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GridCellArray_QueuedAttachArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_Clear

// @f4 0x1401d4990  bscore/BSTArray.inl:1188
namespace ns_BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_Clear {
struct GridCellArray_QueuedDetach;  // GridCellArray::QueuedDetach

// BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedDetachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GridCellArray_QueuedDetachArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_Clear

// @f4 0x1401d49e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_MoveItems {
struct GridCellArray_QueuedAttach;  // GridCellArray::QueuedAttach

// BSTArray<GridCellArray::QueuedAttach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedAttachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GridCellArray_QueuedAttachArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(GridCellArray::QueuedAttach) */);
}
}   // namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_MoveItems

// @f4 0x1401d4a10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_MoveItems {
struct GridCellArray_QueuedDetach;  // GridCellArray::QueuedDetach

// BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator>
struct GridCellArray_QueuedDetachArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GridCellArray_QueuedDetachArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(GridCellArray::QueuedDetach) */);
}
}   // namespace ns_BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_MoveItems

// @f4 0x1401d4a40  bscore/BSTArray.inl:1040
namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_Remove {
struct ArrayEntry;

struct EntryArray
{
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_Remove(uint32_t first, uint32_t removeCount);
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry* entries, uint32_t destination,
    uint32_t source, uint32_t moveCount, uint32_t entrySize);

void EntryArray::BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t* countField = &count;
    if (aiHowMany == *countField)
    {
        if (entries)
            *countField = 0;
    }
    else
    {
        BSTArrayBase_MoveItems(countField, entries, aiIndex, aiIndex + aiHowMany,
            *countField - aiIndex - aiHowMany, 16);
        *countField -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_GridCellArray_QueuedAttach_BSTArrayHeapAllocator_Remove

// @f4 0x1401d4aa0  bscore/BSTArray.inl:1040
void BSTArray_GridCellArray_QueuedDetach_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}

// @f4 0x1429b2130  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GridCell {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GridCell;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GridCell(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GridCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GridCell

// @f4 0x1429b2140  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GridCell {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GridCell;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GridCell(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GridCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GridCell

// @f4 0x1429b2150  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GridCell;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GridCell(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GridCell);
}

// @f4 0x1429b2160  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GridCell {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GridCell;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GridCell(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GridCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GridCell

// @f4 0x1429b2170  shared/misc/GridCell.cpp:48
extern int AttachDetachQueueLock_uiLockCount;

void init_AttachDetachQueueLock()
{
    AttachDetachQueueLock_uiLockCount = 0;
}

// @f4 0x1429b2180  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_GridCell[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_GridCell()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_GridCell, 0);
}

// @f4 0x1429b2250  shared/misc/GridCell.cpp:43
namespace ns_init_bQueueCellAttachDetach {
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct RegisteredItem;

struct Registry
{
    virtual void Unk00();
    virtual void Register(RegisteredItem* item);
};

extern Registry*      SettingT_INISettingCollection_pCollection;
extern RegisteredItem bQueueCellAttachDetach;

void SettingT_INISettingCollection_InitCollection();
void atexit_bQueueCellAttachDetach();                   // exit-time clean-up for this initialiser
int  atexit_atonexit(void (*function)()); // atexit

// Start-up initialiser: registers a static item under memory context 0x63 and schedules its clean-up.
void init_bQueueCellAttachDetach()
{
    uint32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&bQueueCellAttachDetach);
    etMemContextS = previous;
    atexit_atonexit(atexit_bQueueCellAttachDetach);
}
}   // namespace ns_init_bQueueCellAttachDetach

// @f4 0x1429b22b0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_GridCell;
extern float fBS2HkScaleSC_GridCell;

float init_bhkConvert_fBS2HkScaleSC_GridCell()
{
    fBS2HkScaleSC_GridCell = 1.0f / fHk2BSScaleSC_GridCell;
    return 1.0f / fHk2BSScaleSC_GridCell;
}

// @f4 0x1429b2330  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_GridCell {
extern "C" float fBS2HkScaleSC_GridCell;
extern "C" float vBS2HkScaleSC_GridCell;
extern "C" float vBS2HkScaleSC_m128_f32_1_GridCell;
extern "C" float vBS2HkScaleSC_m128_f32_2_GridCell;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_GridCell()
{
    float v = fBS2HkScaleSC_GridCell;
    vBS2HkScaleSC_GridCell = v;
    vBS2HkScaleSC_m128_f32_1_GridCell = v;
    vBS2HkScaleSC_m128_f32_2_GridCell = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_GridCell

// @f4 0x1429b2360  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_GridCell {
extern "C" float fHk2BSScaleSC_GridCell;
extern "C" float vHk2BSScaleSC_GridCell;
extern "C" float vHk2BSScaleSC_m128_f32_1_GridCell;
extern "C" float vHk2BSScaleSC_m128_f32_2_GridCell;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_GridCell()
{
    float v = fHk2BSScaleSC_GridCell;
    vHk2BSScaleSC_GridCell = v;
    vHk2BSScaleSC_m128_f32_1_GridCell = v;
    vHk2BSScaleSC_m128_f32_2_GridCell = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_GridCell

// @f4 0x142b5a8f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GridCell {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GridCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GridCell

// @f4 0x142b5a900
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GridCell()
{
}

// @f4 0x142b5a910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GridCell {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GridCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GridCell

// @f4 0x142b5a920
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GridCell {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GridCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GridCell

// @f4 0x142b5a9b0
namespace ns_atexit_bQueueCellAttachDetach {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bQueueCellAttachDetach:General".
extern SettingT<INISettingCollection> bQueueCellAttachDetach;

// Exit-time destructor of the INI setting "bQueueCellAttachDetach:General".  src: STRING "bQueueCellAttachDetach:General" (the setting's key)
void DestroyINISetting_bQueueCellAttachDetach_General()
{
    bQueueCellAttachDetach.~SettingT();
}
}   // namespace ns_atexit_bQueueCellAttachDetach
