// Functions of shared/regions/TESRegionPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140296780  shared/regions/TESRegionPoint.cpp:21
struct Record
{
    unsigned int first;
    unsigned int second;
};

// src: reasoned - clears both record fields and returns the record.
Record* ClearRecordFields(Record* record)
{
    record->first = 0;
    record->second = 0;
    return record;
}

// @f4 0x140296790  shared/regions/TESRegionPoint.cpp:30
namespace ns_TESRegionPoint_ctor_2 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(uint32_t* dest, const uint32_t* aRP) {
    dest[0] = aRP[0];
    dest[1] = aRP[1];
    return dest;
}
}   // namespace ns_TESRegionPoint_ctor_2

// @f4 0x1402967b0  shared/regions/TESRegionPoint.cpp:39
namespace ns_TESRegionPoint_ctor_NiPoint2 {
struct Object
{
    Object& TESRegionPoint_ctor_NiPoint2(const Object& other);

    void* value; // 0x00
};

// Assignment.
Object& Object::TESRegionPoint_ctor_NiPoint2(const Object& aNP2)
{
    value = aNP2.value;
    return *this;
}
}   // namespace ns_TESRegionPoint_ctor_NiPoint2

// @f4 0x1402967c0  shared/regions/TESRegionPoint.cpp:47
namespace ns_TESRegionPoint_ctor_NiPoint3 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(uint32_t* dest, const uint32_t* aNP3) {
    dest[0] = aNP3[0];
    dest[1] = aNP3[1];
    return dest;
}
}   // namespace ns_TESRegionPoint_ctor_NiPoint3

// @f4 0x1402967e0  shared/regions/TESRegionPoint.cpp:57
struct FloatPair {
    float x;
    float y;
};

FloatPair* TESRegionPoint_ctor_float(FloatPair* point, float x, float y)
{
    point->x = x;
    point->y = y;
    return point;
}

// @f4 0x140296800  shared/regions/TESRegionPoint.cpp:68
struct S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

S* TESRegionPoint_GetAsNiPoint3(const S* src, S* dst)
{
    uint32_t a = src->a;
    dst->c = 0;
    dst->a = a;
    dst->b = src->b;
    return dst;
}

// @f4 0x140296820  shared/regions/TESRegionPoint.cpp:84
namespace ns_TESRegionPoint_operator_assign {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(uint32_t* dest, const uint32_t* aRP) {
    dest[0] = aRP[0];
    dest[1] = aRP[1];
    return dest;
}
}   // namespace ns_TESRegionPoint_operator_assign

// @f4 0x140296840  shared/regions/TESRegionPoint.cpp:95
namespace ns_TESRegionPoint_operator_assign_NiPoint2 {
struct Object
{
    Object& TESRegionPoint_operator_assign(const Object& other);

    void* value; // 0x00
};

// Assignment.
Object& Object::TESRegionPoint_operator_assign(const Object& aNP2)
{
    value = aNP2.value;
    return *this;
}
}   // namespace ns_TESRegionPoint_operator_assign_NiPoint2

// @f4 0x140296850  shared/regions/TESRegionPoint.cpp:105
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword0To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    return dest;
}

// @f4 0x140296870  shared/regions/TESRegionPoint.cpp:116
namespace ns_TESRegionPoint_operator_eq {
extern float real_3a83126f;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_operator_eq(V2* a, V2* aRP)
{
    float bx = aRP->x;
    float ax = a->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= real_3a83126f);
    else
        xok = !((bx - ax) >= real_3a83126f);
    if (xok) {
        float by = aRP->y;
        float ay = a->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= real_3a83126f);
        else
            yok = !((by - ay) >= real_3a83126f);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace ns_TESRegionPoint_operator_eq

// @f4 0x1402968d0  shared/regions/TESRegionPoint.cpp:127
namespace ns_TESRegionPoint_operator_eq_NiPoint2 {
extern float real_3a83126f;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_operator_eq_NiPoint2(V2* a, V2* aNP2)
{
    float ax = a->x;
    float bx = aNP2->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= real_3a83126f);
    else
        xok = !((bx - ax) >= real_3a83126f);
    if (xok) {
        float ay = a->y;
        float by = aNP2->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= real_3a83126f);
        else
            yok = !((by - ay) >= real_3a83126f);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace ns_TESRegionPoint_operator_eq_NiPoint2

// @f4 0x140296930  shared/regions/TESRegionPoint.cpp:138
namespace ns_TESRegionPoint_operator_eq_NiPoint3 {
extern float real_3a83126f;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_operator_eq_NiPoint3(V2* a, V2* aNP3)
{
    float ax = a->x;
    float bx = aNP3->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= real_3a83126f);
    else
        xok = !((bx - ax) >= real_3a83126f);
    if (xok) {
        float ay = a->y;
        float by = aNP3->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= real_3a83126f);
        else
            yok = !((by - ay) >= real_3a83126f);
        if (yok)
            return true;
    }
    return false;
}
}   // namespace ns_TESRegionPoint_operator_eq_NiPoint3

// @f4 0x140296990  shared/regions/TESRegionPoint.cpp:149
// Two-component float vector (NiPoint2 layout).
struct Point2
{
    float x;
    float y;
};

// Tolerance for treating two coordinates as the same.
const float CoordinateTolerance = 0.001f;

// True when a and b differ by less than the tolerance.
inline bool NearlyEqual(float a, float b)
{
    bool close;
    if (a > b)
        close = !(a - b >= CoordinateTolerance);
    else
        close = !(b - a >= CoordinateTolerance);
    return close;
}

// Inequality with tolerance: true unless both coordinates match.
bool TESRegionPoint_operator_ne(const Point2* point, const Point2* other)
{
    return !(NearlyEqual(point->x, other->x) && NearlyEqual(point->y, other->y));
}

// @f4 0x1402969f0  shared/regions/TESRegionPoint.cpp:160
namespace ns_TESRegionPoint_operator_ne_NiPoint2 {
extern float real_3a83126f;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_operator_ne_NiPoint2(V2* a, V2* aNP2)
{
    float ax = a->x;
    float bx = aNP2->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= real_3a83126f);
    else
        xok = !((bx - ax) >= real_3a83126f);
    if (xok) {
        float ay = a->y;
        float by = aNP2->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= real_3a83126f);
        else
            yok = !((by - ay) >= real_3a83126f);
        if (yok)
            return false;
    }
    return true;
}
}   // namespace ns_TESRegionPoint_operator_ne_NiPoint2

// @f4 0x140296a50  shared/regions/TESRegionPoint.cpp:171
namespace ns_TESRegionPoint_operator_ne_NiPoint3 {
extern float real_3a83126f;

struct V2 {
    float x;
    float y;
};

bool TESRegionPoint_operator_ne_NiPoint3(V2* a, V2* aNP3)
{
    float ax = a->x;
    float bx = aNP3->x;
    bool xok;
    if (ax > bx)
        xok = !((ax - bx) >= real_3a83126f);
    else
        xok = !((bx - ax) >= real_3a83126f);
    if (xok) {
        float ay = a->y;
        float by = aNP3->y;
        bool yok;
        if (ay > by)
            yok = !((ay - by) >= real_3a83126f);
        else
            yok = !((by - ay) >= real_3a83126f);
        if (yok)
            return false;
    }
    return true;
}
}   // namespace ns_TESRegionPoint_operator_ne_NiPoint3

// @f4 0x140296ab0  shared/regions/TESRegionPoint.cpp:183
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct IdPair {
    uint32_t first;
    uint32_t second;
    IdPair() : first(0), second(0) {}
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
};

IdPair* TESRegionPoint_Copy(const IdPair* source, IdPair* dest)
{
    IdPair* target = dest ? dest : new IdPair();
    target->first = source->first;
    target->second = source->second;
    return target;
}

// @f4 0x140296b70  shared/regions/TESRegionPoint.cpp:212
extern float real_bf800000;

struct TESRegionPoint {
    float Point_x;
    float Point_y;
    float GetDistanceSquared(const TESRegionPoint* b) const;
};

float TESRegionPoint::GetDistanceSquared(const TESRegionPoint* b) const
{
    if (!b)
        return real_bf800000;
    float dx = Point_x - b->Point_x;
    float dy = Point_y - b->Point_y;
    return dy * dy + dx * dx;
}

// @f4 0x140296c10  shared/regions/TESRegionPoint.cpp:260
namespace ns_TESRegionPoint_XIntercept {
struct TESRegionPoint {
    float Point_x;
    float Point_y;
};

float TESRegionPoint_XIntercept(const TESRegionPoint* apVertex1, const TESRegionPoint* apVertex2, float afTestY)
{
    if (!apVertex1 || !apVertex2)
        return 0.0f;
    float bx = apVertex2->Point_x;
    float by = apVertex2->Point_y;
    float ax = apVertex1->Point_x;
    float ay = apVertex1->Point_y;
    float dx = ax - bx;
    float dy = ay - by;
    float dt = by - afTestY;
    return bx - dx / dy * dt;
}
}   // namespace ns_TESRegionPoint_XIntercept
