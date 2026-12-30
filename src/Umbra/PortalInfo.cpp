// Functions of Umbra/PortalInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>
#include <algorithm>

// @f4 0x1428a80a0
void Umbra_PortalInfo_operator_assign(void* apThis);

void* Umbra_PortalInfo_ctor(void* apThis)
{
	Umbra_PortalInfo_operator_assign(apThis);
	return apThis;
}

// @f4 0x1428a9210
static inline void* Align8(const void* p)
{
    if (!p)
        return 0;
    return (void*)(((uintptr_t)p + 7) & ~(uintptr_t)7);
}

void* Umbra_PortalInfo_operator_assign(void* dst, const void* src)
{
    memcpy(Align8(dst), Align8(src), 0x98);
    return dst;
}

// @f4 0x1428ad130
extern const float real_7f7fffff;
extern const float real_ff7fffff;

namespace Umbra {
class Vector3 {
  public:
    float v[3];
    Vector3(float a, float b, float c) {
        v[0] = a;
        v[1] = b;
        v[2] = c;
    }
};

struct PortalTome;
struct VertexOffset {
    unsigned bytes;

    const Vector3 *resolve(const PortalTome *tome) const {
        return reinterpret_cast<const Vector3 *>(reinterpret_cast<const char *>(tome) + bytes);
    }
};

struct PortalTome {
    unsigned version, checksum, byteSize, metadata[2];
    Vector3 minimum, maximum;
    unsigned spatialIndex[17];
    VertexOffset gateVertices;
};

struct PortalGeometry {
    const PortalTome *tome;
    int targetCluster, numGates;
    Vector3 cachedMin, cachedMax;
    Vector3 center, boundMin, boundMax;
    int numVertices, firstVertex;
    int gateIndices[16];
    bool userPortal;
};

static inline const float &smaller(const float &a, const float &b) { return a <= b ? a : b; }
static inline const float &larger(const float &a, const float &b) { return a >= b ? a : b; }

struct PortalBounds {
    Vector3 low, high;
    void include(Vector3 point) {
        low = Vector3(smaller(low.v[0], point.v[0]), smaller(low.v[1], point.v[1]),
                      smaller(low.v[2], point.v[2]));
        high = Vector3(larger(high.v[0], point.v[0]), larger(high.v[1], point.v[1]),
                       larger(high.v[2], point.v[2]));
    }
};

static inline const PortalGeometry *geometryFor(const void *handle) {
    if (!handle)
        return 0;
    return reinterpret_cast<const PortalGeometry *>((reinterpret_cast<uintptr_t>(handle) + 7) &
                                                    ~uintptr_t(7));
}

class PortalInfo {
    unsigned char m_mem[160];

  public:
    void getAABB(Vector3 &minimum, Vector3 &maximum) const;
};

// src: PDB 1.10.155
void PortalInfo::getAABB(Vector3 &minimum, Vector3 &maximum) const {
    const PortalGeometry *geometry = geometryFor(m_mem);
    if (geometry->userPortal) {
        PortalBounds bounds = {Vector3(real_7f7fffff, real_7f7fffff, real_7f7fffff),
                               Vector3(real_ff7fffff, real_ff7fffff, real_ff7fffff)};
        const int count = geometry->numVertices;
        const VertexOffset offset = geometry->tome->gateVertices;
        for (int i = 0; i < count; ++i) {
            const int index = geometry->firstVertex + i;
            const Vector3 *vertices = offset.resolve(geometry->tome);
            bounds.include(vertices[index]);
        }
        minimum = bounds.low;
        maximum = bounds.high;
    } else {
        minimum = geometry->cachedMin;
        maximum = geometry->cachedMax;
    }
}
} // namespace Umbra

// @f4 0x1428aedb0
// Reads the count held at +8 of the 8-byte-aligned header found at or after a_memory (null stays null).
struct AlignedHeader
{
	void* unk00;
	uint32_t count;
};

uint32_t Umbra_PortalInfo_getTargetCluster(void* a_memory)
{
	AlignedHeader* header = !a_memory ? 0 : reinterpret_cast<AlignedHeader*>((reinterpret_cast<uintptr_t>(a_memory) + 7) & ~static_cast<uintptr_t>(7));
	return header->count;
}

// @f4 0x1428aee30
struct Row {
    int32_t x;
    int32_t y;
    int32_t z;
};

struct Block {
    char pad00[0x70];
    uint32_t rowsOffset;
};

struct IndexBox {
    volatile int32_t value;
};

struct Node {
    Block* volatile block;
    char pad08[0x48];
    IndexBox box;
};

void Umbra_PortalInfo_getTriangle(Node* node, int extra, Row* first, Row* second, Row* third)
{
    Node* q = !node ? node : (Node*)(((uintptr_t)node + 7) & ~(uintptr_t)7);
    Block* block = q->block;
    IndexBox& boxRef = q->box;
    int firstIndex = boxRef.value;
    Row* rows = (Row*)((char*)block + block->rowsOffset);
    *first = rows[firstIndex];
    int secondIndex = q->box.value + 1 + extra;
    extra += 2;
    *second = rows[secondIndex];
    int thirdIndex = q->box.value + extra;
    *third = rows[thirdIndex];
}
