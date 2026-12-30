// Functions of Havok/physics/constraint/data/hingelimits/hkpHingeLimitsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"

// @f4 0x14192cb80  Havok/physics/constraint/data/hingelimits/hkpHingeLimitsData.cpp:18
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkpHingeLimitsData_ctor {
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

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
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
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    // Sets the identity rotation.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setIdentity();
};
// The first three rows of Havok's constant table: the identity rotation's columns.  src: reasoned
extern const hkRotationf g_vectorfConstants_29_m128_f32_0;
HK_FORCE_INLINE void hkRotationf::setIdentity()
{
    m_col0.m_quad = g_vectorfConstants_29_m128_f32_0.m_col0.m_quad;
    m_col1.m_quad = g_vectorfConstants_29_m128_f32_0.m_col1.m_quad;
    m_col2.m_quad = g_vectorfConstants_29_m128_f32_0.m_col2.m_quad;
}
// The base of the old physics constraint data classes.  src: modding community (Buffout 4 PDB); fields src: modding
// community (Havok headers)
class hkpConstraintData : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkpConstraintData() : m_userData(0) {}
    unsigned __int64 m_userData;    // +10
};
// The start of every constraint atom: its type.  src: modding community (Havok headers)
struct hkpConstraintAtom {
    // The atom types used here.  src: modding community (Havok headers)
    enum AtomType {
        TYPE_SET_LOCAL_ROTATIONS = 4,
        TYPE_2D_ANG = 12,
        TYPE_ANG_LIMIT = 14
    };
    HK_FORCE_INLINE hkpConstraintAtom(AtomType type) : m_type(type) {}
    hkEnum<AtomType, unsigned short> m_type;
};
// Sets the two bodies' constraint frames' rotations.  src: modding community (Havok headers)
struct __declspec(align(16)) hkpSetLocalRotationsConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpSetLocalRotationsConstraintAtom() : hkpConstraintAtom(TYPE_SET_LOCAL_ROTATIONS) {}
    hkRotationf m_rotationA;    // +10
    hkRotationf m_rotationB;    // +40
};
// Limits the rotation about one axis.  src: modding community (Havok headers)
struct hkpAngLimitConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkpAngLimitConstraintAtom() : hkpConstraintAtom(TYPE_ANG_LIMIT) { m_isEnabled = true; }
    unsigned char m_isEnabled;              // +02
    unsigned char m_limitAxis;              // +03
    float m_minAngle;                       // +04
    float m_maxAngle;                       // +08
    float m_angularLimitsTauFactor;         // +0C
};
// Keeps two axes perpendicular, leaving free the rotation about one.  src: modding community (Havok headers)
struct hkp2dAngConstraintAtom : public hkpConstraintAtom {
    HK_FORCE_INLINE hkp2dAngConstraintAtom() : hkpConstraintAtom(TYPE_2D_ANG) {}
    unsigned char m_freeRotationAxis;       // +02
};
// The angle limits of a hinge, without the hinge itself.  src: PC_PDB_2019 0x14192cb80 (class, field)
class hkpHingeLimitsData : public hkpConstraintData {
public:
    // The atoms of the constraint.  src: PC_PDB_2019 (type name); fields src: modding community (Havok headers)
    struct __declspec(align(16)) Atoms {
        hkpSetLocalRotationsConstraintAtom m_rotations;    // +00
        hkpAngLimitConstraintAtom m_angLimit;              // +70
        hkp2dAngConstraintAtom m_2dAng;                    // +80
    };
    // src: PC_PDB_2019 (bound name)
    hkpHingeLimitsData();

    Atoms m_atoms;    // +20
};

// Identity frames, limits of minus to plus pi about the first axis, and the second axis left free.
// src: PC_PDB_2019 0x14192cb80
hkpHingeLimitsData::hkpHingeLimitsData()
{
    m_atoms.m_rotations.m_rotationA.setIdentity();
    m_atoms.m_rotations.m_rotationB.setIdentity();
    m_atoms.m_2dAng.m_freeRotationAxis = 0;
    m_atoms.m_angLimit.m_limitAxis = 0;
    m_atoms.m_angLimit.m_minAngle = -3.14159265358979f;
    m_atoms.m_angLimit.m_maxAngle = 3.14159265358979f;
    m_atoms.m_angLimit.m_angularLimitsTauFactor = 1.0f;
}
}   // namespace ns_hkpHingeLimitsData_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14192cc40  Havok/physics/constraint/data/hingelimits/hkpHingeLimitsData.cpp:64
namespace ns_hkpHingeLimitsData_setInBodySpace {
// src: PC_PDB_2019 0x14192cc40

extern const __m128 hkMath_hkSse_floatThree;
extern const __m128 hkMath_hkSse_floatHalf;

struct hkVector4f
{
    __m128 data;
};

static inline __m128 normalize(__m128 value, __m128 zero)
{
    __m128 squared = _mm_mul_ps(value, value);
    __m128 sum = _mm_add_ps(_mm_shuffle_ps(squared, squared, 0x55),
                            _mm_shuffle_ps(squared, squared, 0x00));
    sum = _mm_add_ps(sum, _mm_shuffle_ps(squared, squared, 0xaa));
    __m128 refined = hkMath_hkSse_floatThree;
    __m128 invSqrt = _mm_rsqrt_ps(sum);
    __m128 mask = _mm_cmple_ps(sum, zero);
    __m128 product = _mm_mul_ps(invSqrt, sum);
    product = _mm_mul_ps(product, invSqrt);
    invSqrt = _mm_mul_ps(invSqrt, hkMath_hkSse_floatHalf);
    refined = _mm_sub_ps(refined, product);
    refined = _mm_mul_ps(refined, invSqrt);
    mask = _mm_andnot_ps(mask, refined);
    return _mm_mul_ps(mask, value);
}

struct hkpHingeLimitsData
{
    uint8_t unk00[0x30];
    hkVector4f m_atoms_m_rotations_m_rotationA;
    hkVector4f m_atoms_m_rotations_m_rotationA_m_col1;
    hkVector4f m_atoms_m_rotations_m_rotationA_m_col2;
    hkVector4f m_atoms_m_rotations_m_rotationB;
    hkVector4f m_atoms_m_rotations_m_rotationB_m_col1;
    hkVector4f m_atoms_m_rotations_m_rotationB_m_col2;
    void setInBodySpace(const hkVector4f& axisAValue, const hkVector4f& axisCValue, const hkVector4f& axisBValue, const hkVector4f& axisDValue);
};

void hkpHingeLimitsData::setInBodySpace(const hkVector4f& axisA,
                   const hkVector4f& axisB, const hkVector4f& axisAPerp,
                   const hkVector4f& axisBPerp)
{
    __m128 a = axisA.data;
    __m128 zero = _mm_setzero_ps();
    m_atoms_m_rotations_m_rotationA.data = a;
    a = normalize(a, zero);
    m_atoms_m_rotations_m_rotationA.data = a;

    __m128 b = axisAPerp.data;
    m_atoms_m_rotations_m_rotationA_m_col1.data = b;
    b = normalize(b, zero);
    m_atoms_m_rotations_m_rotationA_m_col1.data = b;

    __m128 bv = axisAPerp.data;
    __m128 av = axisA.data;
    __m128 shufA = _mm_shuffle_ps(av, av, 0xc9);
    __m128 termA = _mm_mul_ps(shufA, bv);
    __m128 shufB = _mm_shuffle_ps(bv, bv, 0xc9);
    __m128 termB = _mm_mul_ps(shufB, av);
    __m128 crossAB = _mm_sub_ps(termB, termA);
    m_atoms_m_rotations_m_rotationA_m_col2.data = _mm_shuffle_ps(crossAB, crossAB, 0xc9);

    __m128 c = axisB.data;
    m_atoms_m_rotations_m_rotationB.data = c;
    c = normalize(c, zero);
    m_atoms_m_rotations_m_rotationB.data = c;

    __m128 d = axisBPerp.data;
    m_atoms_m_rotations_m_rotationB_m_col1.data = d;
    d = normalize(d, zero);
    m_atoms_m_rotations_m_rotationB_m_col1.data = d;

    __m128 cv = axisB.data;
    __m128 dv = axisBPerp.data;
    __m128 shufD = _mm_shuffle_ps(dv, dv, 0xc9);
    __m128 termD = _mm_mul_ps(shufD, cv);
    __m128 shufC = _mm_shuffle_ps(cv, cv, 0xc9);
    __m128 termC = _mm_mul_ps(shufC, dv);
    __m128 crossCD = _mm_sub_ps(termD, termC);
    m_atoms_m_rotations_m_rotationB_m_col2.data = _mm_shuffle_ps(crossCD, crossCD, 0xc9);
}
}   // namespace ns_hkpHingeLimitsData_setInBodySpace

// @f4 0x14192ce10  Havok/physics/constraint/data/hingelimits/hkpHingeLimitsData.cpp:36
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpHingeLimitsData_setInWorldSpace {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

// A vector perpendicular to vectorIn: two candidates are built from its x, y and z components with one sign
// flipped, and the second is kept when the squared length of x and y is below the first candidate's.
inline void calculatePerpendicularVector(hkVector4fParameter vectorIn, hkVector4f& biVectorOut)
{
    __m128i xyz = _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(vectorIn.m_quad), 4), 4);
    __m128 squares = _mm_mul_ps(vectorIn.m_quad, vectorIn.m_quad);
    __m128 candidateA = _mm_shuffle_ps(_mm_castsi128_ps(xyz), _mm_castsi128_ps(xyz), _MM_SHUFFLE(3, 0, 3, 2));
    __m128 lengthXY = _mm_add_ps(_mm_shuffle_ps(squares, squares, _MM_SHUFFLE(1, 1, 1, 1)),
        _mm_shuffle_ps(squares, squares, _MM_SHUFFLE(0, 0, 0, 0)));
    __m128 squaresA = _mm_mul_ps(candidateA, candidateA);
    __m128 candidateB = _mm_shuffle_ps(_mm_castsi128_ps(xyz), _mm_castsi128_ps(xyz), _MM_SHUFFLE(3, 3, 0, 1));
    __m128 lengthA = _mm_add_ps(_mm_shuffle_ps(squaresA, squaresA, _MM_SHUFFLE(1, 0, 3, 2)), squaresA);
    lengthA = _mm_add_ps(_mm_shuffle_ps(lengthA, lengthA, _MM_SHUFFLE(2, 3, 0, 1)), lengthA);
    __m128 useA = _mm_cmplt_ps(lengthXY, lengthA);
    __m128 flipY = _mm_castsi128_ps(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1));
    biVectorOut.m_quad = _mm_or_ps(_mm_andnot_ps(useA, _mm_xor_ps(candidateB, flipY)),
        _mm_and_ps(_mm_xor_ps(flipY, candidateA), useA));
}

class hkpHingeLimitsData
{
public:
    void setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform, hkVector4fParameter axis);

    uint8_t pad00[0x30];
    hkRotationf m_rotationA;
    hkRotationf m_rotationB;
};

// src: PC_PDB_2019 0x14192ce10
void hkpHingeLimitsData::setInWorldSpace(const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform, hkVector4fParameter axis)
{
    hkVector4f perpToAxle1;
    hkVector4f perpToAxle2;
    calculatePerpendicularVector(axis, perpToAxle1);
    perpToAxle1.normalize<3>();
    perpToAxle2.setCross(axis, perpToAxle1);

    m_rotationA.getColumn<0>().setRotatedInverseDir(bodyATransform.getRotation(), axis);
    m_rotationA.getColumn<1>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle1);
    m_rotationA.getColumn<2>().setRotatedInverseDir(bodyATransform.getRotation(), perpToAxle2);
    m_rotationB.getColumn<0>().setRotatedInverseDir(bodyBTransform.getRotation(), axis);
    m_rotationB.getColumn<1>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle1);
    m_rotationB.getColumn<2>().setRotatedInverseDir(bodyBTransform.getRotation(), perpToAxle2);
}
}   // namespace ns_hkpHingeLimitsData_setInWorldSpace
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14192cfb0  Havok/physics/constraint/data/hingelimits/hkpHingeLimitsData.cpp:109
struct Obj
{
    int hkpHingeLimitsData_getType();
};

int Obj::hkpHingeLimitsData_getType()
{
    return 0x12;
}

// @f4 0x14192cfc0  Havok/physics/constraint/data/hingelimits/hkpHingeLimitsData.cpp:99
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    uint8_t pad31[0x2f];
    unsigned char m60; // +0x60
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char hkRotationf_isOrthonormal(void*, float);

void* hkpHingeLimitsData_isValid(Object* apArg1, Object2* apArg2)
{
    if ((hkRotationf_isOrthonormal(&apArg1->m30, 1e-05f)) != 0)
    {
        if ((hkRotationf_isOrthonormal(&apArg1->m60, 1e-05f)) != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}

// @f4 0x14192d030  Havok/physics/constraint/data/hingelimits/hkpHingeLimitsData.cpp:85
namespace ns_hkpHingeLimitsData_getConstraintInfo {
struct hkpHingeLimitsData;

struct hkpHingeLimitsData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpHingeLimitsData_getConstraintInfo(hkpHingeLimitsData* apArg1, void* infoOut)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0x90, infoOut);
}
}   // namespace ns_hkpHingeLimitsData_getConstraintInfo

// @f4 0x14192d050  Havok/physics/constraint/data/hingelimits/hkpHingeLimitsData.cpp:90
namespace ns_hkpHingeLimitsData_getRuntimeInfo {
class hkpHingeLimitsData;
struct RuntimeInfo;

struct RuntimeInfo
{
    int m_sizeOfExternalRuntime; // +0x0
    int m_numSolverResults; // +0x4
};


void hkpHingeLimitsData_getRuntimeInfo(const hkpHingeLimitsData* apArg1, void* wantRuntime, RuntimeInfo* infoOut)
{
    infoOut->m_numSolverResults = 3;
    infoOut->m_sizeOfExternalRuntime = 0x1c;
}
}   // namespace ns_hkpHingeLimitsData_getRuntimeInfo

// @f4 0x14192d060  Havok/physics/constraint/data/hingelimits/hkpHingeLimitsData.h:55
uint16_t * hkpHingeLimitsData_Atoms_ctor(uint16_t *self)
{
  *self = 4;
  self[0x38] = 0xe;
  *(uint8_t *)(self + 0x39) = 1;
  self[0x40] = 0xc;
  return self;
}

// @f4 0x14192d090
namespace ns_hkpHingeLimitsData_dtor {
struct hkpHingeLimitsData;

struct hkpHingeLimitsData
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpHingeLimitsData_dtor(hkpHingeLimitsData* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpHingeLimitsData_dtor

// @f4 0x14192d0a0  Havok/physics/constraint/data/hingelimits/hkpHingeLimitsData.h:72
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpHingeLimitsData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14192d0f0
namespace ns_hkpHingeLimitsData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpHingeLimitsData_scalar_deleting_dtor
