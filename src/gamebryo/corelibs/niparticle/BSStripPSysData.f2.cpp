// Functions of gamebryo/corelibs/niparticle/BSStripPSysData in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <cmath>
#include "shared/NiColorA.h"
#include "types/NiParticleInfo.h"

// @f4 0x141c7d4b0  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:248
namespace ns_BSStripPSysData_IsEqual {
// src: RTTI (.?AVBSStripPSysData@@); compared fields from this function
class NiQuaternion;
class NiPoint3;
class NiColorA;
class NiParticleInfo;
class BSStripPSysData {
public:
    virtual ~BSStripPSysData();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NiQuaternion* m_pkRotations;
    NiPoint3* pPositions;
    NiColorA* pColors;
    void* m_pfRadii;
    void* m_pfSizes;
    void* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    NiColorA* m_pkSubTextureOffsets;
    void* m_pucTextureIndices;
    void* unk78;
    void* unk80;
    void* unk88;
    NiParticleInfo* m_pkParticleInfo;
    void* m_pfRotationSpeeds;
    void* unkA0;
    void* unkA8;
    void* pStripList;
    float startCapSize;      // B8
    float endCapSize;        // BC
    uint32_t fPointAge;
    uint16_t maxPointCount;  // C4
    bool doZPrepass;         // C6
};

bool NiPSysData_IsEqual(BSStripPSysData* data, BSStripPSysData* other);  // NiPSysData::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSStripPSysData) and RTTI. Equal when the particle
// data base is equal and the strip settings match.
bool IsEqual(BSStripPSysData* data, BSStripPSysData* pkObject)
{
    if (!NiPSysData_IsEqual(data, pkObject)) {
        return false;
    }
    if (pkObject->maxPointCount != data->maxPointCount || pkObject->startCapSize != data->startCapSize ||
        pkObject->endCapSize != data->endCapSize || pkObject->doZPrepass != data->doZPrepass) {
        return false;
    }
    return true;
}
}   // namespace ns_BSStripPSysData_IsEqual

// @f4 0x141c7d930  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:381
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSStripPSysData_UpdatePoints {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float real_3c888889;
class NiPSysData {
  public:
    char particleData[0x48];
    float *m_pfRadii, *m_pfSizes;
    char rotationData[0x38];
    NiParticleInfo *m_pkParticleInfo;
    char particleUpdates[0x18];
};
extern bool PackParticleStripUtil_GetVerts(const NiPoint3 **const previousDir, const NiPoint3 *point,
                                           const NiPoint3 *nextPoint, float size, NiPoint3 *const outPoint,
                                           NiPoint3 *const outNormal, NiPoint3 &outDir);

class BSStripPSysData : public NiPSysData {
  public:
    struct StripPoint {
        // The second half keeps the four vertices before age clipping.
        NiPoint3 position, vertices[8], direction, normals[3];
        NiColorA color;
        float size, radius, time;
    };
    struct StripData {
        StripPoint *points;
        int count, peakCount, capacity, first, end;
        float stripAge, lastTime;
        int Wrap(int index) const { return WrapIndex(index, capacity); }
        static int WrapIndex(int index, int capacity) {
            int rem = index % capacity;
            return rem < 0 ? rem + capacity : rem;
        }
    };
    StripData *pStripList;
    float fStartCapSize, fEndCapSize, fPointAge;
    unsigned short usMaxPointCount;
    bool bDoZPrePass;
    void UpdatePoints(unsigned short ausParticle, float afTime, NiPoint3 *apPositions, NiColorA *apColors);
};

// src: PC_PDB_2019 0x141c7d930
void BSStripPSysData::UpdatePoints(unsigned short ausParticle, float afTime, NiPoint3 *apPositions,
                                   NiColorA *apColors) {
    StripData &strip = pStripList[ausParticle];
    StripPoint *points = strip.points;
    const NiParticleInfo &particle = m_pkParticleInfo[ausParticle];
    if (particle.m_fAge <= particle.m_fLifeSpan) {
        if ((afTime - strip.lastTime > real_3c888889 || strip.count < 2) && strip.count < usMaxPointCount - 1)
            strip.lastTime = afTime;
        else {
            strip.end = strip.Wrap(strip.end - 1);
            --strip.count;
        }
        const NiPoint3 *pprevDir[3];
        pprevDir[0] = 0;
        pprevDir[1] = 0;
        pprevDir[2] = 0;
        int last = strip.Wrap(strip.end - 1);
        if (strip.count > 0) {
            if (strip.count > 1) {
                const StripPoint &before = points[strip.Wrap(last - 1)];
                pprevDir[0] = &before.direction;
                pprevDir[1] = &before.normals[0];
                pprevDir[2] = &before.normals[1];
            }

            PackParticleStripUtil_GetVerts(pprevDir, &points[last].position, &apPositions[ausParticle],
                                           points[last].size * points[last].radius, points[last].vertices,
                                           points[last].normals, points[last].direction);
            for (int i = 4; i < 8; ++i)
                points[last].vertices[i] = points[last].vertices[i - 4];
        } else
            pStripList[ausParticle].first = 0;
        int index = strip.end;
        if (strip.count > 0) {
            const StripPoint &before = points[strip.Wrap(index - 1)];
            pprevDir[0] = &before.direction;
            pprevDir[1] = &before.normals[0];
            pprevDir[2] = &before.normals[1];
        } else {
            pprevDir[0] = 0;
            pprevDir[1] = 0;
            pprevDir[2] = 0;
        }
        StripPoint &p = points[index];
        p.time = afTime;
        p.position = apPositions[ausParticle];
        p.size = m_pfSizes[ausParticle];
        p.radius = m_pfRadii[ausParticle];
        if (apColors)
            p.color = apColors[ausParticle];
        StripPoint &current = strip.points[index];
        PackParticleStripUtil_GetVerts(pprevDir, &current.position, 0, current.size * current.radius,
                                       current.vertices, current.normals, current.direction);
        ++strip.count;
        strip.end = strip.Wrap(strip.end + 1);
        if (strip.peakCount < strip.count)
            ++strip.peakCount;
    }
    int i = strip.first;
    while (i != strip.end) {

        const float maxAge = fPointAge;
        if (!(afTime - points[i].time > maxAge))
            break;
        const int capacity = strip.capacity;
        if (strip.count < 2) {
            strip.first = StripData::WrapIndex(strip.first + 1, capacity);
            --strip.count;
            i = strip.first;
        } else {
            const int nextIndex = StripData::WrapIndex(i + 1, capacity);
            const float nextTime = points[nextIndex].time;
            if (afTime - nextTime > maxAge) {
                strip.first = StripData::WrapIndex(strip.first + 1, capacity);
                --strip.count;
                i = strip.first;
            } else {
                float interval = (nextTime - points[i].time);
                float elapsed = (afTime - maxAge - points[i].time);
                float t = elapsed / interval;
                StripPoint &point = points[i];
                const StripPoint &next = points[nextIndex];
                for (unsigned j = 0; j < 4; ++j)
                    point.vertices[j] = point.vertices[j + 4] + (next.vertices[j] - point.vertices[j + 4]) * t;
                i = nextIndex;
            }
        }
    }
}
}   // namespace ns_BSStripPSysData_UpdatePoints
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c7e120  gamebryo/corelibs/niparticle/BSStripPSysData.cpp:290
namespace ns_PackParticleStripUtil_GetVerts {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 &operator+=(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
    NiPoint3 &operator-=(const NiPoint3 &p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
    NiPoint3 cross(const NiPoint3 &p) const {
        return NiPoint3(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
    }
    void unitize() {
        float square = y * y;
        square += x * x;
        square += z * z;
        float length = sqrtf(square);
        if (length > 1e-6f) {
            float scale = 1.0f / length;
            x *= scale;
            y *= scale;
            z *= scale;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};

struct __declspec(align(16)) NiMatrix3 {
    float entry[3][4];
    NiPoint3 rotate(const NiPoint3 &p) const {
        return NiPoint3(entry[0][0] * p.x + entry[1][0] * p.y + entry[2][0] * p.z,
                        entry[0][1] * p.x + entry[1][1] * p.y + entry[2][1] * p.z,
                        entry[0][2] * p.x + entry[1][2] * p.y + entry[2][2] * p.z);
    }
};

extern float NiPoint3_Unitize(NiPoint3 *);
extern void NiMatrix3_MakeRotation_utility(NiMatrix3 *, float angle, float x, float y, float z);

struct SectionFrame {
    const NiPoint3 *direction, *firstAxis, *secondAxis;
};

bool PackParticleStripUtil_GetVerts(const SectionFrame *aPreviousDir, const NiPoint3 &aPoint, const NiPoint3 *aNextPoint,
                   float afSize, NiPoint3 *aOutPoint, NiPoint3 *aOutNormal, NiPoint3 &aOutDir) {
    NiPoint3 first, second;
    if (!aPreviousDir->direction && !aNextPoint)
        return false;
    // At the last point, carry the previous frame forward.
    if (!aNextPoint) {
        aOutDir = *aPreviousDir->direction;
        NiPoint3 axis = aOutDir.cross(*aPreviousDir->direction);
        axis.unitize();
        float cosine = aOutDir.dot(*aPreviousDir->direction);
        float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f;
        NiMatrix3 rotation;
        NiMatrix3_MakeRotation_utility(&rotation, angle, axis.x, axis.y, axis.z);
        first = rotation.rotate(*aPreviousDir->firstAxis);
        second = rotation.rotate(*aPreviousDir->secondAxis);
    } else if (!aPreviousDir->direction) {
        aOutDir = *aNextPoint;
        aOutDir -= aPoint;
        // Build the initial frame from the outgoing segment.
        NiPoint3 seed(0.0f, 0.1f, 1.0f);
        seed.unitize();
        second = seed.cross(aOutDir);
        second.unitize();
        first = second.cross(aOutDir);
        first.unitize();
    } else {
        // At an interior point, bisect the incoming and outgoing directions.
        NiPoint3 delta = *aNextPoint - aPoint;
        delta.unitize();
        aOutDir = delta;
        aOutDir += *aPreviousDir->direction;
        NiPoint3_Unitize(&aOutDir);
        NiPoint3 axis = aOutDir.cross(*aPreviousDir->direction);
        axis.unitize();
        float cosine = aOutDir.dot(*aPreviousDir->direction);
        float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f;
        NiMatrix3 rotation;
        NiMatrix3_MakeRotation_utility(&rotation, angle, axis.x, axis.y, axis.z);
        first = rotation.rotate(*aPreviousDir->firstAxis);
        second = rotation.rotate(*aPreviousDir->secondAxis);
    }
    NiPoint3_Unitize(&aOutDir);
    NiPoint3 side = second * (0.5f * afSize);
    aOutPoint[0] = aPoint;
    aOutPoint[0] += side;
    aOutPoint[1] = aPoint;
    aOutPoint[1] -= side;
    side = first * (0.5f * afSize);
    aOutPoint[2] = aPoint;
    aOutPoint[2] += side;
    aOutPoint[3] = aPoint;
    aOutPoint[3] -= side;
    aOutNormal[0] = first;
    aOutNormal[1] = second;
    return true;
}
}   // namespace ns_PackParticleStripUtil_GetVerts

// @f4 0x142af3f10  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSStripPSysData;

void init_ISQRT_ADDITIVE_CONSTANT_BSStripPSysData()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSStripPSysData = result;
}

// @f4 0x142af3f30  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSStripPSysData;

void init_ISQRT_FACTOR_BSStripPSysData()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSStripPSysData = result;
}
