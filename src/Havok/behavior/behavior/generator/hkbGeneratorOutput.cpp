// Functions of Havok/behavior/behavior/generator/hkbGeneratorOutput in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14187d7e0  Havok/behavior/behavior/generator/hkbGeneratorOutput.cpp:21
namespace ns_hkbGeneratorOutput_ctor {
struct AllocHeader;

struct hkbGeneratorOutput
{
    void* ptr;
    uint8_t flag;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint32_t hkbGeneratorOutputUtils_computeTrackBufferSizeBytes(int count, const uint32_t* desc);
AllocHeader* hkMemoryRouter_easyAlloc(void*,uint32_t);
void hkbGeneratorOutputUtils_initTracks(uint32_t handle, int count, const uint32_t* desc, void* ptr);

hkbGeneratorOutput* hkbGeneratorOutput_ctor(hkbGeneratorOutput* handle)
{
    handle->ptr = 0;
    handle->flag = 1;

    uint32_t trackInfos[3];
    trackInfos[0] = 0x300001;
    trackInfos[1] = 0x10100;
    trackInfos[2] = 0x1000030;

    uint32_t id = hkbGeneratorOutputUtils_computeTrackBufferSizeBytes(2, trackInfos);

    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* context = *(void**)((uint8_t*)tls + 0x58);
    void* result = hkMemoryRouter_easyAlloc(context, id & 0xfffffff0);

    handle->ptr = result;
    hkbGeneratorOutputUtils_initTracks(id, 2, trackInfos, result);

    return handle;
}
}   // namespace ns_hkbGeneratorOutput_ctor

// @f4 0x14187d870  Havok/behavior/behavior/generator/hkbGeneratorOutput.cpp:38
class hkBitField {
    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hkbGeneratorOutput {
public:
    struct OutputSetup {
        int m_numBones, m_numRagdollBones, m_numAttributes, m_numHands, m_numFloatSlots, m_numTracks;
        hkBitField m_enabledTracks;
    };
    struct Tracks;
    hkbGeneratorOutput(const OutputSetup& setup);

private:
    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbGeneratorOutputUtils {
public:
    struct TrackInfo {
        hkUint16 m_capacity, m_elementSizeBytes;
        hkUint8 m_flags, m_type;
    };
    static void initTrackInfos(int bones, int ragdollBones, int attributes, int hands, int floatSlots,
                               int numTracks, TrackInfo* infos, const hkBitField& enabled);
    static int computeTrackBufferSizeBytes(int numTracks, TrackInfo* infos);
    static void initTracks(int size, int numTracks, const TrackInfo* infos, hkbGeneratorOutput::Tracks* tracks);
};

// src: PC_PDB_2019 0x14187d870
hkbGeneratorOutput::hkbGeneratorOutput(const OutputSetup& setup) : m_deleteTracks(true)
{
    const int count = setup.m_numTracks;
    hkbGeneratorOutputUtils::TrackInfo* infos = hkAllocateStack<hkbGeneratorOutputUtils::TrackInfo>(count);
    hkbGeneratorOutputUtils::initTrackInfos(setup.m_numBones, setup.m_numRagdollBones, setup.m_numAttributes,
        setup.m_numHands, setup.m_numFloatSlots, setup.m_numTracks, infos, setup.m_enabledTracks);
    const int bytes = hkbGeneratorOutputUtils::computeTrackBufferSizeBytes(setup.m_numTracks, infos);
    m_tracks = static_cast<Tracks*>(hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), bytes & ~15));
    hkbGeneratorOutputUtils::initTracks(bytes, setup.m_numTracks, infos, m_tracks);
    hkDeallocateStack(infos, count);
}

// @f4 0x14187d9b0  Havok/behavior/behavior/generator/hkbGeneratorOutput.cpp:64
namespace ns_hkbGeneratorOutput_ctor_int {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Tracks {
    uint32_t m_masterHeader_m_numBytes;
};

struct hkbGeneratorOutput {
    Tracks* m_tracks;
    uint8_t m_deleteTracks;
};

Tracks* hkMemoryRouter_easyAlloc(void* allocator, uint32_t size);

hkbGeneratorOutput* hkbGeneratorOutput_ctor_int(hkbGeneratorOutput* handle, int trackBufferSizeBytes)
{
    handle->m_deleteTracks = 1;
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Tracks* allocation = hkMemoryRouter_easyAlloc(*(void**)((uint8_t*)tls + 0x58), trackBufferSizeBytes & 0xfffffff0);
    handle->m_tracks = allocation;
    allocation->m_masterHeader_m_numBytes = trackBufferSizeBytes;
    return handle;
}
}   // namespace ns_hkbGeneratorOutput_ctor_int

// @f4 0x14187da60  Havok/common/base/memory/router/hkMemoryRouter.h:288
namespace ns_hkAllocate_hkVector4f {
// src: PC_PDB_2019 0x14187da60

// The per-thread allocator index, the router and the allocator it hands out.
extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



struct hkThreadLocalAllocator
{
    unsigned char m_unk000[0x58];      // 0x00
    hkMemoryAllocator* m_allocator;    // 0x58
};


template <typename T>
T* hkAllocate(int numberOfObjects, int cl)
{
    hkThreadLocalAllocator* tls = (hkThreadLocalAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (T*)hkMemoryRouter::easyAlloc(*tls->m_allocator, numberOfObjects * (int)sizeof(T));
}

template hkVector4f* hkAllocate<hkVector4f>(int numberOfObjects, int alignment);
}   // namespace ns_hkAllocate_hkVector4f
