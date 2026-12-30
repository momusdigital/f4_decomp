// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <cstdint>
#include <emmintrin.h>
#include "BSTArray.h"
#include <new>
#include "NiMatrix3.h"
#include <string.h>
#include <algorithm>
#include <windows.h>
#include <float.h>
#include <math.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/CapsuleShape.h"
#include "shared/DispatchKey.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/Point3.h"
#include "shared/PointShape.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/SphereShape.h"
#include "shared/Vector3.h"
#include "NiPoint4.h"
#include "Actor.h"
#include "shared/Shape.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x1408c4480  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatMathUtilities_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatMathUtilities_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatMathUtilities_lambda_3917b636_operator_call

// @f4 0x1408c44d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatMathUtilities_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatMathUtilities_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatMathUtilities_lambda_4b841932_operator_call

// @f4 0x1408c4520  game/ai/combat/CombatMathUtilities.cpp:54
namespace ns_CombatMathUtilities_Box_ctor {
namespace DirectX
{
    void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern const __m128 DirectX_g_XMIdentityR2;  // DirectX::g_XMIdentityR2 { 0, 0, 1, 0 }
extern const __m128 DirectX_g_XMNegateX;  // DirectX::g_XMNegateX { -1, 1, 1, 1 }


// 3x3 rotation stored as three 16-byte rows (x, y, z, pad).
class NiMatrix3 {
public:
    __m128 entry[3];  // row storage; name inferred

    // Inline copy of NiMatrix3::MakeZRotation (0x140187f70): DirectX::XMMatrixRotationZ(-angle), first three rows.
    void MakeZRotation(float angle) {
        float sinAngle;
        float cosAngle;
        DirectX::XMScalarSinCos(&sinAngle, &cosAngle, -angle);

        // x = cos, y = sin, z = 0, w = 0
        const __m128 row0 = _mm_unpacklo_ps(_mm_set_ss(cosAngle), _mm_set_ss(sinAngle));
        // x = sin, y = cos, z = 0, w = 0, then x = -sin
        __m128 row1 = _mm_shuffle_ps(row0, row0, _MM_SHUFFLE(3, 2, 0, 1));
        row1 = _mm_mul_ps(row1, DirectX_g_XMNegateX);
        const __m128 row2 = DirectX_g_XMIdentityR2;

        _mm_store_ps(reinterpret_cast<float*>(&entry[0]), row0);
        _mm_store_ps(reinterpret_cast<float*>(&entry[1]), row1);
        _mm_store_ps(reinterpret_cast<float*>(&entry[2]), row2);
    }
};

class BSUtilities {
public:
    static void RotateVector(const NiPoint3&, float, NiPoint3&, unsigned int);
};

extern "C" unsigned int CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;

namespace CombatMathUtilities {
    template<class T>
    class ShapeT {
    protected:
        unsigned short uiUnknown00; // meaning unknown
        unsigned char uiUnknown02; // meaning unknown
        unsigned char uiUnknown03; // meaning unknown
    public:
        ShapeT() {
            const unsigned int type = CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;
            uiUnknown00 = 0;
            uiUnknown02 = static_cast<unsigned char>(type);
            uiUnknown03 = 0;
        }
    };

    class Box : public ShapeT<Box> {
    public:
        NiMatrix3 Orientation;
        NiPoint3 Center;
        NiPoint3 HalfExtents;

        Box(const NiPoint3&, const NiPoint3&, const NiPoint3&, float);
    };
}

// src: PC_PDB_2019 0x1408c4520
CombatMathUtilities::Box::Box(const NiPoint3& arPoint, const NiPoint3& arMinOffset,
                              const NiPoint3& arMaxOffset, float afRotation)
    : HalfExtents((arMaxOffset - arMinOffset) * 0.5f)
{
    const NiPoint3 midpoint = (arMinOffset + arMaxOffset) * 0.5f;
    BSUtilities::RotateVector(midpoint, -afRotation, Center, 2);
    Center.x += arPoint.x;
    Center.y += arPoint.y;
    Center.z += arPoint.z;

    Orientation.MakeZRotation(afRotation);
}
}   // namespace ns_CombatMathUtilities_Box_ctor

// @f4 0x1408c4bb0  game/ai/combat/CombatMathUtilities.cpp:1972
namespace ns_CombatMathUtilities_ShapeCollection_RemoveShapes {
// src: PC_PDB_2019 0x1408c4bb0
// CombatMathUtilities::ShapeCollection::RemoveShapes removes every shape whose ID matches.

// The removal helper's predicate: bool (const GenericShape&, unsigned short).
// src: PC_PDB_2019 0x140987ec0
typedef bool (*ShapePredicate)(const void* shape, unsigned short shapeID);
extern "C" bool CombatMathUtilities_CheckShapeID(const void* shape, unsigned short shapeID);

// src: PC_PDB_2019 0x140987ec0
extern "C" void RemoveAllEqual_CombatMathUtilities(void* shapes, const unsigned short* value, const ShapePredicate* predicate);

void CombatMathUtilities_ShapeCollection_RemoveShapes(void* self, unsigned short ausShapeID)
{
    ShapePredicate predicate = &CombatMathUtilities_CheckShapeID;
    void* selfcopy = self;
    RemoveAllEqual_CombatMathUtilities(selfcopy, &ausShapeID, &predicate);
}
}   // namespace ns_CombatMathUtilities_ShapeCollection_RemoveShapes

// @f4 0x1408c4be0  game/ai/combat/CombatMathUtilities.cpp:1980
namespace ns_CombatMathUtilities_ShapeCollection_CheckIntersection {
template <class T>
class CombatFlagsT {
public:
    bool IsBitSet(T aBit) const { return (Flags & aBit) != 0; }

    T Flags;
};

namespace CombatMathUtilities {

class Shape {
public:
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

// A shape of any type; 0xA0 bytes, of which this function reads only the Shape header.
class GenericShape : public Shape {
public:
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
};

} // namespace CombatMathUtilities

// Inline storage for N elements; the high bit of the capacity word says the elements are local.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    T* GetData() { return (uiCapacityAndFlag & 0x80000000) ? Local : pHeap; }
    const T* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? Local : pHeap; }

    unsigned int uiCapacityAndFlag;
    union {
        T* pHeap;
        T Local[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N> {
public:
    unsigned int GetSize() const { return uiSize; }
    const T& operator[](unsigned int i) const { return this->GetData()[i]; }

    unsigned int uiSize;
};

namespace CombatMathUtilities {

typedef bool (*ShapeIntersectionFunc)(const GenericShape& arShapeA, const Shape& arShapeB);

} // namespace CombatMathUtilities

// The intersection test table, indexed by the two shape types; filled in at runtime (.data bss).
extern CombatMathUtilities::ShapeIntersectionFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

namespace CombatMathUtilities {

class ShapeCollection {
public:
    bool CheckIntersection(const Shape& arShape) const;

    BSTSmallArray<GenericShape, 2> ShapeArray;
};

// src: PC_PDB_2019 0x1408c4be0
bool ShapeCollection::CheckIntersection(const Shape& arShape) const {
    bool bResult = true;
    for (unsigned int i = 0; i < ShapeArray.GetSize() && bResult; ++i) {
        const GenericShape& shape = ShapeArray[i];
        const bool bIntersects = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.ucType][arShape.ucType](shape, arShape);
        bResult = bIntersects != ShapeArray[i].Flags.IsBitSet(1);
    }
    return bResult;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_ShapeCollection_CheckIntersection

// @f4 0x1408c4ca0  game/ai/combat/CombatMathUtilities.cpp:1992
namespace ns_CombatMathUtilities_ShapeCollection_CheckIntersectionAny {
struct Shape {
    uint8_t unk00[2];
    uint8_t type;
};

struct ConditionEntry {
    uint8_t unk00[2];
    uint8_t type;
    uint8_t negate : 1;
    uint8_t unkBits : 7;
    uint8_t unk04[0x9c];
};

typedef bool (*ConditionTest)(ConditionEntry* entry, Shape* query);
extern ConditionTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct ShapeCollection {
    bool CombatMathUtilities_ShapeCollection_CheckIntersectionAny(Shape* query);

    ConditionEntry* GetData() { return (capacityAndFlags & 0x80000000) ? reinterpret_cast<ConditionEntry*>(&heap) : heap; }

    uint32_t capacityAndFlags;
    uint32_t unk04;
    ConditionEntry* heap;
    uint8_t unk10[0x138];
    uint32_t ShapeArray_iSize;
};

// Whether any condition (respecting its negate bit) passes for the query.
bool ShapeCollection::CombatMathUtilities_ShapeCollection_CheckIntersectionAny(Shape* arShape) {
    bool result = false;
    for (uint32_t i = 0; i < ShapeArray_iSize; ++i) {
        if (result) {
            break;
        }
        ConditionEntry* entry = &((capacityAndFlags & 0x80000000) ? reinterpret_cast<ConditionEntry*>(&heap) : heap)[i];
        bool passed = CombatMathUtilities_pCheckIntersectionFunctionArray[entry->type][arShape->type](entry, arShape);
        result = passed != ((capacityAndFlags & 0x80000000) ? reinterpret_cast<ConditionEntry*>(&heap) : heap)[i].negate;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_ShapeCollection_CheckIntersectionAny

// @f4 0x1408c4f40  game/ai/combat/CombatMathUtilities.cpp:108
namespace ns_CombatMathUtilities_CheckIntersection_Line_Box {
void CombatMathUtilities_CalculateIntersection_Line_Box(void* self, void* arg, float* a, float* b);
void QueryPair(void* arLine, void* arBox) { float fignore1 = 0.0f; float fignore2 = 0.0f; CombatMathUtilities_CalculateIntersection_Line_Box(arLine, arBox, &fignore1, &fignore2); }
}   // namespace ns_CombatMathUtilities_CheckIntersection_Line_Box

// @f4 0x1408c4fe0  game/ai/combat/CombatMathUtilities.cpp:128
namespace ns_CombatMathUtilities_CheckIntersection_LineSegment_Sphere {
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere's centre lies within its radius of the segment.
bool CombatMathUtilities_CheckIntersection_LineSegment_Sphere(const float* arLineSegment, SphereShape* arSphere)
{
    float radius = arSphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(arLineSegment, arSphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_LineSegment_Sphere

// @f4 0x1408c51a0  game/ai/combat/CombatMathUtilities.cpp:158
void CombatMathUtilities_CalculateIntersection_LineSegment_Box(void* self, void* arg, float* a, float* b);
void QueryPair(void* self, void* arg) { float a = 0.0f; float b = 0.0f; CombatMathUtilities_CalculateIntersection_LineSegment_Box(self, arg, &a, &b); }

// @f4 0x1408c5320  game/ai/combat/CombatMathUtilities.cpp:200
namespace ns_CombatMathUtilities_CheckIntersection_Capsule_Point {
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool CombatMathUtilities_CheckIntersection_Capsule_Point(CapsuleShape* arCapsule, PointShape* arPoint)
{
    float radius = arCapsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(arCapsule->segment, arPoint->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_Capsule_Point

// @f4 0x1408c5360  game/ai/combat/CombatMathUtilities.cpp:211
namespace ns_CombatMathUtilities_CheckIntersection_Capsule_Sphere {
float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool CombatMathUtilities_CheckIntersection_Capsule_Sphere(CapsuleShape* arCapsule, SphereShape* arSphere)
{
    float radius = arCapsule->radius + arSphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(arCapsule->segment, arSphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_Capsule_Sphere

// @f4 0x1408c53a0  game/ai/combat/CombatMathUtilities.cpp:223
float CombatMathUtilities_CalculateDistanceSquared_LineSegment(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_Capsule(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}

// @f4 0x1408c53e0  game/ai/combat/CombatMathUtilities.cpp:235
namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_Capsule {
struct Object;
struct Capsule;
struct Localm38;

struct Object
{
	char pad00[0x8];
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	float f30;
};

struct LineSegment
{
	char data[0x1c];
};

struct Capsule
{
	char pad00[0x4];
	LineSegment k4;
	float f20;
};

struct Localm38
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	char pad28[0x8];
};

float CombatMathUtilities_CalculateDistanceSquared_Parallelogram(void*, void*);

unsigned char CombatMathUtilities_CheckIntersection_SweptShape_Capsule(Object* arSweptCapsule, Capsule* arCapsule)
{
	Localm38 parallelogram;
	float v0 = arSweptCapsule->fc;
	parallelogram.f0 = arSweptCapsule->f8;
	float f102 = arSweptCapsule->f10;
	parallelogram.f4 = v0;
	float f142 = arSweptCapsule->f14;
	parallelogram.f8 = f102;
	float f182 = arSweptCapsule->f18;
	parallelogram.fc = f142;
	float f1c2 = arSweptCapsule->f1c;
	parallelogram.f10 = f182;
	float f202 = arSweptCapsule->f20;
	parallelogram.f14 = f1c2;
	float f282 = arSweptCapsule->f28;
	parallelogram.f18 = f202;
	float f2c2 = arSweptCapsule->f2c;
	parallelogram.f1c = f282;
	float f302 = arSweptCapsule->f30;
	parallelogram.f20 = f2c2;
	parallelogram.f24 = f302;
	float r0 = CombatMathUtilities_CalculateDistanceSquared_Parallelogram(&parallelogram, &arCapsule->k4);
	return ((arSweptCapsule->f24 + arCapsule->f20) * (arSweptCapsule->f24 + arCapsule->f20)) >= r0;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_Capsule

// @f4 0x1408c5490  game/ai/combat/CombatMathUtilities.cpp:248
namespace ns_CombatMathUtilities_CheckIntersection_Cone_Point {
// src: PC_PDB_2019 (NiPoint3, reduced)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    float Dot(const NiPoint3& arPt) const { return x * arPt.x + y * arPt.y + z * arPt.z; }
    float SqrLength() const { return x * x + y * y + z * z; }

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities
{
    // src: PC_PDB_2019 (CombatMathUtilities::ShapeT<T>, reduced)
    template <class T>
    class ShapeT
    {
    public:
        int iType;   // 00
    };

    // src: PC_PDB_2019 (CombatMathUtilities::LineSegment, reduced)
    class LineSegment
    {
    public:
        NiPoint3 Start;       // 00
        NiPoint3 Direction;   // 0c
        float fLength;        // 18
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Cone)
    class Cone : public ShapeT<Cone>
    {
    public:
        LineSegment Segment;   // 04
        float fRadius1;        // 20
        float fRadius2;        // 24
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Point)
    class Point : public ShapeT<Point>
    {
    public:
        NiPoint3 m_Point;   // 04
    };

    bool CheckIntersection(const Cone& arCone, const Point& arPoint);
}

// src: PC_PDB_2019 0x1408c5490
bool CombatMathUtilities::CheckIntersection(const Cone& arCone, const Point& arPoint)
{
    bool bResult = false;
    NiPoint3 offset = arPoint.m_Point - arCone.Segment.Start;
    float fDist = offset.Dot(arCone.Segment.Direction);
    if (fDist >= 0.0f && !(fDist > arCone.Segment.fLength))
    {
        float fProj = fDist / arCone.Segment.fLength;
        float fRadius = (arCone.fRadius2 - arCone.fRadius1) * fProj + arCone.fRadius1;
        float fDistSq = offset.SqrLength() - fProj * fDist;
        if (fDistSq <= fRadius * fRadius)
            bResult = true;
    }
    return bResult;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_Cone_Point

// @f4 0x1408c5550  game/ai/combat/CombatMathUtilities.cpp:272
float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_Cone_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}

// @f4 0x1408c55c0  game/ai/combat/CombatMathUtilities.cpp:291
float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_AABB_Sphere(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}

// @f4 0x1408c5650  game/ai/combat/CombatMathUtilities.cpp:310
namespace ns_CombatMathUtilities_CheckIntersection_Box_Point {
class NiMatrix3 {
public:
    float entry[3][4];
    NiPoint3 operator*(const NiPoint3& pt) const {
        NiPoint3 kRes;
        kRes.x = entry[0][0] * pt.x + entry[0][1] * pt.y;
        kRes.x += entry[0][2] * pt.z;
        kRes.y = entry[1][0] * pt.x + entry[1][1] * pt.y;
        kRes.y += entry[1][2] * pt.z;
        kRes.z = entry[2][0] * pt.x + entry[2][1] * pt.y;
        kRes.z += entry[2][2] * pt.z;
        return kRes;
    }
};
inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b) {
    NiPoint3 kRes;
    kRes.x = a.x - b.x;
    kRes.y = a.y - b.y;
    kRes.z = a.z - b.z;
    return kRes;
}

inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b) {
    NiPoint3 kRes;
    kRes.x = a.x + b.x;
    kRes.y = a.y + b.y;
    kRes.z = a.z + b.z;
    return kRes;
}
inline NiPoint3 operator*(const NiPoint3& a, float f) {
    NiPoint3 kRes;
    kRes.x = a.x * f;
    kRes.y = a.y * f;
    kRes.z = a.z * f;
    return kRes;
}
inline NiPoint3& operator-=(NiPoint3& a, const NiPoint3& b) {
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
    return a;
}

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
    char pad[4];
};

class Box : public ShapeT<Box> {
public:
    char pad2[12];
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 m_Point;
};

// src: PC_PDB_2019 0x1408c5650
bool CheckIntersection(const Box& arBox, const Point& arPoint) {
    float fX = arPoint.m_Point.x - arBox.Center.x;
    float fY = arPoint.m_Point.y - arBox.Center.y;
    float fZ = arPoint.m_Point.z - arBox.Center.z;
    float fLX = arBox.Orientation.entry[0][0] * fX + arBox.Orientation.entry[0][1] * fY;
    fLX += arBox.Orientation.entry[0][2] * fZ;
    float fLY = arBox.Orientation.entry[1][0] * fX;
    fLY += arBox.Orientation.entry[1][1] * fY;
    fLY += arBox.Orientation.entry[1][2] * fZ;
    float fLZ = arBox.Orientation.entry[2][0] * fX;
    fLZ += arBox.Orientation.entry[2][1] * fY;
    fLZ += arBox.Orientation.entry[2][2] * fZ;
    if (!(fLX >= -arBox.HalfExtents.x) || fLX > arBox.HalfExtents.x)
        return false;
    if (!(fLY >= -arBox.HalfExtents.y) || fLY > arBox.HalfExtents.y)
        return false;
    if (!(fLZ >= -arBox.HalfExtents.z) || fLZ > arBox.HalfExtents.z)
        return false;
    return true;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_Box_Point

// @f4 0x1408c5730  game/ai/combat/CombatMathUtilities.cpp:321
float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_Box_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}

// @f4 0x1408c5e00  game/ai/combat/CombatMathUtilities.cpp:551
namespace ns_CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3 {
// 0x1408c5e00

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3 operator-(const NiPoint3& rhs) const {
        NiPoint3 r; r.x = x - rhs.x; r.y = y - rhs.y; r.z = z - rhs.z; return r;
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

struct LineSegment {
    NiPoint3 start;
    NiPoint3 delta;
    float lenSq;
};

extern "C" float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const LineSegment& arSegment, const NiPoint3& arPoint) {
    NiPoint3 diff = arPoint - arSegment.start;
    float dot = arSegment.delta.Dot(diff);
    if (!(dot > 0.0f)) {
        return (arSegment.start - arPoint).SqrLength();
    }
    if (dot >= arSegment.lenSq) {
        return ((arSegment.start + arSegment.delta) - arPoint).SqrLength();
    }
    float distSq = diff.SqrLength() - (dot * dot) / arSegment.lenSq;
    if (!(distSq > 0.0f)) return 0.0f;
    return distSq;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3

// @f4 0x1408c6df0  game/ai/combat/CombatMathUtilities.cpp:767
struct BoundsAABB {
    int type;
    float min[3];
    float max[3];
};

inline float AxisSqrDistance(float value, const float& lo, const float& hi)
{
    if (!(value >= lo))
        return (lo - value) * (lo - value);
    if (value > hi)
        return (value - hi) * (value - hi);
    return 0.0f;
}

// src: reasoned name (squared distance from a point to an axis-aligned box)
float BoundsAABB_SqrDistanceToPoint(const BoundsAABB* box, const float* point)
{
    float sum = AxisSqrDistance(point[0], box->min[0], box->max[0]);
    sum += AxisSqrDistance(point[1], box->min[1], box->max[1]);
    sum += AxisSqrDistance(point[2], box->min[2], box->max[2]);
    return sum;
}

// @f4 0x1408c6ea0  game/ai/combat/CombatMathUtilities.cpp:779
namespace ns_CombatMathUtilities_CalculateDistanceSquared_AABB {
struct Point
{
    float x, y, z;
};

// An axis-aligned box.
struct Box
{
    float CombatMathUtilities_CalculateDistanceSquared_AABB(const Box& other) const;

    uint32_t        unk00;
    Point min; // 0x04
    Point max; // 0x10
};

// The squared distance between this box and the other; zero when they touch or overlap.
float Box::CombatMathUtilities_CalculateDistanceSquared_AABB(const Box& arAABB2) const
{
    float total;
    float gapSquared;
    if (!(max.x >= arAABB2.min.x))
    {
        float gap = arAABB2.min.x - max.x;
        total = gap * gap;
    }
    else if (min.x > arAABB2.max.x)
    {
        float gap = min.x - arAABB2.max.x;
        total = gap * gap;
    }
    else
    {
        total = 0.0f;
    }
    if (!(max.y >= arAABB2.min.y))
    {
        float gap = arAABB2.min.y - max.y;
        gapSquared = gap * gap;
    }
    else if (min.y > arAABB2.max.y)
    {
        float gap = min.y - arAABB2.max.y;
        gapSquared = gap * gap;
    }
    else
    {
        gapSquared = 0.0f;
    }
    total += gapSquared;
    if (!(max.z >= arAABB2.min.z))
    {
        float gap = arAABB2.min.z - max.z;
        gapSquared = gap * gap;
    }
    else if (min.z > arAABB2.max.z)
    {
        float gap = min.z - arAABB2.max.z;
        gapSquared = gap * gap;
    }
    else
    {
        gapSquared = 0.0f;
    }
    return gapSquared + total;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceSquared_AABB

// @f4 0x1408c6f50  game/ai/combat/CombatMathUtilities.cpp:791
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistanceSquared_Box {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class template, from its instance CombatFlagsT<char> (the parameter names are ours), the constructor, parameter names, members at their offsets, the size, 0x1)
template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags);

    T0 Flags;
};

// src: PDB 1.10.155 (the constructor, parameter names, members at their offsets, the size, 0x4)
namespace CombatMathUtilities
{
    class Shape
    {
    public:
        Shape(unsigned int auiType);

        unsigned short usID;
        unsigned char ucType;
        CombatFlagsT<char> Flags;
    };
}

// src: PDB 1.10.155 (the class template, from its instance CombatMathUtilities::ShapeT<CombatMathUtilities::Box> (the parameter names are ours), base, the constructor, static members, the size, 0x4)
namespace CombatMathUtilities
{
    template <class T0>
    class ShapeT : public CombatMathUtilities::Shape
    {
    public:
        ShapeT();

        static unsigned int uiShapeType;
    };
}


// src: PDB 1.10.155 (the class, constructors with their parameter names, members at their offsets, static members, the size, 0x30)
class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& aRhs);
    NiMatrix3(const __m128& col0, const __m128& col1, const __m128& col2);
    NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2);
    NiMatrix3(bool);
    NiMatrix3();

    static const NiMatrix3 ZERO;
    static const NiMatrix3 IDENTITY;

    NiPoint3 operator*(const NiPoint3& pt) const {
        NiPoint3 kRes;
        kRes.x = m_pEntry[0].m_pt[0] * pt.x + m_pEntry[0].m_pt[1] * pt.y;
        kRes.x += m_pEntry[0].m_pt[2] * pt.z;
        kRes.y = m_pEntry[1].m_pt[0] * pt.x;
        kRes.y += m_pEntry[1].m_pt[1] * pt.y;
        kRes.y += m_pEntry[1].m_pt[2] * pt.z;
        kRes.z = m_pEntry[2].m_pt[0] * pt.x;
        kRes.z += m_pEntry[2].m_pt[1] * pt.y;
        kRes.z += m_pEntry[2].m_pt[2] * pt.z;
        return kRes;
    }
    NiPoint4 m_pEntry[3];
};

namespace CombatMathUtilities
{
    class AABB;

// src: PDB 1.10.155 (base, the constructors with their parameter names, members at their offsets, the size, 0x60, gaps named by their offset)
    class Box : public CombatMathUtilities::ShapeT<CombatMathUtilities::Box>
    {
    public:
        Box(const NiPoint3& arPoint1, const NiPoint3& arPoint2, float afWidth, float afHeight);
        Box(const NiPoint3& arPoint, const NiPoint3& arMinOffset, const NiPoint3& arMaxOffset, float afRotation);
        Box(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, const NiMatrix3& arOrientation);
        Box(const CombatMathUtilities::AABB& arAABB, const NiMatrix3& arOrientation);
        Box();

        unsigned char unknown004[0xc];
        NiMatrix3 Orientation;
        NiPoint3 Center;
        NiPoint3 HalfExtents;
        unsigned char unknown058[0x8];
    };
}

namespace CombatMathUtilities
{
static __forceinline float AxisDistSq(float fValue, float fMin, const float& fHalf) {
    if (!(fValue >= fMin))
        return (fMin - fValue) * (fMin - fValue);
    else if (fValue > fHalf)
        return (fValue - fHalf) * (fValue - fHalf);
    return 0.0f;
}

static __forceinline float SquareOuterAxis(float fValue, float fMin, const float& fHalf) {
    if (!(fValue >= fMin))
        return (fMin - fValue) * (fMin - fValue);
    else if (fValue > fHalf)
        return (fValue - _mm_cvtss_f32(_mm_load_ss(&fHalf))) * (fValue - _mm_cvtss_f32(_mm_load_ss(&fHalf)));
    return 0.0f;
}

// src: PC_PDB_2019 0x1408c6f50
float CalculateDistanceSquared(const Box& arBox, const NiPoint3& arPoint) {
    NiPoint3 kLocal = arBox.Orientation * (arPoint - arBox.Center);
    NiPoint3 kMin;
    kMin.x = -arBox.HalfExtents.x;
    kMin.y = -_mm_cvtss_f32(_mm_load_ss(&arBox.HalfExtents.y));
    kMin.z = -_mm_cvtss_f32(_mm_load_ss(&arBox.HalfExtents.z));
    float fDist = AxisDistSq(kLocal.x, kMin.x, arBox.HalfExtents.x);
    fDist += SquareOuterAxis(kLocal.y, kMin.y, arBox.HalfExtents.y);
    return SquareOuterAxis(kLocal.z, kMin.z, arBox.HalfExtents.z) + fDist;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceSquared_Box
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408c70a0  game/ai/combat/CombatMathUtilities.cpp:802
namespace ns_CombatMathUtilities_CalculateDistanceSquared_Triangle {
struct NiPoint3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08

	NiPoint3 operator-(const NiPoint3& a_rhs) const
	{
		NiPoint3 result;
		result.x = x - a_rhs.x;
		result.y = y - a_rhs.y;
		result.z = z - a_rhs.z;
		return result;
	}

	float SqrLength() const { return x * x + y * y + z * z; }
};

class Triangle
{
public:
	void CombatMathUtilities_CalculateClosestPoint_Triangle(const NiPoint3& a_reference, NiPoint3& a_position);
	float CombatMathUtilities_CalculateDistanceSquared_Triangle(const NiPoint3& a_point);
};

float Triangle::CombatMathUtilities_CalculateDistanceSquared_Triangle(const NiPoint3& arPoint)
{
	NiPoint3 closestPoint;
	CombatMathUtilities_CalculateClosestPoint_Triangle(arPoint, closestPoint);
	return (closestPoint - arPoint).SqrLength();
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceSquared_Triangle

// @f4 0x1408c71a0  game/ai/combat/CombatMathUtilities.cpp:836
namespace ns_CombatMathUtilities_CalculateXYDistanceSquared {
namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

static __forceinline float XYDistSq(const NiPoint3& a, const NiPoint3& b) {
    float fX = a.x - b.x;
    float fY = a.y - b.y;
    return fX * fX + fY * fY;
}

// src: PC_PDB_2019 0x1408c71a0
float CalculateXYDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint) {
    float fDX = arPoint.x - arSegment.Start.x;
    float fDY = arPoint.y - arSegment.Start.y;
    float fDot = fDY * arSegment.Vector.y;
    fDot += fDX * arSegment.Vector.x;
    if (!(fDot > 0.0f))
        return XYDistSq(arSegment.Start, arPoint);
    float fLen = arSegment.Vector.x * arSegment.Vector.x + arSegment.Vector.y * arSegment.Vector.y;
    if (fDot >= fLen) {
        NiPoint3 kEnd;
        kEnd.x = arSegment.Start.x + arSegment.Vector.x;
        kEnd.y = arSegment.Start.y + arSegment.Vector.y;
        kEnd.z = arSegment.Start.z + arSegment.Vector.z;
        return XYDistSq(kEnd, arPoint);
    }
    float fResult = (fDX * fDX + fDY * fDY) - (fDot * fDot) / fLen;
    if (fResult > 0.0f)
        return fResult;
    return 0.0f;
}
}
}   // namespace ns_CombatMathUtilities_CalculateXYDistanceSquared

// @f4 0x1408c7580  game/ai/combat/CombatMathUtilities.cpp:901
namespace ns_CombatMathUtilities_CalculateIntersection_Line_Plane {
// CombatMathUtilities_CalculateIntersection_Line_Plane: ray / plane intersection, writes the ray parameter on a hit.


struct Plane
{
    NiPoint3 normal;
    float d;
};

struct Line
{
    NiPoint3 Start;
    NiPoint3 dir;

    bool CombatMathUtilities_CalculateIntersection_Line_Plane(const Plane* plane, float* t) const;
};
bool Line::CombatMathUtilities_CalculateIntersection_Line_Plane(const Plane* arPlane, float* arfIntersection) const
{
    float denom = arPlane->normal.Dot(dir);
    if ((denom < 0.0f ? -denom : denom) > 0.0f) {
        *arfIntersection = -((arPlane->normal.Dot(Start) - arPlane->d) / denom);
        return true;
    }
    return false;
}
}   // namespace ns_CombatMathUtilities_CalculateIntersection_Line_Plane

// @f4 0x1408c7610  game/ai/combat/CombatMathUtilities.cpp:923
namespace ns_CombatMathUtilities_CalculateIntersection_LineSegment_Plane {
// CombatMathUtilities_CalculateIntersection_LineSegment_Plane: ray / plane intersection, accepts hits before the ray end (t < 1).


struct Plane
{
    NiPoint3 normal;
    float d;
};

struct LineSegment
{
    NiPoint3 Start;
    NiPoint3 dir;

    bool CombatMathUtilities_CalculateIntersection_LineSegment_Plane(const Plane* plane, float* t) const;
};
bool LineSegment::CombatMathUtilities_CalculateIntersection_LineSegment_Plane(const Plane* arPlane, float* arfIntersection) const
{
    float denom = arPlane->normal.Dot(dir);
    if ((denom < 0.0f ? -denom : denom) > 0.0f) {
        float hit = -((arPlane->normal.Dot(Start) - arPlane->d) / denom);
        if (!(hit >= 1.0f)) {
            *arfIntersection = hit;
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatMathUtilities_CalculateIntersection_LineSegment_Plane

// @f4 0x1408c84e0  game/ai/combat/CombatMathUtilities.cpp:1266
namespace ns_CombatMathUtilities_CalculateClosestPoint_LineSegment {

// A line segment: its start, the vector to its end, and that vector's squared length.
struct Segment {
    NiPoint3 start;
    NiPoint3 direction;
    float lengthSquared;

    void CombatMathUtilities_CalculateClosestPoint_LineSegment(const NiPoint3& point, NiPoint3& closest) const;
};

// Finds the point of the segment closest to the given point.
void Segment::CombatMathUtilities_CalculateClosestPoint_LineSegment(const NiPoint3& arPoint, NiPoint3& arClosestPoint) const
{
    float t = direction.Dot(arPoint - start);
    if (!(t > 0.0f)) {
        arClosestPoint.x = start.x;
        arClosestPoint.y = start.y;
        arClosestPoint.z = start.z;
    }
    else if (t >= lengthSquared)
        arClosestPoint = start + direction;
    else
        arClosestPoint = start + direction * (t / lengthSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateClosestPoint_LineSegment

// @f4 0x1408c8a00  game/ai/combat/CombatMathUtilities.cpp:1333
struct Point2 {
    float x;
    float y;

    float Dot(const Point2& other) const { return x * other.x + y * other.y; }
    float SqrLength() const { return x * x + y * y; }
};

// A 2D segment: start point, then the direction to its end point.
struct Segment2 {
    Point2 start;
    float unk08;
    Point2 direction;
};

// Projects a point onto the segment and returns the clamped parameter in [0, 1].
float CombatMathUtilities_CalculateClosestPosition2D(const Segment2* segment, const Point2* point)
{
    Point2 offset;
    offset.x = point->x - segment->start.x;
    offset.y = point->y - segment->start.y;
    float dot = segment->direction.Dot(offset);
    float lengthSquared = segment->direction.SqrLength();
    if (dot > 0.0f) {
        if (dot >= lengthSquared)
            return 1.0f;
        return dot / lengthSquared;
    }
    return 0.0f;
}

// @f4 0x1408c8a60  game/ai/combat/CombatMathUtilities.cpp:1347
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateClosestPoint2D {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x1408c8a60, Game/AI/Combat/CombatMathUtilities.cpp
class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

// src: PC_PDB_2019 0x1408c8a60
void CalculateClosestPoint2D(const LineSegment& arSegment, const NiPoint3& arPoint, NiPoint3& arClosestPoint)
{
    const NiPoint3& start = arSegment.Start;
    const NiPoint3& vector = arSegment.Vector;
    const auto dot2D = [](const NiPoint3& left, const NiPoint3& right) {
        return left.x * right.x + left.y * right.y;
    };
    const NiPoint3 offset(arPoint.x - start.x, arPoint.y - start.y, 0.0f);
    const float projection = dot2D(vector, offset);
    const float squaredLength = dot2D(vector, vector);

    if (!(projection > 0.0f)) {
        arClosestPoint.x = start.x;
        arClosestPoint.y = start.y;
        arClosestPoint.z = start.z;
        return;
    }
    if (projection >= squaredLength) {
        NiPoint3 end(vector.x, vector.y, vector.z);
        end += start;
        arClosestPoint = end;
        return;
    }

    const float fraction = projection / squaredLength;
    NiPoint3 scaled = vector * fraction;
    arClosestPoint = start + scaled;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateClosestPoint2D
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408c8ed0  game/ai/combat/CombatMathUtilities.cpp:1413
namespace ns_CombatMathUtilities_CreateMovingCapsule {
// src: PC_PDB_2019 0x1408c8ed0

extern "C" uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

extern const NiPoint3 NiPoint3_ZERO;

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;
    LineSegment() : Point(NiPoint3_ZERO), Direction(NiPoint3_ZERO), fLengthSquared(0.0f) {}
};

class Shape {
public:
    enum { FLAG_MOVED = 2 };
    uint16_t usUnk00;
    uint8_t ucType;
    uint8_t ucFlags;
    Shape() {}
    explicit Shape(uint8_t aType) : usUnk00(0), ucType(aType), ucFlags(0) {}
};

template <class T> struct ShapeTypeID;

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() : Shape(ShapeTypeID<Derived>::Get()) {}
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;
    Capsule() : fRadius(0.0f) {}
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
    SweptShape(const T& arShape, const NiPoint3& arTranslation) : mShape(arShape) {
        Translation = arTranslation;
        this->ucFlags |= Shape::FLAG_MOVED;
    }
};

template <> struct ShapeTypeID<Capsule> { static uint8_t Get() { return CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType; } };
template <> struct ShapeTypeID<SweptShape<Capsule> > { static uint8_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule; } };

void CreateCapsule(Actor* apActor, Capsule& arCapsule, float afRadius);

void CreateMovingCapsule(Actor* apActor, const NiPoint3& arVector, SweptShape<Capsule>& arMovingCapsule)
{
    Capsule actorCapsule;
    CreateCapsule(apActor, actorCapsule, 0.0f);
    arMovingCapsule = SweptShape<Capsule>(actorCapsule, arVector);
}

}
}   // namespace ns_CombatMathUtilities_CreateMovingCapsule

// @f4 0x1408c9cb0  game/ai/combat/CombatMathUtilities.cpp:2261
namespace ns_CombatMathUtilities_Save_Shape {
// src: PC_PDB_2019 0x1408c9cb0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the save helpers' layering)

class BGSLoadGameBuffer;

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for unsigned int 0x140043fe0 and for unsigned short 0x140043f70, SaveSimpleData<unsigned int> 0x140041a70
// and <unsigned short> 0x140041a20)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned short* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned short), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (member, SaveGame)
template <class T>
class CombatFlagsT
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    T Flags;
};

namespace CombatMathUtilities
{
    // src: PDB 1.10.155 (members, QValid, QType, QID, QFlags), as the game's own copies of the accessors read them
    // (0x1409b3290, 0x140879df0, 0x1401bb250)
    class Shape
    {
    public:
        bool QValid() const { return ucType < 0xFF; }
        unsigned char QType() const { return ucType; }
        unsigned short QID() const { return usID; }
        const CombatFlagsT<char>& QFlags() const { return Flags; }

    private:
        unsigned short usID;
        unsigned char ucType;
        CombatFlagsT<char> Flags;
    };

    // src: PDB 1.10.155 (members; the size, 0x40)
    struct ShapeData
    {
        unsigned int uiShapeTypeID;
        uint8_t unknown004[0x24];
        void (*pSaveFunction)(BGSSaveGameBuffer*, const Shape&);
        uint8_t unknown030[0x10];
    };

    void Save(BGSSaveGameBuffer* apSaveGameBuffer, const Shape& arShape);
}

// CombatMathUtilities::pShapeDataArray (src: PDB 1.10.155), the table of shape kinds by type, not named in the shared
// map
extern CombatMathUtilities::ShapeData* CombatMathUtilities_pShapeDataArray;

// Saves the shape's kind (an id that stays valid across versions, or all bits set for an invalid shape) and, for a
// valid shape, its id, its flags and then its own data through its kind's save function. The metadata argument is
// unused by these writes and the game's code shows no value for it: written 0.
void CombatMathUtilities::Save(BGSSaveGameBuffer* apSaveGameBuffer, const Shape& arShape)
{
    unsigned int uishapeTypeID = arShape.QValid() ? CombatMathUtilities_pShapeDataArray[arShape.QType()].uiShapeTypeID : 0xFFFFFFFF;
    apSaveGameBuffer->SaveData(&uishapeTypeID, sizeof(uishapeTypeID), 0);
    if (uishapeTypeID != 0xFFFFFFFF)
    {
        unsigned short usshapeID = arShape.QID();
        apSaveGameBuffer->SaveData(&usshapeID, sizeof(usshapeID), 0);
        arShape.QFlags().SaveGame(apSaveGameBuffer);
        CombatMathUtilities_pShapeDataArray[arShape.QType()].pSaveFunction(apSaveGameBuffer, arShape);
    }
}
}   // namespace ns_CombatMathUtilities_Save_Shape

// @f4 0x1408c9d80  game/ai/combat/CombatMathUtilities.cpp:2285
namespace ns_CombatMathUtilities_Load_Shape {
extern "C"
{
    extern unsigned int uiShapeTypeCounter;      // uiShapeTypeCounter
    extern unsigned __int64 CombatMathUtilities_pShapeDataArray;  // pShapeDataArray
}

struct BGSLoadGameBuffer;

struct CombatFlagsT  // src: PDB 1.10.155
{
    unsigned char value;
};

struct Shape  // src: PDB 1.10.155
{
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT Flags;
};

typedef void(__fastcall* ShapeLoadFunction)(BGSLoadGameBuffer*, Shape&);

struct ShapeData  // src: PDB 1.10.155
{
    unsigned int uiShapeTypeID;
    unsigned char padding[0x2C];
    ShapeLoadFunction pLoadFunction;
    unsigned char padding2[8];
};

extern "C"
{
    void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize);
    void CombatFlagsT_char_LoadGame(CombatFlagsT* apFlags, BGSLoadGameBuffer* apBuffer);
}

// CombatMathUtilities::Load  // src: PC_PDB_2019 0x1408c9d80
void CombatMathUtilities_Load_Shape(BGSLoadGameBuffer* apLoadGameBuffer, Shape& arShape)
{
    unsigned int uishapeTypeID = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uishapeTypeID, sizeof(uishapeTypeID), sizeof(uishapeTypeID));

    if (uishapeTypeID != 0xFFFFFFFFu)
    {
        unsigned int typeIndex = 0;
        unsigned int i = 0;
        if (uiShapeTypeCounter != 0)
        {
            ShapeData* pShapeData = (ShapeData*)CombatMathUtilities_pShapeDataArray;
            for (; i < uiShapeTypeCounter; ++i)
            {
                if (pShapeData->uiShapeTypeID == uishapeTypeID)
                {
                    typeIndex = i;
                    break;
                }
                ++pShapeData;
            }
        }
        arShape.ucType = (unsigned char)typeIndex;

        unsigned short usshapeID = 0;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &usshapeID, sizeof(usshapeID), sizeof(usshapeID));
        arShape.usID = usshapeID;

        CombatFlagsT_char_LoadGame(&arShape.Flags, apLoadGameBuffer);

        ShapeData* pShapeData = (ShapeData*)CombatMathUtilities_pShapeDataArray;
        pShapeData[arShape.ucType].pLoadFunction(apLoadGameBuffer, arShape);
    }
    else
    {
        arShape.ucType = 0xFF;
        return;
    }
}
}   // namespace ns_CombatMathUtilities_Load_Shape

// @f4 0x1408c9e60  game/ai/combat/CombatMathUtilities.cpp:2314
namespace ns_CombatMathUtilities_Save_ShapeCollection {
class BGSSaveGameBuffer;
// A growable list of 160-byte entries. Two entries are stored inline at 0x08;
// the high bit of flags marks a heap block instead.  src: reasoned name
struct Entry {
    uint16_t formId;     // 0x00
    uint8_t  typeIndex;  // 0x02
    uint8_t  unk03;      // 0x03
    uint32_t unk04;      // 0x04
    uint32_t unk08;      // 0x08
    uint32_t unk0C;      // 0x0C
    uint32_t unk10;      // 0x10
    uint32_t unk14;      // 0x14
    uint32_t unk18;      // 0x18
    uint32_t unk1C;      // 0x1C
    uint32_t unk20;      // 0x20
    uint32_t unk24;      // 0x24
    uint32_t unk28;      // 0x28
    uint32_t unk2C;      // 0x2C
    uint32_t unk30;      // 0x30
    uint32_t unk34;      // 0x34
    uint32_t unk38;      // 0x38
    uint32_t unk3C;      // 0x3C
    uint32_t unk40;      // 0x40
    uint32_t unk44;      // 0x44
    uint32_t unk48;      // 0x48
    uint32_t unk4C;      // 0x4C
    uint32_t unk50;      // 0x50
    uint32_t unk54;      // 0x54
    uint32_t unk58;      // 0x58
    uint32_t unk5C;      // 0x5C
    uint32_t unk60;      // 0x60
    uint32_t unk64;      // 0x64
    uint32_t unk68;      // 0x68
    uint32_t unk6C;      // 0x6C
    uint32_t unk70;      // 0x70
    uint32_t unk74;      // 0x74
    uint32_t unk78;      // 0x78
    uint32_t unk7C;      // 0x7C
    uint32_t unk80;      // 0x80
    uint32_t unk84;      // 0x84
    uint32_t unk88;      // 0x88
    uint32_t unk8C;      // 0x8C
    uint32_t unk90;      // 0x90
    uint32_t unk94;      // 0x94
    uint32_t unk98;      // 0x98
    uint32_t unk9C;      // 0x9C
};

class ShapeCollection {
public:
    Entry* Get(uint32_t index) {
        Entry* items = inlineItems;
        if (!(flags & 0x80000000u))
            items = heapItems;
        return &items[index];
    }

    uint32_t flags;                 // 0x00
    uint32_t unk04;                 // 0x04
    union {
        Entry* heapItems;           // 0x08
        Entry inlineItems[2];       // 0x08
    };
    uint32_t count;                 // 0x148
};

extern void BGSSaveGameBuffer_SaveVariableSizedValue(void* writer, uint32_t value);
extern void CombatMathUtilities_Save_Shape(void* writer, Entry* entry);

void CombatMathUtilities_Save_ShapeCollection(BGSSaveGameBuffer* apSaveGameBuffer, ShapeCollection* arShapeCollection) {
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, arShapeCollection->count);
    for (uint32_t index = 0; index < arShapeCollection->count; index++) {
        Entry* entry = arShapeCollection->Get(index);
        CombatMathUtilities_Save_Shape(apSaveGameBuffer, entry);
    }
}
}   // namespace ns_CombatMathUtilities_Save_ShapeCollection

// @f4 0x1408c9ee0  game/ai/combat/CombatMathUtilities.cpp:2325
namespace ns_CombatMathUtilities_Load_ShapeCollection {

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

namespace CombatMathUtilities {

// The common head of every combat shape.  src: PC_PDB_2019 CombatMathUtilities::Shape
class Shape {
public:
    uint16_t usID;
    uint8_t ucType;
    int8_t Flags;
};

// Storage big enough for any shape.  src: PC_PDB_2019 CombatMathUtilities::GenericShape
class __declspec(align(16)) GenericShape {
public:
    GenericShape() { GetShape().ucType = 0xff; }

    Shape& GetShape() { return *reinterpret_cast<Shape*>(pBuffer); }

    uint8_t pBuffer[160];
};

// A BSTSmallArray<GenericShape, 2>.
class Unknown_Array {
public:
    GenericShape* Data()
    {
        if (allocator.capacityAndFlag & 0x80000000) {
            return reinterpret_cast<GenericShape*>(&local);
        }
        return static_cast<GenericShape*>(heap);
    }

    void Clear()
    {
        if (Data()) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[320];
    };
    BSTArrayBase base;
};

// A set of combat shapes.  src: PC_PDB_2019 CombatMathUtilities::ShapeCollection
class ShapeCollection {
public:
    Unknown_Array ShapeArray;
};

void Load(BGSLoadGameBuffer* apLoadGameBuffer, Shape& arShape);
void Load(BGSLoadGameBuffer* apLoadGameBuffer, ShapeCollection& arShapeCollection);

// Reads the shapes of a collection from a save game.  src: PC_PDB_2019 0x1408c9ee0
void Load(BGSLoadGameBuffer* apLoadGameBuffer, ShapeCollection& arShapeCollection)
{
    arShapeCollection.ShapeArray.Clear();
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < count; ++i) {
        GenericShape shape;
        Load(apLoadGameBuffer, shape.GetShape());
        Unknown_Array& shapes = arShapeCollection.ShapeArray;
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_320_vftable;
        functor.allocator = &shapes.allocator;
        uint32_t index = shapes.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), shapes.allocator.capacityAndFlag & 0x7fffffff, sizeof(GenericShape));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&shapes.Data()[index]) GenericShape(shape);
        }
    }
}

}
}   // namespace ns_CombatMathUtilities_Load_ShapeCollection

// @f4 0x1408ca350  game/ai/combat/CombatMathUtilities.cpp:2206
namespace ns_CombatMathUtilities_Shutdown {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t uiShapeTypeCounter;
extern void* CombatMathUtilities_pShapeDataArray;
extern void* CombatMathUtilities_pCheckIntersectionFunctionArray;
extern void* CombatMathUtilities_pCalculateDistanceFunctionArray;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void CombatMathUtilities_Shutdown()
{
    uint32_t i = 0;
    if (i < uiShapeTypeCounter)
    {
        do
        {
            void* value = ((void**)CombatMathUtilities_pCheckIntersectionFunctionArray)[i];
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
            void* value2 = ((void**)CombatMathUtilities_pCalculateDistanceFunctionArray)[i];
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
            ++i;
        } while (i < uiShapeTypeCounter);
    }
    void* value3 = CombatMathUtilities_pCheckIntersectionFunctionArray;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 0);
    void* value4 = CombatMathUtilities_pCalculateDistanceFunctionArray;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value4, 0);
    void* value5 = CombatMathUtilities_pShapeDataArray;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
}
}   // namespace ns_CombatMathUtilities_Shutdown

// @f4 0x1408cb7a0  game/ai/combat/CombatMathUtilities.cpp:1499
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword4To0And8To4AndCTo8(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[1];
    dest[1] = src[2];
    dest[2] = src[3];
    return dest;
}

// @f4 0x1408cc180  game/ai/combat/CombatMathUtilities.cpp:1726
namespace ns_CombatMathUtilities_UpdateSimplex {
struct NiPoint3 {
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 Cross(const NiPoint3& other) const {
        return NiPoint3(y * other.z - z * other.y,
                        z * other.x - x * other.z,
                        x * other.y - y * other.x);
    }

    float Dot(const NiPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct SimplexStorage {
    unsigned capacityAndLocal;
    union {
        NiPoint3* heap;
        unsigned char localStorage[4 * sizeof(NiPoint3)];
    };
};

struct Simplex : SimplexStorage, BSTArrayBase {
    NiPoint3& operator[](unsigned i) {
        return (capacityAndLocal >> 31 ? reinterpret_cast<NiPoint3*>(localStorage) : heap)[i];
    }
};

extern void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(Simplex* simplex, unsigned first, unsigned count);

bool CombatMathUtilities_UpdateSimplex(Simplex* arSimplex, NiPoint3& arDirection)
{
    bool containsOrigin = false;
    const NiPoint3 a = (*arSimplex)[arSimplex->size - 1];
    const NiPoint3 ao = -a;

    if (arSimplex->size == 4) {
        const NiPoint3& b = (*arSimplex)[2];
        const NiPoint3& c = (*arSimplex)[1];
        const NiPoint3& d = (*arSimplex)[0];
        const NiPoint3 ab = b - a;
        const NiPoint3 ac = c - a;
        const NiPoint3 ad = d - a;
        const NiPoint3 abc = ab.Cross(ac);
        const NiPoint3 acd = ac.Cross(ad);
        const NiPoint3 adb = ad.Cross(ab);

        bool outsideABC = abc.Dot(ao) > 0.0f;
        bool outsideACD = acd.Dot(ao) > 0.0f;
        bool outsideADB = adb.Dot(ao) > 0.0f;

        if (!outsideABC && !outsideACD && !outsideADB) {
            containsOrigin = true;
        } else if (outsideABC) {
            BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(arSimplex, 0, 1);
            arDirection = abc;
            containsOrigin = CombatMathUtilities_UpdateSimplex(arSimplex, arDirection);
        } else if (outsideACD) {
            BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(arSimplex, 2, 1);
            arDirection = acd;
            containsOrigin = CombatMathUtilities_UpdateSimplex(arSimplex, arDirection);
        } else if (outsideADB) {
            BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(arSimplex, 1, 1);
            arDirection = adb;
            containsOrigin = CombatMathUtilities_UpdateSimplex(arSimplex, arDirection);
        }
    } else if (arSimplex->size == 3) {
        const NiPoint3& b = (*arSimplex)[1];
        const NiPoint3& c = (*arSimplex)[0];
        const NiPoint3 ab = b - a;
        const NiPoint3 ac = c - a;
        const NiPoint3 abc = ab.Cross(ac);

        if (abc.Cross(ac).Dot(ao) > 0.0f) {
            if (ac.Dot(ao) > 0.0f) {
                BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(arSimplex, 1, 1);
                arDirection = ac.Cross(ao).Cross(ac);
            } else if (ab.Dot(ao) > 0.0f) {
                BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(arSimplex, 0, 1);
                arDirection = ab.Cross(ao).Cross(ab);
            } else {
                BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(arSimplex, 0, 2);
                arDirection = ao;
            }
        } else if (ab.Cross(abc).Dot(ao) > 0.0f) {
            if (ab.Dot(ao) > 0.0f) {
                BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(arSimplex, 0, 1);
                arDirection = ab.Cross(ao).Cross(ab);
            } else {
                BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(arSimplex, 0, 2);
                arDirection = ao;
            }
        } else if (abc.Dot(ao) > 0.0f) {
            arDirection = abc;
        } else {
            NiPoint3& first = (*arSimplex)[1];
            NiPoint3& second = (*arSimplex)[0];
            NiPoint3 temp;
            temp = first;
            first = second;
            second = temp;
            arDirection = -abc;
        }
    } else {
        const NiPoint3 ab = (*arSimplex)[0] - a;
        if (ab.Dot(ao) > 0.0f) {
            arDirection = ab.Cross(ao).Cross(ab);
        } else {
            BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove(arSimplex, 0, 1);
            arDirection = ao;
        }
    }
    return containsOrigin;
}
}   // namespace ns_CombatMathUtilities_UpdateSimplex

// @f4 0x1408cd250  game/ai/combat/CombatMathUtilities.cpp:1967
namespace ns_CombatMathUtilities_CheckShapeID {
// Same code as 0x14123bb80 (matched). Original name unknown.

struct GenericShape {
    uint16_t unk00;
};

bool CombatMathUtilities_CheckShapeID(GenericShape* arShape, uint16_t ausShapeID)
{
    return arShape->unk00 == ausShapeID;
}
}   // namespace ns_CombatMathUtilities_CheckShapeID

// @f4 0x1408cd290  game/ai/combat/CombatMathUtilities.cpp:2366
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CreateRandomShape {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType, CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType, CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType, CombatMathUtilities_ShapeT_uiShapeType_Sphere, CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone, CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType, CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType, CombatMathUtilities_ShapeT_uiShapeType_Box_2, CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point, CombatMathUtilities_ShapeT_uiShapeType_AABB, CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int auiMax);
float Float0To1();
float Float(float afMin, float afMax);
}

namespace CombatMathUtilities {

class Shape {
public:
  // The shape header contains a one-byte type followed by a signed flag byte.
  // Type and the separate initialization paths are inferred from the compiled code.
  struct Type {
    uint8_t value;
    Type() {}
    Type(uint8_t v) : value(v) {}
  };
  explicit Shape(uint32_t aeType) : usShapeID(0), ucType(static_cast<uint8_t>(aeType)), ucFlags(0) {}
  Shape(uint32_t aeType, char flags) : usShapeID(0), ucFlags(flags) {
    ucType.value = static_cast<uint8_t>(aeType);
  }
  explicit Shape(Type type) : ucType(type), ucFlags(0) {
    // Q14: clear the two bytes of the shape ID independently of the flag byte.
    // An ordinary zero assignment lets MSVC 2012 fold away the subsequent flag mask.
    // This spelling preserves the mask and the byte-wide clear. Original spelling unknown.
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&usShapeID);
    std::fill(bytes, bytes + sizeof(usShapeID), 0);
  }
  void SetSwept(bool abSwept) {
    if (abSwept)
      ucFlags |= 2;
    else
      ucFlags &= ~2;
  }
  uint16_t usShapeID;
  Type ucType;
  char ucFlags;
};

class LineSegment {
public:
  static float SquaredLength(const NiPoint3& v) { const NiPoint3 d(v); return d.y*d.y + d.x*d.x + d.z*d.z; }
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : kStart(arStart), kDirection(arEnd - arStart), fLengthSquared(SquaredLength(kDirection)) {}
  static LineSegment FromEndpoints(const NiPoint3& start, const NiPoint3& end) {
    const NiPoint3 dir = end - start;
    LineSegment seg;
    seg.kStart = start;
    seg.kDirection = dir;
    seg.fLengthSquared = dir.Dot(dir);
    return seg;
  }
  LineSegment() {}
  NiPoint3 kStart;
  NiPoint3 kDirection;
  float fLengthSquared;
};

class Point : public Shape {
public:
  explicit Point(const NiPoint3 &arPoint) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType), kPoint(arPoint) {}
  NiPoint3 kPoint;
};

class Sphere : public Shape {
public:
  Sphere(const NiPoint3 &arCenter, float afRadius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), kCenter(arCenter), fRadius(afRadius) {}
  NiPoint3 kCenter;
  float fRadius;
};

class Capsule : public Shape {
public:
  Capsule(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), kSegment(arStart, arEnd), fRadius(afRadius) {}
  Capsule(const LineSegment &arSegment, float afRadius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), kSegment(arSegment), fRadius(afRadius) {}
  LineSegment kSegment;
  float fRadius;
};

class Cone : public Shape {
public:
  Cone(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afStartRadius, float afEndRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType), kSegment(arStart, arEnd), fStartRadius(afStartRadius), fEndRadius(afEndRadius) {}
  Cone(const LineSegment &arSegment, float afStartRadius, float afEndRadius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType), kSegment(arSegment), fStartRadius(afStartRadius), fEndRadius(afEndRadius) {}
  LineSegment kSegment;
  float fStartRadius;
  float fEndRadius;
};

// A swept cylinder reads the segment start at +4, the direction at +16 and the radius at +32.
// The non-swept shape is a cone with the same radius at both ends.
class Cylinder : public Cone {
public:
  Cylinder(const LineSegment& s, float r) : Cone(s, r, r) {}
  Cylinder(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Cone(arStart, arEnd, afRadius, afRadius) {}
};

class AABB : public Shape {
public:
  AABB(const NiPoint3 &arMin, const NiPoint3 &arMax) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType), kMin(arMin), kMax(arMax) {}
  NiPoint3 kMin;
  NiPoint3 kMax;
};

class Box : public Shape {
public:
  Box(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afWidth, float afHeight);
  NiMatrix3 kAxes;
  NiPoint3 kCenter;
  NiPoint3 kExtents;
};

class Plane {
public:
  Plane(const NiPoint3 &arPoint, const NiPoint3 &arNormal) : kNormal(arNormal) {
    kNormal.Unitize();
    fConstant = arPoint.Dot(kNormal);
  }
  NiPoint3 kNormal;
  float fConstant;
};

class HalfSpace : public Shape {
public:
  HalfSpace(const NiPoint3 &arPoint, const NiPoint3 &arNormal)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType), kPlane(arPoint, arNormal), kPoint(arPoint) {}
  Plane kPlane;
  NiPoint3 kPoint;
};

template <class T> struct SweptShapeType;
template <> struct SweptShapeType<Point> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Point; } };
template <> struct SweptShapeType<Sphere> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Sphere; } };
template <> struct SweptShapeType<Capsule> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule; } };
template <> struct SweptShapeType<Cone> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone; } };
template <> struct SweptShapeType<AABB> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_AABB; } };
template <> struct SweptShapeType<Box> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box_2; } };
template <> struct SweptShapeType<HalfSpace> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_HalfSpace; } };

template <class T> class SweptShape : public Shape {
public:
  SweptShape(const T &arShape, const NiPoint3 &arSweep, bool abFlag)
      : Shape(SweptShapeType<T>::Get(), 0), kShape(arShape), kSweep(arSweep) {
    SetSwept(abFlag);
  }
  T kShape;
  NiPoint3 kSweep;
};

// Swept boxes clear the swept flag in both this function and distance dispatch.
// The box path initializes the type and flag before clearing the shape identifier.
template <> class SweptShape<Box> : public Shape {
public:
  SweptShape(const Box& arShape, const NiPoint3& arSweep, bool abFlag)
    : Shape(Type(static_cast<uint8_t>(SweptShapeType<Box>::Get()))), kShape(arShape), kSweep(arSweep) {
    SetSwept(abFlag);
  }
  Box kShape;
  NiPoint3 kSweep;
};

// A swept cylinder is stored as a swept cone with equal radii.
template <> class SweptShape<Cylinder> : public SweptShape<Cone> {
public:
  SweptShape(const Cylinder &arShape, const NiPoint3 &arSweep, bool abFlag)
      : SweptShape<Cone>(Cone(arShape.kSegment.kStart, arShape.kSegment.kDirection + arShape.kSegment.kStart, arShape.fStartRadius, arShape.fStartRadius),
                         arSweep, abFlag) {}
};

class GenericShape {
public:
  template <class T> GenericShape(const T &arShape) { memcpy_s(pBuffer, sizeof(pBuffer), &arShape, sizeof(T)); }
  unsigned char pBuffer[160];
};

void CreateRandomShape(GenericShape &arShape);

}

// src: PC_PDB_2019 0x1408cd290
void CombatMathUtilities::CreateRandomShape(CombatMathUtilities::GenericShape &arShape) {
  unsigned int uiType = BSRandom::UnsignedInt(8);
  bool bSwept = !(BSRandom::Float0To1() > 0.5f);
  // The box constructor takes references to the endpoints.
  const NiPoint3 kStart(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
  NiPoint3 randomPoint1(kStart);
  const NiPoint3 kEnd(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
  NiPoint3 randomPoint2(kEnd);
  NiPoint3 kSweep(BSRandom::Float(-50.0f, 50.0f), BSRandom::Float(-50.0f, 50.0f), BSRandom::Float(-50.0f, 50.0f));
  float fRadius1 = BSRandom::Float(1.0f, 33.0f);
  float fRadius2 = BSRandom::Float(0.0f, 33.0f);
  switch (uiType) {
  case 1:
    arShape = bSwept ? GenericShape(SweptShape<Sphere>(Sphere(kStart, fRadius1), kSweep, false))
                     : GenericShape(Sphere(kStart, fRadius1));
    break;
  case 2:
    arShape = bSwept ? GenericShape(SweptShape<Capsule>(Capsule(LineSegment::FromEndpoints(kStart, kEnd), fRadius1), kSweep, false))
                     : GenericShape(Capsule(kStart, kEnd, fRadius1));
    break;
  case 3:
    arShape = bSwept ? GenericShape(SweptShape<Cone>(Cone(LineSegment(kStart, kEnd), fRadius1, fRadius2), kSweep, false))
                     : GenericShape(Cone(kStart, kEnd, fRadius1, fRadius2));
    break;
  case 4:
    arShape = bSwept ? GenericShape(SweptShape<Cylinder>(Cylinder(LineSegment::FromEndpoints(kStart, kEnd), fRadius1), kSweep, false))
                     : GenericShape(Cone(kStart, kEnd, fRadius1, fRadius1));
    break;
  case 5:
    arShape = bSwept ? GenericShape(SweptShape<AABB>(AABB(NiPoint3(!(kStart.x >= kEnd.x) ? kStart.x : kEnd.x, !(kStart.y >= kEnd.y) ? kStart.y : kEnd.y, !(kStart.z >= kEnd.z) ? kStart.z : kEnd.z), NiPoint3(kStart.x > kEnd.x ? kStart.x : kEnd.x, kStart.y > kEnd.y ? kStart.y : kEnd.y, kStart.z > kEnd.z ? kStart.z : kEnd.z)), kSweep, false))
                     : GenericShape(AABB(NiPoint3(!(kStart.x >= kEnd.x) ? kStart.x : kEnd.x, !(kStart.y >= kEnd.y) ? kStart.y : kEnd.y, !(kStart.z >= kEnd.z) ? kStart.z : kEnd.z), NiPoint3(kStart.x > kEnd.x ? kStart.x : kEnd.x, kStart.y > kEnd.y ? kStart.y : kEnd.y, kStart.z > kEnd.z ? kStart.z : kEnd.z)));
    break;
  case 6:
    arShape = bSwept ? GenericShape(SweptShape<Box>(Box(randomPoint1, randomPoint2, fRadius1, fRadius2), kSweep, false))
                     : GenericShape(Box(randomPoint1, randomPoint2, fRadius1, fRadius2));
    break;
  case 7: {
    const NiPoint3 point(kStart), normal(kEnd), sweep(kSweep);
    arShape = bSwept ? GenericShape(SweptShape<HalfSpace>(HalfSpace(point, normal), sweep, false))
                     : GenericShape(HalfSpace(point, normal));
    break;
  }
  default:
    arShape = bSwept ? GenericShape(SweptShape<Point>(Point(kStart), kSweep, false)) : GenericShape(Point(kStart));
    break;
  }
}
}   // namespace ns_CombatMathUtilities_CreateRandomShape
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408ce2e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatMathUtilities_lambda_4977c004_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatMathUtilities_lambda_4977c004_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatMathUtilities_lambda_4977c004_operator_call

// @f4 0x1408ce360  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatMathUtilities_lambda_84724882_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatMathUtilities_lambda_84724882_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatMathUtilities_lambda_84724882_operator_call

// @f4 0x1408ce3f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatMathUtilities_lambda_52645c70_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatMathUtilities_lambda_52645c70_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatMathUtilities_lambda_52645c70_operator_call

// @f4 0x1408ce410  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool CombatMathUtilities_lambda_52645c70_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}

// @f4 0x1408ce460  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatMathUtilities_lambda_026cca66_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatMathUtilities_lambda_026cca66_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatMathUtilities_lambda_026cca66_operator_call

// @f4 0x1408ce4b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatMathUtilities_lambda_026cca66_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatMathUtilities_lambda_026cca66_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatMathUtilities_lambda_026cca66_helper_func_cdecl

// @f4 0x1408ce510  game/ai/combat/CombatMathUtilities.h:321
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_2C {
    char bytes[0xa0];

    BlockA0_2C* CombatMathUtilities_GenericShape_ctor_SweptShape_AABB(const void* source);
};

// Copies 0x2c bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_2C* BlockA0_2C::CombatMathUtilities_GenericShape_ctor_SweptShape_AABB(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x2c);
    return this;
}

// @f4 0x1408ce540  game/ai/combat/CombatMathUtilities.h:321
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_80 {
    char bytes[0xa0];

    BlockA0_80* CombatMathUtilities_GenericShape_ctor_SweptShape_Box(const void* source);
};

// Copies 0x80 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_80* BlockA0_80::CombatMathUtilities_GenericShape_ctor_SweptShape_Box(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x80);
    return this;
}

// @f4 0x1408ce570  game/ai/combat/CombatMathUtilities.h:321
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_34 {
    char bytes[0xa0];

    BlockA0_34* CombatMathUtilities_GenericShape_ctor_SweptShape_Capsule(const void* source);
};

// Copies 0x34 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_34* BlockA0_34::CombatMathUtilities_GenericShape_ctor_SweptShape_Capsule(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x34);
    return this;
}

// @f4 0x1408ce5a0  game/ai/combat/CombatMathUtilities.h:321
// src: reasoned name. A 0xa0-byte record whose first 0x38 bytes are copied from a smaller source.
struct BlockA0 {
    char bytes[0xa0];

    BlockA0* CombatMathUtilities_GenericShape_ctor_SweptShape_Cone(const void* source);
};

// Copies 0x38 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0* BlockA0::CombatMathUtilities_GenericShape_ctor_SweptShape_Cone(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x38);
    return this;
}

// @f4 0x1408ce5d0  game/ai/combat/CombatMathUtilities.h:321
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct BlockA0_30 {
    char bytes[0xa0];

    BlockA0_30* CombatMathUtilities_GenericShape_ctor_SweptShape_HalfSpace(const void* source);
};

// Copies 0x30 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_30* BlockA0_30::CombatMathUtilities_GenericShape_ctor_SweptShape_HalfSpace(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x30);
    return this;
}

// @f4 0x1408ce600  game/ai/combat/CombatMathUtilities.h:321
void* CombatMathUtilities_GenericShape_ctor_SweptShape_Point(void* destination, const void* source)
{
    memcpy_s(destination, 0xa0, source, 0x20);
    return destination;
}

// @f4 0x1408ce630  game/ai/combat/CombatMathUtilities.h:321
namespace ns_CombatMathUtilities_GenericShape_ctor_SweptShape_Sphere {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct GenericShape {
    char bytes[0xa0];

    GenericShape* CombatMathUtilities_GenericShape_ctor_SweptShape_Sphere(const void* source);
};

// Copies 0x24 bytes from the source into the record (one instance of a block-copy helper) and returns this.
GenericShape* GenericShape::CombatMathUtilities_GenericShape_ctor_SweptShape_Sphere(const void* arShape)
{
    memcpy_s(this, 0xa0, arShape, 0x24);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_SweptShape_Sphere

// @f4 0x1408ce660  game/ai/combat/CombatMathUtilities.h:321
// src: reasoned name. A 0xa0-byte record whose first 0x1c bytes are copied from a smaller source.
struct BlockA0_1C {
    char bytes[0xa0];

    BlockA0_1C* CombatMathUtilities_GenericShape_ctor_AABB(const void* source);
};

// Copies 0x1c bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_1C* BlockA0_1C::CombatMathUtilities_GenericShape_ctor_AABB(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x1c);
    return this;
}

// @f4 0x1408ce690  game/ai/combat/CombatMathUtilities.h:321
namespace ns_CombatMathUtilities_GenericShape_ctor_Capsule {
// src: reasoned name. A 0xa0-byte plain record filled by a block copy.
struct GenericShape {
    char bytes[0xa0];

    GenericShape* CombatMathUtilities_GenericShape_ctor_Capsule(const void* source);
};

// Copies 0x24 bytes from the source into the record (one instance of a block-copy helper) and returns this.
GenericShape* GenericShape::CombatMathUtilities_GenericShape_ctor_Capsule(const void* arShape)
{
    memcpy_s(this, 0xa0, arShape, 0x24);
    return this;
}
}   // namespace ns_CombatMathUtilities_GenericShape_ctor_Capsule

// @f4 0x1408ce6c0  game/ai/combat/CombatMathUtilities.h:321
// src: reasoned name. A 0xa0-byte record whose first 0x20 bytes are copied from a smaller source.
struct BlockA0_20 {
    char bytes[0xa0];

    BlockA0_20* CombatMathUtilities_GenericShape_ctor_HalfSpace(const void* source);
};

// Copies 0x20 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_20* BlockA0_20::CombatMathUtilities_GenericShape_ctor_HalfSpace(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x20);
    return this;
}

// @f4 0x1408ce6f0  game/ai/combat/CombatMathUtilities.h:321
// src: reasoned name. A 0xa0-byte record whose first 0x10 bytes are copied from a smaller source.
struct BlockA0_10 {
    char bytes[0xa0];

    BlockA0_10* CombatMathUtilities_GenericShape_ctor_Point(const void* source);
};

// Copies 0x10 bytes from the source into the record (one instance of a block-copy helper) and returns this.
BlockA0_10* BlockA0_10::CombatMathUtilities_GenericShape_ctor_Point(const void* source)
{
    memcpy_s(this, 0xa0, source, 0x10);
    return this;
}

// @f4 0x14091ce80  game/ai/combat/CombatMathUtilities.cpp:2026
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_AABB {
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Line;
class LineSegment;
class AABB;

template <class ShapeT>
class SweptShape;

// The functions of one shape type.
struct ShapeFunctions
{
    uint32_t nameHash;
    void (*getPosition)(const Shape& shape, NiPoint3& position);
    void (*setPosition)(Shape& shape, const NiPoint3& position);
    bool (*calculateLineIntersection)(const Line& line, const Shape& shape, float& entry, float& exit);
    bool (*calculateSegmentIntersection)(const LineSegment& segment, const Shape& shape, float& entry, float& exit);
    void (*save)(BGSSaveGameBuffer* buffer, const Shape& shape);
    void (*load)(BGSLoadGameBuffer* buffer, Shape& shape);
    uint64_t unk38;
};

}

extern CombatMathUtilities::ShapeFunctions* CombatMathUtilities_pShapeDataArray;    // the table, indexed by shape type

namespace CombatMathUtilities {

// src: reasoned name (the shape table's line entry; for HalfSpace the table holds CalculateIntersection)
// Without a version of its own a shape goes through the table again.
template <class ShapeT>
bool CalculateIntersection(const Line& arLine, const Shape& arShape, float& arfIntersection1, float& arfIntersection2)
{
    return CombatMathUtilities_pShapeDataArray[arShape.type].calculateLineIntersection(arLine, arShape, arfIntersection1, arfIntersection2);
}

template bool CalculateIntersection<SweptShape<SweptShape<AABB> >>(const Line& line, const Shape& shape, float& entry, float& exit);

}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_AABB

// @f4 0x14091cea0  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Box {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_Box(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Box
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cec0  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Capsule {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_Capsule(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Capsule
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cee0  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Cone {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_Cone(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Cone
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf00  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_HalfSpace {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_HalfSpace(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_HalfSpace
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf20  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Point {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_Point(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Point
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf40  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Sphere {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_Sphere(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Sphere
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf60  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_AABB_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_AABB_2(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_AABB_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cf80  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Box_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_Box_2(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Box_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cfa0  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Capsule_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_Capsule_2(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Capsule_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cfc0  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Cone_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_Cone_2(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Cone_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091cfe0  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_HalfSpace_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_HalfSpace_2(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_HalfSpace_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d000  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Point_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_Point_2(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Point_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d020  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Sphere_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_SweptShape_Sphere_2(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_SweptShape_Sphere_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d040  game/ai/combat/CombatMathUtilities.cpp:2026
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_AABB {
namespace CombatMathUtilities {
class Shape;
class AABB;
class Line;
}

// Clips the range of a line, given as fractions of its direction, to a box; false when nothing is left.
bool CombatMathUtilities_CalculateIntersectionInternal(const CombatMathUtilities::Line& line, const CombatMathUtilities::AABB& box, float& entry, float& exit);

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeT>
bool CalculateIntersection(const Line& line, const Shape& shape, float& entry, float& exit);

// src: reasoned name (the shape table's line entry of AABB; for HalfSpace the table holds CalculateIntersection)
template <>
bool CalculateIntersection<AABB>(const Line& line, const Shape& shape, float& entry, float& exit)
{
    entry = -FLT_MAX;
    exit = FLT_MAX;
    return CombatMathUtilities_CalculateIntersectionInternal(line, static_cast<const AABB&>(shape), entry, exit);
}

}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_AABB

// @f4 0x14091d060  game/ai/combat/CombatMathUtilities.cpp:2026
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_Line_Box();

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Box(void)
{
    CombatMathUtilities_CalculateIntersection_Line_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Box

// @f4 0x14091d070  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_Capsule {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_Capsule(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_Capsule
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d090  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Cone {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Cone(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Cone
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d0b0  game/ai/combat/CombatMathUtilities.cpp:2026
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_Line_HalfSpace();

void CombatMathUtilities_CalculateLineIntersection_HalfSpace(void)
{
    CombatMathUtilities_CalculateIntersection_Line_HalfSpace();
    return;
}

// @f4 0x14091d0c0  game/ai/combat/CombatMathUtilities.cpp:2026
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Point {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Point(void* arLine, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[3](arLine, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Point
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d0e0  game/ai/combat/CombatMathUtilities.cpp:2026
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_Line_Sphere();

void CombatMathUtilities_CalculateLineIntersection_CombatMathUtilities_Sphere(void)
{
    CombatMathUtilities_CalculateIntersection_Line_Sphere();
    return;
}

// @f4 0x14091d0f0  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_AABB {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_AABB(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_AABB
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d110  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Box {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Box(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Box
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d130  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Capsule {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Capsule(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Capsule
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d150  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Cone {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Cone(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Cone
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d170  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_HalfSpace {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_HalfSpace(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_HalfSpace
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d190  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Point {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Point(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Point
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d1b0  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Sphere {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Sphere(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Sphere
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d1d0  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_AABB_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_AABB_2(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_AABB_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d1f0  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Box_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Box_2(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Box_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d210  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Capsule_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Capsule_2(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Capsule_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d230  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Cone_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Cone_2(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Cone_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d250  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_HalfSpace_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_HalfSpace_2(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_HalfSpace_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d270  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Point_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Point_2(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Point_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d290  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Sphere_2 {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Sphere_2(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_SweptShape_Sphere_2
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d2b0  game/ai/combat/CombatMathUtilities.cpp:2038
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_AABB {
namespace CombatMathUtilities {
class Shape;
class AABB;

class Line
{
public:
    NiPoint3 origin;
    NiPoint3 direction;
};

class LineSegment : public Line
{
public:
    float lengthSquared;
};
}

// Clips the range of a line, given as fractions of its direction, to a box; false when nothing is left.
bool CombatMathUtilities_CalculateIntersectionInternal(const CombatMathUtilities::Line& line, const CombatMathUtilities::AABB& box, float& entry, float& exit);

namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeT>
bool CalculateIntersection(const LineSegment& segment, const Shape& shape, float& entry, float& exit);

// src: reasoned name (the shape table's line segment entry of AABB; for HalfSpace the table holds CalculateIntersection)
template <>
bool CalculateIntersection<AABB>(const LineSegment& segment, const Shape& shape, float& entry, float& exit)
{
    entry = 0.0f;
    exit = 1.0f;
    return CombatMathUtilities_CalculateIntersectionInternal(segment, static_cast<const AABB&>(shape), entry, exit);
}

}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_AABB

// @f4 0x14091d2d0  game/ai/combat/CombatMathUtilities.cpp:2038
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_LineSegment_Box();

void CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_Box(void)
{
    CombatMathUtilities_CalculateIntersection_LineSegment_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_CombatMathUtilities_Box

// @f4 0x14091d2e0  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_Capsule {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_Capsule(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_Capsule
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d300  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_Cone {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_Cone(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_Cone
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d320  game/ai/combat/CombatMathUtilities.cpp:2038
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_LineSegment_HalfSpace();

void CombatMathUtilities_CalculateSegmentIntersection_HalfSpace(void)
{
    CombatMathUtilities_CalculateIntersection_LineSegment_HalfSpace();
    return;
}

// @f4 0x14091d330  game/ai/combat/CombatMathUtilities.cpp:2038
#pragma push_macro("DISPATCH_TABLE_145A5CF48")
namespace ns_CombatMathUtilities_CalculateSegmentIntersection_Point {
#ifndef DISPATCH_TABLE_145A5CF48
#define DISPATCH_TABLE_145A5CF48
typedef void (*DispatchHandler)(void*, const DispatchKey*, void*, void*);
struct DispatchEntry { DispatchHandler handlers[8]; };
extern DispatchEntry* CombatMathUtilities_pShapeDataArray;
#endif

void CombatMathUtilities_CalculateSegmentIntersection_Point(void* arSegment, const DispatchKey* arShape, void* arfIntersection1, void* arfIntersection2)
{
    CombatMathUtilities_pShapeDataArray[arShape->kind].handlers[4](arSegment, arShape, arfIntersection1, arfIntersection2);
}
}   // namespace ns_CombatMathUtilities_CalculateSegmentIntersection_Point
#pragma pop_macro("DISPATCH_TABLE_145A5CF48")

// @f4 0x14091d350  game/ai/combat/CombatMathUtilities.cpp:2038
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CalculateIntersection_LineSegment_Sphere();

void CombatMathUtilities_CalculateSegmentIntersection_Sphere(void)
{
    CombatMathUtilities_CalculateIntersection_LineSegment_Sphere();
    return;
}

// @f4 0x14091d360  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB {
struct NiPoint3 {
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};

struct SweptBox {
  unsigned shapeData[2];
  NiPoint3 minimum, maximum, sweep;
};
struct SweptBoundsPair {
  unsigned shapeType;
  SweptBox box;
  NiPoint3 sweep;
};
extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const SweptBox &, const NiPoint3 &);

struct SweptBounds {
  NiPoint3 normal, minimum, maximum, edge[2];
};

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_AABB(const SweptBoundsPair &arShape1,
                            const SweptBounds &arShape2,
                            const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1.box, arDirection);
  if (arShape1.sweep.dot(arDirection) > 0.0f)
    support1 += arShape1.sweep;

  const NiPoint3 opposite = -arDirection;
  NiPoint3 right(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
                      opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
                      opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return support1 - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB

// @f4 0x14091d5a0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct SweptBox {
  unsigned shapeData[2];
  NiPoint3 minimum, maximum, sweep;
};
struct SweptBoundsPair {
  unsigned shapeType;
  SweptBox box;
  NiPoint3 sweep;
};
extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const SweptBox &, const NiPoint3 &);

struct NiMatrix3 {
  float x, y, z;
  float w;
  operator NiPoint3() const { return NiPoint3(x, y, z); }
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 Center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

// src: support routines for the two component shapes and their directed edges
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box(const SweptBoundsPair &arShape1,
                                       const SweptOrientedBox &arShape2,
                                       const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1.box, arDirection);
    if (arShape1.sweep.dot(arDirection) > 0.0f)
      supportPoint += arShape1.sweep;
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Box(arShape2.box, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box

// @f4 0x14091d7b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule

// @f4 0x14091d9a0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone

// @f4 0x14091db90  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace

// @f4 0x14091dd80  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0xc];
    Vec3 c0c;
    Vec3 v1;
    Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* obj, const Vec3* dir);

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(const LocalB* b, float dx, float dy, float dz) {
    Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, const LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point

// @f4 0x14091e180  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[11];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_2

// @f4 0x14091e370  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_2(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_2

// @f4 0x14091e520  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_2(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_2

// @f4 0x14091e6d0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_2(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_2

// @f4 0x14091e880  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_2(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_2

// @f4 0x14091ea30  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[11];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_2

// @f4 0x14091ebc0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_3 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[11];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_3

// @f4 0x14091ece0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_3 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

namespace CombatMathUtilities {
struct BoxAxis { float x, y, z, w; };
class __declspec(align(16)) Box {
public:
    BoxAxis origin, axes[3];
    NiPoint3 center;
    float extents[3];
};
template<class Shape> class SweptShape {
public:
    unsigned type;
    Shape shape;
    NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box& arBox, const NiPoint3& arDirection);
template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

class AABB {
public:
    unsigned type;
    NiPoint3 minimum, maximum;
};
extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const SweptShape<AABB>& arSweptShape, const NiPoint3& arDirection);

template<>
// src: PC_PDB_2019 0x14091ece0
NiPoint3 CalculateSupport(const SweptShape<SweptShape<AABB> >& arShape1, const Box& arShape2,
                          const NiPoint3& arDirection) {
    NiPoint3 support1;
    {
        NiPoint3 point = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1.shape, arDirection);
        if (arShape1.sweep.dot(arDirection) > 0.0f)
            point += arShape1.sweep;
        support1 = point;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2, NiPoint3(-arDirection.x, -arDirection.y, -arDirection.z));
    return support1 - support2;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_3

// @f4 0x14091ee10  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_3(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_3

// @f4 0x14091ef40  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_3(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_3

// @f4 0x14091f070  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x2c];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_3(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_3

// @f4 0x14091f1a0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_3 {
struct SupportBox
{
    float margin;
    float scale;
    Point3 minimum;
    Point3 maximum;
    Point3 offset;
};

struct SweptSupportShape
{
    uint32_t type;
    SupportBox box;
    Point3 sweep;
};

struct Point
{
    uint32_t type;
    Point3 origin;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Point3* support, const SupportBox& box, const Point3& direction);

Point3 CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_3(const SweptSupportShape& arShape1, const Point& arShape2, const Point3& arDirection)
{
    Point3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support1, arShape1.box, arDirection);
    const float sweepY = arShape1.sweep.y;
    const float sweepX = arShape1.sweep.x;
    const float sweepZ = arShape1.sweep.z;
    const float projection = sweepY * arDirection.y + sweepX * arDirection.x + sweepZ * arDirection.z;
    if (projection > 0.0f)
    {
        support1.x += sweepX;
        support1.y += sweepY;
        support1.z += sweepZ;
    }

    Point3 relative = {
        support1.x - arShape2.origin.x,
        support1.y - arShape2.origin.y,
        support1.z - arShape2.origin.z
    };
    return relative;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_3

// @f4 0x14091f260  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    Vec3 v1;
    uint8_t pad_va[0x4];
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    Vec3 v1;
    uint8_t pad_vb[0x4];
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box

// @f4 0x14091f4d0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    z = rhs.z;
    y = rhs.y;
    x = rhs.x;
  }
  float dot(NiPoint3 rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator-() const {
    NiPoint3 result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct NiMatrix3 {
  float x, y, z, w;
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

struct SweptBox {
  NiPoint3 center, minimum, maximum, edges[2];
};
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB(const SweptOrientedBox &arShape1, const SweptBox &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1.box, arDirection);
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape1.edges[i].value;
    if (edge.dot(arDirection) > 0.0f)
      support1 += edge;
  }
  NiPoint3 opposite(arDirection);
  opposite = -opposite;
  NiPoint3 second(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
               opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
               opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edges[i];
    if (edge.dot(opposite) > 0.0f)
      second += edge;
  }
  return support1 - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB

// @f4 0x14091f760  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  NiPoint3 origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const NiPoint3 &direction);

struct NiMatrix3 {
  float x, y, z;
  float w;
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 Center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule(const SweptOrientedBox &arShape1, const SweptCapsule &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Box(arShape1.box, arDirection);
    if (arShape1.edges[0].value.dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0].value;
    if (arShape1.edges[1].value.dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1].value;
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Capsule(arShape2.capsule, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule

// @f4 0x14091f9b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct LineSegment {
  NiPoint3 Start;
  NiPoint3 Vector;
};

struct Cone {
  unsigned shapeType;
  LineSegment segment;
  float Segment_fSquaredLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  Cone cone;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const Cone &cone, const NiPoint3 &direction);

struct NiMatrix3 {
  float x, y, z;
  float w;
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone(const SweptOrientedBox &arShape1, const SweptCone &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Box(arShape1.box, arDirection);
    if (arShape1.edges[0].value.dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0].value;
    if (arShape1.edges[1].value.dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1].value;
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Cone(arShape2.cone, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone

// @f4 0x14091fc00  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct HalfSpace {
  unsigned shapeType;
  NiPoint3 m_Plane;
  float m_Plane_fPosition;
  NiPoint3 origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  HalfSpace plane;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const HalfSpace &plane, const NiPoint3 &direction);

struct NiMatrix3 {
  float x, y, z;
  float w;
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace(const SweptOrientedBox &arShape1, const SweptPlane &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Box(arShape1.box, arDirection);
    if (arShape1.edges[0].value.dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0].value;
    if (arShape1.edges[1].value.dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1].value;
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2.plane, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace

// @f4 0x14091fe50  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Patch {
  NiPoint3 normal, origin;
  NiPoint3 edges[2];
};

struct NiMatrix3 {
  float x, y, z;
  float w;
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 Center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Box_Point(const SweptOrientedBox &arShape1, const Patch &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1.box, arDirection);
  if (arShape1.edges[0].value.dot(arDirection) > 0.0f)
    support1 += arShape1.edges[0].value;
  if (arShape1.edges[1].value.dot(arDirection) > 0.0f)
    support1 += arShape1.edges[1].value;
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second = arShape2.origin;
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edges[i];
    if (edge.dot(opposite) > 0.0f)
      second += edge;
  }
  return support1 - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point

// @f4 0x1409202f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_2 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    z = rhs.z;
    y = rhs.y;
    x = rhs.x;
  }
  float dot(NiPoint3 rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator-() const {
    NiPoint3 result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct NiMatrix3 {
  float x, y, z, w;
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

struct SweptBox {
  unsigned shapeData[2];
  NiPoint3 minimum, maximum, sweep;
};
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_2(const SweptOrientedBox &arShape1, const SweptBox &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1.box, arDirection);
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape1.edges[i].value;
    if (edge.dot(arDirection) > 0.0f)
      support1 += edge;
  }
  NiPoint3 opposite(arDirection);
  opposite = -opposite;
  NiPoint3 second(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
               opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
               opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);
  if (arShape2.sweep.dot(opposite) > 0.0f)
    second += arShape2.sweep;
  return support1 - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_2

// @f4 0x140920530  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    Vec3 v1;
    uint8_t pad_va[0x4];
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Box_2(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_2

// @f4 0x140920730  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    Vec3 v1;
    uint8_t pad_va[0x4];
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_2(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_2

// @f4 0x140920930  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    Vec3 v1;
    uint8_t pad_va[0x4];
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_2

// @f4 0x140920b30  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    Vec3 v1;
    uint8_t pad_va[0x4];
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_2

// @f4 0x140920d30  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point_2 {


namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140920d30
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Box> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<Box> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point_2

// @f4 0x140920f10  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_3 {

struct AABB
{
    uint32_t unk00;
    NiPoint3 min;
    NiPoint3 max;
};

struct Box
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

struct OrientedShape
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Box transform;
    NiPoint3 axisA;
    uint32_t unk8C;
    NiPoint3 axisB;
};

NiPoint3 CombatMathUtilities_CalculateSupport_Box(const void* transform, const NiPoint3& dir);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_3(const OrientedShape* arShape1, const AABB* arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Box(&arShape1->transform, arDirection);
    if (arShape1->axisA.Dot(arDirection) > 0.0f) {
        support1 += arShape1->axisA;
    }
    if (arShape1->axisB.Dot(arDirection) > 0.0f) {
        support1 += arShape1->axisB;
    }
    NiPoint3 back = -arDirection;
    NiPoint3 corner;
    corner.z = back.z > 0.0f ? arShape2->max.z : arShape2->min.z;
    corner.y = back.y > 0.0f ? arShape2->max.y : arShape2->min.y;
    corner.x = back.x > 0.0f ? arShape2->max.x : arShape2->min.x;
    return support1 - corner;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_3

// @f4 0x1409210b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    Vec3 v1;
    uint8_t pad_va[0x4];
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Box(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_3

// @f4 0x140921250  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    Vec3 v1;
    uint8_t pad_va[0x4];
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_3

// @f4 0x1409213f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    Vec3 v1;
    uint8_t pad_va[0x4];
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_3

// @f4 0x140921590  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    Vec3 v1;
    uint8_t pad_va[0x4];
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_3

// @f4 0x140921730  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point_3 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

namespace CombatMathUtilities {
class Point {
public:
    unsigned type;
    NiPoint3 position;
};
struct BoxAxis { float x, y, z, w; };
class __declspec(align(16)) Box {
public:
    BoxAxis origin, axes[3];
    NiPoint3 center;
    float extents[3];
};
template<class Shape> class SweptShape {
public:
    unsigned type;
    Shape shape;
    NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box& arBox, const NiPoint3& arDirection);
template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x140921730
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Box> >& arShape1,
                          const Point& arShape2, const NiPoint3& arDirection) {
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1.shape.shape, arDirection);
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.position;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point_3

// @f4 0x140921860  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  NiPoint3 origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Capsule(const SweptCapsule &arShape1, const SweptCapsule &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Capsule(arShape1.capsule, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Capsule(arShape2.capsule, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule

// @f4 0x140921aa0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s2))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) support1 += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.box.Support(negDir);
    if (arShape2.sweep1.DotYXZ(negDir) > 0.0f) supB += arShape2.sweep1;
    if (arShape2.sweep2.DotYXZ(negDir) > 0.0f) supB += arShape2.sweep2;
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB

// @f4 0x140921d20  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const Point &direction);

struct BoxAxis {
  float x, y, z;
  float w;
  operator Point() const { return Point(x, y, z); }
};
struct __declspec(align(16)) OrientedBox {
  BoxAxis origin;
  BoxAxis axes[3];
  Point center;
  float extents[3];
};

struct SweptOrientedBox {
  BoxAxis bounds[2];
  OrientedBox box;
  struct __declspec(align(16)) Edge {
    Point value;
  };
  Edge edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_Box(const OrientedBox &box, const Point &direction);

// src: support routines for the two component shapes and their directed edges
Point SweptCapsuleBoxSupportDifference(const SweptCapsule &arShape1,
                                       const SweptOrientedBox &arShape2,
                                       const Point &arDirection) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_Capsule(arShape1.capsule, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  Point opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_Box(arShape2.box, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = arShape2.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box

// @f4 0x140921f70  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const Point &direction);

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_Cone(const TruncatedCone &cone, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptCapsuleConeSupportDifference(const SweptCapsule &arShape1, const SweptCone &arShape2,
         const Point &arDirection) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_Capsule(arShape1.capsule, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  Point opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_Cone(arShape2.cone, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone

// @f4 0x1409221b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const Point &direction);

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_HalfSpace(const Plane &plane, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptCapsulePlaneSupportDifference(const SweptCapsule &arShape1, const SweptPlane &arShape2,
         const Point &arDirection) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_Capsule(arShape1.capsule, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  Point opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2.plane, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace

// @f4 0x1409223f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator-() const {
    NiPoint3 result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Patch {
  NiPoint3 normal, origin;
  NiPoint3 edges[2];
};

struct Capsule {
  unsigned type;
  NiPoint3 origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point(const SweptCapsule &arShape1, const Patch &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1.capsule, arDirection);
  if (arShape1.edges[0].dot(arDirection) > 0.0f)
    support1 += arShape1.edges[0];
  if (arShape1.edges[1].dot(arDirection) > 0.0f)
    support1 += arShape1.edges[1];
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second = arShape2.origin;
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edges[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return support1 - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point

// @f4 0x140922870  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_2 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    z = rhs.z;
    y = rhs.y;
    x = rhs.x;
  }
  float dot(NiPoint3 rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator-() const {
    NiPoint3 result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  NiPoint3 origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const NiPoint3 &direction);

struct SweptBox {
  unsigned shapeData[2];
  NiPoint3 minimum, maximum, sweep;
};
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_2(const SweptCapsule &arShape1, const SweptBox &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1.capsule, arDirection);
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape1.edges[i];
    if (edge.dot(arDirection) > 0.0f)
      support1 += edge;
  }
  NiPoint3 opposite(arDirection);
  opposite = -opposite;
  NiPoint3 second(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
               opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
               opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);
  if (arShape2.sweep.dot(opposite) > 0.0f)
    second += arShape2.sweep;
  return support1 - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_2

// @f4 0x140922aa0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_2(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_2

// @f4 0x140922c90  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_2(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_2

// @f4 0x140922e80  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_2(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_2

// @f4 0x140923070  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_2

// @f4 0x140923260  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point_2 {


namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140923260
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Capsule> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<Capsule> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point_2

// @f4 0x140923430  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_3 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) support1 += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_3

// @f4 0x1409235b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_3 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &v) const {
    return x * v.x + y * v.y + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Capsule : public ShapeT<Capsule> {
    NiPoint3 origin, axis;
    float lengthSquared, radius;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Box;

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const CombatMathUtilities::Capsule& arCapsule, const NiPoint3& arDirection);

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x1409235b0
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Capsule> >& arShape1, const Box& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1;
    {
        NiPoint3 point = CombatMathUtilities_CalculateSupport_Capsule(arShape1.shape.shape, arDirection);
        if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
            point += arShape1.shape.sweep;
        if (arShape1.sweep.dot(arDirection) > 0.0f)
            point += arShape1.sweep;
        support1 = point;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2, NiPoint3(-arDirection.x, -arDirection.y, -arDirection.z));
    return support1 - support2;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_3

// @f4 0x140923730  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_3

// @f4 0x1409238b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_3

// @f4 0x140923a30  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_3

// @f4 0x140923bb0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point_3 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    return y * v.y + x * v.x + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Capsule : public ShapeT<Capsule> {
    NiPoint3 origin, axis;
    float lengthSquared, radius;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const CombatMathUtilities::Capsule& arCapsule, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140923bb0
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Capsule> >& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1.shape.shape, arDirection);
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point_3

// @f4 0x140923cc0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct LineSegment {
  NiPoint3 Start;
  NiPoint3 Vector;
};

struct Cone {
  unsigned shapeType;
  LineSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  Cone cone;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const Cone &cone, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Cone(const SweptCone &arShape1, const SweptCone &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Cone(arShape1.cone, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Cone(arShape2.cone, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone

// @f4 0x140923f00  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB {
struct NiPoint3 {
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    return x * v.x + y * v.y + z * v.z;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};

struct LineSegment {
  NiPoint3 Start;
  NiPoint3 Vector;
};

struct Cone {
  unsigned shapeType;
  LineSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  Cone cone;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const Cone &cone,
                                   const NiPoint3 &direction);

struct SweptBounds {
  NiPoint3 normal, minimum, maximum, edge[2];
};

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB(const SweptCone &arShape1, const SweptBounds &arShape2,
                            const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1.cone, arDirection);
  if (arShape1.edges[0].dot(arDirection) > 0.0f)
    support1 += arShape1.edges[0];
  if (arShape1.edges[1].dot(arDirection) > 0.0f)
    support1 += arShape1.edges[1];

  const NiPoint3 opposite = -arDirection;
  NiPoint3 right(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
                      opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
                      opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return support1 - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB

// @f4 0x140924180  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct LineSegment {
  NiPoint3 Start;
  NiPoint3 Vector;
};

struct Cone {
  unsigned shapeType;
  LineSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  Cone cone;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const Cone &cone, const NiPoint3 &direction);

struct NiMatrix3 {
  float x, y, z;
  float w;
  operator NiPoint3() const { return NiPoint3(x, y, z); }
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 Center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

// src: support routines for the two component shapes and their directed edges
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box(const SweptCone &arShape1,
                                       const SweptOrientedBox &arShape2,
                                       const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Cone(arShape1.cone, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Box(arShape2.box, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box

// @f4 0x1409243d0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_Cone(const TruncatedCone &cone, const Point &direction);

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptConeCapsuleSupportDifference(const SweptCone &arShape1, const SweptCapsule &arShape2,
         const Point &arDirection) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_Cone(arShape1.cone, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  Point opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_Capsule(arShape2.capsule, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule

// @f4 0x140924610  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_Cone(const TruncatedCone &cone, const Point &direction);

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_HalfSpace(const Plane &plane, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptConePlaneSupportDifference(const SweptCone &arShape1, const SweptPlane &arShape2,
         const Point &arDirection) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_Cone(arShape1.cone, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  Point opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2.plane, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace

// @f4 0x140924850  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator-() const {
    NiPoint3 result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Patch {
  NiPoint3 normal, origin;
  NiPoint3 edges[2];
};

struct Cone {
  unsigned type;
  NiPoint3 origin, axis;
  float axisLength, baseRadius, topRadius;
};
struct SweptCone {
  unsigned shapeData[2];
  Cone cone;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const Cone &cone, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point(const SweptCone &arShape1, const Patch &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1.cone, arDirection);
  if (arShape1.edges[0].dot(arDirection) > 0.0f)
    support1 += arShape1.edges[0];
  if (arShape1.edges[1].dot(arDirection) > 0.0f)
    support1 += arShape1.edges[1];
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second = arShape2.origin;
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edges[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return support1 - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point

// @f4 0x140924cd0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_2 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    z = rhs.z;
    y = rhs.y;
    x = rhs.x;
  }
  float dot(NiPoint3 rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator-() const {
    NiPoint3 result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct LineSegment {
  NiPoint3 Start;
  NiPoint3 Vector;
};

struct Cone {
  unsigned shapeType;
  LineSegment Segment;
  float Segment_fSquaredLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  Cone cone;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const Cone &cone, const NiPoint3 &direction);

struct SweptBox {
  unsigned shapeData[2];
  NiPoint3 minimum, maximum, sweep;
};
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_2(const SweptCone &arShape1, const SweptBox &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1.cone, arDirection);
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape1.edges[i];
    if (edge.dot(arDirection) > 0.0f)
      support1 += edge;
  }
  NiPoint3 opposite(arDirection);
  opposite = -opposite;
  NiPoint3 second(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
               opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
               opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);
  if (arShape2.sweep.dot(opposite) > 0.0f)
    second += arShape2.sweep;
  return support1 - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_2

// @f4 0x140924f00  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_2

// @f4 0x1409250f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_2

// @f4 0x1409252e0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_2

// @f4 0x1409254d0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_2

// @f4 0x1409256c0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point_2 {


namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x1409256c0
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Cone> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<Cone> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point_2

// @f4 0x140925890  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_3 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Cone(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    uint64_t baseShape[5];
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) support1 += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_3

// @f4 0x140925a10  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_3 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &v) const {
    return x * v.x + y * v.y + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Cone : public ShapeT<Cone> {
    NiPoint3 origin, axis;
    float axisLength, baseRadius, topRadius;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Box;

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const CombatMathUtilities::Cone& arCone, const NiPoint3& arDirection);

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140925a10
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Cone> >& arShape1, const Box& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1;
    {
        NiPoint3 point = CombatMathUtilities_CalculateSupport_Cone(arShape1.shape.shape, arDirection);
        if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
            point += arShape1.shape.sweep;
        if (arShape1.sweep.dot(arDirection) > 0.0f)
            point += arShape1.sweep;
        support1 = point;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2, NiPoint3(-arDirection.x, -arDirection.y, -arDirection.z));
    return support1 - support2;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_3

// @f4 0x140925b90  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_3

// @f4 0x140925d10  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_3

// @f4 0x140925e90  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_3

// @f4 0x140926010  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point_3 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    return y * v.y + x * v.x + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Cone : public ShapeT<Cone> {
    NiPoint3 origin, axis;
    float axisLength, baseRadius, topRadius;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const CombatMathUtilities::Cone& arCone, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140926010
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Cone> >& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1.shape.shape, arDirection);
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point_3

// @f4 0x140926120  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct HalfSpace {
  unsigned shapeType;
  NiPoint3 normal;
  float planeConstant;
  NiPoint3 origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  HalfSpace plane;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const HalfSpace &plane, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace(const SweptPlane &arShape1, const SweptPlane &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.plane, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2.plane, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace

// @f4 0x140926360  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB {
struct NiPoint3 {
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    return x * v.x + y * v.y + z * v.z;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};

struct HalfSpace {
  unsigned type;
  NiPoint3 normal;
  float planeConstant;
  NiPoint3 origin;
};
struct SweptPlane {
  unsigned shapeData[2];
  HalfSpace plane;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const HalfSpace &plane,
                                   const NiPoint3 &direction);

struct SweptBounds {
  NiPoint3 normal, minimum, maximum, edge[2];
};

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB(const SweptPlane &arShape1, const SweptBounds &arShape2,
                            const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.plane, arDirection);
  if (arShape1.edges[0].dot(arDirection) > 0.0f)
    support1 += arShape1.edges[0];
  if (arShape1.edges[1].dot(arDirection) > 0.0f)
    support1 += arShape1.edges[1];

  const NiPoint3 opposite = -arDirection;
  NiPoint3 right(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
                      opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
                      opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return support1 - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB

// @f4 0x1409265e0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct HalfSpace {
  unsigned shapeType;
  NiPoint3 m_Plane;
  float m_Plane_fPosition;
  NiPoint3 Point;
};

struct SweptPlane {
  unsigned shapeData[2];
  HalfSpace plane;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const HalfSpace &plane, const NiPoint3 &direction);

struct NiMatrix3 {
  float x, y, z;
  float w;
  operator NiPoint3() const { return NiPoint3(x, y, z); }
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

// src: support routines for the two component shapes and their directed edges
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box(const SweptPlane &arShape1,
                                       const SweptOrientedBox &arShape2,
                                       const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.plane, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Box(arShape2.box, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box

// @f4 0x140926830  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_HalfSpace(const Plane &plane, const Point &direction);

struct Capsule {
  unsigned type;
  Point origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptPlaneCapsuleSupportDifference(const SweptPlane &arShape1, const SweptCapsule &arShape2,
         const Point &arDirection) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.plane, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  Point opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_Capsule(arShape2.capsule, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule

// @f4 0x140926a70  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone {
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const Point &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  Point operator-(const Point &rhs) const {
    return Point(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  Point &operator+=(const Point &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Plane {
  unsigned shapeType;
  Point normal;
  float planeConstant;
  Point origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  Plane plane;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_HalfSpace(const Plane &plane, const Point &direction);

struct ConeAxisSegment {
  Point origin;
  Point axis;
};

struct TruncatedCone {
  unsigned shapeType;
  ConeAxisSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeData[2];
  TruncatedCone cone;
  Point edges[2];
};

extern Point CombatMathUtilities_CalculateSupport_Cone(const TruncatedCone &cone, const Point &direction);
// src: support calls for both shapes and projections onto the sweep edges
Point SweptPlaneConeSupportDifference(const SweptPlane &arShape1, const SweptCone &arShape2,
         const Point &arDirection) {
  Point first;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.plane, arDirection);
    if (arShape1.edges[0].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[0];
    if (arShape1.edges[1].dot(arDirection) > 0.0f)
      supportPoint += arShape1.edges[1];
    first = supportPoint;
  }
  Point opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  Point second;
  {
    Point supportPoint = CombatMathUtilities_CalculateSupport_Cone(arShape2.cone, Point(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const Point &edge = arShape2.edges[i];
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone

// @f4 0x140926cb0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator-() const {
    NiPoint3 result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Patch {
  NiPoint3 normal, origin;
  NiPoint3 edges[2];
};

struct HalfSpace {
  unsigned type;
  NiPoint3 m_Plane;
  float m_Plane_fPosition;
  NiPoint3 Point;
};
struct SweptPlane {
  unsigned shapeData[2];
  HalfSpace plane;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const HalfSpace &plane, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point(const SweptPlane &arShape1, const Patch &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.plane, arDirection);
  if (arShape1.edges[0].dot(arDirection) > 0.0f)
    support1 += arShape1.edges[0];
  if (arShape1.edges[1].dot(arDirection) > 0.0f)
    support1 += arShape1.edges[1];
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second = arShape2.origin;
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edges[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      second += edge;
  }
  return support1 - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point

// @f4 0x140927130  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_2 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    z = rhs.z;
    y = rhs.y;
    x = rhs.x;
  }
  float dot(NiPoint3 rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator-() const {
    NiPoint3 result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct HalfSpace {
  unsigned shapeType;
  NiPoint3 normal;
  float planeConstant;
  NiPoint3 origin;
};

struct SweptPlane {
  unsigned shapeData[2];
  HalfSpace plane;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const HalfSpace &plane, const NiPoint3 &direction);

struct SweptBox {
  unsigned shapeData[2];
  NiPoint3 minimum, maximum, sweep;
};
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_2(const SweptPlane &arShape1, const SweptBox &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.plane, arDirection);
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape1.edges[i];
    if (edge.dot(arDirection) > 0.0f)
      support1 += edge;
  }
  NiPoint3 opposite(arDirection);
  opposite = -opposite;
  NiPoint3 second(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
               opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
               opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);
  if (arShape2.sweep.dot(opposite) > 0.0f)
    second += arShape2.sweep;
  return support1 - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_2

// @f4 0x140927360  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_2

// @f4 0x140927550  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_2

// @f4 0x140927740  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_2

// @f4 0x140927930  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_2 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 v1;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_2

// @f4 0x140927b20  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point_2 {


namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140927b20
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<HalfSpace> >,
    SweptShape<Point>>(
    const SweptShape<SweptShape<HalfSpace> >& arShape1,
    const SweptShape<Point>& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point_2

// @f4 0x140927cf0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_3 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    uint64_t baseShape[4];
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s2) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) support1 += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_3

// @f4 0x140927e70  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_3 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &v) const {
    return x * v.x + y * v.y + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class HalfSpace : public ShapeT<HalfSpace> {
    NiPoint3 normal;
    float planeConstant;
    NiPoint3 Point;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Box;

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const CombatMathUtilities::HalfSpace& arHalfSpace, const NiPoint3& arDirection);

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140927e70
NiPoint3 CalculateSupport(const SweptShape<SweptShape<HalfSpace> >& arShape1, const Box& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1;
    {
        NiPoint3 point = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.shape.shape, arDirection);
        if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
            point += arShape1.shape.sweep;
        if (arShape1.sweep.dot(arDirection) > 0.0f)
            point += arShape1.sweep;
        support1 = point;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2, NiPoint3(-arDirection.x, -arDirection.y, -arDirection.z));
    return support1 - support2;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_3

// @f4 0x140927ff0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_3

// @f4 0x140928170  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_3

// @f4 0x1409282f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_3 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static __forceinline Vec3 SupA(void* inner, const Vec3& v1, const Vec3& v2, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    if (v2.x * dir.x + v2.y * dir.y + v2.z * dir.z > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between two-extent translated shape A and shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, arShape1->v2, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_3

// @f4 0x140928470  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point_3 {
struct Vector3
{
    float x;
    float y;
    float z;

    float Dot(const Vector3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    void Add(const Vector3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
    }
};

struct BaseShape
{
    float margin;
    Vector3 center;
    Vector3 axis;
    float extent;
};

struct OffsetShape
{
    void* dispatch;
    BaseShape base;
    Vector3 firstOffset;
    Vector3 secondOffset;
};

struct Sphere
{
    float radius;
    Vector3 center;
};

Vector3* CombatMathUtilities_CalculateSupport_HalfSpace(Vector3* result, const BaseShape* shape, const Vector3& direction);

Vector3* CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point_3(Vector3* result, const OffsetShape* arShape1,
                       const Sphere* arShape2, const Vector3& arDirection)
{
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support1, &arShape1->base, arDirection);
    if (arShape1->firstOffset.Dot(arDirection) > 0.0f)
        support1.Add(arShape1->firstOffset);
    if (arShape1->secondOffset.Dot(arDirection) > 0.0f)
        support1.Add(arShape1->secondOffset);

    support1.x -= arShape2->center.x;
    support1.y -= arShape2->center.y;
    support1.z -= arShape2->center.z;
    result->x = support1.x;
    result->y = support1.y;
    result->z = support1.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point_3

// @f4 0x140928580  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point {


namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    NiPoint3 Axis;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
    float fRadius;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
    float fRadius;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = arSweptShape.mShape.Position;
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140928580
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Point> >,
    SweptShape<SweptShape<Point> >>(
    const SweptShape<SweptShape<Point> >& arShape1,
    const SweptShape<SweptShape<Point> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point

// @f4 0x140928750  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB {
struct NiPoint3 {
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    float dot(const NiPoint3& v) const { return x * v.x + y * v.y + z * v.z; }
    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }
    NiPoint3& operator+=(const NiPoint3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& v) const {
        return NiPoint3(x - v.x, y - v.y, z - v.z);
    }
};

struct SupportFace {
    NiPoint3 normal, origin, edge[2];
};

struct SweptBounds {
    NiPoint3 normal, minimum, maximum, edge[2];
};

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB(const SupportFace& arShape1, const SweptBounds& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 left = arShape1.origin;
    if (arShape1.edge[0].dot(arDirection) > 0.0f)
        left += arShape1.edge[0];
    if (arShape1.edge[1].dot(arDirection) > 0.0f)
        left += arShape1.edge[1];

    const NiPoint3 opposite = -arDirection;
    NiPoint3 right(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
                        opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
                        opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);

    for (unsigned i = 0; i < 2; ++i) {
        const NiPoint3& edge = arShape2.edge[i];
        const float projectedY = opposite.y * edge.y;
        if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
            right += edge;
    }

    return left - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB

// @f4 0x140928990  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator-() const {
    NiPoint3 result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }

};

struct Patch {
  NiPoint3 normal, origin;
  NiPoint3 edges[2];
};

struct NiMatrix3 {
  float x, y, z;
  float w;
  operator NiPoint3() const { return NiPoint3(x, y, z); }
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 Center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Point_Box(const Patch &arShape1, const SweptOrientedBox &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 first = arShape1.origin;
  if (arShape1.edges[0].dot(arDirection) > 0.0f)
    first += arShape1.edges[0];
  if (arShape1.edges[1].dot(arDirection) > 0.0f)
    first += arShape1.edges[1];
  const NiPoint3 opposite = -arDirection;
  NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2.box, NiPoint3(opposite));
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edges[i].value;
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      support2 += edge;
  }
  return first - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box

// @f4 0x140928bc0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 operator-() const {
    NiPoint3 result(*this);
    result.x = -result.x;
    result.y = -result.y;
    result.z = -result.z;
    return result;
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Patch {
  NiPoint3 normal, origin;
  NiPoint3 edges[2];
};

struct Capsule {
  unsigned type;
  NiPoint3 origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeData[2];
  Capsule capsule;
  NiPoint3 edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule(const Patch &arShape1, const SweptCapsule &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 first = arShape1.origin;
  if (arShape1.edges[0].dot(arDirection) > 0.0f)
    first += arShape1.edges[0];
  if (arShape1.edges[1].dot(arDirection) > 0.0f)
    first += arShape1.edges[1];
  const NiPoint3 opposite = -arDirection;
  NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Capsule(arShape2.capsule, NiPoint3(opposite));
  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edges[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + edge.z * opposite.z > 0.0f)
      support2 += edge;
  }
  return first - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule

// @f4 0x140928dd0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3& operator+=(const NiPoint3& rhs) {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    float Dot(const NiPoint3& rhs) const {
        float result = x * rhs.x + y * rhs.y + z * rhs.z;
        return result;
    }
};

struct ExtrudedPointShape {
    uint32_t headerWords[3];
    NiPoint3 origin;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

struct Cone {
    uint32_t flags;
    NiPoint3 baseCenter;
    NiPoint3 axis;
    float height;
    float fRadius1;
    float fRadius2;
};

struct ExtrudedCylinderShape {
    uint64_t headerWord00;
    Cone baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

extern "C" void CombatMathUtilities_CalculateSupport_Cone(
    NiPoint3* outSupport,
    const Cone* shape,
    NiPoint3 direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone(
    const ExtrudedPointShape* arShape1,
    const ExtrudedCylinderShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 supportA = arShape1->origin;
    if (arShape1->sweepAxis1.Dot(arDirection) > 0.0f) {
        supportA += arShape1->sweepAxis1;
    }
    if (arShape1->sweepAxis2.Dot(arDirection) > 0.0f) {
        supportA += arShape1->sweepAxis2;
    }

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Cone(&support2, &arShape2->baseShape, negDir);
    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return supportA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone

// @f4 0x140928fe0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace {


namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<HalfSpace>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, NiPoint3(arDirection));
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arDirection.Dot(arSweptShape.Translation) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140928fe0
template <>
NiPoint3 CalculateSupport<
    SweptShape<SweptShape<Point> >,
    SweptShape<SweptShape<HalfSpace> >>(
    const SweptShape<SweptShape<Point> >& arShape1,
    const SweptShape<SweptShape<HalfSpace> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace

// @f4 0x140929430  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) supA += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB_2

// @f4 0x140929620  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Box(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) supA += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.Dot(negDir) > 0.0f) support2 += arShape2.sweep1;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_2

// @f4 0x1409297f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) supA += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Capsule(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.Dot(negDir) > 0.0f) support2 += arShape2.sweep1;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule_2

// @f4 0x1409299c0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Cone(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) supA += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Cone(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.Dot(negDir) > 0.0f) support2 += arShape2.sweep1;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_2

// @f4 0x140929b90  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) supA += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.Dot(negDir) > 0.0f) support2 += arShape2.sweep1;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace_2

// @f4 0x140929d60  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) supA += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_2

// @f4 0x140929ef0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB_3 {

// Point shape: support point is the point itself.
struct PointShape
{
    float radius;
    NiPoint3 point;

    NiPoint3 GetSupport(const NiPoint3&) const { return point; }
};

// Axis-aligned box: the support point picks the bound facing the direction on each axis.
struct AABB
{
    uint32_t type;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        return NiPoint3(direction.x > 0.0f ? max.x : min.x, direction.y > 0.0f ? max.y : min.y, direction.z > 0.0f ? max.z : min.z);
    }
};

// Shape swept along a translation: the support point moves by the sweep when it faces the direction.
template <class T>
struct SweptShape
{
    uint32_t type;
    T shape;
    NiPoint3 sweep;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        NiPoint3 support = shape.GetSupport(direction);
        if (sweep.Dot(direction) > 0.0f)
            support += sweep;
        return support;
    }
};

// Support point of the Minkowski difference of a twice-swept point and a box.
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB_3(const SweptShape<SweptShape<PointShape> >& arShape1, const AABB& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 a = arShape1.GetSupport(arDirection);
    NiPoint3 b = arShape2.GetSupport(-arDirection);
    return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB_3

// @f4 0x14092a030  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_3 {

struct Pair3Context {
    NiPoint3 field_00;
    NiPoint3 field_0c;
    NiPoint3 field_18;
    NiPoint3 field_24;
};

NiPoint3 CombatMathUtilities_CalculateSupport_Box(const void* context, const NiPoint3& direction);

// Start point from the context, nudged by the vectors that face the direction, minus a helper offset.
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_3(const Pair3Context* arShape1, const void* arShape2, const NiPoint3& arDirection)
{
    NiPoint3 point = arShape1->field_0c;
    if (arShape1->field_18.Dot(arDirection) > 0.0f) {
        point += arShape1->field_18;
    }
    if (arShape1->field_24.Dot(arDirection) > 0.0f) {
        point += arShape1->field_24;
    }
    NiPoint3 reversed = -arDirection;
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2, reversed);
    return point - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_3

// @f4 0x14092a170  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule_3 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const void* arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) supA += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Capsule(arShape2, negDir);
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule_3

// @f4 0x14092a2b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_3 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Cone(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const void* arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) supA += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Cone(arShape2, negDir);
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_3

// @f4 0x14092a3f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace_3 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s2) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const void* arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    if (arShape1.sweep2.Dot(arDirection) > 0.0f) supA += arShape1.sweep2;
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2, negDir);
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace_3

// @f4 0x14092a530  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_3 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};


template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}


namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x14092a530
NiPoint3 CalculateSupport(const SweptShape<SweptShape<Point> >& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = arShape1.shape.shape.point;
    if (arShape1.shape.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.shape.sweep;
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_3

// @f4 0x14092d020  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_4 {
uint64_t CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(uint64_t, uint64_t);

uint64_t CombatMathUtilities_CalculateSupport_SweptShape_AABB_4(uint64_t arg1, uint64_t arSweptShape, uint64_t arDirection)
{
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arg1, (arSweptShape + 4));
    const float value2 = *reinterpret_cast<const float*>(arSweptShape + 0x30);
    const float value3 = *reinterpret_cast<const float*>(arDirection + 0x4);
    const float value4 = *reinterpret_cast<const float*>(arDirection + 0x8);
    const float value5 = *reinterpret_cast<const float*>(arSweptShape + 0x34);
    const float value6 = *reinterpret_cast<const float*>(arSweptShape + 0x38);
    const float value7 = *reinterpret_cast<const float*>(arDirection);
    if (!((((value3 * value5) + (value2 * value7)) + (value4 * value6)) > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return arg1;
    }
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float value9 = *reinterpret_cast<const float*>(arg1);
    *reinterpret_cast<float*>(arg1) = (value2 + value9);
    const float value11 = *reinterpret_cast<const float*>(arSweptShape + 0x34);
    *reinterpret_cast<float*>(arg1 + 0x4) = (value8 + value11);
    const float value13 = *reinterpret_cast<const float*>(arSweptShape + 0x38);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x8);
    *reinterpret_cast<float*>(arg1 + 0x8) = (value13 + value14);
    return arg1;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_4

// @f4 0x14092d0b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_5

// @f4 0x14092d200  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_6 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.box.Support(negDir);
    if (arShape2.sweep1.Dot(negDir) > 0.0f) supB += arShape2.sweep1;
    if (arShape2.sweep2.Dot(negDir) > 0.0f) supB += arShape2.sweep2;
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_6

// @f4 0x14092d3b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_4 {

struct Placement {
    uint32_t field_00[8];
    NiPoint3 anchor;
    uint32_t field_2c[21];
    NiPoint3 axisA;
    uint32_t field_8c;
    NiPoint3 axisB;
};

NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(void* owner, const NiPoint3* direction);
void CombatMathUtilities_CalculateSupport_Box(NiPoint3* result, const NiPoint3* first, const NiPoint3* second);

// Offsets a point against a direction relative to a placement.
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_4(void* arShape1, const Placement* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1, arDirection);
    float reversedX = -arDirection->x;
    float reversedY = -arDirection->y;
    float reversedZ = -arDirection->z;
    NiPoint3 reversed;
    reversed.x = reversedX;
    reversed.y = reversedY;
    reversed.z = reversedZ;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Box(&support2, &arShape2->anchor, &reversed);
    if (arShape2->axisA.x * reversedX + arShape2->axisA.y * reversedY + arShape2->axisA.z * reversedZ > 0) {
        support2.x += arShape2->axisA.x;
        support2.y += arShape2->axisA.y;
        support2.z += arShape2->axisA.z;
    }
    if (arShape2->axisB.x * reversedX + arShape2->axisB.y * reversedY + arShape2->axisB.z * reversedZ > 0) {
        support2.x += arShape2->axisB.x;
        support2.y += arShape2->axisB.y;
        support2.z += arShape2->axisB.z;
    }
    NiPoint3 result;
    result.x = support1.x - support2.x;
    result.y = support1.y - support2.y;
    result.z = support1.z - support2.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_4

// @f4 0x14092d550  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_4 {

// src: reasoned
struct SweptAabbShape;
// src: reasoned
struct NormalizedBaseShape {
    uint32_t shapeWords[9];
};

// src: reasoned
struct DualSweptNormalizedShape {
    uint64_t headerWord00;
    NormalizedBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(NiPoint3* outSupport, const SweptAabbShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Capsule(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptAabbNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptAabbNormalizedDualSweptMinkowskiSupport(
    const SweptAabbShape* arShape1,
    const DualSweptNormalizedShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Capsule(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_4

// @f4 0x14092d6d0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_4 {

// src: reasoned
struct SweptAabbShape;
// src: reasoned
struct ConvexBaseShape {
    uint64_t shapeWords[5];
};

// src: reasoned
struct DualSweptConvexShape {
    uint64_t headerWord00;
    ConvexBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(NiPoint3* outSupport, const SweptAabbShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Cone(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptAabbConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptAabbConvexDualSweptMinkowskiSupport(
    const SweptAabbShape* arShape1,
    const DualSweptConvexShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Cone(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_4

// @f4 0x14092d850  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_4 {

// src: reasoned
struct SweptAabbShape;
// src: reasoned
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

// src: reasoned
struct DualSweptShape {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(NiPoint3* outSupport, const SweptAabbShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_HalfSpace(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptAabbMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptAabbMinkowskiSupport(
    const SweptAabbShape* arShape1,
    const DualSweptShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_4

// @f4 0x14092d9d0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_4 {

struct Frame {
    float field_00;
    float field_04;
    float TagCount;
    NiPoint3 origin;
    NiPoint3 axis0;
    NiPoint3 axis1;
};

NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* source, const NiPoint3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_4(const void* arShape1, const Frame* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1, arDirection);
    float dx = -arDirection->x;
    float dy = -arDirection->y;
    float dz = -arDirection->z;
    float px = arShape2->origin.x;
    float py = arShape2->origin.y;
    float pz = arShape2->origin.z;
    if (arShape2->axis0.x * dx + arShape2->axis0.y * dy + arShape2->axis0.z * dz > 0.0f) {
        px += arShape2->axis0.x;
        py += arShape2->axis0.y;
        pz += arShape2->axis0.z;
    }
    if (arShape2->axis1.x * dx + arShape2->axis1.y * dy + arShape2->axis1.z * dz > 0.0f) {
        px += arShape2->axis1.x;
        py += arShape2->axis1.y;
        pz += arShape2->axis1.z;
    }
    NiPoint3 result;
    result.x = support1.x - px;
    result.y = support1.y - py;
    result.z = support1.z - pz;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_4

// @f4 0x14092dcc0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_5 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint64_t u00;
    uint64_t u08;
    uint64_t u10;
    uint64_t u18;
    uint64_t u20;
    uint64_t u28;
    uint64_t u30;
    uint64_t u38;
    uint64_t u40;
    uint64_t u48;
    uint64_t u50;
    uint64_t u58;
    uint64_t u60;
    uint64_t u68;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_Box(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_5(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_Box(&support2, &arShape2->u10, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_5

// @f4 0x14092ddf0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_5 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_5(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_Capsule(&support2, &arShape2->m00, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_5

// @f4 0x14092df20  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_5 {
struct Planes {
    char field_00[4];
    char block[0x28];
    Vector3 normal;
};

inline float Dot(const Vector3& left, float x, float y, float z) {
    return left.x * x + left.y * y + left.z * z;
}

inline Vector3& operator+=(Vector3& left, const Vector3& right) {
    left.x += right.x;
    left.y += right.y;
    left.z += right.z;
    return left;
}

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, const void* context, const Vector3* direction);
void CombatMathUtilities_CalculateSupport_Cone(Vector3* result, const void* block, const Vector3* direction);

// Subtracts a projected vector from a callee-built vector, adding a normal when it faces the direction.
Vector3 CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_5(const void* arShape1, const Planes* arShape2, const Vector3* arDirection) {
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support1, arShape1, arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vector3 negated = { nx, ny, nz };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2->block, &negated);
    if (Dot(arShape2->normal, nx, ny, nz) > 0.0f) {
        support2 += arShape2->normal;
    }
    Vector3 result = { support1.x - support2.x, support1.y - support2.y, support1.z - support2.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_5

// @f4 0x14092e050  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_5 {
struct Context_record {
    uint32_t field_00;
    Vector3 field_04;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint32_t field_20;
    Vector3 field_24;
};

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, const void* context, const Vector3* point);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vector3* result, const Vector3* origin, const Vector3* direction);

Vector3* CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_5(Vector3* result, const void* arShape1, Context_record* arShape2, const Vector3* arDirection)
{
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support1, arShape1, arDirection);
    float negatedX = -arDirection->x;
    float negatedY = -arDirection->y;
    float negatedZ = -arDirection->z;
    Vector3 negated = { negatedX, negatedY, negatedZ };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, &arShape2->field_04, &negated);
    if (arShape2->field_24.x * negatedX + arShape2->field_24.y * negatedY + arShape2->field_24.z * negatedZ > 0.0f) {
        support2.x += arShape2->field_24.x;
        support2.y += arShape2->field_24.y;
        support2.z += arShape2->field_24.z;
    }
    result->x = support1.x - support2.x;
    result->y = support1.y - support2.y;
    result->z = support1.z - support2.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_5

// @f4 0x14092e180  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_5

// @f4 0x14092e260  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_7 {

struct AABB {
    uint32_t header;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(
            dir.x > 0.0f ? max.x : min.x,
            dir.y > 0.0f ? max.y : min.y,
            dir.z > 0.0f ? max.z : min.z);
    }
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(const void* shapeA, const NiPoint3& dir);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_AABB_7(const void* arShape1, const AABB* arShape2, const NiPoint3& arDirection) {
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1, arDirection);
    NiPoint3 pointB = arShape2->Support(-arDirection);
    return support1 - pointB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_7

// @f4 0x14092e320  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_6 {
struct Object;

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_Box(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_6(Object* arShape1, Object* arShape2, const Vector3& arDirection)
{
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support1, arShape1, &arDirection);
    Vector3 negated = { -arDirection.x, -arDirection.y, -arDirection.z };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_Box(&support2, arShape2, &negated);
    Vector3 result = { support1.x - support2.x, support1.y - support2.y, support1.z - support2.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Box_6

// @f4 0x14092e3d0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_6 {
struct Object;

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_Capsule(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_6(Object* arShape1, Object* arShape2, const Vector3& arDirection)
{
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support1, arShape1, &arDirection);
    Vector3 negated = { -arDirection.x, -arDirection.y, -arDirection.z };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &negated);
    Vector3 result = { support1.x - support2.x, support1.y - support2.y, support1.z - support2.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Capsule_6

// @f4 0x14092e480  game/ai/combat/CombatMathUtilities.cpp:1625
struct Object;

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_Cone(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_SweptShape_AABB_Cone_6(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_Cone(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}

// @f4 0x14092e530  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_6 {
struct Object;

void CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_6(Object* arShape1, Object* arShape2, const Vector3& arDirection)
{
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(&support1, arShape1, &arDirection);
    Vector3 negated = { -arDirection.x, -arDirection.y, -arDirection.z };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &negated);
    Vector3 result = { support1.x - support2.x, support1.y - support2.y, support1.z - support2.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_HalfSpace_6

// @f4 0x14092e5e0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_6 {

namespace CombatMathUtilities
{
    class AABB;
    template <class T> class SweptShape;
    class Point
    {
    public:
        unsigned shapeType;
        NiPoint3 position;
    };

    template <class Shape1, class Shape2>
    NiPoint3 CalculateSupport(const Shape1&, const Shape2&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(
    const CombatMathUtilities::SweptShape<CombatMathUtilities::AABB>&, const NiPoint3&);

namespace CombatMathUtilities
{
    template <>
    // src: PC_PDB_2019 0x14092e5e0
    NiPoint3 CalculateSupport<SweptShape<AABB>, Point>(
        const SweptShape<AABB>& arShape1, const Point& arShape2, const NiPoint3& arDirection)
    {
        NiPoint3 support1 = CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(arShape1, arDirection);
        return support1 - arShape2.position;
    }
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_AABB_Point_6

// @f4 0x14092e640  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_4 {
uint64_t CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box(uint64_t, uint64_t);

uint64_t CombatMathUtilities_CalculateSupport_SweptShape_Box_4(uint64_t arg1, uint64_t arSweptShape, uint64_t arDirection)
{
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box(arg1, (arSweptShape + 16));
    const float value2 = *reinterpret_cast<const float*>(arSweptShape + 0x90);
    const float value3 = *reinterpret_cast<const float*>(arDirection + 0x4);
    const float value4 = *reinterpret_cast<const float*>(arDirection + 0x8);
    const float value5 = *reinterpret_cast<const float*>(arSweptShape + 0x94);
    const float value6 = *reinterpret_cast<const float*>(arSweptShape + 0x98);
    const float value7 = *reinterpret_cast<const float*>(arDirection);
    if (!((((value3 * value5) + (value2 * value7)) + (value4 * value6)) > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return arg1;
    }
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float value9 = *reinterpret_cast<const float*>(arg1);
    *reinterpret_cast<float*>(arg1) = (value2 + value9);
    const float value11 = *reinterpret_cast<const float*>(arSweptShape + 0x94);
    *reinterpret_cast<float*>(arg1 + 0x4) = (value8 + value11);
    const float value13 = *reinterpret_cast<const float*>(arSweptShape + 0x98);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0x8);
    *reinterpret_cast<float*>(arg1 + 0x8) = (value13 + value14);
    return arg1;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_4

// @f4 0x14092e6e0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Box_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_5

// @f4 0x14092e890  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_4 {
struct NiPoint3 {
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};

struct NiMatrix3 {
  float x, y, z;
  float w;
  operator NiPoint3() const { return NiPoint3(x, y, z); }
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 Center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds;
  Box box;
  NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

struct SweptBounds {
  NiPoint3 normal, minimum, maximum, edge[2];
};

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_4(const SweptOrientedBox &arShape1,
                            const SweptBounds &arShape2,
                            const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1.box, arDirection);
  if (arShape1.sweep.dot(arDirection) > 0.0f)
    support1 += arShape1.sweep;

  const NiPoint3 opposite = -arDirection;
  NiPoint3 right(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
                      opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
                      opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return support1 - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_4

// @f4 0x14092ead0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_6 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct NiMatrix3 {
  float x, y, z;
  float w;
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 Center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

struct SingleSweptBox {
  NiMatrix3 bounds;
  Box box;
  NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Box_6(const SingleSweptBox &arShape1, const SweptOrientedBox &arShape2,
                    const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 support = CombatMathUtilities_CalculateSupport_Box(arShape1.box, arDirection);
    if (arShape1.sweep.dot(arDirection) > 0.0f)
      support += arShape1.sweep;
    first = support;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 support = CombatMathUtilities_CalculateSupport_Box(arShape2.box, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        support += edge;
    }
    second = support;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_6

// @f4 0x14092ece0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_4

// @f4 0x14092eed0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_4

// @f4 0x14092f0c0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_4

// @f4 0x14092f2b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0xc];
    Vec3 c0c;
    Vec3 v1;
    Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(const LocalB* b, float dx, float dy, float dz) {
    Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, const LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point_4

// @f4 0x14092f6b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Box(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_5

// @f4 0x14092f8a0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_5

// @f4 0x14092fa50  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_5

// @f4 0x14092fc00  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_5

// @f4 0x14092fdb0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Box(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point_5

// @f4 0x14092ff40  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_6 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Box(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_AABB_6

// @f4 0x140930060  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_7 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Box_7(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Box(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_7

// @f4 0x140930190  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Capsule_6

// @f4 0x1409302c0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Cone_6

// @f4 0x1409303f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_HalfSpace_6

// @f4 0x140930520  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point_6 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    return y * v.y + x * v.x + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Box : public ShapeT<Box> {
    __declspec(align(16)) float Orientation[3][4];
    NiPoint3 Center, HalfExtents;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const CombatMathUtilities::Box& arBox, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x140930520
NiPoint3 CalculateSupport(const SweptShape<Box>& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1.shape, arDirection);
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Box_Point_6

// @f4 0x1409305e0  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_4 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x38.
struct DirectedShape38 {
    uint32_t unk00;      // 00
    char part[0x34];     // 04
    Float3 direction;    // 38
};

Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_4(Float3* result, void* arSweptShape, const Float3* arDirection)
{
    DirectedShape38* shape = static_cast<DirectedShape38*>(arSweptShape);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule(result, shape->part, arDirection);
    if (shape->direction.x * arDirection->x + shape->direction.y * arDirection->y + shape->direction.z * arDirection->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_4

// @f4 0x140930670  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_5

// @f4 0x140930820  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_4 {
struct NiPoint3 {
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};

struct Capsule {
  unsigned type;
  NiPoint3 origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeType;
  Capsule capsule;
  NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const NiPoint3 &direction);

struct SweptBounds {
  NiPoint3 normal, minimum, maximum, edge[2];
};

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_4(const SweptCapsule &arShape1,
                            const SweptBounds &arShape2,
                            const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1.capsule, arDirection);
  if (arShape1.sweep.dot(arDirection) > 0.0f)
    support1 += arShape1.sweep;

  const NiPoint3 opposite = -arDirection;
  NiPoint3 right(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
                      opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
                      opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return support1 - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_4

// @f4 0x140930a60  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_4 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct Capsule {
  unsigned type;
  NiPoint3 origin, axis;
  float axisLengthSquared, radius;
};
struct SweptCapsule {
  unsigned shapeType;
  Capsule capsule;
  NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const Capsule &capsule, const NiPoint3 &direction);

struct NiMatrix3 {
  float x, y, z;
  float w;
  operator NiPoint3() const { return NiPoint3(x, y, z); }
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

// src: support routines for the two component shapes and their directed edges
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_4(const SweptCapsule &arShape1,
                                       const SweptOrientedBox &arShape2,
                                       const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Capsule(arShape1.capsule, arDirection);
    if (arShape1.sweep.dot(arDirection) > 0.0f)
      supportPoint += arShape1.sweep;
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Box(arShape2.box, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_4

// @f4 0x140930c70  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_6

// @f4 0x140930e60  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_4

// @f4 0x140931050  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_4

// @f4 0x140931240  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0xc];
    Vec3 c0c;
    Vec3 v1;
    Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(const LocalB* b, float dx, float dy, float dz) {
    Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, const LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point_4

// @f4 0x140931640  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_5

// @f4 0x140931830  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_5

// @f4 0x1409319e0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_5

// @f4 0x140931b90  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_5

// @f4 0x140931d40  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point_5

// @f4 0x140931ed0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_6 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_AABB_6

// @f4 0x140931ff0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Box(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Box_6

// @f4 0x140932120  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_7 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_7(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_7

// @f4 0x140932250  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Cone_6

// @f4 0x140932380  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_HalfSpace_6

// @f4 0x1409324b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point_6 {
struct Capsule { char m_data[0x24]; };
struct SweptShapeCapsule { int m_shapeType; Capsule mShape; NiPoint3 mTranslation; };
struct Point { int m_pad; NiPoint3 m_Point; };

void CombatMathUtilities_CalculateSupport_Capsule(NiPoint3* result, const Capsule* shape, const NiPoint3* direction);

// CombatMathUtilities::CalculateSupport<SweptShape<Capsule>, Point>  // src: PDB 1.10.155
NiPoint3* CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point_6(NiPoint3* result, const SweptShapeCapsule* arShape1, const Point* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_Capsule(&support1, &arShape1->mShape, arDirection);

    float dot = arShape1->mTranslation.y * arDirection->y
              + arShape1->mTranslation.x * arDirection->x
              + arShape1->mTranslation.z * arDirection->z;

    if (dot > 0.0f)
    {
        support1.x += arShape1->mTranslation.x;
        support1.y += arShape1->mTranslation.y;
        support1.z += arShape1->mTranslation.z;
    }

    NiPoint3 delta;
    delta.x = support1.x - arShape2->m_Point.x;
    delta.y = support1.y - arShape2->m_Point.y;
    delta.z = support1.z - arShape2->m_Point.z;

    result->x = delta.x;
    result->y = delta.y;
    result->z = delta.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Capsule_Point_6

// @f4 0x140932570  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_4 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x3c.
struct DirectedShape3c {
    uint32_t unk00;      // 00
    char part[0x38];     // 04
    Float3 direction;    // 3C
};

Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_SweptShape_Cone_4(Float3* result, void* arSweptShape, const Float3* arDirection)
{
    DirectedShape3c* shape = static_cast<DirectedShape3c*>(arSweptShape);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone(result, shape->part, arDirection);
    if (shape->direction.x * arDirection->x + shape->direction.y * arDirection->y + shape->direction.z * arDirection->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_4

// @f4 0x140932600  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Cone_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_5

// @f4 0x1409327b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_4 {
struct NiPoint3 {
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};

struct LineSegment {
  NiPoint3 Start;
  NiPoint3 Vector;
};

struct Cone {
  unsigned shapeType;
  LineSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeType;
  Cone cone;
  NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const Cone &cone, const NiPoint3 &direction);

struct SweptBounds {
  NiPoint3 normal, minimum, maximum, edge[2];
};

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_4(const SweptCone &arShape1,
                            const SweptBounds &arShape2,
                            const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1.cone, arDirection);
  if (arShape1.sweep.dot(arDirection) > 0.0f)
    support1 += arShape1.sweep;

  const NiPoint3 opposite = -arDirection;
  NiPoint3 right(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
                      opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
                      opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return support1 - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_4

// @f4 0x1409329f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_4 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct LineSegment {
  NiPoint3 Start;
  NiPoint3 Vector;
};

struct Cone {
  unsigned shapeType;
  LineSegment segment;
  float axisLength;
  float baseRadius, topRadius;
};

struct SweptCone {
  unsigned shapeType;
  Cone cone;
  NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const Cone &cone, const NiPoint3 &direction);

struct NiMatrix3 {
  float x, y, z;
  float w;
  operator NiPoint3() const { return NiPoint3(x, y, z); }
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

// src: support routines for the two component shapes and their directed edges
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_4(const SweptCone &arShape1,
                                       const SweptOrientedBox &arShape2,
                                       const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Cone(arShape1.cone, arDirection);
    if (arShape1.sweep.dot(arDirection) > 0.0f)
      supportPoint += arShape1.sweep;
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Box(arShape2.box, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_4

// @f4 0x140932c00  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_4

// @f4 0x140932df0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_6

// @f4 0x140932fe0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_4

// @f4 0x1409331d0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0xc];
    Vec3 c0c;
    Vec3 v1;
    Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(const LocalB* b, float dx, float dy, float dz) {
    Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, const LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point_4

// @f4 0x1409335d0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Cone(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[2];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_5

// @f4 0x1409337c0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_5

// @f4 0x140933970  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_5

// @f4 0x140933b20  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_5

// @f4 0x140933cd0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Cone(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[2];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point_5

// @f4 0x140933e60  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_6 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Cone(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_AABB_6

// @f4 0x140933f80  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Box(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Box_6

// @f4 0x1409340b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Capsule_6

// @f4 0x1409341e0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_7 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Cone_7(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_7

// @f4 0x140934310  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_HalfSpace_6

// @f4 0x140934440  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point_6 {
struct Vec3
{
    float x;
    float y;
    float z;
};

struct AInner
{
    char pad[0x28];
};

struct A
{
    char pad[4];
    AInner inner;
    float vx;
    float vy;
    float vz;
};

struct B
{
    float pad;
    float x;
    float y;
    float z;
};

void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, AInner* a, const Vec3* dir);

Vec3* CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point_6(Vec3* result, A* arShape1, B* arShape2, const Vec3* arDirection)
{
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_Cone(&support1, &arShape1->inner, arDirection);

    float dot = arShape1->vy * arDirection->y + arShape1->vx * arDirection->x + arShape1->vz * arDirection->z;

    if (dot > 0.0f)
    {
        support1.x += arShape1->vx;
        support1.y += arShape1->vy;
        support1.z += arShape1->vz;
    }

    Vec3 tmp;
    tmp.x = support1.x - arShape2->x;
    tmp.y = support1.y - arShape2->y;
    tmp.z = support1.z - arShape2->z;
    *result = tmp;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Cone_Point_6

// @f4 0x140934500  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_4 {

// Inner convex shape swept along an offset (0x30 bytes).
struct SweptCore
{
    uint32_t unk00;
    uint8_t core[0x20];
    NiPoint3 offset;
};

struct SweptShape
{
    uint32_t unk00;
    SweptCore inner;
    NiPoint3 offset;
};

NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace(const SweptCore& shape, const NiPoint3& direction);

// Support point in a direction: the inner shape's, moved by the offset when it faces that direction.
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_4(const SweptShape& arSweptShape, const NiPoint3& arDirection)
{
    NiPoint3 support = CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace(arSweptShape.inner, arDirection);
    if (arSweptShape.offset.Dot(arDirection) > 0.0f)
        support += arSweptShape.offset;
    return support;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_4

// @f4 0x140934590  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_5

// @f4 0x140934740  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_4 {
struct NiPoint3 {
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    const float projectedX = x * v.x;
    return projectedX + y * v.y + z * v.z;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};

struct HalfSpace {
  unsigned type;
  NiPoint3 normal;
  float planeConstant;
  NiPoint3 origin;
};
struct SweptPlane {
  unsigned shapeType;
  HalfSpace plane;
  NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const HalfSpace &plane, const NiPoint3 &direction);

struct SweptBounds {
  NiPoint3 normal, minimum, maximum, edge[2];
};

NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_4(const SweptPlane &arShape1,
                            const SweptBounds &arShape2,
                            const NiPoint3 &arDirection) {
  NiPoint3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.plane, arDirection);
  if (arShape1.sweep.dot(arDirection) > 0.0f)
    support1 += arShape1.sweep;

  const NiPoint3 opposite = -arDirection;
  NiPoint3 right(opposite.x > 0.0f ? arShape2.maximum.x : arShape2.minimum.x,
                      opposite.y > 0.0f ? arShape2.maximum.y : arShape2.minimum.y,
                      opposite.z > 0.0f ? arShape2.maximum.z : arShape2.minimum.z);

  for (unsigned i = 0; i < 2; ++i) {
    const NiPoint3 &edge = arShape2.edge[i];
    const float projectedY = opposite.y * edge.y;
    if (opposite.x * edge.x + projectedY + opposite.z * edge.z > 0.0f)
      right += edge;
  }

  return support1 - right;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_4

// @f4 0x140934980  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_4 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

struct HalfSpace {
  unsigned type;
  NiPoint3 normal;
  float planeConstant;
  NiPoint3 origin;
};
struct SweptPlane {
  unsigned shapeType;
  HalfSpace plane;
  NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const HalfSpace &plane, const NiPoint3 &direction);

struct NiMatrix3 {
  float x, y, z;
  float w;
  operator NiPoint3() const { return NiPoint3(x, y, z); }
};
struct __declspec(align(16)) Box {
  NiMatrix3 origin;
  NiMatrix3 axes[3];
  NiPoint3 Center;
  float extents[3];
};

struct SweptOrientedBox {
  NiMatrix3 bounds[2];
  Box box;
  struct __declspec(align(16)) Edge {
    NiPoint3 value;
  };
  Edge edges[2];
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box &box, const NiPoint3 &direction);

// src: support routines for the two component shapes and their directed edges
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_4(const SweptPlane &arShape1,
                                       const SweptOrientedBox &arShape2,
                                       const NiPoint3 &arDirection) {
  NiPoint3 first;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.plane, arDirection);
    if (arShape1.sweep.dot(arDirection) > 0.0f)
      supportPoint += arShape1.sweep;
    first = supportPoint;
  }
  NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
  NiPoint3 second;
  {
    NiPoint3 supportPoint = CombatMathUtilities_CalculateSupport_Box(arShape2.box, NiPoint3(opposite));
    for (unsigned i = 0; i < 2; ++i) {
      const NiPoint3 &edge = arShape2.edges[i].value;
      if (edge.dot(opposite) > 0.0f)
        supportPoint += edge;
    }
    second = supportPoint;
  }
  return first - second;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_4

// @f4 0x140934b90  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_4

// @f4 0x140934d80  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_4

// @f4 0x140934f70  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between nested translated bounding volumes.
// src: reasoned name
Vec3* GetNestedSupportDiff(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_6

// @f4 0x140935160  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0xc];
    Vec3 c0c;
    Vec3 v1;
    Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    float d = v.x * dir.x;
    d += v.y * dir.y;
    d += v.z * dir.z;
    if (d > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static __forceinline Vec3 SupB(const LocalB* b, float dx, float dy, float dz) {
    Vec3 s = b->c0c;
    float d1 = b->v1.y * dy;
    d1 += b->v1.x * dx;
    d1 += b->v1.z * dz;
    if (d1 > 0.0f) {
        s.x += b->v1.x;
        s.y += b->v1.y;
        s.z += b->v1.z;
    }
    float d2 = b->v2.y * dy;
    d2 += b->v2.x * dx;
    d2 += b->v2.z * dz;
    if (d2 > 0.0f) {
        s.x += b->v2.x;
        s.y += b->v2.y;
        s.z += b->v2.z;
    }
    return s;
}

// Returns support vertex difference between translated shape A and two-extent box B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, LocalA* arShape1, const LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point_4

// @f4 0x140935560  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[2];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_5

// @f4 0x140935750  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x10];
    uint8_t inner[0x60];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_5

// @f4 0x140935900  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x24];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_5

// @f4 0x140935ab0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_5 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

struct LocalB {
    uint8_t pad00[0x4];
    uint8_t inner[0x28];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

static inline Vec3 SupB(void* inner, const Vec3& v, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    if (v.x * dx + v.y * dy + v.z * dz > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between two translated bounding volumes.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_5(Vec3* out, LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->ext, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_5

// @f4 0x140935c60  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[2];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point_5

// @f4 0x140935df0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_6 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.baseShape, arDirection);
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) support1 += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_AABB_6

// @f4 0x140935f10  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Box(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Box_6

// @f4 0x140936040  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Capsule_6

// @f4 0x140936170  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_6 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_6(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Cone_6

// @f4 0x1409362a0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_7 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x4];
    uint8_t inner[0x20];
    Vec3 ext;
};

extern "C" {
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);
}

static inline Vec3 SupA(void* inner, const Vec3& v, const Vec3& dir) {
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &dir);
    if (v.x * dir.x + v.y * dir.y + v.z * dir.z > 0.0f) {
        s.x += v.x;
        s.y += v.y;
        s.z += v.z;
    }
    return s;
}

// Returns support vertex difference between transformed shape A and shape B.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_7(Vec3* out, LocalA* arShape1, void* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->inner, arShape1->ext, *arDirection);
    Vec3 support2;
    {
        Vec3 support1 = { -arDirection->x, -arDirection->y, -arDirection->z };
        CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &support1);
    }
    out->x = sA.x - support2.x;
    out->y = sA.y - support2.y;
    out->z = sA.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_7

// @f4 0x1409363d0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point_6 {
class NiPoint3 {
public:
  float x, y, z;

  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  float dot(const NiPoint3 &v) const {
    return y * v.y + x * v.x + z * v.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};


namespace CombatMathUtilities {
template<class Derived>
class ShapeT {
    unsigned shapeType;
};

class Plane {
    NiPoint3 Normal;
    float fPosition;
};

class HalfSpace : public ShapeT<HalfSpace> {
    Plane m_Plane;
    NiPoint3 Point;
};

template<class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T shape;
    NiPoint3 sweep;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 point;
};

template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);
}

extern NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const CombatMathUtilities::HalfSpace& arHalfSpace, const NiPoint3& arDirection);

namespace CombatMathUtilities {
template<>
// src: PC_PDB_2019 0x1409363d0
NiPoint3 CalculateSupport(const SweptShape<HalfSpace>& arShape1, const Point& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1.shape, arDirection);
    if (arShape1.sweep.dot(arDirection) > 0.0f)
        support1 += arShape1.sweep;
    return support1 - arShape2.point;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_HalfSpace_Point_6

// @f4 0x140936490  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_4 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x24.
struct DirectedShape24 {
    uint32_t unk00;      // 00
    char part[0x20];     // 04
    Float3 direction;    // 24
};

Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Point(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_SweptShape_Point_3(Float3* result, void* arSweptShape, const Float3* arDirection)
{
    DirectedShape24* shape = static_cast<DirectedShape24*>(arSweptShape);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Point(result, shape->part, arDirection);
    if (shape->direction.x * arDirection->x + shape->direction.y * arDirection->y + shape->direction.z * arDirection->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_4

// @f4 0x140936520  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_5

// @f4 0x140936670  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB_4 {


namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    NiPoint3 Axis;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
    float fRadius;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
    float fRadius;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = arSweptShape.mShape.Position;
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, arDirection);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140936670
template <>
NiPoint3 CalculateSupport<
    SweptShape<Point>,
    SweptShape<SweptShape<AABB> >>(
    const SweptShape<Point>& arShape1,
    const SweptShape<SweptShape<AABB> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB_4

// @f4 0x140936870  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    Vec3 c08;
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x20];
    uint8_t inner[0x60];
    Vec3 v1;
    uint8_t pad_bv[0x4];
    Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* obj, const Vec3* dir);

static __forceinline Vec3 SupA(const Vec3& c08, const Vec3& v1, const Vec3& dir) {
    Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Box(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, const LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->c08, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_4

// @f4 0x140936a60  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    Vec3 c08;
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x24];
    Vec3 v1;
    Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* obj, const Vec3* dir);

static __forceinline Vec3 SupA(const Vec3& c08, const Vec3& v1, const Vec3& dir) {
    Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Capsule(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, const LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->c08, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule_4

// @f4 0x140936c30  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    Vec3 c08;
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x28];
    Vec3 v1;
    Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* obj, const Vec3* dir);

static __forceinline Vec3 SupA(const Vec3& c08, const Vec3& v1, const Vec3& dir) {
    Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_Cone(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, const LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->c08, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_4

// @f4 0x140936e00  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace_4 {
struct Vec3 {
    float x, y, z;
};

struct LocalA {
    uint8_t pad00[0x8];
    Vec3 c08;
    Vec3 v1;
};

struct LocalB {
    uint8_t pad00[0x8];
    uint8_t inner[0x20];
    Vec3 v1;
    Vec3 v2;
};

extern "C" void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* obj, const Vec3* dir);

static __forceinline Vec3 SupA(const Vec3& c08, const Vec3& v1, const Vec3& dir) {
    Vec3 s = c08;
    if (v1.x * dir.x + v1.y * dir.y + v1.z * dir.z > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    return s;
}

static __forceinline Vec3 SupB(void* inner, const Vec3& v1, const Vec3& v2, float dx, float dy, float dz) {
    Vec3 d = { dx, dy, dz };
    Vec3 s;
    CombatMathUtilities_CalculateSupport_HalfSpace(&s, inner, &d);
    float d1 = v1.y * dy;
    d1 += v1.x * dx;
    d1 += v1.z * dz;
    if (d1 > 0.0f) {
        s.x += v1.x;
        s.y += v1.y;
        s.z += v1.z;
    }
    float d2 = v2.y * dy;
    d2 += v2.x * dx;
    d2 += v2.z * dz;
    if (d2 > 0.0f) {
        s.x += v2.x;
        s.y += v2.y;
        s.z += v2.z;
    }
    return s;
}

// Returns support vertex difference between box A and nested two-extent shape B.
// src: reasoned name
Vec3* SupportDiff(Vec3* out, const LocalA* arShape1, LocalB* arShape2, const Vec3* arDirection) {
    Vec3 sA = SupA(arShape1->c08, arShape1->v1, *arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 sB = SupB(arShape2->inner, arShape2->v1, arShape2->v2, nx, ny, nz);
    out->x = sA.x - sB.x;
    out->y = sA.y - sB.y;
    out->z = sA.z - sB.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace_4

// @f4 0x140936fd0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_6 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs point(s2))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.pt;
    if (arShape2.sweep1.DotYXZ(negDir) > 0.0f) supB += arShape2.sweep1;
    if (arShape2.sweep2.DotYXZ(negDir) > 0.0f) supB += arShape2.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_6

// @f4 0x140937360  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs aabb(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB_5

// @f4 0x140937510  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Box(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.Dot(negDir) > 0.0f) support2 += arShape2.sweep1;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_5

// @f4 0x140937690  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Capsule(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.Dot(negDir) > 0.0f) support2 += arShape2.sweep1;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule_5

// @f4 0x140937810  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_5 {

// Point shape: support point is the point itself.
struct PointShape
{
    float radius;
    NiPoint3 point;

    NiPoint3 GetSupport(const NiPoint3&) const { return point; }
};

// Disc-like shape whose support point is computed out of line.
struct DiscShape
{
    float unk00;
    NiPoint3 center;
    NiPoint3 axis;
    float unk1C;
    float radius;
    float unk24;

    NiPoint3 GetSupport(const NiPoint3& direction) const;
};

NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const DiscShape& shape, NiPoint3 direction);

inline NiPoint3 DiscShape::GetSupport(const NiPoint3& direction) const
{
    return CombatMathUtilities_CalculateSupport_Cone(*this, direction);
}

// Shape swept along a translation: the support point moves by the sweep when it faces the direction.
template <class T>
struct SweptShape
{
    uint32_t type;
    T shape;
    NiPoint3 sweep;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        NiPoint3 support = shape.GetSupport(direction);
        if (sweep.Dot(direction) > 0.0f)
            support += sweep;
        return support;
    }
};

// Support point of the Minkowski difference of a swept point and a swept disc.
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_5(const SweptShape<PointShape>& arShape1, const SweptShape<DiscShape>& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 a = arShape1.GetSupport(arDirection);
    NiPoint3 support2 = arShape2.GetSupport(-arDirection);
    return a - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_5

// @f4 0x140937990  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace_5 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[2];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.Dot(negDir) > 0.0f) support2 += arShape2.sweep1;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace_5

// @f4 0x140937b10  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB_6 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint64_t headerData[1];
    Vec3 pt;
    Vec3 sweep1;
};
struct ShapeB {
    uint32_t headerData[1];
    AABB box;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for point(s1) vs aabb(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.pt;
    if (arShape1.sweep1.Dot(arDirection) > 0.0f) supA += arShape1.sweep1;
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_AABB_6

// @f4 0x140937c10  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_6 {

struct PlaneObject {
    uint64_t field_0000;
    NiPoint3 origin;
    NiPoint3 extent;
};

struct Transform;

NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Transform* transform, const NiPoint3& vector);

// Returns the origin (advanced by the extent when the direction points along it) minus the transformed, negated direction.
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_6(const PlaneObject* arShape1, const Transform* arShape2, const NiPoint3& arDirection)
{
    NiPoint3 corner = arShape1->origin;
    if (arShape1->extent.Dot(arDirection) > 0.0f) {
        corner += arShape1->extent;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2, -arDirection);
    return corner - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Box_6

// @f4 0x140937d00  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule_6 {

struct PlaneObject {
    uint64_t field_0000;
    NiPoint3 origin;
    NiPoint3 extent;
};

struct Transform;

NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const Transform* transform, const NiPoint3& vector);

// Returns the origin (advanced by the extent when the direction points along it) minus the transformed, negated direction.
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule_6(const PlaneObject* arShape1, const Transform* arShape2, const NiPoint3& arDirection)
{
    NiPoint3 corner = arShape1->origin;
    if (arShape1->extent.Dot(arDirection) > 0.0f) {
        corner += arShape1->extent;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Capsule(arShape2, -arDirection);
    return corner - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Capsule_6

// @f4 0x140937df0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_6 {

struct BoundsPlane {
    uint64_t field_0000;
    NiPoint3 origin;
    NiPoint3 extent;
};

struct Transform;

NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const Transform* transform, const NiPoint3& vector);

// Returns the plane's origin (advanced by its extent when the direction points along it) minus the transformed,
// negated direction.
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_6(const BoundsPlane* arShape1, const Transform* arShape2, const NiPoint3& arDirection)
{
    NiPoint3 corner = arShape1->origin;
    if (arShape1->extent.Dot(arDirection) > 0.0f) {
        corner += arShape1->extent;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Cone(arShape2, -arDirection);
    return corner - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_Cone_6

// @f4 0x140937ee0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace_6 {

struct PlaneObject {
    uint64_t field_0000;
    NiPoint3 origin;
    NiPoint3 extent;
};

struct Transform;

NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const Transform* transform, const NiPoint3& vector);

// Returns the origin (advanced by the extent when the direction points along it) minus the transformed, negated direction.
NiPoint3 CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace_6(const PlaneObject* arShape1, const Transform* arShape2, const NiPoint3& arDirection)
{
    NiPoint3 corner = arShape1->origin;
    if (arShape1->extent.Dot(arDirection) > 0.0f) {
        corner += arShape1->extent;
    }
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2, -arDirection);
    return corner - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Point_HalfSpace_6

// @f4 0x140938050  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Sphere_2 {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x28.
struct DirectedShape28 {
    uint32_t unk00;      // 00
    char part[0x24];     // 04
    Float3 direction;    // 28
};

Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Sphere(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_SweptShape_Sphere_2(Float3* result, void* arSweptShape, const Float3* arDirection)
{
    DirectedShape28* shape = static_cast<DirectedShape28*>(arSweptShape);
    CombatMathUtilities_CalculateSupport_CombatMathUtilities_Sphere(result, shape->part, arDirection);
    if (shape->direction.x * arDirection->x + shape->direction.y * arDirection->y + shape->direction.z * arDirection->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_SweptShape_Sphere_2

// @f4 0x1409382c0  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB {
// src: PDB 1.10.155
namespace CombatMathUtilities
{
struct NiPoint3
{
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155
struct AABB
{
    NiPoint3 Min;
    NiPoint3 Max;
};

// src: PDB 1.10.155
template <typename Shape>
struct SweptShape
{
    uint32_t m_unk000;
    uint32_t m_unk004;
    Shape mShape;
    NiPoint3 Translation;
};
} // namespace CombatMathUtilities

// Support point of the swept shape in the direction of travel: the far extent of
// the box for every axis that the move advances along, plus the translation when
// the move carries the shape forward.  // src: PDB 1.10.155
CombatMathUtilities::NiPoint3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB(CombatMathUtilities::NiPoint3* apResult,
                                             const CombatMathUtilities::SweptShape<CombatMathUtilities::AABB>* arSweptShape,
                                             const CombatMathUtilities::NiPoint3* arDirection)
{
    const CombatMathUtilities::AABB& rShape = arSweptShape->mShape;

    float fDirectionZ = arDirection->z;
    float fBoundZ = fDirectionZ > 0.0f ? rShape.Max.z : rShape.Min.z;

    float fDirectionY = arDirection->y;
    float fBoundY = fDirectionY > 0.0f ? rShape.Max.y : rShape.Min.y;

    float fDirectionX = arDirection->x;
    float fBoundX = fDirectionX > 0.0f ? rShape.Max.x : rShape.Min.x;

    float fTranslationX = arSweptShape->Translation.x;
    float fTranslationY = arSweptShape->Translation.y;
    float fTranslationZ = arSweptShape->Translation.z;

    apResult->x = fBoundX;
    apResult->y = fBoundY;
    apResult->z = fBoundZ;

    // The translation only pushes the extent outward when the shape moves along the direction.
    if (fTranslationX * fDirectionX + fTranslationY * fDirectionY + fTranslationZ * fDirectionZ > 0.0f)
    {
        apResult->x = fTranslationX + fBoundX;
        apResult->y = fTranslationY + fBoundY;
        apResult->z = fTranslationZ + fBoundZ;
    }

    return apResult;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_AABB

// @f4 0x1409383b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape {

// Axis-aligned box shape: support point is the corner furthest along the direction.
struct AABB
{
    uint32_t type;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& dir) const
    {
        return NiPoint3(dir.x > 0.0f ? max.x : min.x, dir.y > 0.0f ? max.y : min.y, dir.z > 0.0f ? max.z : min.z);
    }
};

// A shape swept along a vector.
template <class T>
struct SweptShape
{
    uint32_t type;
    T shape;
    NiPoint3 sweep;

    NiPoint3 GetSupport(const NiPoint3& dir) const
    {
        NiPoint3 support = shape.GetSupport(dir);
        if (sweep.Dot(dir) > 0.0f)
            support += sweep;
        return support;
    }
};

// Support point of the Minkowski difference box - twice-swept box along dir.
NiPoint3 CombatMathUtilities_CalculateSupport_AABB_SweptShape(const AABB& arShape1, const SweptShape<SweptShape<AABB> >& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 supportA = arShape1.GetSupport(arDirection);
    NiPoint3 supportB = arShape2.GetSupport(-arDirection);
    return supportA - supportB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape

// @f4 0x140938590  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Box {


namespace CombatMathUtilities {

template <class Derived>
class ShapeT {
public:
    uint32_t typeTag;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;
};

NiPoint3 CalculateSupport(const Box& arBox, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Capsule& arCapsule, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const Cone& arCone, const NiPoint3& arDirection);
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection);

__forceinline NiPoint3 GetPointSupport(const Point& arPoint) {
    return arPoint.Position;
}

__forceinline NiPoint3 CalculateSupport(const Sphere& arSphere, const NiPoint3& arDirection) {
    NiPoint3 dir = arDirection;
    dir.Unitize();
    return arSphere.Center + dir * arSphere.fRadius;
}

__forceinline NiPoint3 CalculateSupport(const AABB& arAABB, const NiPoint3& arDirection) {
    return NiPoint3(
        (arDirection.x > 0.0f) ? arAABB.Max.x : arAABB.Min.x,
        (arDirection.y > 0.0f) ? arAABB.Max.y : arAABB.Min.y,
        (arDirection.z > 0.0f) ? arAABB.Max.z : arAABB.Min.z);
}

__forceinline NiPoint3 CalculateSupport(const SweptShape<Point>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = GetPointSupport(arSweptShape.mShape);
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T>& arSweptShape, const NiPoint3& arDirection) {
    NiPoint3 pt = CalculateSupport(arSweptShape.mShape, NiPoint3(arDirection));
    if (arSweptShape.Translation.Dot(arDirection) > 0.0f) {
        pt += arSweptShape.Translation;
    }
    return pt;
}

template <class S1, class S2>
NiPoint3 CalculateSupport(const S1& arShape1, const S2& arShape2, const NiPoint3& arDirection);

// src: PC_PDB_2019 0x140938590
template <>
NiPoint3 CalculateSupport<
    AABB,
    SweptShape<SweptShape<Box> >>(
    const AABB& arShape1,
    const SweptShape<SweptShape<Box> >& arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1 = CalculateSupport(arShape1, arDirection);
    NiPoint3 support2 = CalculateSupport(arShape2, -arDirection);
    return support1 - support2;
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Box

// @f4 0x140938760  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Capsule {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint64_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s2))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Capsule(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.DotYXZ(negDir) > 0.0f) support2 += arShape2.sweep1;
    if (arShape2.sweep2.DotYXZ(negDir) > 0.0f) support2 += arShape2.sweep2;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Capsule

// @f4 0x140938910  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Cone {

// Axis-aligned box shape: support point is the corner facing the direction.
struct AABB
{
    uint32_t unk00;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        return NiPoint3(direction.x > 0.0f ? max.x : min.x, direction.y > 0.0f ? max.y : min.y,
                        direction.z > 0.0f ? max.z : min.z);
    }
};

struct Cone
{
    uint64_t unk00;
};

// Shape swept along two offsets.
struct SweptShape
{
    uint64_t unk00;
    Cone inner;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiPoint3 sweepA;
    NiPoint3 sweepB;
};

NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const Cone& shape, NiPoint3 direction);

// Support point of the box minus the swept shape (their Minkowski difference) in the given direction:
// the box corner facing the direction less the shape's support point in the opposite direction, each sweep
// offset added when it points that way.
NiPoint3 CombatMathUtilities_CalculateSupport_AABB_SweptShape_Cone(const AABB& arShape1, const SweptShape& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 boxPoint = arShape1.GetSupport(arDirection);
    NiPoint3 back = -arDirection;
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Cone(arShape2.inner, back);
    const NiPoint3& sweepA = arShape2.sweepA;
    if (sweepA.Dot(back) > 0.0f)
        support2 += sweepA;
    const NiPoint3& sweepB = arShape2.sweepB;
    if (sweepB.Dot(back) > 0.0f)
        support2 += sweepB;
    return boxPoint - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Cone

// @f4 0x140938ac0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_HalfSpace {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint64_t headerData[1];
    uint64_t baseShape[4];
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s2))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.DotYXZ(negDir) > 0.0f) support2 += arShape2.sweep1;
    if (arShape2.sweep2.DotYXZ(negDir) > 0.0f) support2 += arShape2.sweep2;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_HalfSpace

// @f4 0x140938c70  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Point {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint32_t headerData[3];
    Vec3 pt;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs point(s2))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.pt;
    if (arShape2.sweep1.DotYXZ(negDir) > 0.0f) supB += arShape2.sweep1;
    if (arShape2.sweep2.DotYXZ(negDir) > 0.0f) supB += arShape2.sweep2;
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Point

// @f4 0x140938fc0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_2 {

// Axis-aligned box shape: the corner furthest along a direction is its support point.
struct AABB {
    uint32_t type;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        return NiPoint3(direction.x > 0.0f ? max.x : min.x, direction.y > 0.0f ? max.y : min.y,
                        direction.z > 0.0f ? max.z : min.z);
    }
};

// Box swept along an offset: the swept end is used when the offset points along the direction.
struct SweptBoxShape {
    uint32_t type;
    AABB box;
    NiPoint3 sweep;

    NiPoint3 GetSupport(const NiPoint3& direction) const
    {
        NiPoint3 point = box.GetSupport(direction);
        if (sweep.Dot(direction) > 0.0f)
            point += sweep;
        return point;
    }
};

// Support point of the Minkowski difference of a box and a swept box.
NiPoint3 CombatMathUtilities_CalculateSupport_AABB_SweptShape_2(const AABB& arShape1, const SweptBoxShape& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 first = arShape1.GetSupport(arDirection);
    NiPoint3 second = arShape2.GetSupport(-arDirection);
    return NiPoint3(first.x - second.x, first.y - second.y, first.z - second.z);
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_2

// @f4 0x140939140  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Box_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Box(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint64_t headerData[2];
    uint64_t baseShape[12];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.Dot(negDir) > 0.0f) support2 += arShape2.sweep1;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Box_2

// @f4 0x1409392b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Capsule_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[9];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Capsule(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.Dot(negDir) > 0.0f) support2 += arShape2.sweep1;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Capsule_2

// @f4 0x140939420  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Cone_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Cone(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[10];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Cone(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.Dot(negDir) > 0.0f) support2 += arShape2.sweep1;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Cone_2

// @f4 0x140939590  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_HalfSpace_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint32_t headerData[1];
    uint32_t baseShape[8];
    Vec3 sweep1;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2.baseShape, Vec3(negDir));
    if (arShape2.sweep1.Dot(negDir) > 0.0f) support2 += arShape2.sweep1;
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_HalfSpace_2

// @f4 0x140939700  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Point_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.DotYXZ(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs point(s1))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return supA - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_SweptShape_Point_2

// @f4 0x140939820  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_Box {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Box(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const void* arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2, negDir);
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_Box

// @f4 0x140939900  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_Capsule {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const void* arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Capsule(arShape2, negDir);
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_Capsule

// @f4 0x1409399e0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_Cone {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Cone(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const void* arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_Cone(arShape2, negDir);
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_Cone

// @f4 0x140939ac0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_AABB_HalfSpace {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeA {
    uint32_t headerData[1];
    AABB box;
};

// src: reasoned name (compute Minkowski support difference for aabb(s0) vs ext(s0))
Vec3 ComputeSupportDiff(const ShapeA& arShape1, const void* arShape2, const Vec3& arDirection) {
    Vec3 supA = arShape1.box.Support(arDirection);
    Vec3 negDir = -arDirection;
    Vec3 support2 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2, negDir);
    return supA - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_AABB_HalfSpace

// @f4 0x140939ba0  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box {

struct Object
{
    char pad00[0x10];
    char sub[0x60];                 // 0x10
    float nx, ny, nz;               // 0x70
};

NiPoint3 CombatMathUtilities_CalculateSupport_Box(const void* sub);

NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box(const Object* arSweptShape, const NiPoint3* arDirection)
{
    NiPoint3 result = CombatMathUtilities_CalculateSupport_Box(arSweptShape->sub);
    if (arSweptShape->nx * arDirection->x + arSweptShape->ny * arDirection->y + arSweptShape->nz * arDirection->z > 0.0f)
    {
        result.x = arSweptShape->nx + result.x;
        result.y = result.y + arSweptShape->ny;
        result.z = arSweptShape->nz + result.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Box

// @f4 0x140939c30  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_2 {
struct Object;

void CombatMathUtilities_CalculateSupport_Box(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_Box(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_Box_2(Object* arShape1, Object* arShape2, const Vector3& arDirection)
{
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_Box(&support1, arShape1, &arDirection);
    Vector3 negated = { -arDirection.x, -arDirection.y, -arDirection.z };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_Box(&support2, arShape2, &negated);
    Vector3 result = { support1.x - support2.x, support1.y - support2.y, support1.z - support2.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_2

// @f4 0x140939ce0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_AABB {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Box(const void* shape, const Vec3& dir);
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.box.Support(negDir);
    if (arShape2.sweep1.Dot(negDir) > 0.0f) supB += arShape2.sweep1;
    if (arShape2.sweep2.Dot(negDir) > 0.0f) supB += arShape2.sweep2;
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_AABB

// @f4 0x140939e90  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape {

struct Placement {
    uint32_t field_00[8];
    NiPoint3 anchor;
    uint32_t field_2c[21];
    NiPoint3 axisA;
    uint32_t field_8c;
    NiPoint3 axisB;
};

NiPoint3 CombatMathUtilities_CalculateSupport_Box(void* owner, const NiPoint3* direction);
void CombatMathUtilities_CalculateSupport_Box(NiPoint3* result, const NiPoint3* first, const NiPoint3* second);

// Offsets a point against a direction relative to a placement.
NiPoint3 CombatMathUtilities_CalculateSupport_Box_SweptShape(void* arShape1, const Placement* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1, arDirection);
    float reversedX = -arDirection->x;
    float reversedY = -arDirection->y;
    float reversedZ = -arDirection->z;
    NiPoint3 reversed;
    reversed.x = reversedX;
    reversed.y = reversedY;
    reversed.z = reversedZ;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Box(&support2, &arShape2->anchor, &reversed);
    if (arShape2->axisA.x * reversedX + arShape2->axisA.y * reversedY + arShape2->axisA.z * reversedZ > 0) {
        support2.x += arShape2->axisA.x;
        support2.y += arShape2->axisA.y;
        support2.z += arShape2->axisA.z;
    }
    if (arShape2->axisB.x * reversedX + arShape2->axisB.y * reversedY + arShape2->axisB.z * reversedZ > 0) {
        support2.x += arShape2->axisB.x;
        support2.y += arShape2->axisB.y;
        support2.z += arShape2->axisB.z;
    }
    NiPoint3 result;
    result.x = support1.x - support2.x;
    result.y = support1.y - support2.y;
    result.z = support1.z - support2.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape

// @f4 0x14093a030  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Capsule {

// src: reasoned
struct ScaledConvexShape;
// src: reasoned
struct NormalizedBaseShape {
    uint32_t shapeWords[9];
};

// src: reasoned
struct DualSweptNormalizedShape {
    uint64_t headerWord00;
    NormalizedBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Box(NiPoint3* outSupport, const ScaledConvexShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Capsule(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeScaledConvexNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeScaledConvexNormalizedDualSweptMinkowskiSupport(
    const ScaledConvexShape* arShape1,
    const DualSweptNormalizedShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_Box(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Capsule(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Capsule

// @f4 0x14093a1b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Cone {

// src: reasoned
struct ScaledConvexShape;
// src: reasoned
struct ConvexBaseShape {
    uint64_t shapeWords[5];
};

// src: reasoned
struct DualSweptConvexShape {
    uint64_t headerWord00;
    ConvexBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Box(NiPoint3* outSupport, const ScaledConvexShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Cone(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeScaledConvexVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeScaledConvexVsConvexDualSweptMinkowskiSupport(
    const ScaledConvexShape* arShape1,
    const DualSweptConvexShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_Box(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Cone(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Cone

// @f4 0x14093a330  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_HalfSpace {

// src: reasoned
struct ScaledConvexShape;
// src: reasoned
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

// src: reasoned
struct DualSweptShape {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Box(NiPoint3* outSupport, const ScaledConvexShape* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_HalfSpace(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeScaledConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeScaledConvexDualSweptMinkowskiSupport(
    const ScaledConvexShape* arShape1,
    const DualSweptShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_Box(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_HalfSpace

// @f4 0x14093a4b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Point {

struct Frame {
    float field_00;
    float field_04;
    float TagCount;
    NiPoint3 origin;
    NiPoint3 axis0;
    NiPoint3 axis1;
};

NiPoint3 CombatMathUtilities_CalculateSupport_Box(const void* source, const NiPoint3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
NiPoint3 CombatMathUtilities_CalculateSupport_Box_SweptShape_Point(const void* arShape1, const Frame* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1, arDirection);
    float dx = -arDirection->x;
    float dy = -arDirection->y;
    float dz = -arDirection->z;
    float px = arShape2->origin.x;
    float py = arShape2->origin.y;
    float pz = arShape2->origin.z;
    if (arShape2->axis0.x * dx + arShape2->axis0.y * dy + arShape2->axis0.z * dz > 0.0f) {
        px += arShape2->axis0.x;
        py += arShape2->axis0.y;
        pz += arShape2->axis0.z;
    }
    if (arShape2->axis1.x * dx + arShape2->axis1.y * dy + arShape2->axis1.z * dz > 0.0f) {
        px += arShape2->axis1.x;
        py += arShape2->axis1.y;
        pz += arShape2->axis1.z;
    }
    NiPoint3 result;
    result.x = support1.x - px;
    result.y = support1.y - py;
    result.z = support1.z - pz;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Point

// @f4 0x14093a7a0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_AABB_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Box(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_AABB_2

// @f4 0x14093a8f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_2 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  NiPoint3 &operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    return *this;
  }
};

namespace CombatMathUtilities {
struct BoxAxis { float x, y, z, w; };
class __declspec(align(16)) Box {
public:
    BoxAxis origin, axes[3];
    NiPoint3 center;
    float extents[3];
};
template<class Shape> class SweptShape {
public:
    unsigned type;
    Shape shape;
    NiPoint3 sweep;
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const Box& arBox, const NiPoint3& arDirection);
template<class A, class B>
NiPoint3 CalculateSupport(const A&, const B&, const NiPoint3&);

template<>
// src: PC_PDB_2019 0x14093a8f0
NiPoint3 CalculateSupport(const Box& arShape1, const SweptShape<Box>& arShape2,
                          const NiPoint3& arDirection) {
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1, arDirection);
    NiPoint3 opposite(-arDirection.x, -arDirection.y, -arDirection.z);
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_Box(arShape2.shape, NiPoint3(opposite));
    if (arShape2.sweep.dot(opposite) > 0.0f)
        support2 += arShape2.sweep;
    return support1 - support2;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_2

// @f4 0x14093aa20  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Capsule_2 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_Box_SweptShape_Capsule_2(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_Box(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_Capsule(&support2, &arShape2->m00, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Capsule_2

// @f4 0x14093ab50  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Cone_2 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    uint32_t m24;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_Cone(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_Box_SweptShape_Cone_2(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_Box(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_Cone(&support2, &arShape2->m00, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Cone_2

// @f4 0x14093ac80  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_HalfSpace_2 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_Box(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_Box_SweptShape_HalfSpace_2(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_Box(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, &arShape2->m00, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_HalfSpace_2

// @f4 0x14093adb0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Point_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Box(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_SweptShape_Point_2

// @f4 0x14093ae90  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_AABB {

struct AABB {
    uint32_t header;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(
            dir.x > 0.0f ? max.x : min.x,
            dir.y > 0.0f ? max.y : min.y,
            dir.z > 0.0f ? max.z : min.z);
    }
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Box(const void* shapeA, const NiPoint3& dir);

NiPoint3 CombatMathUtilities_CalculateSupport_Box_AABB(const void* arShape1, const AABB* arShape2, const NiPoint3& arDirection) {
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Box(arShape1, arDirection);
    NiPoint3 pointB = arShape2->Support(-arDirection);
    return support1 - pointB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_AABB

// @f4 0x14093af50  game/ai/combat/CombatMathUtilities.cpp:1625
struct Object;

void CombatMathUtilities_CalculateSupport_Box(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_Capsule(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_Box_Capsule(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_Box(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_Capsule(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}

// @f4 0x14093b000  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_Cone {
struct Object;

void CombatMathUtilities_CalculateSupport_Box(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_Cone(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_Box_Cone(Object* arShape1, Object* arShape2, const Vector3& arDirection)
{
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_Box(&support1, arShape1, &arDirection);
    Vector3 negated = { -arDirection.x, -arDirection.y, -arDirection.z };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &negated);
    Vector3 result = { support1.x - support2.x, support1.y - support2.y, support1.z - support2.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_Cone

// @f4 0x14093b0b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Box_HalfSpace {
struct Object;

void CombatMathUtilities_CalculateSupport_Box(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_Box_HalfSpace(Object* arShape1, Object* arShape2, const Vector3& arDirection)
{
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_Box(&support1, arShape1, &arDirection);
    Vector3 negated = { -arDirection.x, -arDirection.y, -arDirection.z };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &negated);
    Vector3 result = { support1.x - support2.x, support1.y - support2.y, support1.z - support2.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Box_HalfSpace

// @f4 0x14093b160  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x28.
struct DirectedShape28 {
    uint32_t unk00;      // 00
    char part[0x24];     // 04
    Float3 direction;    // 28
};

Float3* CombatMathUtilities_CalculateSupport_Capsule(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule(Float3* result, void* arSweptShape, const Float3* arDirection)
{
    DirectedShape28* shape = static_cast<DirectedShape28*>(arSweptShape);
    CombatMathUtilities_CalculateSupport_Capsule(result, shape->part, arDirection);
    if (shape->direction.x * arDirection->x + shape->direction.y * arDirection->y + shape->direction.z * arDirection->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule

// @f4 0x14093b1f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_2 {
struct Transform;

Point3* CombatMathUtilities_CalculateSupport_Capsule(Point3* result, const Transform* transform, const Point3* vector);

// Difference between a vector transformed by one transform and its negation transformed by another.
Point3* CombatMathUtilities_CalculateSupport_Capsule_2(Point3* result, const Transform* arShape1, const Transform* arShape2, const Point3* arDirection)
{
    Point3 support1;
    CombatMathUtilities_CalculateSupport_Capsule(&support1, arShape1, arDirection);
    Point3 negated;
    negated.x = -arDirection->x;
    negated.y = -arDirection->y;
    negated.z = -arDirection->z;
    Point3 support2;
    CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &negated);
    result->x = support1.x - support2.x;
    result->y = support1.y - support2.y;
    result->z = support1.z - support2.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_2

// @f4 0x14093b2a0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_AABB {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.box.Support(negDir);
    if (arShape2.sweep1.Dot(negDir) > 0.0f) supB += arShape2.sweep1;
    if (arShape2.sweep2.Dot(negDir) > 0.0f) supB += arShape2.sweep2;
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_AABB

// @f4 0x14093b450  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Box {

struct Placement {
    uint32_t field_00[8];
    NiPoint3 anchor;
    uint32_t field_2c[21];
    NiPoint3 axisA;
    uint32_t field_8c;
    NiPoint3 axisB;
};

NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(void* owner, const NiPoint3* direction);
void CombatMathUtilities_CalculateSupport_Box(NiPoint3* result, const NiPoint3* first, const NiPoint3* second);

// Offsets a point against a direction relative to a placement.
NiPoint3 CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Box(void* arShape1, const Placement* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1, arDirection);
    float reversedX = -arDirection->x;
    float reversedY = -arDirection->y;
    float reversedZ = -arDirection->z;
    NiPoint3 reversed;
    reversed.x = reversedX;
    reversed.y = reversedY;
    reversed.z = reversedZ;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Box(&support2, &arShape2->anchor, &reversed);
    if (arShape2->axisA.x * reversedX + arShape2->axisA.y * reversedY + arShape2->axisA.z * reversedZ > 0) {
        support2.x += arShape2->axisA.x;
        support2.y += arShape2->axisA.y;
        support2.z += arShape2->axisA.z;
    }
    if (arShape2->axisB.x * reversedX + arShape2->axisB.y * reversedY + arShape2->axisB.z * reversedZ > 0) {
        support2.x += arShape2->axisB.x;
        support2.y += arShape2->axisB.y;
        support2.z += arShape2->axisB.z;
    }
    NiPoint3 result;
    result.x = support1.x - support2.x;
    result.y = support1.y - support2.y;
    result.z = support1.z - support2.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Box

// @f4 0x14093b5f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape {

// src: reasoned
struct NormalizedBaseShape {
    uint32_t shapeWords[9];
};

// src: reasoned
struct DualSweptNormalizedShape {
    uint64_t headerWord00;
    NormalizedBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Capsule(NiPoint3* outSupport, const NormalizedBaseShape* shape, const NiPoint3& direction);

// ComputeNormalizedVsNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeNormalizedVsNormalizedDualSweptMinkowskiSupport(
    const NormalizedBaseShape* arShape1,
    const DualSweptNormalizedShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_Capsule(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Capsule(&support2, &arShape2->baseShape, -arDirection);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape

// @f4 0x14093b770  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Cone {

// src: reasoned
struct NormalizedShapeA;
// src: reasoned
struct ConvexBaseShape {
    uint64_t shapeWords[5];
};

// src: reasoned
struct DualSweptConvexShape {
    uint64_t headerWord00;
    ConvexBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Capsule(NiPoint3* outSupport, const NormalizedShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Cone(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeNormalizedConvexVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeNormalizedConvexVsConvexDualSweptMinkowskiSupport(
    const NormalizedShapeA* arShape1,
    const DualSweptConvexShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_Capsule(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Cone(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Cone

// @f4 0x14093b8f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_HalfSpace {

// src: reasoned
struct NormalizedShapeA;
// src: reasoned
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

// src: reasoned
struct DualSweptShape {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Capsule(NiPoint3* outSupport, const NormalizedShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_HalfSpace(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeNormalizedShapeDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeNormalizedShapeDualSweptMinkowskiSupport(
    const NormalizedShapeA* arShape1,
    const DualSweptShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_Capsule(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_HalfSpace

// @f4 0x14093ba70  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Point {

struct Frame {
    float field_00;
    float field_04;
    float TagCount;
    NiPoint3 origin;
    NiPoint3 axis0;
    NiPoint3 axis1;
};

NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const void* source, const NiPoint3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
NiPoint3 CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Point(const void* arShape1, const Frame* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1, arDirection);
    float dx = -arDirection->x;
    float dy = -arDirection->y;
    float dz = -arDirection->z;
    float px = arShape2->origin.x;
    float py = arShape2->origin.y;
    float pz = arShape2->origin.z;
    if (arShape2->axis0.x * dx + arShape2->axis0.y * dy + arShape2->axis0.z * dz > 0.0f) {
        px += arShape2->axis0.x;
        py += arShape2->axis0.y;
        pz += arShape2->axis0.z;
    }
    if (arShape2->axis1.x * dx + arShape2->axis1.y * dy + arShape2->axis1.z * dz > 0.0f) {
        px += arShape2->axis1.x;
        py += arShape2->axis1.y;
        pz += arShape2->axis1.z;
    }
    NiPoint3 result;
    result.x = support1.x - px;
    result.y = support1.y - py;
    result.z = support1.z - pz;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Point

// @f4 0x14093bd60  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_AABB_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_AABB_2

// @f4 0x14093beb0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Box_2 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint64_t u00;
    uint64_t u08;
    uint64_t m00;
    uint64_t m08;
    uint64_t m10;
    uint64_t m18;
    uint64_t m20;
    uint64_t m28;
    uint64_t m30;
    uint64_t m38;
    uint64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_Box(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Box_2(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_Capsule(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_Box(&support2, &arShape2->m00, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Box_2

// @f4 0x14093bfe0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Cone_2 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    uint32_t m24;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_Cone(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Cone_2(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_Capsule(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_Cone(&support2, &arShape2->m00, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Cone_2

// @f4 0x14093c110  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_HalfSpace_2 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_Capsule_SweptShape_HalfSpace_2(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_Capsule(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, &arShape2->m00, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_HalfSpace_2

// @f4 0x14093c240  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Point_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Capsule(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_SweptShape_Point_2

// @f4 0x14093c490  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_AABB {

struct AABB {
    uint32_t header;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(
            dir.x > 0.0f ? max.x : min.x,
            dir.y > 0.0f ? max.y : min.y,
            dir.z > 0.0f ? max.z : min.z);
    }
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Capsule(const void* shapeA, const NiPoint3& dir);

NiPoint3 CombatMathUtilities_CalculateSupport_Capsule_AABB(const void* arShape1, const AABB* arShape2, const NiPoint3& arDirection) {
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Capsule(arShape1, arDirection);
    NiPoint3 pointB = arShape2->Support(-arDirection);
    return support1 - pointB;
}

}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_AABB

// @f4 0x14093c550  game/ai/combat/CombatMathUtilities.cpp:1625
struct Object;

void CombatMathUtilities_CalculateSupport_Capsule(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_Box(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_Capsule_Box(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_Capsule(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_Box(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}

// @f4 0x14093c600  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_Cone {

extern void CombatMathUtilities_CalculateSupport_Capsule(void*, void*, void*);
extern void CombatMathUtilities_CalculateSupport_Cone(void*, void*, void*);

NiPoint3 CombatMathUtilities_CalculateSupport_Capsule_Cone(void* arShape1, void* arShape2, NiPoint3* arDirection)
{
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_Capsule(&support1, arShape1, arDirection);
    NiPoint3 o2;
    o2.x = -arDirection->x;
    o2.y = -arDirection->y;
    o2.z = -arDirection->z;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &o2);
    NiPoint3 r;
    r.x = support1.x - support2.x;
    r.y = support1.y - support2.y;
    r.z = support1.z - support2.z;
    return r;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_Cone

// @f4 0x14093c6b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Capsule_HalfSpace {
struct Object;

void CombatMathUtilities_CalculateSupport_Capsule(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_Capsule_HalfSpace(Object* arShape1, Object* arShape2, const Vector3& arDirection)
{
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_Capsule(&support1, arShape1, &arDirection);
    Vector3 negated = { -arDirection.x, -arDirection.y, -arDirection.z };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, arShape2, &negated);
    Vector3 result = { support1.x - support2.x, support1.y - support2.y, support1.z - support2.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Capsule_HalfSpace

// @f4 0x14093c860  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone {
// src: reasoned name. Three floats.
struct Float3 {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// src: reasoned name. A shape with a part at +4 and a direction at +0x2c.
struct DirectedShape2c {
    uint32_t unk00;      // 00
    char part[0x28];     // 04
    Float3 direction;    // 2C
};

Float3* CombatMathUtilities_CalculateSupport_Cone(Float3* result, void* part, const Float3* along);  // the part's extreme point along the vector

// src: reasoned name (one instance of a template). The shape's extreme point along the vector: the part's own, moved
// by the direction when the direction points along the vector.
Float3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone(Float3* result, void* arSweptShape, const Float3* arDirection)
{
    DirectedShape2c* shape = static_cast<DirectedShape2c*>(arSweptShape);
    CombatMathUtilities_CalculateSupport_Cone(result, shape->part, arDirection);
    if (shape->direction.x * arDirection->x + shape->direction.y * arDirection->y + shape->direction.z * arDirection->z > 0.0f) {
        result->x += shape->direction.x;
        result->y += shape->direction.y;
        result->z += shape->direction.z;
    }
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Cone

// @f4 0x14093c8f0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_2 {
struct Object;

void CombatMathUtilities_CalculateSupport_Cone(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_Cone(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_Cone_2(Object* arShape1, Object* arShape2, const Vector3& arDirection)
{
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_Cone(&support1, arShape1, &arDirection);
    Vector3 negated = { -arDirection.x, -arDirection.y, -arDirection.z };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2, &negated);
    Vector3 result = { support1.x - support2.x, support1.y - support2.y, support1.z - support2.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_2

// @f4 0x14093c9a0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_AABB {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Cone(const void* shape, const Vec3& dir);
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.box.Support(negDir);
    if (arShape2.sweep1.Dot(negDir) > 0.0f) supB += arShape2.sweep1;
    if (arShape2.sweep2.Dot(negDir) > 0.0f) supB += arShape2.sweep2;
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_AABB

// @f4 0x14093cb50  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Box {

struct Placement {
    uint32_t field_00[8];
    NiPoint3 anchor;
    uint32_t field_2c[21];
    NiPoint3 axisA;
    uint32_t field_8c;
    NiPoint3 axisB;
};

NiPoint3 CombatMathUtilities_CalculateSupport_Cone(void* owner, const NiPoint3* direction);
void CombatMathUtilities_CalculateSupport_Box(NiPoint3* result, const NiPoint3* first, const NiPoint3* second);

// Offsets a point against a direction relative to a placement.
NiPoint3 CombatMathUtilities_CalculateSupport_Cone_SweptShape_Box(void* arShape1, const Placement* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1, arDirection);
    float reversedX = -arDirection->x;
    float reversedY = -arDirection->y;
    float reversedZ = -arDirection->z;
    NiPoint3 reversed;
    reversed.x = reversedX;
    reversed.y = reversedY;
    reversed.z = reversedZ;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Box(&support2, &arShape2->anchor, &reversed);
    if (arShape2->axisA.x * reversedX + arShape2->axisA.y * reversedY + arShape2->axisA.z * reversedZ > 0) {
        support2.x += arShape2->axisA.x;
        support2.y += arShape2->axisA.y;
        support2.z += arShape2->axisA.z;
    }
    if (arShape2->axisB.x * reversedX + arShape2->axisB.y * reversedY + arShape2->axisB.z * reversedZ > 0) {
        support2.x += arShape2->axisB.x;
        support2.y += arShape2->axisB.y;
        support2.z += arShape2->axisB.z;
    }
    NiPoint3 result;
    result.x = support1.x - support2.x;
    result.y = support1.y - support2.y;
    result.z = support1.z - support2.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Box

// @f4 0x14093ccf0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Capsule {

// src: reasoned
struct ConvexShapeA;
// src: reasoned
struct NormalizedBaseShape {
    uint32_t shapeWords[9];
};

// src: reasoned
struct DualSweptNormalizedShape {
    uint64_t headerWord00;
    NormalizedBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Cone(NiPoint3* outSupport, const ConvexShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Capsule(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeConvexVsNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeConvexVsNormalizedDualSweptMinkowskiSupport(
    const ConvexShapeA* arShape1,
    const DualSweptNormalizedShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_Cone(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Capsule(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Capsule

// @f4 0x14093ce70  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape {

// src: reasoned
struct ConvexBaseShape {
    uint64_t shapeWords[5];
};

// src: reasoned
struct DualSweptConvexShape {
    uint64_t headerWord00;
    ConvexBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Cone(NiPoint3* outSupport, const ConvexBaseShape* shape, const NiPoint3& direction);

// ComputeConvexVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeConvexVsConvexDualSweptMinkowskiSupport(
    const ConvexBaseShape* arShape1,
    const DualSweptConvexShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_Cone(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Cone(&support2, &arShape2->baseShape, -arDirection);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape

// @f4 0x14093cff0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_HalfSpace {

struct ConvexShapeA;
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

struct ExtrudedShapeB {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

extern "C" void CombatMathUtilities_CalculateSupport_Cone(NiPoint3* outSupport, const ConvexShapeA* shapeA, const NiPoint3& direction);
extern "C" void CombatMathUtilities_CalculateSupport_HalfSpace(NiPoint3* outSupport, const SweptBaseShape* shapeB, NiPoint3 direction);

// ComputeMinkowskiSupport  // src: reasoned
NiPoint3 ComputeMinkowskiSupport(
    const ConvexShapeA* arShape1,
    const ExtrudedShapeB* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_Cone(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_HalfSpace

// @f4 0x14093d170  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Point {

struct Frame {
    float field_00;
    float field_04;
    float TagCount;
    NiPoint3 origin;
    NiPoint3 axis0;
    NiPoint3 axis1;
};

NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const void* source, const NiPoint3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
NiPoint3 CombatMathUtilities_CalculateSupport_Cone_SweptShape_Point(const void* arShape1, const Frame* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1, arDirection);
    float dx = -arDirection->x;
    float dy = -arDirection->y;
    float dz = -arDirection->z;
    float px = arShape2->origin.x;
    float py = arShape2->origin.y;
    float pz = arShape2->origin.z;
    if (arShape2->axis0.x * dx + arShape2->axis0.y * dy + arShape2->axis0.z * dz > 0.0f) {
        px += arShape2->axis0.x;
        py += arShape2->axis0.y;
        pz += arShape2->axis0.z;
    }
    if (arShape2->axis1.x * dx + arShape2->axis1.y * dy + arShape2->axis1.z * dz > 0.0f) {
        px += arShape2->axis1.x;
        py += arShape2->axis1.y;
        pz += arShape2->axis1.z;
    }
    NiPoint3 result;
    result.x = support1.x - px;
    result.y = support1.y - py;
    result.z = support1.z - pz;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Point

// @f4 0x14093d460  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_AABB_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Cone(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_AABB_2

// @f4 0x14093d5b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Box_2 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint64_t u00;
    uint64_t u08;
    uint64_t m00;
    uint64_t m08;
    uint64_t m10;
    uint64_t m18;
    uint64_t m20;
    uint64_t m28;
    uint64_t m30;
    uint64_t m38;
    uint64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_Box(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_Cone_SweptShape_Box_2(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_Cone(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_Box(&support2, &arShape2->m00, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Box_2

// @f4 0x14093d6e0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Capsule_2 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint32_t m20;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_Capsule(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_Cone_SweptShape_Capsule_2(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_Cone(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_Capsule(&support2, &arShape2->m00, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Capsule_2

// @f4 0x14093d810  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_2 {
struct Planes {
    char field_00[4];
    char block[0x28];
    Vector3 normal;
};

inline float Dot(const Vector3& left, float x, float y, float z) {
    return left.x * x + left.y * y + left.z * z;
}

inline Vector3& operator+=(Vector3& left, const Vector3& right) {
    left.x += right.x;
    left.y += right.y;
    left.z += right.z;
    return left;
}

void CombatMathUtilities_CalculateSupport_Cone(Vector3* result, const void* context, const Vector3* direction);
void CombatMathUtilities_CalculateSupport_Cone(Vector3* result, const void* block, const Vector3* direction);

// Subtracts a projected vector from a callee-built vector, adding a normal when it faces the direction.
Vector3 CombatMathUtilities_CalculateSupport_Cone_SweptShape_2(const void* arShape1, const Planes* arShape2, const Vector3* arDirection) {
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_Cone(&support1, arShape1, arDirection);
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vector3 negated = { nx, ny, nz };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_Cone(&support2, arShape2->block, &negated);
    if (Dot(arShape2->normal, nx, ny, nz) > 0.0f) {
        support2 += arShape2->normal;
    }
    Vector3 result = { support1.x - support2.x, support1.y - support2.y, support1.z - support2.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_2

// @f4 0x14093d940  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_HalfSpace_2 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint32_t u00;
    uint32_t m00;
    uint32_t m04;
    uint32_t m08;
    uint32_t m0c;
    uint32_t m10;
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_Cone(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_Cone_SweptShape_HalfSpace_2(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_Cone(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, &arShape2->m00, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_HalfSpace_2

// @f4 0x14093da70  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Point_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_Cone(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    Point base;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = base.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs point(s1))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_SweptShape_Point_2

// @f4 0x14093db50  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_AABB {

struct AABB {
    uint32_t header;
    NiPoint3 min;
    NiPoint3 max;

    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(
            dir.x > 0.0f ? max.x : min.x,
            dir.y > 0.0f ? max.y : min.y,
            dir.z > 0.0f ? max.z : min.z);
    }
};

extern NiPoint3 CombatMathUtilities_CalculateSupport_Cone(const void* shapeA, const NiPoint3& dir);

NiPoint3 CombatMathUtilities_CalculateSupport_Cone_AABB(const void* arShape1, const AABB* arShape2, const NiPoint3& arDirection) {
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_Cone(arShape1, arDirection);
    NiPoint3 pointB = arShape2->Support(-arDirection);
    return support1 - pointB;
}

}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_AABB

// @f4 0x14093dc10  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_Box {
struct Object;

void CombatMathUtilities_CalculateSupport_Cone(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_Box(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_Cone_Box(Object* arShape1, Object* arShape2, const Vector3& arDirection)
{
    Vector3 support1;
    CombatMathUtilities_CalculateSupport_Cone(&support1, arShape1, &arDirection);
    Vector3 negated = { -arDirection.x, -arDirection.y, -arDirection.z };
    Vector3 support2;
    CombatMathUtilities_CalculateSupport_Box(&support2, arShape2, &negated);
    Vector3 result = { support1.x - support2.x, support1.y - support2.y, support1.z - support2.z };
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_Box

// @f4 0x14093dcc0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_Cone_Capsule {
struct Vec3
{
    float x, y, z;
};

Vec3* CombatMathUtilities_CalculateSupport_Cone(Vec3* result, void* a, const Vec3* v);
Vec3* CombatMathUtilities_CalculateSupport_Capsule(Vec3* result, void* b, const Vec3* v);

Vec3* CombatMathUtilities_CalculateSupport_Cone_Capsule(Vec3* result, void* arShape1, void* arShape2, const Vec3* arDirection)
{
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_Cone(&support1, arShape1, arDirection);
    Vec3 negated = { -arDirection->x, -arDirection->y, -arDirection->z };
    Vec3 support2;
    CombatMathUtilities_CalculateSupport_Capsule(&support2, arShape2, &negated);
    result->x = support1.x - support2.x;
    result->y = support1.y - support2.y;
    result->z = support1.z - support2.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_Cone_Capsule

// @f4 0x14093dd70  game/ai/combat/CombatMathUtilities.cpp:1625
struct Object;

void CombatMathUtilities_CalculateSupport_Cone(Vector3* result, Object* object, const Vector3* vector);
void CombatMathUtilities_CalculateSupport_HalfSpace(Vector3* result, Object* object, const Vector3* vector);

// Difference of two transformed copies of one vector, the second taken for the opposite vector.
Vector3 CombatMathUtilities_CalculateSupport_Cone_HalfSpace(Object* first, Object* second, const Vector3& vector)
{
    Vector3 base;
    CombatMathUtilities_CalculateSupport_Cone(&base, first, &vector);
    Vector3 negated = { -vector.x, -vector.y, -vector.z };
    Vector3 offset;
    CombatMathUtilities_CalculateSupport_HalfSpace(&offset, second, &negated);
    Vector3 result = { base.x - offset.x, base.y - offset.y, base.z - offset.z };
    return result;
}

// @f4 0x14093df20  game/ai/combat/CombatMathUtilities.cpp:1611
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace {
struct Vec3 { float x; float y; float z; };
struct Arg2 {
    float f00; float f04; float f08; float f0c;
    float f10; float f14; float f18; float f1c;
    float f20; float f24; float f28; float f2c;
};
void CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, float* a, Vec3* dir);

Vec3* CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace(Vec3* out, Arg2* arSweptShape, Vec3* arDirection)
{
    CombatMathUtilities_CalculateSupport_HalfSpace(out, &arSweptShape->f04, arDirection);
    float dot = arSweptShape->f24 * arDirection->x + arSweptShape->f28 * arDirection->y + arSweptShape->f2c * arDirection->z;
    if (dot > 0.0f) {
        float& yr = out->y;
        float yv = yr;
        out->x += arSweptShape->f24;
        yr = arSweptShape->f28 + yv;
        __m128 vz = _mm_load_ss(&arSweptShape->f2c);
        vz = _mm_add_ss(vz, _mm_load_ss(&out->z));
        _mm_store_ss(&out->z, vz);
    }
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_HalfSpace

// @f4 0x14093dfb0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_2 {


// The point of a shape that lies furthest along a direction.
NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const Shape& shape, const NiPoint3& direction);

// The furthest point of the first shape along the direction minus the furthest point of the second shape against
// it.
NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace_2(const Shape& arShape1, const Shape& arShape2, const NiPoint3& arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1, arDirection);
    NiPoint3 support2 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape2, -arDirection);
    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_2

// @f4 0x14093e060  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_AABB {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeB {
    uint32_t headerData[3];
    AABB box;
    Vec3 sweep1;
    Vec3 sweep2;
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s2))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.box.Support(negDir);
    if (arShape2.sweep1.Dot(negDir) > 0.0f) supB += arShape2.sweep1;
    if (arShape2.sweep2.Dot(negDir) > 0.0f) supB += arShape2.sweep2;
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_AABB

// @f4 0x14093e210  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Box {

struct Placement {
    uint32_t field_00[8];
    NiPoint3 anchor;
    uint32_t field_2c[21];
    NiPoint3 axisA;
    uint32_t field_8c;
    NiPoint3 axisB;
};

NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(void* owner, const NiPoint3* direction);
void CombatMathUtilities_CalculateSupport_Box(NiPoint3* result, const NiPoint3* first, const NiPoint3* second);

// Offsets a point against a direction relative to a placement.
NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Box(void* arShape1, const Placement* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1, arDirection);
    float reversedX = -arDirection->x;
    float reversedY = -arDirection->y;
    float reversedZ = -arDirection->z;
    NiPoint3 reversed;
    reversed.x = reversedX;
    reversed.y = reversedY;
    reversed.z = reversedZ;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Box(&support2, &arShape2->anchor, &reversed);
    if (arShape2->axisA.x * reversedX + arShape2->axisA.y * reversedY + arShape2->axisA.z * reversedZ > 0) {
        support2.x += arShape2->axisA.x;
        support2.y += arShape2->axisA.y;
        support2.z += arShape2->axisA.z;
    }
    if (arShape2->axisB.x * reversedX + arShape2->axisB.y * reversedY + arShape2->axisB.z * reversedZ > 0) {
        support2.x += arShape2->axisB.x;
        support2.y += arShape2->axisB.y;
        support2.z += arShape2->axisB.z;
    }
    NiPoint3 result;
    result.x = support1.x - support2.x;
    result.y = support1.y - support2.y;
    result.z = support1.z - support2.z;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Box

// @f4 0x14093e3b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Capsule {

// src: reasoned
struct SweptBaseShapeA;
// src: reasoned
struct NormalizedBaseShape {
    uint32_t shapeWords[9];
};

// src: reasoned
struct DualSweptNormalizedShape {
    uint64_t headerWord00;
    NormalizedBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_HalfSpace(NiPoint3* outSupport, const SweptBaseShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Capsule(NiPoint3* outSupport, const NormalizedBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptBaseVsNormalizedDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptBaseVsNormalizedDualSweptMinkowskiSupport(
    const SweptBaseShapeA* arShape1,
    const DualSweptNormalizedShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Capsule(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Capsule

// @f4 0x14093e530  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Cone {

// src: reasoned
struct SweptBaseShapeA;
// src: reasoned
struct ConvexBaseShape {
    uint64_t shapeWords[5];
};

// src: reasoned
struct DualSweptConvexShape {
    uint64_t headerWord00;
    ConvexBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_HalfSpace(NiPoint3* outSupport, const SweptBaseShapeA* shapeA, const NiPoint3& direction);
// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_Cone(NiPoint3* outSupport, const ConvexBaseShape* shapeB, NiPoint3 direction);

// ComputeSweptBaseVsConvexDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptBaseVsConvexDualSweptMinkowskiSupport(
    const SweptBaseShapeA* arShape1,
    const DualSweptConvexShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_Cone(&support2, &arShape2->baseShape, negDir);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Cone

// @f4 0x14093e6b0  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape {

// src: reasoned
struct SweptBaseShape {
    uint64_t shapeWords[4];
};

// src: reasoned
struct DualSweptShape {
    uint64_t headerWord00;
    SweptBaseShape baseShape;
    NiPoint3 sweepAxis1;
    NiPoint3 sweepAxis2;
};

// src: reasoned
extern "C" void CombatMathUtilities_CalculateSupport_HalfSpace(NiPoint3* outSupport, const SweptBaseShape* shape, const NiPoint3& direction);

// ComputeSweptBaseVsDualSweptMinkowskiSupport  // src: reasoned
NiPoint3 ComputeSweptBaseVsDualSweptMinkowskiSupport(
    const SweptBaseShape* arShape1,
    const DualSweptShape* arShape2,
    const NiPoint3& arDirection) {
    NiPoint3 support1;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support1, arShape1, arDirection);

    NiPoint3 negDir = -arDirection;
    NiPoint3 support2;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support2, &arShape2->baseShape, -arDirection);

    if (arShape2->sweepAxis1.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis1;
    }
    if (arShape2->sweepAxis2.Dot(negDir) > 0.0f) {
        support2 += arShape2->sweepAxis2;
    }

    return support1 - support2;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape

// @f4 0x14093e830  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Point {

struct Frame {
    float field_00;
    float field_04;
    float TagCount;
    NiPoint3 origin;
    NiPoint3 axis0;
    NiPoint3 axis1;
};

NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* source, const NiPoint3* direction);

// Offsets a point by each frame axis that faces against the direction, and subtracts it from a derived point.
NiPoint3 CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Point(const void* arShape1, const Frame* arShape2, const NiPoint3* arDirection)
{
    NiPoint3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1, arDirection);
    float dx = -arDirection->x;
    float dy = -arDirection->y;
    float dz = -arDirection->z;
    float px = arShape2->origin.x;
    float py = arShape2->origin.y;
    float pz = arShape2->origin.z;
    if (arShape2->axis0.x * dx + arShape2->axis0.y * dy + arShape2->axis0.z * dz > 0.0f) {
        px += arShape2->axis0.x;
        py += arShape2->axis0.y;
        pz += arShape2->axis0.z;
    }
    if (arShape2->axis1.x * dx + arShape2->axis1.y * dy + arShape2->axis1.z * dz > 0.0f) {
        px += arShape2->axis1.x;
        py += arShape2->axis1.y;
        pz += arShape2->axis1.z;
    }
    NiPoint3 result;
    result.x = support1.x - px;
    result.y = support1.y - py;
    result.z = support1.z - pz;
    return result;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Point

// @f4 0x14093eb20  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_AABB_2 {
struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    float Dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }
    float DotYXZ(const Vec3& o) const {
        float s = y * o.y;
        s += x * o.x;
        return s + z * o.z;
    }
};

struct AABB {
    Vec3 minPt;
    Vec3 maxPt;
    Vec3 Support(const Vec3& d) const {
        return Vec3(
            (d.x > 0.0f) ? maxPt.x : minPt.x,
            (d.y > 0.0f) ? maxPt.y : minPt.y,
            (d.z > 0.0f) ? maxPt.z : minPt.z
        );
    }
};

struct Point {
    Vec3 pt;
    Vec3 Support(const Vec3&) const { return pt; }
};

extern Vec3 CombatMathUtilities_CalculateSupport_HalfSpace(const void* shape, const Vec3& dir);
struct ShapeB {
    uint64_t headerData[1];
    AABB box;
    Vec3 sweep1;
    Vec3 Support(const Vec3& d) const {
        Vec3 p = box.Support(d);
        if (sweep1.Dot(d) > 0.0f) p += sweep1;
        return p;
    }
};

// src: reasoned name (compute Minkowski support difference for ext(s0) vs aabb(s1))
Vec3 ComputeSupportDiff(const void* arShape1, const ShapeB& arShape2, const Vec3& arDirection) {
    Vec3 support1 = CombatMathUtilities_CalculateSupport_HalfSpace(arShape1, arDirection);
    Vec3 negDir = -arDirection;
    Vec3 supB = arShape2.Support(negDir);
    return support1 - supB;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_AABB_2

// @f4 0x14093ec70  game/ai/combat/CombatMathUtilities.cpp:1625
namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Box_2 {
struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct Tri {
    uint64_t u00;
    uint64_t u08;
    uint64_t m00;
    uint64_t m08;
    uint64_t m10;
    uint64_t m18;
    uint64_t m20;
    uint64_t m28;
    uint64_t m30;
    uint64_t m38;
    uint64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
    Vec3 normal;
};

extern "C" Vec3* CombatMathUtilities_CalculateSupport_HalfSpace(Vec3* out, void* a2, const Vec3* dir);
extern "C" Vec3* CombatMathUtilities_CalculateSupport_Box(Vec3* out, const void* m, const Vec3* dir);

// Computes offset vector from transformed support point and negated direction against triangle normal.
// src: reasoned name
Vec3* CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Box_2(Vec3* out, void* arShape1, const Tri* arShape2, const Vec3* arDirection) {
    Vec3 support1;
    CombatMathUtilities_CalculateSupport_HalfSpace(&support1, arShape1, arDirection);
    Vec3 support2;
    float nx = -arDirection->x;
    float ny = -arDirection->y;
    float nz = -arDirection->z;
    Vec3 negDir(nx, ny, nz);
    CombatMathUtilities_CalculateSupport_Box(&support2, &arShape2->m00, &negDir);
    if (arShape2->normal.x * nx + arShape2->normal.y * ny + arShape2->normal.z * nz > 0.0f) {
        support2.x += arShape2->normal.x;
        support2.y += arShape2->normal.y;
        support2.z += arShape2->normal.z;
    }
    out->x = support1.x - support2.x;
    out->y = support1.y - support2.y;
    out->z = support1.z - support2.z;
    return out;
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_HalfSpace_SweptShape_Box_2
