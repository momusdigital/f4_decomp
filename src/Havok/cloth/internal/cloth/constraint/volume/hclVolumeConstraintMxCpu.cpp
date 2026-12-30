// Functions of Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMxCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hclConstraintSet.h"
#include "types/hclClothInstance.h"
#include "enums/hclConstraintSetType.h"

// @f4 0x141f91200  Havok/common/base/math/vector/mx/hkmxvectorfutil.inl:788
struct Mat4 {
    __m128 rows[4];
};

// Multiplies four 3D row vectors by an affine 3x4 transform matrix.
// src: reasoned name
void MulTransform(const Mat4* lhs, const Mat4* rhs, Mat4* out) {
    __m128 c0 = lhs->rows[0];
    __m128 c1 = lhs->rows[1];
    __m128 c2 = lhs->rows[2];
    __m128 c3 = lhs->rows[3];
    __m128 r0 = rhs->rows[0];
    __m128 r1 = rhs->rows[1];
    __m128 r2 = rhs->rows[2];
    __m128 r3 = rhs->rows[3];

    out->rows[0] = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r0, r0, 0x00), c0), c3), _mm_mul_ps(_mm_shuffle_ps(r0, r0, 0x55), c1)), _mm_mul_ps(_mm_shuffle_ps(r0, r0, 0xaa), c2));
    out->rows[1] = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r1, r1, 0x00), c0), c3), _mm_mul_ps(_mm_shuffle_ps(r1, r1, 0x55), c1)), _mm_mul_ps(_mm_shuffle_ps(r1, r1, 0xaa), c2));
    out->rows[2] = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r2, r2, 0x00), c0), c3), _mm_mul_ps(_mm_shuffle_ps(r2, r2, 0x55), c1)), _mm_mul_ps(_mm_shuffle_ps(r2, r2, 0xaa), c2));
    out->rows[3] = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r3, r3, 0x00), c0), c3), _mm_mul_ps(_mm_shuffle_ps(r3, r3, 0x55), c1)), _mm_mul_ps(_mm_shuffle_ps(r3, r3, 0xaa), c2));
}

// @f4 0x141f91310  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMxCpu.cpp:28
namespace ns_hclVolumeConstraintMx_ctor_hclVolumeConstraintMxCpu {
extern void hclConstraintSet_ctor_hclConstraintSetType(void*, int);

struct hkArrayBase {
    void* data;
    int size;
    unsigned int cap;
    hkArrayBase() : data(0), size(0), cap(0x80000000u) {}
};

class __declspec(novtable) hclVolumeConstraint {
public:
    hclVolumeConstraint() { hclConstraintSet_ctor_hclConstraintSetType(this, HCL_CONSTRAINTSET_VOLUME_MX); }
    virtual void vfn0() {}
    char unk8[0x18];
};

class hclVolumeConstraintMx : public hclVolumeConstraint {
public:
    hclVolumeConstraintMx(int);
    virtual void vfn0();
    hkArrayBase a20;
    hkArrayBase a30;
    hkArrayBase a40;
    hkArrayBase a50;
};

hclVolumeConstraintMx::hclVolumeConstraintMx(int) {}
}   // namespace ns_hclVolumeConstraintMx_ctor_hclVolumeConstraintMxCpu

// @f4 0x141f91380  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMxCpu.cpp:42
namespace ns_hclVolumeConstraintMx_createInstanceData {
extern "C" void* imp_TlsGetValue;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" uint8_t hclVolumeConstraintMxInstanceData_vftable;
extern "C" __m128 g_vectorfConstants_29_m128_f32_0;
extern "C" __m128 g_vectorfConstants_30_m128_f32_0;
extern "C" __m128 g_vectorfConstants_31_m128_f32_0;

extern "C" void* hclVolumeConstraintMx_createInstanceData()
{
    void* tls = reinterpret_cast<void*(*)(uint32_t)>(imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    void* mgr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
    void* rax = reinterpret_cast<hkMemoryAllocator*>(mgr)->blockAlloc(0x80);
    if (rax != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 8) = 0xffff0001U;
        *reinterpret_cast<void**>(rax) = &hclVolumeConstraintMxInstanceData_vftable;
    }
    __m128 x0 = g_vectorfConstants_29_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x10) = x0;
    __m128 x1 = g_vectorfConstants_30_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x20) = x1;
    __m128 x2 = g_vectorfConstants_31_m128_f32_0;
    __m128 zero = _mm_setzero_ps();
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x30) = x2;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x40) = zero;
    __m128 x3 = g_vectorfConstants_29_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x50) = x3;
    __m128 x4 = g_vectorfConstants_30_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x60) = x4;
    __m128 x5 = g_vectorfConstants_31_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x70) = x5;
    return rax;
}
}   // namespace ns_hclVolumeConstraintMx_createInstanceData

// @f4 0x141f91410  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMxCpu.cpp:32
// A one-byte result returned through memory.
struct Result
{
    Result(uint8_t value) : value(value) {}

    uint8_t value;
};

struct Object
{
    Result hclVolumeConstraintMx_spuSupported();
};

// Always returns 1.
Result Object::hclVolumeConstraintMx_spuSupported()
{
    return Result(1);
}

// @f4 0x141f91420  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMxCpu.cpp:37
class hclVolumeConstraintMx;

unsigned int hclVolumeConstraintMx_spuElfsSupported(const hclVolumeConstraintMx*)
{
    return 0x1u;
}

// @f4 0x141f91430  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMxCpu.cpp:53
namespace ns_hclVolumeConstraintMx_apply {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;


class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    void timerBegin(const char* name)
    {
        TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        m_end = reinterpret_cast<char*>(h + 1);
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


class hkSimdFloat32
{
public:
    static hkSimdFloat32 fromFloat(float f)
    {
        hkSimdFloat32 s;
        s.m_real = _mm_set1_ps(f);
        return s;
    }

    __m128 m_real;
};


class hkTransformf
{
public:
    hkMatrix3f m_rotation;
    hkVector4f m_translation;
};

template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hclConstraintInstanceData
{
public:
    char pad00[0x10];
    hkTransformf m_frame;      // 10
    hkMatrix3f m_rotation;     // 50
};

struct hclConstraintInstanceEntry
{
    int m_index;
    hclConstraintInstanceData* m_data;
};

class hclSimClothInstance
{
public:
    char pad00[0x18];
    hkVector4f* m_particlePositions;  // 18
    char pad20[0xB0 - 0x20];
    hkArray<hclConstraintInstanceEntry> m_constraintData;  // B0
};


template <class T>
struct hclMxBatchReaderCpu
{
};

class hclVolumeConstraintMx
{
public:
    struct FrameBatchData;
    struct ApplyBatchData;
    struct FrameSingleData;
    struct ApplySingleData;

    virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int constraintIndex, float strength,
                       bool forceAll) const;

protected:
    template <class READER>
    void _calculateBatchesFramePosition(hkTransformf& frame, const hkVector4f* positions) const;
    void _calculateSinglesFramePosition(hkTransformf& frame, const hkVector4f* positions) const;
    template <class READER>
    void _calculateBatchesOptimalRigidTransform(const hkTransformf& frame, hkMatrix3f& optimal, const hkVector4f* positions) const;
    void _calculateSinglesOptimalRigidTransform(const hkTransformf& frame, hkMatrix3f& optimal, const hkVector4f* positions) const;
    void _extractFrameRotation(hkTransformf& frame, hkMatrix3f& optimal, hkMatrix3f& rotation) const;
    template <class READER>
    void _applyBatchesForces(const hkTransformf& frame, hkVector4f* positions, const hkSimdFloat32& strength) const;
    void _applySinglesForces(const hkTransformf& frame, hkVector4f* positions, const hkSimdFloat32& strength) const;

public:
    char pad08[0x20 - 0x08];
    hkArray<FrameBatchData> m_frameBatchDatas;    // 20
    hkArray<FrameSingleData> m_frameSingleDatas;  // 30
    hkArray<ApplyBatchData> m_applyBatchDatas;    // 40
    hkArray<ApplySingleData> m_applySingleDatas;  // 50
};

// src: PC_PDB_2019 0x141f91430
void hclVolumeConstraintMx::apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index,
                                  float constraintStiffness, bool preserveVelocity) const
{
    if (constraintStiffness > 0.0f) {
        hclConstraintInstanceData* instanceData = 0;
        for (int i = 0; i < simClothInstance->m_constraintData.getSize(); i++) {
            if (simClothInstance->m_constraintData.m_data[i].m_index == index) {
                instanceData = simClothInstance->m_constraintData.m_data[i].m_data;
                break;
            }
        }
        hkVector4f* positions = simClothInstance->m_particlePositions;
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable()) {
            mStream.timerBegin("TtVolume Constraints MX");
        }

        const hkBool doFrameSingles = m_frameSingleDatas.getSize() > 0;
        const hkBool doFrameBatches = m_frameBatchDatas.getSize() > 0;
        const hkBool doApplySingles = m_applySingleDatas.getSize() > 0;
        const hkBool doApplyBatches = m_applyBatchDatas.getSize() > 0;

        instanceData->m_frame.m_translation.setZero();
        if (doFrameBatches) {
            _calculateBatchesFramePosition<hclMxBatchReaderCpu<FrameBatchData> >(instanceData->m_frame, positions);
        }
        if (doFrameSingles) {
            _calculateSinglesFramePosition(instanceData->m_frame, positions);
        }
        hkMatrix3f optimalRigidTransform;
        optimalRigidTransform.setZero();
        if (doFrameBatches) {
            _calculateBatchesOptimalRigidTransform<hclMxBatchReaderCpu<FrameBatchData> >(instanceData->m_frame, optimalRigidTransform, positions);
        }
        if (doFrameSingles) {
            _calculateSinglesOptimalRigidTransform(instanceData->m_frame, optimalRigidTransform, positions);
        }
        _extractFrameRotation(instanceData->m_frame, optimalRigidTransform, instanceData->m_rotation);
        if (doApplyBatches) {
            _applyBatchesForces<hclMxBatchReaderCpu<ApplyBatchData> >(instanceData->m_frame, positions, hkSimdFloat32::fromFloat(constraintStiffness));
        }
        if (doApplySingles) {
            _applySinglesForces(instanceData->m_frame, positions, hkSimdFloat32::fromFloat(constraintStiffness));
        }
        if (mStream.memoryAvailable()) {
            mStream.timerBegin("Et");
        }
    }
}
}   // namespace ns_hclVolumeConstraintMx_apply

// @f4 0x141f91830  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMx.cxx:213
namespace ns_hclVolumeConstraintMx_applyBatchesForces {
template <typename T> struct hclMxBatchReaderCpu {
  const T *m_currentBatch;
  explicit hclMxBatchReaderCpu(const T *data) : m_currentBatch(data) {}
  const T &next() {
    hkMath::forcePrefetch<sizeof(T)>(m_currentBatch + 1);
    return *m_currentBatch++;
  }
};
class hclVolumeConstraintMx : public hclConstraintSet {
public:
  struct FrameBatchData;
  struct FrameSingleData;
  struct ApplyBatchData {
    hkVector4f m_frameVector[16];
    hkUint16 m_particleIndex[16];
    float m_stiffness[16];
  };
  hkArray<FrameBatchData> m_frameBatchDatas;
  hkArray<FrameSingleData> m_frameSingleDatas;
  hkArray<ApplyBatchData> m_applyBatchDatas;

protected:
  template <class Reader>
  void _applyBatchesForces(const hkTransformf &, hkVector4f *, const hkSimdFloat32 &) const;
};

// src: PC_PDB_2019 0x141f91830
template <>
void hclVolumeConstraintMx::_applyBatchesForces<
    hclMxBatchReaderCpu<hclVolumeConstraintMx::ApplyBatchData>>(
    const hkTransformf &instanceTransform, hkVector4f *positionsInOut,
    const hkSimdFloat32 &constraintStiffness) const {
  hclMxBatchReaderCpu<ApplyBatchData> reader(m_applyBatchDatas.begin());
  int count = m_applyBatchDatas.getSize();
  for (int block = 0; block != count; ++block) {
    const ApplyBatchData &batch = reader.next();
    const float *stiffness = batch.m_stiffness;
    const hkVector4f *frames = batch.m_frameVector;
    for (unsigned group = 0; group < 4; ++group, stiffness += 4, frames += 4) {
      hkMxVectorf<4> positions, frame, target, result;
      positions.gather<16>(positionsInOut, &batch.m_particleIndex[group * 4]);
      frame.load<4>(reinterpret_cast<const float *>(frames));
      hkVector4f strength;
      strength.load<4>(stiffness);
      strength.mul(constraintStiffness);
      hkMxVectorUtil::transformPosition(reinterpret_cast<const hkMxTransformf &>(instanceTransform),
                                        frame, target);
      hkMxRealf<4> weights;
      weights.setBroadcast(strength);
      target.sub(positions);
      target.mul(weights);
      result.setAdd(positions, target);
      result.scatter<sizeof(hkVector4f)>(positionsInOut, &batch.m_particleIndex[group * 4]);
    }
  }
}
}   // namespace ns_hclVolumeConstraintMx_applyBatchesForces

// @f4 0x141f91b00  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMx.cxx:17
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclVolumeConstraintMx_calculateBatchesFramePosition {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 hclMxBatchReaderCpu (size 8: only m_currentBatch)
template <class BATCH>
struct hclMxBatchReaderCpu
{
    hclMxBatchReaderCpu(const BATCH* batches) : m_currentBatch(batches) {}
    const BATCH* next()
    {
        hkMath::forcePrefetch<256>(m_currentBatch + 1);
        return m_currentBatch++;
    }

    const BATCH* m_currentBatch;
};

// src: PC_PDB_2019 (hclVolumeConstraintMx: hclConstraintSet base 0x20 bytes, m_frameBatchDatas at +0x20)
class hclVolumeConstraintMx
{
public:
    struct FrameBatchData
    {
        hkVector4f m_frameVector[16];
        hkUint16 m_particleIndex[16];
        hkVector4f m_weight[4];
    };

protected:
    template <class BATCHREADER>
    void _calculateBatchesFramePosition(hkTransformf& instanceTransform, const hkVector4f* positionsIn) const;

public:
    unsigned char m_constraintSet[0x20];
    hkArray<FrameBatchData> m_frameBatchDatas;
};

// src: PC_PDB_2019 0x141f91b00
template <class BATCHREADER>
void hclVolumeConstraintMx::_calculateBatchesFramePosition(hkTransformf& instanceTransform, const hkVector4f* positionsIn) const
{
    hkMxVector<4> sum;
    sum.setZero();
    const hkUint32 numBatches = m_frameBatchDatas.getSize();
    if (numBatches != 0)
    {
        BATCHREADER reader(m_frameBatchDatas.begin());
        for (hkUint32 b = 0; b < numBatches; ++b)
        {
            const FrameBatchData& batch = *reader.next();
            const hkUint16* particleIndices = batch.m_particleIndex;
            const hkVector4f* batchWeights = batch.m_weight;
            for (int i = 0; i < 4; ++i)
            {
                hkMxVector<4> positions;
                positions.gather<sizeof(hkVector4f)>(positionsIn, &particleIndices[i * 4]);
                hkMxReal<4> weights;
                weights.setBroadcast(batchWeights[i]);
                sum.addMul(weights, positions);
            }
        }
        hkVector4f s01; s01.setAdd(sum.getVector<0>(), sum.getVector<1>());
        hkVector4f s23; s23.setAdd(sum.getVector<2>(), sum.getVector<3>());
        hkVector4f result; result.setAdd(s01, s23);
        instanceTransform.setTranslation(result);
    }
    else
    {
        hkVector4f zero;
        zero.setZero();
        instanceTransform.setTranslation(zero);
    }
}

template void hclVolumeConstraintMx::_calculateBatchesFramePosition<hclMxBatchReaderCpu<hclVolumeConstraintMx::FrameBatchData> >(hkTransformf&, const hkVector4f*) const;
}   // namespace ns_hclVolumeConstraintMx_calculateBatchesFramePosition
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f91c30  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMx.cxx:66
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclVolumeConstraintMx_calculateBatchesOptimalRigidTransform {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 hclConstraintSet
// The enum's values are not needed for this existing-object operation.
enum hclConstraintSetType;

// src: PC_PDB_2019 hclMxBatchReaderCpu<hclVolumeConstraintMx::FrameBatchData>
template<class Batch> struct hclMxBatchReaderCpu
{
    const Batch* m_currentBatch;
};

// src: PC_PDB_2019 hclVolumeConstraintMx
class hclVolumeConstraintMx : public hclConstraintSet
{
public:
    // src: PC_PDB_2019 hclVolumeConstraintMx::FrameBatchData
    struct FrameBatchData
    {
        hkVector4f m_frameVector[16];
        hkUint16 m_particleIndex[16];
        hkReal m_weight[16];
    };
    struct FrameSingleData;
    struct ApplyBatchData;
    struct ApplySingleData;

    hkArray<FrameBatchData, hkContainerHeapAllocator> m_frameBatchDatas;
    hkArray<FrameSingleData, hkContainerHeapAllocator> m_frameSingleDatas;
    hkArray<ApplyBatchData, hkContainerHeapAllocator> m_applyBatchDatas;
    hkArray<ApplySingleData, hkContainerHeapAllocator> m_applySingleDatas;

protected:
    template<class Reader>
    void _calculateBatchesOptimalRigidTransform(const hkTransformf& instanceTransform,
        hkMatrix3f& rigidTransform, const hkVector4f* positionsIn) const;
};

// Add this batch's contribution to the output matrix.
void hkMatrix3f_add(hkMatrix3f* destination, const hkMatrix3f* contribution);

// src: PC_PDB_2019 0x141f91c30
template<>
void hclVolumeConstraintMx::_calculateBatchesOptimalRigidTransform<
    hclMxBatchReaderCpu<hclVolumeConstraintMx::FrameBatchData> >(
    const hkTransformf& instanceTransform, hkMatrix3f& rigidTransform,
    const hkVector4f* positionsIn) const
{
    hkVector4f columns[3];
    columns[0].setConstant<HK_QUADREAL_EPS>();
    columns[1].setConstant<HK_QUADREAL_EPS>();
    columns[2].setConstant<HK_QUADREAL_EPS>();
    hkMxVectorf<4> accumulatedX, accumulatedY, accumulatedZ;
    accumulatedX.setVector<0>(columns[0]);
    accumulatedX.setVector<1>(columns[0]);
    accumulatedX.setVector<2>(columns[0]);
    accumulatedX.setVector<3>(columns[0]);
    accumulatedY.setVector<0>(columns[1]);
    accumulatedY.setVector<1>(columns[1]);
    accumulatedY.setVector<2>(columns[1]);
    accumulatedY.setVector<3>(columns[1]);
    accumulatedZ.setVector<0>(columns[2]);
    accumulatedZ.setVector<1>(columns[2]);
    accumulatedZ.setVector<2>(columns[2]);
    accumulatedZ.setVector<3>(columns[2]);
    const hkMxSinglef<4> translation(instanceTransform.getTranslation());
    const int numBatches = m_frameBatchDatas.getSize();
    if (numBatches != 0) {
        hclMxBatchReaderCpu<FrameBatchData> reader;
        reader.m_currentBatch = m_frameBatchDatas.begin();
        for (hkUint32 batchIndex = 0; batchIndex < hkUint32(numBatches); batchIndex++) {
            hkMath::forcePrefetch<256>(reader.m_currentBatch + 1);
            const FrameBatchData& batch = *reader.m_currentBatch++;
            for (hkUint32 group = 0; group < 16; group += 4) {
                hkMxVectorf<4> frames, positions, frameX, frameY, frameZ, productX, productY, productZ;
                frames.load<4>((const hkFloat32*)(batch.m_frameVector + group));
                positions.gather<sizeof(hkVector4f)>(positionsIn, &batch.m_particleIndex[group]);
                positions.sub(translation);
                frameX.setScalarBroadcast<0>(frames);
                frameY.setScalarBroadcast<1>(frames);
                frameZ.setScalarBroadcast<2>(frames);
                productX = frameX;
                productX.mul(positions);
                productY = frameY;
                productY.mul(positions);
                productZ = frameZ;
                productZ.mul(positions);
                hkVector4f packedWeights;
                packedWeights.load<4>(&batch.m_weight[group]);
                hkMxRealf<4> weights(packedWeights);
                accumulatedX.addMul(weights, productX);
                accumulatedY.addMul(weights, productY);
                accumulatedZ.addMul(weights, productZ);
            }
        }
        hkVector4f xLow, xHigh, xSum;
        xLow.setAdd(accumulatedX.getVector<0>(), accumulatedX.getVector<1>());
        xHigh.setAdd(accumulatedX.getVector<2>(), accumulatedX.getVector<3>());
        xSum.setAdd(xLow, xHigh);
        hkVector4f yLow, yHigh, ySum;
        yLow.setAdd(accumulatedY.getVector<0>(), accumulatedY.getVector<1>());
        yHigh.setAdd(accumulatedY.getVector<2>(), accumulatedY.getVector<3>());
        ySum.setAdd(yLow, yHigh);
        hkVector4f zLow, zHigh, zSum;
        zLow.setAdd(accumulatedZ.getVector<0>(), accumulatedZ.getVector<1>());
        zHigh.setAdd(accumulatedZ.getVector<2>(), accumulatedZ.getVector<3>());
        zSum.setAdd(zLow, zHigh);
        columns[0] = xSum;
        columns[1] = ySum;
        columns[2] = zSum;
    }
    hkMatrix3f batchRigidTransform;
    batchRigidTransform.setCols(columns[0], columns[1], columns[2]);
    hkMatrix3f_add(&rigidTransform, &batchRigidTransform);
}

static_assert(sizeof(hclConstraintSet) == 32, "PDB constraint base");
static_assert(sizeof(hclVolumeConstraintMx::FrameBatchData) == 352, "PDB frame batch");
static_assert(sizeof(hclMxBatchReaderCpu<hclVolumeConstraintMx::FrameBatchData>) == 8,
    "PDB reader has one real pointer");
static_assert(sizeof(hclVolumeConstraintMx) == 96, "PDB volume constraint");
}   // namespace ns_hclVolumeConstraintMx_calculateBatchesOptimalRigidTransform
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f92110  Havok/common/base/math/vector/mx/hkmxvectorfutil.inl:950
// A 3x4 affine transform held as four SIMD rows: three axes and a translation.
struct SimdTransform
{
	__m128 axisX;        // 0x00
	__m128 axisY;        // 0x10
	__m128 axisZ;        // 0x20
	__m128 translation;  // 0x30
};

// Four SIMD points (x, y, z in the low lanes).
struct SimdPoints4
{
	__m128 point[4];
};

// Applies an affine transform to four packed points.
// src: reasoned name (applies an affine transform to four packed points)
void hkMxVectorUtil_transformPosition_4(const SimdTransform* transform, const SimdPoints4* in, SimdPoints4* out)
{
	__m128 axisX = transform->axisX;
	__m128 translation = transform->translation;
	__m128 axisY = transform->axisY;
	__m128 axisZ = transform->axisZ;
	__m128 p0 = in->point[0];
	__m128 p1 = in->point[1];
	__m128 p2 = in->point[2];
	__m128 p3 = in->point[3];
	__m128 x3 = _mm_shuffle_ps(p3, p3, 0x00);
	out->point[0] = _mm_add_ps(_mm_add_ps(_mm_add_ps(
		_mm_mul_ps(_mm_shuffle_ps(p0, p0, 0x00), axisX), translation),
		_mm_mul_ps(_mm_shuffle_ps(p0, p0, 0x55), axisY)),
		_mm_mul_ps(_mm_shuffle_ps(p0, p0, 0xaa), axisZ));
	out->point[1] = _mm_add_ps(_mm_add_ps(_mm_add_ps(
		_mm_mul_ps(_mm_shuffle_ps(p1, p1, 0x00), axisX), translation),
		_mm_mul_ps(_mm_shuffle_ps(p1, p1, 0x55), axisY)),
		_mm_mul_ps(_mm_shuffle_ps(p1, p1, 0xaa), axisZ));
	out->point[2] = _mm_add_ps(_mm_add_ps(_mm_add_ps(
		_mm_mul_ps(_mm_shuffle_ps(p2, p2, 0x00), axisX), translation),
		_mm_mul_ps(_mm_shuffle_ps(p2, p2, 0x55), axisY)),
		_mm_mul_ps(_mm_shuffle_ps(p2, p2, 0xaa), axisZ));
	out->point[3] = _mm_add_ps(_mm_add_ps(_mm_add_ps(
		_mm_mul_ps(x3, axisX), translation),
		_mm_mul_ps(_mm_shuffle_ps(p3, p3, 0x55), axisY)),
		_mm_mul_ps(_mm_shuffle_ps(p3, p3, 0xaa), axisZ));
}

// @f4 0x141f92360  Havok/cloth/cloth/constraint/volume/hclVolumeConstraintMx.h:28
namespace ns_hclVolumeConstraintMxInstanceData_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclVolumeConstraintMxInstanceData_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclVolumeConstraintMxInstanceData_operator_new

// @f4 0x141f92390  Havok/cloth/cloth/constraint/volume/hclVolumeConstraintMx.h:28
namespace ns_hclVolumeConstraintMxInstanceData_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclVolumeConstraintMxInstanceData_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclVolumeConstraintMxInstanceData_operator_delete

// @f4 0x141f923e0
namespace ns_hclVolumeConstraintMxInstanceData_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclVolumeConstraintMxInstanceData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclVolumeConstraintMxInstanceData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclVolumeConstraintMxInstanceData_scalar_deleting_dtor
