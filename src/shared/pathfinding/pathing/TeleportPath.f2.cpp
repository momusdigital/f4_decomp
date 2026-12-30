// Functions of shared/pathfinding/pathing/TeleportPath in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include "types/TESObjectCELL.h"
#include "types/ParentSpaceNode.h"

// @f4 0x140780160  shared/pathfinding/pathing/TeleportPath.cpp:62
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_TeleportPath_ComputeLength {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140780160 (function name)
// src: PDB 1.10.155 (class, member and method names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: QSize and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QSize in the PDB, which the shared header does not declare
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    T& GetLast() { return (*this)[size - 1]; }
};

class TESBoundObject;
class TESObjectREFR;
class TESWorldSpace;

namespace DirectX
{
    // src: PDB 1.10.155 (union, the infinity vector's members)
    struct XMVECTORI32
    {
        union
        {
            int i[4];
            __m128 v;
        };
    };
}

// DirectX::g_XMInfinity (src: PDB 1.10.155): a .rdata global with no name in the shared map, read through its address.
extern const DirectX::XMVECTORI32 DirectX_g_XMInfinity;

// src: PDB 1.10.155 (class, base, the constructor from a point and from a vector, the conversion, operator- and Length; the size, 0x10)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; }
    NiPoint3A(const __m128& aValue) { _mm_store_ps(&x, aValue); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& arPoint) const { return NiPoint3A(_mm_sub_ps(__m128(*this), __m128(arPoint))); }

    __m128 Length() const
    {
        __m128 vSquared = _mm_mul_ps(__m128(*this), __m128(*this));
        __m128 vShuffled = _mm_shuffle_ps(vSquared, vSquared, _MM_SHUFFLE(1, 2, 1, 2));
        vSquared = _mm_add_ss(vSquared, vShuffled);
        vShuffled = _mm_shuffle_ps(vShuffled, vShuffled, _MM_SHUFFLE(1, 1, 1, 1));
        vSquared = _mm_add_ss(vSquared, vShuffled);
        vShuffled = _mm_shuffle_ps(vSquared, vSquared, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 vLength = _mm_sqrt_ps(vShuffled);
        return vLength;
    }

    unsigned char unknown00c[0x4];
};

// src: PDB 1.10.155 (struct, members; the size, 0x30)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    TESBoundObject* pObjectReference;  // 20
    unsigned char unknown028[0x8];
};

// src: PDB 1.10.155 (class, member; the size, 0x110): only the member this function reaches is named, the rest are gaps by offset
class TESObjectREFR
{
public:
    unsigned char unknown000[0xc0];
    OBJ_REFR data;  // c0
    unsigned char unknown0f0[0x20];
};

// src: PDB 1.10.155 (struct, members; the size, 0x18)
struct TeleportLink
{
    TESObjectREFR* pDoor;              // 00
    NiPoint3 DoorTeleportLocation;     // 08
};


// src: PDB 1.10.155 (class, members; the size, 0x50)
class TeleportPath
{
public:
    float ComputeLength();

    BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> Spaces;  // 00
    BSTArray<TeleportLink, BSTArrayHeapAllocator> Doors;      // 18
    NiPoint3 Start;                                           // 30
    NiPoint3 End;                                             // 3c
    bool bWorldMapOnly;                                       // 48
};

float TeleportPath::ComputeLength()
{
    if (Spaces.QSize() == 0)
        return -1.0f;

    if (Doors.QSize() == 0)
        return (End - Start).Length();

    __m128 vLength = DirectX_g_XMInfinity.v;
    __m128 vInfinity = DirectX_g_XMInfinity.v;  // Q14: the infinity vector used for the loop segment comparisons, kept for the bytes (the PDB lists no such local); 390 B with it and 390 B without, where the loop comparison copy then differs
    __m128 vSegment = (Doors[0].pDoor->data.Location - NiPoint3A(Start)).Length();
    vLength = _mm_and_ps(_mm_cmpneq_ps(vLength, vSegment), vSegment);
    for (unsigned int i = 1; i < Doors.QSize(); ++i)
    {
        vSegment = (Doors[i].pDoor->data.Location - NiPoint3A(Doors[i - 1].DoorTeleportLocation)).Length();
        vLength = _mm_add_ss(vLength, _mm_and_ps(_mm_cmpneq_ps(vSegment, vInfinity), vSegment));
    }
    return (End - Doors.GetLast().DoorTeleportLocation).Length() + _mm_cvtss_f32(vLength);
}
}   // namespace ns_TeleportPath_ComputeLength
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
