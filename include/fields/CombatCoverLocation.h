#pragma once
// The members of CombatCoverLocation by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CombatCoverLocation
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *CoverEdge_hEdge_pNavMeshInfo;   // 0x10
    unsigned short CoverEdge_hEdge_usTriangle;   // 0x18
    char pad1a[0x6];
    int CoverEdge_hEdge_iEdgeIndex;   // 0x20
    char pad24[0x1c];
    float CoverEdge_Normal_x;   // 0x40
    float CoverEdge_Normal_y;   // 0x44
    float CoverEdge_Normal_z;   // 0x48
    float CoverEdge_EdgeVector_x;   // 0x4c
    float CoverEdge_EdgeVector_y;   // 0x50
    float CoverEdge_EdgeVector_z;   // 0x54
    float CoverEdge_fLength;   // 0x58
    unsigned int CoverEdge_uiCoverKey;   // 0x5c
    char pad60[0x8];
    int CoverEdgeSegment_eCoverType;   // 0x68
    unsigned char CoverEdgeSegment_ucMinCoverHeight;   // 0x6c
    unsigned char CoverEdgeSegment_ucMaxCoverHeight;   // 0x6d
    short CoverEdgeSegment_Flags_Flags;   // 0x6e
    char pad70[0x10];
    float CoverLocation_x;   // 0x80
    float CoverLocation_y;   // 0x84
    float CoverLocation_z;   // 0x88
    float AttackLocation_x;   // 0x8c
    float AttackLocation_y;   // 0x90
    float AttackLocation_z;   // 0x94
    float ThreatLocation_x;   // 0x98
    float ThreatLocation_y;   // 0x9c
    float ThreatLocation_z;   // 0xa0
    unsigned int hActor_iBits;   // 0xa4
    int eActorStance;   // 0xa8
    int Flags_Flags;   // 0xac
    float fCoverOffset;   // 0xb0
    float fAttackOffset;   // 0xb4
    unsigned char ucMinHeight;   // 0xb8
    unsigned char ucMaxHeight;   // 0xb9
    char padba[0x6];
};
}
