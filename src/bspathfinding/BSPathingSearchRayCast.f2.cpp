// Functions of bspathfinding/BSPathingSearchRayCast in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x142556ae0  bspathfinding/BSPathingSearchRayCast.cpp:363
// src: PC_PDB_2019 0x142556ae0
struct NiPoint3 { float x,y,z;
    NiPoint3(float a,float b,float c):x(a),y(b),z(c) {}
    NiPoint3& operator=(const NiPoint3& p) { x=p.x; y=p.y; z=p.z; return *this; }
};
struct BSPathingLocation { NiPoint3 position; unsigned char locationData[36]; };
struct BSNavmeshEdgeLocation { void* mesh; unsigned triangle, edge; void* context; NiPoint3 point; unsigned flags; };
template<class T,class Alloc> class BSTArray : public Alloc,public BSTArrayBase {
public: const T& operator[](unsigned i) const { return static_cast<const T*>(data)[i]; }
};
class BSPathingRequest;
class BSPathingSearchRayCast {
public:
    void* vtable;
    BSPathingLocation startLocation,goalLocation;
    BSPathingRequest* request;
    int type;
    NiPoint3 boundsMin,boundsMax;
    void ComputeBounds(const BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>&);
};
template<class T> inline T smaller(T a,T b) { return a < b ? a : b; }
template<class T> inline T larger(T a,T b) { return a > b ? a : b; }
void BSPathingSearchRayCast::ComputeBounds(const BSTArray<BSNavmeshEdgeLocation,BSTArrayHeapAllocator>& aEdges) {
    boundsMin = NiPoint3(FLT_MAX,FLT_MAX,FLT_MAX);
    boundsMax = NiPoint3(-FLT_MAX,-FLT_MAX,-FLT_MAX);
    for (unsigned i = 0; i < aEdges.size; ++i) {
        boundsMin.x = smaller(aEdges[i].point.x,boundsMin.x);
        boundsMin.y = smaller(aEdges[i].point.y,boundsMin.y);
        boundsMin.z = smaller(aEdges[i].point.z,boundsMin.z);
        boundsMax.x = larger(aEdges[i].point.x,boundsMax.x);
        boundsMax.y = larger(aEdges[i].point.y,boundsMax.y);
        boundsMax.z = larger(aEdges[i].point.z,boundsMax.z);
    }
    boundsMin.x = smaller(goalLocation.position.x,boundsMin.x);
    boundsMin.y = smaller(goalLocation.position.y,boundsMin.y);
    boundsMin.z = smaller(goalLocation.position.z,boundsMin.z);
    boundsMax.x = larger(goalLocation.position.x,boundsMax.x);
    boundsMax.y = larger(goalLocation.position.y,boundsMax.y);
    boundsMax.z = larger(goalLocation.position.z,boundsMax.z);
}
