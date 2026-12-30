// Functions of Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "enums/hclConstraintSetType.h"

// @f4 0x141f89e30  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
extern "C" {
    extern __m128 hkMath_hkSse_floatThree;
    extern __m128 hkMath_hkSse_floatHalf;
}

__m128 hkMath_quadReciprocalSquareRoot_hclStandardLinkConstraintSet(__m128 input)
{
    __m128 three = hkMath_hkSse_floatThree;
    __m128 half = hkMath_hkSse_floatHalf;

    __m128 rsqrt_val = _mm_rsqrt_ps(input);


    __m128 inv_input = _mm_mul_ps(input, rsqrt_val);
    inv_input = _mm_mul_ps(inv_input, rsqrt_val);


    __m128 diff = _mm_sub_ps(three, inv_input);


    __m128 scale = _mm_mul_ps(half, rsqrt_val);
    __m128 result = _mm_mul_ps(diff, scale);

    return result;
}

// @f4 0x141f89e60  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSet.cpp:27
namespace ns_hclStandardLinkConstraintSet_ctor {
struct hkArray { void* data; int size; int capacityAndFlags; void Init() { data = 0; size = 0; capacityAndFlags = 0x80000000; } };
void* hclConstraintSet_ctor_hclConstraintSetType(void*, int);
class hclStandardLinkConstraintSet {
public:
    virtual ~hclStandardLinkConstraintSet() {}
    char pad[0x18]; hkArray links;
    hclStandardLinkConstraintSet* hclStandardLinkConstraintSet_ctor();
};
hclStandardLinkConstraintSet* hclStandardLinkConstraintSet::hclStandardLinkConstraintSet_ctor() {
    hclConstraintSet_ctor_hclConstraintSetType(this, HCL_CONSTRAINTSET_STANDARD_LINK);
    this->hclStandardLinkConstraintSet::~hclStandardLinkConstraintSet();
    links.Init();
    return this;
}
}   // namespace ns_hclStandardLinkConstraintSet_ctor

// @f4 0x141f89ea0  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSet.cpp:31
unsigned char* hclStandardLinkConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f89eb0  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSet.cpp:36
class hclStandardLinkConstraintSet;

unsigned int hclStandardLinkConstraintSet_spuElfsSupported(const hclStandardLinkConstraintSet*)
{
    return 1u;
}

// @f4 0x141f89ec0  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSet.cpp:82
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMonitorStream_m_instance; // hkMonitorStream thread-local index
extern const char str_Et[];  // timer end marker

// Per-thread timer command stream.
struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time;
};

struct TtLinkSolverInput {
    void* unk00;
    void* unk08;
    char* stepInfo;
    void* links;
};

struct TtLinkSolver {
    char pad00[0x20];
    void* linkData;
    int numLinks;
};

void solveStandardLinkBatch_int_hkVector4f(int numLinks, void* links, void* bodies, void* linkData, const __m128* step);

static inline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* cmd = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        cmd->m_commandAndMonitor = name;
        cmd->m_time = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(cmd + 1);
    }
}

// src: STRING "TtSolve Links" (timer around the link solver step)
void TtLinkSolver_SolveLinks(TtLinkSolver* solver, TtLinkSolverInput* input, void* unused1, void* unused2, float stepSize)
{
    if (stepSize > 0.0f) {
        void* links = input->links;
        void* bodies = *reinterpret_cast<void**>(input->stepInfo + 0x38);
        hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
        TimerCommand(stream, "TtSolve Links");
        __m128 step = _mm_set1_ps(stepSize);
        solveStandardLinkBatch_int_hkVector4f(solver->numLinks, links, bodies, solver->linkData, &step);
        TimerCommand(stream, str_Et);
    }
}

// @f4 0x141f89fb0  Havok/cloth/cloth/constraint/standardlink/hclStandardLinkConstraintSet.cpp:44
class hclSimClothData
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };
};

struct hclStandardLinkData
{
    hkUint16 m_particleA;
    hkUint16 m_particleB;
    hkReal m_restLength;
    hkReal m_stiffness;
};

// Q14: Out-of-place direction with in-place length update keeps length/correction
// in xmm3 (lenInv's register) and direction in the copied register.
static inline hkSimdFloat32 normalizeLinkDelta3(hkVector4fParameter delta, hkVector4f& dirOut)
{
    hkSimdFloat32 len2 = delta.lengthSquared<3>();
    hkSimdFloat32 len = len2.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    dirOut.setMul(delta, len);
    len.mul(len2);
    return len;
}

// src: PC_PDB_2019 0x141f89fb0
void solveStandardLinkBatch(int batchSize, hkVector4f* positions, hclSimClothData::ParticleData const* datas, void const* linkData, hkSimdFloat32 const& constraintStiffness)
{
    const hclStandardLinkData* links = static_cast<const hclStandardLinkData*>(linkData);
    for (int i = 0; i < batchSize; ++i)
    {
        const hclStandardLinkData& link = links[i];
        int a = link.m_particleA;
        int b = link.m_particleB;

        hkVector4f delta;
        delta.setSub(positions[b], positions[a]);

        hkVector4f dir;
        hkSimdFloat32 len = normalizeLinkDelta3(delta, dir);

        hkSimdFloat32 restLen(link.m_restLength);
        hkSimdFloat32 stiff(link.m_stiffness);
        hkSimdFloat32 diff = (len - restLen) * stiff * constraintStiffness;
        dir.mul(diff);

        // Q14: Broadcast invMass into hkVector4f and multiply in place before add/sub
        // so register allocation places delta in xmm5 and dir/correction in xmm4.
        hkVector4f invMassA;
        invMassA.setAll(datas[a].m_invMass);
        hkVector4f invMassB;
        invMassB.setAll(datas[b].m_invMass);
        invMassA.mul(dir);
        invMassB.mul(dir);
        positions[a].add(invMassA);
        positions[b].sub(invMassB);
    }
}
