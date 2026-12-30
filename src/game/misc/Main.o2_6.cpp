// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <new>
#include "shared/BSTPointDefaultOps.h"
#include "types/TESObjectCELL.h"

// @f4 0x140d40eb0  game/misc/Main.cpp:5020
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PreloadCellAtLocation {
#define BSTARRAY_SPECIAL_MEMBERS

extern uint32_t iPreloadPlayerFlyMountPathCellsMax_uValue_str;   // most cells to preload
extern int32_t iPreloadPlayerFlyMountPathCellsGridSize_uValue_str;    // preload grid width
extern float real_3f800000;      // 1.0f

// BSTArrayBase::AddUninitialized (0x141b10d80), called by its address because the shared header does not declare it
// as non-throwing. The array base is passed as the first argument.
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* apArray, BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCapacity, uint32_t auiItemSize) throw();   // Q14: throw() so the allocator functor needs no unwinding; the game's function has no exception frame


template <class T, class Ops = BSTPointDefaultOps<T> >
struct BSTPoint2
{
    BSTPoint2(T aX, T aY) : x(aX), y(aY) {}
    BSTPoint2(const BSTPoint2& arOther) : x(arOther.x), y(arOther.y) {}
    bool operator==(const BSTPoint2& arOther) const { return x == arOther.x && y == arOther.y; }

    T x;
    T y;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = uint32_t(-1);
        for (uint32_t i = 0; i < size && uiIndex == uint32_t(-1); ++i)
        {
            if (static_cast<const T*>(this->data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase_AddUninitialized(this, functor, this->capacity, sizeof(T));
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != uint32_t(-1))
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


class TES
{
public:
    TESObjectCELL* GetGridCellCell(int32_t aiX, int32_t aiY);
};

extern TES* tes_2;   // the TES singleton

typedef BSTPoint2<int32_t> CellCoord;

static __forceinline float Floor(float afValue)
{
    float fWhole = static_cast<float>(static_cast<int32_t>(afValue));
    return afValue - fWhole >= 0.0f ? fWhole : fWhole - real_3f800000;
}

namespace {

// src: PC_PDB_2019 0x140d40eb0
void PreloadCellAtLocation(const NiPoint3& arLocation, BSScrapArray<CellCoord>& aOutCoordsA)
{
    const uint32_t uiMaxCells = iPreloadPlayerFlyMountPathCellsMax_uValue_str;
    if (aOutCoordsA.size >= uiMaxCells)
        return;

    float fY = Floor(arLocation.y);
    float fX = Floor(arLocation.x);
    int32_t iCellX = static_cast<int32_t>(fX) >> 12;
    int32_t iCellY = static_cast<int32_t>(fY) >> 12;
    if (tes_2->GetGridCellCell(iCellX, iCellY) || aOutCoordsA.Find(CellCoord(iCellX, iCellY)) != uint32_t(-1))
        return;

    int32_t iGridWidth = iPreloadPlayerFlyMountPathCellsGridSize_uValue_str;
    if (iGridWidth > 1)
    {
        int32_t iStartX = iCellX - 1;
        int32_t iStartY = iCellY - 1;
        for (int32_t iX = iStartX; iX < iStartX + iGridWidth; ++iX)
        {
            if (aOutCoordsA.size >= uiMaxCells)
                break;
            for (int32_t iY = iStartY; iY < iStartY + iGridWidth; ++iY)
            {
                if (aOutCoordsA.size >= uiMaxCells)
                    break;
                if (!tes_2->GetGridCellCell(iX, iY) && aOutCoordsA.Find(CellCoord(iX, iY)) == uint32_t(-1))
                    aOutCoordsA.Add(CellCoord(iX, iY));
            }
        }
    }
    else if (aOutCoordsA.Find(CellCoord(iCellX, iCellY)) == uint32_t(-1))
    {
        aOutCoordsA.Add(CellCoord(iCellX, iCellY));
    }
}

}
}   // namespace ns_PreloadCellAtLocation
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
