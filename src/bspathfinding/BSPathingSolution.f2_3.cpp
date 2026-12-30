// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14249dde0  bspathfinding/BSPathingSolution.cpp:266
class __declspec(align(16)) NiPoint3A : public NiPoint3 { public: void Set(const NiPoint3& p) { x=p.x; y=p.y; z=p.z; } };
extern NiPoint3 NiPoint3_ZERO;
extern float real_7f7fffff;
class BSPathingSpline {
    NiPoint3 start,end,tangentA,tangentB,offset; float scale;
public:
    BSPathingSpline():start(NiPoint3_ZERO),end(NiPoint3_ZERO),tangentA(NiPoint3_ZERO),tangentB(NiPoint3_ZERO),offset(NiPoint3_ZERO),scale(real_7f7fffff) {}
    void SetKeys(const NiPoint3&,const NiPoint3&,const NiPoint3&,const NiPoint3&,bool);
    void Interpolate(float,NiPoint3&);
};
struct BSPathingNode { NiPoint3 position; char pathData[44]; NiPoint3 tangent; unsigned flags; };
class BSPathingSolution {
    char virtualNodes[144]; BSTArrayHeapAllocator currentNodes; BSTArrayBase nodeCount;
    const BSPathingNode& node(unsigned i) const { return static_cast<const BSPathingNode*>(currentNodes.data)[i]; }
public: bool ComputeLocationFromParameter(float,NiPoint3A&) const;
};
// src: PC_PDB_2019 0x14249dde0
bool BSPathingSolution::ComputeLocationFromParameter(float afCurrentSplineParameter,NiPoint3A& arOutLoc) const {
    unsigned last = nodeCount.size - 1;
    int index = static_cast<int>(afCurrentSplineParameter);
    float fraction = afCurrentSplineParameter - index;
    bool valid = index >= 0;
    if (valid) {
        if (index < static_cast<int>(last)) {
            BSPathingSpline spline;
            const BSPathingNode& a = node(index);
            const BSPathingNode& b = node(index+1);
            spline.SetKeys(a.position,a.tangent,b.position,b.tangent,false);
            spline.Interpolate(fraction,arOutLoc);
        } else {
            arOutLoc.Set(node(last).position);
            valid = index == static_cast<int>(last) && fraction == 0.0f;
        }
    } else arOutLoc.Set(node(last).position);
    return valid;
}
