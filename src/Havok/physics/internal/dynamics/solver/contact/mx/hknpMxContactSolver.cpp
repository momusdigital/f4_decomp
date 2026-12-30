// Functions of Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/Vector4.h"
#include "hknpCollisionTypes.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkFixedArray.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "shared/hkSlot.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "types/hknpMxContactSolverSetup.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hkCommand.h"
#include "types/hkCriticalSection.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkRefCountedProperties.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkUnionFind.h"
#include "types/hknpActionManager.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBroadPhaseConfig.h"
#include "types/hknpCollisionCacheManager.h"
#include "types/hknpCollisionDetector.h"
#include "types/hknpCollisionDispatcher.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hknpConstraint.h"
#include "types/hknpConstraintAtomSolver.h"
#include "types/hknpConstraintCinfo.h"
#include "types/hknpConstraintSolver.h"
#include "types/hknpContactConstraintSolver.h"
#include "types/hknpCsAbstractJacGrid.h"
#include "types/hknpDeactivationManager.h"
#include "types/hknpContactSolverTemp.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpMxContactSolver.h"

// @f4 0x1417a9120  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hknpMxContactSolver(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x1417a9140  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpMxContactSolver(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x1417a9170  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:639
namespace ns_hkMath_prefetch128_hknpMxContactSolver {
// src: PC_PDB_2019 0x1417a9170
// src: Havok Content Tools 2012.1.0

namespace hkMath
{
    // Non-temporal prefetch hint for the cache line holding the given address.
    void prefetch128(const void* p)
    {
        _mm_prefetch((const char*)p, _MM_HINT_NTA);
    }
}
}   // namespace ns_hkMath_prefetch128_hknpMxContactSolver

// @f4 0x1417a9180  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
// src: PC_PDB_2019 0x1417a9180

__m128 hkMath_quadFabs_hknpMxContactSolver(void* self)
{
    __m128i v = _mm_load_si128((const __m128i*)self);
    v = _mm_srli_epi32(_mm_slli_epi32(v, 1), 1);
    return _mm_castsi128_ps(v);
}

// @f4 0x1417a91a0  Havok/common/base/math/vector/sse/hkssehalf8futil.inl:65
namespace ns_hkHalf8Util_unpackSecond {
// src: Havok (a 16-bit float)
class hkHalf16 {
public:
    uint16_t m_value;
};


// src: PC_PDB_2019 (hkHalf8Util: packs eight halves into 16 bytes and back)
class hkHalf8Util {
public:
    static void unpackSecond(const hkHalf16* packedHalf8, hkVector4f& v1);
};

// The upper four halves as floats: each half moved into the top 16 bits of a float.
// src: PC_PDB_2019 0x1417a91a0
void hkHalf8Util::unpackSecond(const hkHalf16* packedHalf8, hkVector4f& v1) {
    __m128i r = _mm_unpackhi_epi16(_mm_setzero_si128(), *(const __m128i*)packedHalf8);
    v1.m_quad = _mm_castsi128_ps(r);
}
}   // namespace ns_hkHalf8Util_unpackSecond

// @f4 0x1417a91c0  Havok/common/base/math/vector/sse/hkssehalf8futil.inl:139

// addr: 0x141997c40
// src: reasoned from instruction sequence matching
void hkHalf8Util_unpackInterleaved_hknpMxContactSolver(const hkIntVector& v, hkVector4f& hi, hkVector4f& lo) {
    __m128i t1 = _mm_srli_epi32(v.m_quad, 16);
    __m128i t0 = _mm_slli_epi32(v.m_quad, 16);
    t1 = _mm_slli_epi32(t1, 16);
    lo.m_quad = _mm_castsi128_ps(t0);
    hi.m_quad = _mm_castsi128_ps(t1);
}

// @f4 0x1417a91f0  Havok/common/base/math/vector/sse/hkssehalf8futil.inl:129
void hkHalf8Util_unpackFirstInterleaved_hknpMxContactSolver(const __m128i* src, __m128i* dst)
{
    __m128i value = _mm_load_si128(src);
    value = _mm_srli_epi32(value, 16);
    value = _mm_slli_epi32(value, 16);
    _mm_store_ps((float*)dst, _mm_castsi128_ps(value));
}

// @f4 0x1417a9210  Havok/common/base/math/vector/sse/hkssehalf8futil.inl:134
namespace ns_hkHalf8Util_unpackSecondInterleaved_hknpMxContactSolver {
// src: PC_PDB_2019 0x1417a9210
// hkHalf8Util::unpackSecondInterleaved
// Moves the odd half-float lanes of an interleaved half vector into the low halves
// of the destination words.

namespace hkHalf8Util
{
    void unpackSecondInterleaved(__m128i const& packedHalf8, __m128& v1)
    {
        v1 = _mm_castsi128_ps(_mm_slli_epi32(packedHalf8, 16));
    }
}
}   // namespace ns_hkHalf8Util_unpackSecondInterleaved_hknpMxContactSolver

// @f4 0x1417a9230  Havok/common/base/math/vector/mx/hkmxvectorfutil.inl:1390
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateInverseDirectionH
// Rotates the three directions of vIn by the inverse of the rotation part
// of the 4x3 matrix, storing the three results in vOut.
// src: PC_PDB_2019 0x1417a9230
void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateInverseDirectionH_hknpMxContactSolver(const hkMxVectorf<4>& mat, const hkMxVectorf<3>& vIn, hkMxVectorf<3>& vOut)
{
    hkVector4f m0, m1, m2;

    mat.getVector<0>(m0);
    mat.getVector<1>(m1);
    mat.getVector<2>(m2);
    {
        const hkQuadFloat32 tempLow = _mm_unpacklo_ps(m0.m_quad, m1.m_quad);
        const hkQuadFloat32 tempHigh = _mm_shuffle_ps(_mm_unpackhi_ps(m0.m_quad, m1.m_quad), m2.m_quad, 0xE4);
        m0.m_quad = _mm_movelh_ps(tempLow, m2.m_quad);
        m1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m0.m_quad, tempLow), m2.m_quad, 0xD4);
        m2.m_quad = tempHigh;
    }

    hkVector4f in0, in1, in2;
    {
        vIn.getVector<0>(in0);
        vIn.getVector<1>(in1);
        vIn.getVector<2>(in2);
    }

    hkVector4f xb, yb, zb;
    hkVector4f out;
    {
        xb.setBroadcast<0>(in0);
        yb.setBroadcast<1>(in0);
        zb.setBroadcast<2>(in0);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<0>(out);
    }
    {
        xb.setBroadcast<0>(in1);
        yb.setBroadcast<1>(in1);
        zb.setBroadcast<2>(in1);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<1>(out);
    }
    {
        xb.setBroadcast<0>(in2);
        yb.setBroadcast<1>(in2);
        zb.setBroadcast<2>(in2);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<2>(out);
    }
}

// @f4 0x1417aad20  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:130
namespace ns_hknpMxContactSolver_createInjectors {
struct AllocatorVtable {
    void* slot0;
    void* slot1;
    void* slot2;
    void* (*unk18)(void* self, uint32_t* size);
};

struct Object {
    AllocatorVtable* vtable;
};

extern Object hkContainerHeapAllocator_s_alloc;

void hknpMxContactSolver_createInjectors(hknpMxContactSolver* unused, int numInjectors, void** injectors)
{
    uint32_t size = (uint32_t)numInjectors * 0x8e0;
    void* block = hkContainerHeapAllocator_s_alloc.vtable->unk18(&hkContainerHeapAllocator_s_alloc, &size);

    for (int i = 0; i < numInjectors; ++i) {
        injectors[i] = block;
        block = (uint8_t*)block + 0x8e0;
    }
}
}   // namespace ns_hknpMxContactSolver_createInjectors

// @f4 0x1417aad90  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:147
namespace ns_hknpMxContactSolver_destroyInjectors {
struct Object;

struct AllocatorVtable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*unk20)(void* self, void* context, uint32_t size);
};

struct Allocator {
    AllocatorVtable* vtable;
};

extern Object hkContainerHeapAllocator_s_alloc;

struct LocalObject {
    void* data;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

void hknpMxContactSolver_destroyInjectors(hknpMxContactSolver* context, LocalObject* injectors, int numInjectors)
{
    (*reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc)).vtable->unk20(&hkContainerHeapAllocator_s_alloc, injectors->data, (uint32_t)(numInjectors * 0x8e0));

    uint64_t* words = (uint64_t*)injectors;
    for (int i = 0; i < numInjectors; ++i)
        words[i] = 0;
}
}   // namespace ns_hknpMxContactSolver_destroyInjectors

// @f4 0x1417aade0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:162
void hknpMxContactSolver_bindInjectors(uint64_t self,int64_t injectors,uint64_t *writers,int numInjectors)
{
  int64_t value1;
  uint64_t value2;
  int64_t value3;

  value3 = (int64_t)numInjectors;
  if (0 < numInjectors) {
    injectors = injectors - (int64_t)writers;
    do {
      value1 = *(int64_t *)(injectors + (int64_t)writers);
      value2 = *writers;
      writers = writers + 1;
      *(uint64_t *)(value1 + 0x810) = value2;
      *(uint64_t *)(value1 + 0x800) = 0;
      value3 = value3 + -1;
    } while (value3 != 0);
  }
  return;
}

// @f4 0x1417aae20  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:171
namespace ns_hknpMxContactSolver_flushInjectors {
struct hknpCsContactJacInjector
{
    struct __declspec(align(16)) Entry
    {
        hkUint32 m_key;
        hkUint32 m_jacobianState[3];
    };

    void removeFrontEntries(int count)
    {
        const int size = m_numEntries;
        Entry* source = m_entries;
        int i = 0;
        for (; i < count; ++i, ++source)
            source->m_key = 0;

        Entry* destination = m_entries;
        for (; i < size; ++i, ++destination, ++source)
            *destination = *source;
        m_numEntries = size - count;
    }

    Entry m_entries[128];
    int m_jacobianWriteIndex;
    int m_numEntries;
};

class hknpMxContactSolver
{
public:
    virtual void flushInjectors(hknpCsContactJacInjector** injectors, int numInjectors);
};

// src: PC_PDB_2019 0x1417aae20
void hknpMxContactSolver::flushInjectors(hknpCsContactJacInjector** injectors, int numInjectors)
{
    for (hkLong i = 0; i < numInjectors; ++i) {
        hknpCsContactJacInjector& injector = *injectors[i];
        if (injector.m_numEntries != 0)
            injector.removeFrontEntries(injector.m_numEntries);
    }
}
}   // namespace ns_hknpMxContactSolver_flushInjectors

// @f4 0x1417aaed0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:180
namespace ns_hknpMxContactSolver_initInjector {


struct hknpMxContactSolverSetup
{
    // Field names below are guesses; offsets come from the out-of-line copy of _init.
    struct BuildConfig
    {
        hkRotationf rotationA;
        hkRotationf rotationB;
        hkUint32 uiUnknown60;   // meaning unknown
        hkUint32 uiUnknown64;   // meaning unknown
        hkUint32 uiUnknown68;   // meaning unknown
        hkVector4f vectorUnknown70;   // meaning unknown
        hkVector4f vectorUnknown80;   // meaning unknown
        hkVector4f vectorUnknown90;   // meaning unknown

        __forceinline void _init(const hknpMotion* motionA, const hknpMotion* motionB)
        {
            uiUnknown60 = 0;
            hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionA->m_orientation, rotationA);
            hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionB->m_orientation, rotationB);
            uiUnknown64 = 1;
            uiUnknown68 = 0;
            vectorUnknown70.setZero();
            vectorUnknown90.setZero();
            vectorUnknown80.setZero();
        }
    };
};

struct hknpCsContactJacInjector
{
};

// Injector used by the Mx solver (name guessed; 0x8e0 bytes per createInjectors).
struct hknpMxContactJacInjector : public hknpCsContactJacInjector
{
    // A real buffer: flushInjectors walks these 16-byte entries up to the count at 0x804.
    hkVector4f entries[128];
    hkUint32 uiUnknown800;   // meaning unknown
    hkInt32 iEntryCount;     // name guessed
    hkUint64 uiUnknown808;   // meaning unknown
    hkUint64 uiUnknown810;   // meaning unknown
    hkUint64 uiUnknown818;   // meaning unknown
    hkUint32 uiUnknown820;   // meaning unknown
    hkUint32 uiUnknown824;   // meaning unknown
    hkUint32 uiUnknown828;   // meaning unknown
    hkUint32 uiUnknown82C;   // meaning unknown
    hkUint64 uiUnknown830;   // meaning unknown
    hkUint64 uiUnknown838;   // meaning unknown
    hknpMxContactSolverSetup::BuildConfig config;
};

class hknpContactConstraintSolver
{
};

class hknpMxContactSolver : public hknpContactConstraintSolver
{
public:
    virtual void initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA, const hknpBody* bodyA,
                              const hknpMotion* motionB, const hknpBody* bodyB);
};

// src: PC_PDB_2019 0x1417aaed0
void hknpMxContactSolver::initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA,
                                       const hknpBody* bodyA, const hknpMotion* motionB, const hknpBody* bodyB)
{
    hknpMxContactJacInjector* mxInjector = static_cast<hknpMxContactJacInjector*>(injector);
    mxInjector->config._init(motionA, motionB);
    mxInjector->uiUnknown820 = 0;
}
}   // namespace ns_hknpMxContactSolver_initInjector

// @f4 0x1417ab030  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:187
namespace ns_hknpMxContactSolver_setMergeFriction {
class hknpMxContactSolver;
struct Object;

struct Object
{
    uint8_t pad0[0x8a0];
    int m8a0; // +0x8a0
};


void hknpMxContactSolver_setMergeFriction(hknpMxContactSolver* apArg1, Object* injector, unsigned int mergeFriction)
{
    injector->m8a0 = mergeFriction;
}
}   // namespace ns_hknpMxContactSolver_setMergeFriction

// @f4 0x1417ac6d0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:227
// src: PC_PDB_2019 0x1417ac6d0
// hknpMxContactSolver, virtual function slot 14 (RTTI): forwards the two
// solver constants to the shared setup helper.


extern "C" void hknpMxContactSolver_initConstants(void* self, float a, float b)
{
    hknpMxContactSolverSetup::initConstants(a, b);
}

// @f4 0x1417ac6f0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:232
namespace ns_hknpMxContactSolver_hintUsingSameBodies {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCsContactJacInjector
{
    uint8_t unknown000[0x800];
    uint32_t unknown800;
    uint8_t unknown804[0x4];
    uint32_t unknown808;
};

struct hknpMxContactSolver;

void hknpMxContactSolver_hintUsingSameBodies(hknpMxContactSolver* object, hknpCsContactJacInjector* injector)
{
    injector->unknown800 = injector->unknown808 + 1;
}
}   // namespace ns_hknpMxContactSolver_hintUsingSameBodies

// @f4 0x1417ac710  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:238
namespace ns_hknpMxContactSolver_resetHintUsingSameBodies {
class hknpMxContactSolver;
struct Object;

struct Object
{
    uint8_t pad0[0x800];
    int m800; // +0x800
};


void hknpMxContactSolver_resetHintUsingSameBodies(hknpMxContactSolver* apArg1, Object* injector)
{
    injector->m800 = 0;
}
}   // namespace ns_hknpMxContactSolver_resetHintUsingSameBodies

// @f4 0x1417ac730  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:279
namespace ns_hknpMxContactSolver_moveCrossGridRanges {
extern const uint8_t hknpSpaceSplitter_s_cellPairToLinkIdlookup[];


class hkBlockStreamBase {
public:
    class Range {
    public:
        __declspec(align(16)) uint8_t m_header[0x0c];
        int m_numElements;
        Range* m_next;
        uint8_t m_rest[0x38];

        bool isEmpty() const { return m_numElements == 0; }
    };

    class Reader {
    public:
        void setToRange(const Range* range);

        uint8_t m_state[0x08];
        const uint8_t* m_current;
        uint8_t m_rest[0x10];
    };

    class Writer {
    public:
        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= 0xfe0) {
                return m_currentBlock + 0x20 + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:

        uint8_t m_block[0x08];
        uint8_t* m_currentBlock;
        int m_currentByteLocation;
        int m_numElements;
    };
};

class hknpCsContactJacRange : public hkBlockStreamBase::Range {
};

class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    uint8_t m_solveStateInfo[8];
};

class hknpCsContactJacGrid {
public:
    hknpCsContactJacRange* m_entries;
};


class hknpMxContactSolver : public hknpContactConstraintSolver {
public:
    virtual void moveCrossGridRanges(hknpSimulationThreadContext* tc,
                                     const hkArrayBase<const hknpCsContactJacRange*>& crossGridJacobianRanges,
                                     hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid,
                                     hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid);
};

// src: PC_PDB_2019 0x1417ac730
void hknpMxContactSolver::moveCrossGridRanges(hknpSimulationThreadContext* tc,
                                              const hkArrayBase<const hknpCsContactJacRange*>& crossGridJacobianRanges,
                                              hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid,
                                              hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid)
{
    for (int i = 0; i < crossGridJacobianRanges.getSize(); i++) {
        const hknpCsContactJacRange* range = crossGridJacobianRanges[i];
        if (range->isEmpty()) {
            continue;
        }

        hkBlockStreamBase::Reader jacReader;
        jacReader.setToRange(range);

        const uint8_t* jac = jacReader.m_current;
        int linkA = jac[0x18];
        int linkB = jac[0x19];

        hknpCsContactJacWriter* jacWriter = fixedWriter;
        hknpCsContactJacGrid* jacGrid = fixedGrid;
        int linkIdx;
        if (linkA == 0xff) {
            linkIdx = linkB;
        } else if (linkB == 0xff) {
            linkIdx = linkA;
        } else {
            jacWriter = movingWriter;
            jacGrid = movingGrid;
            linkIdx = hknpSpaceSplitter_s_cellPairToLinkIdlookup[((linkB + 1) & 0xff) * 17 + ((linkA + 1) & 0xff)];
        }

        if (range->isEmpty()) {
            continue;
        }

        hknpCsContactJacRange& entry = jacGrid->m_entries[linkIdx];
        if (entry.isEmpty()) {
            entry = *range;
        } else {
            hknpCsContactJacRange* dst = static_cast<hknpCsContactJacRange*>(jacWriter->reserve(0x50));
            *dst = *range;
            if (entry.isEmpty()) {
                entry = *dst;
            } else {
                dst->m_next = entry.m_next;
                entry.m_next = dst;
            }
            jacWriter->m_currentByteLocation += 0x50;
            jacWriter->m_numElements++;
        }
    }
}
}   // namespace ns_hknpMxContactSolver_moveCrossGridRanges

// @f4 0x1417ac900  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:307
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMxContactSolver_copyCrossGridJacobians {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1417ac900); ported from Havok 2014 SDK Common/Base/Container/BlockStream/hkBlockStreamBaseRange.inl (Range::Range :31, Range::setStartPoint :44, LinkedRange::LinkedRange :103, appendPersistentRange :106), hkBlockStreamBaseIterators.inl (Reader::advanceAndAccessNext :30, Writer::advance :82, reserveBytes :112), hkBlockStream.inl (write16 :61), hkBlockStreamBaseRange.h:66 (HK_ALIGN16 on Range::m_startBlock); out-of-line callees Reader::setToRange/advanceToNewBlock, Writer::allocateAndAccessNewBlock, Range::setEndPoint declared only
// target: ?copyCrossGridJacobians@hknpMxContactSolver@@UEAAXPEAVhknpSimulationThreadContext@@AEBV?$hkArrayBase@PEBVRange@hkBlockStreamBase@@@@PEAVhknpCsContactJacWriter@@PEAVhknpCsContactJacGrid@@23@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactSolver.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Reader;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkIntSpaceUtil;
struct hknpBodyCinfo;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpCollisionFilter;
class hknpCommandGrid;
class hknpConstraintManager;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
class hknpInternalCommandProcessor;
class hknpMaterialLibrary;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
class hknpMotionPropertiesLibrary;
class hknpMxContactSolver;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
namespace hkBlockStreamBase {
	struct Block
	{
		unsigned char m_header[32];
		unsigned char m_data[4064];
	};
}
class hknpMxContactSolver : public hknpContactConstraintSolver
{
public:
	virtual void copyCrossGridJacobians(hknpSimulationThreadContext * tc, hkArrayBase<hkBlockStreamBase::Range const *> const & crossGridJacobianRanges, hknpCsContactJacWriter * fixedWriter, hknpCsContactJacGrid * fixedGrid, hknpCsContactJacWriter * movingWriter, hknpCsContactJacGrid * movingGrid);
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
namespace hkBlockStreamBase {
	class Range
	{
	public:
		__declspec(align(16)) hkBlockStreamBase::Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
		Range() : m_numElements(0) {}
		void setEndPoint(const hkBlockStreamBase::Writer* __restrict it);
		void setToRange(const hkBlockStreamBase::Range* range);
	};
}
namespace hkBlockStreamBase {
	class LinkedRange : public hkBlockStreamBase::Range
	{
	public:
		hkBlockStreamBase::LinkedRange* m_next;
		unsigned char pad_0018[0x8];
		LinkedRange() : hkBlockStreamBase::Range(), m_next(0) {}
	};
}
class hknpSimulationThreadContext
{
public:
	hkPadSpu<hknpWorld *> m_world;
	hkPadSpu<hknpBodyQuality const *> m_qualities;
	hkPadSpu<unsigned int> m_numQualities;
	hkPadSpu<hknpMaterial const *> m_materials;
	hkPadSpu<unsigned int> m_numMaterials;
	hkPadSpu<hknpMotionProperties const *> m_motionProperties;
	hkPadSpu<hknpModifierManager *> m_modifierManager;
	hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;
	hknpContactSolverType::Enum m_contactSolverType;
	unsigned char pad_0044[0xc];
	hknpInplaceTriangleShape m_triangleShapePrototype0;
	hknpInplaceTriangleShape m_triangleShapePrototype1;
	hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];
	hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;
	hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;
	hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;
	hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;
	hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;
	hkPadSpu<bool> m_useHeapMemoryForJacobians;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;
	hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;
	hknpCsContactJacInjector* m_jacInjectors[3];
	hkBlockStream<hkCommand> m_commandBlockStream;
	hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
	hkPadSpu<hknpCommandGrid *> m_commandGrid;
	hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
	int m_currentGridEntryDebug;
	unsigned char pad_03d4[0xc];
};
namespace hkBlockStreamBase {
	class Writer
	{
	public:
		hkBlockStreamBase::Stream* m_blockStream;
		hkBlockStreamBase::Block* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		hkThreadLocalBlockStreamAllocator* m_tlAllocator;
		hkBool m_finalized;
		int m_accessSize;
		void* reserveBytes(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			if (nextLocation <= 4064)
			{
				return m_currentBlock->m_data + m_currentByteLocation;
			}
			return allocateAndAccessNewBlock();
		}
		void advance(int numBytes)
		{
			int nextLocation = m_currentByteLocation + numBytes;
			int numElements = m_currentBlockNumElems + 1;
			m_currentByteLocation = nextLocation;
			m_currentBlockNumElems = numElements;
		}
	protected:
		void* allocateAndAccessNewBlock();
	};
}
namespace hkBlockStreamBase {
	class Reader
	{
	public:
		const hkBlockStreamBase::Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
		void setToRange(const hkBlockStreamBase::Range* range);
		const void* advanceAndAccessNext(int thisElemSize)
		{
			if (--m_numElementsToReadInThisBlock > 0)
			{
				m_currentByteLocation += thisElemSize;
				return m_currentByteLocation;
			}
			return advanceToNewBlock();
		}
	protected:
		const void* advanceToNewBlock();
	};
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
	class Writer;
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
	};
	class Reader;
	class Reader : public hkBlockStreamBase::Reader
	{
	public:
	};
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
	struct SolveStateInfo;
	struct SolveStateInfo
	{
		int totalBytes;
		int maxNumPoints;
		SolveStateInfo() { reset(); }
		void reset() { totalBytes = 0; maxNumPoints = 0; }
	};
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	unsigned char m_solverId;
	unsigned char pad_0021[0xf];
	hknpCsJacRange(unsigned char solverId) : m_solverId(solverId) {}
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
	hknpCsJacAndTempsRange(unsigned char solverId) : hknpCsJacRange(solverId) {}
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
	unsigned char pad_0048[0x8];
	hknpCsContactJacRange() : hknpCsJacAndTempsRange(0) {}
};
template<> class hknpGrid<hknpCsContactJacRange>
{
public:
	hkArray<hknpCsContactJacRange,hkContainerHeapAllocator> m_entries;
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader
{
public:
};
struct hknpManifoldCollisionCache;
namespace hknpContactJacobianTypes {
	struct HeaderData
	{
		unsigned int m_solverVelIdA;
		unsigned int m_solverVelIdB;
		unsigned int m_bodyIdA;
		unsigned int m_bodyIdB;
		unsigned int m_shapeKeyA;
		unsigned int m_shapeKeyB;
		unsigned char m_cellIndexA;
		unsigned char m_cellIndexB;
		unsigned char m_manifoldType;
		unsigned char m_isLinkFlipped;
		unsigned char m_numContactPoints;
		unsigned char m_frictionEnabled;
		unsigned char m_fractionOfClippedImpulseToApply;
		unsigned char m_padding[1];
		unsigned int m_enabledModifiers;
		float m_contactPointMinusComA_DotNormal;
		hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
	};
}
struct hknpManifoldCollisionCache
{
	unsigned char pad_0000[0x28];
	hkBlockStreamBase::Block* m_contactJacobianBlock;
	unsigned short m_contactJacobianOffset;
	unsigned char pad_0032[0x1e];
};
struct hknpMxContactJacobian1
{
	hknpContactJacobianTypes::HeaderData m_manifoldData[1];
	unsigned char pad_0030[0x120];
};
extern unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];

void hknpMxContactSolver::copyCrossGridJacobians(hknpSimulationThreadContext* tc, const hkArrayBase<hkBlockStreamBase::Range const *>& crossGridJacobianRanges, hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid, hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid)
{
    for (__int64 r = 0, numRanges = crossGridJacobianRanges.getSize(); r < numRanges; r++)
    {
        const hkBlockStreamBase::Range* range = crossGridJacobianRanges.begin()[r];
        if (range->m_numElements == 0)
            continue;
        hknpCsUint8Reader jacReader;
        jacReader.setToRange(range);
        const hknpMxContactJacobian1* jac = (const hknpMxContactJacobian1*)jacReader.m_currentByteLocation;
        while (jac)
        {
            const int cellIdxA = jac->m_manifoldData[0].m_cellIndexA;
            const int cellIdxB = jac->m_manifoldData[0].m_cellIndexB;
            hknpCsContactJacGrid* jacGrid = fixedGrid;
            hknpCsContactJacWriter* jacWriter = fixedWriter;
            int linkIdx;
            {
                if (cellIdxA == 0xff)
                {
                    linkIdx = cellIdxB;
                }
                else if (cellIdxB == 0xff)
                {
                    linkIdx = cellIdxA;
                }
                else
                {
                    jacWriter = movingWriter;
                    jacGrid = movingGrid;
                    linkIdx = hknpSpaceSplitter_s_cellPairToLinkIdlookup[(cellIdxB + 1) & 0xff][(cellIdxA + 1) & 0xff];
                }
            }
            hknpCsContactJacRange jacobianRange;
            {
                hkBlockStreamBase::Block* currentBlock = jacWriter->m_currentBlock;
                unsigned short startByteLocation = (unsigned short)jacWriter->m_currentByteLocation;
                unsigned short startBlockNumElements = (unsigned short)jacWriter->m_currentBlockNumElems;
                int numElements = -(jacWriter->m_blockStream->m_numTotalElements + jacWriter->m_currentBlockNumElems);
                jacobianRange.m_startBlock = currentBlock;
                jacobianRange.m_startByteLocation = startByteLocation;
                jacobianRange.m_startBlockNumElements = startBlockNumElements;
                jacobianRange.m_numElements = numElements;
            }
            jacWriter->m_solveStateInfo.reset();
            hknpManifoldCollisionCache* manifoldCache = jac->m_manifoldData[0].m_collisionCacheInMainMemory;
            void* dstCache = jacWriter->reserveBytes(0x150);
            hkString::memCpy16NonEmpty(dstCache, jac, 0x150 / 16);
            jacWriter->advance(0x150);
            if (manifoldCache)
            {
                hkBlockStreamBase::Block* block = jacWriter->m_currentBlock;
                unsigned __int64 offset = (unsigned __int64)((char*)dstCache - (char*)block);
                manifoldCache->m_contactJacobianBlock = block;
                manifoldCache->m_contactJacobianOffset = (unsigned short)offset;
            }
            jacobianRange.setEndPoint(jacWriter);
            jacobianRange.m_solveStateInfo = jacWriter->m_solveStateInfo;
            if (jacobianRange.m_numElements != 0)
            {
                hknpCsContactJacRange* entryRange = &jacGrid->m_entries[linkIdx];
                if (entryRange->m_numElements == 0)
                {
                    *entryRange = jacobianRange;
                }
                else
                {
                    hknpCsContactJacRange* presistentRange = (hknpCsContactJacRange*)jacWriter->reserveBytes(0x50);
                    *presistentRange = jacobianRange;
                    if (entryRange->m_numElements == 0)
                    {
                        *entryRange = *presistentRange;
                    }
                    else
                    {
                        presistentRange->m_next = entryRange->m_next;
                        entryRange->m_next = presistentRange;
                    }
                    jacWriter->advance(0x50);
                }
            }
            jac = (const hknpMxContactJacobian1*)jacReader.advanceAndAccessNext(0x150);
        }
    }
}
}   // namespace ns_hknpMxContactSolver_copyCrossGridJacobians
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417acc20  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:88
namespace ns_hknpMxContactSolver_allocateTemps {
class hkBlockStreamAllocator;

// src: Havok 2014.1.0 SDK
namespace hkBlockStreamBase
{
    class Block;
    struct Stream
    {
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    public:
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;

        void batchReserveAndAdvance(int numReservations, int numBytesPerReservation);
    };

    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;

        void setStartPoint(const Writer* __restrict writer)
        {
            Block* currentBlock = writer->m_currentBlock;
            unsigned short startByteLocation = static_cast<unsigned short>(writer->m_currentByteLocation);
            unsigned short startBlockNumElements = static_cast<unsigned short>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = currentBlock;
            m_startByteLocation = startByteLocation;
            m_startBlockNumElements = startBlockNumElements;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);
    };

    struct LinkedRange : Range
    {
        LinkedRange* m_next;
    };
}

// src: PC_PDB_2019 0x1417acc20
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    unsigned char m_solverId;
};

class hknpCsContactJacRange : public hknpCsJacRange
{
public:
    hkBlockStreamBase::Range m_tempRange;
};

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {};

class hknpMxContactSolver
{
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange,
                                          hknpCsUint8Writer** writers);
};

void hknpMxContactSolver_allocateTemps_Impl_allocateTemps(hknpCsContactJacRange*, hknpCsUint8Writer*);

// src: PC_PDB_2019 0x1417acc20
hknpCsJacRange* hknpMxContactSolver::allocateTemps(
    hknpCsJacRange* jacRange, hknpCsUint8Writer** writers)
{
    hknpCsUint8Writer* writer = writers[0];
    const unsigned char solverId = jacRange->m_solverId;
    hknpCsContactJacRange* range = static_cast<hknpCsContactJacRange*>(jacRange);
    auto allocator = &hknpMxContactSolver_allocateTemps_Impl_allocateTemps;
    do
    {
        if (allocator)
        {
            range->m_tempRange.setStartPoint(writer);

            writer->batchReserveAndAdvance(range->m_numElements, 16);
            range->m_tempRange.setEndPoint(writer);
        }
        range = static_cast<hknpCsContactJacRange*>(range->m_next);
    } while (range && range->m_solverId == solverId);
    return range;
}

}   // namespace ns_hknpMxContactSolver_allocateTemps

// @f4 0x1417b0100  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.cpp:92
namespace ns_hknpMxContactSolver_allocateTemps_Impl_allocateTemps {
// src: PC_PDB_2019 0x1417b0100
// hknpMxContactSolver::allocateTemps'::`2'::Impl::allocateTemps(jacobianRange, writer)


struct Base
{
	unsigned char m_auPad00[0x08];
	int           m_i8;           // +0x08
};

struct hknpCsUint8Writer
{
	Base* m_blockStream;     // +0x00
	void*           m_currentBlock;     // +0x08
	int             m_currentByteLocation;        // +0x10
	int             m_currentBlockNumElems;        // +0x14
};

struct Range
{
	void*          m_pData0;      // +0x00
	unsigned short m_u8;          // +0x08
	unsigned short m_uA;          // +0x0a
	int            m_iC;          // +0x0c
};

struct hknpCsContactJacRange
{
	unsigned char   m_auPad000[0x0c];
	int             m_numElements;         // +0x0c
	unsigned char   m_auPad010[0x20];
	Range m_tempsRange;    // +0x30
};

extern "C" void hkBlockStreamBase_Writer_batchReserveAndAdvance(hknpCsUint8Writer* apWriter, int aiValue, int aiCount);
extern "C" void hkBlockStreamBase_Range_setEndPoint(Range* apRange, const hknpCsUint8Writer* apWriter);

// The range head keeps only the low words of the writer's two 32-bit counters.
void hknpMxContactSolver_allocateTemps_Impl_allocateTemps(hknpCsContactJacRange* jacobianRange, hknpCsUint8Writer* writer)
{
	void* pData = writer->m_currentBlock;
	unsigned short uWord10 = (unsigned short)writer->m_currentByteLocation;
	unsigned short uWord14 = (unsigned short)writer->m_currentBlockNumElems;
	int iCount = -(writer->m_blockStream->m_i8 + writer->m_currentBlockNumElems);

	Range& tempsRange = jacobianRange->m_tempsRange;
	tempsRange.m_pData0 = pData;
	tempsRange.m_u8 = uWord10;
	tempsRange.m_uA = uWord14;
	tempsRange.m_iC = iCount;

	hkBlockStreamBase_Writer_batchReserveAndAdvance(writer, jacobianRange->m_numElements, 16);

	hkBlockStreamBase_Range_setEndPoint(&jacobianRange->m_tempsRange, writer);
}
}   // namespace ns_hknpMxContactSolver_allocateTemps_Impl_allocateTemps

// @f4 0x1417b0170  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.inl:291
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactSolverSetup.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
// src: PC_PDB_2019 0x1417b0170 (byte twin of 0x14191f7e0)
extern __declspec(align(16)) const hkUint32 hknpContactJacobianSetupLinearErrorRecoveryVelocity[4];
extern __declspec(align(16)) const hkUint32 hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg[4];

// src: PDB facts (Mathisto), local names; function name from the PDB line table (hknpmxcontactsolversetup.inl)
void hknpCalculateCorrectedDistances(const hkVector4f& velocities, const hkVector4f& distance, hkVector4f& distanceOffset,
                                     hkVector4f& prevFrameRhs, const hknpSolverInfo* solverInfo, int addToPrevFrameRhs)
{
    const hkVector4f& zero = hkVector4f::getConstant<HK_QUADREAL_0>();
    const hkVector4f unitScale = (const hkVector4f&)solverInfo->m_unitScale;
    const hkVector4f comp = (const hkVector4f&)solverInfo->m_deltaTime;
    hkVector4f secondOrderThreshold;
    secondOrderThreshold.setMul(unitScale, *(const hkVector4f*)&hknpContactJacobianSetupLinearErrorRecoveryVelocity);
    secondOrderThreshold.setMul(secondOrderThreshold, comp);
    hkVector4f RHS;
    hkVector4f linearRecoveryDist;
    if (addToPrevFrameRhs)
    {
        linearRecoveryDist.setMul(distanceOffset, *(const hkVector4f*)&hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        RHS.setMul(velocities, comp);
        RHS.setAdd(RHS, prevFrameRhs);
        linearRecoveryDist.setMin(linearRecoveryDist, secondOrderThreshold);
    }
    else
    {
        hkVector4f t;
        t.setMul(distance, *(const hkVector4f*)&hknpContactJacobianSetupExponentialErrorRecoveryVelocityNeg);
        RHS.setZero();
        t.setMin(t, secondOrderThreshold);
        linearRecoveryDist.setMax(zero, t);
    }
    RHS.setMin(RHS, zero);
    hkVector4f dist;
    dist.setSub(distance, distanceOffset);
    hkVector4f cur = distanceOffset;
    distanceOffset.setAdd(cur, linearRecoveryDist);
    hkVector4f thr;
    thr.setMul(linearRecoveryDist, hkVector4f::getConstant<HK_QUADREAL_2>());
    RHS.setSub(RHS, dist);
    dist.setSub(dist, linearRecoveryDist);
    thr.setAdd(thr, secondOrderThreshold);
    hkVector4f sel;
    sel.setSelect(thr.less(RHS), RHS, zero);
    distanceOffset.setSub(distanceOffset, sel);
    dist.setAdd(dist, sel);
    hkVector4f dm;
    dm.setSub(distance, linearRecoveryDist);
    distanceOffset.setMax(distanceOffset, dm);
    hkVector4f negEps;
    negEps.setNeg<4>(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    distanceOffset.setMin(distanceOffset, negEps);
    prevFrameRhs = dist;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417b02f0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.inl:370
// src: PC_PDB_2019 0x1417b02f0

// Q14: hknpContactSolverSetup_setRhsSubLastVelocity<4,1>; that name belongs to its twin 0x14191f8f0 (one name, one address).
void hknpContactSolverSetup_setRhsSubLastVelocity_4_1(
    const hkVector4f& linear0,
    const hkMxVectorf<4>& angular0,
    const hkMxVectorf<4>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkMxSinglef<4> aLast;
    aLast.setVector(mALastAngularVelocity);

    hkMxSinglef<4> bLast;
    bLast.setVector(mBLastAngularVelocity);

    hkMxVectorf<4> b;
    b.setMul(angular1, bLast);

    hkMxVectorf<4> c;
    c.setAddMul(b, angular0, aLast);

    hkVector4f vel;
    vel.setSub(mALastLinearVelocity, mBLastLinearVelocity);

    hkMxSinglef<4> v;
    v.setVector(vel);

    hkMxSinglef<4> l0;
    l0.setVector(linear0);

    c.addMul(v, l0);

    hkVector4f sc;
    c.horizontalAdd<3>(sc);
    updatedRhs.setAdd(sc, rhs);
}

// @f4 0x1417b0da0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.inl:508
namespace ns_hknpContactSolverFunctions_calcFrictionImpulse3_hknpMxContactSolver {
struct hknpSolverStep
{
    hkSimdFloat32 m_rhsFactor;          // 0x00
    hkSimdFloat32 m_frictionRhsFactor;  // 0x10
    uint32_t m_flags;                   // 0x20
};

template <int NumContactPoints> struct hknpMxContactJacobianBase;

struct hknpContactFrictionJacobian
{
    hkFloat32 m_frictionEffMass[3];                     // 0x00
    hkFloat32 m_frictionRadius[1];                      // 0x0c
    hkFloat32 m_frictionRhs[3];                         // 0x10
    hkFloat32 m_maxFrictionImpulse[1];                  // 0x1c
    hkHalf m_deltaFrictionRhs[3];                       // 0x20
    hkHalf m_padding;                                   // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];   // 0x30
    hkHalf m_friction0Ang01[8];                         // 0x40
    hkHalf m_friction1Ang01[8];                         // 0x50
    hkHalf m_frictionAngularAng01[8];                   // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0
};

namespace hknpContactSolverFunctions
{
    template <int Flags, typename Velocities>
    void calcFrictionImpulse3(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const Velocities& cp,
        hkVector4f& dvOut);

    // src: PC_PDB_2019 0x1417b0da0
    template <>
    void calcFrictionImpulse3<0, VelocitiesForContactPoints<1, 1> >(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const VelocitiesForContactPoints<1, 1>& cp,
        hkVector4f& dvOut)
    {
        hkVector4f friction0Ang0, friction0Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

        hkVector4f friction1Ang0, friction1Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

        hkVector4f vel2v, friction2Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &vel2v, &friction2Ang1);

        hkVector4f angularVelocityA = cp.m_angularVelocityA.getVector<0>();

        hkVector4f vel0v;
        vel0v.setMul(angularVelocityA, friction0Ang0);

        hkVector4f vel1v;
        vel1v.setMul(angularVelocityA, friction1Ang0);

        vel2v.setMul(vel2v, angularVelocityA);

        // Q14: unpack linear friction rows before body-B multiplies so MSVC keeps the 5-XMM frame and prologue schedule
        hkVector4f friction0Lin, friction1Lin;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &friction0Lin, &friction1Lin);

        // Q14: explicit setMul + add temporaries prevent MSVC from hoisting lin0 ahead of body-B friction0 and swapping vel1v's final addps
        hkVector4f angularVelocityB = cp.m_angularVelocityB.getVector<0>();
        hkVector4f b0;
        b0.setMul(angularVelocityB, friction0Ang1);
        vel0v.add(b0);

        hkVector4f b1;
        b1.setMul(angularVelocityB, friction1Ang1);
        vel1v.add(b1);

        hkVector4f b2;
        b2.setMul(angularVelocityB, friction2Ang1);
        vel2v.add(b2);

        hkVector4f c;
        c.setSub(cp.m_linearVelocityA.getVector<0>(), cp.m_linearVelocityB.getVector<0>());

        hkVector4f l0;
        l0.setMul(friction0Lin, c);
        vel0v.add(l0);

        hkVector4f l1;
        l1.setMul(friction1Lin, c);
        vel1v.add(l1);

        // HK_TRANSPOSE3f(vel0v, vel1v, vel2v)
        {
            const hkQuadFloat32 _tmp = _mm_unpacklo_ps(vel0v.m_quad, vel1v.m_quad);
            const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(vel0v.m_quad, vel1v.m_quad), vel2v.m_quad, 0xe4);
            vel0v.m_quad = _mm_movelh_ps(_tmp, vel2v.m_quad);
            vel1v.m_quad = _mm_shuffle_ps(_mm_movehl_ps(vel0v.m_quad, _tmp), vel2v.m_quad, 0xd4);
            vel2v.m_quad = _ctmp;
        }

        vel0v.add(vel1v);
        hkVector4f vel;
        vel.setAdd(vel2v, vel0v);

        hkVector4f frictionRhs;
        frictionRhs.load<4>(jac->m_frictionRhs);

        hkVector4f deltaFrictionRhs;
        deltaFrictionRhs.load<4>(jac->m_deltaFrictionRhs);

        frictionRhs.addMul(deltaFrictionRhs, solverStep.m_frictionRhsFactor);
        dvOut.setSub(frictionRhs, vel);
    }
}
}   // namespace ns_hknpContactSolverFunctions_calcFrictionImpulse3_hknpMxContactSolver

// @f4 0x1417b0ed0  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver.inl:566
namespace ns_hknpContactSolverFunctions_applyFrictionImpulse3_hknpMxContactSolver {

// src: PDB 1.10.155 (members, the size, 0x30)
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;
};

// src: PDB 1.10.155 (members, the size, 0x70)
struct hknpContactFrictionJacobian
{
	float m_frictionEffMass[3];
	float m_frictionRadius[1];
	float m_frictionRhs[3];
	float m_maxFrictionImpulse[1];
	hkHalf m_deltaFictionRhs[3];
	hkHalf m_padding;
	__declspec(align(16)) hkHalf m_friction01Lin0[8];
	hkHalf m_friction0Ang01[8];
	hkHalf m_friction1Ang01[8];
	hkHalf m_frictionAngularAng01[8];
};

template <int PointCount>
struct hknpMxContactJacobianBase;

// src: PDB 1.10.155 (members, the size of the 1, 1 instance, 0xb0)
template <int FirstPointCount, int SecondPointCount>
struct VelocitiesForContactPoints
{
	const hknpMxContactJacobianBase<1>* m_jac;
	int m_jacobianId;
	hknpContactSolverTemp* m_temps;
	hkMxVectorf<1> m_linear0;
	hkMxVectorf<1> m_linearVelocityA;
	hkMxVectorf<1> m_angularVelocityA;
	hkMxVectorf<1> m_invInertiaA;
	hkMxVectorf<1> m_linearVelocityB;
	hkMxVectorf<1> m_angularVelocityB;
	hkMxVectorf<1> m_invInertiaB;
	hkSimdFloat32 m_sumImpulses;
	hkSimdFloat32 m_sumImpulsesUnclipped;
};

// src: PDB 1.10.155 (the friction-impulse function template)
struct hknpContactSolverFunctions
{
	template <int FrictionIndex, class Velocities>
	static void applyFrictionImpulse3(const hknpContactFrictionJacobian* jac, const hknpSolverStep& solverStep, Velocities& cp, const hkVector4f& impulse, hknpContactSolverTemp* temps);
};

// src: PDB 1.10.155 0x1417b0ed0
template <>
void hknpContactSolverFunctions::applyFrictionImpulse3<0, VelocitiesForContactPoints<1, 1> >(const hknpContactFrictionJacobian* jac, const hknpSolverStep& solverStep, VelocitiesForContactPoints<1, 1>& cp, const hkVector4f& impulse, hknpContactSolverTemp* temps)
{
	hkVector4f lin0Lin0;
	hkVector4f lin1Lin0;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0Lin0, &lin1Lin0);

	hkVector4f friction0Ang0;
	hkVector4f friction0Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

	hkVector4f invInertiaA;
	invInertiaA = cp.m_invInertiaA.getVector<0>();
	hkVector4f invInertiaB;
	invInertiaB = cp.m_invInertiaB.getVector<0>();
	hkVector4f linearVelocityB;
	linearVelocityB = cp.m_linearVelocityB.getVector<0>();
	hkVector4f angularVelocityA;
	angularVelocityA = cp.m_angularVelocityA.getVector<0>();
	hkVector4f linearVelocityA;
	linearVelocityA = cp.m_linearVelocityA.getVector<0>();
	hkVector4f angularVelocityB;
	angularVelocityB = cp.m_angularVelocityB.getVector<0>();

	hkSimdFloat32 imp0;
	imp0 = impulse.getComponent<0>();

	friction0Ang0.mul(invInertiaA);

	hkVector4f lin0;
	lin0.setBroadcast<3>(invInertiaA);
	lin0.mul(lin0Lin0);
	lin0.mul(imp0);
	linearVelocityA.add(lin0);

	friction0Ang0.mul(imp0);
	angularVelocityA.add(friction0Ang0);

	friction0Ang1.mul(invInertiaB);

	hkVector4f lin1;
	lin1.setBroadcast<3>(invInertiaB);
	lin1.mul(lin0Lin0);
	lin1.mul(imp0);
	linearVelocityB.sub(lin1);

	friction0Ang1.mul(imp0);
	angularVelocityB.add(friction0Ang1);

	hkVector4f friction1Ang0;
	hkVector4f friction1Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

	hkSimdFloat32 imp1;
	imp1 = impulse.getComponent<1>();

	friction1Ang0.mul(invInertiaA);

	lin0.setBroadcast<3>(invInertiaA);
	lin0.mul(lin1Lin0);
	lin0.mul(imp1);
	linearVelocityA.add(lin0);

	friction1Ang0.mul(imp1);
	angularVelocityA.add(friction1Ang0);

	friction1Ang1.mul(invInertiaB);

	lin1.setBroadcast<3>(invInertiaB);
	lin1.mul(lin1Lin0);
	lin1.mul(imp1);
	linearVelocityB.sub(lin1);

	friction1Ang1.mul(imp1);
	angularVelocityB.add(friction1Ang1);

	hkVector4f friction2Ang0;
	hkVector4f friction2Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &friction2Ang0, &friction2Ang1);

	hkSimdFloat32 frictionRadius;
	frictionRadius.load<1>(jac->m_frictionRadius);

	hkSimdFloat32 imp2;
	imp2 = impulse.getComponent<2>();
	imp2.mul(frictionRadius);

	friction2Ang0.mul(invInertiaA);
	friction2Ang0.mul(imp2);
	angularVelocityA.add(friction2Ang0);

	friction2Ang1.mul(invInertiaB);
	friction2Ang1.mul(imp2);
	angularVelocityB.add(friction2Ang1);

	cp.m_linearVelocityA.setVector<0>(linearVelocityA);
	cp.m_angularVelocityA.setVector<0>(angularVelocityA);
	cp.m_linearVelocityB.setVector<0>(linearVelocityB);
	cp.m_angularVelocityB.setVector<0>(angularVelocityB);
}
}   // namespace ns_hknpContactSolverFunctions_applyFrictionImpulse3_hknpMxContactSolver

// @f4 0x1417b5320  Havok/physics/physics/dynamics/solver/hknpConstraintSolver.inl:65
namespace ns_hknpConstraintSolver_iterateSolveJacobians_hknpCsContactJacRange {
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
struct hknpSolverStep;
class hknpSolverVelocity;
struct hknpIdxRange;

class hknpCsJacRange
{
public:
    char pad00[0x10];
    hknpCsJacRange* m_next;         // 0x10
    char pad18[8];
    unsigned char m_solverId;       // 0x20
    char pad21[0x0f];
};

class hknpCsContactJacRange : public hknpCsJacRange {};

class hknpConstraintSolver
{
public:
    template <typename JacRange, typename Impl>
    static const hknpCsJacRange* iterateSolveJacobians(
        Impl impl,
        const hknpSimulationThreadContext& tl,
        const hknpSolverStepInfo& stepInfo,
        const hknpSolverStep& solverStep,
        const hknpCsJacRange* jacRange_,
        hknpSolverVelocity* solverVelA,
        hknpSolverVelocity* solverVelB,
        const hknpIdxRange& motionEntryA,
        const hknpIdxRange& motionEntryB);
};

// src: PC_PDB_2019 0x1417b5320
template <typename JacRange, typename Impl>
const hknpCsJacRange* hknpConstraintSolver::iterateSolveJacobians(
    Impl impl,
    const hknpSimulationThreadContext& tl,
    const hknpSolverStepInfo& stepInfo,
    const hknpSolverStep& solverStep,
    const hknpCsJacRange* jacRange_,
    hknpSolverVelocity* solverVelA,
    hknpSolverVelocity* solverVelB,
    const hknpIdxRange& motionEntryA,
    const hknpIdxRange& motionEntryB)
{
    const JacRange* jacRange = static_cast<const JacRange*>(jacRange_);
    unsigned char solverId = jacRange->m_solverId;
    do
    {
        if (impl)
            impl(tl, stepInfo, solverStep, jacRange, solverVelA, solverVelB, motionEntryA, motionEntryB);
        jacRange = static_cast<const JacRange*>(jacRange->m_next);
    } while (jacRange && jacRange->m_solverId == solverId);
    return jacRange;
}

typedef void (*SolveFn)(const hknpSimulationThreadContext&, const hknpSolverStepInfo&, const hknpSolverStep&,
    const hknpCsContactJacRange*, hknpSolverVelocity*, hknpSolverVelocity*, const hknpIdxRange&, const hknpIdxRange&);

template const hknpCsJacRange* hknpConstraintSolver::iterateSolveJacobians<hknpCsContactJacRange, SolveFn>(
    SolveFn, const hknpSimulationThreadContext&, const hknpSolverStepInfo&, const hknpSolverStep&,
    const hknpCsJacRange*, hknpSolverVelocity*, hknpSolverVelocity*, const hknpIdxRange&, const hknpIdxRange&);
}   // namespace ns_hknpConstraintSolver_iterateSolveJacobians_hknpCsContactJacRange

// @f4 0x1417b5750  Havok/common/base/math/vector/mx/hkmxvectorfutil.inl:1497
namespace hkMxVectorUtil
{
template <int M>
void rotateInverseDirection(const hkMxVectorf<4>& rotation, const hkMxVectorf<M>& direction, hkMxVectorf<M>& result);

// src: PC_PDB_2019 0x1417b5750
template <>
void rotateInverseDirection<3>(const hkMxVectorf<4>& rotation, const hkMxVectorf<3>& direction, hkMxVectorf<3>& result)
{
    hkMatrix3f matrix;
    matrix.setCols(rotation.m_vec.v[0], rotation.m_vec.v[1], rotation.m_vec.v[2]);
    hkMatrix3f inverse;
    inverse._setTranspose(matrix);
    hkVector4f in0, in1, in2;
    direction.getVector<0>(in0);
    direction.getVector<1>(in1);
    direction.getVector<2>(in2);
    result.m_vec.v[0]._setRotatedDir(inverse, in0);
    result.m_vec.v[1]._setRotatedDir(inverse, in1);
    result.m_vec.v[2]._setRotatedDir(inverse, in2);
}
}

// @f4 0x1417b7600  Havok/common/base/container/blockstream/hkblockstream.inl:59
namespace ns_hkBlockStream_Writer_write16_hknpMxContactJacobianBase_1 {
typedef __m128 hkQuadReal;

template <int N>
struct hknpMxContactJacobianBase
{
	unsigned char m_data[336];
};

struct hkBlockStreamBlock
{
	unsigned char m_header[0x20];
	unsigned char m_data[0xfe0];

	void* begin() { return m_data; }
};

class hkBlockStreamBase
{
public:
	enum
	{
		BLOCK_DATA_SIZE = 0xfe0
	};

	class Writer
	{
	protected:
		void* allocateAndAccessNewBlock();

	public:
		void* m_blockStream;
		hkBlockStreamBlock* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		unsigned char pad18[0x28 - 0x18];

		__forceinline void* reserve(int numBytes)
		{
			const int byteLocation = m_currentByteLocation;
			if (byteLocation + numBytes <= BLOCK_DATA_SIZE)
			{
				return static_cast<unsigned char*>(m_currentBlock->begin()) + byteLocation;
			}
			return allocateAndAccessNewBlock();
		}

		__forceinline void advance(int numBytes)
		{
			m_currentByteLocation += numBytes;
			m_currentBlockNumElems++;
		}
	};
};

namespace hkString
{
	__forceinline void memCpy16NonEmpty(void* dst, const void* src, int numQuads)
	{
		const hkQuadReal* s = static_cast<const hkQuadReal*>(src);
		hkQuadReal* d = static_cast<hkQuadReal*>(dst);
		do
		{
			*d++ = *s++;
		} while (--numQuads > 0);
	}
}

template <class T>
class hkBlockStream : public hkBlockStreamBase
{
public:
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
		template <class S>
		S* write16(const S* __restrict data, int numBytes);
	};
};

// src: PC_PDB_2019 0x1417b7600
template <class T>
template <class S>
S* hkBlockStream<T>::Writer::write16(const S* __restrict data, int numBytes)
{
	S* dstCache = static_cast<S*>(reserve(numBytes));
	hkString::memCpy16NonEmpty(dstCache, data, numBytes >> 4);
	advance(numBytes);
	return dstCache;
}

template hknpMxContactJacobianBase<1>* hkBlockStream<unsigned char>::Writer::write16<hknpMxContactJacobianBase<1> >(const hknpMxContactJacobianBase<1>* __restrict data, int numBytes);
}   // namespace ns_hkBlockStream_Writer_write16_hknpMxContactJacobianBase_1

// @f4 0x1417b7790  Havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpMxJacobianSorter.inl:184
namespace ns_hknpMxJacobianSorter_getJacobianLocation_hknpMxContactSolver {
struct hknpCsContactJacWriter {
    uint64_t m_blockStream;
    char* m_currentBlock;
    int32_t m_currentByteLocation;
    int32_t m_currentBlockNumElems;
};

struct hknpMxJacobianSorter {
    uint8_t unk000[0x810];
    hknpCsContactJacWriter* m_jacWriter;
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(hknpCsContactJacWriter* block);

int hknpMxJacobianSorter_getJacobianLocation_hknpMxContactSolver(hknpMxJacobianSorter* owner, unsigned int bodyIdsHashCode, void** jacOut, void** jacOnPpuOut)
{
    hknpCsContactJacWriter* block = owner->m_jacWriter;
    int32_t offset = block->m_currentByteLocation;
    void* jacobians;
    if (offset + 0x150 <= 0xfe0)
        jacobians = block->m_currentBlock + 0x20 + offset;
    else
        jacobians = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(block);

    *jacOut = jacobians;
    *jacOnPpuOut = jacobians;

    hknpCsContactJacWriter* block2 = owner->m_jacWriter;
    block2->m_currentByteLocation += 0x150;
    ++block2->m_currentBlockNumElems;
    return 0;
}
}   // namespace ns_hknpMxJacobianSorter_getJacobianLocation_hknpMxContactSolver

// @f4 0x1417b7800  Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolverSetup.inl:1013
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMxContactSolverSetup_BuildConfig_init {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpMxContactSolverSetup::BuildConfig::_init (0x1417b7800, 305 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?_init@BuildConfig@hknpMxContactSolverSetup@@QEAAXPEBVhknpMotion@@0@Z
// signature:  public: void __cdecl hknpMxContactSolverSetup::BuildConfig::_init(class hknpMotion const *,class hknpMotion const *)
// params:     hknpMotion const * motionA, hknpMotion const * motionB
// locals:     g_vectorfConstants  (names only: the PDB facts carry no local types)
// inlined:    _resetAvgPoint, convertQuaternionToRotation
// object:     hknpMxContactSolver.obj  (module hknpMxContactSolver.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactSolver.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:45
// types:      5 defined here, 3 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hknpMxContactSolverSetup;
// Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:20  (size 0x1)
class hknpMxContactSolverSetup
{
public:
    struct BuildConfig;
    // Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:45  (size 0xa0)
    struct BuildConfig
    {
        void _init(hknpMotion const * motionA, hknpMotion const * motionB);   // the target
        hkRotationf m_wRmotionA;   // 0x0
        hkRotationf m_wRmotionB;   // 0x30
        unsigned int m_mergeFriction;   // 0x60
        int m_numPoints;   // 0x64
        float m_previousImpulses;   // 0x68
        hkVector4f m_contactAvgPosition;   // 0x70
        hkVector4f m_contactAvgNormal;   // 0x80
        hkVector4f m_M2;   // 0x90
    };
};


extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1[4];
extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0[4];

inline void convertQuaternionToRotation(const hkQuaternionf& qi, hkRotationf& rotationOut)
{
    const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
    const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);
    hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, (((1) << 6) | ((0) << 4) | ((0) << 2) | ((1))));
    hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, (((2) << 6) | ((2) << 4) | ((1) << 2) | ((1))));
    tmp2 = _mm_mul_ps(tmp2, tmp3);
    hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, (((3) << 6) | ((3) << 4) | ((3) << 2) | ((2))));
    hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, (((0) << 6) | ((1) << 4) | ((2) << 2) | ((2))));
    tmp4 = _mm_mul_ps(tmp4, tmp5);
    hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);
    hkQuadFloat32 tmp6 = g_vectorfConstants[HK_QUADREAL_1000];
    tmp6 = _mm_sub_ss(tmp6, tmp1);
    tmp6 = _mm_sub_ss(tmp6, tmp2);
    tmp2 = _mm_xor_ps(tmp2, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
    tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1);
    tmp4 = _mm_add_ss(tmp4, g_vectorfConstants[HK_QUADREAL_1000]);
    tmp3 = _mm_sub_ps(tmp4, tmp2);
    rotationOut.setColumn<0>((const hkVector4f&)tmp3);
    tmp2 = _mm_move_ss(tmp2, tmp1);
    tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
    tmp4 = _mm_sub_ps(tmp4, tmp2);
    tmp4 = _mm_shuffle_ps(tmp4, tmp4, (((2) << 6) | ((3) << 4) | ((0) << 2) | ((1))));
    rotationOut.setColumn<1>((const hkVector4f&)tmp4);
    tmp3 = _mm_movehl_ps(tmp3, tmp4);
    tmp3 = _mm_shuffle_ps(tmp3, tmp6, (((2) << 6) | ((0) << 4) | ((3) << 2) | ((1))));
    rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

void hknpMxContactSolverSetup::BuildConfig::_init(hknpMotion const * motionA, hknpMotion const * motionB)
{
    m_mergeFriction = 0;
    convertQuaternionToRotation(motionA->m_orientation, m_wRmotionA);
    convertQuaternionToRotation(motionB->m_orientation, m_wRmotionB);
    m_numPoints = 1;
    m_previousImpulses = 0.0f;
    m_contactAvgPosition.setZero();
    m_M2.setZero();
    m_contactAvgNormal.setZero();
}
}   // namespace ns_hknpMxContactSolverSetup_BuildConfig_init
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417b7dc0  Havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpMxJacobianSorter.inl:157
namespace ns_hknpMxJacobianSorter_flushElementRange {
__declspec(align(16)) struct MxJacobianElement
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};

struct hknpMxJacobianSorter
{
    MxJacobianElement elements[128];
    int m_searchOffset;
    int m_numOpenElements;
    void flushElementRange(int startIndex, int numElementsToFlush);
};

// src: PC_PDB_2019 0x1417b7dc0
void hknpMxJacobianSorter::flushElementRange(int startIndex, int numElementsToFlush)
{
    int numElems = m_numOpenElements;
    if (numElementsToFlush == 0)
        return;

    int end = startIndex + numElementsToFlush;
    MxJacobianElement* first = &elements[startIndex];
    MxJacobianElement* s = first;
    int k = startIndex;
    for (; k < end; k++)
    {
        s->unk00 = 0;
        s++;
    }

    MxJacobianElement* dst = first;
    for (; k < numElems; k++)
    {
        *dst++ = *s++;
    }

    m_numOpenElements = numElems - numElementsToFlush;
}
}   // namespace ns_hknpMxJacobianSorter_flushElementRange

// @f4 0x1417b7e50  Havok/physics/physics/dynamics/world/modifiermanager/hknpModifierManager.inl:50
namespace ns_hknpModifierManager_getCombinedBodyFlagsSafe {
// src: PC_PDB_2019 0x1417b7e50

typedef struct { int m_value; } hknpCollisionFlags;

typedef struct { char pad[0x40]; int m_collisionFlags; } hknpBody;
typedef struct { char pad[0xc]; int m_flags; } hknpMaterial;

typedef struct {
    hknpBody const* m_body;
    void const* m_quality;
    void const* m_motion;
    void const* m_rootShape;
    hknpMaterial const* m_material;
    unsigned int m_shapeKey;
} hknpCdBodyBase;

class hknpModifierManager {
    char m_pad[0x5f0];
public:
    int m_globalBodyFlags;
    hknpCollisionFlags getCombinedBodyFlagsSafe(hknpCdBodyBase const& a, hknpCdBodyBase const& b) const;
};

static inline hknpCollisionFlags _getCombinedBodyFlags(hknpCdBodyBase const& a, hknpCdBodyBase const& b) {
    unsigned int f = (a.m_body ? a.m_body->m_collisionFlags : 0u)
                   | (b.m_body ? b.m_body->m_collisionFlags : 0u);
    hknpCollisionFlags r; r.m_value = (int)f; return r;
}
hknpCollisionFlags hknpModifierManager::getCombinedBodyFlagsSafe(hknpCdBodyBase const& cdBodyA, hknpCdBodyBase const& cdBodyB) const
{
    hknpCollisionFlags bf = _getCombinedBodyFlags(cdBodyA, cdBodyB);
    unsigned int matA = cdBodyA.m_material ? cdBodyA.m_material->m_flags : 0u;
    unsigned int matB = cdBodyB.m_material ? cdBodyB.m_material->m_flags : 0u;
    unsigned int combined = (unsigned int)m_globalBodyFlags | matA | matB | (unsigned int)bf.m_value;
    hknpCollisionFlags r; r.m_value = (int)combined; return r;
}
}   // namespace ns_hknpModifierManager_getCombinedBodyFlagsSafe

// @f4 0x1417b7f20  Havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpMxJacobianSorter.inl:27
namespace ns_hknpMxJacobianSorter_MxJacobianElement_initAndReserveEntry {
template <int N>
struct hknpMxContactJacobianBase;

struct hknpCsContactJacWriter
{
    uintptr_t m_stream;
    uint8_t* m_currentBlock;
    int32_t m_blockOffset;
    int32_t m_blockCount;
};

extern "C" void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(hknpCsContactJacWriter* writer);

struct hknpMxJacobianSorter
{
    struct MxJacobianElement
    {
        int32_t m_numJacUsed;
        uint32_t m_usedBodiesHashCode;
        hknpMxContactJacobianBase<1>* m_jacs;

        int initAndReserveEntry(uint32_t bodyIdsHashCode, int time, hknpCsContactJacWriter* __restrict jacWriter, hknpMxContactJacobianBase<1>** jacOut, hknpMxContactJacobianBase<1>** __restrict jacOnPpuOut);
    };
};

int hknpMxJacobianSorter::MxJacobianElement::initAndReserveEntry(uint32_t bodyIdsHashCode, int time, hknpCsContactJacWriter* __restrict jacWriter, hknpMxContactJacobianBase<1>** jacOut, hknpMxContactJacobianBase<1>** __restrict jacOnPpuOut)
{
    m_usedBodiesHashCode = bodyIdsHashCode;
    m_numJacUsed = 1;

    int32_t offset = jacWriter->m_blockOffset;
    hknpMxContactJacobianBase<1>* jacobians;

    if (offset + 0x150 <= 0xfe0)
    {
        jacobians = (hknpMxContactJacobianBase<1>*)(jacWriter->m_currentBlock + 0x20 + offset);
    }
    else
    {
        jacobians = (hknpMxContactJacobianBase<1>*)hkBlockStreamBase_Writer_allocateAndAccessNewBlock(jacWriter);
    }

    jacWriter->m_blockOffset += 0x150;
    jacWriter->m_blockCount++;

    *jacOut = jacobians;
    *jacOnPpuOut = jacobians;
    m_jacs = jacobians;

    return 0;
}
}   // namespace ns_hknpMxJacobianSorter_MxJacobianElement_initAndReserveEntry
