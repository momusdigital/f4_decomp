// Functions of shared/misc/GridArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "shared/PolymorphicObject.h"

// @f4 0x1401d2710  shared/misc/GridArray.cpp:16
namespace ns_GridArray_ctor {
struct GridArray { const void* dispatch; };
extern const char GridArray_vftable[];

GridArray* GridArray_ctor(GridArray* self)
{
    self->dispatch = GridArray_vftable;
    return self;
}
}   // namespace ns_GridArray_ctor

// @f4 0x1401d2730  shared/misc/GridArray.cpp:21
namespace ns_GridArray_dtor {
// Object whose vtable is installed here (src: RTTI GridArray).
struct GridArray {
    const void* const* vtable;
};

// vtable of GridArray (src: RTTI .?AVGridArray@@)
extern const void* const GridArray_vftable[];

// src: RTTI (constructor of GridArray with nothing to do but install its vtable)
void ConstructGridArray(GridArray* object)
{
    object->vtable = GridArray_vftable;
}
}   // namespace ns_GridArray_dtor

// @f4 0x1401d2750  shared/misc/GridArray.cpp:29
struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
};


void GridArray_Init(Object* apThis)
{
	apThis->uc = 0xffffd8f0;
	apThis->u8 = 0xffffd8f0;
}

// @f4 0x1401d2770  shared/misc/GridArray.cpp:42
namespace ns_GridArray_DetachAll {
// Detaches every cell of the grid, row by row.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (GridArray)
class GridArray
{
public:
    virtual ~GridArray();
    virtual void unknownVirtual008();
    virtual void KillAll();
    virtual void SetCenter();
    virtual void Shift();
    virtual void Detach(uint32_t x, uint32_t y);   // detaches one cell

    void GridArray_DetachAll();

    unsigned char unknown008[0x8];
    uint32_t sideLength;                 // cells along each side of the square grid
};

void GridArray::GridArray_DetachAll()
{
    for (uint32_t x = 0; x < sideLength; ++x)
    {
        for (uint32_t y = 0; y < sideLength; ++y)
            Detach(x, y);
    }
}
}   // namespace ns_GridArray_DetachAll

// @f4 0x1401d27e0  shared/misc/GridArray.cpp:36
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void GridArray_KillAll(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s1();
    return;
}

// @f4 0x1401d27f0  shared/misc/GridArray.cpp:59
namespace ns_GridArray_SetCenter {
// Moves the grid to new coordinates: shifts it by the difference from the coordinates at +8 and +0xC (virtual at +0x20); whether it moved.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (GridArray); virtual slots and fields are named by their offset
class GridArray
{
public:
    virtual ~GridArray();
    virtual void unknownVirtual008();
    virtual void KillAll();
    virtual void SetCenter();
    virtual void Shift(int32_t dx, int32_t dy);

    bool GridArray_SetCenter(int32_t x, int32_t y);

    int32_t iCenterX;   // 008
    int32_t iCenterY;   // 00C
};

bool GridArray::GridArray_SetCenter(int32_t aiX, int32_t aiY)
{
    int32_t dx = aiX - iCenterX;
    int32_t dy = aiY - iCenterY;
    Shift(dx, dy);
    return dx || dy;
}
}   // namespace ns_GridArray_SetCenter

// @f4 0x1401d2840  shared/misc/GridArray.cpp:80
namespace ns_GridArray_Shift {
// Source: FNV fallout_shared/gridarray.cpp; target virtual layout verified.
class GridArray
{
  public:
    GridArray();
    virtual ~GridArray();
    int GetCenterX() const;
    int m_fCenterY() const;
    unsigned int GetGridDimension() const;
    void SetDimension(unsigned int dimension);
    virtual void DetachAllCells();
    virtual void AttachAllCells();
    virtual bool SetGridPosition(int x, int y);
    virtual void Shift(int x, int y);
    void GridArray_Shift(int,int);
    virtual void Detach(unsigned int, unsigned int) = 0;
    virtual void ClearTileExtraPair(unsigned int, unsigned int) = 0;
    virtual void MoveItem(unsigned int, unsigned int, unsigned int, unsigned int) = 0;
    virtual void SwapTileExtraPair(unsigned int, unsigned int, unsigned int, unsigned int) = 0;

  protected:
    int iHorizontalPixelCenterObj;
    int iCenterPixelY;
    unsigned int uiDimension;
};

void GridArray::GridArray_Shift(int aiCols, int aiRows)

{

    unsigned int j = 0;

    unsigned int i = 0;

    iHorizontalPixelCenterObj += aiCols;

    iCenterPixelY += aiRows;

    if ((unsigned int)abs(aiCols) >= uiDimension || (unsigned int)abs(aiRows) >= uiDimension)

    {

        DetachAllCells();

        return;

    }

    while (aiCols != 0)

    {

        if (aiCols < 0)

        {

            for (i = 0; i < uiDimension; ++i)

            {

                j = uiDimension - 1;

                Detach(j, i);

                for (; j > 0; --j)

                    MoveItem(j - 1, i, j, i);

                ClearTileExtraPair(j, i);

            }

            ++aiCols;

        }

        else

        {

            for (i = 0; i < uiDimension; ++i)

            {

                j = 0;

                Detach(j, i);

                for (; j < uiDimension - 1; ++j)

                    MoveItem(j + 1, i, j, i);

                ClearTileExtraPair(j, i);

            }

            --aiCols;

        }

    }

    while (aiRows != 0)

    {

        if (aiRows < 0)

        {

            for (j = 0; j < uiDimension; ++j)

            {

                i = uiDimension - 1;

                Detach(j, i);

                for (; i > 0; --i)

                    MoveItem(j, i - 1, j, i);

                ClearTileExtraPair(j, i);

            }

            ++aiRows;

        }

        else

        {

            for (j = 0; j < uiDimension; ++j)

            {

                i = 0;

                Detach(j, i);

                for (; i < uiDimension - 1; ++i)

                    MoveItem(j, i + 1, j, i);

                ClearTileExtraPair(j, i);

            }

            --aiRows;

        }

    }

}
}   // namespace ns_GridArray_Shift

// @f4 0x1401d2a70
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char GridArray_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* GridArray_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &GridArray_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
