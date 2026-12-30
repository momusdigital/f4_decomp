// Functions of Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSetMxCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141f8d940  Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSetMx.cxx:16
// src: PC_PDB_2019 0x141f8d940

extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

	__forceinline void timerBegin(const char* nameAndCommand)
	{
		if (memoryAvailable())
		{
			TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
			h->m_commandAndMonitor = nameAndCommand;
			h->setTime();
			setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	__forceinline void timerEnd() { timerBegin("Et"); }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

template <typename T>
class hkLocalBuffer
{
public:
	__forceinline hkLocalBuffer(int n, const char* what = 0)
		: m_n(n)
	{
		m_p = hkAllocateStack<T>(n, what);
	}
	__forceinline ~hkLocalBuffer()
	{
		hkDeallocateStack<T>(m_p, m_n);
	}
	__forceinline T& operator[](int i) const { return m_p[i]; }
	__forceinline T* begin() const { return m_p; }

protected:
	T* m_p;
	int m_n;
};

template <typename BATCH>
struct hclMxBatchReaderCpu
{
	__forceinline hclMxBatchReaderCpu(const BATCH* batches)
		: m_batch(batches)
	{
	}

	__forceinline const BATCH& getNextBatch()
	{
		hkMath::forcePrefetch<256>(m_batch + 1);
		return *m_batch++;
	}

	const BATCH* m_batch;
};


class hclStretchLinkConstraintSetMx : public hclConstraintSet
{
public:
	struct Batch
	{
		hkReal m_restLengths[16];
		hkReal m_stiffnesses[16];
		hkUint16 m_particlesA[16];
		hkUint16 m_particlesB[16];
	};

	struct Single
	{
		hkReal m_restLength;
		hkReal m_stiffness;
		hkUint16 m_particleA;
		hkUint16 m_particleB;
	};

	hkArray<Batch> m_batches;
	hkArray<Single> m_singles;

private:
	template <typename BatchReader>
	void _solveBatches(hkVector4* positions, const hkSimdReal& constraintStiffness) const;
};

template <typename BatchReader>
void hclStretchLinkConstraintSetMx::_solveBatches(hkVector4* positions, const hkSimdReal& constraintStiffness) const
{
	BatchReader batchReader(m_batches.begin());
	const hkUint32 numBatches = m_batches.getSize();

	hkMonitorStream& mStream = hkMonitorStream::getInstance();
	mStream.timerBegin("TtBatched Stretch Links");

	{
		hkLocalBuffer<hkVector4> invLengths(16);
		hkLocalBuffer<hkVector4> lengths(16);

		for (hkUint32 b = 0; b < numBatches; b++)
		{
			const Batch& batch = batchReader.getNextBatch();

			for (hkUint32 i = 0; i < 4; i++)
			{
				const hkUint32 j = i * 4;
				hkMxVector<4> particlesA; particlesA.gather<sizeof(hkVector4)>(positions, &batch.m_particlesA[j]);
				hkMxVector<4> particlesB; particlesB.gather<sizeof(hkVector4)>(positions, &batch.m_particlesB[j]);
				hkMxVector<4> delta; delta.setSub(particlesB, particlesA);
				hkMxReal<4> lengthSquared; lengthSquared.setDot<3>(delta, delta);
				lengthSquared.storePacked(lengths[i]);
			}

			{
				hkMxVector<4> lengthsSquared; lengthsSquared.moveLoad(lengths.begin());
				hkMxVector<4> invLength; invLength.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lengthsSquared);
				invLength.moveStore(invLengths.begin());
			}

			for (hkUint32 i = 0; i < 4; i++)
			{
				const hkUint32 j = i * 4;
				hkMxVector<4> particlesA; particlesA.gather<sizeof(hkVector4)>(positions, &batch.m_particlesA[j]);
				hkMxVector<4> particlesB; particlesB.gather<sizeof(hkVector4)>(positions, &batch.m_particlesB[j]);
				hkMxVector<4> delta; delta.setSub(particlesB, particlesA);
				hkMxReal<4> invLength; invLength.setBroadcast(invLengths[i]);
				delta.mul(invLength);
				lengths[i].setMul(invLengths[i], lengths[i]);
				hkVector4 restLength; restLength.load<4>(&batch.m_restLengths[j]);
				hkVector4 stiffness; stiffness.load<4>(&batch.m_stiffnesses[j]);
				hkVector4 error; error.setSub(restLength, lengths[i]);
				error.setMin(error, hkVector4::getZero());
				stiffness.mul(constraintStiffness);
				error.mul(stiffness);
				hkMxReal<4> correction; correction.setBroadcast(error);
				hkMxVector<4> offset; offset.setMul(correction, delta);
				particlesB.add(offset);
				particlesB.scatter<sizeof(hkVector4)>(positions, &batch.m_particlesB[j]);
			}
		}
	}

	mStream.timerEnd();
}

template void hclStretchLinkConstraintSetMx::_solveBatches<hclMxBatchReaderCpu<hclStretchLinkConstraintSetMx::Batch> >(hkVector4* positions, const hkSimdReal& constraintStiffness) const;
