// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSNavmeshMath.h"

// @f4 0x1424c7ee0  bspathfinding/BSNavmeshMath.cpp:1688

// src: PC_PDB_2019 0x1424c7ee0
bool BSNavmeshMath::CheckSegmentsOverlap(const NiPoint3& arSegment1Start, const NiPoint3& arSegment1End,
                                         const NiPoint3& arSegment2Start, const NiPoint3& arSegment2End)
{
    const NiPoint3 direction = {arSegment1End.x - arSegment1Start.x, arSegment1End.y - arSegment1Start.y,
                                arSegment1End.z - arSegment1Start.z};
    const NiPoint3 start = {arSegment2Start.x - arSegment1Start.x, arSegment2Start.y - arSegment1Start.y,
                            arSegment2Start.z - arSegment1Start.z};
    const float startProjection = start.x * direction.x + start.y * direction.y + start.z * direction.z;
    const float lengthSquared = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;

    // Q14: Accumulate the overlap result rather than returning from each comparison.
    bool overlap = false;
    if (startProjection < lengthSquared)
    {
        const NiPoint3 end = {arSegment2End.x - arSegment1Start.x, arSegment2End.y - arSegment1Start.y,
                              arSegment2End.z - arSegment1Start.z};
        overlap = end.x * direction.x + end.y * direction.y + end.z * direction.z > 0.0f;
    }
    return overlap;
}
