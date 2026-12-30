// src: PC_PDB_2019 0x1400cec00
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"

// src: PC_PDB_2019 _D3DMATRIX/D3DXMATRIX. Their SDK headers are absent.
struct _D3DMATRIX {
    union {
        struct {
            float _11, _12, _13, _14;
            float _21, _22, _23, _24;
            float _31, _32, _33, _34;
            float _41, _42, _43, _44;
        };
        float m[4][4];
    };
};
struct D3DXMATRIX : public _D3DMATRIX {};
// src: PC_PDB_2019 enum identity; enumerator names are unavailable here.
enum SPLINE_TYPE : int {};

// src: PC_PDB_2019 BSSpline,96 bytes with the real owning control-point array.
class BSSpline {
public:
    template<class Point>
    void Interpolate(const Point& aP0, const Point& aP1, const Point& aP2,
        const Point& aP3, float t, Point& arSplinePos, Point& arTangentVec) const;

    BSTArray<NiPoint3, BSTArrayHeapAllocator> ControlPoints;
    SPLINE_TYPE eSplineType;
    D3DXMATRIX fBasisMatrix;
};
static_assert(sizeof(BSSpline) == 96 && sizeof(D3DXMATRIX) == 64, "spline layout");

template<>
void BSSpline::Interpolate<NiPoint3>(const NiPoint3& aP0, const NiPoint3& aP1,
    const NiPoint3& aP2, const NiPoint3& aP3, float t,
    NiPoint3& arSplinePos, NiPoint3& arTangentVec) const
{
    NiPoint3 b0 = aP0 * fBasisMatrix._11 + aP1 * fBasisMatrix._12
        + aP2 * fBasisMatrix._13 + aP3 * fBasisMatrix._14;
    NiPoint3 b1 = aP0 * fBasisMatrix._21 + aP1 * fBasisMatrix._22
        + aP2 * fBasisMatrix._23 + aP3 * fBasisMatrix._24;
    NiPoint3 b2 = aP0 * fBasisMatrix._31 + aP1 * fBasisMatrix._32
        + aP2 * fBasisMatrix._33 + aP3 * fBasisMatrix._34;
    NiPoint3 b3 = aP0 * fBasisMatrix._41 + aP1 * fBasisMatrix._42
        + aP2 * fBasisMatrix._43 + aP3 * fBasisMatrix._44;
    arSplinePos = ((b0 * t + b1) * t + b2) * t + b3;
    arTangentVec = (b0 * 3.0f * t + b1 * 2.0f) * t + b2;
}
