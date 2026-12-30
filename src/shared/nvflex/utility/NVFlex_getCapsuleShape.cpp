#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "types/hkRefCountedProperties.h"
#include "types/FlexCollisionPlane.h"
#include "types/FlexCollisionCapsule.h"
#include "types/FlexCollisionSphere.h"
#include "types/FlexCollisionTriangleMesh.h"
#include "types/FlexCollisionSDF.h"
#include "types/FlexCollisionGeometry.h"
// This unit's float mask table (the prelude's HK_MASKTOCMP_F hook), as in the matched NVFlex::printWorld 0x14027a120.
// Q14: declared 16-byte aligned, in the prelude's own extern "C" form, so its rows load with movaps as in the game.
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_utility[16 * 4]; }
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "NiPoint4.h"

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits,m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_padShape[8];
};
static_assert(sizeof(hknpShape)==48,"shape");
class hkcdVertex : public hkVector4f {};
template<class T> class hkRelArray { hkUint16 m_size,m_offset; };
class __declspec(align(16)) hknpConvexShape : public hknpShape {
    hkRelArray<hkcdVertex> m_vertices;
    hkUint8 m_padConvex[12];
};
class __declspec(align(16)) hknpConvexPolytopeShape : public hknpConvexShape {
    struct Face { hkUint16 m_firstIndex; hkUint8 m_numIndices,m_minHalfAngle; };
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
    hkUint8 m_padPoly[4];
};
static_assert(sizeof(hknpConvexShape)==64,"convex");
static_assert(sizeof(hknpConvexPolytopeShape)==80,"poly");
class hknpCapsuleShape : public hknpConvexPolytopeShape {
public:
    hkVector4f m_a,m_b;
};
// src: PC_PDB_2019 0x141736ea0
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};

static_assert(sizeof(FlexCollisionGeometry)==16 && __alignof(FlexCollisionGeometry)==8,"collision geometry");
namespace NVFlex {
    namespace timer { class CPU; }
    template<class T> class Timer {
        const char* name;
        double enterTime;
        bool myTimerOff;
    public:
        Timer(const char*);
        ~Timer();
    };
    // src: PC_PDB_2019 0x140279ac0
    struct CollisionObjectInfo {
        unsigned ng,ns,g0,s0,idx;
        hknpBodyId bodyId;
        bool keepInCache,isStatic;
    };
    struct Quaternion { float x,y,z,w; };
    class PinnedArrayAllocator {
    public:
        void* pBuffer;
        unsigned uiAllocSize;
    };
}
template<class T,class A> class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->pBuffer)[i]; }
    unsigned append() {
        BSTArrayAllocatorFunctor<A> allocator(this);
        return AddUninitialized(allocator,this->uiAllocSize,sizeof(T));
    }
    void appendZero() {
        unsigned i=append();
        if (i!=unsigned(-1)) {
            T* dest=static_cast<T*>(this->pBuffer)+i;
            if (dest) memset(dest,0,sizeof(T));
        }
    }
};
static_assert(sizeof(hknpCapsuleShape)==112,"capsule shape");
static_assert(sizeof(NVFlex::CollisionObjectInfo)==28,"sizeof(NVFlex::CollisionObjectInfo)==28");
static_assert(sizeof(BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>)==24,"sizeof(BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>)==24");
static_assert(sizeof(FlexCollisionGeometry)==16,"sizeof(FlexCollisionGeometry)==16");

extern float fHk2BSScaleSC_utility;
extern const float real_3f800000;
extern const double real_3eb0c6f7a0b5ed8d;
extern const hkVector4f xmm_0000000000000000000000003f800000,xmm_3f0000003f0000003f0000003f000000,g_vectorfConstants_29_m128_f32_0,g_vectorfConstants_30_m128_f32_0,g_vectorfConstants_31_m128_f32_0;

// Q14: the library's out-of-line hkQuaternionf::set, its SDK body, so the caller sees that it only writes this
void hkQuaternionf::set(const hkRotationf& r) { _set(r); }
namespace NVFlex {
// src: PC_PDB_2019 0x140276fe0
void getCapsuleShape(const hknpCapsuleShape& s,const hkTransformf& trans,float scale,bool bodyIsInCache,
    CollisionObjectInfo& objectInfo,BSTArray<FlexCollisionGeometry,PinnedArrayAllocator>& geometries,
    BSTArray<NiPoint4,PinnedArrayAllocator>& aabbMins,BSTArray<NiPoint4,PinnedArrayAllocator>& aabbMaxs,
    BSTArray<NiPoint4,PinnedArrayAllocator>& positions,BSTArray<Quaternion,PinnedArrayAllocator>& rotations,
    BSTArray<NiPoint4,PinnedArrayAllocator>& prevPositions,BSTArray<Quaternion,PinnedArrayAllocator>& prevRotations,
    BSTArray<int,PinnedArrayAllocator>& offsets,BSTArray<int,PinnedArrayAllocator>& flags)
{
    Timer<timer::CPU> t("NVFlex::getCapsuleShape");
    unsigned index=objectInfo.s0+objectInfo.ns;
    unsigned gindex=objectInfo.g0+objectInfo.ng;
    // Only new bodies need slots. Cached bodies reuse the recorded range.
    if (!bodyIsInCache) {
        aabbMins.append();
        aabbMaxs.append();
        offsets.append();
        positions.append();
        rotations.appendZero();
        prevPositions.append();
        prevRotations.appendZero();
        offsets[index]=gindex;
    }
    hkVector4f ea,eb;
    ea.setTransformedPos(trans,s.m_a);
    eb.setTransformedPos(trans,s.m_b);
    float radius=scale*s.m_convexRadius;
    float units=fHk2BSScaleSC_utility;
    hkVector4f padding,lo,hi;
    padding.set(radius,radius,radius,0.0f);
    lo.setMin(ea,eb);
    hi.setMax(ea,eb);
    lo.sub(padding);
    hi.add(padding);
    float lox=lo.getComponent(0).getReal()*fHk2BSScaleSC_utility;
    float loy=lo.getComponent(1).getReal()*fHk2BSScaleSC_utility;
    float loz=lo.getComponent(2).getReal()*fHk2BSScaleSC_utility;
    float hix=hi.getComponent(0).getReal()*fHk2BSScaleSC_utility;
    float hiy=hi.getComponent(1).getReal()*fHk2BSScaleSC_utility;
    float hiz=hi.getComponent(2).getReal()*fHk2BSScaleSC_utility;
    // Q14: Assign both bounds in w, x, z, y order to preserve the scalar stores.
    NiPoint4& lo4=aabbMins[index];
    lo4.v.w=0.0f; lo4.v.x=lox; lo4.v.z=loz; lo4.v.y=loy;
    NiPoint4& hi4=aabbMaxs[index];
    hi4.v.w=0.0f; hi4.v.x=hix; hi4.v.z=hiz; hi4.v.y=hiy;

    hkVector4f center,axis,tangent;
    center.setAdd(ea,eb);
    center.mul(xmm_3f0000003f0000003f0000003f000000);
    axis.setSub(ea,center);
    float halfHeight=axis.length<3>().getReal();
    axis.normalize<3>();
    // Use the identity orientation when the tangent is too short.
    hkVector4f basis=xmm_0000000000000000000000003f800000;
    tangent.setCross(basis,axis);
    float len=tangent.length<3>().getReal();
    hkRotationf rotate;
    rotate.setCols(g_vectorfConstants_29_m128_f32_0,g_vectorfConstants_30_m128_f32_0,g_vectorfConstants_31_m128_f32_0);
    if (len>real_3eb0c6f7a0b5ed8d) {
        float inverseLength=real_3f800000/len;
        tangent.mul(hkSimdFloat32(inverseLength));
        hkVector4f third;
        third.setCross(axis,tangent);
        hkMatrix3f R;
        R.setCols(axis,tangent,third);
        rotate.mul(R);
        units=fHk2BSScaleSC_utility;
    }
    float x=center.getComponent(0).getReal()*units;
    float y=center.getComponent(1).getReal()*units;
    float z=center.getComponent(2).getReal()*units;
    hkQuaternionf q;
    q.set(rotate);
    ++objectInfo.ns;
    if (bodyIsInCache) {
        prevPositions[index]=positions[index];
        prevRotations[index]=rotations[index];
        positions[index].Set(x,y,z,1.0f);
        Quaternion rotation;
        // Q14: Read w first to keep the cached quaternion copy separate.
        rotation.w=_mm_cvtss_f32(_mm_load_ss(&q.m_vec(3)));
        rotation.x=q.m_vec(0);
        rotation.y=q.m_vec(1);
        rotation.z=q.m_vec(2);
        rotations[index]=rotation;
    } else {
        geometries.append();
        flags.append();
        ++objectInfo.ng;
        FlexCollisionGeometry g;
        g.mCapsule.mRadius=radius*fHk2BSScaleSC_utility;
        g.mCapsule.mHalfHeight=halfHeight*fHk2BSScaleSC_utility;
        Quaternion rotation;
        // Q14: Keep the local copy in reverse component order for MSVC 2012.
        rotation.w=q.m_vec(3);
        rotation.z=q.m_vec(2);
        rotation.y=q.m_vec(1);
        rotation.x=q.m_vec(0);
        geometries[gindex]=g;
        flags[index]=1;
        positions[index].Set(x,y,z,1.0f);
        prevPositions[index].Set(x,y,z,1.0f);
        rotations[index]=rotation;
        Quaternion& prev=prevRotations[index];
        prev.x=rotation.x; prev.y=rotation.y; prev.z=rotation.z; prev.w=rotation.w;
    }
}
}
