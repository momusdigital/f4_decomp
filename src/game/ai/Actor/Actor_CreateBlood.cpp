// src: PC_PDB_2019 0x140da4a00 (function name, parameter and local names)
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// The part of DirectXMath this function uses.
namespace DirectX
{
struct __declspec(align(16)) XMVECTORF32 { union { float f[4]; __m128 v; }; operator __m128() const { return v; } };
struct __declspec(align(16)) XMVECTORI32 { union { int i[4]; __m128 v; }; operator __m128() const { return v; } };

struct __declspec(align(16)) XMMATRIX
{
    __m128 r[4];
    XMMATRIX() {}
};
typedef const XMMATRIX& CXMMATRIX;

extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORF32 g_XMNegateX;
extern const XMVECTORF32 g_XMIdentityR2;
extern const XMVECTORF32 g_XMIdentityR3;

typedef __m128 XMVECTOR;
typedef const XMVECTOR FXMVECTOR;
inline XMVECTOR XMVectorAdd(FXMVECTOR a, FXMVECTOR b) { return _mm_add_ps(a, b); }
inline XMVECTOR XMVectorSubtract(FXMVECTOR a, FXMVECTOR b) { return _mm_sub_ps(a, b); }
inline XMVECTOR XMVectorMultiply(FXMVECTOR a, FXMVECTOR b) { return _mm_mul_ps(a, b); }
inline XMVECTOR XMVectorDivide(FXMVECTOR a, FXMVECTOR b) { return _mm_div_ps(a, b); }
inline XMVECTOR XMVectorSqrt(FXMVECTOR v) { return _mm_sqrt_ps(v); }
inline XMVECTOR XMVectorNotEqual(FXMVECTOR a, FXMVECTOR b) { return _mm_cmpneq_ps(a, b); }
inline XMVECTOR XMVectorAndInt(FXMVECTOR a, FXMVECTOR b) { return _mm_and_ps(a, b); }
inline XMVECTOR XMVectorZero() { return _mm_setzero_ps(); }
inline float XMVectorGetX(FXMVECTOR v) { return _mm_cvtss_f32(v); }
inline XMVECTOR XMVector3Dot(FXMVECTOR a, FXMVECTOR b)
{
    XMVECTOR dot = XMVectorMultiply(a, b);
    XMVECTOR temp = _mm_shuffle_ps(dot, dot, _MM_SHUFFLE(2, 1, 2, 1));
    dot = _mm_add_ss(dot, temp);
    temp = _mm_shuffle_ps(temp, temp, _MM_SHUFFLE(1, 1, 1, 1));
    dot = _mm_add_ss(dot, temp);
    return _mm_shuffle_ps(dot, dot, _MM_SHUFFLE(0, 0, 0, 0));
}

inline __m128 XMVector3Length(__m128 v)
{
    __m128 lengthSq = _mm_mul_ps(v, v);
    __m128 temp = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(1, 2, 1, 2));
    lengthSq = _mm_add_ss(lengthSq, temp);
    temp = _mm_shuffle_ps(temp, temp, _MM_SHUFFLE(1, 1, 1, 1));
    lengthSq = _mm_add_ss(lengthSq, temp);
    lengthSq = _mm_shuffle_ps(lengthSq, lengthSq, _MM_SHUFFLE(0, 0, 0, 0));
    lengthSq = _mm_sqrt_ps(lengthSq);
    return lengthSq;
}

inline void XMScalarSinCos(float* sine, float* cosine, float value)
{
    float quotient = 0.159154943f * value;
    if (value >= 0.0f)
        quotient = static_cast<float>(static_cast<int>(quotient + 0.5f));
    else
        quotient = static_cast<float>(static_cast<int>(quotient - 0.5f));
    float y = value - 6.283185307f * quotient;
    float sign;
    if (y > 1.570796327f)
    {
        y = 3.141592654f - y;
        sign = -1.0f;
    }
    else if (y < -1.570796327f)
    {
        y = -3.141592654f - y;
        sign = -1.0f;
    }
    else
    {
        sign = +1.0f;
    }
    float y2 = y * y;
    *sine = (((((-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f) * y2 + 0.0083333310f) * y2 - 0.16666667f) * y2 + 1.0f) * y;
    float p = ((((-2.6051615e-07f * y2 + 2.4760495e-05f) * y2 - 0.0013888378f) * y2 + 0.041666638f) * y2 - 0.5f) * y2 + 1.0f;
    *cosine = sign * p;
}

inline XMMATRIX XMMatrixRotationZ(float angle)
{
    float sine;
    float cosine;
    XMScalarSinCos(&sine, &cosine, angle);
    __m128 sineVector = _mm_set_ss(sine);
    __m128 cosineVector = _mm_set_ss(cosine);
    cosineVector = _mm_unpacklo_ps(cosineVector, sineVector);
    XMMATRIX matrix;
    matrix.r[0] = cosineVector;
    cosineVector = _mm_shuffle_ps(cosineVector, cosineVector, _MM_SHUFFLE(3, 2, 0, 1));
    cosineVector = _mm_mul_ps(cosineVector, g_XMNegateX);
    matrix.r[1] = cosineVector;
    matrix.r[2] = g_XMIdentityR2;
    matrix.r[3] = g_XMIdentityR3;
    return matrix;
}
}

extern const __m128 DirectX_g_XMInfinity;
extern unsigned int S42_Actor;
extern unsigned __int64 customDecalCollision_Actor;
extern unsigned __int64 customDecalCollision_Actor_Actor_CreateBlood;

#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "OBJ_REFR.h"

// Q14: the game moves these point values with aligned 16-byte moves; the kit NiPoint3A declares no alignment, so locals
// and our own stand-in records use this aligned subclass (kit header unchanged), with the engine's SIMD point members.
class __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
public:
    AlignedPoint3A() {}
    AlignedPoint3A(const AlignedPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); }
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
    const AlignedPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    const AlignedPoint3A& operator=(const AlignedPoint3A& pt) { _mm_store_ps(&x, pt); return *this; }
    const AlignedPoint3A& operator=(const __m128& kV) { _mm_store_ps(&x, kV); return *this; }
    operator __m128() const { return _mm_load_ps(&x); }
    AlignedPoint3A operator-() const { return AlignedPoint3A(DirectX::XMVectorSubtract(DirectX::XMVectorZero(), *this)); }
    AlignedPoint3A operator-(const AlignedPoint3A& pt) const { return AlignedPoint3A(_mm_sub_ps(*this, pt)); }
    AlignedPoint3A operator+(const AlignedPoint3A& pt) const { return AlignedPoint3A(DirectX::XMVectorAdd(*this, pt)); }
    AlignedPoint3A operator*(float fScalar) const { return AlignedPoint3A(DirectX::XMVectorMultiply(_mm_set_ps1(fScalar), *this)); }
    AlignedPoint3A& operator+=(const AlignedPoint3A& pt) { _mm_store_ps(&x, DirectX::XMVectorAdd(*this, pt)); return *this; }

    float Length() const
    {
        __m128 vLength = DirectX::XMVector3Length(*this);
        return DirectX::XMVectorGetX(DirectX::XMVectorAndInt(DirectX::XMVectorNotEqual(vLength, DirectX_g_XMInfinity), vLength));
    }

    // Scales the point to unit length and returns the old length; a zero or infinite length leaves the zero vector.
    float Unitize()
    {
        __m128 vValue = *this;
        __m128 vLength = DirectX::XMVectorSqrt(DirectX::XMVector3Dot(vValue, vValue));
        __m128 vResult = DirectX::XMVectorDivide(*this, vLength);
        *this = _mm_setzero_ps();
        vResult = DirectX::XMVectorAndInt(vResult, DirectX::XMVectorNotEqual(*this, vLength));
        vResult = DirectX::XMVectorAndInt(vResult, DirectX::XMVectorNotEqual(vLength, DirectX_g_XMInfinity));
        *this = vResult;
        return DirectX::XMVectorGetX(vLength);
    }

    AlignedPoint3A GetUnitized() const
    {
        __m128 vLengthSq = DirectX::XMVectorMultiply(*this, *this);
        __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
        vLengthSq = _mm_add_ss(vLengthSq, vTemp);
        vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 vLength = _mm_sqrt_ps(vLengthSq);
        __m128 vResult = DirectX::XMVectorDivide(*this, vLength);
        __m128 vZeroMask = DirectX::XMVectorNotEqual(vLength, _mm_setzero_ps());
        __m128 vInfMask = DirectX::XMVectorNotEqual(vLength, DirectX_g_XMInfinity);
        vResult = DirectX::XMVectorAndInt(DirectX::XMVectorAndInt(vResult, vZeroMask), vInfMask);
        return AlignedPoint3A(vResult);
    }

};

// Q14: the engine's inline matrix members as the game expands them in this function (the kit NiMatrix3 declares only
// the out-of-line copies): rows set from a DirectXMath matrix, the Z rotation, and the product of two matrices.
inline void SetFromXMMatrix(NiMatrix3& arMatrix, DirectX::CXMMATRIX m)
{
    _mm_store_ps(arMatrix.m_pEntry[0].m_pt, m.r[0]);
    _mm_store_ps(arMatrix.m_pEntry[1].m_pt, m.r[1]);
    _mm_store_ps(arMatrix.m_pEntry[2].m_pt, m.r[2]);
}

inline void MakeZRotation(NiMatrix3& arMatrix, float afAngle)
{
    SetFromXMMatrix(arMatrix, DirectX::XMMatrixRotationZ(-afAngle));
}

inline NiMatrix3 MultiplyMatrices(const NiMatrix3& arLeft, const NiMatrix3& mat)
{
    NiMatrix3 res;
    __m128 r0 = _mm_load_ps(arLeft.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(arLeft.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(arLeft.m_pEntry[2].m_pt);
    *reinterpret_cast<__m128*>(&res.m_pEntry[0]) = DirectX::XMVectorMultiply(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[0].m_pt), _mm_load_ps(mat.m_pEntry[0].m_pt), 0x00), r0);
    *reinterpret_cast<__m128*>(&res.m_pEntry[0]) = DirectX::XMVectorAdd(DirectX::XMVectorAdd(_mm_load_ps(res.m_pEntry[0].m_pt), DirectX::XMVectorMultiply(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[0].m_pt), _mm_load_ps(mat.m_pEntry[0].m_pt), 0x55), r1)), DirectX::XMVectorMultiply(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[0].m_pt), _mm_load_ps(mat.m_pEntry[0].m_pt), 0xaa), r2));
    __m128 vX1 = DirectX::XMVectorMultiply(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[1].m_pt), _mm_load_ps(mat.m_pEntry[1].m_pt), 0x00), r0);
    __m128 vY1 = DirectX::XMVectorMultiply(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[1].m_pt), _mm_load_ps(mat.m_pEntry[1].m_pt), 0x55), r1);
    __m128 vZ1 = DirectX::XMVectorMultiply(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[1].m_pt), _mm_load_ps(mat.m_pEntry[1].m_pt), 0xaa), r2);
    *reinterpret_cast<__m128*>(&res.m_pEntry[1]) = DirectX::XMVectorAdd(DirectX::XMVectorAdd(vY1, vX1), vZ1);
    __m128 vX2 = DirectX::XMVectorMultiply(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[2].m_pt), _mm_load_ps(mat.m_pEntry[2].m_pt), 0x00), r0);
    __m128 vY2 = DirectX::XMVectorMultiply(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[2].m_pt), _mm_load_ps(mat.m_pEntry[2].m_pt), 0x55), r1);
    __m128 vZ2 = DirectX::XMVectorMultiply(_mm_shuffle_ps(_mm_load_ps(mat.m_pEntry[2].m_pt), _mm_load_ps(mat.m_pEntry[2].m_pt), 0xaa), r2);
    *reinterpret_cast<__m128*>(&res.m_pEntry[2]) = DirectX::XMVectorAdd(DirectX::XMVectorAdd(vY2, vX2), vZ2);
    return res;
}

class TESBoundObject;
#include "NiRefObject.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "Setting.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>

// Q14: private handle type with a user copy constructor: the game copies the handle to memory before the look-up.
template <class THandleObject, class THandleType>
class BSPointerHandle : public THandleType
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) { this->iBits = aRhs.iBits; }
};

class Actor;
class TESObjectCELL;
class TESRace;
class BGSTextureSet;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSBodyPart;
class BGSBodyPartData;
class HandleManager;
class bhkWorld;
class Projectile;

namespace BGSBodyPartDefs { enum LIMB_ENUM { LIMB_NONE = -1 }; }

// The thread's memory context, set for the duration of a scope.
// Q14: accessors of the thread's memory context, kept for the compiled form.
inline uint32_t GetMemContext() { return etMemContextS; }
inline void SetMemContext(uint32_t auiContext) { etMemContextS = auiContext; }

class AutoMemContext
{
public:
    AutoMemContext(uint32_t auiContext) : uiPrevious(GetMemContext()) { SetMemContext(auiContext); }
    ~AutoMemContext() { SetMemContext(uiPrevious); }

    uint32_t uiPrevious;
};

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template<> struct BSTSmartPointerIntrusiveRefCount<TBO_InstanceData>
{
    static void Release(TBO_InstanceData* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};

// Intrusive ref-counted smart pointer base for instance data.
template<class T> class BSTSmartPointerStandIn
{
public:
    BSTSmartPointerStandIn() : pPtr(0) {}
    ~BSTSmartPointerStandIn() { BSTSmartPointerIntrusiveRefCount<T>::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;   // 0x0
};

template<> class BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> : public BSTSmartPointerStandIn<TBO_InstanceData>
{
};

// src: PC_PDB_2019 (BGSObjectInstance: the form and its instance data; the out-of-line constructors)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;   // 0x0
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;   // 0x8
};

template<class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
    BGSObjectInstanceT(const BGSObjectInstance& arInstance) : BGSObjectInstance(arInstance) {}
    T* operator->() const { return pObject; }
};

// src: PC_PDB_2019 (TESObjectWEAP::InstanceData: the impact data set and the weapon type at their offsets)
class TESObjectWEAP : public TESForm
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050;
        BGSImpactDataSet* pImpactDataSet;   // 0x58
        uint64_t unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128;
        uint32_t unk130;
        uint8_t unk134, unk135, unk136;
        signed char cType;   // 0x137
    };

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190;
    InstanceData weaponData;   // 0x198
};

// src: PC_PDB_2019 (TESBoundObject: the flag byte at its offset)
class TESBoundObject : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
    uint8_t unk070, unk071;
    uint8_t cBoundFlags;   // 0x72
};

// src: PC_PDB_2019 (TESRace: the race flags at their offset)
class TESRace : public TESForm
{
public:
    BGSImpactDataSet* GetDismemberImpactDataSet(BGSBodyPart* apBodyPart);

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198;
    unsigned int uiRaceFlags;   // 0x1a0
};

// Test a single bit of a flag word by index.
inline bool TestBit(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

class NiNode;

// src: PC_PDB_2019 (NiAVObject: the virtual slots up to the node test; the world translation at its offset)
class NiAVObject : public NiRefObject
{
public:
    virtual void UnnamedSlot2();
    virtual void UnnamedSlot3();
    virtual void UnnamedSlot4();
    virtual void UnnamedSlot5();
    virtual void UnnamedSlot6();
    virtual void UnnamedSlot7();
    virtual void UnnamedSlot8();
    virtual void UnnamedSlot9();
    virtual NiNode* IsNode();   // slot 10 (+0x50)

    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098;
    NiPoint3 kWorldTranslate;   // 0xa0
};

// src: PC_PDB_2019 (NiNode: the member this function tests, at its offset)
class NiNode : public NiAVObject
{
public:
    uint64_t unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    void* pUnk140;   // 0x140
};

class NiCamera : public NiAVObject
{
};

// src: PDB 1.10.155 (TESObjectREFR: bases, the virtual slots this function calls, members at their offsets)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnnamedSlot74();
    virtual void UnnamedSlot75();
    virtual void UnnamedSlot76();
    virtual void UnnamedSlot77();
    virtual void UnnamedSlot78();
    virtual void UnnamedSlot79();
    virtual void UnnamedSlot80();
    virtual void UnnamedSlot81();
    virtual void UnnamedSlot82();
    virtual void UnnamedSlot83();
    virtual void UnnamedSlot84();
    virtual void UnnamedSlot85();
    virtual void UnnamedSlot86();
    virtual void UnnamedSlot87();
    virtual void UnnamedSlot88();
    virtual void UnnamedSlot89();
    virtual void UnnamedSlot90();
    virtual void UnnamedSlot91();
    virtual void UnnamedSlot92();
    virtual void UnnamedSlot93();
    virtual void UnnamedSlot94();
    virtual void UnnamedSlot95();
    virtual void UnnamedSlot96();
    virtual void UnnamedSlot97();
    virtual void UnnamedSlot98();
    virtual void UnnamedSlot99();
    virtual void UnnamedSlot100();
    virtual void UnnamedSlot101();
    virtual void UnnamedSlot102();
    virtual void UnnamedSlot103();
    virtual void UnnamedSlot104();
    virtual void UnnamedSlot105();
    virtual void UnnamedSlot106();
    virtual void UnnamedSlot107();
    virtual void UnnamedSlot108();
    virtual void UnnamedSlot109();
    virtual void UnnamedSlot110();
    virtual void UnnamedSlot111();
    virtual void UnnamedSlot112();
    virtual void UnnamedSlot113();
    virtual void UnnamedSlot114();
    virtual void UnnamedSlot115();
    virtual void UnnamedSlot116();
    virtual void UnnamedSlot117();
    virtual void UnnamedSlot118();
    virtual void UnnamedSlot119();
    virtual void UnnamedSlot120();
    virtual void UnnamedSlot121();
    virtual void UnnamedSlot122();
    virtual void UnnamedSlot123();
    virtual void UnnamedSlot124();
    virtual void UnnamedSlot125();
    virtual bool UnnamedSlot126() const;   // slot 126 (+0x3f0)
    virtual void UnnamedSlot127();
    virtual void UnnamedSlot128();
    virtual void UnnamedSlot129();
    virtual void UnnamedSlot130();
    virtual void UnnamedSlot131();
    virtual void UnnamedSlot132();
    virtual void UnnamedSlot133();
    virtual void UnnamedSlot134();
    virtual void UnnamedSlot135();
    virtual void UnnamedSlot136();
    virtual void UnnamedSlot137();
    virtual void UnnamedSlot138();
    virtual void UnnamedSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    virtual void UnnamedSlot141();
    virtual bool UnnamedSlot142() const;   // slot 142 (+0x470)
    virtual void UnnamedSlot143();
    virtual void UnnamedSlot144();
    virtual TESRace* GetVisualsRace() const;   // slot 145 (+0x488)
    virtual void UnnamedSlot146();
    virtual void UnnamedSlot147();
    virtual void UnnamedSlot148();
    virtual void UnnamedSlot149();
    virtual void UnnamedSlot150();
    virtual void UnnamedSlot151();
    virtual void UnnamedSlot152();
    virtual void UnnamedSlot153();
    virtual void UnnamedSlot154();
    virtual void UnnamedSlot155();
    virtual void UnnamedSlot156();
    virtual void UnnamedSlot157();
    virtual void UnnamedSlot158();
    virtual void UnnamedSlot159();
    virtual void UnnamedSlot160();
    virtual void UnnamedSlot161();
    virtual void UnnamedSlot162();
    virtual void UnnamedSlot163();
    virtual void UnnamedSlot164();
    virtual void UnnamedSlot165();
    virtual void UnnamedSlot166();
    virtual void UnnamedSlot167();
    virtual void UnnamedSlot168();
    virtual void UnnamedSlot169();
    virtual void UnnamedSlot170();
    virtual void UnnamedSlot171();
    virtual void UnnamedSlot172();
    virtual void UnnamedSlot173();
    virtual void UnnamedSlot174();
    virtual void UnnamedSlot175();
    virtual void UnnamedSlot176();
    virtual void UnnamedSlot177();
    virtual void UnnamedSlot178();
    virtual void UnnamedSlot179();
    virtual void UnnamedSlot180();
    virtual void UnnamedSlot181();
    virtual Projectile* GetProjectile();   // slot 182 (+0x5b0)

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);

    // The player reference.
    static TESObjectREFR* GetPlayerRefr() { return pPlayerRefr; }

    uint64_t unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0;
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    uint64_t unk0f0, unk0f8, unk100, unk108;

private:
    static TESObjectREFR* pPlayerRefr;
};

class NiPointerTESObjectREFRDummy;

// src: PC_PDB_2019 (HitData: members at their offsets)
struct DamageImpactData
{
    AlignedPoint3A kLocation;          // 0x00
    AlignedPoint3A kNormal;            // 0x10
    AlignedPoint3A kVelocity;          // 0x20
    NiPointer<NiAVObject> spColObj;   // 0x30
    uint64_t unk038;
};

template<class T>
static inline NiPointer<T> GetHandleSmartPtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle)
{
    NiPointer<T> spOut;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, spOut);
    return spOut;
}

class BGSAttackData;
class SpellItem;
class VATSCommand;
class TESAmmo;
class HitData
{
public:
    DamageImpactData ImpactData;  // 0x00
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;          // 0x40
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;     // 0x44
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;  // 0x48
    uint32_t unk04c;
    BGSAttackData* spAttackData;           // 0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;   // 0x58
    SpellItem* pCriticalEffect;        // 0x68
    SpellItem* pHitEffect;             // 0x70
    VATSCommand* spVATSCommand;          // 0x78
    const TESAmmo* pAmmo;            // 0x80
    void* pDamageTypesA;          // 0x88
    float fHealthDamage;          // 0x90
    float fTotalDamage;           // 0x94
    float fPhysicalDamage;        // 0x98
    float fTargetedLimbDamage;    // 0x9c
    float fPercentBlocked;        // 0xa0
    float fResistedPhysicalDamage;  // 0xa4
    float fResistedTypedDamage;   // 0xa8
    int eStagger;                 // 0xac
    float fSneakAttackBonus;      // 0xb0
    float fBonusHealthDamageMult; // 0xb4
    float fPushBack;              // 0xb8
    float fReflectedDamage;       // 0xbc
    float fCriticalDamageMult;    // 0xc0
    unsigned int uiFlags;         // 0xc4
    unsigned int uiEquipIndex;    // 0xc8
    unsigned int uiMaterial;      // 0xcc
    int eDamageLimb;              // 0xd0
    uint32_t unk0d4;
    uint64_t unk0d8;
};

// src: PC_PDB_2019 (Actor: the members this function reads; the members it calls)
class Actor : public TESObjectREFR
{
public:
    void CreateBlood(float, const HitData& arHitData);
    unsigned int CalcRestrictions(float afValue);
    BGSMaterialType* GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    BGSBodyPartData* GetBodyPartData() const;
    BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiNode* apNode);

    uint64_t unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370;
    int eCriticalStage;   // 0x378
    uint32_t hDialogueItemTarget_iBits;
    uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410;
    TESRace* pRace;   // 0x418
};

namespace PowerArmor
{
    bool IsLimbCoveredByPowerArmor(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& arLimb);
}

class CombatFormulas
{
public:
    static int GetScreenSplatterCount(float afDamage);
};

enum ScreenSplatterType { SCREEN_SPLATTER_BLOOD = 0 };
class ScreenSplatter
{
public:
    static void Activate(unsigned int auiCount, float afDelay, ScreenSplatterType aeType);
};

NiCamera* Main_WorldRootCamera();   // the main camera
bool PointInFrustum(NiPoint3 kPoint, NiCamera* apCamera, float afRadius);

// src: PC_PDB_2019 (BGSBodyPartData)
class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

namespace BSRandom
{
    float Float(float fMin, float fMax);
    float Float0To1();
    float FloatTwoPi();
}

// src: PC_PDB_2019 (BGSMaterialType)
class BGSMaterialType : public TESForm
{
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int auiID);
};

// src: PC_PDB_2019 (BGSBlockBashData: the impact data set at its offset)
class BGSBlockBashData
{
public:
    static const BGSBlockBashData* GetBlockBashDataForForm(TESForm* apForm, const TBO_InstanceData* apInstanceData);

    uint64_t unk000;
    BGSImpactDataSet* pImpactDataSet;   // 0x8
};

// src: PC_PDB_2019 (DecalData: the sizes, the parallax values, the flags and the colour)
struct DecalData
{
    float fDecalMinWidth;                 // 0x00
    float fDecalMaxWidth;                 // 0x04
    float fDecalMinHeight;                // 0x08
    float fDecalMaxHeight;                // 0x0c
    float fDepth;                         // 0x10
    float fShininess;                     // 0x14
    float fParallaxScale;                 // 0x18
    unsigned char cParallaxPasses;        // 0x1c
    unsigned char cFlags;                 // 0x1d
    unsigned char unknown01E;
    unsigned char unknown01F;
    unsigned char ucColorR;               // 0x20
    unsigned char ucColorG;               // 0x21
    unsigned char ucColorB;               // 0x22
};

// src: PC_PDB_2019 (TESModel: the model name accessor)
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel();   // slot 7 (+0x38)

    uint64_t unk008, unk010, unk018, unk020, unk028;
};

// src: PC_PDB_2019 (BGSImpactData: its model base, the orientation, the texture sets and DData at their offsets)
class BGSImpactData : public TESForm, public TESModel
{
public:
    enum ORIENTATION { ORIENT_SURFACE_NORMAL = 0 };

    static void CalculateOrientationVector(ORIENTATION aeOrientation, const NiPoint3A& arVelocity, const NiPoint3A& arNormal, bool abFlag, NiPoint3A& arResult);

    float fEffectDuration;                // 0x50
    ORIENTATION eOrient;                  // 0x54
    float fAngleThreshold;                // 0x58
    float fPlacementRadius;               // 0x5c
    uint64_t unknown060;
    BGSTextureSet* pDecalTextureSet;      // 0x68
    BGSTextureSet* pDecalTextureSet2;     // 0x70
    uint64_t unknown078, unknown080, unknown088, unknown090;
    DecalData DData;                      // 0x98
};

class BGSImpactDataSet
{
public:
    BGSImpactData* GetImpactData(const BGSMaterialType* apMaterial);
};

extern BGSImpactDataSet* BGSImpactDataSet_pDefaultImpactDataSet;   // the default blood impact data set

// src: PC_PDB_2019 (Projectile::ImpactData: the point, the collision object and the flag at their offsets)
class bhkNPCollisionObject;
class Projectile
{
public:
    struct ImpactData
    {
        uint64_t unk000;
        uint32_t unk008;
        NiPoint3 kNormal;                         // 0x0c
        uint64_t unk018, unk020;
        bhkNPCollisionObject* pCollisionObject;   // 0x28
        uint64_t unk030, unk038, unk040, unk048, unk050;
        uint8_t unk058, unk059, unk05a;
        bool bFlag;                               // 0x5b
    };

    ImpactData* GetImpactData(TESObjectREFR* apTarget);
};

// src: Havok 2014.1.0 SDK, hknpBodyId
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>& handle) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(handle) {}
};

class hknpShape;

// src: Havok 2014.1.0 SDK, hknpBody (the filter and the user data at their offsets)
class hknpBody
{
public:
    hkTransform m_transform;            // 0x00
    hkUint32 m_flags;                   // 0x40
    hkUint32 m_collisionFilterInfo;     // 0x44
    const hknpShape* m_shape;           // 0x48
    hkUint64 m_aabbMin;                 // 0x50
    hkUint64 m_aabbMax;                 // 0x58
    hknpBodyId m_id;                    // 0x60
    hkUint32 m_nextAttachedBodyId;      // 0x64
    hkUint32 m_motionId;                // 0x68
    hkUint32 unknown06c;
    hkUint64 unknown070, unknown078, unknown080;
    hkUint64 m_userData;                // 0x88
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Q14: read access held for a scope, as the listing pairs the two calls.
struct ReadScope
{
    ReadScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~ReadScope() { rCheck.releaseReadAccess(); }
    hknpThreadSafetyCheck& rCheck;
};

// src: Havok 2014.1.0 SDK, hknpWorld (the bodies and the thread check at their offsets)
class hknpBSWorld : public hkReferencedObject
{
public:
    hkUint64 unknown010, unknown018;
    hkArray<hknpBody> m_bodies;       // 0x20
    uint64_t unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378, unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 (bhkWorld: the Havok world at its offset)
class bhkPickData;
class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData);

    hkUint64 unknown000, unknown008, unknown010, unknown018, unknown020, unknown028, unknown030, unknown038,
        unknown040, unknown048, unknown050, unknown058;
    hknpBSWorld* pWorld;   // 0x60
};

// src: PC_PDB_2019 (bhkNPCollisionObject: the scene object at its offset)
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    bool IsBodyStatic() const;

    uint64_t unk000, unk008;
    NiAVObject* pSceneObject;   // 0x10
};

// src: PC_PDB_2019 (CFilter: one collision filter word)
class CFilter
{
public:
    CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}

    union
    {
        unsigned int uiFilter;
        struct
        {
            unsigned int uiLayer : 7;
            unsigned int uiFlags : 9;
            unsigned int uiSystemGroup : 16;
        };
    };
};

// src: Havok 2014.1.0 SDK, hknpCollisionResult
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    inline hknpCollisionResult() { clear(); }

    inline void clear()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_hitResult = 0;
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId(0x7fffffff);
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId(0x7fffffff);
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

// src: Havok 2014.1.0 SDK, hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, hknpAllHitsCollector.h
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    // Q14: forced inline as the Havok SDK declares both (hknpAllHitsCollector.h: HK_FORCE_INLINE hknpAllHitsCollector(),
    // HK_FORCE_INLINE virtual ~hknpAllHitsCollector()).
    __forceinline hknpAllHitsCollector() { reset(); }
    __forceinline virtual ~hknpAllHitsCollector() { reset(); }

    virtual void reset()
    {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hits.getSize() > 0; }
    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

// src: PDB 1.10.155 (struct hknpCollisionQuery and its filter data: members at their offsets, the size, 0x20)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
    hkUint16 m_materialId;               // 00
    hkUint32 m_collisionFilterInfo;      // 04
    hkUint64 m_userData;                 // 08
};

class hknpCollisionFilter;
struct hknpCollisionQuery
{
    hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }
    hknpCollisionFilter* m_filter;                      // 00
    hknpQueryFilterData m_filterData;    // 08
    hkUint8 m_levelOfDetail;             // 18
};

// src: PDB 1.10.155 (struct hknpRayCastQuery: the ray and the flags at their offsets, the size, 0x60)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery() : m_flags(0) {}
    // Q14: hkcdRay's end point setter as the kept constructor copy expands it: the direction with its length in w, the inverse and the sign mask
    inline void setEndPoints(hkVector4Parameter start, hkVector4Parameter end)
    {
        hkVector4 direction;
        direction.setSub(end, start);
        direction.setXYZ_W(direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        direction.zeroIfTrue(direction.equalZero());
        hkVector4 invDirection;
        invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
        invDirection.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_origin = start;
        m_direction = direction;
        m_invDirection = invDirection;
    }
    hkVector4 m_origin;                  // 20
    hkVector4 m_direction;               // 30
    hkVector4 m_invDirection;            // 40
    hkUint32 m_flags;                    // 50
};

extern const __m128 vBS2HkScaleSC_Actor;
// src: PDB 1.10.155 (class bhkPickData: members at their offsets, the size, 0xe0)
class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        COLLECTOR_ALL_HITS = 0,
        COLLECTOR_CLOSEST = 3
    };

    bhkPickData(CFilter aFilter, const NiPoint3A& arStart, const NiPoint3A& arEnd);
    inline ~bhkPickData() { if (spCastWorld) spCastWorld->removeReference(); }
    float GetHitFraction(const hknpRayCastQueryResult& arResult) const;

    hknpRayCastQuery npCastQuery;                  // 00
    hknpCollisionResult npResult;                  // 60
    const hknpBSWorld* spCastWorld;                // c0
    unsigned __int64 CustomCollideLayers;          // c8
    hknpCollisionQueryCollector* pnpCollector;     // d0
    COLLECTOR_TYPE eCollectorType;                 // d8
    bool IncrementPickTime;                        // dc
    bool AllowFailedPicks;                         // dd
    bool bPickFailed;                              // de
};

// Q14: the engine to Havok conversion of a point, used by the constructor below.
inline hkVector4 ToHavok(const NiPoint3A& arPoint) { hkVector4 v; v.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&arPoint.x), vBS2HkScaleSC_Actor), DirectX::g_XMMask3); return v; }
// Q14: visible body of the inline header constructor (kept copy 0x140de2bc0); own wording, equal to the copy but for the
// place of two stores. With it in view the compiler knows the ray ends are not kept by the callee.
bhkPickData::bhkPickData(CFilter aFilter, const NiPoint3A& arStart, const NiPoint3A& arEnd)
    : spCastWorld(0), CustomCollideLayers(0), pnpCollector(0), eCollectorType(COLLECTOR_CLOSEST), IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false)
{
    npCastQuery.m_filterData.m_collisionFilterInfo = aFilter.uiFilter;
    npCastQuery.setEndPoints(ToHavok(arStart), ToHavok(arEnd));
}

namespace bhkUtilFunctions
{
    NiAVObject* GetAVObjectFromBodyID(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

// src: Havok 2014.1.0 SDK, hkSphere (the centre, the radius in w)
class hkSphere
{
public:
    void setRadius(hkReal r) { m_pos(3) = r; }

    hkVector4 m_pos;
};

namespace TESHavokUtilities
{
    NiAVObject* GetClosestBipedAVObject(NiAVObject* apObject, const hkSphere& arSphere, bool abFirstPerson);
}

namespace DecalCaster
{
    enum CUSTOM_PICK
    {
        CUSTOM_PICK_DEFAULT = 0,
        CUSTOM_PICK_BLOOD = 1
    };
    unsigned __int64 GenerateDecalLayerCollisions(CUSTOM_PICK ePick, bool bGenerate);
    void GetPenetrations(bhkWorld* apWorld, const NiPoint3A& arPoint, float afRadius, hknpCollisionQueryCollector& arCollector, unsigned __int64 auiLayers);
}

class BSUtilities
{
public:
    static void GetRotationZToVector(const NiPoint3A& av3Dir, NiMatrix3& arMat);
    static void GetRotationZToVectorTranspose(const NiPoint3A& av3Dir, NiMatrix3& arMat);
};

// src: PC_PDB_2019 (DECAL_CREATION_DATA: members at their offsets, the out-of-line constructor)
class NiColor
{
public:
    NiColor() {}
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
    float r;
    float g;
    float b;
};

class DECAL_CREATION_DATA
{
public:
    DECAL_CREATION_DATA();

    NiMatrix3 kProjection;                  // 0x00
    AlignedPoint3A pOrigin;                      // 0x30
    AlignedPoint3A pDirection;                   // 0x40
    AlignedPoint3A pSurfaceNormal;               // 0x50
    unsigned int hObjRefr;                  // 0x60
    NiPointer<NiAVObject> spAVObj;          // 0x68
    NiAVObject* pClone;                     // 0x70
    BGSTextureSet* pTexSet;                 // 0x78
    BGSTextureSet* pTexSet2;                // 0x80
    int iIndex;                             // 0x88
    float fDecalWidth;                      // 0x8c
    float fDecalHeight;                     // 0x90
    float fDecalDepth;                      // 0x94
    TESObjectCELL* pParentCell;             // 0x98
    float fParallaxOcclusionScale;          // 0xa0
    NiAVObject* pSkinnedDecalNode;          // 0xa8
    float fSpecular;                        // 0xb0
    float fDecalEpsilon;                    // 0xb4
    float fPlacementRadius;                 // 0xb8
    NiColor kVertexColor;                   // 0xbc
    int iBodyParts;                         // 0xc8
    unsigned char cSubTex;                  // 0xcc
    bool bPermanent;                        // 0xcd
    bool bParallaxOcclusionShadows;         // 0xce
    bool bAlphaTesting;                     // 0xcf
    bool bAlphaBlending;                    // 0xd0
    bool bMultiplicativeBlending;           // 0xd1
    unsigned char ucParallaxOcclusionMaxPasses;   // 0xd2
    bool bModelSpace;                       // 0xd3
    bool bForceFade;                        // 0xd4
    bool bTwoSided;                         // 0xd5
    bool bPreprocessed;                     // 0xd6
    bool bManualSaveLoad;                   // 0xd7
    unsigned int uiSceneGraphIndex;         // 0xd8
    float fDecalLifetime;                   // 0xdc
    bool bDynamic;                          // 0xe0
};

// src: PC_PDB_2019 (TESObjectCELL: the cell flags at their offset)
class TESObjectCELL : public TESForm
{
public:
    bhkWorld* GetHavokWorld();
    void AddDecal(DECAL_CREATION_DATA& arDecalData, bool abForceAdd);

    // Interior flag: bit 0 of cell flags.
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    uint64_t unk020, unk028, unk030, unk038;
    uint8_t cCellFlags;   // 0x40
};

class TES
{
public:
    TESObjectCELL* GetCellForPoint(NiPoint3 kPoint);
};

extern TES* tes;

class BGSDecalGroup;
class BGSDecalManager
{
public:
    static bool IsValidDecalImpact(TESObjectREFR* apReference);
    void AddDecal(DECAL_CREATION_DATA& arData, bool abForce, BGSDecalGroup* apGroup);
};

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;   // the decal manager

class BSTempEffectParticle
{
public:
    static BSTempEffectParticle* Spawn(TESObjectCELL* apCell, float afLifetime, const char* apModelName, const NiPoint3& arRotation, const NiPoint3& arPosition, float afScale, unsigned int auiFlags, NiAVObject* apTarget);
};

// the blood decal counters: the number placed and the limit
struct BloodDecalCounter
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048;
    uint32_t unk050;
    unsigned int uiCount;   // 0x54
};
extern BloodDecalCounter* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern unsigned int iMaxHiPerfCombatCount_uValue_str;   // the blood decal limit
extern unsigned int Main_iSceneIsComplex;   // the blood decal limit is on

extern SettingT<INISettingCollection> bDisableAllGore;
extern SettingT<GameSettingCollection> fGunParticleCameraDistance;
extern SettingT<GameSettingCollection> fCombatEnvironmentBloodChance;
extern float appTimer_fDelta;
   // the engine to Havok scale of every lane
extern float fBS2HkScaleSC_Actor;          // the engine to Havok scale

// Actor::CreateBlood  src: PC_PDB_2019 0x140da4a00
// Blood for a hit: the player's screen splatter, a skinned decal on the actor where the hit lands, the impact particle,
// and by chance a blood spray decal on the surface behind the actor.
void Actor::CreateBlood(float, const HitData& arHitData)
{
    AutoMemContext memContext(101);
    AlignedPoint3A damageLocation = arHitData.ImpactData.kLocation;
    NiPointer<Actor> spattacker = GetHandleSmartPtr(arHitData.hAggressor);

    if (bDisableAllGore.uValue.b || UnnamedSlot126() || eCriticalStage != 0)
        return;
    if ((TestBit(pRace->uiRaceFlags, 14) && TestBit(pRace->uiRaceFlags, 13)) || (data.pObjectReference->cBoundFlags & 1))
        return;

    if (this == GetPlayerRefr())
    {
        int iCount = CombatFormulas::GetScreenSplatterCount(arHitData.fHealthDamage);
        if (iCount > 0)
            ScreenSplatter::Activate(iCount, 0.0f, SCREEN_SPLATTER_BLOOD);
    }

    // Q14: declared, then assigned.
    AlignedPoint3A cameraPos;
    cameraPos = Main_WorldRootCamera()->kWorldTranslate;
    AlignedPoint3A bloodvector = damageLocation - cameraPos;
    unsigned int uiLevel = (CalcRestrictions(appTimer_fDelta) >> 2) + 1;
    float fMaxDistance = fGunParticleCameraDistance.uValue.f / static_cast<float>(uiLevel);
    if (uiLevel)
    {
        if ((uiLevel & 0xc) && !UnnamedSlot142())
            fMaxDistance = 0.0f;
        else if (uiLevel & 8)
            fMaxDistance *= 0.5f;
    }

    if (Main_iSceneIsComplex)
    {
        if (BSTSingletonSDMBase_pinstanceS_CombatManager->uiCount <= iMaxHiPerfCombatCount_uValue_str || this == GetPlayerRefr() || !spattacker || spattacker == GetPlayerRefr())
        {
            float distance = bloodvector.Length();
            if (distance > fMaxDistance)
            {
                if (PointInFrustum(damageLocation, Main_WorldRootCamera(), 32.0f))
                    return;
            }
        }
    }

    unsigned int uiSubTex = static_cast<unsigned int>(floorf(BSRandom::Float(0.0f, 4.0f)));
    TESRace* pBloodRace = pRace;
    if (PowerArmor::IsLimbCoveredByPowerArmor(*this, static_cast<BGSBodyPartDefs::LIMB_ENUM>(arHitData.eDamageLimb)))
        pBloodRace = GetVisualsRace();
    BGSMaterialType* pMaterial = GetBloodImpactMaterial(static_cast<BGSBodyPartDefs::LIMB_ENUM>(arHitData.eDamageLimb));

    NiPointer<Actor> spaggressor = GetHandleSmartPtr(arHitData.hAggressor);
    BGSObjectInstance weapon(arHitData.Weapon.pObject ? arHitData.Weapon : (spaggressor ? spaggressor->GetUnarmedWeapon() : BGSObjectInstanceT<TESObjectWEAP>(0, 0)));

    BGSImpactDataSet* pImpactDataSet = 0;
    if (weapon.pObject)
    {
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(weapon.pObject);
        if ((pWeapon->weaponData.cType == 7 || pWeapon->weaponData.cType == 9) && !arHitData.pAmmo)
        {
            const BGSBlockBashData* pBash = BGSBlockBashData::GetBlockBashDataForForm(weapon.pObject, weapon.spInstanceData);
            BGSImpactDataSet* pBashSet = pBash ? pBash->pImpactDataSet : 0;
            pImpactDataSet = pBashSet;
        }
        else
        {
            pImpactDataSet = weapon.spInstanceData ? static_cast<TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr)->pImpactDataSet : pWeapon->weaponData.pImpactDataSet;
        }
    }
    BGSImpactData* pImpactData = pImpactDataSet ? pImpactDataSet->GetImpactData(pMaterial) : 0;
    BGSTextureSet* pTexSet = pImpactData ? pImpactData->pDecalTextureSet : 0;

    NiAVObject* p3D = Get3D();
    // Assigned after construction so the 16-byte SIMD copy runs in place.
    AlignedPoint3A bloodorigin;
    bloodorigin = damageLocation;
    AlignedPoint3A surfaceNormal = arHitData.ImpactData.kNormal.GetUnitized();
    NiMatrix3 rot;
    BSUtilities::GetRotationZToVector(-surfaceNormal, rot);

    if (!pImpactData && !pTexSet)
    {
        BGSMaterialType* pHitMaterial = arHitData.uiMaterial ? BGSMaterialType::GetMaterialFromID(arHitData.uiMaterial) : 0;
        pImpactData = BGSImpactDataSet_pDefaultImpactDataSet->GetImpactData(pHitMaterial ? pHitMaterial : pMaterial);
        pTexSet = pImpactData ? pImpactData->pDecalTextureSet : 0;
    }

    bool bSkinDecal = false;
    if (p3D && pTexSet)
    {
        bSkinDecal = true;
        bhkWorld* pWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
        if (pWorld)
        {
            hknpAllHitsCollector collector;
            float fSize = BSRandom::Float(pImpactData->DData.fDecalMinWidth, pImpactData->DData.fDecalMaxWidth);
            if ((S42_Actor & 1) == 0)
            {
                S42_Actor |= 1;
                customDecalCollision_Actor = DecalCaster::GenerateDecalLayerCollisions(DecalCaster::CUSTOM_PICK_BLOOD, false);
            }
            DecalCaster::GetPenetrations(pWorld, bloodorigin, fSize, collector, customDecalCollision_Actor);
            int iNumHits = collector.m_hits.getSize();
            if (iNumHits)
            {
                DECAL_CREATION_DATA data;
                data.fDecalWidth = fSize;
                data.fDecalHeight = fSize;
                data.pOrigin = bloodorigin;
                data.pDirection = surfaceNormal;
                data.spAVObj = p3D;
                data.kProjection = rot;
                data.cSubTex = (pImpactData->DData.cFlags & 8) ? 0xff : static_cast<unsigned char>(uiSubTex);
                data.iIndex = -1;
                data.pTexSet = pTexSet;
                for (int i = 0; i < iNumHits; ++i)
                {
                    const hknpCollisionResult& rHit = collector.m_hits[i];
                    // Read the body ID before acquiring world read access.
                    hknpBSWorld* pNpWorld = pWorld->pWorld;
                    hknpBodyId bodyId = rHit.m_hitBodyInfo.m_bodyId;
                    // Q14: hknpWorld::getBody written in place: read access held for the scope of the body look-up.
                    const hknpBody* pBody;
                    {
                        ReadScope scope(pNpWorld->m_threadSafetyCheck);
                        pBody = &pNpWorld->m_bodies[bodyId.value()];
                    }
                    const hknpBody& rBody = *pBody;
                    bhkNPCollisionObject* pCollisionObject = reinterpret_cast<bhkNPCollisionObject*>(rBody.m_userData);
                    NiAVObject* pHit3D = pCollisionObject ? pCollisionObject->pSceneObject : 0;
                    NiPointer<TESObjectREFR> spRef = TESObjectREFR::FindReferenceFor3D(pHit3D);
                    if ((rBody.m_collisionFilterInfo & 0x7f) == 30)
                    {
                        hkSphere hitSphere;
                        hitSphere.m_pos.m_quad = _mm_and_ps(_mm_mul_ps(bloodorigin, vBS2HkScaleSC_Actor), DirectX::g_XMMask3);
                        hitSphere.setRadius(fSize * fBS2HkScaleSC_Actor);
                        pHit3D = TESHavokUtilities::GetClosestBipedAVObject(pHit3D, hitSphere, false);
                    }
                    if (spRef && spRef == this)
                    {
                        int iLimb = GetDamageLocation(static_cast<NiNode*>(pHit3D));
                        data.iBodyParts |= 1 << (iLimb + 1);
                    }
                }
                data.iBodyParts &= ~1;
                pParentCell->AddDecal(data, spattacker && spattacker == GetPlayerRefr());
            }
        }
    }

    if (pImpactData && pImpactData->GetModel() && *pImpactData->GetModel())
    {
        NiAVObject* pTarget = 0;
        NiPointer<TESObjectREFR> spsourceRef = GetHandleSmartPtr(arHitData.hSourceRef);
        Projectile* pProjectile = spsourceRef ? spsourceRef->GetProjectile() : 0;
        // Assigned after construction so the 16-byte SIMD copy runs in place.
        AlignedPoint3A kNormal;
        kNormal = arHitData.ImpactData.kNormal;
        bool bFlag = false;
        if (pProjectile)
        {
            Projectile::ImpactData* pProjectileImpact = pProjectile->GetImpactData(this);
            if (pProjectileImpact && pProjectileImpact->pCollisionObject)
            {
                pTarget = pProjectileImpact->pCollisionObject->pSceneObject;
                kNormal = pProjectileImpact->kNormal;
                bFlag = pProjectileImpact->bFlag;
            }
        }
        AlignedPoint3A sprayVec;
        BGSImpactData::CalculateOrientationVector(pImpactData->eOrient, arHitData.ImpactData.kVelocity, kNormal, bFlag, sprayVec);
        TESObjectCELL* pCell = pParentCell;
        BSTempEffectParticle::Spawn(pCell, 1.0f, pImpactData->GetModel(), sprayVec, bloodorigin, 1.0f, 7, pTarget);
    }
    else if (!bSkinDecal)
    {
        return;
    }

    BGSBodyPartData* pBodyPartData = GetBodyPartData();
    BGSImpactDataSet* pSet = pBloodRace ? pBloodRace->GetDismemberImpactDataSet(pBodyPartData ? pBodyPartData->GetBodyPart(static_cast<BGSBodyPartDefs::LIMB_ENUM>(arHitData.eDamageLimb)) : 0) : 0;
    pImpactData = pSet ? pSet->GetImpactData(pMaterial) : 0;
    pTexSet = pImpactData ? pImpactData->pDecalTextureSet : 0;
    BGSImpactData* pSprayImpact = pImpactData;
    BGSTextureSet* pSprayTexSet = pTexSet;
    if (!pSprayImpact)
        return;
    if (BSRandom::Float0To1() >= fCombatEnvironmentBloodChance.uValue.f)
        return;
    TESObjectCELL* pCell = pParentCell;
    if (!pCell)
        return;
    bhkWorld* pWorld = pCell->GetHavokWorld();
    if (!pWorld)
        return;

    AlignedPoint3A dir;
    dir = surfaceNormal;
    dir.z += -0.5f;
    dir.Unitize();
    AlignedPoint3A to = (dir * 512.0f) + bloodorigin;
    if ((S42_Actor & 2) == 0)
    {
        S42_Actor |= 2;
        customDecalCollision_Actor_Actor_CreateBlood = DecalCaster::GenerateDecalLayerCollisions(DecalCaster::CUSTOM_PICK_DEFAULT, false);
    }
    bhkPickData pd(CFilter(0x60000), bloodorigin, to);
    hknpAllHitsCollector collector;
    pd.pnpCollector = &collector;
    pd.CustomCollideLayers = customDecalCollision_Actor_Actor_CreateBlood;
    pd.eCollectorType = bhkPickData::COLLECTOR_ALL_HITS;
    pWorld->PickObject(pd);

    bool bPlaced = false;
    int iNumHits = collector.m_hits.getSize();
    hknpBSWorld* pNpWorld = pWorld->pWorld;
    for (int i = 0; !bPlaced && i < iNumHits; ++i)
    {
        const hknpCollisionResult& rHit = collector.m_hits[i];
        AlignedPoint3A contactPoint = bloodorigin + ((to - bloodorigin) * pd.GetHitFraction(static_cast<const hknpRayCastQueryResult&>(rHit)));
        AlignedPoint3A contactNormal(rHit.m_normal.m_quad);
        NiAVObject* pHit3D = pNpWorld ? bhkUtilFunctions::GetAVObjectFromBodyID(*pNpWorld, rHit.m_hitBodyInfo.m_bodyId) : 0;
        NiNode* pNode = pHit3D ? pHit3D->IsNode() : 0;
        bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(pHit3D);
        bool bDynamic = pCollisionObject && !pCollisionObject->IsBodyStatic();
        bool bAttach = pNode && pNode->pUnk140;
        CFilter kHitFilter(rHit.m_hitBodyInfo.m_shapeCollisionFilterInfo);
        bool bAlwaysDecal = kHitFilter.uiSystemGroup == 1 || kHitFilter.uiSystemGroup == 7;
        NiPointer<TESObjectREFR> spRef = TESObjectREFR::FindReferenceFor3D(pHit3D);
        if (!bAlwaysDecal && (!spRef || !BGSDecalManager::IsValidDecalImpact(spRef)))
            continue;

        float fSize = BSRandom::Float(pSprayImpact->DData.fDecalMinWidth, pSprayImpact->DData.fDecalMaxWidth);
        BSUtilities::GetRotationZToVectorTranspose(-contactNormal, rot);
        NiMatrix3 kzrot;
        // Q14: the angle named before use.
        float fAngle = BSRandom::FloatTwoPi();
        MakeZRotation(kzrot, fAngle);
        rot = MultiplyMatrices(rot, kzrot);

        DECAL_CREATION_DATA data;
        data.pOrigin = contactPoint;
        data.pDirection = -contactNormal;
        data.fDecalWidth = fSize;
        data.fDecalHeight = fSize;
        data.fDecalDepth = 48.0f;
        data.kProjection = rot;
        data.cSubTex = (pSprayImpact->DData.cFlags & 8) ? 0xff : static_cast<unsigned char>(uiSubTex);
        data.spAVObj = bAttach ? pHit3D : 0;
        data.bDynamic = bDynamic;
        data.fParallaxOcclusionScale = pSprayImpact->DData.fParallaxScale;
        data.fDecalEpsilon = pSprayImpact->fAngleThreshold;
        data.pTexSet = pSprayTexSet;
        data.fSpecular = pSprayImpact->DData.fShininess;
        data.bParallaxOcclusionShadows = pSprayImpact->DData.cFlags & 1;
        data.fPlacementRadius = pSprayImpact->fPlacementRadius;
        data.ucParallaxOcclusionMaxPasses = pSprayImpact->DData.cParallaxPasses;
        data.bAlphaTesting = (pSprayImpact->DData.cFlags >> 2) & 1;
        data.bAlphaBlending = (pSprayImpact->DData.cFlags >> 1) & 1;
        // Q14: the colour named before it is stored.
        NiColor kColor(
            pSprayImpact->DData.ucColorR * (1.0f / 255.0f),
            pSprayImpact->DData.ucColorG * (1.0f / 255.0f),
            pSprayImpact->DData.ucColorB * (1.0f / 255.0f));
        data.kVertexColor = kColor;
        if (!pCell || !pCell->IsInterior())
            pCell = tes->GetCellForPoint(contactPoint);
        data.pParentCell = pCell;
        BSTSingletonSDMBase_pinstanceS_BGSDecalManager->AddDecal(data, false, 0);
        bPlaced = true;
    }
}