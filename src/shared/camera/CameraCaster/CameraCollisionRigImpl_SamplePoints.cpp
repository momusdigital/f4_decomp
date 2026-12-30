#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "Setting.h"
#include "hknpCollisionTypes.h"
#include "shared/CFilter.h"

extern const float fBS2HkScaleSC_CameraCaster; // fBS2HkScaleSC
extern SettingT<INISettingCollection> fCameraCollisionRigCastLength;
extern float CameraCollisionRigImpl_fRowSpreadRad; // CameraCollisionRigImpl::fRowSpreadRad
extern float CameraCollisionRigImpl_fColSpreadRad; // CameraCollisionRigImpl::fColSpreadRad
extern float CameraCollisionRigImpl_fStartRowOffsetRad; // CameraCollisionRigImpl::fStartRowOffsetRad
extern float CameraCollisionRigImpl_fStartColOffsetRad; // CameraCollisionRigImpl::fStartColOffsetRad
extern const NiPoint3 NiPoint3_UNIT_Y; // NiPoint3::UNIT_Y

// Q14: stand-in body for NiMatrix3::operator*(const NiMatrix3&) (kept copy 0x14013e380, declared out of line in
// NiMatrix3.h); each result row is initialized with the X term before accumulating the Y and Z terms
inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    NiMatrix3 kResult;
    __m128 kIn0 = _mm_load_ps(mat.m_pEntry[0].m_pt);
    __m128 kIn1 = _mm_load_ps(mat.m_pEntry[1].m_pt);
    _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_mul_ps(_mm_load_ps(m_pEntry[0].m_pt), _mm_shuffle_ps(kIn0, kIn0, 0x00)));
    _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(_mm_load_ps(kResult.m_pEntry[0].m_pt), _mm_mul_ps(_mm_load_ps(m_pEntry[1].m_pt), _mm_shuffle_ps(kIn0, kIn0, 0x55))), _mm_mul_ps(_mm_load_ps(m_pEntry[2].m_pt), _mm_shuffle_ps(kIn0, kIn0, 0xaa))));
    _mm_store_ps(kResult.m_pEntry[1].m_pt, _mm_mul_ps(_mm_load_ps(m_pEntry[0].m_pt), _mm_shuffle_ps(kIn1, kIn1, 0x00)));
    _mm_store_ps(kResult.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(_mm_load_ps(kResult.m_pEntry[1].m_pt), _mm_mul_ps(_mm_load_ps(m_pEntry[1].m_pt), _mm_shuffle_ps(kIn1, kIn1, 0x55))), _mm_mul_ps(_mm_load_ps(m_pEntry[2].m_pt), _mm_shuffle_ps(kIn1, kIn1, 0xaa))));
    __m128 kIn2 = _mm_load_ps(mat.m_pEntry[2].m_pt);
    _mm_store_ps(kResult.m_pEntry[2].m_pt, _mm_mul_ps(_mm_load_ps(m_pEntry[0].m_pt), _mm_shuffle_ps(kIn2, kIn2, 0x00)));
    _mm_store_ps(kResult.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(_mm_load_ps(kResult.m_pEntry[2].m_pt), _mm_mul_ps(_mm_load_ps(m_pEntry[1].m_pt), _mm_shuffle_ps(kIn2, kIn2, 0x55))), _mm_mul_ps(_mm_load_ps(m_pEntry[2].m_pt), _mm_shuffle_ps(kIn2, kIn2, 0xaa))));
    return kResult;
}

namespace MovementUtils
{
    float ComputePitchFromVector(const NiPoint3& pt);
    float ComputeHeadingFromVector(const NiPoint3& pt);
}


class hknpSphereShape : public hknpShape
{
};

class hknpCollisionFilter;

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// Q14: Havok's inline hkcdRay::setEndPoints helper (zero components made positive, reciprocal direction with octant bits in W)
inline void setRayEndPoints(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end)
{
    ray.m_origin = start;
    hkVector4f direction;
    direction.setSub(end, start);
    ray.m_direction.setXYZ_W(direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    ray.m_direction.zeroIfTrue(ray.m_direction.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(ray.m_direction);
    invDirection.setInt24W(ray.m_direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_invDirection = invDirection;
}

struct hknpShapeCastQuery : hknpCollisionQuery
{
    // Q14: inline hknpShapeCastQuery constructor initializing query tolerances and ray endpoints from start, direction, and distance
    hknpShapeCastQuery(const hknpShape& shape, hkVector4fParameter castStartPosition, hkVector4fParameter castDirection, hkSimdFloat32Parameter maxDistance)
        : m_shape(&shape)
    {
        m_body = 0;
        m_accuracy = 0.001f;
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        hkVector4f endPosition;
        endPosition.setAddMul(castStartPosition, castDirection, maxDistance);
        setRayEndPoints(m_ray, castStartPosition, endPosition);
    }

    const hknpShape* m_shape;
    hkUint64 m_unk28;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkUint32 m_unk6c;
    const hknpBody* m_body;
    hkUint64 m_unk78;
};

class bhkCollisionQueryRequest
{
public:
    bhkCollisionQueryRequest(const hknpShapeCastQuery& query, const hkRotationf& rotation, unsigned char flags);

    hkVector4f From;
    hkVector4f To;
    hkVector4f Vec;
    hkUint64 CustomCollideLayers;
    hkRefPtr<const hknpShape> spShape;
    unsigned int uiFilter;
    unsigned int uiFlags;
    unsigned int uiResultIdx;
};

struct bhkCollisionQueryResultHandle
{
    bhkCollisionQueryResultHandle();
    unsigned __int64 ullData;
};

namespace bhkCollisionQuery
{
    bhkCollisionQueryResultHandle RequestQuery(const bhkCollisionQueryRequest& request);
}


namespace BSSpring
{
    template <typename T>
    struct SpringState
    {
        T Position;
        T Velocity;
        float fSpringConstant;
    };
}

class CameraCollisionRigImpl
{
public:
    enum SAMPLE_STATE
    {
        SAMPLE_STATE_NotSampling
    };
    enum
    {
        SAMPLE_ROWS = 4,
        SAMPLE_COLS = 5
    };

    void SamplePoints(const NiPoint3& arFrom, const NiPoint3& arTo);

    unsigned char QueryShapeBuffer[256];
    bhkCollisionQueryResultHandle SampleQueries[SAMPLE_ROWS][SAMPLE_COLS];
    float SampleHitFractions[SAMPLE_ROWS][SAMPLE_COLS];
    BSSpring::SpringState<NiPoint2> AdjustmentSpring;
    CFilter QueryFilter;
    hknpSphereShape* pQueryShape;
    float fSphereRadius;
    SAMPLE_STATE eSampleState;
};

// src: PC_PDB_2019 0x14082c4b0
void CameraCollisionRigImpl::SamplePoints(const NiPoint3& arFrom, const NiPoint3& arTo)
{
    if (eSampleState != SAMPLE_STATE_NotSampling || !pQueryShape)
        return;

    hkVector4f fromHk;
    fromHk(0) = arFrom.x * fBS2HkScaleSC_CameraCaster;
    fromHk(1) = arFrom.y * fBS2HkScaleSC_CameraCaster;
    fromHk(2) = arFrom.z * fBS2HkScaleSC_CameraCaster;
    fromHk(3) = 0.0f;
    NiPoint3 castDir = arTo - arFrom;

    float castLength = castDir.Length();
    float maxLength = fCameraCollisionRigCastLength.Float();
    castLength = castLength < maxLength ? castLength : maxLength;
    castLength *= fBS2HkScaleSC_CameraCaster;

    NiMatrix3 castDirRot;
    castDirRot.FromEulerAnglesZXY(MovementUtils::ComputeHeadingFromVector(castDir), -MovementUtils::ComputePitchFromVector(castDir), 0.0f);

    NiMatrix3 sampleRot;
    hkVector4f sampleCastDirHk;
    for (unsigned int row = 0; row < SAMPLE_ROWS; ++row)
    {
        for (unsigned int col = 0; col < SAMPLE_COLS; ++col)
        {
            SampleHitFractions[row][col] = -1.0f;
            NiPoint3 sampleDir = NiPoint3_UNIT_Y; // Q14: read the unit Y sample axis before building the rotation matrix
            sampleRot.FromEulerAnglesZXY((float)col * CameraCollisionRigImpl_fColSpreadRad + CameraCollisionRigImpl_fStartColOffsetRad, (float)row * CameraCollisionRigImpl_fRowSpreadRad + CameraCollisionRigImpl_fStartRowOffsetRad, 0.0f);
            sampleRot = castDirRot * sampleRot;
            // Q14: inline NiMatrix3 * NiPoint3 product; the game evaluates y before x
            NiPoint3 kWorldDir;
            kWorldDir.y = sampleRot.m_pEntry[0].v.y * sampleDir.x + sampleRot.m_pEntry[1].v.y * sampleDir.y + sampleRot.m_pEntry[2].v.y * sampleDir.z;
            kWorldDir.x = sampleRot.m_pEntry[0].v.x * sampleDir.x + sampleRot.m_pEntry[1].v.x * sampleDir.y + sampleRot.m_pEntry[2].v.x * sampleDir.z;
            kWorldDir.z = sampleRot.m_pEntry[0].v.z * sampleDir.x + sampleRot.m_pEntry[1].v.z * sampleDir.y + sampleRot.m_pEntry[2].v.z * sampleDir.z;
            sampleCastDirHk(0) = kWorldDir.x;
            sampleCastDirHk(1) = kWorldDir.y;
            sampleCastDirHk(2) = kWorldDir.z;
            sampleCastDirHk(3) = 0.0f;

            hknpShapeCastQuery shapeCastQuery(*pQueryShape, fromHk, sampleCastDirHk, hkSimdFloat32(castLength));
            shapeCastQuery.m_filterData.m_collisionFilterInfo = QueryFilter.uiFilter;

            hkRotationf queryRot;
            queryRot.setIdentity();
            bhkCollisionQueryRequest queryRequest(shapeCastQuery, queryRot, 1);
            SampleQueries[row][col] = bhkCollisionQuery::RequestQuery(queryRequest);
        }
    }
}
