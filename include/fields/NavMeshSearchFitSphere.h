#pragma once
// The members of NavMeshSearchFitSphere by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NavMeshSearchFitSphere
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
    char pad138[0x20];
    unsigned int ConnectedNodes_iSize;   // 0x158
    char pad15c[0x4];
    bool bIsRunningInTasklet;   // 0x160
    char pad161[0x7];
    float SearchCenter_x;   // 0x168
    float SearchCenter_y;   // 0x16c
    float SearchCenter_z;   // 0x170
    float fSearchRadius;   // 0x174
    float fSphereRadius;   // 0x178
    char pad17c[0x4];
    void *keepMeshesAround_pBuffer;   // 0x180
    unsigned int keepMeshesAround_iAllocSize;   // 0x188
    char pad18c[0x4];
    unsigned int keepMeshesAround_iSize;   // 0x190
    char pad194[0x4];
    void *pAvoidNodeArray;   // 0x198
    bool bAllowWaterTriangles;   // 0x1a0
    unsigned char ucActorTraversalFlags;   // 0x1a1
    char pad1a2[0x6];
};
}
