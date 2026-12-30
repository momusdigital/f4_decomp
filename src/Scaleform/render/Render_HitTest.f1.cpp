// Functions of Scaleform/render/Render_HitTest in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142395c80  Scaleform/render/Render_HitTest.cpp:251
// src: Scaleform GFx 4.3.28, Src/Render/Render_HitTest.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142395c80
extern "C" float sqrtf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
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
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform {
template<class T, int StaticSize, int SID=Stat_Default_Mem> class ArrayStaticBuffPOD
{
public:
    typedef T ValueType;
};
}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
namespace Math2D {
template<class Path>
void SubdivideCubicToQuads(float x1, float y1, float x2, float y2,
                           float x3, float y3, float x4, float y4, Path& path);
struct CubicCurveCoord
{
    float x1, y1, x2, y2, x3, y3, x4, y4;
};
template<class CurveType>
void SubdivideCubic(const CurveType& c, float t, CurveType* c1, CurveType* c2)
{
    float x1    = c.x1;
    float y1    = c.y1;
    float x12   = c.x1 + t*(c.x2 - c.x1);
    float y12   = c.y1 + t*(c.y2 - c.y1);
    float x23   = c.x2 + t*(c.x3 - c.x2);
    float y23   = c.y2 + t*(c.y3 - c.y2);
    float x34   = c.x3 + t*(c.x4 - c.x3);
    float y34   = c.y3 + t*(c.y4 - c.y3);
    float x123  = x12  + t*(x23  - x12 );
    float y123  = y12  + t*(y23  - y12 );
    float x234  = x23  + t*(x34  - x23 );
    float y234  = y23  + t*(y34  - y23 );
    float x1234 = x123 + t*(x234 - x123);
    float y1234 = y123 + t*(y234 - y123);
    float x4    = c.x4;
    float y4    = c.y4;
    c1->x1 = x1;
    c1->y1 = y1;
    c1->x2 = x12;
    c1->y2 = y12;
    c1->x3 = x123;
    c1->y3 = y123;
    c1->x4 = x1234;
    c1->y4 = y1234;
    c2->x1 = x1234;
    c2->y1 = y1234;
    c2->x2 = x234;
    c2->y2 = y234;
    c2->x3 = x34;
    c2->y3 = y34;
    c2->x4 = x4;
    c2->y4 = y4;
}
template<class Path>
void CubicToQuadratic(float x1, float y1, float x2, float y2,
                      float x3, float y3, float x4, float y4, Path& path)
{
    float ax  =   -x1 + 3*x2 - 3*x3 + x4;
    float ay  =   -y1 + 3*y2 - 3*y3 + y4;
    float bx  =  3*x1 - 6*x2 + 3*x3;
    float by  =  3*y1 - 6*y2 + 3*y3;
    float cx  = -3*x1 + 3*x2;
    float cy  = -3*y1 + 3*y2;
    float den = ay*bx - ax*by;
    float t1 = -1;
    float t2 = -1;
    if (den != 0)
    {
        float tc = -0.5f * (ay*cx - ax*cy) / den;
        float d  = sqrtf(tc*tc - (by*cx - bx*cy) / (3*den));
        t1 = tc - d;
        t2 = tc + d;
    }
    unsigned numSubcurves = 1;
    CubicCurveCoord cc;
    CubicCurveCoord sc[3];
    cc.x1 = x1; cc.y1 = y1;
    cc.x2 = x2; cc.y2 = y2;
    cc.x3 = x3; cc.y3 = y3;
    cc.x4 = x4; cc.y4 = y4;
    switch(int(t2 > 0 && t2 < 1) * 2 + int(t1 > 0 && t1 < 1))
    {
    case 0:
        sc[0] = cc;
        numSubcurves = 1;
        break;
    case 1:
        SubdivideCubic(cc, t1, &sc[0], &sc[1]);
        numSubcurves = 2;
        break;
    case 2:
        SubdivideCubic(cc, t2, &sc[0], &sc[1]);
        numSubcurves = 2;
        break;
    case 3:
        if(t2 < t1)
        {
            float t = t1; t1 = t2; t2 = t;
        }
        SubdivideCubic(cc, t1, &sc[0], &sc[1]);
        SubdivideCubic(sc[1], (t2 - t1) / (1 - t1), &sc[1], &sc[2]);
        numSubcurves = 3;
        break;
    }
    unsigned i;
    for(i = 0; i < numSubcurves; ++i)
    {
        const CubicCurveCoord& c = sc[i];
        SubdivideCubicToQuads(c.x1, c.y1, c.x2, c.y2, c.x3, c.y3, c.x4, c.y4, path);
    }
}
struct QuadCoord
{
    float cx, cy, ax, ay;
};
class QuadCurvePath
{
    enum { StaticBuff = 32 };
public:
    unsigned GetQuadCount() const ;
    const QuadCoord& GetQuad(unsigned i) const ;
};
int CheckQuadraticIntersection(int styleCount, float x1, float y1, float x2, float y2,
                               float x3, float y3, float x, float y);
template void CubicToQuadratic<QuadCurvePath>(float x1, float y1, float x2, float y2,
                                             float x3, float y3, float x4, float y4, QuadCurvePath& path);
}
}}
