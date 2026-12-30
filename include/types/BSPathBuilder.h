// BSPathBuilder: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "shared/IPathBuilder.h"

class BSNavmeshInfo;
class BSPathingLocation;
class BSPathingSolution;
class BSVirtualPathingNode;
class NiPoint3;
class ScrapHeap;

class BSPathBuilder : public IPathBuilder
{
public:
    virtual ~BSPathBuilder();
    virtual bool BuildPath();
    virtual bool CheckSearchFinished() const;
    int UpdateDetailedPath(unsigned int, const NiPoint3 &);
    void ApplyMeanderSettings();
    bool BuildNavMeshInfoPath(const BSNavmeshInfo *, const BSNavmeshInfo *);
    bool BuildHighLevelPath(const BSNavmeshInfo *, const BSNavmeshInfo *);
    bool FindLoadedNodeIndices(unsigned int, int &, int &);
    bool BuildDetailedPath(unsigned int);
    bool BuildDetailedPathForLoadedVirtualNodes();
    bool BuildNavMeshPathForVirtualNodes(unsigned int, unsigned int);
    bool GetStartLocation(BSVirtualPathingNode *, BSVirtualPathingNode *, BSPathingLocation *);
    bool GetEndLocation(BSVirtualPathingNode *, BSVirtualPathingNode *, BSPathingLocation *);
    bool FindEntryPoint(BSVirtualPathingNode *, BSVirtualPathingNode *, BSPathingLocation &);
    bool FindExitPoint(BSVirtualPathingNode *, BSVirtualPathingNode *, BSPathingLocation &);
    bool FindClosestOpenEdge(BSVirtualPathingNode *, const NiPoint3 &, BSPathingLocation *, bool);
    bool FindClosestOpenEdge(BSPathingLocation, BSPathingLocation &, bool);
    bool TryBuildStraightPath(BSPathingLocation &, BSPathingLocation &);
    bool CheckStraightPath(BSPathingLocation &, BSPathingLocation &) const;
    bool ValidateCurvatureOrClearTangentAtNode(BSPathingSolution &, const unsigned int, const float);

    BSPathingLocation StartLocation;   // 0x8
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x38
    __declspec(align(8)) uint8_t spSolution[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x40
    ScrapHeap *pScrapHeap;   // 0x48
    bool bPathUpdate;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int UpdatePathMoveToLow();
    int UpdatePathMoveToHigh(unsigned int);
    bool BuildStraightPathForVirtualNodes(unsigned int, unsigned int);
};   // 0x58
