#pragma once
// The members of BSCullingGroup by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSCullingGroup
{
    char pad00[0x60];
    void *kP1SubGroupA_pHead;   // 0x60
    void *kP1SubGroupA_ppTail;   // 0x68
    void *kP1SubGroupA_pCurr;   // 0x70
    void *kP1SubGroupA_pAvail;   // 0x78
    void *kP1SubGroupA_pCurrAddPos;   // 0x80
    void *kP1SubGroupA_pCurrHeadPos;   // 0x88
    unsigned int kP1SubGroupA_Size;   // 0x90
    char pad94[0x4];
    void *kNodeCuller_pHead;   // 0x98
    void *kNodeCuller_ppTail;   // 0xa0
    void *kNodeCuller_pCurr;   // 0xa8
    void *kNodeCuller_pAvail;   // 0xb0
    void *kNodeCuller_pCurrAddPos;   // 0xb8
    void *kNodeCuller_pCurrHeadPos;   // 0xc0
    unsigned int kNodeCuller_Size;   // 0xc8
    char padcc[0x4];
    void *pCurN;   // 0xd0
    void *kP1GeomCuller_pHead;   // 0xd8
    void *kP1GeomCuller_ppTail;   // 0xe0
    void *kP1GeomCuller_pCurr;   // 0xe8
    void *kP1GeomCuller_pAvail;   // 0xf0
    void *kP1GeomCuller_pCurrAddPos;   // 0xf8
    void *kP1GeomCuller_pCurrHeadPos;   // 0x100
    unsigned int kP1GeomCuller_Size;   // 0x108
    char pad10c[0x4];
    void *pCurP1;   // 0x110
    void *kP2GeomCuller_pHead;   // 0x118
    void *kP2GeomCuller_ppTail;   // 0x120
    void *kP2GeomCuller_pCurr;   // 0x128
    void *kP2GeomCuller_pAvail;   // 0x130
    void *kP2GeomCuller_pCurrAddPos;   // 0x138
    void *kP2GeomCuller_pCurrHeadPos;   // 0x140
    unsigned int kP2GeomCuller_Size;   // 0x148
    char pad14c[0x4];
    void *pCurP2;   // 0x150
    void *pCompoundFrustum;   // 0x158
    void *pCamera;   // 0x160
    bool bUseExistingVis;   // 0x168
    bool bCallFadeNodeOnVisible;   // 0x169
    bool bIgnorePrecull;   // 0x16a
    char pad16b[0x5];
};
}
