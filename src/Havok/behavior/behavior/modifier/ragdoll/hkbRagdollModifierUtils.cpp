// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbRagdollModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141fcd310  Havok/behavior/behavior/modifier/ragdoll/hkbRagdollModifierUtils.cpp:475
// Track headers follow the aligned master header in the same allocation.
class hkbGeneratorOutput
{
public:
    struct MasterHeader
    {
        int m_numBytes;
        int m_numTracks;
    };

    struct TrackHeader
    {
        enum { kDisabled = 0x10 };

        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSize;
        float m_onFraction;
        unsigned char m_flags;
        unsigned char m_type;
    };

    struct Tracks
    {
        __declspec(align(16)) MasterHeader m_masterHeader;

        TrackHeader* headers() { return reinterpret_cast<TrackHeader*>(this + 1); }
    };

    struct Track
    {
        TrackHeader* m_header;
        void* m_data;
    };

    Track getTrack(int trackId)
    {
        TrackHeader* header = &m_tracks->headers()[trackId];
        Track track = {header, reinterpret_cast<char*>(m_tracks) + header->m_dataOffset};
        return track;
    }

    Tracks* m_tracks;
    bool m_ownsTracks;
};

static_assert(sizeof(hkbGeneratorOutput) == 0x10, "Generator output size");
static_assert(sizeof(hkbGeneratorOutput::TrackHeader) == 0x10, "Generator track header size");
static_assert(sizeof(hkbGeneratorOutput::Tracks) == 0x10, "First track header offset");

class hkbRagdollModifierUtils
{
    static void setRealTrackData(hkbGeneratorOutput& output, int trackId, float value);
};

// src: PC_PDB_2019 0x141fcd310
void hkbRagdollModifierUtils::setRealTrackData(hkbGeneratorOutput& output, int trackId, float value)
{
    hkbGeneratorOutput::Tracks& tracks = *output.m_tracks;
    if (tracks.m_masterHeader.m_numTracks <= trackId ||
        (tracks.headers()[trackId].m_flags & hkbGeneratorOutput::TrackHeader::kDisabled))
        return;

    hkbGeneratorOutput::Track track = output.getTrack(trackId);
    if (track.m_header->m_capacity > 0)
    {
        *static_cast<float*>(track.m_data) = value;
        track.m_header->m_onFraction = 1.0f;
    }
}

// @f4 0x141fcd350  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
int hkMath_min2_int_int_hkbRagdollModifierUtils(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}

// @f4 0x141fcd360  Havok/common/base/types/hkBaseTypes.h:749
namespace ns_hkEnum_hkbGeneratorOutput_TrackTypes_signed_char_ctor {
struct Obj
{
    void* hkEnum_hkbGeneratorOutput_TrackTypes_signed_char_ctor();
};

void* Obj::hkEnum_hkbGeneratorOutput_TrackTypes_signed_char_ctor()
{
    return this;
}
}   // namespace ns_hkEnum_hkbGeneratorOutput_TrackTypes_signed_char_ctor

// @f4 0x141fcd370  Havok/common/base/types/hkBaseTypes.h:792
namespace ns_hkFlags_hkbGeneratorOutput_TrackFlags_signed_char_ctor {
struct Obj
{
    void* hkFlags_hkbGeneratorOutput_TrackFlags_signed_char_ctor();
};

void* Obj::hkFlags_hkbGeneratorOutput_TrackFlags_signed_char_ctor()
{
    return this;
}
}   // namespace ns_hkFlags_hkbGeneratorOutput_TrackFlags_signed_char_ctor

// @f4 0x141fcd380  Havok/common/base/container/pointermap/hkpointermap.h:120
void hkMapBase_ctor_uint64(void*);

void* hkPointerMap_int_int_hkContainerHeapAllocator_ctor(void* apArg1)
{
    hkMapBase_ctor_uint64(apArg1);
    return apArg1;
}

// @f4 0x141fcd3b0  Havok/behavior/behavior/modifier/ragdoll/hkbRagdollModifierUtils.cpp:97
void hkMapBase_ctor_uint64(void*);

void* hkbRealToIntMap_ctor(void* apArg1)
{
    hkMapBase_ctor_uint64(apArg1);
    return apArg1;
}

// @f4 0x141fcd3d0
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkbRealToIntMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141fcd460  Havok/behavior/behavior/modifier/ragdoll/hkbRagdollModifierUtils.cpp:113
// src: PC_PDB_2019 0x141fcd460
// hkbRealToIntMap::hasKey(float key)
// The bit pattern of the float key is used as the map's integer key.

class Dummy;

struct RealIntMapStorage
{
    void* m_table;
    int m_numElements;
    int m_fieldC;
};

extern "C" {
Dummy* hkMapBase_findKey_uint64(const RealIntMapStorage* map, unsigned __int64 key);
}

union FloatBits
{
    float f;
    int i;
};

class hkbRealToIntMap
{
public:
    bool hasKey(float key);
    RealIntMapStorage m_map;
};

bool hkbRealToIntMap::hasKey(float key)
{
    FloatBits u;
    u.f = key;
    return (int)(__int64)hkMapBase_findKey_uint64(&m_map, u.i) <= m_map.m_fieldC;
}
