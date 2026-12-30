// Functions of shared/tempeffects/BSDismemberUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <string.h>
#include <xmmintrin.h>
#include "shared/NiColorA.h"
#include "NiPoint2.h"

// @f4 0x14029b800  shared/tempeffects/BSDismemberUtils.cpp:388
typedef unsigned short VertexIndex;
typedef unsigned __int64 FaceKey;
struct NiPoint3 {
    float x, y, z;
    void operator=(const NiPoint3 &rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
    }
};
struct BoneIndices {
    unsigned char components[4];
};
extern const NiColorA NiColorA_WHITE;
extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint2 NiPoint2_ZERO;
struct __declspec(align(16)) NiPoint3A {
    NiPoint3 direction;
    float w;
    NiPoint3A &operator=(const NiPoint3A &rhs) {
        _mm_store_ps(&direction.x, _mm_load_ps(&rhs.direction.x));
        return *this;
    }
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3 &p) { direction = p; }
    bool near(const NiPoint3 &p, float epsilon) const {
        NiPoint3A other(p);
        __m128 delta = _mm_sub_ps(_mm_load_ps(&direction.x), _mm_load_ps(&other.direction.x));
        __m128 magnitude = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), delta), delta);
        return (_mm_movemask_ps(_mm_cmple_ps(magnitude, _mm_set1_ps(epsilon))) & 7) == 7;
    }
};
struct VertexData {
    NiColorA color, boneWeights;
    NiPoint3A position, normal, tangent, bitangent;
    __declspec(align(16)) NiPoint2 uv, uv2;
    __declspec(align(16)) BoneIndices bones;
    __declspec(align(16)) VertexIndex sourceIndex, meshIndex;
    __declspec(align(16)) float attribute;

    VertexData() {
        color = NiColorA_WHITE;
        {
            NiColorA zero = {0.0f, 0.0f, 0.0f, 0.0f};
            boneWeights = zero;
        }
        bitangent.direction = NiPoint3_ZERO;
        tangent = bitangent;
        normal = bitangent;
        position = bitangent;

        uv = uv2 = NiPoint2_ZERO;
        memset(bones.components, 0, sizeof(bones.components));
        memset(&attribute, 0, sizeof(attribute));
    }
};
struct EdgeIntersect {
    FaceKey faces[64];
    VertexIndex low, high, vertex, count;
};
struct MeatCapData {
    NiPoint3 positions[2048], normals[2048], tangents[2048], bitangents[2048];
    NiPoint2 uv[2048], uv2[2048];
    NiColorA colors[2048], boneWeights[2048];
    BoneIndices bones[2048];
    float attributes[2048];
    VertexIndex indices[6144], sourceIndices[2048];
    unsigned char vertexWorkspace[0x3a000 - 0x38000];
    EdgeIntersect edges[6144];
    VertexIndex triangleGroups[2048], indexCount, vertexCount;
    unsigned meshState, edgeCount;
};
struct SplittingPlane {
    NiPoint3 normal;
    float distance;
};
extern SplittingPlane *NiPlane_ctor_NiPoint3(SplittingPlane *, const NiPoint3 &, const NiPoint3 &);
extern float BSDismember_EdgePlaneIntersect(const SplittingPlane &, const VertexData &, const VertexData &,
                           VertexData &);
extern void BSDismember_StoreTriData(VertexData &, VertexData &, VertexData &, MeatCapData &,
                          unsigned char);
extern void BSDismember_VertexData_dtor(VertexData *);
static inline FaceKey faceOf(const VertexData &a, const VertexData &b, const VertexData &c) {
    return (((FaceKey(c.sourceIndex) << 16) | b.sourceIndex) << 16) | a.sourceIndex;
}
static inline VertexIndex lower(VertexIndex a, VertexIndex b) { return a < b ? a : b; }
static inline VertexIndex higher(VertexIndex a, VertexIndex b) { return a > b ? a : b; }
static inline void reuseEdge(MeatCapData &mesh, unsigned i, const VertexData &a,
                             const VertexData &b, VertexData &result, FaceKey face) {
    if (mesh.edges[i].low == lower(a.sourceIndex, b.sourceIndex) &&
        mesh.edges[i].high == higher(a.sourceIndex, b.sourceIndex)) {
        result.meshIndex = mesh.edges[i].vertex;
        if (mesh.edges[i].count) {
            mesh.edges[i].faces[mesh.edges[i].count] = face;
            ++mesh.edges[i].count;
        }
    }
}
static inline void reusePosition(MeatCapData &mesh, VertexIndex i, VertexData &result,
                                 float &fraction, float epsilon, const VertexData &a,
                                 const VertexData &b, const VertexData &c) {
    if (result.position.near(mesh.positions[mesh.edges[i].vertex], epsilon)) {
        result.meshIndex = mesh.edges[i].vertex;
        if (mesh.edges[i].count) {
            mesh.edges[i].faces[mesh.edges[i].count] = faceOf(a, b, c);
            ++mesh.edges[i].count;
        }
        fraction = FLT_MAX;
    }
}

void BSDismember_DoFacePlaneCut(const __m128 &arCutPos, const __m128 &arCutNormal, VertexData &arV0, VertexData &arV1,
                   VertexData &arV2, MeatCapData &apMeatCapData) {
    __m128 p = arCutPos, n = arCutNormal;
    SplittingPlane cutplane;
    NiPlane_ctor_NiPoint3(&cutplane, *reinterpret_cast<const NiPoint3 *>(&n),
                  *reinterpret_cast<const NiPoint3 *>(&p));
    VertexData eV0, eV1, eV2;
    eV0.sourceIndex = eV1.sourceIndex = eV2.sourceIndex = 0xffff;
    eV0.meshIndex = eV1.meshIndex = eV2.meshIndex = 0xffff;
    const FaceKey face = faceOf(arV0, arV1, arV2);
    for (unsigned i = 0; i < apMeatCapData.edgeCount; ++i) {
        reuseEdge(apMeatCapData, i, arV0, arV1, eV0, face);
        reuseEdge(apMeatCapData, i, arV1, arV2, eV1, face);
        reuseEdge(apMeatCapData, i, arV2, arV0, eV2, face);
    }
    float u = FLT_MAX, v = FLT_MAX, w = FLT_MAX;
    if (eV0.meshIndex == 0xffff)
        u = BSDismember_EdgePlaneIntersect(cutplane, arV0, arV1, eV0);
    if (eV1.meshIndex == 0xffff)
        v = BSDismember_EdgePlaneIntersect(cutplane, arV1, arV2, eV1);
    if (eV2.meshIndex == 0xffff)
        w = BSDismember_EdgePlaneIntersect(cutplane, arV2, arV0, eV2);
    for (VertexIndex i = 0; i < apMeatCapData.edgeCount; ++i) {
        const float epsilon = 0.01f;
        reusePosition(apMeatCapData, i, eV0, u, epsilon, arV0, arV1, arV2);
        reusePosition(apMeatCapData, i, eV1, v, epsilon, arV0, arV1, arV2);
        reusePosition(apMeatCapData, i, eV2, w, epsilon, arV0, arV1, arV2);
    }
    BSDismember_StoreTriData(arV0, eV0, eV2, apMeatCapData, 4);
    BSDismember_StoreTriData(eV0, arV1, eV1, apMeatCapData, 4);
    BSDismember_StoreTriData(eV2, eV1, arV2, apMeatCapData, 4);
    BSDismember_StoreTriData(eV0, eV1, eV2, apMeatCapData, 4);
    if (u != FLT_MAX) {
        apMeatCapData.edges[apMeatCapData.edgeCount].low = lower(arV0.sourceIndex, arV1.sourceIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].high = higher(arV0.sourceIndex, arV1.sourceIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].vertex = eV0.meshIndex;
        if (u >= 0 && u <= 1) {
            apMeatCapData.edges[apMeatCapData.edgeCount].faces[apMeatCapData.edges[apMeatCapData.edgeCount].count] = faceOf(arV0, arV1, arV2);
            ++apMeatCapData.edges[apMeatCapData.edgeCount].count;
        }
        ++apMeatCapData.edgeCount;
    }
    if (v != FLT_MAX) {
        apMeatCapData.edges[apMeatCapData.edgeCount].low = lower(arV1.sourceIndex, arV2.sourceIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].high = higher(arV1.sourceIndex, arV2.sourceIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].vertex = eV1.meshIndex;
        if (v >= 0 && v <= 1) {
            apMeatCapData.edges[apMeatCapData.edgeCount].faces[apMeatCapData.edges[apMeatCapData.edgeCount].count] = faceOf(arV0, arV1, arV2);
            ++apMeatCapData.edges[apMeatCapData.edgeCount].count;
        }
        ++apMeatCapData.edgeCount;
    }
    if (w != FLT_MAX) {
        apMeatCapData.edges[apMeatCapData.edgeCount].low = lower(arV2.sourceIndex, arV0.sourceIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].high = higher(arV2.sourceIndex, arV0.sourceIndex);
        apMeatCapData.edges[apMeatCapData.edgeCount].vertex = eV2.meshIndex;
        if (w >= 0 && w <= 1) {
            apMeatCapData.edges[apMeatCapData.edgeCount].faces[apMeatCapData.edges[apMeatCapData.edgeCount].count] = faceOf(arV0, arV1, arV2);
            ++apMeatCapData.edges[apMeatCapData.edgeCount].count;
        }
        ++apMeatCapData.edgeCount;
    }
    BSDismember_VertexData_dtor(&eV2);
    BSDismember_VertexData_dtor(&eV1);
    BSDismember_VertexData_dtor(&eV0);
}
