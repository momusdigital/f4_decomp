// Functions of shared/tesforms/world/BGSWorldLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "types/BGSWorldLocation.h"

// @f4 0x140390df0  shared/tesforms/world/BGSWorldLocation.cpp:128
namespace ns_BGSWorldLocation_GetDistance {
// The distance returned for mismatched parents.  src: reasoned name
extern "C" float real_7f7fffff;

// The positioned point.  src: reasoned name
struct BGSWorldLocation {
    float Point_x;            // +0x00
    float Point_y;            // +0x04
    float Point_z;            // +0x08
    uint8_t m_pad00c[4];
    TESForm* pSpace;      // +0x10
    float GetDistance(BGSWorldLocation* b);
};

// Returns the distance between two points that share a parent.  src: reasoned name
float BGSWorldLocation::GetDistance(BGSWorldLocation* arWorldLocation)
{
    if (pSpace != arWorldLocation->pSpace)
        return real_7f7fffff;

    float dx = arWorldLocation->Point_x - Point_x;
    float dy = arWorldLocation->Point_y - Point_y;
    float dz = arWorldLocation->Point_z - Point_z;
    return sqrtf(dx*dx + dy*dy + dz*dz);
}
}   // namespace ns_BGSWorldLocation_GetDistance

// @f4 0x140390ea0  shared/tesforms/world/BGSWorldLocation.cpp:159
namespace ns_BGSWorldLocation_GetModifiedDistance {

extern const float real_7f7fffff;

// BGSWorldLocation::GetModifiedDistance  // src: PDB 1.10.155
float BGSWorldLocation_GetModifiedDistance(BGSWorldLocation* thisLocation,
                    const BGSWorldLocation* arWorldLocation,
                    const NiPoint3* arCoordMult)
{
    if (thisLocation->pSpace != arWorldLocation->pSpace)
        return real_7f7fffff;

    float dx = (arWorldLocation->Point.x - thisLocation->Point.x) * arCoordMult->x;
    float dy = (arWorldLocation->Point.y - thisLocation->Point.y) * arCoordMult->y;
    float dz = (arWorldLocation->Point.z - thisLocation->Point.z) * arCoordMult->z;

    float dy2 = dy * dy;
    float dz2 = dz * dz;
    float dx2 = dx * dx;

    return sqrtf(dy2 + dx2 + dz2);
}
}   // namespace ns_BGSWorldLocation_GetModifiedDistance
