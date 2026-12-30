#include "hkAabb16.h"
#include "hkPlanarPrelude.h"

static __forceinline void getCenter(const hkAabb16 &box, unsigned (&center)[3]) {
    center[0] = (unsigned(box.m_max[0]) >> 1) + (unsigned(box.m_min[0]) >> 1);
    center[1] = (unsigned(box.m_max[1]) >> 1) + (unsigned(box.m_min[1]) >> 1);
    center[2] = (unsigned(box.m_max[2]) >> 1) + (unsigned(box.m_min[2]) >> 1);
}

static __forceinline void includePoint(hkAabb16 &box, const unsigned (&center)[3]) {
    box.m_max[0] = hkMath::max2(box.m_max[0], static_cast<hkUint16>(center[0]));
    box.m_max[1] = hkMath::max2(box.m_max[1], static_cast<hkUint16>(center[1]));
    box.m_max[2] = hkMath::max2(box.m_max[2], static_cast<hkUint16>(center[2]));
    box.m_min[0] = hkMath::min2(box.m_min[0], static_cast<hkUint16>(center[0]));
    box.m_min[1] = hkMath::min2(box.m_min[1], static_cast<hkUint16>(center[1]));
    box.m_min[2] = hkMath::min2(box.m_min[2], static_cast<hkUint16>(center[2]));
}

static __forceinline void setEmpty(hkAabb16 &box) {
    box.m_min[0] = box.m_min[1] = box.m_min[2] = 0xffff;
    box.m_key = 0;
    box.m_max[0] = box.m_max[1] = box.m_max[2] = 0;
    box.m_key1 = 0;
}

static __forceinline void copyBounds(hkAabb16 &dest, const hkAabb16 &source) {
    // The aligned copy includes both key fields.
    *reinterpret_cast<hkIntVector *>(&dest) = *reinterpret_cast<const hkIntVector *>(&source);
}

template <int Direction> static __forceinline bool belongsToSide(unsigned coordinate, unsigned split) {
    return Direction > 0 ? coordinate <= split : coordinate > split;
}

template <int Direction, class Aabb>
static __forceinline void scanSide(int &cursor, Aabb *leafVolumes, int *&idxArray, Aabb &bounds,
                                   unsigned (&center)[3], int axis, unsigned split) {
    getCenter(leafVolumes[idxArray[cursor]], center);
    while (belongsToSide<Direction>(center[axis], split)) {
        cursor += Direction;
        includePoint(bounds, center);
        getCenter(leafVolumes[idxArray[cursor]], center);
    }
}

// src: PC_PDB_2019 0x141916210
template <class Aabb>
void splitInto2(const Aabb &centerSpace, Aabb *leafVolumes, int *&idxArray, int leafStartIdx,
                int numLeaves, Aabb &leftCSpace, Aabb &rightCSpace, int &numChildrenLeft,
                int &numChildrenRight) {
    setEmpty(leftCSpace);
    setEmpty(rightCSpace);
    unsigned extent[3], center[3];
    getCenter(centerSpace, center);
    extent[0] = centerSpace.m_max[0] - centerSpace.m_min[0];
    extent[1] = centerSpace.m_max[1] - centerSpace.m_min[1];
    extent[2] = centerSpace.m_max[2] - centerSpace.m_min[2];
    int majorAxis = extent[0] < extent[1];
    if (extent[majorAxis] < extent[2])
        majorAxis = 2;
    unsigned split = center[majorAxis];
    int c;
    if (extent[majorAxis] > 1) {
        int right = leafStartIdx + numLeaves - 1;
        int l = leafStartIdx;
        do {
            unsigned leftCenter[3], rightCenter[3];
            scanSide<1>(l, leafVolumes, idxArray, leftCSpace, leftCenter, majorAxis, split);
            scanSide<-1>(right, leafVolumes, idxArray, rightCSpace, rightCenter, majorAxis, split);
            if (l >= right)
                break;
            hkMath::swap(idxArray[l], idxArray[right]);
            includePoint(leftCSpace, rightCenter);
            includePoint(rightCSpace, leftCenter);
            ++l;
            --right;
        } while (l <= right);
        c = l;
    } else {
        c = leafStartIdx + (numLeaves >> 1);
        copyBounds(leftCSpace, centerSpace);
        copyBounds(rightCSpace, centerSpace);
    }
    numChildrenLeft = c - leafStartIdx;
    numChildrenRight = numLeaves - numChildrenLeft;
}

template void splitInto2<hkAabb16>(const hkAabb16 &, hkAabb16 *, int *&, int, int, hkAabb16 &,
                                   hkAabb16 &, int &, int &);
