// Functions of bsmain/BSBezierCurve in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include <new>
#include "BSFixedString.h"
#include "shared/Member18_Object.h"
#include "types/BSBezierCurve.h"

// @f4 0x141cf7a60  bsmain/BSBezierCurve.cpp:48
namespace ns_BSBezierCurve_ctor {
// addr: 0x141cf7a60
// src: reasoned from BSTArray pair layout and callee store widths;
//      byte-identical twin of verified 0x140124340

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);

struct ArrayPairMember
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;

    void Init()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct BSBezierCurve
{
    ArrayPairMember first;
    ArrayPairMember second;

    BSBezierCurve* BSBezierCurve_ctor();
};

BSBezierCurve* BSBezierCurve::BSBezierCurve_ctor()
{
    first.Init();
    second.Init();
    return this;
}
}   // namespace ns_BSBezierCurve_ctor

// @f4 0x141cf7ab0  bsmain/BSBezierCurve.cpp:147
namespace ns_BSBezierCurve_GenerateCurve_BSTArray {
struct BSBezierCurve;

struct BSBezierCurve
{
	char pad00[0x18];
	Member18_Object k18;
    void GenerateCurve(unsigned __int64 auiArg1, unsigned int auiArg2);
};

void GenerateCurveHelper_BSTArrayHeapAllocator(unsigned __int64, unsigned int, BSBezierCurve*, void*, BSBezierCurve*);

void BSBezierCurve::GenerateCurve(unsigned __int64 aPointsA, unsigned int auiNumSamples)
{
	GenerateCurveHelper_BSTArrayHeapAllocator(aPointsA, (unsigned int)auiNumSamples, this, &k18, this);
}
}   // namespace ns_BSBezierCurve_GenerateCurve_BSTArray

// @f4 0x141cf7ae0  bsmain/BSBezierCurve.cpp:152
namespace ns_BSBezierCurve_GenerateCurve_BSScrapArray {
struct BSBezierCurve;

struct BSBezierCurve
{
	char pad00[0x18];
	Member18_Object k18;
    void GenerateCurve(unsigned __int64 auiArg1, unsigned int auiArg2);
};

void GenerateCurveHelper_BSScrapArrayAllocator(unsigned __int64, unsigned int, BSBezierCurve*, void*, BSBezierCurve*);

void BSBezierCurve::GenerateCurve(unsigned __int64 aPointsA, unsigned int auiNumSamples)
{
	GenerateCurveHelper_BSScrapArrayAllocator(aPointsA, (unsigned int)auiNumSamples, this, &k18, this);
}
}   // namespace ns_BSBezierCurve_GenerateCurve_BSScrapArray

// @f4 0x141cf7b10  bsmain/BSBezierCurve.cpp:160
namespace ns_BSBezierCurve_Clear {
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase { void Clear() { if (data) { Deallocate(); size = 0; } } };
struct BSBezierCurve { HeapArray first; HeapArray second; void Clear(); };
void BSBezierCurve::Clear() { first.Clear(); second.Clear(); }
}   // namespace ns_BSBezierCurve_Clear

// @f4 0x141cf7b50  bsmain/BSBezierCurve.cpp:92
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS



extern "C" const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x141cf7b50
NiPoint3 BSBezierCurve::GetPosition(float afTime) const
{
    unsigned int index = 0;
    const unsigned int count = PointsA.size;
    float y = NiPoint3_ZERO.y;
    float z = NiPoint3_ZERO.z;
    NiPoint3 result(NiPoint3_ZERO.x, y, z);
    if (index < count) {
        const NiPoint3* point = static_cast<const NiPoint3*>(PointsA.data);
        do {
            const float weight = GetBernsteinValue(count - 1, index, afTime);
            const NiPoint3& controlPoint = *point;
            const NiPoint3 contribution = weight * controlPoint;
            z += contribution.z;
            result.z = z;
            result.x += contribution.x;
            y += contribution.y;
            result.y = y;
            ++point;
        } while (++index < count);
    }
    return result;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141cf7e00  bsmain/BSBezierCurve.cpp:251
namespace ns_BSBezierCurve_GetTangentAtDistance {
struct Object2
{
    float x;
    float y;
    float z;
    float time;
};

struct BSBezierCurve
{
    uint8_t unk00[0x18];
    Object2* SamplesA_pBuffer;
    uint8_t unk20[0x8];
    uint32_t SamplesA_iSize;
};


void BSBezierCurve_GetTangentAtDistance(const BSBezierCurve* object, float afDistance, NiPoint3* arTangent)
{
    uint32_t count = object->SamplesA_iSize;
    float limit = 0.0f;
    if (count != 0)
        limit = object->SamplesA_pBuffer[count - 1].time;

    if (afDistance > limit)
        afDistance = limit;
    else if (!(afDistance >= 0.0f))
        afDistance = 0.0f;

    uint32_t index = 1;
    if (count <= 1)
        return;

    Object2* point = &object->SamplesA_pBuffer[1];
    while (index < count)
    {
        if (afDistance > point->time)
        {
            ++index;
            ++point;
            continue;
        }
        NiPoint3 delta;
        delta.x = point->x - object->SamplesA_pBuffer[index - 1].x;
        delta.y = point->y - object->SamplesA_pBuffer[index - 1].y;
        delta.z = point->z - object->SamplesA_pBuffer[index - 1].z;
        *arTangent = delta;
        return;
    }
}
}   // namespace ns_BSBezierCurve_GetTangentAtDistance

// @f4 0x141cf7ea0  bsmain/BSBezierCurve.cpp:170
namespace ns_BSBezierCurve_QApproximateLength {
// src: PDB 1.10.155
struct BSBezierCurveSample
{
    NiPoint3 Position;
    float fApproximateDistance;
};


// src: PDB 1.10.155
struct BSBezierCurve
{
    BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
    BSTArray<BSBezierCurveSample, BSTArrayHeapAllocator> SamplesA;
    float QApproximateLength();
};

// BSBezierCurve::QApproximateLength  // src: PDB 1.10.155
float BSBezierCurve::QApproximateLength()
{
    if (SamplesA.size != 0)
        return ((BSBezierCurveSample*)SamplesA.data)[SamplesA.size - 1].fApproximateDistance;

    return 0.0f;
}
}   // namespace ns_BSBezierCurve_QApproximateLength

// @f4 0x141cf8980  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141cf8a00  bscore/BSTArray.inl:616
namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Add {

// The zero point.  src: reasoned (.data, copied into new samples)
extern NiPoint3 NiPoint3_ZERO;

// BSBezierCurve::Sample  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BezierSample {
    BezierSample() : point(NiPoint3_ZERO), t(0) {}

    NiPoint3 point;  // src: reasoned (starts at the zero point)
    uint32_t t;  // src: reasoned (0)
};

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BezierSampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t BezierSampleArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BezierSample));
    if (index != (uint32_t)-1) {
        new (&static_cast<BezierSample*>(data)[index]) BezierSample;
    }
    return index;
}
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Add

// @f4 0x141cf8a80  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_AddUninitialized {
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBezierCurve_SampleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSBezierCurve::Sample) */);
}
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141cf8ac0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSBezierCurve {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// A point in space.  src: PDB 1.10.155
struct NiPoint3 {
    float x;
    float y;
    float z;

    void SetToZero()
    {
        x = NiPoint3_ZERO;
        y = NiPoint3_ZERO_y;
        z = NiPoint3_ZERO_z;
    }
};

// One key sample of a spline: its position and its approximate distance.  src: PDB 1.10.155
struct BSBezierCurveSample {
    NiPoint3 Position;
    float fApproximateDistance;
};

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::ConstructDefaultItems  // src: PDB 1.10.155
// Fills the given range of the array with default samples.
void BSTArray_ConstructDefaultItems_BSBezierCurve(BSTArrayHeapAllocator* pArray, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSBezierCurveSample* pItem = (BSBezierCurveSample*)pArray->data + aiStartIndex;

    if (aiCount != 0) {
        for (uint64_t i = aiCount; i != 0; --i) {
            if (pItem != nullptr) {
                pItem->Position.SetToZero();
                pItem->fApproximateDistance = 0.0f;
            }
            ++pItem;
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSBezierCurve

// @f4 0x141cf8b10  bsmain/BSBezierCurve.h:53
// movss dword ptr [rcx + 0xc], xmm1. // src: reasoned name

void BSBezierCurve_Sample_SetApproximateDistance(void* self, float afApprox)
{
    *(float*)((char*)self + 0xc) = afApprox;
}

// @f4 0x141cf8b20  bsmain/BSBezierCurve.h:52
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}

// @f4 0x141cf8b40  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_SetSize {
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_BSBezierCurve(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSBezierCurve_SampleArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSBezierCurve::Sample) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSBezierCurve::Sample) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_BSBezierCurve(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_ConstructDefaultItems_BSBezierCurve(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_SetSize
