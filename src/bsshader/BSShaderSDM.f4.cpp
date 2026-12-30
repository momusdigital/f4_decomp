// Functions of bsshader/BSShaderSDM in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14289c2b0  bsshader/BSShaderSDM.cpp:54
extern __declspec(thread) int etMemContextS;
extern unsigned char gShaderResourceManagerInstance[];
extern unsigned char bShaderInitialized;
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSMaterialManager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern void* IRendererResourceManager_pInstance;
void BSMaterialDB_InitSDM();
void BSPrecomputedVisibility_InitSDM();
void BSFadeNode_InitSDM();
void BSShaderUtil_InitSDM();
void BSLightingShaderMaterial_CreateDefault();
void BSShaderMaterial_CreateDefault();
void* BSMaterialManager_ctor(void*);
void BSRenderPass_InitSDM();
void BSEffectShaderMaterial_CreateDefault();
void BSDFCompositeShaderEnvmapAccumulator_Init();
void BSLightingShaderPropertyFloatController_InitSDM();
void BSLightingShaderPropertyUShortController_InitSDM();
void BSLightingShaderPropertyColorController_InitSDM();
void BSEffectShaderPropertyFloatController_InitSDM();
void BSEffectShaderPropertyColorController_InitSDM();

struct ScopedTracker {
    int old;
    ScopedTracker(int val) {
        old = etMemContextS;
        etMemContextS = val;
    }
    ~ScopedTracker() {
        etMemContextS = old;
    }
};

void BSShaderSDM_InitSDM()
{
    ScopedTracker tracker(0x18);
    if (bShaderInitialized == 0)
    {
        BSFadeNode_InitSDM();
        BSShaderUtil_InitSDM();
        BSLightingShaderPropertyFloatController_InitSDM();
        BSLightingShaderPropertyUShortController_InitSDM();
        BSLightingShaderPropertyColorController_InitSDM();
        BSEffectShaderPropertyFloatController_InitSDM();
        BSEffectShaderPropertyColorController_InitSDM();
        BSRenderPass_InitSDM();
        if (BSTSingletonSDMBase_pinstanceS_BSMaterialManager == 0)
        {
            BSTSingletonSDMBase_pinstanceS_BSMaterialManager = BSMaterialManager_ctor(BSTSingletonSDMOpStaticBuffer_BSMaterialManager_QBuffer_cBuffer);
        }
        bShaderInitialized = 1;
        BSShaderMaterial_CreateDefault();
        BSEffectShaderMaterial_CreateDefault();
        BSLightingShaderMaterial_CreateDefault();
        IRendererResourceManager_pInstance = gShaderResourceManagerInstance;
        BSMaterialDB_InitSDM();
        BSPrecomputedVisibility_InitSDM();
        BSDFCompositeShaderEnvmapAccumulator_Init();
    }
}
