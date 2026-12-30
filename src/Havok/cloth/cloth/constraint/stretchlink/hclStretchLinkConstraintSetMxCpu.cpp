// Functions of Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSetMxCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "types/hclClothInstance.h"
#include "enums/hclConstraintSetType.h"

// @f4 0x141f8d7d0  Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSetMxCpu.cpp:30
extern void* hclStretchLinkConstraintSetMx_vftable[]; // the class vtable (hcl link constraint set)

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
    ConstraintSet* hclStretchLinkConstraintSetMx_ctor(); // constructor

    void**       vtable; // 0x00
    uint8_t      unk08[0x18];
    LocalHkArray   links;  // 0x20
    LocalHkArray   extra;  // 0x30
};

ConstraintSet* ConstraintSet::hclStretchLinkConstraintSetMx_ctor()
{
    hclConstraintSet_ctor_hclConstraintSetType(this, HCL_CONSTRAINTSET_STRETCH_LINK_MX);
    vtable = hclStretchLinkConstraintSetMx_vftable;
    links.InitCapacityFirst();
    extra.Init();
    return this;
}

// @f4 0x141f8d820  Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSetMxCpu.cpp:34
unsigned char* hclStretchLinkConstraintSetMx_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141f8d830  Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSetMxCpu.cpp:39
class hclStretchLinkConstraintSetMx;

unsigned int hclStretchLinkConstraintSetMx_spuElfsSupported(const hclStretchLinkConstraintSetMx*)
{
    return 1u;
}

// @f4 0x141f8d840  Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSetMxCpu.cpp:45
namespace ns_hclStretchLinkConstraintSetMx_apply {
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

class hclStretchLinkConstraintSetMx {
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
void hclStretchLinkConstraintSetMx::apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const {
    (void)clothInstance;
    (void)index;
    (void)preserveVelocity;

    if (constraintStiffness > 0.0f) {
        hkVector4f* positions = simClothInstance->m_particlePositions;
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        stream.timerBegin("TtStretch Links MX");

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
}   // namespace ns_hclStretchLinkConstraintSetMx_apply
