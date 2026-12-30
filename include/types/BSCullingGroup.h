// BSCullingGroup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSCompoundFrustum;
class BSCuller;
class BSFadeNode;
class BSGeometry;
class BSShaderAccumulator;
class NiAVObject;
class NiBound;
class NiCamera;
class NiFrustumPlanes;

class NiNode;
class BSCullingGroup
{
public:
    void SetCamera(const NiCamera *);
    void SetClipPlanes(const NiFrustumPlanes &);
    void SetCompoundFrustum(BSCompoundFrustum *);
    void StartAdding(const NiCamera *);
    void Add(NiAVObject *, const NiBound &, const unsigned int);
    void Add(NiAVObject *, const NiBound &);
    void Add(NiAVObject *);
    void Process(bool);
    void AccumulatePasses(BSShaderAccumulator *) const;
    void Cleanup(bool, bool);
    void Reset();
    void ProcessNodeCuller(BSCuller &, void *);
    void AddP1FadeNode(BSFadeNode *, void *);
    void AddP1(BSGeometry *, const NiBound &, bool, bool, bool, void *);

    __declspec(align(8)) uint8_t pCullingPlanes[0x60];   // DirectX::XMFLOAT4A[96], 0x0
    __declspec(align(8)) uint8_t kP1SubGroupA[0x38];   // BSTObjectArena<CullingJob::SubGroup,BSCullingGroup::CullerArenaAlloc,16>, 0x60
    __declspec(align(8)) uint8_t kNodeCuller[0x38];   // BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>, 0x98
    BSCuller *pCurN;   // 0xd0
    __declspec(align(8)) uint8_t kP1GeomCuller[0x38];   // BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>, 0xd8
    BSCuller *pCurP1;   // 0x110
    __declspec(align(8)) uint8_t kP2GeomCuller[0x38];   // BSTObjectArena<BSCuller,BSCullingGroup::CullerArenaAlloc,1>, 0x118
    BSCuller *pCurP2;   // 0x150
    BSCompoundFrustum *pCompoundFrustum;   // 0x158
    const NiCamera *pCamera;   // 0x160
    bool bUseExistingVis;   // 0x168
    bool bCallFadeNodeOnVisible;   // 0x169
    bool bIgnorePrecull;   // 0x16a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QCallFadeNodeOnVisible() const;
    const NiCamera *QCamera() const;
    static void InitSDM();
    static void KillSDM();
    void AddP1Node(NiNode *, void *);
};   // 0x170
