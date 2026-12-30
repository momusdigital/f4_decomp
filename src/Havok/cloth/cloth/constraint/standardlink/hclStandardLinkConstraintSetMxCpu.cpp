// Functions of Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSetMxCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hclConstraintSet.h"
#include "types/hclClothInstance.h"
#include "enums/hclConstraintSetType.h"

// @f4 0x141f8a140  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSetMxCpu.cpp:30
extern void* hclStandardLinkConstraintSetMx_vftable[]; // the class vtable (hcl link constraint set)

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
    ConstraintSet* hclStandardLinkConstraintSetMx_ctor(); // constructor

    void**       vtable; // 0x00
    uint8_t      unk08[0x18];
    LocalHkArray   links;  // 0x20
    LocalHkArray   extra;  // 0x30
};

ConstraintSet* ConstraintSet::hclStandardLinkConstraintSetMx_ctor()
{
    hclConstraintSet_ctor_hclConstraintSetType(this, HCL_CONSTRAINTSET_STANDARD_LINK_MX);
    vtable = hclStandardLinkConstraintSetMx_vftable;
    links.InitCapacityFirst();
    extra.Init();
    return this;
}

// @f4 0x141f8a190  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSetMxCpu.cpp:34
unsigned char* hclStandardLinkConstraintSetMx_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f8a1a0  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSetMxCpu.cpp:39
class hclStandardLinkConstraintSetMx;

unsigned int hclStandardLinkConstraintSetMx_spuElfsSupported(const hclStandardLinkConstraintSetMx*)
{
    return 0x1u;
}

// @f4 0x141f8a1b0  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSetMxCpu.cpp:45
namespace ns_hclStandardLinkConstraintSetMx_apply {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
    extern unsigned long hkMonitorStream_m_instance;
    extern const char str_Et[];
}

struct hkMonitorStream {
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    bool memoryAvailable() const {
        return m_end < m_capacityMinus16;
    }

    void timerBegin(const char* name) {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    void timerEnd() {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = str_Et;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

template <class T>
struct hclMxBatchReaderCpu {};


class hclSimClothInstance {
public:
    uint8_t pad00[0x18];
    hkVector4f* m_particlePositions;
};

class hclStandardLinkConstraintSetMx {
public:
    struct Batch {};
    struct Single {};

    virtual void apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <class T>
    void _solveBatches(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
    void _solveSingles(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
};

// src: PC_PDB_2019 0x141f79ca0
void hclStandardLinkConstraintSetMx::apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const {
    (void)clothInstance;
    (void)index;
    (void)preserveVelocity;

    if (constraintStiffness > 0.0f) {
        hkVector4f* positions = simClothInstance->m_particlePositions;
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        stream.timerBegin("TtStandard Links MX");

        __m128 s = _mm_set1_ps(constraintStiffness);
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveBatches<hclMxBatchReaderCpu<Batch> >(positions, stiffness);
        }
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveSingles(positions, stiffness);
        }

        stream.timerEnd();
    }
}
}   // namespace ns_hclStandardLinkConstraintSetMx_apply

// @f4 0x141f8a2b0  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSetMx.cxx:16
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclStandardLinkConstraintSetMx_solveBatches {
// src: PC_PDB_2019 0x141f8a2b0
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


class hclStandardLinkConstraintSetMx : public hclConstraintSet
{
public:
	struct Batch
	{
		hkFloat32 m_restLengths[16];
		hkFloat32 m_stiffnessesA[16];
		hkFloat32 m_stiffnessesB[16];
		hkUint16 m_particlesA[16];
		hkUint16 m_particlesB[16];
	};
	struct Single { hkFloat32 m_restLength, m_stiffnessA, m_stiffnessB; hkUint16 m_particleA, m_particleB; };
	static const int BATCH_SIZE = 16;
	hkArray<Batch> m_batches;
	hkArray<Single> m_singles;
private:
	template <typename READER>
	void _solveBatches(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const;
};
template <typename READER>
void hclStandardLinkConstraintSetMx::_solveBatches(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const
{
	const unsigned int numBatches = m_batches.getSize();
	READER reader(m_batches);
	hkMonitorStream& stream = hkMonitorStream::getInstance();
	stream.timerBegin("TtBatched Standard Links");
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
		for (unsigned int i = 0; i < 4; ++i, pInv++, pSqr++)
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
			hkVector4f stiffA; stiffA.load<4>(&batch->m_stiffnessesA[i * 4]);
			hkVector4f stiffB; stiffB.load<4>(&batch->m_stiffnessesB[i * 4]);
			hkVector4f restLen; restLen.load<4>(&batch->m_restLengths[i * 4]);
			stiffA.mul(constraintStiffness);
			stiffB.mul(constraintStiffness);
			hkVector4f d; d.setSub(len, restLen);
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
template void hclStandardLinkConstraintSetMx::_solveBatches<hclMxBatchReaderCpu<hclStandardLinkConstraintSetMx::Batch> >(hkVector4f*, const hkSimdFloat32&) const;
}   // namespace ns_hclStandardLinkConstraintSetMx_solveBatches
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
