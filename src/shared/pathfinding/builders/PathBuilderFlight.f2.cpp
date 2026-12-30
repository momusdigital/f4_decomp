// Functions of shared/pathfinding/builders/PathBuilderFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"

// @f4 0x1407a11a0  shared/pathfinding/builders/PathBuilderFlight.cpp:1615
namespace ns_PathBuilderFlight_ValidateVector {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float inX, float inY, float inZ) : x(inX), y(inY), z(inZ) {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator*(float scalar) const {
        return NiPoint3(x * scalar, y * scalar, z * scalar);
    }

    bool operator==(const NiPoint3& rhs) const {
        return x == rhs.x && y == rhs.y && z == rhs.z;
    }

    float Unitize() {
        float length = sqrtf(x * x + y * y + z * z);
        if (length > 1e-6f) {
            float invLength = 1.0f / length;
            x *= invLength;
            y *= invLength;
            z *= invLength;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            length = 0.0f;
        }
        return length;
    }
};

extern bool PathBuilderFlight_ValidateFlightPathLocation(void* space, NiPoint3& point, float clearance);

namespace PathBuilderFlight {

// Checks whether the segment from start to end maintains the requested clearance.
// src: reasoned name (PathBuilderFlight namespace from RTTI in this unit)
bool IsSegmentClear(void* arRequest, const NiPoint3& arOrigin, const NiPoint3& arDest, float afRadius) {
    NiPoint3 destValidated = arDest;
    PathBuilderFlight_ValidateFlightPathLocation(arRequest, destValidated, afRadius);
    bool clear = (arDest == destValidated);
    if (clear) {
        NiPoint3 direction = arDest - arOrigin;
        float distance = direction.Unitize();
        uint32_t stepCount = static_cast<uint32_t>(distance / afRadius);

        for (uint32_t i = 0; i <= stepCount && clear; ++i) {
            NiPoint3 sample = arOrigin + direction * (static_cast<float>(i) * afRadius);
            NiPoint3 samplePosCorrected = sample;
            PathBuilderFlight_ValidateFlightPathLocation(arRequest, samplePosCorrected, afRadius);
            clear = (sample == samplePosCorrected);
        }
    }

    return clear;
}

}  // namespace PathBuilderFlight
}   // namespace ns_PathBuilderFlight_ValidateVector

// @f4 0x1407a1490  shared/pathfinding/builders/PathBuilderFlight.cpp:1686
namespace ns_PathBuilderFlight_PadSolution {
extern const NiPoint3 NiPoint3_ZERO;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    T* pPtr;
};

class BSPathingCell;

class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 pos;
    uint32_t unk0C;
    uint64_t pNavMesh;
    uint64_t pNavMeshes;
    uint64_t spCell_pPtr;
    uint64_t unk28;
};

class BSPathingNode
{
public:
    BSPathingLocation location;
    NiPoint3 tangent;
    uint32_t Tangent_y;
    uint64_t unk40;
};


class PathingRequestFly
{
public:
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation startLocation;
};

class BSPathingSolution
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> nodes;
};

BSPathingLocation* BSPathingLocation_ctor_BSTSmartPointer(
    BSPathingLocation* self,
    const NiPoint3& arPos,
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspCell);
BSPathingLocation* BSPathingLocation_ctor_2(BSPathingLocation* self, const BSPathingLocation* arOther);
void BSPathingLocation_dtor(BSPathingLocation* self);
uint32_t BSTArray_Add_BSPathingNode(
    BSTArray<BSPathingNode, BSTArrayHeapAllocator>* self,
    BSPathingLocation* aLocation,
    NiPoint3* aTangent);

namespace PathBuilderFlight
{
    bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arPos, float afRadius);

    // src: PC_PDB_2019 0x1407a1490
    void PadSolution(
        const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount>& aspRequest,
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspSolution,
        float afRadius)
    {
        if (aspSolution.pPtr->nodes.size >= 2)
        {
            BSPathingSolution* solution = aspSolution.pPtr;
            const BSPathingNode* nodes = static_cast<const BSPathingNode*>(solution->nodes.data);
            NiPoint3 lastPos = nodes[solution->nodes.size - 1].location.pos;
            const NiPoint3& prevPos = nodes[solution->nodes.size - 2].location.pos;

            float dx = lastPos.x - prevPos.x;
            float dy = lastPos.y - prevPos.y;
            float dz = lastPos.z - prevPos.z;

            float len = sqrtf(dy * dy + dx * dx + dz * dz);
            if (len > 1e-6f)
            {
                float invLen = 1.0f / len;
                dx *= invLen;
                dy *= invLen;
                dz *= invLen;
            }
            else
            {
                dx = 0.0f;
                dy = 0.0f;
                dz = 0.0f;
            }

            NiPoint3 pos;
            pos.x = dx * afRadius * 2.0f + lastPos.x;
            pos.y = dy * afRadius * 2.0f + lastPos.y;
            pos.z = dz * afRadius * 2.0f + lastPos.z;

            ValidateFlightPathLocation(*aspRequest.pPtr, pos, afRadius);

            BSPathingSolution* destSolution = aspSolution.pPtr;
            const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& cell =
                aspRequest.pPtr->startLocation.GetCell();
            BSPathingLocation padLoc;
            BSPathingLocation* createdLoc = BSPathingLocation_ctor_BSTSmartPointer(&padLoc, pos, cell);
            NiPoint3 zeroTangent;
            zeroTangent.x = NiPoint3_ZERO.x;
            zeroTangent.y = NiPoint3_ZERO.y;
            zeroTangent.z = NiPoint3_ZERO.z;
            BSPathingLocation copiedLoc;
            BSPathingLocation* copyPtr = BSPathingLocation_ctor_2(&copiedLoc, createdLoc);
            BSTArray_Add_BSPathingNode(&destSolution->nodes, copyPtr, &zeroTangent);
            BSPathingLocation_dtor(&padLoc);
        }
    }
}
}   // namespace ns_PathBuilderFlight_PadSolution

// @f4 0x1407a1670  shared/pathfinding/builders/PathBuilderFlight.cpp:1713
namespace ns_PathBuilderFlight_CalculateTangents {
struct NiPoint3 {
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }

    bool operator==(const NiPoint3& p) const {
        return x == p.x && y == p.y && z == p.z;
    }
    NiPoint3 operator-(const NiPoint3& p) const {
        NiPoint3 delta = {x - p.x, y - p.y, z - p.z};
        return delta;
    }
};

extern const NiPoint3 NiPoint3_ZERO;

struct PathPoint {
    NiPoint3 position;
    unsigned char pointData[0x2c];
    NiPoint3 tangent;
    unsigned char pointTail[4];
};

struct PathPoints : BSTArrayHeapAllocator, BSTArrayBase {
    PathPoint& operator[](unsigned i) const { return static_cast<PathPoint*>(data)[i]; }
};

struct PathData {
    unsigned char pathData[0x90];
    PathPoints points;
};

void PathBuilderFlight_CalculateTangents(PathData* const* aspSolution) {
    const unsigned count = (*aspSolution)->points.size;
    if (count < 2)
        return;
    for (unsigned i = 0; i < count; ++i) {
        PathPoint& point = (*aspSolution)->points[i];
        if (point.tangent == NiPoint3_ZERO) {
            unsigned before = i == 0 ? 0 : i - 1;
            unsigned after = i == count - 1 ? count - 1 : i + 1;
            point.tangent = (*aspSolution)->points[after].position - (*aspSolution)->points[before].position;
        }
    }
}
}   // namespace ns_PathBuilderFlight_CalculateTangents
