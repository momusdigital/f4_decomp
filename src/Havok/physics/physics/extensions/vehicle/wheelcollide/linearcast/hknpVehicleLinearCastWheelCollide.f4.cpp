// Functions of Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"

// @f4 0x141f9bd60  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:148
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpVehicleLinearCastWheelCollide_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// The base of the ways a vehicle finds what its wheels touch.  src: modding community (Buffout 4 PDB); fields not
// needed here
class hknpVehicleWheelCollide : public hkReferencedObject {
public:
    unsigned char pad10[0x8];
};
// Finds wheel contacts by casting each wheel's shape.  src: PC_PDB_2019 0x141f9bd60 (class, field names and types)
class hknpVehicleLinearCastWheelCollide : public hknpVehicleWheelCollide {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpVehicleLinearCastWheelCollide();

    // The cast state of one wheel.  src: PC_PDB_2019 (class name); field name and offset src: reasoned
    struct __declspec(align(16)) WheelState {
        unsigned char pad00[0x20];
        const hknpShape* m_shape;    // +20
        unsigned char pad28[0x58];
    };

    hkArray<WheelState> m_wheelStates;    // +18
    float m_maxExtraPenetration;          // +28
    float m_startPointTolerance;          // +2C
    hknpBodyId m_chassisBody;             // +30
};

// Releases each wheel's shape.  src: PC_PDB_2019 0x141f9bd60
hknpVehicleLinearCastWheelCollide::~hknpVehicleLinearCastWheelCollide()
{
    const int numWheels = m_wheelStates.getSize();
    for (int i = 0; i < numWheels; i++) {
        m_wheelStates[i].m_shape->removeReference();
    }
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f9cc80  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.cpp:69
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_createCylinderShape {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
struct hkStridedVertices {
    const float *m_vertices;
    int m_numVertices, m_striding;
    hkStridedVertices(const hkArray<hkVector4f> &v) : m_vertices(reinterpret_cast<const float *>(v.begin())), m_numVertices(v.getSize()), m_striding(sizeof(hkVector4f)) {}
};
class hknpConvexShape {
public:
    struct BuildConfig {
        float m_simplificationTolerance;
        hkBool m_shrinkByRadius;
        float m_featurePreservationFactor;
        hkBool m_buildFaces, m_buildMassProperties;
        char m_massConfig[16];
        hkTransformf *m_extraTransform;
        unsigned m_sizeOfBaseClass, m_maxNumVertices;
        hkBool m_checkForDegenerateFaces, m_verbose;
        BuildConfig();
    };
    static hknpConvexShape *createFromVertices(const hkStridedVertices &, float, const BuildConfig &);
};
// src: PC_PDB_2019 0x141f9cc80
hknpConvexShape *createCylinderShape(float height, float radius, int numSegments, const hkVector4f &up) {
    hkArray<hkVector4f> vertices(numSegments * 2);
    hkVector4f top, bottom, axis, radial;
    top.setMul(hkSimdFloat32::fromFloat(height * 0.5f), up);
    bottom.setMul(hkSimdFloat32::fromFloat(height * -0.5f), up);
    axis.setSub(bottom, top);
    axis.normalize<3>();
    hkVector4UtilImpl<float>::calculatePerpendicularVector(axis, radial);
    radial.normalize<3>();
    radial.mul(hkSimdFloat32::fromFloat(radius));
    const hkSimdFloat32 step = hkSimdFloat32::getConstant<HK_QUADREAL_2>()
                              * hkSimdFloat32::getConstant<HK_QUADREAL_PI>()
                              * hkSimdFloat32::fromFloat(1.0f / numSegments);
    for (int i = 0; i < numSegments; ++i) {
        hkSimdFloat32 angle; angle.setFromFloat(double(i)); angle.mul(step);
        hkQuaternionf q;
        q.setAxisAngle_Approximate(axis, angle);
        hkVector4f offset;
        offset._setRotatedDir(q, radial);
        vertices[i].setAdd(top, offset);
        vertices[i + numSegments].setAdd(bottom, offset);
    }
    return hknpConvexShape::createFromVertices(vertices, 0.01f, hknpConvexShape::BuildConfig());
}
}   // namespace ns_createCylinderShape
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
