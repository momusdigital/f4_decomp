// Functions of Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSetMxCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "havok_base.h"
#include "shared/hclConstraintSet.h"
#include "types/hclClothInstance.h"
#include "enums/hclConstraintSetType.h"

// @f4 0x141f81780  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSetMxCpu.cpp:30
extern void* hclCompressibleLinkConstraintSetMx_vftable[]; // the class vtable (hcl link constraint set)

void hclConstraintSet_ctor_hclConstraintSetType(void* object, int type); // base constructor

// A Havok hkArray header: data, size, capacity with the 'not owned' bit.
struct LocalHkArray
{
    void*    data;     // 0x00
    int32_t  size;     // 0x08
    uint32_t capacity; // 0x0c

    void InitCapacityFirst()
    {
        capacity = 0x80000000;
        data = NULL;
        size = 0;
    }

    void Init()
    {
        data = NULL;
        size = 0;
        capacity = 0x80000000;
    }
};

// src: RTTI (Havok cloth link constraint set)
struct ConstraintSet
{
    ConstraintSet* hclCompressibleLinkConstraintSetMx_ctor(); // constructor

    void**       vtable; // 0x00
    uint8_t      unk08[0x18];
    LocalHkArray   links;  // 0x20
    LocalHkArray   extra;  // 0x30
};

ConstraintSet* ConstraintSet::hclCompressibleLinkConstraintSetMx_ctor()
{
    hclConstraintSet_ctor_hclConstraintSetType(this, HCL_CONSTRAINTSET_COMPRESSIBLE_LINK_MX);
    vtable = hclCompressibleLinkConstraintSetMx_vftable;
    links.InitCapacityFirst();
    extra.Init();
    return this;
}

// @f4 0x141f817d0  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSetMxCpu.cpp:34
unsigned char* hclCompressibleLinkConstraintSetMx_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f817e0  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSetMxCpu.cpp:39
class hclCompressibleLinkConstraintSetMx;

unsigned int hclCompressibleLinkConstraintSetMx_spuElfsSupported(const hclCompressibleLinkConstraintSetMx*)
{
    return 1u;
}

// @f4 0x141f817f0  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSetMxCpu.cpp:45
namespace ns_hclCompressibleLinkConstraintSetMx_apply {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];


class hkSimdFloat32 {
public:
    __m128 m_real;

    static hkSimdFloat32 fromFloat(float x) {
        hkSimdFloat32 r;
        r.m_real = _mm_set1_ps(x);
        return r;
    }
};

struct hkMonitorStream {
    struct TimerCommand {
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;

    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class T>
struct hclMxBatchReaderCpu {};


class hclSimClothInstance {
public:
    uint8_t pad00[0x18];
    hkVector4f* m_particlePositionsData;
};

class hclCompressibleLinkConstraintSetMx {
public:
    struct Batch {};

    virtual ~hclCompressibleLinkConstraintSetMx();
    virtual void apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <class BatchReader>
    void _solveBatches(hkVector4f* particlePositions, const hkSimdFloat32& stiffness) const;
    void _solveSingles(hkVector4f* particlePositions, const hkSimdFloat32& stiffness) const;
};

// src: PC_PDB_2019 0x141f817f0
void hclCompressibleLinkConstraintSetMx::apply(
    hclSimClothInstance* simClothInstance,
    hclClothInstance const* clothInstance,
    int index,
    float constraintStiffness,
    bool preserveVelocity) const
{
    (void)clothInstance;
    (void)index;
    (void)preserveVelocity;

    if (constraintStiffness > 0.0f) {
        hkVector4f* positions = simClothInstance->m_particlePositionsData;
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        if (stream.m_end < stream.m_capacityMinus16) {
            hkMonitorStream::TimerCommand* cmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            cmd->m_commandAndMonitor = "TtCompressible Links MX";
            cmd->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream.m_end = reinterpret_cast<char*>(cmd + 1);
        }

        _solveBatches<hclMxBatchReaderCpu<Batch> >(positions, hkSimdFloat32::fromFloat(constraintStiffness));
        _solveSingles(positions, hkSimdFloat32::fromFloat(constraintStiffness));

        if (stream.m_end < stream.m_capacityMinus16) {
            hkMonitorStream::TimerCommand* cmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            cmd->m_commandAndMonitor = str_Et;
            cmd->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream.m_end = reinterpret_cast<char*>(cmd + 1);
        }
    }
}
}   // namespace ns_hclCompressibleLinkConstraintSetMx_apply

// @f4 0x141f818f0  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSetMx.cxx:16
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclCompressibleLinkConstraintSetMx_solveBatches {
// src: PC_PDB_2019 0x141f818f0
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	struct Command { const char* m_commandAndText; };
	struct TimerCommand : public Command
	{
		hkUint32 m_time0;
		hkUint32 m_time1;
		__forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
	};
	static __forceinline hkMonitorStream& __cdecl getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
	__forceinline void timerBegin(const char* name)
	{
		if (m_end.val() < m_capacityMinus16.val())
		{
			TimerCommand* cmd = reinterpret_cast<TimerCommand*>(m_end.val());
			cmd->m_commandAndText = name;
			cmd->setTime();
			m_end = reinterpret_cast<char*>(cmd + 1);
		}
	}
	__forceinline void timerEnd()
	{
		if (m_end.val() < m_capacityMinus16.val())
		{
			TimerCommand* cmd = reinterpret_cast<TimerCommand*>(m_end.val());
			cmd->m_commandAndText = "Et";
			cmd->setTime();
			m_end = reinterpret_cast<char*>(cmd + 1);
		}
	}
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

template <typename BATCH>
struct hclMxBatchReaderCpu
{
	const BATCH* m_currentBatch;
	__forceinline hclMxBatchReaderCpu(const hkArray<BATCH>& batches) : m_currentBatch(batches.begin()) {}
	__forceinline const BATCH* getBatch()
	{
		hkMath::forcePrefetch<256>(m_currentBatch + 1);
		return m_currentBatch++;
	}
};


class hclCompressibleLinkConstraintSetMx : public hclConstraintSet
{
public:
	struct Batch
	{
		hkFloat32 m_restLengths[16];
		hkFloat32 m_compressionLengths[16];
		hkFloat32 m_stiffnessesA[16];
		hkFloat32 m_stiffnessesB[16];
		hkUint16 m_particlesA[16];
		hkUint16 m_particlesB[16];
	};
	struct Single { hkFloat32 m_restLength, m_compressionLength, m_stiffnessA, m_stiffnessB; hkUint16 m_particleA, m_particleB; };
	static const int BATCH_SIZE = 16;
	hkArray<Batch> m_batches;
	hkArray<Single> m_singles;
private:
	template <typename READER>
	void _solveBatches(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const;
};
template <typename READER>
void hclCompressibleLinkConstraintSetMx::_solveBatches(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const
{
	const unsigned int numBatches = m_batches.getSize();
	READER reader(m_batches);
	hkMonitorStream& stream = hkMonitorStream::getInstance();
	stream.timerBegin("TtBatched Compressible Links");
	hkVector4f* invLengths = hkAllocateStack<hkVector4f>(16);
	hkVector4f* sqrLengths = hkAllocateStack<hkVector4f>(16);
	for (unsigned int b = 0; b < numBatches; ++b)
	{
		const Batch* batch = reader.getBatch();
		for (int i = 0; i < 4; ++i)
		{
			const hkUint16* pA = &batch->m_particlesA[i * 4];
			const hkUint16* pB = &batch->m_particlesB[i * 4];
			hkMxVector<4> posA; posA.gather<sizeof(hkVector4f)>(positions, pA);
			hkMxVector<4> posB; posB.gather<sizeof(hkVector4f)>(positions, pB);
			hkMxVector<4> diff; diff.setSub(posB, posA);
			hkMxReal<4> sqrLen; diff.lengthSquared<3>(sqrLen);
			sqrLen.storePacked(sqrLengths[i]);
		}
		{
			hkMxVector<4> sqrLen; sqrLen.moveLoad(sqrLengths);
			sqrLen.setSqrtInverse(sqrLen); sqrLen.moveStore(invLengths);
		}
		hkVector4f* pSqr = sqrLengths;
		const hkVector4f* pInv = invLengths;
		for (unsigned int i = 0; i < 4; ++i, ++pSqr, ++pInv)
		{
			const hkUint16* pA = &batch->m_particlesA[i * 4];
			const hkUint16* pB = &batch->m_particlesB[i * 4];
			hkMxVector<4> posA; posA.gather<sizeof(hkVector4f)>(positions, pA);
			hkMxVector<4> posB; posB.gather<sizeof(hkVector4f)>(positions, pB);
			hkMxVector<4> diff; diff.setSub(posB, posA);
			hkMxReal<4> invLenMx; invLenMx.setBroadcast(pInv[0]);
			diff.mul(invLenMx);
			pSqr[0].mul(pInv[0]);
			const hkVector4f& len = pSqr[0];
			hkVector4f restLen; restLen.load<4>(&batch->m_restLengths[i * 4]);
			hkVector4f compLen; compLen.load<4>(&batch->m_compressionLengths[i * 4]);
			hkVector4f stiffA; stiffA.load<4>(&batch->m_stiffnessesA[i * 4]);
			hkVector4f stiffB; stiffB.load<4>(&batch->m_stiffnessesB[i * 4]);
			stiffA.mul(constraintStiffness);
			stiffB.mul(constraintStiffness);
			hkVector4f zero; zero.setZero();
			hkVector4f dRest; dRest.setSub(len, restLen);
			hkVector4f dComp; dComp.setSub(len, compLen);
			hkVector4f d; d.setSelect(len.greaterEqual(restLen), dRest, zero);
			d.setSelect(len.lessEqual(compLen), dComp, d);
			hkVector4f impA; impA.setMul(d, stiffA);
			hkVector4f impB; impB.setMul(d, stiffB);
			hkMxReal<4> impAMx; impAMx.setBroadcast(impA);
			hkMxReal<4> impBMx; impBMx.setBroadcast(impB);
			posA.addMul(impAMx, diff);
			posB.addMul(impBMx, diff);
			posA.scatter<sizeof(hkVector4f)>(positions, &batch->m_particlesA[i * 4]);
			posB.scatter<sizeof(hkVector4f)>(positions, &batch->m_particlesB[i * 4]);
		}
	}
	hkDeallocateStack<hkVector4f>(sqrLengths, 16);
	hkDeallocateStack<hkVector4f>(invLengths, 16);
	stream.timerEnd();
}
template void hclCompressibleLinkConstraintSetMx::_solveBatches<hclMxBatchReaderCpu<hclCompressibleLinkConstraintSetMx::Batch> >(hkVector4f*, const hkSimdFloat32&) const;
}   // namespace ns_hclCompressibleLinkConstraintSetMx_solveBatches
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
