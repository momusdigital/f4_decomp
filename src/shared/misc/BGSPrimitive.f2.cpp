// Functions of shared/misc/BGSPrimitive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "shared/NiColorA.h"
#include "NiPointer.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundShape.h"

// @f4 0x1401bbf60  shared/misc/BGSPrimitive.cpp:180
namespace ns_BGSPrimitive_CreateSphere {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton() throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};




class BGSPrimitiveSphere;

// src: PC_PDB_2019 (BGSPrimitive)
class BGSPrimitive
{
public:
    enum PRIMITIVE_TYPE
    {
        NONE = 0,
        BOX = 1,
        SPHERE = 2
    };

    static void* operator new(size_t auiSize) throw() { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) throw();

    BGSPrimitive() {}
    virtual ~BGSPrimitive() throw();
    virtual void SetColor(const NiColorA& aColor) throw();

    static BGSPrimitiveSphere* CreateSphere(float afRadius, const NiColorA& aColor) throw();

    PRIMITIVE_TYPE eType;           // 08
    NiPoint3 Radii;                 // 0c
    NiPointer<BSFadeNode> spNode;   // 18
};

// src: PC_PDB_2019 (BGSPrimitiveSphere)
class BGSPrimitiveSphere : public BGSPrimitive
{
public:
    BGSPrimitiveSphere() { eType = SPHERE; }

    void SetRadius(float afRadius)
    {
        eType = SPHERE;
        Radii.x = Radii.y = Radii.z = afRadius;
    }
};

// src: PC_PDB_2019 0x1401bbf60
BGSPrimitiveSphere* BGSPrimitive::CreateSphere(float afRadius, const NiColorA& aColor) throw()
{
    MemoryContextScope scope(0x1d);
    BGSPrimitiveSphere* pSphere = new BGSPrimitiveSphere();
    pSphere->SetRadius(fabsf(afRadius));
    pSphere->SetColor(aColor);
    return pSphere;
}
}   // namespace ns_BGSPrimitive_CreateSphere

// @f4 0x1401bc2b0  shared/misc/BGSPrimitive.cpp:71
// addr: 0x1401bc2b0
// src: reasoned name

struct Vec {
    float x, y, z;
};

struct Source {
    uint64_t pad;
    uint32_t field8;
    Vec vec;
};

bool BGSPrimitive_Compare(Source* a, Source* b)
{
    Vec v = a->vec;
    if (b->vec.x != v.x || b->vec.y != v.y || b->vec.z != v.z) return true;
    uint32_t d0 = a->field8, d1 = b->field8;
    if (d0 != d1) return true;
    return false;
}

// @f4 0x1401bc370  shared/misc/BGSPrimitive.cpp:295
// Stand-in for the source record; the function reads two floats, at +0 and +8.
struct SourcePair
{
    float first;
    float unused04;
    float second;
};

// Stand-in for the destination record; the three written fields are at +0xc, +0x10 and +0x14.
struct DestinationPair
{
    unsigned char unused00[0xc];
    float firstAbs;
    unsigned int cleared;
    float secondAbs;
};

// Copies the absolute values of two source floats into the destination and clears the
// dword slot between them.  // src: layout from the two loads and three stores
void BGSPrimitivePlane_SetRadii(DestinationPair* destination, const SourcePair* source)
{
    float a = source->first;
    float b = source->second;
    float aa = fabsf(a);
    float bb = fabsf(b);
    destination->cleared = 0;
    destination->firstAbs = aa;
    destination->secondAbs = bb;
}

// @f4 0x1401bc3a0  shared/misc/BGSPrimitive.cpp:304

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3&) const = 0;

    char pad08[4];
    NiPoint3 radii;   // 0x0c
};

class BGSPrimitivePlane : public BGSPrimitive
{
public:
    virtual ~BGSPrimitivePlane();
    virtual void SetColor(const NiColorA&);
    virtual void SetRadii(const NiPoint3&);
    virtual bool IsInside(const NiPoint3& aPoint) const;
};

// src: PC_PDB_2019 0x1401bc3a0
bool BGSPrimitivePlane::IsInside(const NiPoint3& aPoint) const
{
    if (aPoint.x < -radii.x || aPoint.y < -radii.y || aPoint.z < -radii.z)
        return false;
    if (aPoint.x > radii.x || aPoint.y > radii.y || aPoint.z > radii.z)
        return false;
    return true;
}

// @f4 0x1401bc660  shared/misc/BGSPrimitive.cpp:391
namespace ns_BGSPrimitiveBox_SetRadii {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
};

class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3& point) const = 0;
    virtual BSMultiBoundShape* MakeMultiBoundShape(const NiPoint3& angle) const;
protected:
    enum PRIMITIVE_TYPE { kNone, kBox, kSphere, kPlane, kLine, kEllipsoid };
    PRIMITIVE_TYPE type;
    NiPoint3 radii;
    NiPointer<BSFadeNode> node;
};
class BGSPrimitiveBox : public BGSPrimitive {
public:
    virtual void SetRadii(const NiPoint3& aRadii);
};
static_assert(sizeof(BGSPrimitiveBox) == 0x20, "BGSPrimitiveBox layout");

// src: PC_PDB_2019 0x1401bc660
void BGSPrimitiveBox::SetRadii(const NiPoint3& aRadii)
{
    radii = NiPoint3(fabsf(aRadii.x), fabsf(aRadii.y), fabsf(aRadii.z));
}
}   // namespace ns_BGSPrimitiveBox_SetRadii

// @f4 0x1401bc6a0  shared/misc/BGSPrimitive.cpp:400
namespace ns_BGSPrimitiveBox_IsInside {

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3&) const = 0;

    char pad08[4];
    NiPoint3 radii;   // 0x0c
};

class BGSPrimitiveBox : public BGSPrimitive
{
public:
    virtual ~BGSPrimitiveBox();
    virtual void SetColor(const NiColorA&);
    virtual void SetRadii(const NiPoint3&);
    virtual bool IsInside(const NiPoint3& aPoint) const;
};

// src: PC_PDB_2019 0x1401bc6a0
bool BGSPrimitiveBox::IsInside(const NiPoint3& aPoint) const
{
    if (aPoint.x < -radii.x || aPoint.y < -radii.y || aPoint.z < -radii.z)
        return false;
    if (aPoint.x > radii.x || aPoint.y > radii.y || aPoint.z > radii.z)
        return false;
    return true;
}
}   // namespace ns_BGSPrimitiveBox_IsInside

// @f4 0x1401bcad0  shared/misc/BGSPrimitive.cpp:217
namespace ns_BGSPrimitiveLine_SetRadii {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
};

class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3& point) const = 0;
    virtual BSMultiBoundShape* MakeMultiBoundShape(const NiPoint3& angle) const;
protected:
    enum PRIMITIVE_TYPE { kNone, kBox, kSphere, kPlane, kLine, kEllipsoid };
    PRIMITIVE_TYPE type;
    NiPoint3 radii;
    NiPointer<BSFadeNode> node;
};
class BGSPrimitiveBox : public BGSPrimitive {
public:
    virtual void SetRadii(const NiPoint3& value)
    {
        radii.y = fabsf(value.y);
        radii.z = fabsf(value.z);
        radii.x = fabsf(value.x);
    }
};
class BGSPrimitiveLine : public BGSPrimitiveBox {
public:
    virtual void SetRadii(const NiPoint3& aRadii);
};
extern const float fLinePrimitiveWidth_uValue_str;

static_assert(sizeof(BGSPrimitiveLine) == 0x20, "BGSPrimitiveLine layout");

// src: PC_PDB_2019 0x1401bcad0
void BGSPrimitiveLine::SetRadii(const NiPoint3& aRadii)
{
    NiPoint3 line(fLinePrimitiveWidth_uValue_str, fLinePrimitiveWidth_uValue_str, fLinePrimitiveWidth_uValue_str);
    line.x = fabsf(aRadii.x);
    BGSPrimitiveBox::SetRadii(line);
}
}   // namespace ns_BGSPrimitiveLine_SetRadii

// @f4 0x1401bcb70  shared/misc/BGSPrimitive.cpp:668
// src: reasoned — stores an absolute radius into all three primitive extents.
void SetUniformPrimitiveRadius(void *primitive, float radius) {
  float *extents =
      reinterpret_cast<float *>(static_cast<uint8_t *>(primitive) + 0xC);
  extents[0] = extents[1] = extents[2] = fabsf(radius);
}

// @f4 0x1401bcce0  shared/misc/BGSPrimitive.cpp:687
namespace ns_BGSPrimitiveEllipsoid_SetRadii {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
};

class BGSPrimitive {
public:
    virtual ~BGSPrimitive();
    virtual void SetColor(const NiColorA&) = 0;
    virtual void SetRadii(const NiPoint3&) = 0;
    virtual bool IsInside(const NiPoint3& point) const = 0;
    virtual BSMultiBoundShape* MakeMultiBoundShape(const NiPoint3& angle) const;
protected:
    enum PRIMITIVE_TYPE { kNone, kBox, kSphere, kPlane, kLine, kEllipsoid };
    PRIMITIVE_TYPE type;
    NiPoint3 radii;
    NiPointer<BSFadeNode> node;
};
class BGSPrimitiveSphere : public BGSPrimitive {};
class BGSPrimitiveEllipsoid : public BGSPrimitiveSphere {
public:
    virtual void SetRadii(const NiPoint3& aRadii);
};
static_assert(sizeof(BGSPrimitiveEllipsoid) == 0x20, "BGSPrimitiveEllipsoid layout");

// src: PC_PDB_2019 0x1401bcce0
void BGSPrimitiveEllipsoid::SetRadii(const NiPoint3& aRadii)
{
    radii = NiPoint3(fabsf(aRadii.x), fabsf(aRadii.y), fabsf(aRadii.z));
}
}   // namespace ns_BGSPrimitiveEllipsoid_SetRadii

// @f4 0x1401bd480  shared/misc/BGSPrimitive.h:167
// src: RTTI for BGSPrimitiveSphere, reasoned uniform extents from the first
// coordinate.
void SetSphereExtents(void *sphere, const float *extents) {
  float *dimensions =
      reinterpret_cast<float *>(static_cast<uint8_t *>(sphere) + 0xC);
  dimensions[0] = dimensions[1] = dimensions[2] = fabsf(extents[0]);
}
