#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkcdRay.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "BSReadWriteLock.h"
#include <float.h>
#include <new.h>
#include <xmmintrin.h>
#include "SEX.h"
#include "shared/SubgraphIdentifier.h"
#include "NiAVObject.h"
#include "types/BGSKeyword.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSFurnitureMarker.h"

namespace DirectX
{
typedef __m128 XMVECTOR;

struct __declspec(align(16)) XMVECTORI32
{
    union {
        int i[4];
        __m128 v;
    };
    operator __m128() const
    {
        return v;
    }
};

struct __declspec(align(16)) XMVECTORF32
{
    union {
        float f[4];
        __m128 v;
    };
    operator __m128() const
    {
        return v;
    }
};

struct __declspec(align(16)) XMMATRIX
{
    XMVECTOR r[4];
    XMMATRIX()
    {
    }
};

extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORI32 g_XMMaskW;
extern const XMVECTORF32 g_XMOne;
extern const XMVECTORF32 g_XMNegateX;
extern const XMVECTORF32 g_XMIdentityR2;
extern const XMVECTORF32 g_XMIdentityR3;

const float XM_PI = 3.141592654f;
const float XM_2PI = 6.283185307f;
const float XM_1DIV2PI = 0.159154943f;
const float XM_PIDIV2 = 1.570796327f;

// Q14: Keep the sine and cosine implementation visible to both heading calculations.
inline void XMScalarSinCos(float* pSin, float* pCos, float Value)
{
    float quotient = XM_1DIV2PI * Value;
    if (Value >= 0.0f)
        quotient = (float)((int)(quotient + 0.5f));
    else
        quotient = (float)((int)(quotient - 0.5f));
    float y = Value - XM_2PI * quotient;

    float sign;
    if (y > XM_PIDIV2)
    {
        y = XM_PI - y;
        sign = -1.0f;
    }
    else if (y < -XM_PIDIV2)
    {
        y = -XM_PI - y;
        sign = -1.0f;
    }
    else
    {
        sign = +1.0f;
    }

    float y2 = y * y;
    *pSin = (((((-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f) * y2 + 0.0083333310f) * y2 -
              0.16666667f) *
                 y2 +
             1.0f) *
            y;
    float p =
        ((((-2.6051615e-07f * y2 + 2.4760495e-05f) * y2 - 0.0013888378f) * y2 + 0.041666638f) * y2 - 0.5f) * y2 +
        1.0f;
    *pCos = sign * p;
}

inline XMMATRIX XMMatrixRotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);
    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = g_XMIdentityR2;
    M.r[3] = g_XMIdentityR3;
    return M;
}
}

#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "OBJ_REFR.h"

class TESRace;
class TESIdleForm;
class TESBoundObject;
class TESObjectCELL;
class TBO_InstanceData;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
struct Event;
}
namespace ActorValueEvents
{
struct ActorValueChangedEvent;
}


// The enumerator names and the functor member names below are ours.
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1
};
}

namespace BGSAnimationSubGraphDataSingleton
{
enum Role
{
    FurnitureRole = 2
};
}
// The fourth lane of each rotation column is zero.
class NiQuaternion
{
  public:
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    void ToRotation(NiMatrix3& kRot) const
    {
        float fTx = 2.0f * m_fX;
        float fTy = 2.0f * m_fY;
        float fTz = 2.0f * m_fZ;
        float fTwx = fTx * m_fW;
        float fTwy = fTy * m_fW;
        float fTwz = fTz * m_fW;
        float fTxx = fTx * m_fX;
        float fTxy = fTy * m_fX;
        float fTxz = fTz * m_fX;
        float fTyy = fTy * m_fY;
        float fTyz = fTz * m_fY;
        float fTzz = fTz * m_fZ;
        kRot.m_pEntry[0].v.x = 1.0f - (fTyy + fTzz);
        kRot.m_pEntry[0].v.y = fTxy + fTwz;
        kRot.m_pEntry[0].v.z = fTxz - fTwy;
        kRot.m_pEntry[1].v.x = fTxy - fTwz;
        kRot.m_pEntry[1].v.y = 1.0f - (fTxx + fTzz);
        kRot.m_pEntry[1].v.z = fTyz + fTwx;
        kRot.m_pEntry[2].v.x = fTxz + fTwy;
        kRot.m_pEntry[2].v.y = fTyz - fTwx;
        kRot.m_pEntry[2].v.z = 1.0f - (fTxx + fTyy);
        kRot.m_pEntry[0].v.w = 0.0f;
        kRot.m_pEntry[1].v.w = 0.0f;
        kRot.m_pEntry[2].v.w = 0.0f;
    }
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};
inline void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX m = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, m.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, m.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, m.r[2]);
}
// Q14: Stage four vectors and load the origin and basis before the products.
// Each column starts with its X product. Delay the Z multiply until the X and Y terms have been added.
inline NiTransform NiTransform::operator*(const NiTransform& xform) const
{
    struct ColumnParts
    {
        __m128 x, y, z;
    };
    struct
    {
        __m128 r0, r1, r2, t;
    } tmp;
    const __m128 o = _mm_load_ps(&m_Translate.x);
    const __m128 r1 = _mm_load_ps(m_Rotate.m_pEntry[1].m_pt);
    const __m128 r0 = _mm_load_ps(m_Rotate.m_pEntry[0].m_pt);
    const __m128 x0 = _mm_load_ps(xform.m_Rotate.m_pEntry[0].m_pt);
    const __m128 x1 = _mm_load_ps(xform.m_Rotate.m_pEntry[1].m_pt);
    const __m128 r2 = _mm_load_ps(m_Rotate.m_pEntry[2].m_pt);
    {
        ColumnParts parts;
        parts.x = _mm_mul_ps(_mm_shuffle_ps(x0, x0, 0), r0);
        parts.y = _mm_shuffle_ps(x0, x0, 0x55);
        parts.z = _mm_shuffle_ps(x0, x0, 0xaa);
        tmp.r0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(parts.y, r1), parts.x), _mm_mul_ps(parts.z, r2));
    }
    {
        ColumnParts parts;
        parts.x = _mm_mul_ps(_mm_shuffle_ps(x1, x1, 0), r0);
        parts.y = _mm_shuffle_ps(x1, x1, 0x55);
        parts.z = _mm_shuffle_ps(x1, x1, 0xaa);
        // Q14: Stage the third input in its output slot before finishing the second column.
        tmp.r2 = _mm_load_ps(xform.m_Rotate.m_pEntry[2].m_pt);
        tmp.r1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(parts.y, r1), parts.x), _mm_mul_ps(parts.z, r2));
    }
    {
        ColumnParts parts;
        parts.x = _mm_mul_ps(_mm_shuffle_ps(tmp.r2, tmp.r2, 0), r0);
        parts.y = _mm_shuffle_ps(tmp.r2, tmp.r2, 0x55);
        parts.z = _mm_shuffle_ps(tmp.r2, tmp.r2, 0xaa);
        tmp.r2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(parts.y, r1), parts.x), _mm_mul_ps(parts.z, r2));
    }
    NiTransform result;
    // Q14: The original initializes unit scale here before the packed translation replaces it.
    result.m_fScale = 1.0f;
    const __m128 t = _mm_load_ps(&xform.m_Translate.x);
    const __m128 w = _mm_and_ps(t, DirectX::g_XMMaskW.v);
    // Q14: Name the X product and accumulate Y plus X before Z.
    const __m128 dx = _mm_mul_ps(r0, _mm_shuffle_ps(t, t, 0));
    __m128 v = _mm_add_ps(_mm_add_ps(_mm_mul_ps(r1, _mm_shuffle_ps(t, t, 0x55)), dx),
                          _mm_mul_ps(r2, _mm_shuffle_ps(t, t, 0xaa)));
    v = _mm_or_ps(w, _mm_and_ps(v, DirectX::g_XMMask3.v));
    tmp.t = _mm_add_ps(_mm_mul_ps(v, _mm_shuffle_ps(o, o, 0xff)), _mm_and_ps(o, DirectX::g_XMMask3.v));
    // Q14: Store translation first, then the rotation columns in reverse order.
    _mm_store_ps(&result.m_Translate.x, tmp.t);
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, tmp.r2);
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, tmp.r1);
    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, tmp.r0);
    return result;
}

// Q14: AlignedPoint3A is our aligned local view. Rotate directly into its three components.
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A(const NiMatrix3& rot, const NiPoint3& pt)
    {
        x = rot.m_pEntry[0].v.x * pt.x + rot.m_pEntry[1].v.x * pt.y + rot.m_pEntry[2].v.x * pt.z;
        y = rot.m_pEntry[0].v.y * pt.x + rot.m_pEntry[1].v.y * pt.y + rot.m_pEntry[2].v.y * pt.z;
        z = rot.m_pEntry[0].v.z * pt.x + rot.m_pEntry[1].v.z * pt.y + rot.m_pEntry[2].v.z * pt.z;
    }
    AlignedPoint3A(const NiPoint3& pt) : NiPoint3A(pt)
    {
    }
    AlignedPoint3A(const NiPoint3A& pt) : NiPoint3A(static_cast<__m128>(pt))
    {
    }
    AlignedPoint3A(const __m128& v) : NiPoint3A(v)
    {
    }
    AlignedPoint3A(const AlignedPoint3A& pt) : NiPoint3A(static_cast<__m128>(pt))
    {
    }
};
// Q14: Our AddPoints takes both operands by value and uses the shared vector conversions.
static inline NiPoint3A AddPoints(AlignedPoint3A a, AlignedPoint3A b)
{
    return NiPoint3A(_mm_add_ps(a, b));
}
inline NiPoint3A NiTransform::operator*(const NiPoint3& kPoint) const
{
    AlignedPoint3A kTranslate(m_Translate);
    AlignedPoint3A kRotated(m_Rotate, kPoint);
    return AddPoints(kTranslate, AlignedPoint3A(_mm_mul_ps(_mm_load_ps(&kRotated.x), _mm_set_ps1(m_fScale))));
}

// Q14: Load the packed translation between the transpose shuffles and use direct vector intrinsics.
inline void NiTransform::Invert(NiTransform& arDest) const
{
    using namespace DirectX;
    __m128 r0 = _mm_load_ps(m_Rotate.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(m_Rotate.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(m_Rotate.m_pEntry[2].m_pt);
    __m128 r3 = g_XMIdentityR3;
    __m128 kT0 = _mm_shuffle_ps(r0, r1, 0x44);
    __m128 kT2 = _mm_shuffle_ps(r0, r1, 0xEE);
    __m128 kT1 = _mm_shuffle_ps(r2, r3, 0x44);
    __m128 kTS = _mm_load_ps(&m_Translate.x);
    __m128 kT3 = _mm_shuffle_ps(r2, r3, 0xEE);
    r0 = _mm_shuffle_ps(kT0, kT1, 0x88);
    r1 = _mm_shuffle_ps(kT0, kT1, 0xDD);
    r2 = _mm_shuffle_ps(kT2, kT3, 0x88);
    __m128 kInvScale = _mm_div_ps(g_XMOne.v, _mm_shuffle_ps(kTS, kTS, 0xff));
    __m128 kNeg = _mm_sub_ps(_mm_setzero_ps(), kTS);
    __m128 kT = _mm_add_ps(
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kNeg, kNeg, 0), r0), _mm_mul_ps(_mm_shuffle_ps(kNeg, kNeg, 0x55), r1)),
        _mm_mul_ps(_mm_shuffle_ps(kNeg, kNeg, 0xaa), r2));
    kT = _mm_mul_ps(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    kT = _mm_move_ss(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, r0);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, r1);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, r2);
    _mm_store_ps(&arDest.m_Translate.x, kT);
}

template <class TElement, class TAllocator> class BSTArray : public TAllocator, public BSTArrayBase
{
  public:
    ~BSTArray()
    {
        Clear(true);
    }
    void Clear(bool abFreeMemory)
    {
        TElement* pBuf = (TElement*)this->data;
        if (pBuf)
        {
            BSTArrayBase& rBase = *this;
            unsigned int uiSize = rBase.size;
            for (unsigned int i = 0; i < uiSize; ++i)
            {
                pBuf[i].~TElement();
            }
            if (abFreeMemory)
            {
                this->Deallocate();
            }
            rBase.size = 0;
        }
    }
    unsigned int Add();
    unsigned int Add(const TElement& arItem)
    {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<TAllocator> functor(this);
            index = this->AddUninitialized(functor, this->capacity, (unsigned int)sizeof(TElement));
        }
        if (index != 0xffffffffu)
        {
            TElement* element = (TElement*)this->data + index;
            if (element)
            {
                new (element) TElement(arItem);
            }
        }
        return index;
    }
    void SetAllocSize(unsigned int uiNewCapacity)
    {
        BSTArrayAllocatorFunctor<TAllocator> functor(this);
        BSTArrayBase::SetAllocSize(functor, this->capacity, uiNewCapacity, (unsigned int)sizeof(TElement));
    }
    void InitialReserve(unsigned int uiCount)
    {
        BSTArrayAllocatorFunctor<TAllocator> functor(this);
        BSTArrayBase::InitialReserve(functor, uiCount, (unsigned int)sizeof(TElement));
    }
    TElement& operator[](unsigned int uiIndex)
    {
        return ((TElement*)this->data)[uiIndex];
    }
};

template <class TElement> class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
  public:
    ~BSScrapArray()
    {
    }
};


class TESFurniture
{
  public:
    BGSKeyword* GetMarkerActorMustHaveKeyword(unsigned int aiIndex);
    // GetMarkers is our accessor for MarkersArray at 0x188 in the PDB layout.
    const BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>& GetMarkers() const
    {
        return *reinterpret_cast<const BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>*>(
            this + 0x188);
    }
};

struct EVENT_COLLECT_FILTER
{
    EVENT_COLLECT_FILTER();
    unsigned int AnimationFilter;
    bool bDefaultCheckConditions;
};

class IKeywordFormBase
{
  public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

// Partial layout. The slot names through 0x330 and the two dimension queries are our names.
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
  public:
    bool IsFurniture() const;
    float GetScale() const;
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    // The event source base starts here. Its shared header requires the data-only array template.
    BSSpinLock mLock;
    BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

extern TESForm* FurnitureAllowEnterThroughGeometryDO_SC_pForm;
extern BGSKeyword* FurnitureAllowExitThroughGeometryDO_SC_pForm;
extern BSFixedString FixedStrings_strSyncFootLeftEvent;
extern BSFixedString FixedStrings_strSyncFootRightEvent;

namespace AnimationSystemUtils
{
class ClipGeneratorData;
class BoundAnimationData;
struct UtilsClipData
{
    ~UtilsClipData();
    const ClipGeneratorData* pClipData;
    const BoundAnimationData* pAnimData;
    float fPlaybackSpeed;
    float fMotionWeight;
    float fCurrentTime;
};
bool GetAnimationEndpoint(float fScale, const BSScrapArray<UtilsClipData>& arClipData, NiPoint3& arEndPoint,
                          NiPoint3& arEndRotation, float& arEndTime, NiPoint3& arStartVelocity,
                          NiPoint3& arEndVelocity, NiPoint3& arStartRotationSpeed, NiPoint3& arEndRotationSpeed);
bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData>& arClipData, const BSFixedString& arEventName,
                              float& arTime, bool abFlag);
}


void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* pSubgraph);

namespace InteractionUtils
{
struct EntryPoint
{
    NiPoint3 Position;
    const TESIdleForm* pIdle;
    SubgraphIdentifier SubGraphID;
    float fRotation;
    float fLeftFootAnimTime;
    float fRightFootAnimTime;
};
struct InteractionData
{
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    SubgraphIdentifier Identifier;
    const BSFixedString DynamicAnimationFilename;
    const TESIdleForm& rIdleToPlay;
};
struct MarkerData
{
    unsigned int iMarkerId;
    BSScrapArray<EntryPoint> EntriesA;
};
bool CollectInteractionData(const TESRace& arRace, SEX eSex, bool abQueryFirst,
                            BGSAnimationSubGraphDataSingleton::Role eRole, unsigned int uiMode,
                            const TESObjectREFR* apInteractingRef, const TESObjectREFR& arInteractionRef,
                            const EVENT_COLLECT_FILTER* apFilter, BSScrapArray<InteractionData>& arMarkerData);
}
// SetRayEndpoints, MemoryContextScope, WorldReadLock, HasPipboyLightOverrideKeyword,
// AsActor, bhkWorldHolder and physicsPoint are our names for the inlined operations and views.
static inline void SetRayEndpoints(hkcdRay& ray, const hkVector4f& start, const hkVector4f& end)
{
    hkVector4f delta;
    delta.setSub(end, start);
    hkVector4f dir;
    dir.setXYZ_W(delta, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    dir.zeroIfTrue(dir.equalZero());

    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray.m_direction = dir;
    ray.m_invDirection = inv;
    ray.m_origin = start;
}

typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0)
    {
    }
};
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};
class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
  public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hknpShape(hkUint8 dispatchType, float radius)
        : m_flags(1), m_numShapeKeyBits(0), m_dispatchType(dispatchType), m_convexRadius(radius)
    {
        m_properties = 0;
        m_userData = 0;
    }
};
template <class T> struct hkRelArray
{
    hkUint16 m_size, m_offset;
    T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
    }
};
class hknpConvexShape : public hknpShape
{
  public:
    __declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
    hknpConvexShape(int numVertices, float radius) : hknpShape(1, radius)
    {
        m_vertices.m_offset = 16;
        m_vertices.m_size = static_cast<hkUint16>(numVertices);
    }
    hkVector4f* getVertices()
    {
        return m_vertices.begin();
    }
};
class hknpSphereShape : public hknpConvexShape
{
  public:
    hknpSphereShape(const hkVector4f& center, float radius) : hknpConvexShape(4, radius)
    {
        m_flags = 0x111;
        hkVector4f* v = getVertices();
        v[0] = center;
        v[1] = center;
        v[2] = center;
        v[3] = center;
        v[0].setInt24W(0);
        v[1].setInt24W(0);
        v[2].setInt24W(0);
        v[3].setInt24W(0);
    }
    // Q14: Inline construction in the caller's aligned shape buffer.
    static __forceinline hknpSphereShape* createInPlace(const hkVector4f& center, float radius, void* buffer)
    {
        hknpSphereShape* sphere = new (buffer) hknpSphereShape(center, radius);
        sphere->setMemorySizeAndFlags(0);
        return sphere;
    }
};
class hknpBody;
struct hknpShapeCastQuery : hknpCollisionQuery
{
    const hknpShape* m_shape;
    hkcdRay m_ray;
    float m_accuracy, m_startTolerance, m_hitTolerance;
    const hknpBody* m_body;
    hknpShapeCastQuery(const hknpShape* shape, const hkVector4f& start, const hkVector4f& end) : m_shape(shape)
    {
        m_body = 0;
        m_accuracy = 0.001f;
        m_startTolerance = 0;
        m_hitTolerance = 0;
        SetRayEndpoints(m_ray, start, end);
    }
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> Base;
    hknpBodyId()
    {
    }
    explicit hknpBodyId(unsigned v) : Base(v)
    {
    }
    static hknpBodyId invalid()
    {
        return hknpBodyId(0x7fffffff);
    }
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpBodyId getHitBodyId() const
    {
        return m_hitBodyInfo.m_bodyId;
    }
    hknpCollisionResult()
    {
        reset();
    }
    void reset()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = ~0u;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = ~0u;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }
};
class hknpCollisionQueryCollector : public hkBaseObject
{
  public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
    }
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
  public:
    void addHit(const hknpCollisionResult&);
    bool hasHit() const
    {
        return m_hits.getSize() != 0;
    }
    int getNumHits() const
    {
        return m_hits.getSize();
    }
    const hknpCollisionResult* getHits() const
    {
        return m_hits.begin();
    }
    void sortHits();

    // Q14: Our hit predicate keeps separate returns for the loop test.
    bool hasHitAt(int index) const
    {
        if (index < hknpAllHitsCollector::getNumHits())
            return true;
        return false;
    }
    hkInplaceArray<hknpCollisionResult, 10> m_hits;

    // Q14: Inline the collector reset at construction.
    __forceinline hknpAllHitsCollector()
    {
        reset();
    }
    ~hknpAllHitsCollector()
    {
        reset();
    }
    void reset()
    {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

class hknpCollisionFilter : public hkReferencedObject
{
  public:
    unsigned char m_type;
    explicit hknpCollisionFilter(unsigned char type) : m_type(type)
    {
    }
};
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
  public:
    ~hknpBSCustomCollisionFilter()
    {
    }
    hkUlong CollideAgainstLayers;
    unsigned CustomFilter;
    bool IgnoreNoCollisionFlag;
    hknpBSCustomCollisionFilter()
        : hknpCollisionFilter(4), CollideAgainstLayers(0x37c16777eULL), CustomFilter(0),
          IgnoreNoCollisionFlag(false)
    {
    }
};

class hknpWorld
{
  public:
    void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};
class hknpBSWorld : public hknpWorld
{
};
class hkTaskQueue;
class bhkIWorldStepListener;
class hkbnpPhysicsInterface;
// NiObject adds no fields to NiRefObject. Only the prefix through spWorldNP is needed.
class bhkWorld : public NiRefObject
{
  public:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
    hknpBSWorld* GetWorldNP() const
    {
        return spWorldNP;
    }
};

extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL* self);
extern void hknpBSWorld_markForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld*);
namespace bhkUtilFunctions
{
NiAVObject* GetAVObjectFromBodyID(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}
extern TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apAVObjectIn);
extern bool TESObjectREFR_IsSpline(const TESObjectREFR* self);
extern BGSKeyword* PowerArmor_GetFurnitureKeyword();
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope
{
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~MemoryContextScope()
    {
        etMemContextS = previous;
    }
};
struct WorldReadLock
{
    hknpBSWorld* world;
    int mode;
    WorldReadLock(bhkWorld* w) : mode(0)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            world = w->GetWorldNP();
            if (world)
                hknpBSWorld_markForRead(world);
        }
        else
        {
            world = 0;
            mode = 2;
        }
    }
    ~WorldReadLock()
    {
        if (world)
        {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

static inline bool HasPipboyLightOverrideKeyword(const IKeywordFormBase& keywords)
{
    return keywords.HasKeyword(PowerArmor_GetFurnitureKeyword(), 0);
}

static inline TESObjectREFR* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? ref : 0;
}

struct bhkWorldHolder
{
    bhkWorld* pWorld;
};
extern bhkWorldHolder* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern const float fBS2HkScaleSC_BGSInteractionUtils;
extern const float fFurnitureCurbHeightPerc_uValue_str;
extern unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;
static inline hkVector4f physicsPoint(const NiPoint3& p)
{
    hkVector4f v;
    v(3) = 0;
    v(0) = fBS2HkScaleSC_BGSInteractionUtils * p.x;
    v(1) = fBS2HkScaleSC_BGSInteractionUtils * p.y;
    v(2) = fBS2HkScaleSC_BGSInteractionUtils * p.z;
    return v;
}

// src: PC_PDB_2019 0x14019a200
// @f4-second-body 0x14019a200
bool InteractionUtils_SphereCast(const NiPoint3& arStartNiPtC, const NiPoint3& arEndNiPtC, bool abForEntryC,
                   const TESObjectREFR& arInteractionRefC, float afActorDiameter, float afActorHeight,
                   bool abCollideWithPlayer, TESObjectREFR** appHitRefrOut, bool abFullLengthCast)
{
    bool result = false;
    NiPoint3 start = arStartNiPtC;
    NiPoint3 end = arEndNiPtC;
    NiPoint3 dir = end - start;
    float length = dir.UnitizeGetLength();
    if (length > afActorDiameter)
    {
        if (!abFullLengthCast)
        {
            dir *= afActorDiameter;
            if (abForEntryC)
                end -= dir;
            else
                start += dir;
        }
        float offset = fFurnitureCurbHeightPerc_uValue_str * afActorHeight + afActorDiameter;
        start.z += offset;
        end.z += offset;
        __declspec(align(16)) char shapeBuffer[256];
        hknpSphereShape* sphere = hknpSphereShape::createInPlace(
            hkVector4f::getZero(), afActorDiameter * 0.5f * fBS2HkScaleSC_BGSInteractionUtils, shapeBuffer);
        hkVector4f startHk = physicsPoint(start);
        hkVector4f endHk = physicsPoint(end);
        hknpShapeCastQuery shapeCastQuery(sphere, startHk, endHk);
        bhkWorld* pWorld =
            arInteractionRefC.pParentCell ? TESObjectCELL_GetbhkWorld(arInteractionRefC.pParentCell) : BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pWorld;
        if (pWorld)
        {
            hknpBSWorld* pHkWorld = pWorld->GetWorldNP();
            if (pHkWorld)
            {
                hknpBSCustomCollisionFilter customFilter;
                customFilter.CollideAgainstLayers = 0xb5c02650eULL;
                customFilter.CustomFilter = 6 << 16;
                shapeCastQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
                shapeCastQuery.m_filter = &customFilter;
                hknpAllHitsCollector col;
                {
                    MemoryContextScope context(0x33);
                    WorldReadLock lock(pWorld);
                    hkRotationf rot;
                    rot.setIdentity();
                    pHkWorld->castShape(shapeCastQuery, rot, &col, 0);
                }
                if (col.hasHit())
                {
                    col.sortHits();
                    // Q14: Declare the hit index before the owning reference.
                    int i = 0;
                    NiPointer<TESObjectREFR> hitRef;
                    for (; col.hasHitAt(i); ++i)
                    {
                        NiAVObject* av =
                            bhkUtilFunctions::GetAVObjectFromBodyID(*pHkWorld, col.getHits()[i].getHitBodyId());
                        if (av)
                        {
                            hitRef = TESObjectREFR_FindReferenceFor3D(av);
                            if (hitRef != &arInteractionRefC)
                            {
                                TESObjectREFR* actor = hitRef ? AsActor(hitRef) : 0;
                                if (!actor || (abCollideWithPlayer && hitRef == TESObjectREFR_pPlayerRefr))
                                {
                                    result = true;
                                    if (!hitRef ||
                                        (!TESObjectREFR_IsSpline(hitRef) && !HasPipboyLightOverrideKeyword(*hitRef)))
                                    {
                                        if (appHitRefrOut)
                                            *appHitRefrOut = hitRef;
                                        break;
                                    }
                                }
                            }
                            result = false;
                        }
                    }
                }
            }
        }
    }
    return result;
}

// Q14: Our MakeRefZTransform copies the location by component after building the heading.
inline void MakeRefZTransform(const TESObjectREFR& arRef, NiTransform& arXForm)
{
    arXForm.m_Rotate.MakeZRotation(arRef.data.Angle.z);
    arXForm.m_Translate.x = arRef.data.Location.x;
    arXForm.m_Translate.y = arRef.data.Location.y;
    arXForm.m_Translate.z = arRef.data.Location.z;
    arXForm.m_fScale = 1.0f;
}

// Q14: Our SetCastEndpoints receives the aligned marker temporary by reference.
static inline void SetCastEndpoints(bool entering, const NiPoint3& animation, const AlignedPoint3A& marker,
                                    NiPoint3& start, NiPoint3& end)
{
    if (entering)
    {
        start = animation;
        end = marker;
    }
    else
    {
        start = marker;
        end = animation;
    }
}

namespace
{
struct CollectMarkerDataFunctor
{
    const TESObjectREFR& rInteractingRef;
    TESObjectREFR& rInteractionRef;
    const TESRace& rInteractingRace;
    SEX InteractingSex;
    BSScrapArray<InteractionUtils::MarkerData>& rMarkerDataA;
    bool bQueryFirst;
    bool bCollideWithPlayer;
    bool bEntering;
    BSContainer::ForEachResult operator()(unsigned int aiIndex, const BSFurnitureMarker& arMarkerC);
};
}

// src: PC_PDB_2019 0x14019cf10
BSContainer::ForEachResult CollectMarkerDataFunctor::operator()(unsigned int aiIndex,
                                                                const BSFurnitureMarker& arMarkerC)
{
    EVENT_COLLECT_FILTER filter;
    TESFurniture* pFurniture = (rInteractionRef.data.pObjectReference && rInteractionRef.IsFurniture())
                                   ? (TESFurniture*)rInteractionRef.data.pObjectReference
                                   : (TESFurniture*)0;
    bool bQueryMarker = true;
    if (pFurniture)
    {
        BGSKeyword* pKeyword = pFurniture->GetMarkerActorMustHaveKeyword(aiIndex);
        if (pKeyword && !rInteractingRef.HasKeyword(pKeyword, (const TBO_InstanceData*)0))
        {
            bQueryMarker = false;
        }
        else
        {
            int iFoundIndex = -1;
            for (unsigned int i = 0; i < pFurniture->GetMarkers().size && iFoundIndex == -1; ++i)
            {
                BGSKeyword* pMarkerKeyword = pFurniture->GetMarkerActorMustHaveKeyword(i);
                if (rInteractingRef.HasKeyword(pMarkerKeyword, (const TBO_InstanceData*)0))
                {
                    iFoundIndex = (int)i;
                }
            }
            bQueryMarker = iFoundIndex == -1 || iFoundIndex == (int)aiIndex;
        }
        filter.AnimationFilter = arMarkerC.AllowedAnimations;
    }

    NiTransform furnXForm;
    MakeRefZTransform(rInteractionRef, furnXForm);

    NiTransform markerXForm;
    markerXForm.m_Translate = arMarkerC.Position;
    markerXForm.m_Rotate.MakeZRotation(arMarkerC.Heading);
    markerXForm.m_fScale = 1.0f;

    BSScrapArray<InteractionUtils::InteractionData> markerData;
    markerData.InitialReserve(9);

    unsigned int uiMode = bEntering ? 138u : 139u;
    BGSKeyword* pCastKeyword;
    if (bEntering)
    {
        TESForm* pForm = FurnitureAllowEnterThroughGeometryDO_SC_pForm;
        pCastKeyword = (pForm && pForm->cFormType == 4) ? (BGSKeyword*)pForm : (BGSKeyword*)0;
    }
    else
    {
        pCastKeyword = FurnitureAllowExitThroughGeometryDO_SC_pForm;
    }

    if (bQueryMarker)
    {
        InteractionUtils::CollectInteractionData(rInteractingRace, InteractingSex, bQueryFirst,
                                                 BGSAnimationSubGraphDataSingleton::FurnitureRole, uiMode,
                                                 &rInteractingRef, rInteractionRef, &filter, markerData);
    }

    InteractionUtils::MarkerData* pMarkerData = (InteractionUtils::MarkerData*)0;

    for (unsigned int i = 0; i < markerData.size; ++i)
    {
        NiPoint3 endPoint = NiPoint3::ZERO;
        NiPoint3 endRotation = NiPoint3::ZERO;
        NiPoint3 startVelocity = NiPoint3::ZERO;
        NiPoint3 endVelocity = NiPoint3::ZERO;
        NiPoint3 startRotationSpeed = NiPoint3::ZERO;
        NiPoint3 endRotationSpeed = NiPoint3::ZERO;
        float fendTime = 0.0f;
        float fScale = rInteractingRef.GetScale();
        if (!AnimationSystemUtils::GetAnimationEndpoint(fScale, markerData[i].ClipData, endPoint, endRotation,
                                                        fendTime, startVelocity, endVelocity, startRotationSpeed,
                                                        endRotationSpeed))
        {
            continue;
        }

        NiTransform idleXForm;
        idleXForm.m_Translate = endPoint;
        NiQuaternion quat;
        quat.FromEulerAnglesXYZ(endRotation.x, endRotation.y, endRotation.z);
        quat.ToRotation(idleXForm.m_Rotate);
        idleXForm.m_fScale = 1.0f;
        if (bEntering)
        {
            NiTransform invIdleXForm;
            // Q14: The original initializes unit scale before the inverse writes the packed result.
            invIdleXForm.m_fScale = 1.0f;
            idleXForm.Invert(invIdleXForm);
            idleXForm = invIdleXForm;
        }

        NiTransform markerAnimXForm = furnXForm * markerXForm * idleXForm;
        float fangleX;
        float fangleY;
        float fangleZ;
        markerAnimXForm.m_Rotate.ToEulerAnglesZXY(fangleZ, fangleX, fangleY);

        InteractionUtils::EntryPoint entry;
        SubgraphIdentifier_ctor_BSSubGraphDataTypes(&entry.SubGraphID);
        entry.Position = markerAnimXForm.m_Translate;
        entry.fRotation = fangleZ;
        entry.pIdle = &markerData[i].rIdleToPlay;
        entry.SubGraphID = markerData[i].Identifier;
        entry.fRightFootAnimTime = FLT_MAX;
        entry.fLeftFootAnimTime = FLT_MAX;
        AnimationSystemUtils::GetEventTimeFromClipData(markerData[i].ClipData, FixedStrings_strSyncFootLeftEvent,
                                                       entry.fLeftFootAnimTime, false);
        AnimationSystemUtils::GetEventTimeFromClipData(markerData[i].ClipData, FixedStrings_strSyncFootRightEvent,
                                                       entry.fRightFootAnimTime, false);

        NiPoint3 castStart;
        NiPoint3 castEnd;
        SetCastEndpoints(bEntering, markerAnimXForm.m_Translate, AlignedPoint3A(furnXForm * arMarkerC.Position),
                         castStart, castEnd);

        if (!rInteractionRef.HasKeyword(pCastKeyword, (const TBO_InstanceData*)0))
        {
            if (InteractionUtils_SphereCast(
                    castStart, castEnd, bEntering, rInteractionRef, rInteractingRef.GetActorWidthOrRefDiameter(),
                    rInteractingRef.GetActorHeightOrRefBound(), bCollideWithPlayer, (TESObjectREFR**)0, false))
            {
                continue;
            }
        }
        if (!pMarkerData)
        {
            pMarkerData = &rMarkerDataA[rMarkerDataA.Add()];
            pMarkerData->EntriesA.SetAllocSize(markerData.size - i);
            pMarkerData->iMarkerId = aiIndex;
        }
        pMarkerData->EntriesA.Add(entry);
    }

    return BSContainer::kContinue;
}
