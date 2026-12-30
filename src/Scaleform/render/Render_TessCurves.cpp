// Functions of Scaleform/render/Render_TessCurves in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142394ef0  Scaleform/render/Render_TessCurves.cpp:310
// Queries the object's two virtual extents and forwards them, with the squared scaled radius of the shape and the
// caller's values, to the full routine.

struct ScaledShape
{
	uint32_t unk00;  // 00
	float radius;    // 04
};

class ExtentSource
{
public:
	virtual void Unk00();
	virtual void Unk08();
	virtual float GetFirstExtent();
	virtual float GetSecondExtent();

	void Scaleform_Render_TessellateCubicCurve(const ScaledShape* a_shape, float a_value0, float a_value1, float a_value2, float a_value3,
		float a_value4, float a_value5);
	void Scaleform_Render_TessellateCubicRecursively(float a_radiusSquared, float a_firstExtent, float a_secondExtent, float a_value0,
		float a_value1, float a_value2, float a_value3, float a_value4, float a_value5, int32_t a_mode);
};

void ExtentSource::Scaleform_Render_TessellateCubicCurve(const ScaledShape* a_shape, float a_value0, float a_value1, float a_value2,
	float a_value3, float a_value4, float a_value5)
{
	float firstExtent = GetFirstExtent();
	float secondExtent = GetSecondExtent();
	float scaledRadius = a_shape->radius * 0.25f;
	Scaleform_Render_TessellateCubicRecursively(scaledRadius * scaledRadius, firstExtent, secondExtent, a_value0, a_value1, a_value2, a_value3,
		a_value4, a_value5, 0);
}

// @f4 0x142394fc0  Scaleform/render/Render_TessCurves.cpp:163
namespace ns_Scaleform_Render_TessellateCubicRecursively {
namespace Scaleform {
namespace Render {

class TessBase {
public:
    virtual ~TessBase();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void AddVertex(float x, float y);
};

const int CurveRecursionLimit = 12;
const float CurveCollinearityEpsilon = 1e-10f;
const float CurveAngleTolerance = 0.25f;
const float Pi = 3.14159265f;

inline float CalcSqDistance(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return dx * dx + dy * dy;
}

void TessellateCubicRecursively(TessBase* con, float toleranceSq, float x1, float y1, float x2, float y2, float x3,
                                float y3, float x4, float y4, int level);

// Subdivides a cubic Bezier curve until each piece is flat enough, adding the end points to the tessellator.
// src: PC_PDB_2019 0x142394fc0
void TessellateCubicRecursively(TessBase* con, float toleranceSq, float x1, float y1, float x2, float y2, float x3,
                                float y3, float x4, float y4, int level) {
    if (level > CurveRecursionLimit) {
        return;
    }

    // The mid-points of the line segments.
    float x12 = (x1 + x2) / 2;
    float y12 = (y1 + y2) / 2;
    float x23 = (x2 + x3) / 2;
    float y23 = (y2 + y3) / 2;
    float x34 = (x3 + x4) / 2;
    float y34 = (y3 + y4) / 2;
    float x123 = (x12 + x23) / 2;
    float y123 = (y12 + y23) / 2;
    float x234 = (x23 + x34) / 2;
    float y234 = (y23 + y34) / 2;
    float x1234 = (x123 + x234) / 2;
    float y1234 = (y123 + y234) / 2;

    // Try to approximate the whole curve by a single straight line.
    float dx = x4 - x1;
    float dy = y4 - y1;

    float d2 = fabs(((x2 - x4) * dy - (y2 - y4) * dx));
    float d3 = fabs(((x3 - x4) * dy - (y3 - y4) * dx));
    float da1, da2, k;

    switch ((int(d2 > CurveCollinearityEpsilon) << 1) + int(d3 > CurveCollinearityEpsilon)) {
    case 0:
        // All collinear, or p1 == p4.
        k = dx * dx + dy * dy;
        if (k == 0) {
            d2 = CalcSqDistance(x1, y1, x2, y2);
            d3 = CalcSqDistance(x4, y4, x3, y3);
        } else {
            k = 1 / k;
            da1 = x2 - x1;
            da2 = y2 - y1;
            d2 = k * (da1 * dx + da2 * dy);
            da1 = x3 - x1;
            da2 = y3 - y1;
            d3 = k * (da1 * dx + da2 * dy);
            if (d2 > 0 && d2 < 1 && d3 > 0 && d3 < 1) {
                // Simple collinear case, 1---2---3---4.
                con->AddVertex(x4, y4);
                return;
            }
            if (d2 <= 0) {
                d2 = CalcSqDistance(x2, y2, x1, y1);
            } else if (d2 >= 1) {
                d2 = CalcSqDistance(x2, y2, x4, y4);
            } else {
                d2 = CalcSqDistance(x2, y2, x1 + d2 * dx, y1 + d2 * dy);
            }
            if (d3 <= 0) {
                d3 = CalcSqDistance(x3, y3, x1, y1);
            } else if (d3 >= 1) {
                d3 = CalcSqDistance(x3, y3, x4, y4);
            } else {
                d3 = CalcSqDistance(x3, y3, x1 + d3 * dx, y1 + d3 * dy);
            }
        }
        if (d2 < toleranceSq || d3 < toleranceSq) {
            con->AddVertex(x4, y4);
            return;
        }
        break;

    case 1:
        // p1, p2 and p4 are collinear, p3 is significant.
        if (d3 * d3 <= toleranceSq * (dx * dx + dy * dy)) {
            da1 = fabs(atan2(y4 - y3, x4 - x3) - atan2(y3 - y2, x3 - x2));
            if (da1 >= Pi) {
                da1 = 2 * Pi - da1;
            }
            if (da1 < CurveAngleTolerance) {
                con->AddVertex(x4, y4);
                return;
            }
        }
        break;

    case 2:
        // p1, p3 and p4 are collinear, p2 is significant.
        if (d2 * d2 <= toleranceSq * (dx * dx + dy * dy)) {
            da1 = fabs(atan2(y3 - y2, x3 - x2) - atan2(y2 - y1, x2 - x1));
            if (da1 >= Pi) {
                da1 = 2 * Pi - da1;
            }
            if (da1 < CurveAngleTolerance) {
                con->AddVertex(x4, y4);
                return;
            }
        }
        break;

    case 3:
        // The regular case.
        if ((d2 + d3) * (d2 + d3) <= toleranceSq * (dx * dx + dy * dy)) {
            k = atan2(y3 - y2, x3 - x2);
            da1 = fabs(k - atan2(y2 - y1, x2 - x1));
            da2 = fabs(atan2(y4 - y3, x4 - x3) - k);
            if (da1 >= Pi) {
                da1 = 2 * Pi - da1;
            }
            if (da2 >= Pi) {
                da2 = 2 * Pi - da2;
            }
            if (da1 + da2 < CurveAngleTolerance) {
                con->AddVertex(x4, y4);
                return;
            }
        }
        break;
    }

    // Continue the subdivision.
    TessellateCubicRecursively(con, toleranceSq, x1, y1, x12, y12, x123, y123, x1234, y1234, level + 1);
    TessellateCubicRecursively(con, toleranceSq, x1234, y1234, x234, y234, x34, y34, x4, y4, level + 1);
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_TessellateCubicRecursively

// @f4 0x1423956d0  Scaleform/render/Render_TessCurves.cpp:136
namespace ns_Scaleform_Render_TessellateQuadCurve {
namespace Scaleform
{
namespace Render
{

// Shape tessellation target interface; GetLastX/GetLastY are the third and
// fourth virtual slots.  // src: PDB 1.10.155
class TessBase
{
public:
    virtual void dtr_TessBase();
    virtual void Clear();
    virtual float GetLastX();
    virtual float GetLastY();
};

// Curve tolerance settings.  // src: PDB 1.10.155
struct ToleranceParams
{
    float Epsilon;
    float CurveTolerance;
};

// Scaleform::Render::TestQuadCollinearity  // src: PDB 1.10.155
bool TestQuadCollinearity(TessBase* con, const ToleranceParams* param, float x1, float y1, float x2,
                   float y2, float x3, float y3);

// Scaleform::Render::TessellateQuadRecursively  // src: PDB 1.10.155
void TessellateQuadRecursively(TessBase* con, float tolerance, float x1, float y1, float x2, float y2,
                   float x3, float y3, int depth);

// TessellateQuadCurve: appends a quadratic curve segment to the tessellation,
// splitting the segment when its chord is not collinear with the end points.
//  // src: PDB 1.10.155
void TessellateQuadCurve(TessBase* con, const ToleranceParams* param, float x2, float y2,
                         float x3, float y3)
{
    float x1 = con->GetLastX();
    float y1 = con->GetLastY();

    if (!TestQuadCollinearity(con, param, x1, y1, x2, y2, x3, y3))
    {
        float tolerance = param->CurveTolerance * 0.25f;
        TessellateQuadRecursively(con, tolerance * tolerance, x1, y1, x2, y2, x3, y3, 0);
    }
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_TessellateQuadCurve

// @f4 0x1423957e0  Scaleform/render/Render_TessCurves.cpp:97
namespace ns_Scaleform_Render_TessellateQuadRecursively {
// Tessellation target for Scaleform curve flattening.
// src: PC_PDB_2019 0x1423957e0
class TessBase
{
public:
    virtual ~TessBase();
    virtual void BeginPrimitive();
    virtual void EndPrimitive();
    virtual void ReserveVertices(unsigned int count);
    virtual void AddVertex(float x, float y);
};

namespace Scaleform
{
namespace Render
{
// Recursively flattens the quadratic segment (x1,y1)-(x2,y2)-(x3,y3) into
// line segments, then emits the shared end point.
void TessellateQuadRecursively(TessBase* con, float toleranceSq,
                               float x1, float y1, float x2, float y2,
                               float x3, float y3, int level)
{
    float cross = (y3 - y1) * (x2 - x3) - (x3 - x1) * (y2 - y3);
    float dist = cross < 0.0f ? -cross : cross;
    while (dist != 0.0f)
    {
        float dx = x3 - x1;
        float dy = y3 - y1;
        if ((dy * dy + dx * dx) * toleranceSq >= dist * dist)
            break;
        if (level >= 12)
            break;
        ++level;
        float xm1 = (x1 + x2) * 0.5f;
        float ym1 = (y1 + y2) * 0.5f;
        float x2m = (x2 + x3) * 0.5f;
        float y2m = (y2 + y3) * 0.5f;
        float ym = (ym1 + y2m) * 0.5f;
        float xm = (xm1 + x2m) * 0.5f;
        TessellateQuadRecursively(con, toleranceSq, x1, y1, xm1, ym1, xm, ym,
                                 level);
        y1 = ym;
        x1 = xm;
        x2 = x2m;
        y2 = y2m;
        dist = (y3 - y1) * (x2 - x3) - (x3 - x1) * (y2 - y3);
        dist = dist < 0.0f ? -dist : dist;
    }
    con->AddVertex(x3, y3);
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TessellateQuadRecursively

// @f4 0x142395a20  Scaleform/render/Render_TessCurves.cpp:36
namespace ns_Scaleform_Render_TestQuadCollinearity {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TessCurves.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142395a20
extern "C" float sqrtf(float x);

namespace Scaleform { namespace Render {
struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline CoordType AbsCrossProduct(CoordType x1, CoordType y1,
                                 CoordType x2, CoordType y2,
                                 CoordType x,  CoordType y)
{
    CoordType c = (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
    return (c < 0.0f) ? -c : c;
}
inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
inline CoordType SqDistance(CoordType x1, CoordType y1,
                            CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return dx*dx + dy*dy;
}
}}}
namespace Scaleform { namespace Render {
class TessBase
{
public:
    virtual ~TessBase() ;
    virtual void        Clear() = 0;
    virtual CoordType   GetLastX() const = 0;
    virtual CoordType   GetLastY() const = 0;
    virtual void        AddVertex(CoordType x, CoordType y) = 0;
};
}}
namespace Scaleform { namespace Render {
bool TestQuadCollinearity(TessBase* con, const ToleranceParams& param,
                          CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2,
                          CoordType x3, CoordType y3)
{
    CoordType da = Math2D::SqDistance(x1, y1, x3, y3);
    CoordType d  = Math2D::AbsCrossProduct(x1, y1, x3, y3, x2, y2);
    CoordType collinearityTolerance = param.CollinearityTolerance / 4;
    if(d * d <= collinearityTolerance * collinearityTolerance * da)
    {
        if(da == 0) d = 2;
        else        d = ((x2 - x1)*(x3 - x1) + (y2 - y1)*(y3 - y1)) / da;
        if(d < 0 || d > 1)
        {
            CoordType d1 = Math2D::Distance(x1, y1, x2, y2);
            CoordType d2 = Math2D::Distance(x2, y2, x3, y3) + d1;
            if(d2 != 0)
            {
                CoordType t    = d1 / d2;
                CoordType x12  = x1 + t*(x2 - x1);
                CoordType y12  = y1 + t*(y2 - y1);
                CoordType x23  = x2 + t*(x3 - x2);
                CoordType y23  = y2 + t*(y3 - y2);
                con->AddVertex(x12 + t*(x23 - x12), y12 + t*(y23 - y12));
            }
        }
        con->AddVertex(x3, y3);
        return true;
    }
    return false;
}
}}
}   // namespace ns_Scaleform_Render_TestQuadCollinearity
