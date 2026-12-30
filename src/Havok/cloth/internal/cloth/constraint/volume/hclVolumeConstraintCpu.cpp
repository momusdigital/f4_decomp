// Functions of Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/hclConstraintSet.h"

// @f4 0x141f90d00  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintCpu.cpp:25
namespace ns_hclVolumeConstraint_ctor_hclVolumeConstraintCpu {
class hclConstraintSet;
void hclConstraintSet_ctor_hclConstraintSetType(hclConstraintSet* constraint, uint32_t type);

class __declspec(novtable) hclConstraintSet
{
public:
    explicit hclConstraintSet(uint32_t type) { hclConstraintSet_ctor_hclConstraintSetType(this, type); }
    virtual ~hclConstraintSet() {}

private:
    uint32_t referenceCountAndFlags;
    const char* name;
    uint32_t constraintType;
};

template <class T>
struct ConstraintArray
{
    T* data;
    int32_t size;
    uint32_t capacityAndFlags;

    ConstraintArray() : data(0), size(0), capacityAndFlags(0x80000000u) {}
};

struct VolumeParticle;
struct VolumeTriangle;

class hclVolumeConstraint : public hclConstraintSet
{
public:
    hclVolumeConstraint() : hclConstraintSet(6) {}
    virtual ~hclVolumeConstraint() {}

    hclVolumeConstraint* hclVolumeConstraint_ctor();

private:
    ConstraintArray<VolumeParticle> particles;
    ConstraintArray<VolumeTriangle> triangles;
};

hclVolumeConstraint* hclVolumeConstraint::hclVolumeConstraint_ctor()
{
    this->hclVolumeConstraint::hclVolumeConstraint();
    return this;
}
}   // namespace ns_hclVolumeConstraint_ctor_hclVolumeConstraintCpu

// @f4 0x141f90d50  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintCpu.cpp:29
namespace ns_hclVolumeConstraint_createInstanceData {
struct Object;
struct hkMemoryAllocator;
struct Object3;

struct Object
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual Object3* blockAlloc(int);
};

struct Object3
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
};


extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hclVolumeConstraintInstanceData_vftable[];
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

Object3* hclVolumeConstraint_createInstanceData()
{
    Object* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object3* result2 = result->m58->blockAlloc(0x80);
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m0 = hclVolumeConstraintInstanceData_vftable;
    }
    result2->m10 = g_vectorfConstants_29_m128_f32_0;
    result2->m20 = g_vectorfConstants_30_m128_f32_0;
    result2->m30 = g_vectorfConstants_31_m128_f32_0;
    result2->m40 = _mm_setzero_ps();
    result2->m50 = g_vectorfConstants_29_m128_f32_0;
    result2->m60 = g_vectorfConstants_30_m128_f32_0;
    result2->m70 = g_vectorfConstants_31_m128_f32_0;
    return result2;
}
}   // namespace ns_hclVolumeConstraint_createInstanceData

// @f4 0x141f90de0  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintCpu.cpp:39
struct Bool {
    char value;
    Bool(bool b) : value(b) {}
};

struct LocalHclVolumeConstraint {
    char unused0[0x28];
    int count;
    Bool hclVolumeConstraint_spuSupported() const;
};

// src: RTTI (slot 5 of hclVolumeConstraint's vtable); the function's name is not known. Answers (as a one-byte boolean
// returned by value) whether the constraint's 32-byte entries fit in 0x4000 bytes.
Bool LocalHclVolumeConstraint::hclVolumeConstraint_spuSupported() const
{
    return Bool(static_cast<uint64_t>(count) * 32 <= 0x4000);
}

// @f4 0x141f90e00  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintCpu.cpp:50
class hclVolumeConstraint;

unsigned int hclVolumeConstraint_spuElfsSupported(const hclVolumeConstraint*)
{
    return 1u;
}

// @f4 0x141f90e10  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintCpu.cpp:57
namespace ns_hclVolumeConstraint_apply {
extern unsigned long hkMonitorStream_m_instance; // Monitor stream TLS slot.
extern const char str_Et[]; // Monitor stream timer-end command.

class hkMonitorStream
{
public:
    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void addTimer(const char* command)
    {
        if (m_end < m_capacity) {
            TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
            timer->m_command = command;
            timer->m_time = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        unsigned int m_time;
        unsigned int m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacityEnd;
    char* m_capacity;
};

class hclClothInstance;

class hclSimClothInstance : public hkReferencedObject
{
public:
    hkReferencedObject* getConstraintInstanceData(int constraintIndex) const
    {
        for (int index = 0; index < m_constraintInstanceDatas.getSize(); ++index) {
            if (m_constraintInstanceDatas[index].m_constraintIndex == constraintIndex) {
                return m_constraintInstanceDatas[index].m_data.val();
            }
        }
        return 0;
    }

    hkVector4f* getParticlePositions()
    {
        return m_particlePositions;
    }

private:
    struct ConstraintInstanceData
    {
        int m_constraintIndex;
        hkRefPtr<hkReferencedObject> m_data;
    };

    unsigned char unknownSimClothData[8];
    hkVector4f* m_particlePositions;
    unsigned char unknownParticleData[0x90];
    hkArray<ConstraintInstanceData, hkContainerHeapAllocator> m_constraintInstanceDatas;
};

class hclVolumeConstraintInstanceData : public hkReferencedObject
{
public:
    hkTransformf m_frame;
    hkMatrix3f m_previousRotation;
};

class hclVolumeConstraint : public hkReferencedObject
{
public:
    virtual void apply(hclSimClothInstance* simCloth, const hclClothInstance* cloth, int constraintIndex,
        float timestep, bool preserveVelocity) const;

protected:
    void _calculateFramePosition(hkTransformf& frame, const hkVector4f* positions) const;
    void _calculateFrameRotation(hkTransformf& frame, hkMatrix3f& previousRotation, const hkVector4f* positions) const;
    void _applyForcesCpu(const hkTransformf& frame, hkVector4f* positions, const hkSimdFloat32& timestep) const;
};

// src: PC_PDB_2019 0x141f90e10
void hclVolumeConstraint::apply(hclSimClothInstance* simClothInstance, const hclClothInstance*, int index,
    float constraintStiffness, bool) const
{
    if (constraintStiffness > 0.0f) {
        hclVolumeConstraintInstanceData* data = static_cast<hclVolumeConstraintInstanceData*>(
            simClothInstance->getConstraintInstanceData(index));
        hkMonitorStream* monitor = hkMonitorStream::getInstancePtr();
        monitor->addTimer("TtVolume Constraints");

        _calculateFramePosition(data->m_frame, simClothInstance->getParticlePositions());
        _calculateFrameRotation(data->m_frame, data->m_previousRotation, simClothInstance->getParticlePositions());
        _applyForcesCpu(data->m_frame, simClothInstance->getParticlePositions(), hkSimdFloat32::convert(_mm_set1_ps(constraintStiffness)));

        monitor->addTimer(str_Et);
    }
}
}   // namespace ns_hclVolumeConstraint_apply

// @f4 0x141f90f60  Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintCpu.cpp:73
namespace ns_hclVolumeConstraint_applyForcesCpu {
// Havok Cloth: pulls particles towards their transformed volume-frame targets.
// Original source file: Havok/Cloth/Internal/Cloth/Constraint/Volume/hclVolumeConstraintCpu.cpp


// src: PC_PDB_2019
class hclVolumeConstraint : public hclConstraintSet
{
public:
	struct FrameData
	{
		hkVector4f m_frameVector;
		hkUint16 m_particleIndex;
		hkReal m_weight;
	};

	struct ApplyData
	{
		hkVector4f m_frameVector;
		hkUint16 m_particleIndex;
		hkReal m_stiffness;
	};

	hkArray<FrameData, hkContainerHeapAllocator> m_frameDatas;
	hkArray<ApplyData, hkContainerHeapAllocator> m_applyDatas;

	void _applyForcesCpu(const hkTransformf& instanceTransform, hkVector4f* positionsInOut, const hkSimdFloat32& constraintStiffness) const;
};

// src: PC_PDB_2019 0x141f90f60
void hclVolumeConstraint::_applyForcesCpu(const hkTransformf& instanceTransform, hkVector4f* positionsInOut, const hkSimdFloat32& constraintStiffness) const
{
	const int numApplyDatas = m_applyDatas.getSize();
	const ApplyData* applyData = m_applyDatas.begin();
	for (int i = 0; i < numApplyDatas; i++, applyData++)
	{
		hkVector4f targetPos;
		targetPos.setTransformedPos(instanceTransform, applyData->m_frameVector);

		const hkSimdFloat32 stiffness(constraintStiffness.getReal() * applyData->m_stiffness);

		hkVector4f delta;
		delta.setSub(targetPos, positionsInOut[applyData->m_particleIndex]);
		positionsInOut[applyData->m_particleIndex].addMul(stiffness, delta);
	}
}
}   // namespace ns_hclVolumeConstraint_applyForcesCpu

// @f4 0x141f910a0  Havok/cloth/cloth/constraint/volume/hclVolumeConstraint.h:27
namespace ns_hclVolumeConstraintInstanceData_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclVolumeConstraintInstanceData_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclVolumeConstraintInstanceData_operator_new

// @f4 0x141f910d0  Havok/cloth/cloth/constraint/volume/hclVolumeConstraint.h:27
namespace ns_hclVolumeConstraintInstanceData_operator_delete {
// Header Havok puts in front of every reference-counted allocation; the allocator remembers the
// block size there.
// src: PDB 1.10.155 hkReferencedObject
struct hkReferencedObject
{
    unsigned char padding[0xa];
    unsigned short m_memSizeAndFlags;
};


// The per-thread router; only its heap allocator is used here.
// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

extern "C"
{
    extern unsigned hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

// hclVolumeConstraintInstanceData::operator delete  // src: PDB 1.10.155
void __fastcall hclVolumeConstraintInstanceData_operator_delete(hkReferencedObject* p, unsigned __int64 nbytes)
{
    unsigned int size = (unsigned int)nbytes;
    if (p->m_memSizeAndFlags != (unsigned short)0xffff)
        size = p->m_memSizeAndFlags;

    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    router->m_heap->blockFree(p, (int)size);
}
}   // namespace ns_hclVolumeConstraintInstanceData_operator_delete

// @f4 0x141f91120
namespace ns_hclVolumeConstraintInstanceData_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclVolumeConstraintInstanceData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclVolumeConstraintInstanceData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclVolumeConstraintInstanceData_scalar_deleting_dtor
