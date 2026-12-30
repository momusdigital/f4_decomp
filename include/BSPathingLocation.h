// BSPathingLocation.h: BSPathingLocation (bspathfinding/bspathinglocation.h, class, 0x30)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"

class BSNavmeshInfo;
class BSTArrayHeapAllocator;
template<class T0, class T1> class BSTArray;

struct BSFastNavmeshTriLocation;
class BSNavmesh;
class BSPathingStreamRead;
class BSPathingStreamWrite;
struct FindTriangleForLocationFilter;
class NiPoint2;
class NiPoint3;
class BSPathingLocation
{
public:
    NiPoint3 Location;   // 0x0
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetNavMeshInfo(const BSNavmeshInfo *);
    void SetLocation(const NiPoint3 &);
    void SetTriangleIndex(unsigned short);
    bool GetNavMeshZRange(NiPoint2 &) const;
    const NiPoint3 &GetLocation() const;
    const BSNavmeshInfo *GetBestNavMeshInfo() const;
    BSNavmesh *GetNavMesh() const;
    bool GetNavMeshAndTriangle(BSNavmesh *&, unsigned short &) const;
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation &) const;
    bool HasNavMeshData() const;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter &);
    bool ResolveNavMeshInfo();
    bool ForceResolveNavMeshInfo(FindTriangleForLocationFilter &);
    bool ForceResolveNavMeshInfo();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter &);
    bool ResolveToClosestNavmeshAndTriangle();
    bool ResolveNavMeshInfoOnly();
    bool ResolveNavMeshLocation(FindTriangleForLocationFilter &);
    bool ResolveNavMeshLocation();
    void SetUnused();
    bool GetIsValid() const;
    bool IsLoaded() const;
    void ClearTriangleData();
    bool IsValidLocation(float);
    float GetNavMeshHeightOffset();
    bool IsCloseTo(const BSPathingLocation &, float) const;
    bool IsWaterLocation(bool);
    void SetClientByteMasked(unsigned char, unsigned char);
    void Read(BSPathingStreamRead &);
    void Write(BSPathingStreamWrite &) const;
    void SetupData(const BSPathingLocation &, FindTriangleForLocationFilter &);
    bool AreAllMeshesReachable() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QUnused() const;
    bool QValid() const;
    bool IsAttached() const;
    bool IsTraversable(const unsigned char);
};
