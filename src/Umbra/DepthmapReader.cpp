// Functions of Umbra/DepthmapReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <cmath>
#include <xmmintrin.h>
#include <math.h>
#include <cstdint>
#include "NiPoint3.h"
#include <algorithm>

// @f4 0x1428b2880
struct Direction2880 { float& operator[](int i){return (&x)[i];} const float& operator[](int i) const {return (&x)[i];} float x; float y; float z; };
struct Result2880 { int x; int y; int z; };
Result2880* Umbra_DepthmapReader_map(Result2880* __restrict result, Direction2880& direction)
{
    float z = direction.z;
    float y = direction.y;
    float x = direction.x;
    int absolute[3];
    absolute[0] = (*(int*)&x) & 0x7fffffff;
    absolute[1] = (*(int*)&y) & 0x7fffffff;
    absolute[2] = (*(int*)&z) & 0x7fffffff;
    int dominant = absolute[0] >= absolute[1] ? (absolute[0] >= absolute[2] ? 0 : 2) : (absolute[1] < absolute[2] ? 2 : 1);
    int next = (1 << dominant) & 3;
    Result2880 out;
    if (absolute[dominant] == 0) { result->x = 0; result->y = 0; result->z = 0; return result; }
    double dominantAbs = std::fabs(static_cast<double>(direction[dominant]));
    float scale = 8.0f / static_cast<float>(dominantAbs);
    out.z = 2 * dominant | (~((*(const unsigned int*)&direction[dominant]) >> 31) & 1);
    out.x = static_cast<int>(scale * direction[next] + 8.0f);
    out.y = static_cast<int>(scale * direction[(1 << next) & 3] + 8.0f);
    result->z = out.z;
    result->x = out.x;
    result->y = out.y;
    return result;
}

// @f4 0x1428b8eb0
// src: reasoned names from the packed depth lookup and projected depth comparison
struct DepthMapFace
{
    int paletteIndicesOffset;
    uint32_t paletteOffset;
};

struct DepthMap
{
    DepthMapFace faces[6];
    struct
    {
        float x;
        float y;
        float z;
        float w;
    } origin;
};

struct CompressedDepthMaps
{
    const DepthMap* maps;
    const uint32_t* paletteIndices;
    const uint16_t* palette;
    int pixelStride;
};

struct DepthMapSample
{
    int x;
    int y;
    int face;
};

struct DepthMapProjection
{
    float components[4];
};

bool Umbra_DepthmapReader_testDirection(const CompressedDepthMaps* depthMaps, int mapIndex, const DepthMapSample& sample,
                   const DepthMapProjection& projection)
{
    const ptrdiff_t face = sample.face;
    const DepthMap& map = depthMaps->maps[mapIndex];
    const float factors[3] = {_mm_cvtss_f32(_mm_load_ss(&projection.components[0])), map.origin.z, map.origin.y};
    const float x = factors[0] * map.origin.x;
    const float y = factors[2] * projection.components[1];
    const float z = factors[1] * projection.components[2];
    const float distance = y + x + z + projection.components[3];
    const int pixelIndex = sample.y * 16 + sample.x;
    const int bitIndex = (pixelIndex * depthMaps->pixelStride + map.faces[face].paletteIndicesOffset) * 4;
    const uint32_t* indices = depthMaps->paletteIndices;
    const uint32_t packedIndices = indices[static_cast<ptrdiff_t>(bitIndex) >> 5];
    const uint8_t paletteIndex = (packedIndices >> (bitIndex & 31)) % 16;
    const uint16_t* palette = depthMaps->palette + map.faces[face].paletteOffset;
    union
    {
        uint32_t bits;
        float depth;
    } threshold;
    threshold.bits = uint32_t(palette[paletteIndex]) << 16;
    const float projectedDepth = distance * projection.components[(face >> 1) & 3];
    return threshold.depth > static_cast<float>(fabs(static_cast<double>(projectedDepth)));
}

// @f4 0x1428b8f70
// Umbra_DepthmapReader_testPosition


struct FaceEntry {
    int32_t offset;
    uint32_t base;
};

struct CubeNode {
    FaceEntry faces[6];
    NiPoint3 pos;
    float pad;
};

struct CubeData {
    CubeNode* nodes;
    uint32_t* nibbles;
    uint16_t* values;
    int32_t stride;
};

static inline int floatAbsBits(float f) {
    return *(int*)&f & 0x7FFFFFFF;
}

static inline void setAbs3(int out[3], int a, int b, int c) {
    out[0] = a;
    out[1] = b;
    out[2] = c;
}

bool Umbra_DepthmapReader_testPosition(CubeData* self, int idx, const NiPoint3* p, float eps) {
    CubeNode* node = &self->nodes[idx];

    float dx = p->x - node->pos.x;
    float dy = p->y - node->pos.y;
    float dz = p->z - node->pos.z;

    float diff[3] = { dx, dy, dz };
    int absDiff[3];
    setAbs3(absDiff, floatAbsBits(dx), floatAbsBits(dy), floatAbsBits(dz));

    int maxAxis;
    if (absDiff[0] >= absDiff[1]) {
        maxAxis = (absDiff[0] >= absDiff[2]) ? 0 : 2;
    } else {
        maxAxis = (absDiff[1] < absDiff[2]) ? 2 : 1;
    }

    int u, v, face;
    int axis1 = (1 << maxAxis) & 3;
    if (absDiff[maxAxis] == 0) {
        u = 0;
        v = 0;
        face = 0;
    } else {
        float inv = 8.0f / std::fabs(diff[maxAxis]);
        uint32_t sign = (*(uint32_t*)&diff[maxAxis] >> 31);
        face = (maxAxis * 2) | (~sign & 1);
        int axis2 = (1 << axis1) & 3;
        u = (int)(inv * diff[axis1] + 8.0f);
        v = (int)(inv * diff[axis2] + 8.0f);
    }

    int bitOffset = ((v * 16 + u) * self->stride + node->faces[face].offset) * 4;
    uint8_t nibble = (uint8_t)((self->nibbles[bitOffset >> 5] >> (bitOffset & 31)) & 0xF);
    const uint16_t* palette = self->values + node->faces[face].base;
    uint32_t raw = (uint32_t)palette[nibble] << 16;
    float val = *(float*)&raw;
    return std::fabs(diff[(face >> 1) & 3]) < (val + eps);
}

// @f4 0x142916cb0
struct UmbraVisVec3 {
	float x;
	float y;
	float z;

	const float& operator[](int i) const { return (&x)[i]; }
	inline float dot(const UmbraVisVec3& other) const { return x * other.x + y * other.y + z * other.z; }
};

struct UmbraVisPlane {
	UmbraVisVec3 normal;
	float dist;

	const float& operator[](int i) const { return (&normal.x)[i]; }
};

struct UmbraVisFace {
	int offset;
	unsigned int base;
};

struct UmbraVisEntry {
	UmbraVisFace faces[6];
	UmbraVisVec3 pos;
	int pad;
};

struct UmbraVisMap {
	UmbraVisEntry* entries;
	unsigned int* nibbles;
	unsigned short* halfFloats;
	int stride;

	bool TestPlaneVisibility(int index, const UmbraVisVec3& dir, const UmbraVisPlane& plane) const; // src: reasoned Umbra cubemap visibility test against plane
};

bool UmbraVisMap::TestPlaneVisibility(int index, const UmbraVisVec3& dir, const UmbraVisPlane& plane) const { // src: reasoned Umbra cubemap visibility test against plane
	const UmbraVisEntry& entry = entries[index];
	float z = dir.z;
	float y = dir.y;
	float x = dir.x;
	int absBits[3];
	absBits[0] = (*(const int*)&x) & 0x7fffffff;
	absBits[1] = (*(const int*)&y) & 0x7fffffff;
	absBits[2] = (*(const int*)&z) & 0x7fffffff;
	int majorAxis = (absBits[0] >= absBits[1]) ? ((absBits[0] >= absBits[2]) ? 0 : 2) : ((absBits[1] < absBits[2]) ? 2 : 1);

	int u, v, faceIdx;
	int axis1 = (1 << majorAxis) & 3;
	if (absBits[majorAxis] == 0) {
		u = 0;
		v = 0;
		faceIdx = 0;
	} else {
		// Q14: scalar _mm_set_ss wrappers and CSE'd reciprocal keep entry in r11 and dir in rbx with exact XMM allocation
		float majorAbs = (float)fabs(_mm_cvtss_f32(_mm_set_ss(dir[majorAxis])));
		faceIdx = (majorAxis * 2) | (~((*(const unsigned int*)&dir[majorAxis]) >> 31) & 1);
		u = (int)((_mm_cvtss_f32(_mm_set_ss(8.0f)) / majorAbs) * dir[axis1] + 8.0f);
		int axis2 = (1 << axis1) & 3;
		v = (int)((_mm_cvtss_f32(_mm_set_ss(8.0f)) / majorAbs) * dir[axis2] + 8.0f);
	}

	float dot = plane.normal.dot(entry.pos) + plane.dist;
	int cellIdx = ((v << 4) + u) * stride + entry.faces[faceIdx].offset;
	int bitOffset = cellIdx << 2;
	unsigned char nibble = (unsigned char)((nibbles[bitOffset >> 5] >> (bitOffset & 0x1f)) & 0xf);
	unsigned short halfVal = (halfFloats + entry.faces[faceIdx].base)[nibble];
	unsigned int val32 = ((unsigned int)halfVal) << 16;
	float threshold = *(const float*)&val32;
	return threshold > (float)fabs(dot * plane[(faceIdx >> 1) & 3]);
}
