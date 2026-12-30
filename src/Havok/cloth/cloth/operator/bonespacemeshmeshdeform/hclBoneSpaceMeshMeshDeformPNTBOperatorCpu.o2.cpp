// Functions of Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTBOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "shared/Member40_Object.h"
#include "types/hclBuffer.h"

// @f4 0x141eb6980  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTBOperatorCpu.cpp:15
extern "C" {
    extern void* hclBoneSpaceMeshMeshDeformPNTBOperator_vftable[];
    void __fastcall hclBoneSpaceMeshMeshDeformOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_operator_assign_char(void* dst, const char* s);
}

struct Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x88];
    Base(uint32_t id) { hclBoneSpaceMeshMeshDeformOperator_ctor(this, id); }
};

struct Mid : public Base {
    Mid(uint32_t id) : Base(id) {
        vtbl = hclBoneSpaceMeshMeshDeformPNTBOperator_vftable;
    }
};

struct LocalOp : public Mid {
    Arr a1;
    Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    LocalOp();
};

LocalOp::LocalOp() : Mid(0x1d) {
    hkStringPtr_operator_assign_char(nameSlot, "Bone-Space Mesh Mesh Deform Operator (PNTB)");
}

// @f4 0x141eb69f0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTBOperatorCpu.cpp:20
namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_dtor {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct Element0
{
    char data[0x400];
};

struct Element1
{
    char data[0x280];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

class hclOperator_hclBoneSpaceMeshMeshDeformOperator_dtor
{
public:
    virtual ~hclOperator_hclBoneSpaceMeshMeshDeformOperator_dtor() throw();
    char pad08[0x98 - 8];
};

class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclOperator_hclBoneSpaceMeshMeshDeformOperator_dtor
{
public:
    virtual ~hclBoneSpaceMeshMeshDeformPNTBOperator() throw();

    hkArray<Element1> arrayB;     // 0x98
    hkArray<Element0> arrayA;     // 0xa8
};

hclBoneSpaceMeshMeshDeformPNTBOperator::~hclBoneSpaceMeshMeshDeformPNTBOperator() throw()
{
    arrayA.clearAndDeallocate();
    arrayB.clearAndDeallocate();
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_dtor

// @f4 0x141eb6ab0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTBOperatorCpu.cpp:25
class hclBoneSpaceMeshMeshDeformPNTBOperator;

unsigned int hclBoneSpaceMeshMeshDeformPNTBOperator_spuElfsSupported(const hclBoneSpaceMeshMeshDeformPNTBOperator*)
{
    return 1u;
}

// @f4 0x141eb6ac0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTBOperatorCpu.cpp:30
void hclBoneSpaceMeshMeshDeformOperator_spuSupported(void*, void*);

void* hclBoneSpaceMeshMeshDeformPNTBOperator_spuSupported(void* apArg1, void* apArg2)
{
    hclBoneSpaceMeshMeshDeformOperator_spuSupported(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141eb6ae0  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTBOperatorCpu.cpp:105
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
	char pad28[0x18];
	Member40_Object k40;
};

void hclBufferUsageTracker_flagTrianglesRead(unsigned __int64, unsigned int);
void hclBufferUsageTracker_flagAllVerticesRead(unsigned __int64, unsigned int, unsigned int);
void hclBoneSpaceDeformer_flagVerticesWritten(void*, unsigned __int64, unsigned int, unsigned int);

void hclBoneSpaceMeshMeshDeformPNTBOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclBufferUsageTracker_flagTrianglesRead(auiArg1, apThis->u20);
	hclBufferUsageTracker_flagAllVerticesRead(auiArg1, apThis->u20, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 0);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 1);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 2);
	hclBoneSpaceDeformer_flagVerticesWritten(&apThis->k40, auiArg1, apThis->u24, 3);
}

// @f4 0x141eb6b80  Havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclBoneSpaceMeshMeshDeformPNTBOperatorCpu.cpp:46
namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_executeCpu {
extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char str_Et[];

struct TimerEntry
{
    const char* m_name;
    uint32_t m_time;
    uint32_t m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* __restrict m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timer_begin(TimerBuffer* __restrict tls, const char* name)
{
    TimerEntry* __restrict& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (uint32_t)stamp;
        current = current + 1;
    }
}

namespace hclBoneSpaceDeformer
{
    struct LocalBlockPNTB;
    struct LocalBlockUnpackedPNTB;
}

namespace hclNSBoneSpaceDeformer
{
    struct PackedBlockData;
    struct UnpackedBlockData;
    struct FloatComponent;
    struct SIMDComponent;
}


class hclBoneSpaceMeshMeshDeformOperator
{
    char m_baseData[152];

protected:
    template <class A, class B, class C, class D, class E, class F>
    void _executeCpu(A const*, hclBuffer const&, hclBuffer const&) const;
};

template <class T>
struct BlockArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};


class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclBoneSpaceMeshMeshDeformOperator
{
public:
    BlockArray<hclBoneSpaceDeformer::LocalBlockPNTB> m_localPNTBs;
    BlockArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB> m_localUnpackedPNTBs;

    void executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const;
};

// src: PC_PDB_2019 0x141eb6b80
void hclBoneSpaceMeshMeshDeformPNTBOperator::executeCpu(hclBuffer const& inputMesh, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    timer_begin(tls, "TtBone-Space Mesh Mesh Deform (PNTB)");

    unsigned int tangent = ((const char*)&bufferOut)[0x60];
    uint32_t normal = ((const char*)&bufferOut)[0x48];
    int component = ((const int8_t*)&bufferOut)[0x20];
    {
      unsigned int bitangent = ((const char*)&bufferOut)[0x78];
      tangent &= 1;
      normal &= 1;
      component &= 1;
      bitangent &= 1;
      component = (component << 12) + (normal << 8) + (tangent << 4) + bitangent;
    }

    if (m_localPNTBs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 4096:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1100:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1110:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1111u:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockPNTB,
                        hclNSBoneSpaceDeformer::PackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent>(
                m_localPNTBs.m_data, inputMesh, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1000:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1100:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1110:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::FloatComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        case 0x1111u:
            this->_executeCpu<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSBoneSpaceDeformer::UnpackedBlockData,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent,
                        hclNSBoneSpaceDeformer::SIMDComponent>(
                m_localUnpackedPNTBs.m_data, inputMesh, bufferOut);
            break;
        }
    }

    timer_begin(tls, str_Et);
}
}   // namespace ns_hclBoneSpaceMeshMeshDeformPNTBOperator_executeCpu
