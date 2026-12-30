// BSShaderManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class BSFogProperty;
class BSReloadShaderI;
class BSShader;
class BSShaderAccumulator;
class NiAVObject;
class NiColor;
class NiTexture;
class ShadowSceneNode;
struct tagRECT;

class NiNode;
class BSShaderManager
{
public:
    // src: PC_PDB_2019
    enum etRenderMode
    {
        BSSM_RENDER_NORMAL,
        BSSM_RENDER_NUMLIGHTS,
        BSSM_RENDER_NUMNONSHADOWLIGHTS,
        BSSM_RENDER_NUMSHADOWLIGHTS,
        BSSM_RENDER_NUMPASSES,
        BSSM_RENDER_SINGLEPASS,
        BSSM_RENDER_TEXUSAGE,
        BSSM_RENDER_DEGRADE,
        BSSM_RENDER_FADE,
        BSSM_RENDER_SHADOWSPLITDEBUG,
        BSSM_RENDER_TEXSIZE,
        BSSM_RENDER_FADENODETRIDEBUG,
        BSSM_RENDER_OVERDRAW,
        BSSM_RENDER_DEPTHPREPASS,
        BSSM_RENDER_OCCLUSION_MAP,
        BSSM_RENDER_SHADOWMAP,
        BSSM_RENDER_SHADOWMAP_DIR,
        BSSM_RENDER_SHADOWMAP_PB,
        BSSM_RENDER_LOCALMAP,
        BSSM_RENDER_FROZEN,
        BSSM_RENDER_SCREEN_SPLATTER,
        BSSM_RENDER_LODONLYNONOISE,
        BSSM_RENDER_SILHOUETTELOD,
        BSSM_RENDER_SILHOUETTE,
        BSSM_RENDER_DEFERRED_GBUFFER,
        BSSM_RENDER_DEFERRED_GB_0,
        BSSM_RENDER_DEFERRED_GB_DEBUGSTART = 0x19,
        BSSM_RENDER_DEFERRED_GB_1,
        BSSM_RENDER_DEFERRED_GB_2,
        BSSM_RENDER_DEFERRED_GB_3,
        BSSM_RENDER_DEFERRED_GB_4,
        BSSM_RENDER_DEFERRED_GB_5,
        BSSM_RENDER_DEFERRED_GB_DEBUGEND = 0x1e,
        BSSM_RENDER_DEFERRED_GB_ALL,
        BSSM_RENDER_LIGHTVIS,
        BSSM_RENDER_VATS_MASK,
        BSSM_RENDER_VATS_MASK_DEBUG,
        BSSM_RENDER_VATS_MASK_PREPASS,
        BSSM_RENDER_VATS_QUERY,
        BSSM_RENDER_MAP_MAKER,
        BSSM_RENDER_SIMPLE_LIGHTING,
        BSSM_RENDER_COUNT,
    };

    // src: PC_PDB_2019
    enum ShaderEnum
    {
        BSSM_SHADER_EFFECT,
        BSSM_SHADER_UTILITY,
        BSSM_SHADER_DISTANTTREE,
        BSSM_SHADER_PARTICLE,
        BSSM_SHADER_DFPREPASS,
        BSSM_SHADER_DFLIGHT,
        BSSM_SHADER_DFCOMPOSITE,
        BSSM_SHADER_SKY,
        BSSM_SHADER_LIGHTING,
        BSSM_SHADER_BLOODSPLATTER,
        BSSM_SHADER_WATER,
        BSSM_SHADER_FACE_CUSTOMIZATION,
        BSSM_SHADER_IMAGESPACE,
        BSSM_SHADER_COUNT,
    };

    static BSShader *GetShader(const int);
    static void Initialize();
    static void GarbageCollectorAdd(NiAVObject *);
    static void UpdateTimers(bool);
    static void SetInterior(bool);
    static unsigned int QTextureTransformBufferIndex();
    static ShadowSceneNode *GetShadowSceneNode(int);
    static void SetFogProperty(int, BSFogProperty *);
    static BSFogProperty *GetFogProperty(int);
    static void GetTexture(const char *, bool, NiPointer<NiTexture> &, bool, bool, bool);
    static void SetRenderMode(unsigned int);
    static void SetFlatAmbientColor(const NiColor &);
    static void RegisterShaderLoader(const char *, BSReloadShaderI *);
    static void SetLoadedRange(tagRECT *);
    static BSShaderAccumulator *GetCurrentAccumulator();
    static void ClearAllShaderPassStages();
    static void SetFOV(float);
    static bool StartMapForInstancing();
    static void FinishInstancing();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void Free(bool);
    static void Reinitialize();
    static void RegisterStreamables();
    static void *GetShaderErrorCallback();
    static bool QGarbageCollectorCallbackSet();
    static float GetTimer(int);
    static float GetTimer(bool);
    static bool GetInterior();
    static void SetEmittanceRecurse(NiAVObject *, const NiColor &);
    static void SetExternalEmittanceRecurse(NiAVObject *, NiColor *);
    static bool GetLiteBrite();
    static unsigned int QTextureTransformFlipMode();
    static void SetCurrentSceneGraph(unsigned char);
    static void SetShadowSceneNode(int, ShadowSceneNode *);
    static bool ReloadTexture(const char *);
    static bool IsDepthRenderMode(unsigned int);
    static bool IsSilhouetteRenderMode(unsigned int);
    static int GetDebugMode();
    static void SetDirectionalAmbientColors(void *, const NiColor &, float);
    static void GetDirectionalAmbientColors(void *, bool);
    static void SetLocalDirectionalAmbientColors(void *);
    static void GetLocalDirectionalAmbientColors(void *, bool);
    static void UpdateSLIMode();
    static void ReloadShaders(const char *);
    static void ReloadShaders(bool);
    static void UnregisterShaderLoader(const char *);
    static void ClearAllRenderPasses();
    static void SetCurrentAccumulator(BSShaderAccumulator *);
    static void RecursiveSetForcedDarkness(NiAVObject *, float);
    static void AddToMapForInstancing(NiNode *);
};   // 0x1
