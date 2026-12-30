// Functions of Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSetMxCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>
#include "shared/hclConstraintSet.h"
#include "havok_base.h"

// @f4 0x141f79da0  Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSetMx.cxx:16
// MATCH


extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static hkMonitorStream* getInstancePtr() { return (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance); }
    hkBool32 memoryAvailable() const { return m_end < m_capacityMinus16; }
    char* getEnd() const { return m_end; }
    void setEnd(char* end) { m_end = end; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

template <typename T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int n) : m_p(hkAllocateStack<T>(n)), m_size(n) {}
    ~hkLocalBuffer() { hkDeallocateStack<T>(m_p, m_size); }
    T& operator[](int i) { return m_p[i]; }
    T* begin() { return m_p; }

    T* m_p;
    int m_size;
};


template <typename BATCH>
class hclMxBatchReaderCpu
{
public:
    hclMxBatchReaderCpu(const BATCH* batches) : m_batch(batches) {}

    const BATCH& getNextBatch()
    {
        hkMath::forcePrefetch<256>(m_batch + 1);
        return *m_batch++;
    }

    const BATCH* m_batch;
};

class hclBendLinkConstraintSetMx : public hclConstraintSet
{
public:
    struct Batch
    {
        hkReal m_bendMinLengths[16];
        hkReal m_stretchMaxLengths[16];
        hkReal m_stretchStiffnesses[16];
        hkReal m_bendStiffnesses[16];
        hkReal m_invMassesA[16];
        hkReal m_invMassesB[16];
        hkUint16 m_particlesA[16];
        hkUint16 m_particlesB[16];
    };

    struct Single
    {
        hkReal m_bendMinLength;
        hkReal m_stretchMaxLength;
        hkReal m_stretchStiffness;
        hkReal m_bendStiffness;
        hkReal m_invMassA;
        hkReal m_invMassB;
        hkUint16 m_particleA;
        hkUint16 m_particleB;
    };

    hkArray<Batch, hkContainerHeapAllocator> m_batches;
    hkArray<Single, hkContainerHeapAllocator> m_singles;

private:
    template <typename BatchReader>
    void _solveBatches(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const;
};

// src: PC_PDB_2019 0x141f79da0
template <>
void hclBendLinkConstraintSetMx::_solveBatches<hclMxBatchReaderCpu<hclBendLinkConstraintSetMx::Batch> >(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const
{
    hclMxBatchReaderCpu<Batch> batchReader(m_batches.begin());
    hkVector4f zero; zero.setZero();
    // A dead float leaf sets c2's per-function float flag (FUNC+0xe4 & 0x80), which turns off
    // NColMdAdjustPriority's hoist of the top int global: the loop-1 index pointer is then coloured
    // after the index temporaries and lands in r10 as in the game.
    hkReal unusedFloat = 0.0f; (void)unusedFloat;
    const hkUint32 numBatches = m_batches.getSize();

    hkMonitorStream* mStream = hkMonitorStream::getInstancePtr();
    if (mStream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)mStream->getEnd();
        h->m_commandAndMonitor = "TtBatched Bend Links";
        h->setTime();
        mStream->setEnd(reinterpret_cast<char*>(h + 1));
    }
    {

    hkLocalBuffer<hkVector4f> invLengths(16);
    hkLocalBuffer<hkVector4f> lengthsSquared(16);

    for (hkUint32 b = 0; b < numBatches; b++)
    {
        const Batch& batch = batchReader.getNextBatch();

        for (int i = 0; i < 4; i++)
        {
            hkMxVectorf<4> particlesA; particlesA.gather<sizeof(hkVector4f)>(positions, &batch.m_particlesA[i * 4]);
            hkMxVectorf<4> particlesB; particlesB.gather<sizeof(hkVector4f)>(positions, &batch.m_particlesB[i * 4]);
            hkMxVectorf<4> delta; delta.setSub(particlesB, particlesA);
            hkMxRealf<4> lengthSquared; lengthSquared.setDot<3>(delta, delta);
            lengthSquared.storePacked(lengthsSquared[i]);
        }

        {
            hkMxVectorf<4> lengthSquared; lengthSquared.load<4>(reinterpret_cast<const hkReal*>(lengthsSquared.begin()));
            hkMxVectorf<4> invLength; invLength.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lengthSquared);
            invLength.store(reinterpret_cast<hkReal*>(invLengths.begin()));
        }

        for (hkUint32 i = 0; i < 4; i++)
        {
            hkMxVectorf<4> particlesA; particlesA.gather<sizeof(hkVector4f)>(positions, &batch.m_particlesA[i * 4]);
            hkMxVectorf<4> particlesB; particlesB.gather<sizeof(hkVector4f)>(positions, &batch.m_particlesB[i * 4]);
            hkMxVectorf<4> delta; delta.setSub(particlesB, particlesA);
            delta.mul(hkMxRealf<4>(invLengths[i]));

            hkVector4f invMassA; invMassA.load<4>(&batch.m_invMassesA[i * 4]);
            hkVector4f invMassB; invMassB.load<4>(&batch.m_invMassesB[i * 4]);

            hkVector4f length; length.setMul(lengthsSquared[i], invLengths[i]);
            hkVector4f bendMinLength; bendMinLength.load<4>(&batch.m_bendMinLengths[i * 4]);
            hkVector4f bend; bend.setSub(bendMinLength, length);
            bend.setMax(zero, bend);
            hkVector4f bendStiffness; bendStiffness.load<4>(&batch.m_bendStiffnesses[i * 4]);
            bend.mul(bendStiffness);
            hkVector4f stretchMaxLength; stretchMaxLength.load<4>(&batch.m_stretchMaxLengths[i * 4]);
            hkVector4f stretch; stretch.setSub(length, stretchMaxLength);
            stretch.setMax(zero, stretch);
            hkVector4f stretchStiffness; stretchStiffness.load<4>(&batch.m_stretchStiffnesses[i * 4]);
            stretch.mul(stretchStiffness);
            hkVector4f correction; correction.setSub(stretch, bend);
            correction.mul(constraintStiffness);
            delta.mul(hkMxRealf<4>(correction));

            hkMxVectorf<4> deltaA = delta;
            deltaA.mul(hkMxRealf<4>(invMassA));
            delta.mul(hkMxRealf<4>(invMassB));
            particlesA.add(deltaA);
            particlesB.sub(delta);
            particlesA.scatter<sizeof(hkVector4f)>(positions, &batch.m_particlesA[i * 4]);
            particlesB.scatter<sizeof(hkVector4f)>(positions, &batch.m_particlesB[i * 4]);
        }
    }
    }

    if (mStream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)mStream->getEnd();
        h->m_commandAndMonitor = "Et";
        h->setTime();
        mStream->setEnd(reinterpret_cast<char*>(h + 1));
    }
}

// @f4 0x141f7a800  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkMxVectorf_4_ctor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};


class hkLifoAllocator : public hkMemoryAllocator
{
public:
    struct Implementation;

    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 127) & ~127;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end)
        {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 127) & ~127;
        const int numBytesAligned = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && static_cast<char*>(p) + numBytesAligned == m_cur && m_firstNonLifoEnd != p)
        {
            m_cur = p;
        }
        else
        {
            slowBlockFree(p, numBytesAligned);
        }
    }

protected:
    void* allocateFromNewSlab(int nbytes);
    void slowBlockFree(void* p, int numBytes);

public:
    Implementation* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

// hkMemoryRouter::s_memoryRouter (the TLS slot of the thread's router)
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static __forceinline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

template<typename T>
__forceinline T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(n * int(sizeof(T))));
}

template<typename T>
__forceinline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, n * int(sizeof(T)));
}




template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    // Array whose first `capacity` elements live in the thread's lifo stack.
    // src: PC_PDB_2019 0x141f7a800
    hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template hkLocalArray<hkMxVectorf<4>>::hkLocalArray(int capacity);
}   // namespace ns_hkLocalArray_hkMxVectorf_4_ctor
