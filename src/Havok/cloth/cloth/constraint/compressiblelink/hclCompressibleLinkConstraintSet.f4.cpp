// Functions of Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f814d0  Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSet.cpp:91
// hclCompressibleLinkConstraintSet_apply: when the weight is above zero, runs one solver pass over a set of links (solveCompressibleLinkBatch) with the
// weight as a SIMD scalar, timed by a Havok monitor-stream timer block.
// Written after the Havok 2014.1.0 SDK headers (hkMonitorStream.h and .inl, hkThreadLocalData.h, hkSimdFloat32.h and
// Sse/hkSseSimdReal.inl), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes
// until include/ has them. The thread-local slot of the monitor stream is a placeholder global. The solver's own
// classes are private stand-ins with their fields named by offset.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h and .inl
class hkMonitorStream
{
public:
    static __forceinline hkMonitorStream* getInstancePtr();

    __forceinline char* getEnd() { return m_end; }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
    __forceinline bool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        __forceinline void setTime() { m_time0 = static_cast<uint32_t>(__rdtsc()); }

        uint32_t m_time0;
        uint32_t m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;   // hkMonitorStream__m_instance

hkMonitorStream* hkMonitorStream::getInstancePtr()
{
    return hkMonitorStream_m_instance.getData();
}

// HK_TIMER_INTERN: appends a timer command (command letter, "t", name) stamped with the time stamp counter, when the
// stream has room for it.
__forceinline void hkTimerIntern(hkMonitorStream& stream, const char* commandAndName)
{
    if (stream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = commandAndName;
        h->setTime();
        stream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}

// Ends the timer of a HK_TIME_CODE_BLOCK when it goes out of scope.
class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    __forceinline ~hkTimeFunctionHelper() { hkTimerIntern(*m_streamPtr, "Et"); }

    hkMonitorStream* m_streamPtr;
};


struct hclSimClothData
{
    uint8_t unknown00[0x38];
    void* m_particleDatas_m_data;
};

class hkVector4f;
struct hclSimClothInstance
{
    uint8_t unknown00[0x10];
    hclSimClothData* m_simClothData;
    hkVector4f* m_particlePositions_m_data;
};

void solveCompressibleLinkBatch(int32_t linkCount, void* positions, void* buffers, void* links, const hkSimdFloat32& weight);

struct hclCompressibleLinkConstraintSet
{
    void hclCompressibleLinkConstraintSet_apply(hclSimClothInstance* input, void* unused1, void* unused2, float weight);

    uint8_t unknown00[0x20];
    void* m_links_m_data;
    int32_t m_links_m_size;
};

void hclCompressibleLinkConstraintSet::hclCompressibleLinkConstraintSet_apply(hclSimClothInstance* simClothInstance, void* clothInstance, void* index, float constraintStiffness)
{
    if (constraintStiffness > 0.0f)
    {
        void* positions = simClothInstance->m_particlePositions_m_data;
        void* buffers = simClothInstance->m_simClothData->m_particleDatas_m_data;

        // HK_TIME_CODE_BLOCK(name, HK_NULL)
        hkMonitorStream* timerStream = hkMonitorStream::getInstancePtr();
        hkTimerIntern(*timerStream, "TtSolve Compressible Links");
        hkTimeFunctionHelper timer(timerStream);

        solveCompressibleLinkBatch(m_links_m_size, positions, buffers, m_links_m_data, constraintStiffness);
    }
}
