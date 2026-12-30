// Functions of Scaleform/render/Render_HitTest in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1423969e0  Scaleform/render/Render_HitTest.cpp:364
// src: Scaleform GFx 4.3.28, Src/Render/Render_HitTest.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423969e0
extern "C" float sqrtf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b)
    {  T temp(a); a = b; b = temp; }
}}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return Scaleform_Memory_pGlobalHeap; }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
}
namespace Scaleform {
template<class T, int StaticSize, int SID=Stat_Default_Mem> class ArrayStaticBuffPOD
{
public:
    typedef T ValueType;
    ArrayStaticBuffPOD(MemoryHeap* heap = 0) :
        pHeap(heap), Size(0), Reserved(StaticSize), Data(Static)
    {}
    ~ArrayStaticBuffPOD()
    {
        Clear();
    }
    void Clear()
    {
        if (Data != Static)
            Scaleform::Memory::Free((Data));
        Data = Static;
        Size = 0;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const { return Data[i]; }
private:
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    ValueType   Static[StaticSize];
    ValueType*  Data;
};
}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline CoordType CrossProduct(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x,  CoordType y)
{
    return (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
}
}}}
namespace Scaleform {
class RefCountImplCore
{
};
}
namespace Scaleform { namespace Render {
namespace Math2D
{
struct QuadCoordType
{
    float x1, y1, x2, y2, x3, y3;
};
template<class CurveType>
void SubdivideQuadCurve(float x1, float y1,
                        float x2, float y2,
                        float x3, float y3,
                        float t,
                        CurveType* c1, CurveType* c2)
{
    float x12  = x1  + t*(x2  - x1);
    float y12  = y1  + t*(y2  - y1);
    float x23  = x2  + t*(x3  - x2);
    float y23  = y2  + t*(y3  - y2);
    float x123 = x12 + t*(x23 - x12);
    float y123 = y12 + t*(y23 - y12);
    c1->x1 = x1;
    c1->y1 = y1;
    c1->x2 = x12;
    c1->y2 = y12;
    c1->x3 = x123;
    c1->y3 = y123;
    c2->x1 = x123;
    c2->y1 = y123;
    c2->x2 = x23;
    c2->y2 = y23;
    c2->x3 = x3;
    c2->y3 = y3;
}
inline float CalcPointOnQuadCurve1D(float x1, float x2, float x3, float t)
{
    x1 += t*(x2 - x1);
    x2 += t*(x3 - x2);
    return x1 + t*(x2 - x1);
}
}
}}
namespace Scaleform { namespace Render {
namespace Math2D {
bool CheckMonoQuadIntersection(float x1, float y1, float x2, float y2,
                               float x3, float y3, float x,  float y)
{
    if (y >= y1 && y < y3)
    {
        unsigned cp1 = CrossProduct(x1, y1, x2, y2, x, y) > 0;
        unsigned cp2 = CrossProduct(x2, y2, x3, y3, x, y) > 0;
        unsigned cp3 = CrossProduct(x1, y1, x3, y3, x, y) > 0;
        if (cp1 & cp2 & cp3)
            return true;
        if ((cp1^1) & (cp2^1) & (cp3^1))
            return false;
        float den = y1 - 2*y2 + y3;
        float t = -1;
        if(den == 0)
        {
            den = y3 - y1;
            if (den != 0)
                t = (y - y1) / den;
        }
        else
        {
            t = -y1 * (y3 - y) + y2*y2 - 2*y*y2 + y*y3;
            t = (t > 0) ? sqrtf(t) : 0;
            t = (t + y1 - y2) / den;
        }
        return CalcPointOnQuadCurve1D(x1, x2, x3, t) < x;
    }
    return false;
}
bool CheckQuadIntersection(float x1, float y1, float x2, float y2,
                            float x3, float y3, float x,  float y)
{
    if(y2 >= y1 && y2 <= y3)
    {
        return CheckMonoQuadIntersection(x1, y1, x2, y2, x3, y3, x, y);
    }
    float dy = (2*y2 - y1 - y3);
    float ty = (dy == 0) ? -1 : (y2 - y1) / dy;
    QuadCoordType c1, c2;
    SubdivideQuadCurve(x1, y1, x2, y2, x3, y3, ty, &c1, &c2);
    if(c1.y1 > c1.y3)
    {
        Alg::Swap(c1.x1, c1.x3);
        Alg::Swap(c1.y1, c1.y3);
    }
    if(c2.y1 > c2.y3)
    {
        Alg::Swap(c2.x1, c2.x3);
        Alg::Swap(c2.y1, c2.y3);
    }
    return CheckMonoQuadIntersection(c1.x1, c1.y1, c1.x2, c1.y2, c1.x3, c1.y3, x, y) !=
           CheckMonoQuadIntersection(c2.x1, c2.y1, c2.x2, c2.y2, c2.x3, c2.y3, x, y);
}
template<class Path>
void CubicToQuadratic(float x1, float y1, float x2, float y2,
                      float x3, float y3, float x4, float y4, Path& path);
struct QuadCoord
{
    float cx, cy, ax, ay;
};
class QuadCurvePath
{
    enum { StaticBuff = 32 };
public:
    QuadCurvePath() : Quads(Memory::GetGlobalHeap()) {}
    unsigned GetQuadCount() const { return (unsigned)Quads.GetSize(); }
    const QuadCoord& GetQuad(unsigned i) const { return Quads[i]; }
private:
    ArrayStaticBuffPOD<QuadCoord, StaticBuff> Quads;
};
int CheckQuadraticIntersection(int styleCount, float x1, float y1, float x2, float y2,
                               float x3, float y3, float x, float y)
{
    if(y1 > y3)
    {
        Alg::Swap(x1, x3);
        Alg::Swap(y1, y3);
    }
    if (CheckQuadIntersection(x1, y1, x2, y2, x3, y3, x, y))
    {
        styleCount ^= 1;
    }
    return styleCount;
}
int CheckCubicIntersection(int styleCount, float x1, float y1, float x2, float y2,
                           float x3, float y3, float x4, float y4, float x, float y)
{
    QuadCurvePath path;
    CubicToQuadratic(x1, y1, x2, y2, x3, y3, x4, y4, path);
    float lastX = x1;
    float lastY = y1;
    for(unsigned i = 0; i < path.GetQuadCount(); ++i)
    {
        const QuadCoord& q = path.GetQuad(i);
        styleCount = CheckQuadraticIntersection(styleCount, lastX, lastY, q.cx, q.cy, q.ax, q.ay, x, y);
        lastX = q.ax;
        lastY = q.ay;
    }
    return styleCount;
}
}
}}
