#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "types/FlexCollisionPlane.h"
#include "types/FlexCollisionCapsule.h"
#include "types/FlexCollisionSDF.h"
#include "types/hkRefCountedProperties.h"
#include "types/FlexCollisionSphere.h"
#include "types/FlexCollisionTriangleMesh.h"
#include "types/FlexCollisionGeometry.h"
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_utility[16 * 4]; }
#include "hkPlanarPrelude.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include "NiPoint4.h"

class hkcdVertex : public hkVector4f {
public:
    hkUint16 getId() const {
        hkUint16 id;
        memcpy(&id,&m_quad.m128_f32[3],sizeof(id));
        return id;
    }
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits,m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_padShape[8];
    struct Methods {
        void* beforeFaces[12];
        int (*getNumberOfFaces)(const hknpShape*);
        void* faceInfo;
        int (*getFaceVertices)(const hknpShape*,int,hkVector4f&,hkcdVertex*);
    };
    const Methods* methods() const { return *reinterpret_cast<const Methods* const*>(this); }
    unsigned int getNumberOfFaces() const { return methods()->getNumberOfFaces(this); }
    int getFaceVertices(int i,hkVector4f& plane,hkcdVertex* out) const {
        return methods()->getFaceVertices(this,i,plane,out);
    }
};
static_assert(sizeof(hknpShape)==48,"shape");
// src: PC_PDB_2019 0x141736ea0
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};

static_assert(sizeof(FlexCollisionGeometry)==16 && __alignof(FlexCollisionGeometry)==8,"collision geometry");
namespace NVFlex {
    namespace timer { class CPU; }
    template<class T> class Timer {
        const char* name;
        double enterTime;
        uint8_t myTimerOff;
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
template<class T> class BSTArray<T,BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (data) {
            Deallocate();
            size=0;
        }
    }
    T* begin() { return static_cast<T*>(data); }
    unsigned append() {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        return AddUninitialized(allocator,capacity,sizeof(T));
    }
    void push(const T& value) {
        const unsigned i=append();
        if (i!=unsigned(-1)) {
            T* dest=begin()+i;
            if (dest) *dest=value;
        }
    }
    void triangle(int a,int b,int c) {
        const unsigned i=append();
        T* dest=begin()+i;
        if (dest) {
            dest->a=a;
            dest->b=b;
            dest->c=c;
        }
    }
};
struct FlexTriangleMesh;
extern "C" void flexUpdateTriangleMesh(FlexTriangleMesh*,const float*,const int*,int,int,const float*,const float*,int);
namespace NVFlex {
struct Triangle { int a,b,c; };
class CollisionGeometryCache {
public:
    FlexTriangleMesh* FindTriangleMesh(const hknpShape*,unsigned);
    FlexTriangleMesh* CreateTriangleMesh(const hknpShape*,unsigned);
};
}
static_assert(sizeof(NVFlex::Triangle)==12 && sizeof(BSTArray<NiPoint3,BSTArrayHeapAllocator>)==24,"mesh");
static_assert(sizeof(NVFlex::CollisionObjectInfo)==28,"sizeof(NVFlex::CollisionObjectInfo)==28");
static_assert(sizeof(BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>)==24,"sizeof(BSTArray<NiPoint4,NVFlex::PinnedArrayAllocator>)==24");
static_assert(sizeof(FlexCollisionGeometry)==16,"sizeof(FlexCollisionGeometry)==16");

extern const char str_NVFlex_convertConvexShapeWithCollisionRa[];
extern float fHk2BSScaleSC_utility;
extern const __m128 hkVector4fComparison_maskToComparison_4_utility,hkVector4fComparison_maskToComparison_8_utility,hkVector4fComparison_maskToComparison_16_utility;
extern const hkVector4f xmm_0000000000000000000000003f800000,xmm_3f0000003f0000003f0000003f000000,g_vectorfConstants_29_m128_f32_0,g_vectorfConstants_30_m128_f32_0,g_vectorfConstants_31_m128_f32_0;

// Q14: Expose the SDK implementation of the out-of-line rotation conversion.
void hkQuaternionf::set(const hkRotationf& r) { _set(r); }
namespace NVFlex {
static __forceinline float toUnits(__m128 value,__m128 mask,float units) {
    __m128 part=_mm_and_ps(value, _mm_load_ps(mask.m128_f32));
    part=_mm_or_ps(_mm_shuffle_ps(part,part,0x4e),part);
    return _mm_cvtss_f32(_mm_or_ps(part, _mm_shuffle_ps(part,part,0xb1)))*units;
}
static __forceinline float component(__m128 value,__m128 mask,float units) {
    __m128 part=_mm_and_ps(mask,value);
    part=_mm_or_ps(_mm_shuffle_ps(part,part,0x4e),part);
    return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(part,part,0xb1),part))*units;
}
static __forceinline void storePosition(NiPoint4& p,float x,float y,float z) {
    p.v.x=x;
    p.v.y=y;
    p.v.z=z;
    p.v.w=1.0f;
}

void getMeshShape(const hknpShape& s,FlexTriangleMesh* mesh,const hkTransformf& trans,float scale,bool bodyIsInCache,
    CollisionObjectInfo& objectInfo,BSTArray<FlexCollisionGeometry,PinnedArrayAllocator>& geometries,
    BSTArray<NiPoint4,PinnedArrayAllocator>& aabbMins,BSTArray<NiPoint4,PinnedArrayAllocator>& aabbMaxs,
    BSTArray<NiPoint4,PinnedArrayAllocator>& positions,BSTArray<Quaternion,PinnedArrayAllocator>& rotations,
    BSTArray<NiPoint4,PinnedArrayAllocator>& prevPositions,BSTArray<Quaternion,PinnedArrayAllocator>& prevRotations,
    BSTArray<int,PinnedArrayAllocator>& offsets,BSTArray<int,PinnedArrayAllocator>& flags);

// src: PC_PDB_2019 0x140276080
void convertConvexShapeWithCollisionRadius(CollisionGeometryCache* cache,const hknpShape& s,const hkTransformf& trans,float scale,float flexRadius,bool bodyIsInCache,
    CollisionObjectInfo& objectInfo,BSTArray<FlexCollisionGeometry,PinnedArrayAllocator>& geometries,
    BSTArray<NiPoint4,PinnedArrayAllocator>& aabbMins,BSTArray<NiPoint4,PinnedArrayAllocator>& aabbMaxs,
    BSTArray<NiPoint4,PinnedArrayAllocator>& positions,BSTArray<Quaternion,PinnedArrayAllocator>& rotations,
    BSTArray<NiPoint4,PinnedArrayAllocator>& prevPositions,BSTArray<Quaternion,PinnedArrayAllocator>& prevRotations,
    BSTArray<int,PinnedArrayAllocator>& offsets,BSTArray<int,PinnedArrayAllocator>& flags)
{
    Timer<timer::CPU> t(str_NVFlex_convertConvexShapeWithCollisionRa);

    const float convexRadius=s.m_convexRadius;
    const int faces=s.getNumberOfFaces();
    FlexTriangleMesh* mesh=cache->FindTriangleMesh(&s,0);
    BSTArray<NiPoint3,BSTArrayHeapAllocator> vertices;
    BSTArray<Triangle,BSTArrayHeapAllocator> indices;
    NiPoint3 lower(FLT_MAX,FLT_MAX,FLT_MAX);
    NiPoint3 upper(-FLT_MAX,-FLT_MAX,-FLT_MAX);
    int face=0;
    if (faces>0) {
        // Q14: Keep the scaled radius outside the loop and refresh the conversion
        // factor after calls that can change the global value.
        const float radius=convexRadius*scale;
        float units=fHk2BSScaleSC_utility;
        do {
            const bool addEdges=radius>flexRadius;
            hkVector4f plane;
            hkcdVertex vBuffer[16];
            int count=0;

            if (!mesh || addEdges) {
                count=s.getFaceVertices(face,plane,vBuffer);
                units=fHk2BSScaleSC_utility;
            }
            if (!mesh) {
                plane.m_quad=_mm_mul_ps(plane.m_quad,_mm_set1_ps(convexRadius));
                for (int i=0;i<count;++i) {
                    hkVector4f v;
                    v.setAdd(vBuffer[i],plane);
                    NiPoint3 point;
                    point.x=toUnits(v.m_quad,hkVector4fComparison_maskToComparison_4_utility,units);
                    point.y=toUnits(v.m_quad,hkVector4fComparison_maskToComparison_8_utility,units);
                    point.z=toUnits(v.m_quad,hkVector4fComparison_maskToComparison_16_utility,units);
                    const float lower_x=lower.x<point.x?lower.x:point.x;
                    const float lower_y=lower.y<point.y?lower.y:point.y;
                    const float lower_z=lower.z<point.z?lower.z:point.z;
                    lower=NiPoint3(lower_x,lower_y,lower_z);
                    const float upper_x=upper.x>point.x?upper.x:point.x;
                    const float upper_y=upper.y>point.y?upper.y:point.y;
                    const float upper_z=upper.z>point.z?upper.z:point.z;
                    upper=NiPoint3(upper_x,upper_y,upper_z);
                    vertices.push(point);
                    units=fHk2BSScaleSC_utility;
                }
                // Alternate ends of the polygon while building the face triangles.
                int last=0,i=1,j=count-1;
                const int half=(count-1)/2;
                if (half>=i) {
                    do {
                            indices.triangle(last,i,j);
                            if (count&1) {
                                if (last) indices.triangle(i-1,i,j+1);
                            } else {
                                indices.triangle(i,i+1,j);
                            }
                    } while (last=j,++i,--j,i<=half);
                    units=fHk2BSScaleSC_utility;
                }
            }
            if (!addEdges) continue;
            int j=count-1;
            for (int i=0;i<count;j=i,++i) {
                hkQuaternionf q;
                // Emit each edge only once, in ascending vertex ID order.
                if (vBuffer[i].getId()>=vBuffer[j].getId()) continue;
                unsigned index=objectInfo.s0+objectInfo.ns;
                unsigned gindex=objectInfo.g0+objectInfo.ng;
                if (!bodyIsInCache) {
                    aabbMins.append();
                    aabbMaxs.append();
                    offsets.append();
                    positions.append();
                    rotations.appendZero();
                    prevPositions.append();
                    prevRotations.appendZero();
                    geometries.append();
                    flags.append();
                    ++objectInfo.ng;
                }
                ++objectInfo.ns;
                hkVector4f m_a,m_b;
                m_a.setTransformedPos(trans,vBuffer[i]);
                m_b.setTransformedPos(trans,vBuffer[j]);
                hkVector4f center,axis,tangent;
                center.setAdd(m_a,m_b);
                center.mul(xmm_3f0000003f0000003f0000003f000000);
                axis.setSub(m_a,center);
                float halfHeight=axis.length<3>().getReal();
                axis.normalize<3>();
                // Q14: Share the shuffled axis between the two cross products.
                __m128 axisYZX=_mm_shuffle_ps(axis.m_quad,axis.m_quad,0xc9);
                __m128 basis=xmm_0000000000000000000000003f800000.m_quad;
                __m128 basisYZX=_mm_shuffle_ps(basis,basis,0xc9);
                __m128 ba=_mm_mul_ps(axis.m_quad, basisYZX);
                __m128 ab=_mm_mul_ps(basis, axisYZX);
                __m128 diff=_mm_sub_ps(ab,ba);
                tangent.m_quad=_mm_shuffle_ps(diff,diff,0xc9);
                // One reciprocal square root refinement, with zero length masked out.
                __m128 tsq=tangent.lengthSquared<3>().m_real;
                __m128 inv=_mm_rsqrt_ps(tsq);
                __m128 corrected=_mm_mul_ps(
                    _mm_sub_ps(
                        _mm_castsi128_ps(_mm_load_si128(reinterpret_cast<const __m128i*>(hkMath::hkSse_floatThree))),
                        _mm_mul_ps(_mm_mul_ps(inv, tsq), inv)),
                    _mm_mul_ps(_mm_castsi128_ps(_mm_load_si128(reinterpret_cast<const __m128i*>(hkMath::hkSse_floatHalf))), inv));
                float len=_mm_cvtss_f32(_mm_andnot_ps(_mm_cmple_ps(tsq,_mm_setzero_ps()),_mm_mul_ps(corrected, tsq)));
                hkRotationf rotate;
                rotate.setCols(g_vectorfConstants_29_m128_f32_0,g_vectorfConstants_30_m128_f32_0,g_vectorfConstants_31_m128_f32_0);
                if (len>1.0e-6) {
                    tangent.m_quad=_mm_mul_ps(tangent.m_quad,_mm_set1_ps(1.0f/len));
                    hkVector4f third;
                    __m128 lhs=_mm_mul_ps(axis.m_quad, _mm_shuffle_ps(tangent.m_quad,tangent.m_quad,0xc9));
                    __m128 rhs=_mm_mul_ps(tangent.m_quad, axisYZX);
                    __m128 normal=_mm_sub_ps(lhs,rhs);
                    third.m_quad=_mm_shuffle_ps(normal,normal,0xc9);
                    hkMatrix3f R;
                    R.setCols(axis,tangent,third);
                    rotate.mul(R);
                }
                float x=toUnits(center.m_quad,hkVector4fComparison_maskToComparison_4_utility,fHk2BSScaleSC_utility);
                float y=toUnits(center.m_quad,hkVector4fComparison_maskToComparison_8_utility,fHk2BSScaleSC_utility);
                float z=toUnits(center.m_quad,hkVector4fComparison_maskToComparison_16_utility,fHk2BSScaleSC_utility);

                q.set(rotate);
                units=fHk2BSScaleSC_utility;
                if (bodyIsInCache) {
                    // Q14: Reuse the byte offset when reading and replacing a cached rotation.
                    const size_t byteIndex=sizeof(Quaternion)*index;
                    const NiPoint4::NiPoint4Struct& current=positions[index].v;
                    const float w0=current.w,z0=current.z,y0=current.y,x0=current.x;
                    NiPoint4::NiPoint4Struct& prior=prevPositions[index].v;
                    prior.x=x0; prior.y=y0; prior.z=z0; prior.w=w0;
                    Quaternion rotation={q.m_vec(0),q.m_vec(1),q.m_vec(2),q.m_vec(3)};
                    prevRotations[index]=*reinterpret_cast<Quaternion*>(static_cast<char*>(rotations.pBuffer)+byteIndex);
                    storePosition(positions[index],x,y,z);
                    *reinterpret_cast<Quaternion*>(static_cast<char*>(rotations.pBuffer)+byteIndex)=rotation;
                } else {
                    auto components = q.m_vec;
                    Quaternion rotation={components(0),q.m_vec(1),q.m_vec(2),q.m_vec(3)};
                    storePosition(positions[index],x,y,z);
                    storePosition(prevPositions[index],x,y,z);
                    rotations[index]=rotation;
                    prevRotations[index]=rotation;
                    FlexCollisionGeometry g;
                    g.mCapsule.mRadius=radius*units;
                    g.mCapsule.mHalfHeight=halfHeight*units;
                    offsets[index]=gindex;
                    geometries[gindex]=g;
                    flags[index]=1;
                }
                hkVector4f padding,lo,hi;
                padding.set(radius,radius,radius,0.0f);
                lo.setMin(m_a,m_b);
                hi.setMax(m_a,m_b);
                lo.sub(padding);
                hi.add(padding);
                const float& lox=component(lo.m_quad,hkVector4fComparison_maskToComparison_4_utility,units);
                const float& loy=component(lo.m_quad,hkVector4fComparison_maskToComparison_8_utility,units);
                const float& loz=component(lo.m_quad,hkVector4fComparison_maskToComparison_16_utility,units);
                const float& hix=component(hi.m_quad,hkVector4fComparison_maskToComparison_4_utility,units);
                const float& hiy=component(hi.m_quad,hkVector4fComparison_maskToComparison_8_utility,units);
                const float& hiz=component(hi.m_quad,hkVector4fComparison_maskToComparison_16_utility,units);
                NiPoint4& lo4=aabbMins[index];
                lo4.v.x=lox;
                lo4.v.y=loy;
                lo4.v.z=loz;
                lo4.v.w=0.0f;
                NiPoint4& hi4=aabbMaxs[index];
                hi4.v.x=hix;
                hi4.v.y=hiy;
                hi4.v.z=hiz;
                hi4.v.w=0.0f;
            }
        } while (++face<faces);
    }
    if (!mesh && indices.size) {
        mesh = cache->CreateTriangleMesh(&s,0);
        flexUpdateTriangleMesh(mesh,&vertices.begin()->x,&indices.begin()->a,vertices.size,indices.size,&lower.x,&upper.x,0);
    }
    if (mesh)
        getMeshShape(s,mesh,trans,scale,bodyIsInCache,objectInfo,geometries,aabbMins,aabbMaxs,positions,rotations,
            prevPositions,prevRotations,offsets,flags);
}
}
