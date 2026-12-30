// Functions of Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "enums/hclConstraintSetType.h"

// @f4 0x141f79880  Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSet.cpp:35
namespace ns_hclBendLinkConstraintSet_ctor {
void hclConstraintSet_ctor_hclConstraintSetType(void* self, uint32_t type);

extern const void* hclBendLinkConstraintSet_vftable[];

struct LinkArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    void Init()
    {
        data = 0;
        size = 0;
        capacityAndFlags = static_cast<int32_t>(0x80000000);
    }
};

// src: RTTI
class hclBendLinkConstraintSet
{
public:
    const void* const* vtable;
    uint32_t memSizeAndRefCount;
    uint32_t unk0C;
    const char* name;
    uint32_t type;
    LinkArray links;

    hclBendLinkConstraintSet* hclBendLinkConstraintSet_ctor();
};

// Constructs the set: base set of type 3, then an empty link array.
hclBendLinkConstraintSet* hclBendLinkConstraintSet::hclBendLinkConstraintSet_ctor()
{
    hclConstraintSet_ctor_hclConstraintSetType(this, HCL_CONSTRAINTSET_BEND_LINK);
    vtable = hclBendLinkConstraintSet_vftable;
    links.Init();
    return this;
}
}   // namespace ns_hclBendLinkConstraintSet_ctor

// @f4 0x141f798c0  Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSet.cpp:39
unsigned char* hclBendLinkConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f798d0  Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSet.cpp:45
class hclBendLinkConstraintSet;

unsigned int hclBendLinkConstraintSet_spuElfsSupported(const hclBendLinkConstraintSet*)
{
    return 0x1u;
}

// @f4 0x141f798e0  Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSet.cpp:119
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t   hkMonitorStream_m_instance;   // TLS slot of the thread's monitor stream
extern const char str_Et[]; // "Et" (end timer)
extern const char str_TtSolve_Bend_Links[];         // "TtSolve Bend Links"

// src: Havok (hkMonitorStream: current write position at 0x08, end at 0x18)
struct LocalHkMonitorStream
{
    uint64_t unk00;
    char*    current; // 0x08
    uint64_t unk10;
    char*    end;     // 0x18

    // HK_TIMER_BEGIN / HK_TIMER_END: writes a named timer marker with the low 32 bits of the time stamp.
    void Marker(const char* name)
    {
        if (current < end)
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(current);
            h->command = name;
            h->setTime();
            current = reinterpret_cast<char*>(h + 1);
        }
    }

    // src: Havok (hkMonitorStream::TimerCommand)
    struct TimerCommand
    {
        void setTime() { ticks = (uint32_t)__rdtsc(); }

        const char* command; // 0x00
        uint32_t    ticks;   // 0x08
        uint32_t    unk0C;
    };
};

struct hclBendLinkConstraintSet_apply_Setup
{
    uint8_t unk00[0x38];
    void*   links; // 0x38
};

// src: Havok (hclSimulateOperator-style input: setup at 0x10, buffers at 0x18)
struct hclBendLinkConstraintSet_apply_Input
{
    uint8_t              unk00[0x10];
    hclBendLinkConstraintSet_apply_Setup* setup;   // 0x10
    void*                buffers; // 0x18
};

void solveBendLinkBatch(int32_t count, void* buffers, void* links, void* constraints, const __m128& dt);

// src: Havok (hclBendLinkConstraintSet: the links at 0x20, their count at 0x28)
struct hclBendLinkConstraintSet_apply_BendLinks
{
    void hclBendLinkConstraintSet_apply(hclBendLinkConstraintSet_apply_Input* input, void*, void*, float dt);

    uint8_t unk00[0x20];
    void*   constraints; // 0x20
    int32_t count;       // 0x28
};

// Solves the bend links for the time step, inside a "TtSolve Bend Links" timer.
void hclBendLinkConstraintSet_apply_BendLinks::hclBendLinkConstraintSet_apply(hclBendLinkConstraintSet_apply_Input* input, void*, void*, float dt)
{
    if (dt > 0.0f)
    {
        void* buffers = input->buffers;
        void* links = input->setup->links;
        LocalHkMonitorStream& stream = *static_cast<LocalHkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        stream.Marker(str_TtSolve_Bend_Links);
        __m128 step = _mm_set1_ps(dt);
        solveBendLinkBatch(count, buffers, links, constraints, step);
        stream.Marker(str_Et);
    }
}
