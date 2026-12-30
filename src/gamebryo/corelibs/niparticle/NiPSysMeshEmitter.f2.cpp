// Functions of gamebryo/corelibs/niparticle/NiPSysMeshEmitter in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include <math.h>
#include <cmath>
#include "shared/Point3.h"
#include "types/NiParticleSystem.h"
#include "types/NiPSysEmitter.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"

// @f4 0x141c58cc0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:702
namespace ns_NiPSysMeshEmitter_IsEqual {
// NiPSysMeshEmitter::IsEqual (vtable slot 31): equal when the base emitter
// data matches, both hold equal emitter meshes, and the velocity type,
// emission type and emission axis are the same.
struct NiPSysMeshEmitter
{
	char pad00[0xB8];
	NiObject** meshes;        // +0xB8
	uint16_t meshCapacity;    // +0xC0
	uint16_t meshCount;       // +0xC2
	char padC4[0xE0 - 0xC4];
	uint32_t velocityType;    // +0xE0
	uint32_t emissionType;    // +0xE4
	char padE8[8];
	float axisX;              // +0xF0
	float axisY;              // +0xF4
	float axisZ;              // +0xF8
};

bool NiPSysEmitter_IsEqual(NiPSysMeshEmitter* self, NiPSysMeshEmitter* other);

bool NiPSysMeshEmitter_IsEqual(NiPSysMeshEmitter* self, NiPSysMeshEmitter* pkObject)
{
	if (!NiPSysEmitter_IsEqual(self, pkObject))
		return false;
	unsigned int count = self->meshCount;
	if (count != pkObject->meshCount)
		return false;
	for (unsigned int i = 0; i < count; ++i) {
		NiObject* mine = self->meshes[i];
		NiObject* theirs = pkObject->meshes[i];
		if (mine) {
			if (!theirs || !mine->IsEqual(theirs))
				return false;
		} else if (theirs)
			return false;
	}
	if (self->velocityType != pkObject->velocityType)
		return false;
	if (self->emissionType != pkObject->emissionType)
		return false;
	if (self->axisX != pkObject->axisX || self->axisY != pkObject->axisY || self->axisZ != pkObject->axisZ)
		return false;
	return true;
}
}   // namespace ns_NiPSysMeshEmitter_IsEqual

// @f4 0x141c599c0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:380
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysMeshEmitter_TransformIntoCoordinateSpace {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

namespace BSRandom {
float Float0To1();
float Float(float aMin, float aMax);
} // namespace BSRandom



class NiPSysMeshEmitter : public NiPSysEmitter {
    enum InitialVelocityType { VELOCITY_USE_NORMALS, VELOCITY_USE_RANDOM, VELOCITY_USE_DIRECTION };
    char geometryLists[0x70];
    InitialVelocityType m_eInitVelocityType;
    // The axis occupies a full aligned vector after the two mode fields.
    __declspec(align(16)) NiPoint3A m_kEmitAxis;

  protected:
    void TransformIntoCoordinateSpace(NiAVObject *pkObj, NiPoint3A &kPosition, NiPoint3A &kVelocity);
};

extern const __m128 DirectX_g_XMInfinity;

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector() {}
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
    PackedVector &operator+=(PackedVector rhs) {
        _mm_store_ps(cells, _mm_add_ps(*this, rhs));
        return *this;
    }
};

struct RotationRows {
    PackedVector row[3];
    PackedVector rotate(__m128 v) const {
        RotationRows weighted;
        weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
        weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
        weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
        return _mm_add_ps(_mm_add_ps(weighted.row[0], weighted.row[1]), weighted.row[2]);
    }
};

template <int order> static inline __m128 permute(PackedVector v) {
    return _mm_shuffle_ps(v, v, order);
}

static inline __m128 Normalize(__m128 direction) {
    PackedVector squares = _mm_mul_ps(direction, direction);
    PackedVector yz = permute<0x99>(squares);
    PackedVector sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    __m128 length = _mm_sqrt_ps(permute<0>(sum));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, nonzero);
    return _mm_and_ps(unit, finite);
}

extern const __m128 DirectX_g_XMIdentityR3;
extern const __m128 DirectX_g_XMOne;

static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y, __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                             _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                                        _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}

static __forceinline NiTransform InvertTransform(const NiTransform &source) {
    NiTransform kInvPSys;
    // The inverse starts with unit scale before the packed translation replaces it.
    kInvPSys.m_fScale = 1.0f;
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = DirectX_g_XMIdentityR3;
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(kInvPSys.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(kInvPSys.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(kInvPSys.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&kInvPSys.m_Translate.x, inv);
    return kInvPSys;
}

// src: PC_PDB_2019 0x141c599c0
void NiPSysMeshEmitter::TransformIntoCoordinateSpace(NiAVObject *pkObj, NiPoint3A &kPosition,
                                                     NiPoint3A &kVelocity) {
    if (!pkObj)
        return;
    const NiTransform &source = m_pkTarget->m_kWorld;
    NiTransform kEmitterToPSys = InvertTransform(source) * pkObj->m_kWorld;

    RotationRows rotation;
    rotation.row[1] = _mm_load_ps(kEmitterToPSys.m_Rotate.m_pEntry[1].m_pt);
    rotation.row[0] = _mm_load_ps(kEmitterToPSys.m_Rotate.m_pEntry[0].m_pt);
    rotation.row[2] = _mm_load_ps(kEmitterToPSys.m_Rotate.m_pEntry[2].m_pt);
    __m128 point = kPosition;
    // Scale follows the translation in the fourth lane.
    PackedVector scale;
    PackedVector y = _mm_mul_ps(rotation.row[1], _mm_shuffle_ps(point, point, 0x55));
    PackedVector translation = _mm_load_ps(&kEmitterToPSys.m_Translate.x);
    PackedVector x = _mm_mul_ps(rotation.row[0], _mm_shuffle_ps(point, point, 0));
    PackedVector z = _mm_mul_ps(rotation.row[2], _mm_shuffle_ps(point, point, 0xaa));
    x += y;
    z += x;
    scale = _mm_shuffle_ps(translation, translation, 0xff);
    kPosition = _mm_add_ps(_mm_mul_ps(z, scale), translation);

    switch (m_eInitVelocityType) {
    case VELOCITY_USE_NORMALS:
        kVelocity = static_cast<__m128>(rotation.rotate(kVelocity));
        break;
    case VELOCITY_USE_RANDOM: {
        kVelocity.x = BSRandom::Float(-1.0f, 1.0f);
        kVelocity.y = BSRandom::Float(-1.0f, 1.0f);
        kVelocity.z = BSRandom::Float(-1.0f, 1.0f);
        kVelocity = Normalize(kVelocity);
        float variation = BSRandom::Float0To1();
        float speed = (variation - 0.5f) * m_fSpeedVar + m_fSpeed;
        const __m128 factor = _mm_set1_ps(speed);
        kVelocity = _mm_mul_ps(_mm_load_ps(&kVelocity.x), factor);
        break;
    }
    case VELOCITY_USE_DIRECTION: {
        __m128 direction = rotation.rotate(m_kEmitAxis);
        float variation = BSRandom::Float0To1();
        NiPoint3 unit(direction.m128_f32[0], direction.m128_f32[1], direction.m128_f32[2]);
        float speed = m_fSpeed + (variation - 0.5f) * m_fSpeedVar;
        unit.Unitize();
        kVelocity.x = unit.x;
        kVelocity.y = unit.y;
        kVelocity.z = unit.z;
        kVelocity = _mm_mul_ps(_mm_load_ps(&kVelocity.x), _mm_set1_ps(speed));
        break;
    }
    }
}
}   // namespace ns_NiPSysMeshEmitter_TransformIntoCoordinateSpace
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c59ce0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:478
namespace ns_NiPSysMeshEmitter_EmitFromSkinnedVertex {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

union NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    struct { float x, y, z; };
    __m128 v;
};


namespace BSRandom {
float Float0To1();
}

void GetSkinnedVertex(BSTriShape*, int, NiPoint3&, NiPoint3&);

class NiPSysMeshEmitter {
public:
    char reserved[0xe0];
    int m_eInitVelocityType;

protected:
    bool EmitFromSkinnedVertex(BSTriShape* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity);
};

// src: PC_PDB_2019 0x141c59ce0
bool NiPSysMeshEmitter::EmitFromSkinnedVertex(BSTriShape* pkGeomEmitter, NiPoint3& kPosition, NiPoint3& kVelocity)
{
    const float fRandom = BSRandom::Float0To1();
    const unsigned int uiCount = pkGeomEmitter->VertexCount - 1;
    const int iVertex = static_cast<int>(static_cast<float>(uiCount) * fRandom);

    NiPoint3 kVertex(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    NiPoint3 kNormal(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    GetSkinnedVertex(pkGeomEmitter, iVertex, kVertex, kNormal);

    kPosition = kVertex;

    if (m_eInitVelocityType == 0)
    {
        const float fLen = sqrtf(kVelocity.x * kVelocity.x + kVelocity.y * kVelocity.y + kVelocity.z * kVelocity.z);
        const __m128 scaled = _mm_mul_ps(_mm_set1_ps(fLen), kNormal.v);
        kVelocity.y = _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0x55));
        kVelocity.x = _mm_cvtss_f32(scaled);
        kVelocity.z = _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0xaa));
    }

    return true;
}
}   // namespace ns_NiPSysMeshEmitter_EmitFromSkinnedVertex

// @f4 0x141c5abf0  gamebryo/corelibs/niparticle/NiPSysMeshEmitter.cpp:430
namespace ns_GetSkinnedVertex {
struct __declspec(align(16)) Point {
  float x, y, z;
  __m128 vector() const { return _mm_load_ps(&x); }
  Point &operator+=(__m128 p) {
    set(_mm_add_ps(p, vector()));
    return *this;
  }
  void set(__m128 p) { _mm_store_ps(&x, p); }
};
struct Vector {
  __m128 v;
  Vector(__m128 value) : v(value) {}
  operator __m128() const { return v; }
  Vector operator+(const Vector &other) const { return _mm_add_ps(v, other.v); }
  Vector operator*(const Vector &other) const { return _mm_mul_ps(v, other.v); }
  Vector w() const { return _mm_shuffle_ps(v, v, 0xff); }
  Vector rotate(const __m128 *rows) const {
    Vector x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
    Vector y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
    Vector z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
    return x + y + z;
  }
};
struct __declspec(align(16)) TranslationScale {
  float x, y, z, scale;
  __m128 vector() const { return _mm_load_ps(&x); }
};
struct Transform {
  Transform NiTransform_operator_mul_BGSInteractionUtils(const Transform &) const;
  __m128 basis[3];
  TranslationScale translateScale;
  Vector apply(Vector p) const {
    Vector translation = translateScale.vector();
    Vector rotated = p.rotate(basis);
    Vector scale = translation.w();
    return rotated * scale + translation;
  }
};

struct BindPose {
  char bound[0x10];
  Transform transform;
};
struct BindData {
  char header[16];
  BindPose *bones;
};
struct Skin {
  char state[0x28];
  Transform **boneTransforms;
  char options[0x10];
  BindData *bind;
};
struct GeometryData {
  char header[0x18];
  unsigned short *vectors;
  unsigned char *weights;
};
extern void *BSPositionData_TagS;
extern const Point3 NiPoint3_ZERO;
extern float DirectX_PackedVector_XMConvertHalfToFloat(unsigned short);
static inline void readPoint(Point &point, const unsigned short *stream) {

  point.x = DirectX_PackedVector_XMConvertHalfToFloat(stream[0]);
  point.y = DirectX_PackedVector_XMConvertHalfToFloat(stream[1]);
  point.z = DirectX_PackedVector_XMConvertHalfToFloat(stream[2]);
}
struct Geometry {
  char header[0x140];
  Skin *skin;
  char meshData[0x1c];
  unsigned short vertexCount;
  GeometryData *NiObjectNET_GetExtraData(void **);
  void GetSkinnedVertex(unsigned, Point &, Point &);
};

void Geometry::GetSkinnedVertex(unsigned auiIndex, Point &aVertex, Point &aNormal) {
  Skin *instance = skin;
  GeometryData *data = NiObjectNET_GetExtraData(&BSPositionData_TagS);
  if (data && instance) {
    unsigned short *positions = data->vectors;
    unsigned short *normals = positions + 3u * vertexCount;
    unsigned offset = auiIndex * 3;
    readPoint(aVertex, positions + offset);
    readPoint(aNormal, normals + offset);
    float weights[4];
    unsigned char indices[4];
    unsigned char *stream = data->weights;
    unsigned base = auiIndex * 12;
    weights[0] = DirectX_PackedVector_XMConvertHalfToFloat(
        *reinterpret_cast<const unsigned short *>(stream + (auiIndex * 12)));
    weights[1] = DirectX_PackedVector_XMConvertHalfToFloat(
        *reinterpret_cast<const unsigned short *>(stream + (auiIndex * 12 + 2)));
    weights[2] = DirectX_PackedVector_XMConvertHalfToFloat(
        *reinterpret_cast<const unsigned short *>(stream + (auiIndex * 12 + 4)));

    indices[0] = stream[base + 8];
    indices[1] = stream[base + 9];
    indices[2] = stream[base + 10];
    indices[3] = stream[base + 11];
    weights[3] = 1.0f - (weights[0] + weights[1] + weights[2]);
    Point outvert = {NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z};

    for (unsigned i = 0; i < 4; ++i) {
      float weight = weights[i];
      if (weight == 0)
        break;
      unsigned index = indices[i];
      Transform *bone = instance->boneTransforms[index];
      if (bone) {
        Transform boneMatrix =
            bone->NiTransform_operator_mul_BGSInteractionUtils(instance->bind->bones[index].transform);
        __m128 weighted =
            _mm_mul_ps(boneMatrix.apply(aVertex.vector()), _mm_set1_ps(weight));
        outvert += weighted;
      }
    }
    aVertex.set(outvert.vector());
  }
}
}   // namespace ns_GetSkinnedVertex

// @f4 0x142af2420  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysMeshEmitter;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysMeshEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysMeshEmitter = result;
}

// @f4 0x142af2440  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysMeshEmitter;

void init_ISQRT_FACTOR_NiPSysMeshEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysMeshEmitter = result;
}
