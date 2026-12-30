// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkgpConvexHull
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "types/hkgpConvexHull.h"
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkgpConvexHull[16 * 4];
}

// @f4 0x14181a3d0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:2269
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToFirstIndex")


#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkgpConvexHull
#define hkVector4Comparison_maskToFirstIndex hkVector4Comparison_maskToFirstIndex_2
#undef hkVector4Comparison_maskToFirstIndex
#undef HK_MASKTOCMP_F


extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];
extern const char str_No_mass_properties_available[];
extern const char str_hkgpConvexHull_buildMassProperties_need[];

struct hkgpConvexHullImpl
{
    unsigned char m_beforeUid[0x1e8];
    hkUint32 m_uid;
    hkBool m_hasMassProperties;
};


// src: PC_PDB_2019 0x14181a3d0
hkVector4f hkgpConvexHull::getMajorPlane() const
{
    struct Workspace
    {
        // The error stream is destroyed before the inertia vector is needed.
        __declspec(align(16)) unsigned char phase[
            sizeof(hkErrStream) > sizeof(hkVector4f) ? sizeof(hkErrStream) : sizeof(hkVector4f)];
        hkTransformf localFrame;
        char message[512];
    } inertia;

    const hkgpConvexHullImpl* const data = m_data;
    if (!data->m_hasMassProperties) {
        hkErrStream* const stream = reinterpret_cast<hkErrStream*>(inertia.phase);
        new (stream) hkErrStream(inertia.message, sizeof(inertia.message));
        *stream << str_No_mass_properties_available << data->m_uid << str_hkgpConvexHull_buildMassProperties_need;
        if (hkError::messageError(0x79f9d887, inertia.message, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 366)) {
            __debugbreak();
        }
        stream->hkErrStream::~hkErrStream();
    }

    hkVector4f& principalInertia = *new (inertia.phase) hkVector4f;
    getLocalInertia(inertia.localFrame, principalInertia);
    const int axis = principalInertia.getIndexOfMinAbsComponent<3>();
    hkVector4f plane;
    const hkVector4f& column = inertia.localFrame.getColumn(axis);
    const __m128 normal = _mm_load_ps(reinterpret_cast<const float*>(&column.m_quad));
    _mm_store_si128(reinterpret_cast<__m128i*>(&plane.m_quad), _mm_castps_si128(normal));
    plane.setPlaneConstant(inertia.localFrame.getTranslation());
    return plane;
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToFirstIndex")
