// Functions of Scaleform/render/Render_StrokerAA in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <cstddef>
#include <cstdint>
#include <string.h>
#include "enums/Scaleform_Render_StrokerTypes.h"

// @f4 0x1423898a0  Scaleform/render/Render_StrokerAA.cpp:50
namespace ns_Scaleform_Render_StrokerAA_ctor {
extern char Scaleform_Render_StrokerAA_vftable[];
namespace Scaleform { namespace Render {
class LinearHeap;
class TessBase { public: void* pVTable; };
struct HeapArray
{
    LinearHeap* pHeap;
    unsigned long long a, b, c, d;
    void Init(LinearHeap* h) { a = 0; b = 0; c = 0; d = 0; pHeap = h; }
};
class StrokerAA : public TessBase
{
public:
    StrokerAA(LinearHeap* heap);
    int LineJoin;
    int StartLineCap;
    int EndLineCap;
    float MiterLimit;
    unsigned StyleLeft;
    unsigned StyleRight;
    unsigned unk20;
    unsigned unk24;
    float WidthLeft;
    float WidthRight;
    float AaWidth;
    float Epsilon;
    bool bClosed;
    HeapArray Path;
    HeapArray Vertices;
    HeapArray Triangles;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned SolidL;
    unsigned SolidR;
    unsigned TotalL;
    unsigned TotalR;
};
// src: PC_PDB_2019 0x1423898a0
StrokerAA::StrokerAA(LinearHeap* heap)
{
    pVTable = Scaleform_Render_StrokerAA_vftable;
    LineJoin = 2;
    StartLineCap = 2;
    EndLineCap = 2;
    MiterLimit = 3.0f;
    StyleLeft = 1;
    StyleRight = 1;
    unk20 = 0;
    unk24 = 0;
    WidthLeft = 0.5f;
    WidthRight = 0.5f;
    AaWidth = 1.0f;
    Epsilon = 0.01f;
    bClosed = false;
    Path.Init(heap);
    Vertices.Init(heap);
    Triangles.Init(heap);
    SolidL = 0x7149f2ca;
    SolidR = 0x7149f2ca;
    TotalL = 0xf149f2ca;
    TotalR = 0xf149f2ca;
}
}}
}   // namespace ns_Scaleform_Render_StrokerAA_ctor

// @f4 0x142389980  Scaleform/render/Render_StrokerAA.h:58
namespace ns_Scaleform_Render_StrokerAA_VertexType_ctor {
struct VertexType {
    float    x;      // 0x0
    float    y;      // 0x4
    uint16_t a;      // 0x8
    uint16_t b;      // 0xa
};

VertexType* Scaleform_Render_StrokerAA_VertexType_ctor(VertexType* self, float x_, float y_, uint16_t style_, uint16_t alpha_)
{
    self->x = x_;
    self->y = y_;
    self->b = alpha_;
    self->a = style_;
    return self;
}
}   // namespace ns_Scaleform_Render_StrokerAA_VertexType_ctor

// @f4 0x1423899a0  Scaleform/render/Render_StrokerAA.h:154
struct InputState
{
    uint64_t inputSlots[7];
    uint16_t inputFlags;
};

InputState* Scaleform_Render_StrokerAA_WidthsType_ctor(InputState* state)
{
    for (size_t index = 0; index < 7; ++index)
        state->inputSlots[index] = 0;
    state->inputFlags = 0;
    return state;
}

// @f4 0x1423899d0  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_StrokerAA_TriangleType_16_Render_StrokerAA {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_StrokerAA_TriangleType_16_Render_StrokerAA(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_StrokerAA_TriangleType_16_Render_StrokerAA(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_StrokerAA_TriangleType_16_Render_StrokerAA

// @f4 0x1423899f0  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_StrokerAA_TriangleType_16_Render_StrokerAA_2 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_StrokerAA_TriangleType_16_Render_StrokerAA_2(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_StrokerAA_TriangleType_16_Render_StrokerAA_2(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_StrokerAA_TriangleType_16_Render_StrokerAA_2

// @f4 0x142389a10  Scaleform/render/render_containers.h:230
namespace ns_Scaleform_Render_ArrayPaged_operator_index_StrokerAA_VertexType_16_Render_StrokerAA {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_StrokerAA_VertexType_16_Render_StrokerAA(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_StrokerAA_VertexType_16_Render_StrokerAA(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_StrokerAA_VertexType_16_Render_StrokerAA

// @f4 0x142389a30  Scaleform/render/render_containers.h:225
namespace ns_Scaleform_Render_ArrayPaged_operator_index_StrokerAA_VertexType_16_Render_StrokerAA_2 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* Scaleform_Render_ArrayPaged_operator_index_StrokerAA_VertexType_16_Render_StrokerAA_2(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::Scaleform_Render_ArrayPaged_operator_index_StrokerAA_VertexType_16_Render_StrokerAA_2(uint64_t i) const
{
    return &pages[i >> 4][i & 15];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_operator_index_StrokerAA_VertexType_16_Render_StrokerAA_2

// @f4 0x142389a50
extern void* Scaleform_Render_TessBase_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_StrokerAA_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_TessBase_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x142389a80  Scaleform/render/Render_StrokerAA.h:321
// Applies the point to the owner's sub-object.  src: reasoned name
extern "C" void Scaleform_Render_StrokePath_AddVertex(void* aSub, float* aPoint);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x40];
};

// Builds the point and applies it.
// src: reasoned name
void Scaleform_Render_StrokerAA_AddVertex(Self* self, float x, float y)
{
    float point[3];
    point[0] = x;
    point[1] = y;
    point[2] = 0.0f;
    Scaleform_Render_StrokePath_AddVertex((char*)self + 0x40, point);
}

// @f4 0x142389ab0  Scaleform/render/Render_StrokerAA.cpp:54
namespace ns_Scaleform_Render_StrokerAA_Clear {
struct StrokePath
{
	char data[0x30];
};

struct StrokerAA
{
	char pad00[0x38];
	volatile unsigned char u38;
	char pad39[0x7];
	StrokePath k40;
	volatile unsigned __int64 u70;
	volatile unsigned __int64 u78;
	volatile unsigned __int64 u80;
	volatile unsigned __int64 u88;
	char pad90[0x8];
	volatile unsigned __int64 u98;
	volatile unsigned __int64 ua0;
	volatile unsigned __int64 ua8;
	volatile unsigned __int64 ub0;
	char padb8[0x10];
	volatile unsigned int uc8;
	volatile unsigned int ucc;
	volatile unsigned int ud0;
	volatile unsigned int ud4;
};
void Scaleform_Render_StrokePath_ClearAndRelease(void* apThis);

void Scaleform_Render_StrokerAA_Clear(StrokerAA* apThis)
{
	Scaleform_Render_StrokePath_ClearAndRelease(&apThis->k40);
	apThis->u80 = 0;
	apThis->u78 = 0;
	apThis->u70 = 0;
	apThis->u88 = 0;
	apThis->ua8 = 0;
	apThis->ua0 = 0;
	apThis->u98 = 0;
	apThis->ub0 = 0;
	apThis->u38 = 0;
	apThis->uc8 = 0x7149f2ca;
	apThis->ucc = 0x7149f2ca;
	apThis->ud0 = 0xf149f2ca;
	apThis->ud4 = 0xf149f2ca;
}
}   // namespace ns_Scaleform_Render_StrokerAA_Clear

// @f4 0x142389b70  Scaleform/render/Render_StrokerAA.cpp:75
namespace ns_Scaleform_Render_StrokerAA_ClosePath {
struct StrokePath
{
	char data[0x8];
};

struct StrokerAA
{
	char pad00[0x38];
	unsigned char u38;
	char pad39[0x7];
	StrokePath k40;
};
void Scaleform_Render_StrokePath_ClosePath(void* apThis);

void Scaleform_Render_StrokerAA_ClosePath(StrokerAA* apThis)
{
	Scaleform_Render_StrokePath_ClosePath(&apThis->k40);
	apThis->u38 = 1;
}
}   // namespace ns_Scaleform_Render_StrokerAA_ClosePath

// @f4 0x142389b90  Scaleform/render/Render_StrokerAA.cpp:1287
namespace ns_Scaleform_Render_StrokerAA_FinalizePath {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      FinalizePath and the same-unit bodies tagged below need)
// src: PC_PDB_2019 0x142389b90
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class MemoryHeap;
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
const CoordType Pi = (CoordType)3.14159265358979323846;
inline CoordType CrossProduct(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x,  CoordType y)
{
    return (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
}
template<class V1, class V2, class V3>
inline CoordType CrossProduct(const V1& v1, const V2& v2, const V3& v)
{
    return (v.x - v2.x)*(v2.y - v1.y) - (v.y - v2.y)*(v2.x - v1.x);
}
inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
inline bool Intersection(CoordType ax, CoordType ay,
                         CoordType bx, CoordType by,
                         CoordType cx, CoordType cy,
                         CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y,
                         CoordType epsilon)
{
    CoordType na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    CoordType den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabsf(den) < epsilon)
    {
        return false;
    }
    CoordType u = na / den;
    *x = ax + u * (bx-ax);
    *y = ay + u * (by-ay);
    return true;
}
}}}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
public:
    virtual unsigned    GetMeshCount() const = 0;
};
}}
namespace Scaleform { namespace Render {
struct StrokeVertex
{
    CoordType x;
    CoordType y;
    CoordType dist;
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
    void        Clear();
    bool        ClosePath();
    UPInt GetVertexCount() const
    {
        return Path.GetSize();
    }
    StrokeVertex& GetVertex(UPInt i)
    {
        return Path[i];
    }
    const StrokeVertex& GetVertexNext(UPInt i) const
    {
        if(++i >= Path.GetSize()) i -= Path.GetSize();
        return Path[i];
    }
    const StrokeVertex& GetVertexForw(UPInt i) const
    {
        i += 2;
        if(i >= Path.GetSize()) i -= Path.GetSize();
        return Path[i];
    }
private:
    ContainerType Path;
};
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
}}
namespace Scaleform { namespace Render {
class StrokerAA : public StrokerTypes, public TessBase
{
public:
    struct VertexType
    {
    };
    struct TriangleType
    {
        unsigned v1, v2, v3;
    };
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
private:
    enum VertexMarkers
    {
        MarkerSolidL = 0xFFFFFFFC,
        MarkerSolidR = 0xFFFFFFFD,
        MarkerTotalL = 0xFFFFFFFE,
        MarkerTotalR = 0xFFFFFFFF
    };
    struct WidthsType
    {
        CoordType solidWidthL;
        CoordType solidWidthR;
        CoordType solidWidth;
        CoordType totalWidthL;
        CoordType totalWidthR;
        CoordType totalWidth;
        CoordType widthCoeff;
        CoordType solidCoeffL;
        CoordType solidCoeffR;
        CoordType solidLimitL;
        CoordType solidLimitR;
        CoordType totalLimitL;
        CoordType totalLimitR;
        bool      solidFlagL;
        bool      solidFlagR;
        bool      aaFlagL;
        bool      aaFlagR;
        bool      solidFlag;
        bool      rightSideCalc;
        WidthsType() :
            solidWidthL(0), solidWidthR(0), solidWidth(0),
            totalWidthL(0), totalWidthR(0), totalWidth(0),
            widthCoeff(0),
            solidCoeffL(0), solidCoeffR(0),
            solidLimitL(0), solidLimitR(0),
            totalLimitL(0), totalLimitR(0),
            solidFlagL(0),  solidFlagR(0),
            aaFlagL(0),     aaFlagR(0),
            solidFlag(0),   rightSideCalc(0)
        {}
    };
    struct JoinParamType
    {
        CoordType dx1SolidL, dy1SolidL, dx1TotalL, dy1TotalL;
        CoordType dx2SolidL, dy2SolidL, dx2TotalL, dy2TotalL;
        CoordType dx3SolidL, dy3SolidL, dx3TotalL, dy3TotalL;
        CoordType dx1SolidR, dy1SolidR, dx1TotalR, dy1TotalR;
        CoordType dx2SolidR, dy2SolidR, dx2TotalR, dy2TotalR;
        CoordType dx3SolidR, dy3SolidR, dx3TotalR, dy3TotalR;
        CoordType dbSolidL, dbTotalL, dbSolidR, dbTotalR;
        CoordType xMiterPrevL, yMiterPrevL;
        CoordType xMiterPrevR, yMiterPrevR;
        CoordType dMiterPrevL, dMiterPrevR;
        CoordType xMiterThisL, yMiterThisL;
        CoordType xMiterThisR, yMiterThisR;
        CoordType dMiterThisL, dMiterThisR;
        CoordType xMiterNextL, yMiterNextL;
        CoordType xMiterNextR, yMiterNextR;
        CoordType dMiterNextL, dMiterNextR;
        CoordType xSolidMiterL, ySolidMiterL;
        CoordType xSolidMiterR, ySolidMiterR;
        CoordType dSolidMiterL, dSolidMiterR;
        bool badMiterPrevL, badMiterPrevR;
        bool badMiterThisL, badMiterThisR;
        bool badMiterNextL, badMiterNextR;
        bool rightTurnPrev, rightTurnThis, rightTurnNext;
        bool overlapPrev, overlapThis;
        JoinParamType() :
            dx1SolidL(0), dy1SolidL(0), dx1TotalL(0), dy1TotalL(0),
            dx2SolidL(0), dy2SolidL(0), dx2TotalL(0), dy2TotalL(0),
            dx3SolidL(0), dy3SolidL(0), dx3TotalL(0), dy3TotalL(0),
            dx1SolidR(0), dy1SolidR(0), dx1TotalR(0), dy1TotalR(0),
            dx2SolidR(0), dy2SolidR(0), dx2TotalR(0), dy2TotalR(0),
            dx3SolidR(0), dy3SolidR(0), dx3TotalR(0), dy3TotalR(0),
            dbSolidL(0), dbTotalL(0), dbSolidR(0), dbTotalR(0),
            xMiterPrevL(0), yMiterPrevL(0),
            xMiterPrevR(0), yMiterPrevR(0),
            dMiterPrevL(0), dMiterPrevR(0),
            xMiterThisL(0), yMiterThisL(0),
            xMiterThisR(0), yMiterThisR(0),
            dMiterThisL(0), dMiterThisR(0),
            xMiterNextL(0), yMiterNextL(0),
            xMiterNextR(0), yMiterNextR(0),
            dMiterNextL(0), dMiterNextR(0),
            xSolidMiterL(0), ySolidMiterL(0),
            xSolidMiterR(0), ySolidMiterR(0),
            dSolidMiterL(0), dSolidMiterR(0),
            badMiterPrevL(0), badMiterPrevR(0),
            badMiterThisL(0), badMiterThisR(0),
            badMiterNextL(0), badMiterNextR(0),
            rightTurnPrev(0), rightTurnThis(0), rightTurnNext(0),
            overlapPrev(0), overlapThis(0) {}
    };
    unsigned addVertex(CoordType x, CoordType y, unsigned style, unsigned alpha=1);
    void addTriangle(unsigned v1, unsigned v2, unsigned v3);
    void calcWidths(WidthsType& w) const;
    void calcButtCap(const StrokeVertex& v1,
                     const StrokeVertex& v2,
                     CoordType len,
                     const WidthsType& w,
                     bool endFlag);
    void calcRoundCap(const StrokeVertex& v1,
                      const StrokeVertex& v2,
                      CoordType len,
                      const WidthsType& w,
                      bool endFlag);
    void calcCap(const StrokeVertex& v1,
                 const StrokeVertex& v2,
                 CoordType len,
                 const WidthsType& w,
                 bool endFlag);
    void calcRoundJoin(const StrokeVertex& v1,
                       const WidthsType& w,
                       const JoinParamType& p);
    void calcBevelJoin(const StrokeVertex& v1,
                       const WidthsType& w,
                       const JoinParamType& p,
                       LineJoinType lineJoin);
    void calcMiterJoin(const StrokeVertex& v1,
                       const WidthsType& w,
                       const JoinParamType& p,
                       LineJoinType lineJoin);
    static
    bool MitersIntersect(CoordType ax, CoordType ay,
                         CoordType bx, CoordType by,
                         CoordType cx, CoordType cy,
                         CoordType dx, CoordType dy,
                         CoordType epsilon);
    void calcJoinParam(const StrokeVertex& v1,
                       const StrokeVertex& v2,
                       const StrokeVertex& v3,
                       const WidthsType& w,
                       JoinParamType& p);
    void calcInitialJoinParam(const StrokeVertex& v1,
                              const StrokeVertex& v2,
                              const WidthsType& w,
                              JoinParamType& p);
    void calcJoin(const StrokeVertex& v1,
                  const StrokeVertex& v2,
                  const StrokeVertex& v3,
                  const WidthsType& w,
                  JoinParamType& p);
    void calcButtJoin(const StrokeVertex& v1,
                      const StrokeVertex& v2,
                      CoordType len,
                      const WidthsType& w);
    LineJoinType                    LineJoin;
    LineCapType                     StartLineCap;
    LineCapType                     EndLineCap;
    CoordType                       MiterLimit;
    unsigned                        StyleLeft;
    unsigned                        StyleRight;
    CoordType                       WidthLeft;
    CoordType                       WidthRight;
    CoordType                       AaWidthLeft;
    CoordType                       AaWidthRight;
    CoordType                       Tolerance;
    CoordType                       IntersectionEpsilon;
    bool                            Closed;
    StrokePath                      Path;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayPaged<TriangleType, 4, 16> Triangles;
    unsigned                        SolidL;
    unsigned                        SolidR;
    unsigned                        TotalL;
    unsigned                        TotalR;
};
}}
namespace Scaleform { namespace Render {
void StrokerAA::calcCap(const StrokeVertex& v0,
                        const StrokeVertex& v1,
                        CoordType len,
                        const WidthsType& w,
                        bool endFlag)
{
    switch(endFlag ? EndLineCap : StartLineCap)
    {
    case ButtCap:
    case SquareCap: calcButtCap  (v0, v1, len, w, endFlag); break;
    case RoundCap:  calcRoundCap (v0, v1, len, w, endFlag); break;
    }
}
// @f4-second-body 0x14238d8d0
void StrokerAA::calcRoundJoin(const StrokeVertex& v1,
                              const WidthsType& w,
                              const JoinParamType& p)
{
    CoordType xSolid, ySolid;
    CoordType xTotal, yTotal;
    CoordType dx, dy, a1, a2, da;
    unsigned  newSolidL, newTotalL, newSolidR, newTotalR;
    int       i, n;
    bool      overlap = p.overlapPrev | p.overlapThis;
    if(p.rightTurnThis)
    {
        if((2*w.solidWidthR - p.dbTotalR) < Tolerance * (0.25f/2))
        {
            calcMiterJoin(v1, w, p, MiterJoin);
            return;
        }
        xTotal = overlap ? v1.x + p.dx1TotalR : p.xMiterThisR;
        yTotal = overlap ? v1.y + p.dy1TotalR : p.yMiterThisR;
        xSolid = v1.x + (xTotal - v1.x) * w.solidCoeffR;
        ySolid = v1.y + (yTotal - v1.y) * w.solidCoeffR;
        newSolidL = addVertex(v1.x - p.dx1SolidL, v1.y - p.dy1SolidL, StyleLeft);
        newTotalL = w.aaFlagL?
                    addVertex(v1.x - p.dx1TotalL, v1.y - p.dy1TotalL, StyleLeft, 0):
                    newSolidL;
        newSolidR = w.solidFlag?
                    addVertex(xSolid, ySolid, StyleRight):
                    newSolidL;
        newTotalR = w.aaFlagR?
                    addVertex(xTotal, yTotal, StyleRight, 0):
                    newSolidR;
        if(w.solidFlagL || w.solidFlagR)
        {
            addTriangle(SolidL, newSolidR, newSolidL);
            addTriangle(SolidL, SolidR,  newSolidR);
        }
        if(w.aaFlagL)
        {
            addTriangle(TotalL, SolidL,  newSolidL);
            addTriangle(TotalL, newSolidL, newTotalL);
        }
        if(w.aaFlagR)
        {
            addTriangle(SolidR, newTotalR, newSolidR);
            addTriangle(SolidR, TotalR,  newTotalR);
        }
        SolidL = newSolidL;
        TotalL = newTotalL;
        SolidR = newSolidR;
        TotalR = newTotalR;
        if(overlap)
        {
            SolidR =             addVertex(v1.x + p.dx2SolidR, v1.y + p.dy2SolidR, StyleRight);
            TotalR = w.aaFlagR ? addVertex(v1.x + p.dx2TotalR, v1.y + p.dy2TotalR, StyleRight, 0) : newSolidR;
        }
        a1 = atan2f(-p.dy1TotalL, -p.dx1TotalL);
        a2 = atan2f(-p.dy2TotalL, -p.dx2TotalL);
        if(a1 < a2) a2 -= 2 * Math2D::Pi;
        da = acosf(w.totalWidthL / (w.totalWidthL + 0.25f * Tolerance)) * 2;
        n = int((a1 - a2) / da) + 1;
        da = (a1 - a2) / n;
        a1 -= da;
        for(i = 0; i < n; i++)
        {
            dx = cosf(a1);
            dy = sinf(a1);
            if(w.solidFlag)
            {
                newSolidL = addVertex(v1.x + dx * w.solidWidthL,
                                      v1.y + dy * w.solidWidthL,
                                      StyleLeft);
            }
            newTotalL = w.aaFlagL ?
                        addVertex(v1.x + dx * w.totalWidthL,
                                  v1.y + dy * w.totalWidthL,
                                  StyleLeft, 0):
                        newSolidL;
            if(w.solidFlagL)
            {
                addTriangle(SolidR, newSolidL, SolidL);
            }
            if(w.aaFlagL)
            {
                addTriangle(SolidL, newSolidL, TotalL);
                addTriangle(TotalL, newSolidL, newTotalL);
            }
            SolidL = newSolidL;
            TotalL = newTotalL;
            a1 -= da;
        }
    }
    else
    {
        if((2*w.solidWidthL - p.dbTotalL) < Tolerance * (0.25f/2))
        {
            calcMiterJoin(v1, w, p, MiterJoin);
            return;
        }
        xTotal = overlap ? v1.x - p.dx1TotalL : p.xMiterThisL;
        yTotal = overlap ? v1.y - p.dy1TotalL : p.yMiterThisL;
        xSolid = v1.x + (xTotal - v1.x) * w.solidCoeffL;
        ySolid = v1.y + (yTotal - v1.y) * w.solidCoeffL;
        newSolidR = addVertex(v1.x + p.dx1SolidR, v1.y + p.dy1SolidR, StyleRight);
        newTotalR = w.aaFlagR ?
                    addVertex(v1.x + p.dx1TotalR, v1.y + p.dy1TotalR, StyleRight, 0):
                    newSolidR;
        newSolidL = w.solidFlag ?
                    addVertex(xSolid, ySolid, StyleLeft):
                    newSolidR;
        newTotalL = w.aaFlagL ?
                    addVertex(xTotal, yTotal, StyleLeft, 0) :
                    newSolidL;
        if(w.solidFlagL || w.solidFlagR)
        {
            addTriangle(SolidR, newSolidR, newSolidL);
            addTriangle(SolidR, newSolidL, SolidL);
        }
        if(w.aaFlagR)
        {
            addTriangle(TotalR, newSolidR, SolidR);
            addTriangle(TotalR, newTotalR, newSolidR);
        }
        if(w.aaFlagL)
        {
            addTriangle(SolidL, newSolidL, newTotalL);
            addTriangle(SolidL, newTotalL, TotalL);
        }
        SolidL = newSolidL;
        TotalL = newTotalL;
        SolidR = newSolidR;
        TotalR = newTotalR;
        if(overlap)
        {
            SolidL = addVertex(v1.x - p.dx2SolidL, v1.y - p.dy2SolidL, StyleLeft);
            TotalL = w.aaFlagL ?
                       addVertex(v1.x - p.dx2TotalL, v1.y - p.dy2TotalL, StyleLeft, 0):
                       newSolidL;
        }
        a1 = atan2f(p.dy1TotalR, p.dx1TotalR);
        a2 = atan2f(p.dy2TotalR, p.dx2TotalR);
        if(a1 > a2) a2 += 2 * Math2D::Pi;
        da = acosf(w.totalWidthR / (w.totalWidthR + 0.25f * Tolerance)) * 2;
        n = int((a2 - a1) / da) + 1;
        da = (a2 - a1) / n;
        a1 += da;
        for(i = 0; i < n; i++)
        {
            dx = cosf(a1);
            dy = sinf(a1);
            if(w.solidFlag)
            {
                newSolidR = addVertex(v1.x + dx * w.solidWidthR,
                                      v1.y + dy * w.solidWidthR,
                                      StyleRight);
            }
            newTotalR = w.aaFlagR ?
                        addVertex(v1.x + dx * w.totalWidthR,
                                  v1.y + dy * w.totalWidthR,
                                  StyleRight, 0):
                        newSolidR;
            if(w.solidFlagR)
            {
                addTriangle(SolidL, SolidR, newSolidR);
            }
            if(w.aaFlagR)
            {
                addTriangle(SolidR, TotalR,  newSolidR);
                addTriangle(TotalR, newTotalR, newSolidR);
            }
            SolidR = newSolidR;
            TotalR = newTotalR;
            a1 += da;
        }
    }
}
// @f4-second-body 0x14238b200
void StrokerAA::calcBevelJoin(const StrokeVertex& v1,
                              const WidthsType& w,
                              const JoinParamType& p,
                              LineJoinType lineJoin)
{
    CoordType xSolid, ySolid, kSolid=0;
    CoordType xTotal, yTotal, kTotal;
    CoordType d2, k2, x1, y1;
    unsigned  newSolidL, newTotalL, newSolidR, newTotalR;
    bool      overlap = p.overlapPrev | p.overlapThis;
    if(p.rightTurnThis)
    {
        xTotal = overlap ? v1.x + p.dx1TotalR : p.xMiterThisR;
        yTotal = overlap ? v1.y + p.dy1TotalR : p.yMiterThisR;
        xSolid = v1.x + (xTotal - v1.x) * w.solidCoeffR;
        ySolid = v1.y + (yTotal - v1.y) * w.solidCoeffR;
        if(lineJoin == MiterJoin)
        {
            d2 = p.dSolidMiterL - p.dbSolidL;
            if(d2 == 0) d2 = 1;
            kSolid = w.totalLimitL - p.dbSolidL - w.totalWidthL + w.solidWidthL;
            if(kSolid > d2) kSolid = d2;
            k2 = w.solidLimitL - p.dbSolidL;
            kSolid = (kSolid + k2) / (2 * d2);
            d2 = p.dMiterThisL - p.dbTotalL;
            if(d2 == 0) d2 = 1;
            kTotal = w.totalLimitL - p.dbTotalL;
            k2 = w.solidLimitL - p.dbTotalL + w.totalWidthL - w.solidWidthL;
            kTotal = (kTotal + k2) / (2 * d2);
            x1 = v1.x - p.dx1SolidL;
            y1 = v1.y - p.dy1SolidL;
            newSolidL = addVertex(x1 + (p.xSolidMiterL - x1) * kSolid,
                                  y1 + (p.ySolidMiterL - y1) * kSolid,
                                  StyleLeft);
        }
        else
        {
            newSolidL = addVertex(v1.x - p.dx1SolidL,
                                  v1.y - p.dy1SolidL,
                                  StyleLeft);
            d2 = (p.dMiterThisL - p.dbTotalL);
            if(d2 == 0) d2 = 1;
            kTotal = (p.dbSolidL + w.totalWidthL - w.solidWidthL - p.dbTotalL) / d2;
        }
        if(w.aaFlagL)
        {
            x1 = v1.x - p.dx1TotalL;
            y1 = v1.y - p.dy1TotalL;
            newTotalL = addVertex(x1 + (p.xMiterThisL - x1) * kTotal,
                                  y1 + (p.yMiterThisL - y1) * kTotal,
                                  StyleLeft, 0);
        }
        else
        {
            newTotalL = newSolidL;
        }
        newSolidR = w.solidFlag ?
                    addVertex(xSolid, ySolid, StyleRight) :
                    newSolidL;
        newTotalR = w.aaFlagR ?
                    addVertex(xTotal, yTotal, StyleRight, 0) :
                    newSolidR;
        if(w.solidFlagL || w.solidFlagR)
        {
            addTriangle(SolidL, newSolidR, newSolidL);
            addTriangle(SolidL, SolidR,  newSolidR);
        }
        if(w.aaFlagL)
        {
            addTriangle(TotalL, SolidL,  newSolidL);
            addTriangle(TotalL, newSolidL, newTotalL);
        }
        if(w.aaFlagR)
        {
            addTriangle(SolidR, newTotalR, newSolidR);
            addTriangle(SolidR, TotalR,  newTotalR);
        }
        SolidL = newSolidL;
        TotalL = newTotalL;
        SolidR = newSolidR;
        TotalR = newTotalR;
        if(overlap)
        {
            SolidR = addVertex(v1.x + p.dx2SolidR, v1.y + p.dy2SolidR, StyleRight);
            TotalR = w.aaFlagR ?
                       addVertex(v1.x + p.dx2TotalR, v1.y + p.dy2TotalR, StyleRight, 0) :
                       newSolidR;
        }
        if(w.totalWidthL - p.dbTotalL > Tolerance * 0.25f / 4)
        {
            if(w.solidFlag)
            {
                if(lineJoin == MiterJoin)
                {
                    x1 = v1.x - p.dx2SolidL;
                    y1 = v1.y - p.dy2SolidL;
                    newSolidL = addVertex(x1 + (p.xSolidMiterL - x1) * kSolid,
                                          y1 + (p.ySolidMiterL - y1) * kSolid,
                                          StyleLeft);
                }
                else
                {
                    newSolidL = addVertex(v1.x - p.dx2SolidL,
                                          v1.y - p.dy2SolidL,
                                          StyleLeft);
                }
            }
            if(w.aaFlagL)
            {
                x1 = v1.x - p.dx2TotalL;
                y1 = v1.y - p.dy2TotalL;
                newTotalL = addVertex(x1 + (p.xMiterThisL - x1) * kTotal,
                                      y1 + (p.yMiterThisL - y1) * kTotal,
                                      StyleLeft, 0);
            }
            else
            {
                newTotalL = newSolidL;
            }
            if(w.solidFlagL)
            {
                addTriangle(SolidR, newSolidL, SolidL);
            }
            if(w.aaFlagL)
            {
                addTriangle(SolidL, newSolidL, TotalL);
                addTriangle(TotalL, newSolidL, newTotalL);
            }
            SolidL = newSolidL;
            TotalL = newTotalL;
        }
    }
    else
    {
        xTotal = overlap ? v1.x - p.dx1TotalL : p.xMiterThisL;
        yTotal = overlap ? v1.y - p.dy1TotalL : p.yMiterThisL;
        xSolid = v1.x + (xTotal - v1.x) * w.solidCoeffL;
        ySolid = v1.y + (yTotal - v1.y) * w.solidCoeffL;
        if(lineJoin == MiterJoin)
        {
            d2 = p.dSolidMiterR - p.dbSolidR;
            if(d2 == 0) d2 = 1;
            kSolid = w.totalLimitR - p.dbSolidR - w.totalWidthR + w.solidWidthR;
            if(kSolid > d2) kSolid = d2;
            k2 = w.solidLimitR - p.dbSolidR;
            kSolid = (kSolid + k2) / (2 * d2);
            d2 = p.dMiterThisR - p.dbTotalR;
            if(d2 == 0) d2 = 1;
            kTotal = w.totalLimitR - p.dbTotalR;
            k2 = w.solidLimitR - p.dbTotalR + w.totalWidthR - w.solidWidthR;
            kTotal = (kTotal + k2) / (2 * d2);
            x1 = v1.x + p.dx1SolidR;
            y1 = v1.y + p.dy1SolidR;
            newSolidR = addVertex(x1 + (p.xSolidMiterR - x1) * kSolid,
                                  y1 + (p.ySolidMiterR - y1) * kSolid,
                                  StyleRight);
        }
        else
        {
            newSolidR = addVertex(v1.x + p.dx1SolidR,
                                  v1.y + p.dy1SolidR,
                                  StyleRight);
            d2 = (p.dMiterThisR - p.dbTotalR);
            if(d2 == 0) d2 = 1;
            kTotal = (p.dbSolidR + w.totalWidthR - w.solidWidthR - p.dbTotalR) / d2;
        }
        if(w.aaFlagR)
        {
            x1 = v1.x + p.dx1TotalR;
            y1 = v1.y + p.dy1TotalR;
            newTotalR = addVertex(x1 + (p.xMiterThisR - x1) * kTotal,
                                  y1 + (p.yMiterThisR - y1) * kTotal,
                                  StyleRight, 0);
        }
        else
        {
            newTotalR = newSolidR;
        }
        newSolidL = w.solidFlag ?
                    addVertex(xSolid, ySolid, StyleLeft) :
                    newSolidR;
        newTotalL = w.aaFlagL ?
                    addVertex(xTotal, yTotal, StyleLeft, 0) :
                    newSolidL;
        if(w.solidFlagL || w.solidFlagR)
        {
            addTriangle(SolidR, newSolidR, newSolidL);
            addTriangle(SolidR, newSolidL, SolidL);
        }
        if(w.aaFlagR)
        {
            addTriangle(TotalR, newSolidR, SolidR);
            addTriangle(TotalR, newTotalR, newSolidR);
        }
        if(w.aaFlagL)
        {
            addTriangle(SolidL, newSolidL, newTotalL);
            addTriangle(SolidL, newTotalL, TotalL);
        }
        SolidL = newSolidL;
        TotalL = newTotalL;
        SolidR = newSolidR;
        TotalR = newTotalR;
        if(overlap)
        {
            SolidL = addVertex(v1.x - p.dx2SolidL, v1.y - p.dy2SolidL, StyleLeft);
            TotalL = w.aaFlagL ?
                       addVertex(v1.x - p.dx2TotalL, v1.y - p.dy2TotalL, StyleLeft, 0) :
                       newSolidL;
        }
        if(w.totalWidthR - p.dbTotalR > Tolerance * 0.25f / 4)
        {
            if(w.solidFlag)
            {
                if(lineJoin == MiterJoin)
                {
                    x1 = v1.x + p.dx2SolidR;
                    y1 = v1.y + p.dy2SolidR;
                    newSolidR = addVertex(x1 + (p.xSolidMiterR - x1) * kSolid,
                                          y1 + (p.ySolidMiterR - y1) * kSolid,
                                          StyleRight);
                }
                else
                {
                    newSolidR = addVertex(v1.x + p.dx2SolidR,
                                          v1.y + p.dy2SolidR,
                                          StyleRight);
                }
            }
            if(w.aaFlagR)
            {
                x1 = v1.x + p.dx2TotalR;
                y1 = v1.y + p.dy2TotalR;
                newTotalR = addVertex(x1 + (p.xMiterThisR - x1) * kTotal,
                                      y1 + (p.yMiterThisR - y1) * kTotal,
                                      StyleRight, 0);
            }
            else
            {
                newTotalR = newSolidR;
            }
            if(w.solidFlagR)
            {
                addTriangle(SolidL, SolidR, newSolidR);
            }
            if(w.aaFlagR)
            {
                addTriangle(SolidR, TotalR,  newSolidR);
                addTriangle(TotalR, newTotalR, newSolidR);
            }
            SolidR = newSolidR;
            TotalR = newTotalR;
        }
    }
}
// @f4-second-body 0x14238ce90
void StrokerAA::calcMiterJoin(const StrokeVertex& v1,
                              const WidthsType& w,
                              const JoinParamType& p,
                              LineJoinType lineJoin)
{
    CoordType xSolidL, ySolidL, xSolidR, ySolidR;
    CoordType xTotalL, yTotalL, xTotalR, yTotalR;
    unsigned  newSolidL, newTotalL, newSolidR, newTotalR;
    bool      overlap = p.overlapPrev | p.overlapThis;
    if(p.rightTurnThis)
    {
        xTotalL = p.xMiterThisL;
        yTotalL = p.yMiterThisL;
        xSolidL = v1.x + (xTotalL - v1.x) * w.solidCoeffL;
        ySolidL = v1.y + (yTotalL - v1.y) * w.solidCoeffL;
        if(p.dMiterThisL > w.totalLimitL)
        {
            switch(lineJoin)
            {
                case MiterJoin:
                case MiterBevelJoin: calcBevelJoin(v1, w, p, lineJoin); return;
                default: break;
            }
        }
        xTotalR = overlap ? v1.x + p.dx1TotalR : p.xMiterThisR;
        yTotalR = overlap ? v1.y + p.dy1TotalR : p.yMiterThisR;
        xSolidR = v1.x + (xTotalR - v1.x) * w.solidCoeffR;
        ySolidR = v1.y + (yTotalR - v1.y) * w.solidCoeffR;
    }
    else
    {
        xTotalR = p.xMiterThisR;
        yTotalR = p.yMiterThisR;
        xSolidR = v1.x + (xTotalR - v1.x) * w.solidCoeffR;
        ySolidR = v1.y + (yTotalR - v1.y) * w.solidCoeffR;
        if(p.dMiterThisR > w.totalLimitR)
        {
            switch(lineJoin)
            {
                case MiterJoin:
                case MiterBevelJoin: calcBevelJoin(v1, w, p, lineJoin); return;
                default: break;
            }
        }
        xTotalL = overlap ? v1.x - p.dx1TotalL : p.xMiterThisL;
        yTotalL = overlap ? v1.y - p.dy1TotalL : p.yMiterThisL;
        xSolidL = v1.x + (xTotalL - v1.x) * w.solidCoeffL;
        ySolidL = v1.y + (yTotalL - v1.y) * w.solidCoeffL;
    }
    newSolidL =               addVertex(xSolidL, ySolidL, StyleLeft);
    newTotalL = w.aaFlagL   ? addVertex(xTotalL, yTotalL, StyleLeft, 0) : newSolidL;
    newSolidR = w.solidFlag ? addVertex(xSolidR, ySolidR, StyleRight)   : newSolidL;
    newTotalR = w.aaFlagR   ? addVertex(xTotalR, yTotalR, StyleRight, 0): newSolidR;
    if(w.solidFlagL || w.solidFlagR)
    {
        addTriangle(SolidL, newSolidR, newSolidL);
        addTriangle(SolidL, SolidR,  newSolidR);
    }
    if(w.aaFlagL)
    {
        addTriangle(TotalL, SolidL,  newSolidL);
        addTriangle(TotalL, newSolidL, newTotalL);
    }
    if(w.aaFlagR)
    {
        addTriangle(SolidR, newTotalR, newSolidR);
        addTriangle(SolidR, TotalR,  newTotalR);
    }
    SolidL = newSolidL;
    TotalL = newTotalL;
    SolidR = newSolidR;
    TotalR = newTotalR;
    if(overlap)
    {
        if(p.rightTurnThis)
        {
            SolidR = addVertex(v1.x + p.dx2SolidR, v1.y + p.dy2SolidR, StyleRight);
            TotalR = w.aaFlagR ?
                       addVertex(v1.x + p.dx2TotalR, v1.y + p.dy2TotalR, StyleRight, 0) :
                       newSolidR;
        }
        else
        {
            SolidL = addVertex(v1.x - p.dx2SolidL, v1.y - p.dy2SolidL, StyleLeft);
            TotalL = w.aaFlagL ?
                       addVertex(v1.x - p.dx2TotalL, v1.y - p.dy2TotalL, StyleLeft, 0) :
                       newSolidL;
        }
    }
}
// @f4-second-body 0x14238a9a0
bool StrokerAA::MitersIntersect(CoordType ax, CoordType ay,
                                CoordType bx, CoordType by,
                                CoordType cx, CoordType cy,
                                CoordType dx, CoordType dy,
                                CoordType epsilon)
{
    CoordType na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    CoordType nb  = (bx-ax) * (ay-cy) - (by-ay) * (ax-cx);
    CoordType den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabsf(den) < epsilon)
    {
        return true;
    }
    CoordType ua = na / den;
    CoordType ub = nb / den;
    return ua >= 0 && ua <= 1 && ub >= 0 && ub <= 1;
}
// @f4-second-body 0x14238c570
void StrokerAA::calcJoinParam(const StrokeVertex& v1,
                              const StrokeVertex& v2,
                              const StrokeVertex& v3,
                              const WidthsType& w,
                              JoinParamType& p)
{
    p.dx1SolidL = p.dx2SolidL;
    p.dy1SolidL = p.dy2SolidL;
    p.dx1SolidR = p.dx2SolidR;
    p.dy1SolidR = p.dy2SolidR;
    p.dx1TotalL = p.dx2TotalL;
    p.dy1TotalL = p.dy2TotalL;
    p.dx1TotalR = p.dx2TotalR;
    p.dy1TotalR = p.dy2TotalR;
    p.dx2SolidL = p.dx3SolidL;
    p.dy2SolidL = p.dy3SolidL;
    p.dx2SolidR = p.dx3SolidR;
    p.dy2SolidR = p.dy3SolidR;
    p.dx2TotalL = p.dx3TotalL;
    p.dy2TotalL = p.dy3TotalL;
    p.dx2TotalR = p.dx3TotalR;
    p.dy2TotalR = p.dy3TotalR;
    CoordType dx = (v3.y - v2.y) / v2.dist;
    CoordType dy = (v2.x - v3.x) / v2.dist;
    p.dx3SolidL = dx * w.solidWidthL;
    p.dy3SolidL = dy * w.solidWidthL;
    p.dx3SolidR = dx * w.solidWidthR;
    p.dy3SolidR = dy * w.solidWidthR;
    p.dx3TotalL = dx * w.totalWidthL;
    p.dy3TotalL = dy * w.totalWidthL;
    p.dx3TotalR = dx * w.totalWidthR;
    p.dy3TotalR = dy * w.totalWidthR;
    p.xMiterPrevL = p.xMiterThisL;
    p.yMiterPrevL = p.yMiterThisL;
    p.xMiterPrevR = p.xMiterThisR;
    p.yMiterPrevR = p.yMiterThisR;
    p.dMiterPrevL = p.dMiterThisL;
    p.dMiterPrevR = p.dMiterThisR;
    p.xMiterThisL = p.xMiterNextL;
    p.yMiterThisL = p.yMiterNextL;
    p.xMiterThisR = p.xMiterNextR;
    p.yMiterThisR = p.yMiterNextR;
    p.dMiterThisL = p.dMiterNextL;
    p.dMiterThisR = p.dMiterNextR;
    p.badMiterPrevL = p.badMiterThisL;
    p.badMiterPrevR = p.badMiterThisR;
    p.badMiterThisL = p.badMiterNextL;
    p.badMiterThisR = p.badMiterNextR;
    CoordType epsilon = (v2.dist + v3.dist) * IntersectionEpsilon;
    bool intersectionFailed = true;
    if(w.rightSideCalc)
    {
        dx = (p.dx1TotalR + p.dx2TotalR) / 2;
        dy = (p.dy1TotalR + p.dy2TotalR) / 2;
        p.dbTotalR = sqrtf(dx * dx + dy * dy);
        p.dbSolidR = p.dbTotalR * w.solidCoeffR;
        p.dbTotalL = p.dbTotalR * w.widthCoeff;
        p.dbSolidL = p.dbTotalL * w.solidCoeffL;
        if(Math2D::Intersection(v1.x + p.dx2TotalR, v1.y + p.dy2TotalR,
                                v2.x + p.dx2TotalR, v2.y + p.dy2TotalR,
                                v2.x + p.dx3TotalR, v2.y + p.dy3TotalR,
                                v3.x + p.dx3TotalR, v3.y + p.dy3TotalR,
                                &p.xMiterNextR, &p.yMiterNextR, epsilon))
        {
            p.dMiterNextR = Math2D::Distance(v2.x, v2.y,
                                             p.xMiterNextR,
                                             p.yMiterNextR);
            p.dMiterNextL = p.dMiterNextR * w.widthCoeff;
            p.xMiterNextL = v2.x - (p.xMiterNextR - v2.x) * w.widthCoeff;
            p.yMiterNextL = v2.y - (p.yMiterNextR - v2.y) * w.widthCoeff;
            intersectionFailed = p.badMiterNextL = p.badMiterNextR = false;
        }
    }
    else
    {
        dx = (p.dx1TotalL + p.dx2TotalL) / 2;
        dy = (p.dy1TotalL + p.dy2TotalL) / 2;
        p.dbTotalL = sqrtf(dx * dx + dy * dy);
        p.dbSolidL = p.dbTotalL * w.solidCoeffL;
        p.dbTotalR = p.dbTotalL * w.widthCoeff;
        p.dbSolidR = p.dbTotalR * w.solidCoeffR;
        if(Math2D::Intersection(v1.x - p.dx2TotalL, v1.y - p.dy2TotalL,
                                v2.x - p.dx2TotalL, v2.y - p.dy2TotalL,
                                v2.x - p.dx3TotalL, v2.y - p.dy3TotalL,
                                v3.x - p.dx3TotalL, v3.y - p.dy3TotalL,
                                &p.xMiterNextL, &p.yMiterNextL, epsilon))
        {
            p.dMiterNextL = Math2D::Distance(v2.x, v2.y, p.xMiterNextL, p.yMiterNextL);
            p.dMiterNextR = p.dMiterNextL * w.widthCoeff;
            p.xMiterNextR = v2.x - (p.xMiterNextL - v2.x) * w.widthCoeff;
            p.yMiterNextR = v2.y - (p.yMiterNextL - v2.y) * w.widthCoeff;
            intersectionFailed = p.badMiterNextL = p.badMiterNextR = false;
        }
    }
    p.rightTurnPrev = p.rightTurnThis;
    p.rightTurnThis = p.rightTurnNext;
    p.rightTurnNext = Math2D::CrossProduct(v1, v2, v3) > 0;
    if(intersectionFailed)
    {
        dx = w.rightSideCalc ? v2.x + p.dx2TotalR : v2.x - p.dx2TotalL;
        dy = w.rightSideCalc ? v2.y + p.dy2TotalR : v2.y - p.dy2TotalL;
        if((Math2D::CrossProduct(v1.x, v1.y, v2.x, v2.y, dx, dy) < 0) ==
           (Math2D::CrossProduct(v2.x, v2.y, v3.x, v3.y, dx, dy) < 0))
        {
            p.xMiterNextL = v2.x - p.dx2TotalL;
            p.yMiterNextL = v2.y - p.dy2TotalL;
            p.dMiterNextL = w.totalLimitL;
            p.xMiterNextR = v2.x + p.dx2TotalR;
            p.yMiterNextR = v2.y + p.dy2TotalR;
            p.dMiterNextR = w.totalLimitR;
            p.badMiterNextL = p.badMiterNextR = false;
        }
        else
        {
            dx = v2.x - (v1.x + v3.x) / 2;
            dy = v2.y - (v1.y + v3.y) / 2;
            if(p.rightTurnNext)
            {
                p.xMiterNextR = v2.x + p.dx2TotalR;
                p.yMiterNextR = v2.y + p.dy2TotalR;
                p.dMiterNextR = w.totalLimitR;
                p.badMiterNextR = true;
                p.xMiterNextL = v2.x + dx * 1024;
                p.yMiterNextL = v2.y + dy * 1024;
                p.dMiterNextL = Math2D::Distance(v2.x, v2.y, p.xMiterNextL, p.yMiterNextL);
                p.badMiterNextL = false;
            }
            else
            {
                p.xMiterNextL = v2.x - p.dx2TotalL;
                p.yMiterNextL = v2.y - p.dy2TotalL;
                p.dMiterNextL = w.totalLimitL;
                p.badMiterNextL = true;
                p.xMiterNextR = v2.x + dx * 1024;
                p.yMiterNextR = v2.y + dy * 1024;
                p.dMiterNextR = Math2D::Distance(v2.x, v2.y, p.xMiterNextR, p.yMiterNextR);
                p.badMiterNextR = false;
            }
        }
    }
    p.overlapPrev = p.overlapThis;
    p.overlapThis = p.rightTurnThis ? p.badMiterThisR : p.badMiterThisL;
    if(!p.overlapThis)
    {
        p.overlapThis = MitersIntersect(p.xMiterThisL, p.yMiterThisL,
                                        p.xMiterThisR, p.yMiterThisR,
                                        p.xMiterNextL, p.yMiterNextL,
                                        p.xMiterNextR, p.yMiterNextR,
                                        epsilon);
    }
    p.xSolidMiterL = v1.x + (p.xMiterThisL - v1.x) * w.solidCoeffL;
    p.ySolidMiterL = v1.y + (p.yMiterThisL - v1.y) * w.solidCoeffL;
    p.xSolidMiterR = v1.x + (p.xMiterThisR - v1.x) * w.solidCoeffR;
    p.ySolidMiterR = v1.y + (p.yMiterThisR - v1.y) * w.solidCoeffR;
    p.dSolidMiterL = p.dMiterThisL * w.solidCoeffL;
    p.dSolidMiterR = p.dMiterThisR * w.solidCoeffR;
}
void StrokerAA::calcInitialJoinParam(const StrokeVertex& v1,
                                     const StrokeVertex& v2,
                                     const WidthsType& w,
                                     JoinParamType& p)
{
    CoordType dx = (v2.y - v1.y) / v1.dist;
    CoordType dy = (v1.x - v2.x) / v1.dist;
    p.dx3SolidL = dx * w.solidWidthL;
    p.dy3SolidL = dy * w.solidWidthL;
    p.dx3SolidR = dx * w.solidWidthR;
    p.dy3SolidR = dy * w.solidWidthR;
    p.dx3TotalL = dx * w.totalWidthL;
    p.dy3TotalL = dy * w.totalWidthL;
    p.dx3TotalR = dx * w.totalWidthR;
    p.dy3TotalR = dy * w.totalWidthR;
    p.xMiterNextL = v1.x - p.dx3TotalL;
    p.yMiterNextL = v1.y - p.dy3TotalL;
    p.xMiterNextR = v1.x + p.dx3TotalR;
    p.yMiterNextR = v1.y + p.dy3TotalR;
    p.dMiterNextL = w.totalWidthL;
    p.dMiterNextR = w.totalWidthR;
    p.badMiterNextL =
    p.badMiterNextR =
    p.rightTurnNext =
    p.overlapThis   = false;
}
void StrokerAA::calcJoin(const StrokeVertex& v1,
                         const StrokeVertex& v2,
                         const StrokeVertex& v3,
                         const WidthsType& w,
                         JoinParamType& p)
{
    calcJoinParam(v1, v2, v3, w, p);
    switch(LineJoin)
    {
    case MiterJoin:
    case MiterBevelJoin:
        calcMiterJoin(v1, w, p, LineJoin);
        break;
    case RoundJoin:
        calcRoundJoin(v1, w, p);
        break;
    case BevelJoin:
        calcBevelJoin(v1, w, p, BevelJoin);
        break;
    }
}
void StrokerAA::FinalizePath(unsigned, unsigned, bool, bool)
{
    if (!Closed)
    {
        Closed = Path.ClosePath();
    }
    SolidL = unsigned(MarkerSolidL);
    SolidR = unsigned(MarkerSolidR);
    TotalL = unsigned(MarkerTotalL);
    TotalR = unsigned(MarkerTotalR);
    WidthsType widths;
    calcWidths(widths);
    JoinParamType joinParam;
    UPInt i;
    if(Closed)
    {
        if(Path.GetVertexCount() > 2)
        {
            calcJoinParam(Path.GetVertex(Path.GetVertexCount() - 2),
                          Path.GetVertex(Path.GetVertexCount() - 1),
                          Path.GetVertex(0),
                          widths, joinParam);
            calcJoinParam(Path.GetVertex(Path.GetVertexCount() - 1),
                          Path.GetVertex(0),
                          Path.GetVertex(1),
                          widths, joinParam);
            UPInt startTri = Triangles.GetSize();
            for(i = 0; i < Path.GetVertexCount(); i++)
            {
                calcJoin(Path.GetVertex    (i),
                         Path.GetVertexNext(i),
                         Path.GetVertexForw(i),
                         widths, joinParam);
            }
            for(i = 0; i < 6 && startTri + i < Triangles.GetSize(); i++)
            {
                TriangleType& tri = Triangles[startTri + i];
                if(tri.v1 == MarkerSolidL) tri.v1 = SolidL;
                if(tri.v1 == MarkerSolidR) tri.v1 = SolidR;
                if(tri.v1 == MarkerTotalL) tri.v1 = TotalL;
                if(tri.v1 == MarkerTotalR) tri.v1 = TotalR;
                if(tri.v2 == MarkerSolidL) tri.v2 = SolidL;
                if(tri.v2 == MarkerSolidR) tri.v2 = SolidR;
                if(tri.v2 == MarkerTotalL) tri.v2 = TotalL;
                if(tri.v2 == MarkerTotalR) tri.v2 = TotalR;
                if(tri.v3 == MarkerSolidL) tri.v3 = SolidL;
                if(tri.v3 == MarkerSolidR) tri.v3 = SolidR;
                if(tri.v3 == MarkerTotalL) tri.v3 = TotalL;
                if(tri.v3 == MarkerTotalR) tri.v3 = TotalR;
            }
        }
    }
    else
    {
        if(Path.GetVertexCount() > 1)
        {
            CoordType avrInc  = (WidthLeft + WidthRight) / 2;
            if(StartLineCap == SquareCap)
            {
                StrokeVertex& v0 = Path.GetVertex(0);
                StrokeVertex& v1 = Path.GetVertex(1);
                v0.x -= (v1.x - v0.x) * avrInc / v0.dist;
                v0.y -= (v1.y - v0.y) * avrInc / v0.dist;
                v0.dist += avrInc;
            }
            if(EndLineCap == SquareCap)
            {
                StrokeVertex& v0 = Path.GetVertex(Path.GetVertexCount() - 2);
                StrokeVertex& v1 = Path.GetVertex(Path.GetVertexCount() - 1);
                v1.x += (v1.x - v0.x) * avrInc / v0.dist;
                v1.y += (v1.y - v0.y) * avrInc / v0.dist;
                v0.dist += avrInc;
            }
            calcCap(Path.GetVertex(0),
                    Path.GetVertex(1),
                    Path.GetVertex(0).dist,
                    widths,
                    false);
            if(Path.GetVertexCount() > 2)
            {
                calcInitialJoinParam(Path.GetVertex(0),
                                     Path.GetVertex(1),
                                     widths, joinParam);
                calcJoinParam(Path.GetVertex(0),
                              Path.GetVertex(1),
                              Path.GetVertex(2),
                              widths, joinParam);
                UPInt end = Path.GetVertexCount() - 2;
                for(i = 1; i < end; i++)
                {
                    calcJoin(Path.GetVertex(i),
                             Path.GetVertex(i+1),
                             Path.GetVertex(i+2),
                             widths, joinParam);
                }
                const StrokeVertex& v0 = Path.GetVertex(end);
                const StrokeVertex& v1 = Path.GetVertex(end + 1);
                      StrokeVertex  vLast;
                vLast.x    = 2*v1.x - v0.x;
                vLast.y    = 2*v1.y - v0.y;
                vLast.dist = v0.dist;
                calcJoin(Path.GetVertex(i),
                         Path.GetVertex(i+1),
                         vLast,
                         widths, joinParam);
            }
            calcButtJoin(Path.GetVertex(Path.GetVertexCount() - 2),
                         Path.GetVertex(Path.GetVertexCount() - 1),
                         Path.GetVertex(Path.GetVertexCount() - 2).dist,
                         widths);
            calcCap(Path.GetVertex(Path.GetVertexCount() - 1),
                    Path.GetVertex(Path.GetVertexCount() - 2),
                    Path.GetVertex(Path.GetVertexCount() - 2).dist,
                    widths,
                    true);
        }
    }
    Path.Clear();
    Closed = false;
}
}}
}   // namespace ns_Scaleform_Render_StrokerAA_FinalizePath

// @f4 0x14238a580  Scaleform/render/Render_StrokerAA.h:94
struct Scaleform_Render_StrokerAA_GetLastX_Entry
{
    float    value;
    uint32_t unk04[2];
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct Scaleform_Render_StrokerAA_GetLastX_Deque
{
    float Scaleform_Render_StrokerAA_GetLastX() const;

    uint8_t          unk00[0x48];
    uint64_t         count; // 0x48
    uint8_t          unkPad[0x10];
    Scaleform_Render_StrokerAA_GetLastX_Entry**   map;   // 0x60
};

float Scaleform_Render_StrokerAA_GetLastX_Deque::Scaleform_Render_StrokerAA_GetLastX() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}

// @f4 0x14238a5b0  Scaleform/render/Render_StrokerAA.h:95
struct Scaleform_Render_StrokerAA_GetLastY_Entry
{
    float    first;
    float    value; // 0x04
    uint32_t unk08[1];
};

// Reasoned: a deque of 16-entry blocks; the value (+4) of the last entry.
struct Scaleform_Render_StrokerAA_GetLastY_Deque
{
    float Scaleform_Render_StrokerAA_GetLastY() const;

    uint8_t          unk00[0x48];
    uint64_t         count; // 0x48
    uint8_t          unkPad[0x10];
    Scaleform_Render_StrokerAA_GetLastY_Entry**  map;   // 0x60
};

float Scaleform_Render_StrokerAA_GetLastY_Deque::Scaleform_Render_StrokerAA_GetLastY() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}

// @f4 0x14238a5e0  Scaleform/render/Render_StrokerAA.cpp:1479
namespace ns_Scaleform_Render_StrokerAA_GetMesh {
struct Arg2;
struct Object;

#pragma pack(push, 1)
struct Arg2
{
	unsigned int u0;
	unsigned __int64 u4;
	unsigned __int64 uc;
	unsigned int u14;
	unsigned int u18;
};
#pragma pack(pop)

struct Object
{
	char pad00[0x70];
	unsigned int u70;
};

void Scaleform_Render_StrokerAA_GetMesh(Object* apThis, void*, Arg2* mesh)
{
	mesh->u4 = 1;
	mesh->u0 = 0;
	mesh->uc = 0;
	mesh->u14 = 0;
	unsigned int u702 = apThis->u70;
	mesh->u18 = u702;
}
}   // namespace ns_Scaleform_Render_StrokerAA_GetMesh

// @f4 0x14238a600  Scaleform/render/Render_StrokerAA.h:106
namespace ns_Scaleform_Render_StrokerAA_GetMeshCount {
struct StrokerAA {
    char m_pad_0x0[0x98];
    void* m_value;
};

#ifdef __clang__
// TessBase reads a full unsigned count. A bool return only defines AL.
unsigned Scaleform_Render_StrokerAA_GetMeshCount(StrokerAA*) __asm__("?Scaleform_Render_StrokerAA_GetMeshCount@ns_Scaleform_Render_StrokerAA_GetMeshCount@@YA_NPEAUStrokerAA@1@@Z");
unsigned Scaleform_Render_StrokerAA_GetMeshCount(StrokerAA* self) { return self->m_value != 0; }
#else
bool Scaleform_Render_StrokerAA_GetMeshCount(StrokerAA* self) { return self->m_value != 0; }
#endif
}   // namespace ns_Scaleform_Render_StrokerAA_GetMeshCount

// @f4 0x14238a610  Scaleform/render/Render_StrokerAA.h:108
namespace ns_Scaleform_Render_StrokerAA_GetMeshTriangleCount {
struct StrokerAA {
    char m_pad[0x98];
    int m_value;
};

int Scaleform_Render_StrokerAA_GetMeshTriangleCount(StrokerAA* self) { return self->m_value; }
}   // namespace ns_Scaleform_Render_StrokerAA_GetMeshTriangleCount

// @f4 0x14238a620  Scaleform/render/Render_StrokerAA.h:107
namespace ns_Scaleform_Render_StrokerAA_GetMeshVertexCount {
struct StrokerAA
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
};
int Scaleform_Render_StrokerAA_GetMeshVertexCount(const StrokerAA* record)
{
    return record->unk70;
}
}   // namespace ns_Scaleform_Render_StrokerAA_GetMeshVertexCount

// @f4 0x14238a630  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_StrokerAA_TriangleType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_StrokerAA_TriangleType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_StrokerAA_TriangleType

// @f4 0x14238a640  Scaleform/render/render_containers.h:220
namespace ns_Scaleform_Render_ArrayPaged_GetSize_StrokerAA_VertexType {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_Render_ArrayPaged_GetSize_StrokerAA_VertexType(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_GetSize_StrokerAA_VertexType

// @f4 0x14238a650  Scaleform/render/Render_StrokerAA.cpp:1510
namespace ns_Scaleform_Render_StrokerAA_GetTrianglesI16 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp, StrokerAA::GetTrianglesI16
// src: PC_PDB_2019 0x14238a650
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Scaleform {
namespace Render {

class LinearHeap;

struct TriangleType { unsigned v1, v2, v3; };

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    typedef T ValueType;
    ArrayPaged(LinearHeap* heap) :
        pHeap(heap), Size(0), NumPages(0), MaxPages(0), Pages(0) {}
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

class StrokerAA
{
public:
    virtual ~StrokerAA() {}
    virtual void GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const;
private:
    char                                  pad0[136];
    ArrayPaged<TriangleType, 4, 16>       Triangles;
};

void StrokerAA::GetTrianglesI16(unsigned, UInt16* idx, unsigned start, unsigned num) const
{
    for(unsigned j = 0; j < num; ++j)
    {
        const TriangleType& t = Triangles[start+j];
        *idx++ = (UInt16)t.v1;
        *idx++ = (UInt16)t.v2;
        *idx++ = (UInt16)t.v3;
    }
}

}
}
}   // namespace ns_Scaleform_Render_StrokerAA_GetTrianglesI16

// @f4 0x14238a6d0  Scaleform/render/Render_StrokerAA.h:105
namespace ns_Scaleform_Render_StrokerAA_GetVertexCount {
struct StrokerAA
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int WidthLeft;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
};
int Scaleform_Render_StrokerAA_GetVertexCount(const StrokerAA* record)
{
    return record->unk70;
}
}   // namespace ns_Scaleform_Render_StrokerAA_GetVertexCount

// @f4 0x14238a6e0  Scaleform/render/Render_Stroker.h:119
namespace ns_Scaleform_Render_StrokePath_GetVertexForw {
struct StrokePath
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint8_t unknown010[0x10];
    uint32_t** buckets;
    uint32_t* GetVertexForw(uint64_t index);
};

uint32_t* StrokePath::GetVertexForw(uint64_t i)
{
    uint64_t count = this->count;
    i += 2;
    if (i >= count)
        i -= count;
    uint64_t bucket = i >> 4;
    return &buckets[bucket][(i & 0xf) * 3];
}
}   // namespace ns_Scaleform_Render_StrokePath_GetVertexForw

// @f4 0x14238a710  Scaleform/render/Render_StrokerAA.cpp:1491
namespace ns_Scaleform_Render_StrokerAA_GetVertices {
namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class LinearHeap;

struct TessMesh {
    uint32_t MeshIdx;
    uint32_t Style1;
    uint32_t Style2;
    uint32_t Flags1;
    uint32_t Flags2;
    uint32_t StartVertex;
    uint32_t VertexCount;
};

struct TessVertex {
    float x;
    float y;
    uint32_t Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

template <typename T, int PageSh, int PtrPoolInc>
class ArrayPaged {
public:
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
};

class StrokerAA : public TessBase {
public:
    struct VertexType {
        float x;
        float y;
        uint16_t style;
        uint16_t alpha;
    };

    uint8_t unk08[0x60];
    ArrayPaged<VertexType, 4, 16> Vertices;

    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

// src: PC_PDB_2019 0x14238a710
uint32_t StrokerAA::GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const {
    uint32_t n = 0;
    for (; n < num; ++n) {
        if (mesh->StartVertex >= Vertices.GetSize()) {
            break;
        }
        const VertexType& v = Vertices[mesh->StartVertex];
        vertices->x = v.x;
        vertices->y = v.y;
        vertices->Idx = 0;
        vertices->Styles[0] = v.style;
        vertices->Styles[1] = 0;
        vertices->Flags = v.alpha ? 2 : 0;
        ++vertices;
        ++mesh->StartVertex;
    }
    return n;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_StrokerAA_GetVertices

// @f4 0x14238a9a0  Scaleform/render/Render_StrokerAA.cpp:986
namespace ns_Scaleform_Render_StrokerAA_MitersIntersect {
// src: PC_PDB_2019 0x14238a9a0

namespace Scaleform {
namespace Render {

class StrokerAA {
public:
    static bool MitersIntersect(float ax, float ay, float bx, float by,
                                float cx, float cy, float dx, float dy, float epsilon);
};

bool StrokerAA::MitersIntersect(float ax, float ay, float bx, float by,
                                float cx, float cy, float dx, float dy, float epsilon)
{
    float vx = bx - ax;
    float vy = by - ay;
    float wy = dy - cy;
    float wx = dx - cx;

    float denom = wy * vx - wx * vy;
    if (epsilon > fabsf(denom))
        return true;

    float px = ax - cx;
    float py = ay - cy;

    float t = (py * wx - px * wy) / denom;
    float s = (py * vx - px * vy) / denom;

    return t >= 0.0f && t <= 1.0f && s >= 0.0f && s <= 1.0f;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_StrokerAA_MitersIntersect

// @f4 0x14238aab0  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_StrokerAA_TriangleType {
struct TriangleType
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    TriangleType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_StrokerAA_TriangleType(Container* container, uint64_t index);

void Scaleform_Render_ArrayPaged_PushBack_StrokerAA_TriangleType(Container* container, TriangleType* val)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_StrokerAA_TriangleType(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    TriangleType* block = container->blocks[index];
    TriangleType* dest = &block[slot];
    dest->unknown000 = val->unknown000;
    dest->unknown004 = val->unknown004;
    dest->unknown008 = val->unknown008;
    ++container->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_StrokerAA_TriangleType

// @f4 0x14238ab20  Scaleform/render/render_containers.h:204
namespace ns_Scaleform_Render_ArrayPaged_PushBack_StrokerAA_VertexType {
struct VertexType
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    VertexType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_StrokerAA_VertexType(Container* container, uint64_t index);

void Scaleform_Render_ArrayPaged_PushBack_StrokerAA_VertexType(Container* container, VertexType* val)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_StrokerAA_VertexType(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    VertexType* block = container->blocks[index];
    VertexType* dest = &block[slot];
    dest->unknown000 = val->unknown000;
    dest->unknown004 = val->unknown004;
    dest->unknown008 = val->unknown008;
    ++container->count;
}
}   // namespace ns_Scaleform_Render_ArrayPaged_PushBack_StrokerAA_VertexType

// @f4 0x14238ab90  Scaleform/render/Render_StrokerAA.cpp:67
// src: REASONED copies the observed fields in order.
void CopyDword4To30AndCTo34(uint32_t* dest, const uint32_t* src) {
    dest[12] = src[1];
    dest[13] = src[3];
}

// @f4 0x14238aba0  Scaleform/render/Render_StrokerAA.cpp:1444
namespace ns_Scaleform_Render_StrokerAA_StretchTo {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp, StrokerAA::StretchTo
// src: PC_PDB_2019 0x14238aba0

namespace Scaleform { namespace Render {

typedef float CoordType;
typedef size_t UPInt;

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    Matrix2x4() { M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
                  M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0; }
    inline Matrix2x4(const Matrix2x4& m);

    void SetInverse(const Matrix2x4& m);
    Matrix2x4& SetParlToParl(const T* src, const T* dst);

    inline Matrix2x4& SetRectToRect(T srcX1, T srcY1, T srcX2, T srcY2,
                                    T dstX1, T dstY1, T dstX2, T dstY2)
    {
        T src[6];
        T dst[6];
        src[0] = srcX1; src[1] = srcY1;
        src[2] = srcX2; src[3] = srcY1;
        src[4] = srcX2; src[5] = srcY2;
        dst[0] = dstX1; dst[1] = dstY1;
        dst[2] = dstX2; dst[3] = dstY1;
        dst[4] = dstX2; dst[5] = dstY2;
        return SetParlToParl(src, dst);
    }
    inline Matrix2x4& Invert()
    {
        SetInverse(Matrix2x4<T>(*this));
        return *this;
    }
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};

template<class T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4& m)
{
    M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
}

typedef Matrix2x4<float> Matrix2F;

class LinearHeap;

template<class T, int SHIFT, int PTRS>
class ArrayPaged
{
public:
    enum { PageSize = 1 << SHIFT, Mask = PageSize - 1 };
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i)
    {
        return Pages[i >> SHIFT][i & Mask];
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

class TessBase
{
public:
    virtual ~TessBase() {}
    virtual void Dummy1() {}
    virtual void Dummy2() {}
    virtual void Dummy3() {}
    virtual void Dummy4() {}
    virtual void Dummy5() {}
    virtual void Dummy6() {}
    virtual void Dummy7() {}
    virtual void Dummy8() {}
    virtual void Dummy9() {}
    virtual void Dummy10() {}
    virtual void Dummy11() {}
    virtual void Dummy12() {}
    virtual void Dummy13() {}
    virtual void Dummy14() {}
    virtual void Dummy15() {}
    virtual Matrix2F StretchTo(float x1, float y1, float x2, float y2) = 0;
};

class StrokerAA : public TessBase
{
public:
    struct VertexType
    {
        CoordType x, y;
        unsigned  style;
    };
    virtual Matrix2F StretchTo(float x1, float y1, float x2, float y2);

    char pad0[0x68 - 8];
    ArrayPaged<VertexType, 4, 16> Vertices;
    char pad1[0xc8 - 0x68 - 40];
    CoordType MinX, MinY, MaxX, MaxY;
};

static const CoordType MinCoord = -1e30f;
static const CoordType MaxCoord =  1e30f;

Matrix2F StrokerAA::StretchTo(float x1, float y1, float x2, float y2)
{
    Matrix2F m;
    UPInt i;
    if (MinX >= MaxX || MinY >= MaxY)
    {
        MinX = MaxCoord;
        MinY = MaxCoord;
        MaxX = MinCoord;
        MaxY = MinCoord;
        for (i = 0; i < Vertices.GetSize(); ++i)
        {
            VertexType v = Vertices[i];
            if (v.x < MinX) MinX = v.x;
            if (v.y < MinY) MinY = v.y;
            if (v.x > MaxX) MaxX = v.x;
            if (v.y > MaxY) MaxY = v.y;
        }
    }
    if (MinX < MaxX && MinY < MaxY)
    {
        m.SetRectToRect(MinX, MinY, MaxX, MaxY, x1, y1, x2, y2);
        for (i = 0; i < Vertices.GetSize(); ++i)
        {
            VertexType& v = Vertices[i];
            m.Transform(&v.x, &v.y);
        }
        m.Invert();
    }
    return m;
}

}}
}   // namespace ns_Scaleform_Render_StrokerAA_StretchTo

// @f4 0x14238ae70  Scaleform/render/Render_StrokerAA.cpp:1424
namespace ns_Scaleform_Render_StrokerAA_Transform {
namespace Scaleform
{
namespace Render
{

// src: PDB 1.10.155
template <class T, int S, int N>
class ArrayPaged
{
public:
    enum
    {
        PageShift = S,
        PageSize = 1 << S,
        PageMask = PageSize - 1
    };

    unsigned __int64 GetSize() const { return Size; }

    T& operator[](unsigned __int64 i) { return Pages[i >> PageShift][i & PageMask]; }

    void* pHeap;
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 MaxPages;
    T** Pages;
};

// src: PDB 1.10.155
template <class T>
class Matrix2x4
{
public:
    void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }

    T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;

const float MaxCoord = 1.0e30f;     // src: PDB 1.10.155
const float MinCoord = -1.0e30f;    // src: PDB 1.10.155

// src: PDB 1.10.155
class StrokerAA
{
public:
    struct VertexType
    {
        float x;
        float y;
        unsigned __int16 style;
        unsigned __int16 alpha;
    };

    struct TriangleType
    {
        unsigned int v1;
        unsigned int v2;
        unsigned int v3;
    };

    char Unknown_00[0x68];              // TessBase, StrokerTypes and the stroke settings
    ArrayPaged<VertexType, 4, 16> Vertices;
    ArrayPaged<TriangleType, 4, 16> Triangles;
    unsigned int SolidL;
    unsigned int SolidR;
    unsigned int TotalL;
    unsigned int TotalR;
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
};

} // namespace Render
} // namespace Scaleform

// Scaleform::Render::StrokerAA::Transform  // src: PDB 1.10.155
void Scaleform_Render_StrokerAA_Transform(Scaleform::Render::StrokerAA* stroker,
                   const Scaleform::Render::Matrix2F& m)
{
    unsigned __int64 i;
    stroker->MinX = Scaleform::Render::MaxCoord;
    stroker->MinY = Scaleform::Render::MaxCoord;
    stroker->MaxX = Scaleform::Render::MinCoord;
    stroker->MaxY = Scaleform::Render::MinCoord;
    for (i = 0; i < stroker->Vertices.GetSize(); ++i)
    {
        Scaleform::Render::StrokerAA::VertexType& v = stroker->Vertices[i];
        m.Transform(&v.x, &v.y);
        if (v.x < stroker->MinX)
            stroker->MinX = v.x;
        if (v.y < stroker->MinY)
            stroker->MinY = v.y;
        if (v.x > stroker->MaxX)
            stroker->MaxX = v.x;
        if (v.y > stroker->MaxY)
            stroker->MaxY = v.y;
    }
}
}   // namespace ns_Scaleform_Render_StrokerAA_Transform

// @f4 0x14238afa0  Scaleform/render/Render_StrokerAA.h:224
namespace ns_Scaleform_Render_StrokerAA_addTriangle {
// One 12-byte record stored in the chunked table.  src: reasoned name
struct TriangleType
{
    uint32_t field0;   // +0x00
    uint32_t field4;   // +0x04
    uint32_t field8;   // +0x08

    TriangleType(uint32_t a, uint32_t b, uint32_t c) : field0(a), field4(b), field8(c) {}
};

// The chunked store: a 64-bit count at +8, capacity at +0x10 and the chunk
// pointer array at +0x20.  src: reasoned name
struct Table
{
    uint8_t  pad000[8];
    uint64_t count;      // +0x08
    uint64_t capacity;   // +0x10
    uint8_t  pad018[8];
    TriangleType**  chunks;     // +0x20
};

// The object owning the table at +0x90.  src: reasoned name
struct StrokerAA
{
    uint8_t pad000[0x90];
    Table   table;   // +0x90
    void addTriangle(uint32_t v1, uint32_t v2, uint32_t v3);
};

extern "C" void Scaleform_Render_ArrayPaged_allocPage_StrokerAA_TriangleType(Table* table, uint64_t index);

// Appends one 12-byte record to the chunked store.  src: reasoned name
void StrokerAA::addTriangle(uint32_t v1, uint32_t v2, uint32_t v3)
{
    Table* table = &this->table;

    uint64_t index = table->count >> 4;
    if (index >= table->capacity)
        Scaleform_Render_ArrayPaged_allocPage_StrokerAA_TriangleType(table, index);

    TriangleType* entry = &table->chunks[index][table->count & 0xf];
    *entry = TriangleType(v1, v2, v3);
    ++table->count;
}
}   // namespace ns_Scaleform_Render_StrokerAA_addTriangle

// @f4 0x14238b020  Scaleform/render/Render_StrokerAA.h:218
namespace ns_Scaleform_Render_StrokerAA_addVertex {
namespace Scaleform { namespace Render {

struct TessBase { char pad00[8]; };
struct StrokerTypes {};

template <class T, unsigned S, unsigned PageSize>
class ArrayPaged
{
public:
    void PushBack(const T& val)
    {
        size_t pageIdx = Size >> 4;
        if (pageIdx >= NumPages)
            allocPage(pageIdx);
        Pages[pageIdx][Size & 15] = val;
        ++Size;
    }
    size_t GetSize() const { return Size; }

private:
    void allocPage(size_t pageIdx);

    size_t MaxPages;        // 0x00
    size_t Size;            // 0x08
    size_t NumPages;        // 0x10
    size_t Reserved;        // 0x18
    T** Pages;              // 0x20
};

class StrokerAA : public TessBase
{
public:
    struct VertexType
    {
        float x, y;
        unsigned short style, alpha;
    };

    unsigned int addVertex(float x, float y, unsigned int style, unsigned int alpha);

    char pad08[0x68 - 8 - 0x8 + 0x8];
    ArrayPaged<VertexType, 4, 16> Vertices;     // 0x68
    char pad90[216 - 0x68 - 40];
};

// src: PC_PDB_2019 0x14238b020
unsigned int StrokerAA::addVertex(float x, float y, unsigned int style, unsigned int alpha)
{
    VertexType v;
    v.x = x;
    v.y = y;
    v.style = (unsigned short)style;
    v.alpha = (unsigned short)alpha;
    Vertices.PushBack(v);
    return (unsigned int)Vertices.GetSize() - 1;
}


}}
}   // namespace ns_Scaleform_Render_StrokerAA_addVertex

// @f4 0x14238b0c0  Scaleform/render/render_containers.h:250
namespace ns_Scaleform_Render_ArrayPaged_allocPage_StrokerAA_TriangleType {
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0(uintptr_t* fields, size_t nb) {
    if (nb >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[nb] = entry;
    ++fields[2];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_allocPage_StrokerAA_TriangleType

// @f4 0x14238b160  Scaleform/render/render_containers.h:250
extern void* Scaleform_Render_LinearHeap_Alloc(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = Scaleform_Render_LinearHeap_Alloc(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}

// @f4 0x14238b200  Scaleform/render/Render_StrokerAA.cpp:501
namespace ns_Scaleform_Render_StrokerAA_calcBevelJoin {
struct StrokeVertex { float x, y; };
struct WidthsType {
    float solidWidth[2], totalWidth;
    float aaWidth[2], totalAA, halfWidth;
    float ratio[2], solidLimit[2], aaLimit[2];
    bool solid[2], fringe[2], separateStyles;
};
struct EdgeOffsets { StrokeVertex solid, fringe, nextSolid, nextFringe; StrokeVertex edge; StrokeVertex normal; };
struct JoinParamType {
    EdgeOffsets side[2];
    float solidDistance[4], cornerState[6];
    StrokeVertex fringePoint[2]; float fringeLength[2]; StrokeVertex construction[3];
    StrokeVertex solidPoint[2]; float solidLength[2]; unsigned short joinState;
    bool cornerFlags[5], leftTurn, transition, splitStart, splitEnd;
};
struct StrokerAA {
    void* pathState[3]; unsigned style[2]; float strokeState[4]; float tolerance;
    unsigned char tessellationState[0x84]; unsigned solidVertex[2], fringeVertex[2];
    void calcBevelJoin(const StrokeVertex* vertex, const WidthsType* widths, const JoinParamType* join, int mode);
};
unsigned Scaleform_Render_StrokerAA_addVertex(StrokerAA*, float, float, unsigned, unsigned);
void Scaleform_Render_StrokerAA_addTriangle(StrokerAA*, unsigned, unsigned, unsigned);
static inline float Interpolate(float start, float end, float factor) {
    return (end - start) * factor + start;
}
static inline float Span(float end, float start) {
    float delta = end - start;
    return delta == 0.0f ? 1.0f : delta;
}
// Builds the solid and antialiased triangles of a stroke join.
// src: reasoned from mirrored edge offsets and triangle winding
void StrokerAA::calcBevelJoin(const StrokeVertex* v1, const WidthsType* w, const JoinParamType* p, int lineJoin) {
    float coreFactor = 0.0f, fringeFactor = 0.0f;
    bool split = p->splitStart | p->splitEnd;
    if (p->leftTurn) {
        float edgeX, edgeY;
        if (split) {
            edgeX = (p->side[1].fringe.x + v1->x);
            edgeY = (p->side[1].fringe.y + v1->y);
        } else {
            edgeX = p->fringePoint[1].x;
            edgeY = p->fringePoint[1].y;
        }
        float solidX = Interpolate(v1->x, edgeX, w->ratio[1]);
        float solidY = Interpolate(v1->y, edgeY, w->ratio[1]);
        unsigned core;
        if (lineJoin == Scaleform::Render::StrokerTypes::MiterJoin) {
            float inner = p->solidDistance[0];
            float span = Span(p->solidLength[0], inner);
            float excess = w->aaLimit[0] - inner - w->aaWidth[0] + w->solidWidth[0];
            if (excess > span) excess = span;
            coreFactor = (w->solidLimit[0] - inner + excess) / (2 * span);
            float fringe = p->solidDistance[1];
            float fringeSpan = p->fringeLength[0] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (w->solidLimit[0] - fringe + w->aaWidth[0] - w->solidWidth[0] +
                (w->aaLimit[0] - fringe)) / (2 * fringeSpan);
            float startX = (v1->x - p->side[0].solid.x);
            float startY = (v1->y - p->side[0].solid.y);
            core = Scaleform_Render_StrokerAA_addVertex(this,
                Interpolate(startX, p->solidPoint[0].x, coreFactor),
                Interpolate(startY, p->solidPoint[0].y, coreFactor), style[0], 1);
        } else {
            core = Scaleform_Render_StrokerAA_addVertex(this,
                (v1->x - p->side[0].solid.x),
                (v1->y - p->side[0].solid.y), style[0], 1);
            float fringe = p->solidDistance[1];
            float fringeSpan = p->fringeLength[0] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (p->solidDistance[0] + w->aaWidth[0] - w->solidWidth[0] - fringe) /
                fringeSpan;
        }
        unsigned fringe;
        if (w->fringe[0]) {
            float startX = (v1->x - p->side[0].fringe.x);
            float startY = (v1->y - p->side[0].fringe.y);
            fringe = Scaleform_Render_StrokerAA_addVertex(this,
                Interpolate(startX, p->fringePoint[0].x, fringeFactor),
                Interpolate(startY, p->fringePoint[0].y, fringeFactor), style[0], 0);
        } else {
            fringe = core;
        }
        unsigned opposite = w->separateStyles ? Scaleform_Render_StrokerAA_addVertex(this, solidX, solidY, style[1], 1) : core;
        unsigned oppositeFringe = w->fringe[1] ? Scaleform_Render_StrokerAA_addVertex(this,
            edgeX, edgeY, style[1], 0) : opposite;
        if (w->solid[0] || w->solid[1]) {
            Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[0], opposite, core);
            Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[0], solidVertex[1], opposite);
        }
        if (w->fringe[0]) {
            Scaleform_Render_StrokerAA_addTriangle(this, fringeVertex[0], solidVertex[0], core);
            Scaleform_Render_StrokerAA_addTriangle(this, fringeVertex[0], core, fringe);
        }
        if (w->fringe[1]) {
            Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[1], oppositeFringe, opposite);
            Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[1], fringeVertex[1], oppositeFringe);
        }
        solidVertex[0] = core;
        solidVertex[1] = opposite;
        fringeVertex[1] = oppositeFringe;
        fringeVertex[0] = fringe;
        if (split) {
            solidVertex[1] = Scaleform_Render_StrokerAA_addVertex(this,
                (p->side[1].nextSolid.x + v1->x), (p->side[1].nextSolid.y + v1->y), style[1], 1);
            fringeVertex[1] = w->fringe[1] ? Scaleform_Render_StrokerAA_addVertex(this,
                (p->side[1].nextFringe.x + v1->x), (p->side[1].nextFringe.y + v1->y), style[1], 0) : opposite;
        }
        if (w->aaWidth[0] - p->solidDistance[1] > tolerance * 0.25f * 0.25f) {
            if (w->separateStyles) {
                if (lineJoin == Scaleform::Render::StrokerTypes::MiterJoin) {
                    float startX = (v1->x - p->side[0].nextSolid.x);
                    float startY = (v1->y - p->side[0].nextSolid.y);
                    core = Scaleform_Render_StrokerAA_addVertex(this,
                        Interpolate(startX, p->solidPoint[0].x, coreFactor),
                        Interpolate(startY, p->solidPoint[0].y, coreFactor), style[0], 1);
                } else {
                    core = Scaleform_Render_StrokerAA_addVertex(this,
                        (v1->x - p->side[0].nextSolid.x), (v1->y - p->side[0].nextSolid.y), style[0], 1);
                }
            }
            if (w->fringe[0]) {
                float startX = (v1->x - p->side[0].nextFringe.x);
                float startY = (v1->y - p->side[0].nextFringe.y);
                fringe = Scaleform_Render_StrokerAA_addVertex(this,
                    Interpolate(startX, p->fringePoint[0].x, fringeFactor),
                    Interpolate(startY, p->fringePoint[0].y, fringeFactor), style[0], 0);
            } else {
                fringe = core;
            }
            if (w->solid[0]) Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[1], core, solidVertex[0]);
            if (w->fringe[0]) {
                Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[0], core, fringeVertex[0]);
                Scaleform_Render_StrokerAA_addTriangle(this, fringeVertex[0], core, fringe);
            }
            solidVertex[0] = core;
            fringeVertex[0] = fringe;
        }
    } else {
        float edgeX, edgeY;
        if (split) {
            edgeX = (v1->x - p->side[0].fringe.x);
            edgeY = (v1->y - p->side[0].fringe.y);
        } else {
            edgeX = p->fringePoint[0].x;
            edgeY = p->fringePoint[0].y;
        }
        float solidX = Interpolate(v1->x, edgeX, w->ratio[0]);
        float solidY = Interpolate(v1->y, edgeY, w->ratio[0]);
        unsigned core;
        if (lineJoin == Scaleform::Render::StrokerTypes::MiterJoin) {
            float inner = p->solidDistance[2];
            float span = Span(p->solidLength[1], inner);
            float excess = w->aaLimit[1] - inner - w->aaWidth[1] + w->solidWidth[1];
            if (excess > span) excess = span;
            coreFactor = (w->solidLimit[1] - inner + excess) / (2 * span);
            float fringe = p->solidDistance[3];
            float fringeSpan = p->fringeLength[1] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (w->solidLimit[1] - fringe + w->aaWidth[1] - w->solidWidth[1] +
                (w->aaLimit[1] - fringe)) / (2 * fringeSpan);
            float startX = (p->side[1].solid.x + v1->x);
            float startY = (p->side[1].solid.y + v1->y);
            core = Scaleform_Render_StrokerAA_addVertex(this,
                Interpolate(startX, p->solidPoint[1].x, coreFactor),
                Interpolate(startY, p->solidPoint[1].y, coreFactor), style[1], 1);
        } else {
            core = Scaleform_Render_StrokerAA_addVertex(this,
                (p->side[1].solid.x + v1->x),
                (p->side[1].solid.y + v1->y), style[1], 1);
            float fringe = p->solidDistance[3];
            float fringeSpan = p->fringeLength[1] - fringe;
            if (fringeSpan == 0.0f) fringeSpan = 1.0f;
            fringeFactor = (p->solidDistance[2] + w->aaWidth[1] - w->solidWidth[1] - fringe) /
                fringeSpan;
        }
        unsigned fringe;
        if (w->fringe[1]) {
            float startX = (p->side[1].fringe.x + v1->x);
            float startY = (p->side[1].fringe.y + v1->y);
            fringe = Scaleform_Render_StrokerAA_addVertex(this,
                Interpolate(startX, p->fringePoint[1].x, fringeFactor),
                Interpolate(startY, p->fringePoint[1].y, fringeFactor), style[1], 0);
        } else {
            fringe = core;
        }
        unsigned opposite = w->separateStyles ? Scaleform_Render_StrokerAA_addVertex(this, solidX, solidY, style[0], 1) : core;
        unsigned oppositeFringe = w->fringe[0] ? Scaleform_Render_StrokerAA_addVertex(this,
            edgeX, edgeY, style[0], 0) : opposite;
        if (w->solid[0] || w->solid[1]) {
            Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[1], core, opposite);
            Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[1], opposite, solidVertex[0]);
        }
        if (w->fringe[1]) {
            Scaleform_Render_StrokerAA_addTriangle(this, fringeVertex[1], core, solidVertex[1]);
            Scaleform_Render_StrokerAA_addTriangle(this, fringeVertex[1], fringe, core);
        }
        if (w->fringe[0]) {
            Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[0], opposite, oppositeFringe);
            Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[0], oppositeFringe, fringeVertex[0]);
        }
        solidVertex[0] = opposite;
        fringeVertex[0] = oppositeFringe;
        solidVertex[1] = core;
        fringeVertex[1] = fringe;
        if (split) {
            solidVertex[0] = Scaleform_Render_StrokerAA_addVertex(this,
                (v1->x - p->side[0].nextSolid.x), (v1->y - p->side[0].nextSolid.y), style[0], 1);
            fringeVertex[0] = w->fringe[0] ? Scaleform_Render_StrokerAA_addVertex(this,
                (v1->x - p->side[0].nextFringe.x), (v1->y - p->side[0].nextFringe.y), style[0], 0) : opposite;
        }
        if (w->aaWidth[1] - p->solidDistance[3] > tolerance * 0.25f * 0.25f) {
            if (w->separateStyles) {
                if (lineJoin == Scaleform::Render::StrokerTypes::MiterJoin) {
                    float startX = (p->side[1].nextSolid.x + v1->x);
                    float startY = (p->side[1].nextSolid.y + v1->y);
                    core = Scaleform_Render_StrokerAA_addVertex(this,
                        Interpolate(startX, p->solidPoint[1].x, coreFactor),
                        Interpolate(startY, p->solidPoint[1].y, coreFactor), style[1], 1);
                } else {
                    core = Scaleform_Render_StrokerAA_addVertex(this,
                        (p->side[1].nextSolid.x + v1->x), (p->side[1].nextSolid.y + v1->y), style[1], 1);
                }
            }
            if (w->fringe[1]) {
                float startX = (p->side[1].nextFringe.x + v1->x);
                float startY = (p->side[1].nextFringe.y + v1->y);
                fringe = Scaleform_Render_StrokerAA_addVertex(this,
                    Interpolate(startX, p->fringePoint[1].x, fringeFactor),
                    Interpolate(startY, p->fringePoint[1].y, fringeFactor), style[1], 0);
            } else {
                fringe = core;
            }
            if (w->solid[1]) Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[0], solidVertex[1], core);
            if (w->fringe[1]) {
                Scaleform_Render_StrokerAA_addTriangle(this, solidVertex[1], fringeVertex[1], core);
                Scaleform_Render_StrokerAA_addTriangle(this, fringeVertex[1], fringe, core);
            }
            solidVertex[1] = core;
            fringeVertex[1] = fringe;
        }
    }
}
}   // namespace ns_Scaleform_Render_StrokerAA_calcBevelJoin

// @f4 0x14238bcc0  Scaleform/render/Render_StrokerAA.cpp:87
namespace ns_Scaleform_Render_StrokerAA_calcButtCap {
namespace Scaleform {
namespace Render {

// src: PDB 1.10.155
struct StrokeVertex
{
    float x;
    float y;
    float dist;
};

// src: PDB 1.10.155
struct WidthsType
{
    float solidWidthL;
    float solidWidthR;
    float solidWidth;
    float totalWidthL;
    float totalWidthR;
    float totalWidth;
    float widthCoeff;
    float solidCoeffL;
    float solidCoeffR;
    float solidLimitL;
    float solidLimitR;
    float totalLimitL;
    float totalLimitR;
    bool solidFlagL;
    bool solidFlagR;
    bool aaFlagL;
    bool aaFlagR;
    bool solidFlag;
    bool rightSideCalc;
};

// src: PDB 1.10.155
class StrokerAA
{
public:
    char unknown00[0x18];
    unsigned int StyleLeft;
    unsigned int StyleRight;
    char unknown20[0x98];
    unsigned int SolidL;
    unsigned int SolidR;
    unsigned int TotalL;
    unsigned int TotalR;

    void calcButtCap(const StrokeVertex& v0, const StrokeVertex& v1,
                     float len, const WidthsType& w, bool endFlag);

private:
    unsigned int addVertex(float x, float y, unsigned int style, unsigned int alpha);
    void addTriangle(unsigned int v1, unsigned int v2, unsigned int v3);
};

} // namespace Render
} // namespace Scaleform


template <class T>
static inline void SwapElements(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

// Scaleform::Render::StrokerAA::calcButtCap  // src: PC_PDB_2019 0x14238bcc0
void Scaleform::Render::StrokerAA::calcButtCap(
    const Scaleform::Render::StrokeVertex& v0,
    const Scaleform::Render::StrokeVertex& v1,
    float len,
    const Scaleform::Render::WidthsType& w,
    bool endFlag)
{
    float solidWidthL = endFlag ? w.solidWidthR : w.solidWidthL;
    float solidWidthR = endFlag ? w.solidWidthL : w.solidWidthR;
    float totalWidthL = endFlag ? w.totalWidthR : w.totalWidthL;
    float totalWidthR = endFlag ? w.totalWidthL : w.totalWidthR;

    float dx = (v1.y - v0.y) / len;
    float dy = (v0.x - v1.x) / len;

    float dxSolidL = dx * solidWidthL;
    float dySolidL = dy * solidWidthL;

    float dxSolidR = dx * solidWidthR;
    float dySolidR = dy * solidWidthR;

    float dxTotalL = dx * totalWidthL;
    float dyTotalL = dy * totalWidthL;

    float dxTotalR = dx * totalWidthR;
    float dyTotalR = dy * totalWidthR;

    dx = ((dyTotalL - dySolidL) + (dyTotalR - dySolidR)) * 0.5f;
    dy = ((dxSolidL - dxTotalL) + (dxSolidR - dxTotalR)) * 0.5f;

    unsigned buttSolidL = 0, buttSolidR = 0;
    unsigned buttTotalL = 0, buttTotalR = 0;

    bool aaFlagL = endFlag ? w.aaFlagR : w.aaFlagL;
    bool aaFlagR = endFlag ? w.aaFlagL : w.aaFlagR;

    if (w.aaFlagL || w.aaFlagR)
    {
        buttSolidL = addVertex(v0.x - dxSolidL + dx, v0.y - dySolidL + dy, StyleLeft, 0);
        buttSolidR = w.solidFlag ?
                     addVertex(v0.x + dxSolidR + dx, v0.y + dySolidR + dy, StyleRight, 0) :
                     buttSolidL;

        buttTotalL = aaFlagL ?
                     addVertex(v0.x - dxTotalL + dx, v0.y - dyTotalL + dy, StyleLeft, 0) :
                     buttSolidL;

        buttTotalR = aaFlagR ?
                     addVertex(v0.x + dxTotalR + dx, v0.y + dyTotalR + dy, StyleRight, 0) :
                     buttSolidR;
    }

    if (!endFlag)
    {
        SolidL = addVertex(v0.x - dxSolidL, v0.y - dySolidL, StyleLeft, 1);
        TotalL = w.aaFlagL ?
                   addVertex(v0.x - dxTotalL, v0.y - dyTotalL, StyleLeft, 0) :
                   SolidL;

        SolidR = w.solidFlag ?
                   addVertex(v0.x + dxSolidR, v0.y + dySolidR, StyleRight, 1) :
                   SolidL;

        TotalR = w.aaFlagR ?
                   addVertex(v0.x + dxTotalR, v0.y + dyTotalR, StyleRight, 0) :
                   SolidR;
    }
    else
    {
        SwapElements(TotalL, TotalR);
        SwapElements(SolidL, SolidR);
    }

    if ((w.aaFlagL || w.aaFlagR) && (w.solidFlagL || w.solidFlagR))
    {
        addTriangle(buttSolidL, buttSolidR, SolidL);
        addTriangle(SolidL, buttSolidR, SolidR);
    }

    if (aaFlagL)
    {
        addTriangle(SolidL, TotalL, buttTotalL);
        addTriangle(SolidL, buttTotalL, buttSolidL);
    }

    if (aaFlagR)
    {
        addTriangle(SolidR, buttTotalR, TotalR);
        addTriangle(SolidR, buttSolidR, buttTotalR);
    }
}
}   // namespace ns_Scaleform_Render_StrokerAA_calcButtCap

// @f4 0x14238c120  Scaleform/render/Render_StrokerAA.cpp:814
namespace ns_Scaleform_Render_StrokerAA_calcButtJoin {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp, StrokerAA::calcButtJoin
// src: PC_PDB_2019 0x14238c120

namespace Scaleform { namespace Render {

typedef float CoordType;

struct StrokeVertex { CoordType x, y, dist; };

class StrokerAA
{
public:
    struct WidthsType
    {
        CoordType solidWidthL, solidWidthR, solidWidth;
        CoordType totalWidthL, totalWidthR, totalWidth;
        CoordType widthCoeff, solidCoeffL, solidCoeffR;
        CoordType solidLimitL, solidLimitR, totalLimitL, totalLimitR;
        bool solidFlagL, solidFlagR, aaFlagL, aaFlagR, solidFlag, rightSideCalc;
    };

    struct JoinParamType
    {
        CoordType dx1SolidL, dy1SolidL, dx1SolidR, dy1SolidR;
        CoordType dx1TotalL, dy1TotalL, dx1TotalR, dy1TotalR;
    };

    void calcButtJoin(const StrokeVertex& v0, const StrokeVertex& v1, CoordType len,
                      const WidthsType& w);

private:
    unsigned addVertex(CoordType x, CoordType y, unsigned style, unsigned alpha = 1);
    void     addTriangle(unsigned v1, unsigned v2, unsigned v3);

    char         pad0[24];
    unsigned     StyleLeft;
    unsigned     StyleRight;
    char         pad1[152];
    unsigned     SolidL, SolidR, TotalL, TotalR;
};

void StrokerAA::calcButtJoin(const StrokeVertex& v0,
                             const StrokeVertex& v1,
                             CoordType len,
                             const WidthsType& w)
{
    CoordType dx = (v1.y - v0.y) / len;
    CoordType dy = (v0.x - v1.x) / len;

    JoinParamType p;
    p.dx1SolidL = dx * w.solidWidthL;
    p.dy1SolidL = dy * w.solidWidthL;
    p.dx1SolidR = dx * w.solidWidthR;
    p.dy1SolidR = dy * w.solidWidthR;
    p.dx1TotalL = dx * w.totalWidthL;
    p.dy1TotalL = dy * w.totalWidthL;
    p.dx1TotalR = dx * w.totalWidthR;
    p.dy1TotalR = dy * w.totalWidthR;

    unsigned newSolidL, newTotalL, newSolidR, newTotalR;

    newSolidL = addVertex(v1.x - p.dx1SolidL, v1.y - p.dy1SolidL, StyleLeft);
    newTotalL = w.aaFlagL ?
                addVertex(v1.x - p.dx1TotalL, v1.y - p.dy1TotalL, StyleLeft, 0) :
                newSolidL;

    newSolidR = w.solidFlag ?
                addVertex(v1.x + p.dx1SolidR, v1.y + p.dy1SolidR, StyleRight) :
                newSolidL;

    newTotalR = w.aaFlagR ?
                addVertex(v1.x + p.dx1TotalR, v1.y + p.dy1TotalR, StyleRight, 0) :
                newSolidR;

    if (w.solidFlagL || w.solidFlagR)
    {
        addTriangle(SolidL, newSolidR, newSolidL);
        addTriangle(SolidL, SolidR, newSolidR);
    }

    if (w.aaFlagL)
    {
        addTriangle(TotalL, SolidL, newSolidL);
        addTriangle(TotalL, newSolidL, newTotalL);
    }

    if (w.aaFlagR)
    {
        addTriangle(SolidR, newTotalR, newSolidR);
        addTriangle(SolidR, TotalR, newTotalR);
    }

    SolidL = newSolidL;
    TotalL = newTotalL;
    SolidR = newSolidR;
    TotalR = newTotalR;
}

}}
}   // namespace ns_Scaleform_Render_StrokerAA_calcButtJoin

// @f4 0x14238c4d0  Scaleform/render/Render_StrokerAA.cpp:1228
namespace ns_Scaleform_Render_StrokerAA_calcJoin {
struct StrokerAA;

struct StrokerAA
{
	char pad00[0x8];
	unsigned int u8;
    void calcJoin(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5);
};

void Scaleform_Render_StrokerAA_calcJoinParam(StrokerAA*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
void Scaleform_Render_StrokerAA_calcBevelJoin(StrokerAA*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);
unsigned __int64 Scaleform_Render_StrokerAA_calcRoundJoin(StrokerAA*, unsigned __int64, unsigned __int64, unsigned __int64);
unsigned __int64 Scaleform_Render_StrokerAA_calcMiterJoin(StrokerAA*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void StrokerAA::calcJoin(unsigned __int64 auiArg1, unsigned __int64 v2, unsigned __int64 v3, unsigned __int64 w, unsigned __int64 p)
{
	Scaleform_Render_StrokerAA_calcJoinParam(this, auiArg1, v2, v3, w, p);
	unsigned int v0 = u8;
	if ((int)v0 >= 0)
	{
	unsigned __int64 v1;
	if ((int)v0 > 1)
	{
	if (v0 != 2)
	{
	if (v0 == 3)
	{
	Scaleform_Render_StrokerAA_calcBevelJoin(this, auiArg1, w, p, v0);
	}
	return;
	}
	unsigned __int64 calcRoundJoin = Scaleform_Render_StrokerAA_calcRoundJoin(this, auiArg1, w, p);
	v1 = calcRoundJoin;
	}
	else
	{
	unsigned __int64 calcMiterJoin = Scaleform_Render_StrokerAA_calcMiterJoin(this, auiArg1, w, p, v0);
	v1 = calcMiterJoin;
	}
	}
}
}   // namespace ns_Scaleform_Render_StrokerAA_calcJoin

// @f4 0x14238c570  Scaleform/render/Render_StrokerAA.cpp:1005
namespace ns_Scaleform_Render_StrokerAA_calcJoinParam {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp, StrokerAA::calcJoinParam
// src: PC_PDB_2019 0x14238c570

extern "C" float sqrtf(float);
extern "C" double fabs(double);

namespace Scaleform { namespace Render {

typedef float CoordType;
typedef size_t UPInt;

struct StrokeVertex { CoordType x, y, dist; };

namespace Math2D {
bool Intersection(CoordType ax, CoordType ay, CoordType bx, CoordType by,
                   CoordType cx, CoordType cy, CoordType dx, CoordType dy,
                   CoordType* x, CoordType* y, CoordType epsilon);
inline CoordType Distance(CoordType x1, CoordType y1, CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
inline CoordType CrossProduct(CoordType x1, CoordType y1, CoordType x2, CoordType y2, CoordType x, CoordType y)
{
    return (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
}
template<class V1, class V2, class V3>
inline CoordType CrossProduct(const V1& v1, const V2& v2, const V3& v)
{
    return (v.x - v2.x)*(v2.y - v1.y) - (v.y - v2.y)*(v2.x - v1.x);
}
}

class StrokerAA
{
public:
    struct WidthsType
    {
        CoordType solidWidthL;
        CoordType solidWidthR;
        CoordType solidWidth;
        CoordType totalWidthL;
        CoordType totalWidthR;
        CoordType totalWidth;
        CoordType widthCoeff;
        CoordType solidCoeffL;
        CoordType solidCoeffR;
        CoordType solidLimitL;
        CoordType solidLimitR;
        CoordType totalLimitL;
        CoordType totalLimitR;
        bool solidFlagL;
        bool solidFlagR;
        bool aaFlagL;
        bool aaFlagR;
        bool solidFlag;
        bool rightSideCalc;
    };
    struct JoinParamType
    {
        CoordType dx1SolidL;
        CoordType dy1SolidL;
        CoordType dx1TotalL;
        CoordType dy1TotalL;
        CoordType dx2SolidL;
        CoordType dy2SolidL;
        CoordType dx2TotalL;
        CoordType dy2TotalL;
        CoordType dx3SolidL;
        CoordType dy3SolidL;
        CoordType dx3TotalL;
        CoordType dy3TotalL;
        CoordType dx1SolidR;
        CoordType dy1SolidR;
        CoordType dx1TotalR;
        CoordType dy1TotalR;
        CoordType dx2SolidR;
        CoordType dy2SolidR;
        CoordType dx2TotalR;
        CoordType dy2TotalR;
        CoordType dx3SolidR;
        CoordType dy3SolidR;
        CoordType dx3TotalR;
        CoordType dy3TotalR;
        CoordType dbSolidL;
        CoordType dbTotalL;
        CoordType dbSolidR;
        CoordType dbTotalR;
        CoordType xMiterPrevL;
        CoordType yMiterPrevL;
        CoordType xMiterPrevR;
        CoordType yMiterPrevR;
        CoordType dMiterPrevL;
        CoordType dMiterPrevR;
        CoordType xMiterThisL;
        CoordType yMiterThisL;
        CoordType xMiterThisR;
        CoordType yMiterThisR;
        CoordType dMiterThisL;
        CoordType dMiterThisR;
        CoordType xMiterNextL;
        CoordType yMiterNextL;
        CoordType xMiterNextR;
        CoordType yMiterNextR;
        CoordType dMiterNextL;
        CoordType dMiterNextR;
        CoordType xSolidMiterL;
        CoordType ySolidMiterL;
        CoordType xSolidMiterR;
        CoordType ySolidMiterR;
        CoordType dSolidMiterL;
        CoordType dSolidMiterR;
        bool badMiterPrevL;
        bool badMiterPrevR;
        bool badMiterThisL;
        bool badMiterThisR;
        bool badMiterNextL;
        bool badMiterNextR;
        bool rightTurnPrev;
        bool rightTurnThis;
        bool rightTurnNext;
        bool overlapPrev;
        bool overlapThis;
    };
    void calcJoinParam(const StrokeVertex& v1, const StrokeVertex& v2, const StrokeVertex& v3,
                       const WidthsType& w, JoinParamType& p);
    static bool MitersIntersect(CoordType ax, CoordType ay, CoordType bx, CoordType by,
                              CoordType cx, CoordType cy, CoordType dx, CoordType dy,
                              CoordType epsilon);
private:
    void* vfptr;
    unsigned LineJoin;
    unsigned StartLineCap;
    unsigned EndLineCap;
    CoordType MiterLimit;
    unsigned StyleLeft;
    unsigned StyleRight;
    CoordType WidthLeft;
    CoordType WidthRight;
    CoordType AaWidthLeft;
    CoordType AaWidthRight;
    CoordType Tolerance;
    CoordType IntersectionEpsilon;
};

void StrokerAA::calcJoinParam(const StrokeVertex& v1,
                              const StrokeVertex& v2,
                              const StrokeVertex& v3,
                              const WidthsType& w,
                              JoinParamType& p)
{
    // Shift dx2->dx1 and dx3->dx2, etc
    //-------------------
    p.dx1SolidL = p.dx2SolidL;
    p.dy1SolidL = p.dy2SolidL;
    p.dx1SolidR = p.dx2SolidR;
    p.dy1SolidR = p.dy2SolidR;

    p.dx1TotalL = p.dx2TotalL;
    p.dy1TotalL = p.dy2TotalL;
    p.dx1TotalR = p.dx2TotalR;
    p.dy1TotalR = p.dy2TotalR;

    p.dx2SolidL = p.dx3SolidL;
    p.dy2SolidL = p.dy3SolidL;
    p.dx2SolidR = p.dx3SolidR;
    p.dy2SolidR = p.dy3SolidR;

    p.dx2TotalL = p.dx3TotalL;
    p.dy2TotalL = p.dy3TotalL;
    p.dx2TotalR = p.dx3TotalR;
    p.dy2TotalR = p.dy3TotalR;

    // Calculate new dx3, etc
    //-------------------
    CoordType dx = (v3.y - v2.y) / v2.dist;
    CoordType dy = (v2.x - v3.x) / v2.dist;
    p.dx3SolidL = dx * w.solidWidthL;
    p.dy3SolidL = dy * w.solidWidthL;
    p.dx3SolidR = dx * w.solidWidthR;
    p.dy3SolidR = dy * w.solidWidthR;

    p.dx3TotalL = dx * w.totalWidthL;
    p.dy3TotalL = dy * w.totalWidthL;
    p.dx3TotalR = dx * w.totalWidthR;
    p.dy3TotalR = dy * w.totalWidthR;

    // Shift This->Prev
    //-------------------
    p.xMiterPrevL = p.xMiterThisL;
    p.yMiterPrevL = p.yMiterThisL;
    p.xMiterPrevR = p.xMiterThisR;
    p.yMiterPrevR = p.yMiterThisR;
    p.dMiterPrevL = p.dMiterThisL;
    p.dMiterPrevR = p.dMiterThisR;

    p.xMiterThisL = p.xMiterNextL;
    p.yMiterThisL = p.yMiterNextL;
    p.xMiterThisR = p.xMiterNextR;
    p.yMiterThisR = p.yMiterNextR;
    p.dMiterThisL = p.dMiterNextL;
    p.dMiterThisR = p.dMiterNextR;

    p.badMiterPrevL = p.badMiterThisL;
    p.badMiterPrevR = p.badMiterThisR;
    p.badMiterThisL = p.badMiterNextL;
    p.badMiterThisR = p.badMiterNextR;

    // Estimate intersection epsilon. Not quite correct, but fair.
    //-------------------
    CoordType epsilon = (v2.dist + v3.dist) * IntersectionEpsilon;
    bool intersectionFailed = true;

    // Calculate the intersection points and other values
    //-------------------
    if(w.rightSideCalc)
    {
        // Calculate the distance between the bevel midpoint and v1.
        // "db" refers to "distance bevel"
        //-------------------
        dx = (p.dx1TotalR + p.dx2TotalR) / 2;
        dy = (p.dy1TotalR + p.dy2TotalR) / 2;
        p.dbTotalR = sqrtf(dx * dx + dy * dy);
        p.dbSolidR = p.dbTotalR * w.solidCoeffR;
        p.dbTotalL = p.dbTotalR * w.widthCoeff;
        p.dbSolidL = p.dbTotalL * w.solidCoeffL;

        if(Math2D::Intersection(v1.x + p.dx2TotalR, v1.y + p.dy2TotalR,
                                v2.x + p.dx2TotalR, v2.y + p.dy2TotalR,
                                v2.x + p.dx3TotalR, v2.y + p.dy3TotalR,
                                v3.x + p.dx3TotalR, v3.y + p.dy3TotalR,
                                &p.xMiterNextR, &p.yMiterNextR, epsilon))
        {
            p.dMiterNextR = Math2D::Distance(v2.x, v2.y,
                                             p.xMiterNextR,
                                             p.yMiterNextR);
            p.dMiterNextL = p.dMiterNextR * w.widthCoeff;
            p.xMiterNextL = v2.x - (p.xMiterNextR - v2.x) * w.widthCoeff;
            p.yMiterNextL = v2.y - (p.yMiterNextR - v2.y) * w.widthCoeff;
            intersectionFailed = p.badMiterNextL = p.badMiterNextR = false;
        }
    }
    else
    {
        // Calculate the distance between the bevel midpoint and v1.
        // "db" refers to "distance bevel"
        //-------------------
        dx = (p.dx1TotalL + p.dx2TotalL) / 2;
        dy = (p.dy1TotalL + p.dy2TotalL) / 2;
        p.dbTotalL = sqrtf(dx * dx + dy * dy);
        p.dbSolidL = p.dbTotalL * w.solidCoeffL;
        p.dbTotalR = p.dbTotalL * w.widthCoeff;
        p.dbSolidR = p.dbTotalR * w.solidCoeffR;

        if(Math2D::Intersection(v1.x - p.dx2TotalL, v1.y - p.dy2TotalL,
                                v2.x - p.dx2TotalL, v2.y - p.dy2TotalL,
                                v2.x - p.dx3TotalL, v2.y - p.dy3TotalL,
                                v3.x - p.dx3TotalL, v3.y - p.dy3TotalL,
                                &p.xMiterNextL, &p.yMiterNextL, epsilon))
        {
            p.dMiterNextL = Math2D::Distance(v2.x, v2.y, p.xMiterNextL, p.yMiterNextL);
            p.dMiterNextR = p.dMiterNextL * w.widthCoeff;
            p.xMiterNextR = v2.x - (p.xMiterNextL - v2.x) * w.widthCoeff;
            p.yMiterNextR = v2.y - (p.yMiterNextL - v2.y) * w.widthCoeff;
            intersectionFailed = p.badMiterNextL = p.badMiterNextR = false;
        }
    }

    p.rightTurnPrev = p.rightTurnThis;
    p.rightTurnThis = p.rightTurnNext;
    p.rightTurnNext = Math2D::CrossProduct(v1, v2, v3) > 0;

    if(intersectionFailed)
    {
        // CalcIntersection failed. Collinear case
        //---------------
        dx = w.rightSideCalc ? v2.x + p.dx2TotalR : v2.x - p.dx2TotalL;
        dy = w.rightSideCalc ? v2.y + p.dy2TotalR : v2.y - p.dy2TotalL;
        if((Math2D::CrossProduct(v1.x, v1.y, v2.x, v2.y, dx, dy) < 0) ==
           (Math2D::CrossProduct(v2.x, v2.y, v3.x, v3.y, dx, dy) < 0))
        {
            p.xMiterNextL = v2.x - p.dx2TotalL;
            p.yMiterNextL = v2.y - p.dy2TotalL;
            p.dMiterNextL = w.totalLimitL;
            p.xMiterNextR = v2.x + p.dx2TotalR;
            p.yMiterNextR = v2.y + p.dy2TotalR;
            p.dMiterNextR = w.totalLimitR;
            p.badMiterNextL = p.badMiterNextR = false;
        }
        else
        {
            dx = v2.x - (v1.x + v3.x) / 2;
            dy = v2.y - (v1.y + v3.y) / 2;
            if(p.rightTurnNext)
            {
                p.xMiterNextR = v2.x + p.dx2TotalR;
                p.yMiterNextR = v2.y + p.dy2TotalR;
                p.dMiterNextR = w.totalLimitR;
                p.badMiterNextR = true;
                p.xMiterNextL = v2.x + dx * 1024;
                p.yMiterNextL = v2.y + dy * 1024;
                p.dMiterNextL = Math2D::Distance(v2.x, v2.y, p.xMiterNextL, p.yMiterNextL);
                p.badMiterNextL = false;
            }
            else
            {
                p.xMiterNextL = v2.x - p.dx2TotalL;
                p.yMiterNextL = v2.y - p.dy2TotalL;
                p.dMiterNextL = w.totalLimitL;
                p.badMiterNextL = true;
                p.xMiterNextR = v2.x + dx * 1024;
                p.yMiterNextR = v2.y + dy * 1024;
                p.dMiterNextR = Math2D::Distance(v2.x, v2.y, p.xMiterNextR, p.yMiterNextR);
                p.badMiterNextR = false;
            }
        }
    }

    p.overlapPrev = p.overlapThis;
    p.overlapThis = p.rightTurnThis ? p.badMiterThisR : p.badMiterThisL;

    if(!p.overlapThis)
    {
        p.overlapThis = MitersIntersect(p.xMiterThisL, p.yMiterThisL,
                                        p.xMiterThisR, p.yMiterThisR,
                                        p.xMiterNextL, p.yMiterNextL,
                                        p.xMiterNextR, p.yMiterNextR,
                                        epsilon);
    }

    p.xSolidMiterL = v1.x + (p.xMiterThisL - v1.x) * w.solidCoeffL;
    p.ySolidMiterL = v1.y + (p.yMiterThisL - v1.y) * w.solidCoeffL;
    p.xSolidMiterR = v1.x + (p.xMiterThisR - v1.x) * w.solidCoeffR;
    p.ySolidMiterR = v1.y + (p.yMiterThisR - v1.y) * w.solidCoeffR;
    p.dSolidMiterL = p.dMiterThisL * w.solidCoeffL;
    p.dSolidMiterR = p.dMiterThisR * w.solidCoeffR;
}

}}
}   // namespace ns_Scaleform_Render_StrokerAA_calcJoinParam

// @f4 0x14238ce90  Scaleform/render/Render_StrokerAA.cpp:872
namespace ns_Scaleform_Render_StrokerAA_calcMiterJoin {
// Scaleform::Render::StrokerAA::calcMiterJoin
// src: PDB 1.10.155 (0x14238ce90)

namespace Scaleform {
namespace Render {

struct StrokeVertex
{
    float x;   // +0x00
    float y;   // +0x04
};

namespace StrokerTypes {

enum LineJoinType : unsigned int
{
    LineJoin_None,
    LineJoin_Miter,
    LineJoin_Bevel,
    LineJoin_Round
};

} // namespace StrokerTypes

class StrokerAA
{
public:
    struct WidthsType
    {
        uint8_t unk00[0x1c];   // +0x00
        float   f1c;           // +0x1c
        float   f20;           // +0x20
        uint8_t unk24[0x08];   // +0x24
        float   f2c;           // +0x2c
        float   f30;           // +0x30
        bool    f34;           // +0x34
        bool    f35;           // +0x35
        bool    f36;           // +0x36
        bool    f37;           // +0x37
        bool    f38;           // +0x38
    };

    struct JoinParamType
    {
        uint8_t unk00[0x08];   // +0x00
        float   f08;           // +0x08
        float   f0c;           // +0x0c
        float   f10;           // +0x10
        float   f14;           // +0x14
        float   f18;           // +0x18
        float   f1c;           // +0x1c
        uint8_t unk20[0x18];   // +0x20
        float   f38;           // +0x38
        float   f3c;           // +0x3c
        float   f40;           // +0x40
        float   f44;           // +0x44
        float   f48;           // +0x48
        float   f4c;           // +0x4c
        uint8_t unk50[0x38];   // +0x50
        float   f88;           // +0x88
        float   f8c;           // +0x8c
        float   f90;           // +0x90
        float   f94;           // +0x94
        float   f98;           // +0x98
        float   f9c;           // +0x9c
        uint8_t unkA0[0x37];   // +0xa0
        bool    fD7;           // +0xd7
        uint8_t unkD8;         // +0xd8
        bool    fD9;           // +0xd9
        bool    fDA;           // +0xda
    };

    void calcMiterJoin(const StrokeVertex& v, const WidthsType& w,
                       const JoinParamType& jp, StrokerTypes::LineJoinType joinType);

private:
    unsigned int addVertex(float x, float y, unsigned int a, unsigned int b);
    void addTriangle(unsigned int a, unsigned int b, unsigned int c);
    void calcBevelJoin(const StrokeVertex& v, const WidthsType& w,
                       const JoinParamType& jp, StrokerTypes::LineJoinType joinType);

    uint8_t      unk00[0x18];  // +0x00
    unsigned int m18;          // +0x18
    unsigned int m1c;          // +0x1c
    uint8_t      unk20[0x98];  // +0x20
    unsigned int mB8;          // +0xb8
    unsigned int mBC;          // +0xbc
    unsigned int mC0;          // +0xc0
    unsigned int mC4;          // +0xc4
};

void StrokerAA::calcMiterJoin(const StrokeVertex& v1, const WidthsType& w,
                              const JoinParamType& p, StrokerTypes::LineJoinType lineJoin)
{
    const bool b = p.fD9 | p.fDA;

    float x1, y1, x2, y2;
    float ax, ay, bx, by;

    if (p.fD7)
    {
        ax = p.f88;
        ay = p.f8c;
        x1 = (ax - v1.x) * w.f1c + v1.x;
        y1 = (ay - v1.y) * w.f1c + v1.y;
        if (p.f98 > w.f2c && lineJoin <= ::Scaleform::Render::StrokerTypes::MiterBevelJoin)
        {
            calcBevelJoin(v1, w, p, lineJoin);
            return;
        }
        bx = b ? v1.x + p.f38 : p.f90;
        by = b ? v1.y + p.f3c : p.f94;
        x2 = (bx - v1.x) * w.f20 + v1.x;
        y2 = (by - v1.y) * w.f20 + v1.y;
    }
    else
    {
        bx = p.f90;
        by = p.f94;
        x2 = (bx - v1.x) * w.f20 + v1.x;
        y2 = (by - v1.y) * w.f20 + v1.y;
        if (p.f9c > w.f30 && lineJoin <= ::Scaleform::Render::StrokerTypes::MiterBevelJoin)
        {
            calcBevelJoin(v1, w, p, lineJoin);
            return;
        }
        ax = b ? v1.x - p.f08 : p.f88;
        ay = b ? v1.y - p.f0c : p.f8c;
        x1 = (ax - v1.x) * w.f1c + v1.x;
        y1 = (ay - v1.y) * w.f1c + v1.y;
    }

    unsigned int i = addVertex(x1, y1, m18, 1);
    unsigned int j = w.f36 ? addVertex(ax, ay, m18, 0) : i;
    unsigned int k = w.f38 ? addVertex(x2, y2, m1c, 1) : i;
    unsigned int l = w.f37 ? addVertex(bx, by, m1c, 0) : k;

    if (w.f34 || w.f35)
    {
        addTriangle(mB8, k, i);
        addTriangle(mB8, mBC, k);
    }
    if (w.f36)
    {
        addTriangle(mC0, mB8, i);
        addTriangle(mC0, i, j);
    }
    if (w.f37)
    {
        addTriangle(mBC, l, k);
        addTriangle(mBC, mC4, l);
    }

    mC4 = l;
    mC0 = j;
    mB8 = i;
    mBC = k;

    if (b)
    {
        if (p.fD7)
        {
            mBC = addVertex(p.f40 + v1.x, p.f44 + v1.y, m1c, 1);
            if (w.f37)
                k = addVertex(p.f48 + v1.x, p.f4c + v1.y, m1c, 0);
            mC4 = k;
        }
        else
        {
            mB8 = addVertex(v1.x - p.f10, v1.y - p.f14, m18, 1);
            if (w.f36)
                i = addVertex(v1.x - p.f18, v1.y - p.f1c, m18, 0);
            mC0 = i;
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_StrokerAA_calcMiterJoin

// @f4 0x14238d2e0  Scaleform/render/Render_StrokerAA.cpp:163
namespace ns_Scaleform_Render_StrokerAA_calcRoundCap {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp, StrokerAA::calcRoundCap
// src: PC_PDB_2019 0x14238d2e0

extern "C" float atan2f(float, float);
extern "C" float acosf(float);
extern "C" float cosf(float);
extern "C" float sinf(float);

namespace Scaleform { namespace Render {

typedef float CoordType;
typedef size_t UPInt;

namespace Math2D { const CoordType Pi = (CoordType)3.14159265358979323846; }

struct StrokeVertex { CoordType x, y, dist; };

struct TriangleType { unsigned v1, v2, v3; };

class LinearHeap;

class ArrayPagedT
{
public:
    void PushBack(const TriangleType& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    void Scaleform_Render_ArrayPaged_allocPage_StrokerAA_TriangleType(UPInt nb);
private:
    TriangleType* dataPtr()
    {
        UPInt nb = Size >> 4;
        if (nb >= NumPages)
            Scaleform_Render_ArrayPaged_allocPage_StrokerAA_TriangleType(nb);
        return Pages[nb] + (Size & 15);
    }
    LinearHeap*    pHeap;
    UPInt          Size;
    UPInt          NumPages;
    UPInt          MaxPages;
    TriangleType** Pages;
};

class StrokerAA
{
public:
    struct WidthsType
    {
        CoordType solidWidthL, solidWidthR, solidWidth;
        CoordType totalWidthL, totalWidthR, totalWidth;
        CoordType widthCoeff, solidCoeffL, solidCoeffR;
        CoordType solidLimitL, solidLimitR, totalLimitL, totalLimitR;
        bool solidFlagL, solidFlagR, aaFlagL, aaFlagR, solidFlag, rightSideCalc;
    };

    void calcRoundCap(const StrokeVertex& v0, const StrokeVertex& v1, CoordType len,
                      const WidthsType& w, bool endFlag);

private:
    unsigned addVertex(CoordType x, CoordType y, unsigned style, unsigned alpha);

    void addTriangle(unsigned v1, unsigned v2, unsigned v3)
    {
        TriangleType tri;
        tri.v1 = v1; tri.v2 = v2; tri.v3 = v3;
        Triangles.PushBack(tri);
    }

    char         pad0[24];
    unsigned     StyleLeft;
    unsigned     StyleRight;
    char         pad1[16];
    CoordType    Tolerance;
    char         pad2[92];
    ArrayPagedT  Triangles;
    unsigned     SolidL, SolidR, TotalL, TotalR;
};

void StrokerAA::calcRoundCap(const StrokeVertex& v0, const StrokeVertex& v1, CoordType len,
                             const WidthsType& w, bool endFlag)
{
    CoordType solidWidthL = endFlag ? w.solidWidthR : w.solidWidthL;
    CoordType solidWidthR = endFlag ? w.solidWidthL : w.solidWidthR;
    CoordType totalWidthL = endFlag ? w.totalWidthR : w.totalWidthL;
    CoordType totalWidthR = endFlag ? w.totalWidthL : w.totalWidthR;

    CoordType dx = (v1.y - v0.y) / len;
    CoordType dy = (v0.x - v1.x) / len;

    CoordType dxSolidL = dx * solidWidthL;
    CoordType dySolidL = dy * solidWidthL;

    CoordType dxSolidR = dx * solidWidthR;
    CoordType dySolidR = dy * solidWidthR;

    CoordType dxTotalL = dx * totalWidthL;
    CoordType dyTotalL = dy * totalWidthL;

    CoordType dxTotalR = dx * totalWidthR;
    CoordType dyTotalR = dy * totalWidthR;

    CoordType a1 = atan2f(-dyTotalL, -dxTotalL);
    CoordType a2 = a1 + Math2D::Pi;
    CoordType da = acosf(w.totalWidth / (w.totalWidth + 0.25f * Tolerance)) * 2;
    int i;
    int n = int((a2 - a1) / da) + 1;
    da = (a2 - a1) / n;
    a1 += da;

    if(endFlag)
    {
        SolidL = SolidR;
        TotalL = TotalR;
    }
    else
    {
        SolidL = SolidR = addVertex(v0.x - dxSolidL, v0.y - dySolidL, StyleLeft, 1);
        TotalL = TotalR = (w.aaFlagL || w.aaFlagR) ?
                              addVertex(v0.x - dxTotalL, v0.y - dyTotalL, StyleLeft, 0) :
                              SolidL;
    }

    CoordType cxTotal = v0.x + (dxTotalR - dxTotalL) / 2;
    CoordType cyTotal = v0.y + (dyTotalR - dyTotalL) / 2;
    CoordType cxSolid = v0.x + (dxSolidR - dxSolidL) / 2;
    CoordType cySolid = v0.y + (dySolidR - dySolidL) / 2;

    for(i = 0; i < n; i++)
    {
        dx = cosf(a1);
        dy = sinf(a1);

        CoordType xTotal = cxTotal + dx * w.totalWidth;
        CoordType yTotal = cyTotal + dy * w.totalWidth;
        unsigned  newSolid, newTotal;

        CoordType xSolid = cxSolid + dx * w.solidWidth;
        CoordType ySolid = cySolid + dy * w.solidWidth;

        newSolid = w.solidFlag?
                   addVertex(xSolid, ySolid, endFlag ? StyleLeft : StyleRight, 1):
                   SolidL;

        newTotal = (w.aaFlagL || w.aaFlagR)?
                   addVertex(xTotal, yTotal, endFlag ? StyleLeft : StyleRight, 0):
                   newSolid;

        if(endFlag)
        {
            if(w.solidFlagL || w.solidFlagR)
            {
                addTriangle(SolidL, newSolid, SolidR);
            }
            if(w.aaFlagL || w.aaFlagR)
            {
                addTriangle(SolidL, TotalL, newTotal);
                addTriangle(SolidL, newTotal, newSolid);
            }
            SolidL = newSolid;
            TotalL = newTotal;
        }
        else
        {
            if(w.solidFlagL || w.solidFlagR)
            {
                addTriangle(SolidL, SolidR, newSolid);
            }
            if(w.aaFlagL || w.aaFlagR)
            {
                addTriangle(SolidR, TotalR, newTotal);
                addTriangle(SolidR, newTotal, newSolid);
            }
            SolidR = newSolid;
            TotalR = newTotal;
        }
        a1 += da;
    }
}

}}
}   // namespace ns_Scaleform_Render_StrokerAA_calcRoundCap

// @f4 0x14238d8d0  Scaleform/render/Render_StrokerAA.cpp:282
namespace ns_Scaleform_Render_StrokerAA_calcRoundJoin {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14238d8d0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class MemoryHeap;
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
const CoordType Pi = (CoordType)3.14159265358979323846;
}}}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
public:
    virtual unsigned    GetMeshCount() const = 0;
};
}}
namespace Scaleform { namespace Render {
struct StrokeVertex
{
    CoordType x;
    CoordType y;
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
private:
    ContainerType Path;
};
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
}}
namespace Scaleform { namespace Render {
class StrokerAA : public StrokerTypes, public TessBase
{
public:
    struct VertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct WidthsType
    {
        CoordType solidWidthL;
        CoordType solidWidthR;
        CoordType solidWidth;
        CoordType totalWidthL;
        CoordType totalWidthR;
        CoordType totalWidth;
        CoordType widthCoeff;
        CoordType solidCoeffL;
        CoordType solidCoeffR;
        CoordType solidLimitL;
        CoordType solidLimitR;
        CoordType totalLimitL;
        CoordType totalLimitR;
        bool      solidFlagL;
        bool      solidFlagR;
        bool      aaFlagL;
        bool      aaFlagR;
        bool      solidFlag;
    };
    struct JoinParamType
    {
        CoordType dx1SolidL, dy1SolidL, dx1TotalL, dy1TotalL;
        CoordType dx2SolidL, dy2SolidL, dx2TotalL, dy2TotalL;
        CoordType dx3SolidL, dy3SolidL, dx3TotalL, dy3TotalL;
        CoordType dx1SolidR, dy1SolidR, dx1TotalR, dy1TotalR;
        CoordType dx2SolidR, dy2SolidR, dx2TotalR, dy2TotalR;
        CoordType dx3SolidR, dy3SolidR, dx3TotalR, dy3TotalR;
        CoordType dbSolidL, dbTotalL, dbSolidR, dbTotalR;
        CoordType xMiterPrevL, yMiterPrevL;
        CoordType xMiterPrevR, yMiterPrevR;
        CoordType dMiterPrevL, dMiterPrevR;
        CoordType xMiterThisL, yMiterThisL;
        CoordType xMiterThisR, yMiterThisR;
        CoordType dMiterThisL, dMiterThisR;
        CoordType xMiterNextL, yMiterNextL;
        CoordType xMiterNextR, yMiterNextR;
        CoordType dMiterNextL, dMiterNextR;
        CoordType xSolidMiterL, ySolidMiterL;
        CoordType xSolidMiterR, ySolidMiterR;
        CoordType dSolidMiterL, dSolidMiterR;
        bool badMiterPrevL, badMiterPrevR;
        bool badMiterThisL, badMiterThisR;
        bool badMiterNextL, badMiterNextR;
        bool rightTurnPrev, rightTurnThis, rightTurnNext;
        bool overlapPrev, overlapThis;
    };
    unsigned addVertex(CoordType x, CoordType y, unsigned style, unsigned alpha=1);
    void addTriangle(unsigned v1, unsigned v2, unsigned v3);
    void calcRoundJoin(const StrokeVertex& v1,
                       const WidthsType& w,
                       const JoinParamType& p);
    void calcMiterJoin(const StrokeVertex& v1,
                       const WidthsType& w,
                       const JoinParamType& p,
                       LineJoinType lineJoin);
    LineJoinType                    LineJoin;
    LineCapType                     StartLineCap;
    LineCapType                     EndLineCap;
    CoordType                       MiterLimit;
    unsigned                        StyleLeft;
    unsigned                        StyleRight;
    CoordType                       WidthLeft;
    CoordType                       WidthRight;
    CoordType                       AaWidthLeft;
    CoordType                       AaWidthRight;
    CoordType                       Tolerance;
    CoordType                       IntersectionEpsilon;
    bool                            Closed;
    StrokePath                      Path;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayPaged<TriangleType, 4, 16> Triangles;
    unsigned                        SolidL;
    unsigned                        SolidR;
    unsigned                        TotalL;
    unsigned                        TotalR;
};
}}
namespace Scaleform { namespace Render {
void StrokerAA::calcRoundJoin(const StrokeVertex& v1,
                              const WidthsType& w,
                              const JoinParamType& p)
{
    CoordType xSolid, ySolid;
    CoordType xTotal, yTotal;
    CoordType dx, dy, a1, a2, da;
    unsigned  newSolidL, newTotalL, newSolidR, newTotalR;
    int       i, n;
    bool      overlap = p.overlapPrev | p.overlapThis;
    if(p.rightTurnThis)
    {
        if((2*w.solidWidthR - p.dbTotalR) < Tolerance * (0.25f/2))
        {
            calcMiterJoin(v1, w, p, MiterJoin);
            return;
        }
        xTotal = overlap ? v1.x + p.dx1TotalR : p.xMiterThisR;
        yTotal = overlap ? v1.y + p.dy1TotalR : p.yMiterThisR;
        xSolid = v1.x + (xTotal - v1.x) * w.solidCoeffR;
        ySolid = v1.y + (yTotal - v1.y) * w.solidCoeffR;
        newSolidL = addVertex(v1.x - p.dx1SolidL, v1.y - p.dy1SolidL, StyleLeft);
        newTotalL = w.aaFlagL?
                    addVertex(v1.x - p.dx1TotalL, v1.y - p.dy1TotalL, StyleLeft, 0):
                    newSolidL;
        newSolidR = w.solidFlag?
                    addVertex(xSolid, ySolid, StyleRight):
                    newSolidL;
        newTotalR = w.aaFlagR?
                    addVertex(xTotal, yTotal, StyleRight, 0):
                    newSolidR;
        if(w.solidFlagL || w.solidFlagR)
        {
            addTriangle(SolidL, newSolidR, newSolidL);
            addTriangle(SolidL, SolidR,  newSolidR);
        }
        if(w.aaFlagL)
        {
            addTriangle(TotalL, SolidL,  newSolidL);
            addTriangle(TotalL, newSolidL, newTotalL);
        }
        if(w.aaFlagR)
        {
            addTriangle(SolidR, newTotalR, newSolidR);
            addTriangle(SolidR, TotalR,  newTotalR);
        }
        SolidL = newSolidL;
        TotalL = newTotalL;
        SolidR = newSolidR;
        TotalR = newTotalR;
        if(overlap)
        {
            SolidR =             addVertex(v1.x + p.dx2SolidR, v1.y + p.dy2SolidR, StyleRight);
            TotalR = w.aaFlagR ? addVertex(v1.x + p.dx2TotalR, v1.y + p.dy2TotalR, StyleRight, 0) : newSolidR;
        }
        a1 = atan2f(-p.dy1TotalL, -p.dx1TotalL);
        a2 = atan2f(-p.dy2TotalL, -p.dx2TotalL);
        if(a1 < a2) a2 -= 2 * Math2D::Pi;
        da = acosf(w.totalWidthL / (w.totalWidthL + 0.25f * Tolerance)) * 2;
        n = int((a1 - a2) / da) + 1;
        da = (a1 - a2) / n;
        a1 -= da;
        for(i = 0; i < n; i++)
        {
            dx = cosf(a1);
            dy = sinf(a1);
            if(w.solidFlag)
            {
                newSolidL = addVertex(v1.x + dx * w.solidWidthL,
                                      v1.y + dy * w.solidWidthL,
                                      StyleLeft);
            }
            newTotalL = w.aaFlagL ?
                        addVertex(v1.x + dx * w.totalWidthL,
                                  v1.y + dy * w.totalWidthL,
                                  StyleLeft, 0):
                        newSolidL;
            if(w.solidFlagL)
            {
                addTriangle(SolidR, newSolidL, SolidL);
            }
            if(w.aaFlagL)
            {
                addTriangle(SolidL, newSolidL, TotalL);
                addTriangle(TotalL, newSolidL, newTotalL);
            }
            SolidL = newSolidL;
            TotalL = newTotalL;
            a1 -= da;
        }
    }
    else
    {
        if((2*w.solidWidthL - p.dbTotalL) < Tolerance * (0.25f/2))
        {
            calcMiterJoin(v1, w, p, MiterJoin);
            return;
        }
        xTotal = overlap ? v1.x - p.dx1TotalL : p.xMiterThisL;
        yTotal = overlap ? v1.y - p.dy1TotalL : p.yMiterThisL;
        xSolid = v1.x + (xTotal - v1.x) * w.solidCoeffL;
        ySolid = v1.y + (yTotal - v1.y) * w.solidCoeffL;
        newSolidR = addVertex(v1.x + p.dx1SolidR, v1.y + p.dy1SolidR, StyleRight);
        newTotalR = w.aaFlagR ?
                    addVertex(v1.x + p.dx1TotalR, v1.y + p.dy1TotalR, StyleRight, 0):
                    newSolidR;
        newSolidL = w.solidFlag ?
                    addVertex(xSolid, ySolid, StyleLeft):
                    newSolidR;
        newTotalL = w.aaFlagL ?
                    addVertex(xTotal, yTotal, StyleLeft, 0) :
                    newSolidL;
        if(w.solidFlagL || w.solidFlagR)
        {
            addTriangle(SolidR, newSolidR, newSolidL);
            addTriangle(SolidR, newSolidL, SolidL);
        }
        if(w.aaFlagR)
        {
            addTriangle(TotalR, newSolidR, SolidR);
            addTriangle(TotalR, newTotalR, newSolidR);
        }
        if(w.aaFlagL)
        {
            addTriangle(SolidL, newSolidL, newTotalL);
            addTriangle(SolidL, newTotalL, TotalL);
        }
        SolidL = newSolidL;
        TotalL = newTotalL;
        SolidR = newSolidR;
        TotalR = newTotalR;
        if(overlap)
        {
            SolidL = addVertex(v1.x - p.dx2SolidL, v1.y - p.dy2SolidL, StyleLeft);
            TotalL = w.aaFlagL ?
                       addVertex(v1.x - p.dx2TotalL, v1.y - p.dy2TotalL, StyleLeft, 0):
                       newSolidL;
        }
        a1 = atan2f(p.dy1TotalR, p.dx1TotalR);
        a2 = atan2f(p.dy2TotalR, p.dx2TotalR);
        if(a1 > a2) a2 += 2 * Math2D::Pi;
        da = acosf(w.totalWidthR / (w.totalWidthR + 0.25f * Tolerance)) * 2;
        n = int((a2 - a1) / da) + 1;
        da = (a2 - a1) / n;
        a1 += da;
        for(i = 0; i < n; i++)
        {
            dx = cosf(a1);
            dy = sinf(a1);
            if(w.solidFlag)
            {
                newSolidR = addVertex(v1.x + dx * w.solidWidthR,
                                      v1.y + dy * w.solidWidthR,
                                      StyleRight);
            }
            newTotalR = w.aaFlagR ?
                        addVertex(v1.x + dx * w.totalWidthR,
                                  v1.y + dy * w.totalWidthR,
                                  StyleRight, 0):
                        newSolidR;
            if(w.solidFlagR)
            {
                addTriangle(SolidL, SolidR, newSolidR);
            }
            if(w.aaFlagR)
            {
                addTriangle(SolidR, TotalR,  newSolidR);
                addTriangle(TotalR, newTotalR, newSolidR);
            }
            SolidR = newSolidR;
            TotalR = newTotalR;
            a1 += da;
        }
    }
}
}}
}   // namespace ns_Scaleform_Render_StrokerAA_calcRoundJoin

// @f4 0x14238e130  Scaleform/render/Render_StrokerAA.cpp:1250
namespace ns_Scaleform_Render_StrokerAA_calcWidths {
// src: PC_PDB_2019 0x14238e130 (function name, class names)
// src: PDB 1.10.155 (members, WidthsType with its members, layouts, base classes)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, WidthsType, calcWidths)
        class StrokerAA : public TessBase
        {
        public:
            struct WidthsType
            {
                float solidWidthL;
                float solidWidthR;
                float solidWidth;
                float totalWidthL;
                float totalWidthR;
                float totalWidth;
                float widthCoeff;
                float solidCoeffL;
                float solidCoeffR;
                float solidLimitL;
                float solidLimitR;
                float totalLimitL;
                float totalLimitR;
                bool solidFlagL;
                bool solidFlagR;
                bool aaFlagL;
                bool aaFlagR;
                bool solidFlag;
                bool rightSideCalc;
            };

            uint8_t unknown008[0xc];
            float MiterLimit;
            unsigned int StyleLeft;
            unsigned int StyleRight;
            float WidthLeft;
            float WidthRight;
            float AaWidthLeft;
            float AaWidthRight;

        private:
            void calcWidths(WidthsType& w) const;
        };

        void StrokerAA::calcWidths(WidthsType& w) const
        {
            // the solid part of each side, never negative
            w.solidWidthL = WidthLeft;
            w.solidWidthR = WidthRight;

            if (w.solidWidthL < 0)
            {
                w.solidWidthL = 0;
            }
            if (w.solidWidthR < 0)
            {
                w.solidWidthR = 0;
            }

            // plus the anti-aliased fringe
            w.totalWidthL = w.solidWidthL + AaWidthLeft;
            w.totalWidthR = w.solidWidthR + AaWidthRight;

            w.solidCoeffL = (w.totalWidthL == 0) ? 1 : w.solidWidthL / w.totalWidthL;
            w.solidCoeffR = (w.totalWidthR == 0) ? 1 : w.solidWidthR / w.totalWidthR;

            w.solidLimitL = MiterLimit * w.solidWidthL;
            w.solidLimitR = MiterLimit * w.solidWidthR;
            w.totalLimitL = MiterLimit * w.totalWidthL;
            w.totalLimitR = MiterLimit * w.totalWidthR;

            w.totalWidth = (w.totalWidthL + w.totalWidthR) / 2;
            w.solidWidth = (w.solidWidthL + w.solidWidthR) / 2;

            w.solidFlagL = w.solidWidthL > 0;
            w.solidFlagR = w.solidWidthR > 0;
            w.aaFlagL = AaWidthLeft > 0;
            w.aaFlagR = AaWidthRight > 0;

            w.solidFlag = w.solidFlagL || w.solidFlagR || (StyleLeft != StyleRight);

            // the wider side's ratio
            w.rightSideCalc = w.totalWidthR > w.totalWidthL;
            w.widthCoeff = w.rightSideCalc ? w.totalWidthL / w.totalWidthR : w.totalWidthR / w.totalWidthL;
        }
    }
}
}   // namespace ns_Scaleform_Render_StrokerAA_calcWidths

// @f4 0x14238e2a0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_StrokerAA_TriangleType {
struct TriangleType
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    TriangleType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_StrokerAA_TriangleType(Object* object, uint64_t blockIndex);

TriangleType* Scaleform_Render_ArrayPaged_dataPtr_StrokerAA_TriangleType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_StrokerAA_TriangleType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    TriangleType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_StrokerAA_TriangleType

// @f4 0x14238e2f0  Scaleform/render/render_containers.h:271
namespace ns_Scaleform_Render_ArrayPaged_dataPtr_StrokerAA_VertexType {
struct VertexType
{
    uint32_t x;
    uint32_t y;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    VertexType** blocks;
};

void Scaleform_Render_ArrayPaged_allocPage_StrokerAA_VertexType(Object* object, uint64_t blockIndex);

VertexType* Scaleform_Render_ArrayPaged_dataPtr_StrokerAA_VertexType(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        Scaleform_Render_ArrayPaged_allocPage_StrokerAA_VertexType(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    VertexType* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace ns_Scaleform_Render_ArrayPaged_dataPtr_StrokerAA_VertexType
