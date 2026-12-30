// Functions of game/script/bindings/BGSAllGameBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x1413e6bc0  game/script/bindings/BGSAllGameBindings.cpp:18
struct ScriptVirtualMachine;

extern void GameScript_BindTESFormTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindAlchemyItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSActionTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSAssociationTypeTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSComponentTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSConstructibleObjectTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSEncounterZoneTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSExplosionTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSHazardTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSHeadPartTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSIdleMarkerTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSImpactDataSetTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSInstanceNamingRulesTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSKeywordTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSLocationTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSLocationRefTypeTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSMessageTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSMusicTypeTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSNoteTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSOutfitTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSProjectileTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSReferenceEffectTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSceneTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSShaderParticleGeometryDataTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundCategoryTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundCategorySnapshotTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundOutputTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSTerminalTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSTalkingActivatorTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSTextureSetTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSVoiceTypeTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindEffectSettingTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindEnchantmentItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindIngredientItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindSpellItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindScrollItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESAmmoTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESClassTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESCombatStyleTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESEffectShaderTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFactionTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFloraTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFurnitureTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESGlobalTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESIdleFormTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESImageSpaceModifierTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESKeyTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevCharacterTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevItemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevSpellTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESNPCTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectACTITypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectARMOTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectBOOKTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectCELLTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectCONTTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectDOORTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectLIGHTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectMISCTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectREFRTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectSTATTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectWEAPTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESPackageTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESQuestTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESRaceTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESShoutTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundDescriptorFormTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESSoulGemTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESTopicTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESTopicInfoTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESWordOfPowerTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActorTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSBaseAliasTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSRefAliasTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSRefCollectionAliasTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSLocAliasTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindListFormTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActiveEffectTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESWeatherTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSPerkTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESWorldSpaceTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSMovableStaticTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBSInputEnableLayerTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActorValueTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindObjectModTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSCameraShotTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindScriptObjectToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindGameToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindUtilityToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindDebugToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindMathToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFormToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectMISCToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSInstanceNamingRulesToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSKeywordToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSLocationToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSMessageToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSMusicTypeToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSReferenceEffectToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSceneToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSShaderParticleGeometryDataToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundCategoryToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundCategorySnapshotToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSTerminalToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindEffectSettingToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESEffectShaderToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFactionToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESFurnitureToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESGlobalToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESImageSpaceModifierToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevCharacterToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESLevSpellToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESNPCToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectACTIToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectCELLToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectREFRToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESObjectWEAPToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESPackageToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESQuestToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSSoundDescriptorFormToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESTopicToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESTopicInfoToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActorToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSBaseAliasToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSRefAliasToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSRefCollectionAliasToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSLocAliasToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindListFormToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindSpellItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindScrollItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActiveEffectToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindTESWeatherToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSPerkToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindIngredientItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindAlchemyItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindEnchantmentItemToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBGSEncounterZoneToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindBSInputEnableLayerToScript(ScriptVirtualMachine** vm);
extern void GameScript_BindActorValueToScript(ScriptVirtualMachine** vm);

void GameScript_BindEverythingToScript(ScriptVirtualMachine** vm) {
    GameScript_BindTESFormTypeToScript(vm);
    GameScript_BindAlchemyItemTypeToScript(vm);
    GameScript_BindBGSActionTypeToScript(vm);
    GameScript_BindBGSAssociationTypeTypeToScript(vm);
    GameScript_BindBGSComponentTypeToScript(vm);
    GameScript_BindBGSConstructibleObjectTypeToScript(vm);
    GameScript_BindBGSEncounterZoneTypeToScript(vm);
    GameScript_BindBGSExplosionTypeToScript(vm);
    GameScript_BindBGSHazardTypeToScript(vm);
    GameScript_BindBGSHeadPartTypeToScript(vm);
    GameScript_BindBGSIdleMarkerTypeToScript(vm);
    GameScript_BindBGSImpactDataSetTypeToScript(vm);
    GameScript_BindBGSInstanceNamingRulesTypeToScript(vm);
    GameScript_BindBGSKeywordTypeToScript(vm);
    GameScript_BindBGSLocationTypeToScript(vm);
    GameScript_BindBGSLocationRefTypeTypeToScript(vm);
    GameScript_BindBGSMessageTypeToScript(vm);
    GameScript_BindBGSMusicTypeTypeToScript(vm);
    GameScript_BindBGSNoteTypeToScript(vm);
    GameScript_BindBGSOutfitTypeToScript(vm);
    GameScript_BindBGSProjectileTypeToScript(vm);
    GameScript_BindBGSReferenceEffectTypeToScript(vm);
    GameScript_BindBGSSceneTypeToScript(vm);
    GameScript_BindBGSShaderParticleGeometryDataTypeToScript(vm);
    GameScript_BindBGSSoundCategoryTypeToScript(vm);
    GameScript_BindBGSSoundCategorySnapshotTypeToScript(vm);
    GameScript_BindBGSSoundOutputTypeToScript(vm);
    GameScript_BindBGSTerminalTypeToScript(vm);
    GameScript_BindBGSTalkingActivatorTypeToScript(vm);
    GameScript_BindBGSTextureSetTypeToScript(vm);
    GameScript_BindBGSVoiceTypeTypeToScript(vm);
    GameScript_BindEffectSettingTypeToScript(vm);
    GameScript_BindEnchantmentItemTypeToScript(vm);
    GameScript_BindIngredientItemTypeToScript(vm);
    GameScript_BindSpellItemTypeToScript(vm);
    GameScript_BindScrollItemTypeToScript(vm);
    GameScript_BindTESAmmoTypeToScript(vm);
    GameScript_BindTESClassTypeToScript(vm);
    GameScript_BindTESCombatStyleTypeToScript(vm);
    GameScript_BindTESEffectShaderTypeToScript(vm);
    GameScript_BindTESFactionTypeToScript(vm);
    GameScript_BindTESFloraTypeToScript(vm);
    GameScript_BindTESFurnitureTypeToScript(vm);
    GameScript_BindTESGlobalTypeToScript(vm);
    GameScript_BindTESIdleFormTypeToScript(vm);
    GameScript_BindTESImageSpaceModifierTypeToScript(vm);
    GameScript_BindTESKeyTypeToScript(vm);
    GameScript_BindTESLevCharacterTypeToScript(vm);
    GameScript_BindTESLevItemTypeToScript(vm);
    GameScript_BindTESLevSpellTypeToScript(vm);
    GameScript_BindTESNPCTypeToScript(vm);
    GameScript_BindTESObjectACTITypeToScript(vm);
    GameScript_BindTESObjectARMOTypeToScript(vm);
    GameScript_BindTESObjectBOOKTypeToScript(vm);
    GameScript_BindTESObjectCELLTypeToScript(vm);
    GameScript_BindTESObjectCONTTypeToScript(vm);
    GameScript_BindTESObjectDOORTypeToScript(vm);
    GameScript_BindTESObjectLIGHTypeToScript(vm);
    GameScript_BindTESObjectMISCTypeToScript(vm);
    GameScript_BindTESObjectREFRTypeToScript(vm);
    GameScript_BindTESObjectSTATTypeToScript(vm);
    GameScript_BindTESObjectWEAPTypeToScript(vm);
    GameScript_BindTESPackageTypeToScript(vm);
    GameScript_BindTESQuestTypeToScript(vm);
    GameScript_BindTESRaceTypeToScript(vm);
    GameScript_BindTESShoutTypeToScript(vm);
    GameScript_BindBGSSoundDescriptorFormTypeToScript(vm);
    GameScript_BindTESSoulGemTypeToScript(vm);
    GameScript_BindTESTopicTypeToScript(vm);
    GameScript_BindTESTopicInfoTypeToScript(vm);
    GameScript_BindTESWordOfPowerTypeToScript(vm);
    GameScript_BindActorTypeToScript(vm);
    GameScript_BindBGSBaseAliasTypeToScript(vm);
    GameScript_BindBGSRefAliasTypeToScript(vm);
    GameScript_BindBGSRefCollectionAliasTypeToScript(vm);
    GameScript_BindBGSLocAliasTypeToScript(vm);
    GameScript_BindListFormTypeToScript(vm);
    GameScript_BindActiveEffectTypeToScript(vm);
    GameScript_BindTESWeatherTypeToScript(vm);
    GameScript_BindBGSPerkTypeToScript(vm);
    GameScript_BindTESWorldSpaceTypeToScript(vm);
    GameScript_BindBGSMovableStaticTypeToScript(vm);
    GameScript_BindBSInputEnableLayerTypeToScript(vm);
    GameScript_BindActorValueTypeToScript(vm);
    GameScript_BindObjectModTypeToScript(vm);
    GameScript_BindBGSCameraShotTypeToScript(vm);
    GameScript_BindScriptObjectToScript(vm);
    GameScript_BindGameToScript(vm);
    GameScript_BindUtilityToScript(vm);
    GameScript_BindDebugToScript(vm);
    GameScript_BindMathToScript(vm);
    GameScript_BindTESFormToScript(vm);
    GameScript_BindTESObjectMISCToScript(vm);
    GameScript_BindBGSInstanceNamingRulesToScript(vm);
    GameScript_BindBGSKeywordToScript(vm);
    GameScript_BindBGSLocationToScript(vm);
    GameScript_BindBGSMessageToScript(vm);
    GameScript_BindBGSMusicTypeToScript(vm);
    GameScript_BindBGSReferenceEffectToScript(vm);
    GameScript_BindBGSSceneToScript(vm);
    GameScript_BindBGSShaderParticleGeometryDataToScript(vm);
    GameScript_BindBGSSoundCategoryToScript(vm);
    GameScript_BindBGSSoundCategorySnapshotToScript(vm);
    GameScript_BindBGSTerminalToScript(vm);
    GameScript_BindEffectSettingToScript(vm);
    GameScript_BindTESEffectShaderToScript(vm);
    GameScript_BindTESFactionToScript(vm);
    GameScript_BindTESFurnitureToScript(vm);
    GameScript_BindTESGlobalToScript(vm);
    GameScript_BindTESImageSpaceModifierToScript(vm);
    GameScript_BindTESLevCharacterToScript(vm);
    GameScript_BindTESLevItemToScript(vm);
    GameScript_BindTESLevSpellToScript(vm);
    GameScript_BindTESNPCToScript(vm);
    GameScript_BindTESObjectACTIToScript(vm);
    GameScript_BindTESObjectCELLToScript(vm);
    GameScript_BindTESObjectREFRToScript(vm);
    GameScript_BindTESObjectWEAPToScript(vm);
    GameScript_BindTESPackageToScript(vm);
    GameScript_BindTESQuestToScript(vm);
    GameScript_BindBGSSoundDescriptorFormToScript(vm);
    GameScript_BindTESTopicToScript(vm);
    GameScript_BindTESTopicInfoToScript(vm);
    GameScript_BindActorToScript(vm);
    GameScript_BindBGSBaseAliasToScript(vm);
    GameScript_BindBGSRefAliasToScript(vm);
    GameScript_BindBGSRefCollectionAliasToScript(vm);
    GameScript_BindBGSLocAliasToScript(vm);
    GameScript_BindListFormToScript(vm);
    GameScript_BindSpellItemToScript(vm);
    GameScript_BindScrollItemToScript(vm);
    GameScript_BindActiveEffectToScript(vm);
    GameScript_BindTESWeatherToScript(vm);
    GameScript_BindBGSPerkToScript(vm);
    GameScript_BindIngredientItemToScript(vm);
    GameScript_BindAlchemyItemToScript(vm);
    GameScript_BindEnchantmentItemToScript(vm);
    GameScript_BindBGSEncounterZoneToScript(vm);
    GameScript_BindBSInputEnableLayerToScript(vm);
    GameScript_BindActorValueToScript(vm);
}

// @f4 0x1413e7040  game/script/bindings/BGSAllGameBindings.cpp:169
void GameScript_CleanupActorBindings(void*);
void GameScript_CleanupDebugBindings(void*);
void GameScript_CleanupTESObjectREFRBindings(void*);
void GameScript_CleanupTESQuestBindings(void*);
void GameScript_CleanupBGSSoundDescriptorFormBindings(void*);

void GameScript_CleanupAllBindings(void* apArg1)
{
    GameScript_CleanupTESObjectREFRBindings(apArg1);
    GameScript_CleanupActorBindings(apArg1);
    GameScript_CleanupTESQuestBindings(apArg1);
    GameScript_CleanupBGSSoundDescriptorFormBindings(apArg1);
    GameScript_CleanupDebugBindings(apArg1);
}

// @f4 0x1413e7080  game/script/bindings/BGSAllGameBindings.cpp:180
void GameScript_ClearTESObjectREFRBindingData();

void GameScript_ClearAllBindingData(void)
{
    GameScript_ClearTESObjectREFRBindingData();
    return;
}

// @f4 0x1413e7090  game/script/bindings/BGSAllGameBindings.cpp:187
void GameScript_SaveTESObjectREFRBindingData();

void GameScript_SaveAllBindingData(void)
{
    GameScript_SaveTESObjectREFRBindingData();
    return;
}

// @f4 0x1413e70a0  game/script/bindings/BGSAllGameBindings.cpp:195
void GameScript_LoadTESObjectREFRBindingData();

void GameScript_LoadAllBindingData(void)
{
    GameScript_LoadTESObjectREFRBindingData();
    return;
}

// @f4 0x142ad9bc0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSAllGameBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSAllGameBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings

// @f4 0x142ad9bf0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSAllGameBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSAllGameBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings

// @f4 0x142ad9c20  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSAllGameBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSAllGameBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings

// @f4 0x142ad9c50  bsscript/bsscriptconstants.h:44
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSAllGameBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSAllGameBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSAllGameBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSAllGameBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSAllGameBindings);
}

// @f4 0x142ad9c80  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSAllGameBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSAllGameBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings

// @f4 0x142bf9b60
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSAllGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSAllGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSAllGameBindings

// @f4 0x142bf9b70
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSAllGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSAllGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSAllGameBindings

// @f4 0x142bf9b80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSAllGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSAllGameBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSAllGameBindings); }

// @f4 0x142bf9b90
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSAllGameBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSAllGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSAllGameBindings() { BSFixedString_dtor(&sStateVarNameC_BGSAllGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSAllGameBindings

// @f4 0x142bf9ba0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSAllGameBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSAllGameBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSAllGameBindings
