// BSPathingSolution: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BSNavmeshInfo;
class BSPathingLocation;
class BSPathingNode;
class BSPathingRequest;
class BSPathingStreamRead;
class BSVirtualPathingNode;
struct DistanceFromPointToPathInfo;
class NiPoint3;
class NiPoint3A;

class BSPathingSpline;
class BSPathingStreamWrite;
class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    void Read(BSPathingStreamRead &);
    void Clear();
    bool IsValid() const;
    unsigned int GetVirtualNodeCount() const;
    const BSVirtualPathingNode *GetVirtualNode(unsigned int) const;
    BSVirtualPathingNode *GetVirtualNode(unsigned int);
    const BSVirtualPathingNode *GetLastLoadedVirtualNode() const;
    unsigned int GetNodeCount() const;
    const BSPathingNode *GetNode(unsigned int) const;
    BSPathingNode *GetNode(unsigned int);
    const BSPathingNode *GetFirstNode() const;
    BSPathingNode *GetFirstNode();
    const BSPathingNode *GetLastNode() const;
    BSPathingNode *GetLastNode();
    void SetLoadedVirtualNodeIndices(int, int);
    void ClearCurrentDetailedPath();
    float ComputeVirtualPathLength(unsigned int, unsigned int) const;
    float ComputeVirtualPathLength() const;
    float ComputeVirtualDistanceBetweenParameters(float, float) const;
    float ComputeDetailedPathLength() const;
    float ComputeTotalPathLength() const;
    float ComputeDistanceBetweenParameters(float, float) const;
    float ComputeDistanceToParameter(float) const;
    bool ComputeLocationFromParameter(float, NiPoint3A &) const;
    bool FindPointOnPath(float, float, bool, float &, NiPoint3A &, float) const;
    bool FindPointOnPathOnCylinder(const NiPoint3 &, float, float, float, bool, float &, NiPoint3 &, float);
    bool FindTangentOnPath(float, NiPoint3 &) const;
    bool FindTangentAndAccelerationOnPath(float, NiPoint3A &, NiPoint3A &) const;
    void FindClosestPointOnPath(const NiPoint3 &, float, float &, NiPoint3 &);
    void FindClosestPointOnPath(const NiPoint3 &, NiPoint3 &);
    void FindClosestPointOnPathXY(const NiPoint3 &, float, float &, NiPoint3 &);
    bool FindClosestPointOnVirtualPath(BSPathingLocation &, BSPathingLocation &, float &);
    float GetSplineParametersFromPercentage(float, float, unsigned int &) const;
    void GetPrevAndNextNodeIndex(float, int &, int &) const;
    void ComputeApproxLocationForDistance(float, NiPoint3 &) const;
    void ComputeApproxLocationForDistance(float, float, float &, NiPoint3 &) const;
    bool ComputeApproxLocationForParameter(float, BSPathingLocation &) const;
    bool FindPointOnVirtualPath(float, float, bool, float &, BSPathingLocation &) const;
    void CopyTo(BSPathingSolution *) const;
    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation &, DistanceFromPointToPathInfo &);
    float FindMaximumSpeedAtParameter(const float, const float, const float, const float, const float, const float);
    float FindMaximumSpeedAtDistanceAheadOfParameter(const float, const float, const float, const float, const float);
    float FindMinimumTurnRadius(float, float);
    unsigned int AddVirtualPathingNode(const BSPathingLocation &, unsigned char);
    unsigned int AddVirtualPathingNode(const NiPoint3 &, const BSNavmeshInfo *);
    unsigned int AddVirtualPathingNode(const BSNavmeshInfo *);
    unsigned int AddVirtualPathingNode(const BSPathingLocation &);
    unsigned int AddPathingNode(const BSPathingNode &);
    unsigned int AddPathingNode(const BSPathingLocation &, const NiPoint3 &);
    void ClearCurrentPathingNodes();
    void SmoothHeights(const BSPathingRequest *);
    void TrimPath(float);
    void TrimPath(const NiPoint3 &);

    __declspec(align(8)) uint8_t VirtualPathingNodes[0x80];   // BSTSmallArray<BSVirtualPathingNode,2>, 0x8
    int iFirstLoadedVirtualNodeIndex;   // 0x88
    int iLastLoadedVirtualNodeIndex;   // 0x8c
    BSTArray<BSPathingNode,BSTArrayHeapAllocator> CurrentPathingNodes;   // 0x90
    float fGoalRadius;   // 0xa8
    bool bIncompletePath;   // 0xac
    bool bRequestGoalUnused;   // 0xad

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Write(BSPathingStreamWrite &) const;
    unsigned int GetType() const;
    static unsigned int GetClassType();
    float ComputeDistanceToNode(unsigned int) const;
    void PresizeVirtualPathingNodes(unsigned int);
    unsigned int InsertPathingNode(const unsigned int, const BSPathingNode &);
    void MakeSplineForNodes(unsigned int, BSPathingSpline &) const;
    unsigned int GetVirtualPathingNodeIndex(const BSVirtualPathingNode *) const;
};   // 0xb0
