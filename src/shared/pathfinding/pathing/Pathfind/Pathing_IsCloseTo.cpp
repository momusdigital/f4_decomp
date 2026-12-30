#include "f4_common.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "types/TESObjectCELL.h"
#include "types/BSPathingCell.h"
#include "types/PathingCell.h"

class TESWorldSpace;



typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> PathingCellPointer;

// src: PC_PDB_2019 (Pathing)
class Pathing
{
public:
    virtual bool IsCloseTo(const NiPoint3& arPointA, const PathingCellPointer& arCellA, const NiPoint3& arPointB, const PathingCellPointer& arCellB, float afDistance);
};

// Two points are close when both have a cell, the cells share the worldspace and the interior cell, and the points lie
// within the given distance of each other.
// src: PC_PDB_2019 0x14076b920
bool Pathing::IsCloseTo(const NiPoint3& arLoc1, const PathingCellPointer& aspCell1, const NiPoint3& arLoc2, const PathingCellPointer& aspCell2, float afTolerance)
{
    if (aspCell1.pPtr && aspCell2.pPtr)
    {
        const PathingCell* pCellA = static_cast<const PathingCell*>(aspCell1.pPtr);
        const PathingCell* pCellB = static_cast<const PathingCell*>(aspCell2.pPtr);
        if (pCellA->GetWorldSpace() != pCellB->GetWorldSpace())
            return false;
        if (pCellA->GetInteriorCell() != pCellB->GetInteriorCell())
            return false;
        const NiPoint3 kOffset = arLoc2 - arLoc1;
        if (kOffset.x * kOffset.x + kOffset.y * kOffset.y + kOffset.z * kOffset.z <= afTolerance * afTolerance)
            return true;
        return false;
    }
    return false;
}
