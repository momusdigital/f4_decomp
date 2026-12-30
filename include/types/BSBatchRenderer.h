// BSBatchRenderer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSRenderPass;
class BSShader;
class NiBound;
class NiCamera;
class NiPoint3;
struct PersistentPassList;

class BSBatchRenderer
{
public:
    // src: PC_PDB_2019
    enum GEOMETRY_GROUP_ENUM
    {
        GG_LODLAND,
        GG_LODOBJECTS,
        GG_MULTIINDEX_DECAL,
        GG_OPAQUE_DECAL,
        GG_BLENDED_DECAL,
        GG_REFRACTIVE,
        GG_1ST_PERSON_NONREFRACTIVE,
        GG_FADING,
        GG_NO_SHADOW,
        GG_LOW_ANISO,
        GG_UNDERWATER_FOG,
        GG_SSLR,
        GG_ZONLY,
        GG_POST_ZONLY,
        GG_SKYCLOUDS,
        GG_SMOOTHALPHATEST,
        GG_VATS_MASK_DEPTHONLY,
        GG_VATS_MASK,
        GG_SUN_GLARE,
        GG_BLOODSPLATTER,
        GG_Z_PREPASS,
        GG_WATER_STENCIL,
        GG_WATER_DEPTH,
        GG_COUNT,
        GG_NONE = -1,
    };

    virtual ~BSBatchRenderer();
    void ClearRenderPasses(int, bool, bool);
    void ClearPassGroups();
    static void Draw(BSRenderPass *);
    void RenderBatches(int, bool, unsigned int);
    void RenderBatchesInOrder(int, bool);
    static bool RenderPassImmediately(BSRenderPass *, unsigned int, bool);
    static void RenderPassImmediatelySameTechnique(BSRenderPass *, bool);
    static bool BeginPass(unsigned int, BSShader *);
    static void EndPass();
    bool QPassesWithinRange(int, unsigned int, unsigned int) const;
    static void RenderPassImmediately_Standard(BSRenderPass *, bool);
    static void RenderPassImmediately_Skinned(BSRenderPass *, bool);
    static void RenderPassImmediately_Custom(BSRenderPass *);
    void AddToPassMap(unsigned int &, int, unsigned int);
    void RenderPassImpl(BSRenderPass *, unsigned int, bool);
    void RenderCommandBufferPassesImpl(const int, void *, const unsigned int, const bool);
    static void RenderPersistentPassListImpl(PersistentPassList &, bool);
    static void KillSDM();
    void RegisterPassGeometryGroup(BSRenderPass *, int, bool);
    void RegisterAlphaPass(BSRenderPass *);
    void StartGroupingAlphas(const NiBound &, bool, const NiCamera *, bool);
    void StopGroupingAlphas();
    void SortGroupingAlphaGroups();
    float GetNextAlphaDepth(const NiPoint3 &, float);
    void RenderNextAlpha(const NiPoint3 &, float, float);
    void ClearAlphaLists();
    void RegisterPass(BSRenderPass *);
    void RegisterGeometryGroupPass(BSRenderPass *, int, void *, bool);
    void RegisterPassImpl(BSRenderPass *);
    void RegisterGeometryGroupPassImpl(BSRenderPass *, int, void *, bool);
    void UpdateCommandBufferPasses(unsigned int, unsigned int, char *, void *);
    void *GetCommandBufferPasses(unsigned int, unsigned int, void *);
    void *AllocateCommandBufferPassesData(unsigned int);

    __declspec(align(8)) uint8_t RenderPassA[0x138];   // BSTArray<BSBatchRenderer::PassGroup,BSTArrayHeapAllocator>[312], 0x8
    __declspec(align(8)) uint8_t RenderPassMap[0x1a0];   // BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::PassGr, 0x140
    unsigned int kActivePassIndexListA[13][2];   // 0x2e0
    unsigned int uiCurrentFirstPass;   // 0x348
    unsigned int uiCurrentLastPass;   // 0x34c
    bool bAutoClearPasses;   // 0x350
    void *pGeometryGroupsA[23];   // BSBatchRenderer::GeometryGroup *, 0x358
    void *pAlphaGroup;   // BSBatchRenderer::GeometryGroup *, 0x410
    unsigned int uiGroupingAlphasGroupCount;   // 0x418
    void *pGroupingAlphasGroup;   // BSBatchRenderer::GeometryGroup *, 0x420
    __declspec(align(8)) uint8_t CommandBufferPassesA[0x18];   // BSTArray<BSBatchRenderer::CommandBufferPassesDataEntry,BSTArrayHeapAllocator>, 0x428
    __declspec(align(8)) uint8_t CommandBufferPasses[0x20];   // BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BSBatchRenderer::Comman, 0x440
    void *pBufferPassesCurr;   // BSBatchRenderer::CommandBufferPassesData *, 0x460
    void *pBufferPassesHead;   // BSBatchRenderer::CommandBufferPassesData *, 0x468
    void **ppBufferPassesTail;   // 0x470
    unsigned int BufferPassesCurrAllocFrame;   // 0x478

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void RenderPassInstanceGroup(BSRenderPass *, unsigned int);
    static void InitSDM();
    bool QHasActivePasses(unsigned int) const;
    void ResetGroupingAlphaGroups();
    void *GetNextGroupingAlphasGroup();
    bool IsGroupingAlphas();
    bool IsAlphaGroupZPrePass();
    bool QAutoClearPasses() const;
    void RenderGeometryGroup(int, bool);
    void SortAlphaPasses(const NiCamera *, bool);
    int GetGroupCount(int) const;
    static void ShaderSetup(BSRenderPass *, BSShader *);
    static void ShaderSetup(BSRenderPass *, BSShader *, bool);
};   // 0x480
