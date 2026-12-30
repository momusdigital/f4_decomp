// src/f4staging/f4blk_141010000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1410107c0
namespace f4m_1410107c0 {
struct CoverPoint {
    float x, y, z;
    CoverPoint() {}
    CoverPoint(float a, float b, float c) : x(a), y(b), z(c) {}
    CoverPoint operator*(float scale) const {
        return CoverPoint(x * scale, y * scale, z * scale);
    }
    CoverPoint operator+(const CoverPoint& rhs) const {
        return CoverPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    CoverPoint& operator+=(const CoverPoint& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }
    CoverPoint& operator=(const CoverPoint& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};
struct CoverSlot {
    void* owner;
    unsigned short slot;
    unsigned flags, handle, generation;
    CoverPoint origin, end, normal, tangent;
};
struct CoverEdge {
    unsigned type, key;
    float span;
    CoverPoint direction;
};
struct CoverQuery {
    unsigned handle, flags;
    float settings[4], margin, sideDistance, endDistance, limit;
    unsigned char heightLimits[8];
    float parameters[3];
    CoverPoint origin;
    CoverPoint profile;
};
extern float DAT_1437201e0, DAT_1437201c8, DAT_1437201f8, DAT_143720210;
extern unsigned DAT_145ad750c, DAT_145ad7508, DAT_145ad7504, DAT_145ad7500;
extern float FUN_14100de50(const CoverSlot*, float, const CoverPoint*, float);
extern float FUN_14100d3d0(const CoverSlot*, const CoverEdge*, CoverPoint*, float,
                           unsigned, float, float, const CoverPoint*);

static bool hasCoverSample(float encoded) {
    unsigned index;
    if (!(DAT_145ad750c & 1)) {
        DAT_145ad750c |= 1;
        DAT_145ad7508 = 0;
    }
    index = DAT_145ad7508;
    return (reinterpret_cast<const unsigned char*>(&encoded)[index] & 2) != 0;
}
static unsigned coverSide(float encoded) {
    if (!(DAT_145ad7504 & 1)) {
        DAT_145ad7504 |= 1;
        DAT_145ad7500 = 0;
    }
    return reinterpret_cast<const unsigned char*>(&encoded)[DAT_145ad7500] & 1;
}
// src: reasoned from the cover slot geometry, edge type and paired point outputs
float ComputeCoverSamplePoints(const CoverSlot* slot, const CoverEdge* edge, const CoverQuery* query,
                    float position, CoverPoint& start, CoverPoint& finish) {
    start = slot->origin + slot->tangent * position;
    float margin = (edge->type == 2 ? DAT_1437201e0 : DAT_1437201c8) + query->margin;
    CoverPoint offset = slot->normal * margin;
    start += offset;
    finish = start;
    unsigned edgeType = edge->type;
    float result = -FLT_MAX;
    if (edgeType == 1) {
        float distance = FUN_14100de50(slot, position, &query->profile,
                                       static_cast<float>(query->heightLimits[7]));
        if (!(distance >= margin + DAT_1437201f8)) {
            start += slot->normal * DAT_1437201f8;
            result = position;
        } else if (!(DAT_143720210 * distance >= margin + DAT_1437201f8)) {
            start += (slot->normal * distance) * DAT_143720210;
            finish = start;
        } else {
            result = FLT_MAX;
        }
    } else if (hasCoverSample(position)) {
        float baseMargin = query->margin;
        float sideLimit = edgeType == 6 ? query->sideDistance : query->endDistance;
        unsigned side = coverSide(position);
        result = FUN_14100d3d0(slot, edge, &start, position, side,
                               sideLimit, baseMargin, &query->origin);
        finish = (slot->origin + slot->tangent * result) + offset;
    }
    return result;
}
}   // namespace f4m_1410107c0

// @f4 0x141010c20
namespace f4m_141010c20 {
extern float DAT_142d5b3c8;

template <class T>
struct BSTArray
{
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" bool FUN_1410b4720(BSPathingLocation& arLocation, const NiPoint3& arTarget);

struct CombatCoverUtilities
{
    static bool CheckThreatLOS(BSPathingLocation& arCoverLocation, const BSTArray<NiPoint3>& arThreatArray);
};

// src: PC_PDB_2019 0x141010c20
bool CombatCoverUtilities::CheckThreatLOS(BSPathingLocation& arCoverLocation, const BSTArray<NiPoint3>& arThreatArray)
{
    unsigned int index = 0;
    bool result = false;
    if (arThreatArray.size > index)
    {
        float maxDistSq = DAT_142d5b3c8;
        do
        {
            const NiPoint3& threat = arThreatArray.data[index];
            float dx = threat.x - arCoverLocation.Location.x;
            float dy = threat.y - arCoverLocation.Location.y;
            float dz = threat.z - arCoverLocation.Location.z;
            dx = dx * dx;
            dy = dy * dy;
            dz = dz * dz;
            float distSq = dy + dx + dz;
            if (!(distSq >= maxDistSq) && FUN_1410b4720(arCoverLocation, threat))
            {
                result = true;
                break;
            }
            ++index;
        } while (index < arThreatArray.size);
    }
    return result;
}
}   // namespace f4m_141010c20
