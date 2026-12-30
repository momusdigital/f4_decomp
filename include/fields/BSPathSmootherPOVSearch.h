#pragma once
// The members of BSPathSmootherPOVSearch by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSPathSmootherPOVSearch
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x4];
    void *NodeHeap_Arena_pHead;   // 0x10
    void *NodeHeap_Arena_ppTail;   // 0x18
    void *NodeHeap_Arena_pCurr;   // 0x20
    void *NodeHeap_Arena_pAvail;   // 0x28
    void *NodeHeap_Arena_pCurrAddPos;   // 0x30
    void *NodeHeap_Arena_pCurrHeadPos;   // 0x38
    unsigned int NodeHeap_Arena_Size;   // 0x40
    char pad44[0xc];
    unsigned int AStarNodeMap_uiActiveEntry;   // 0x50
    unsigned int AStarNodeMap_uiAllocatedSize;   // 0x54
    void *AStarNodeMap_pRoot;   // 0x58
    void *AStarNodeMap_pAvailNodes;   // 0x60
    float SearchQueue_fMaxFitness;   // 0x68
    char pad6c[0xa4];
    void *pBestNodeSoFar;   // 0x110
    void *pLastSearchedNode;   // 0x118
    void *pStartAStarNode;   // 0x120
    __int64 SearchTimer_iStartTime;   // 0x128
    __int64 SearchTimer_iTargetTime;   // 0x130
    char pad138[0x68];
    unsigned int ConnectedNodes_iSize;   // 0x1a0
    char pad1a4[0x4];
    bool bIsRunningInTasklet;   // 0x1a8
    char pad1a9[0x7];
    void *rRequest;   // 0x1b0
    void *StartTriLocation_pNavMesh;   // 0x1b8
    unsigned short StartTriLocation_usTriangle;   // 0x1c0
    char pad1c2[0x6];
    float StartTriLocation_Location_x;   // 0x1c8
    float StartTriLocation_Location_y;   // 0x1cc
    float StartTriLocation_Location_z;   // 0x1d0
    char pad1d4[0x4];
    void *GoalTriLocation_pNavMesh;   // 0x1d8
    unsigned short GoalTriLocation_usTriangle;   // 0x1e0
    char pad1e2[0x6];
    float GoalTriLocation_Location_x;   // 0x1e8
    float GoalTriLocation_Location_y;   // 0x1ec
    float GoalTriLocation_Location_z;   // 0x1f0
    char pad1f4[0x4];
    void *rPreferredRayCast;   // 0x1f8
    void *rRayValidator;   // 0x200
    void *rNodeGenerator;   // 0x208
    void *rTriangles;   // 0x210
    void *rEdges;   // 0x218
    void *rBadNodes;   // 0x220
    void *LeftPOVs_pScrapHeap;   // 0x228
    void *LeftPOVs_pBuffer;   // 0x230
    unsigned int LeftPOVs_uiAllocSize;   // 0x238
    char pad23c[0x4];
    unsigned int LeftPOVs_iSize;   // 0x240
    char pad244[0x4];
    void *RightPOVs_pScrapHeap;   // 0x248
    void *RightPOVs_pBuffer;   // 0x250
    unsigned int RightPOVs_uiAllocSize;   // 0x258
    char pad25c[0x4];
    unsigned int RightPOVs_iSize;   // 0x260
    char pad264[0x4];
    void *AvoidNodePOVs_pScrapHeap;   // 0x268
    void *AvoidNodePOVs_pBuffer;   // 0x270
    unsigned int AvoidNodePOVs_uiAllocSize;   // 0x278
    char pad27c[0x4];
    unsigned int AvoidNodePOVs_iSize;   // 0x280
    char pad284[0x4];
    void *StartEdgeHelperPOVs_pScrapHeap;   // 0x288
    void *StartEdgeHelperPOVs_pBuffer;   // 0x290
    unsigned int StartEdgeHelperPOVs_uiAllocSize;   // 0x298
    char pad29c[0x4];
    unsigned int StartEdgeHelperPOVs_iSize;   // 0x2a0
    char pad2a4[0x4];
    void *GoalEdgeHelperPOVs_pScrapHeap;   // 0x2a8
    void *GoalEdgeHelperPOVs_pBuffer;   // 0x2b0
    unsigned int GoalEdgeHelperPOVs_uiAllocSize;   // 0x2b8
    char pad2bc[0x4];
    unsigned int GoalEdgeHelperPOVs_iSize;   // 0x2c0
    char pad2c4[0x4];
    void *AvoidNodeHelpers_pScrapHeap;   // 0x2c8
    void *AvoidNodeHelpers_pBuffer;   // 0x2d0
    unsigned int AvoidNodeHelpers_uiAllocSize;   // 0x2d8
    char pad2dc[0x4];
    unsigned int AvoidNodeHelpers_iSize;   // 0x2e0
    char pad2e4[0x4];
    void *pStartPov;   // 0x2e8
    void *pGoalPov;   // 0x2f0
    void *pTracker;   // 0x2f8
};
}
