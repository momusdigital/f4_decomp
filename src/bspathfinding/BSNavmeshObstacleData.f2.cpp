// Functions of bspathfinding/BSNavmeshObstacleData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "types/BSNavmeshObstacleCoverData.h"

// @f4 0x1424fb250  bspathfinding/BSNavmeshObstacleData.cpp:109
template <class T>
class NiPointer {
public:
    T* m_pObject;
};


struct NiMatrix3 {
    float m_pEntry[3][4];
};

class bhkNPCollisionObject;
class BSNavmeshObstacleData : public NiRefObject {
public:
    bhkNPCollisionObject* pColObj;
    BSNavmeshObstacleCoverData* spCoverData;
    NiPoint3A Center;
    float hkRot[4];
    NiMatrix3 OriginalOrientation;
    NiMatrix3 Orientation;
    NiPoint3A OriginalMin;
    NiPoint3A OriginalMax;
    NiPoint3A BoxMin;
    NiPoint3A BoxMax;
};

// src: PC_PDB_2019 0x1424fb250
bool IsPointInBox(
    const NiPoint3& aPoint,
    const NiPointer<BSNavmeshObstacleData>& aBox,
    float afMaxHeightFromPointToBoxBottom,
    float afMaxHeightFromBoxTopToPoint)
{
    const BSNavmeshObstacleData* box = aBox.m_pObject;
    float dx = aPoint.x - box->Center.x;
    float dy = aPoint.y - box->Center.y;
    float dz = aPoint.z - box->Center.z;

    float lx = dx * box->Orientation.m_pEntry[0][0] + dy * box->Orientation.m_pEntry[0][1] + dz * box->Orientation.m_pEntry[0][2];
    float ly = dx * box->Orientation.m_pEntry[1][0] + dy * box->Orientation.m_pEntry[1][1] + dz * box->Orientation.m_pEntry[1][2];
    float lz = dx * box->Orientation.m_pEntry[2][0] + dy * box->Orientation.m_pEntry[2][1] + dz * box->Orientation.m_pEntry[2][2];

    if (lz < box->BoxMin.z - afMaxHeightFromPointToBoxBottom)
        return false;
    if (lz > box->BoxMax.z + afMaxHeightFromBoxTopToPoint)
        return false;
    if (lx < box->BoxMin.x || lx > box->BoxMax.x)
        return false;
    if (ly < box->BoxMin.y || ly > box->BoxMax.y)
        return false;
    return true;
}
