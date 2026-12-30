// Functions of bsshader/BSShaderSDM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14289c380  bsshader/BSShaderSDM.cpp:82
extern uint8_t bShaderInitialized;

void BSMaterialDB_KillSDM();
void BSPrecomputedVisibility_KillSDM();
void BSFadeNode_KillSDM();
void BSShaderUtil_KillSDM();
void BSLightingShaderMaterial_DestroyDefault();
void BSShaderMaterial_DestroyDefault();
void BSDFPrePassShader_KillSDM();
void BSRenderPass_KillSDM();
void BSEffectShaderMaterial_DestroyDefault();
void BSDFCompositeShaderEnvmapAccumulator_Kill();

void BSShaderSDM_KillSDM()
{
    if (bShaderInitialized != 0) {
        BSMaterialDB_KillSDM();
        BSPrecomputedVisibility_KillSDM();
        BSDFCompositeShaderEnvmapAccumulator_Kill();
        BSFadeNode_KillSDM();
        BSShaderUtil_KillSDM();
        BSRenderPass_KillSDM();
        bShaderInitialized = 0;
        BSShaderMaterial_DestroyDefault();
        BSEffectShaderMaterial_DestroyDefault();
        BSLightingShaderMaterial_DestroyDefault();
        BSDFPrePassShader_KillSDM();
    }
}

// @f4 0x14289c3f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderSDM_lambda_90573464_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderSDM_lambda_90573464_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSShaderSDM_lambda_90573464_operator_call

// @f4 0x14289c470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderSDM_lambda_08f350f0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderSDM_lambda_08f350f0_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSShaderSDM_lambda_08f350f0_operator_call

// @f4 0x14289c500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderSDM_lambda_d7568ef4_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderSDM_lambda_d7568ef4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderSDM_lambda_d7568ef4_operator_call

// @f4 0x14289c520  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderSDM_lambda_d7568ef4_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x14289c570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderSDM_lambda_27d05ea5_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool BSShaderSDM_lambda_27d05ea5_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderSDM_lambda_27d05ea5_operator_call

// @f4 0x14289c590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderSDM_lambda_27d05ea5_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSShaderSDM_lambda_27d05ea5_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderSDM_lambda_27d05ea5_helper_func_cdecl

// @f4 0x14289c5d0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSMaterialManager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
void* BSMaterialManager_ctor(void*);

void BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSMaterialManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSMaterialManager = BSMaterialManager_ctor(BSTSingletonSDMOpStaticBuffer_BSMaterialManager_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_BSMaterialManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x14289c600  bscore/bstsingleton.h:101
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSMaterialManager_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
void* BSMaterialManager_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSMaterialManager()
{
    if (BSTSingletonSDMBase_pinstanceS_BSMaterialManager == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSMaterialManager = BSMaterialManager_ctor(BSTSingletonSDMOpStaticBuffer_BSMaterialManager_QBuffer_cBuffer);
    }
}
