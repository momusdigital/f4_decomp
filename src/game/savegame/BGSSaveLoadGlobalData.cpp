// Functions of game/savegame/BGSSaveLoadGlobalData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/DatabaseHandles.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMap.h"
#include "shared/InitObject.h"
#include "shared/ManagedObject.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "shared/BSTArrayIterator.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/FixedString.h"
#include "types/BGSLoadGameBuffer.h"
#include "enums/BSContainer.h"

// @f4 0x140ce4470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadGlobalData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadGlobalData_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_3917b636_operator_call

// @f4 0x140ce44c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalData_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_4b841932_operator_call

// @f4 0x140ce4510  game/savegame/BGSSaveLoadGlobalData.cpp:138
namespace ns_BGSSaveLoadGlobalData_SaveGlobalDataRange {
// src: string "Unknown global data type %u in SaveGlobalData()" (the step it calls): writes the global data of each
// type in [first, last) to the save file and returns how many types were written.

struct SaveFile;

struct SaveBuffer {
    void* vtbl;
    char* data;
    uint32_t capacity;
    uint32_t position;
    uint64_t unk18;
};
void BGSSaveGameBuffer_ctor(SaveBuffer* buffer);
void BGSSaveGameBuffer_dtor(SaveBuffer* buffer);
void BGSSaveGameBuffer_Save(SaveBuffer* buffer, SaveFile* file);

bool BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveGameBuffer(uint32_t type, SaveBuffer* buffer);
void BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveLoadFile(uint32_t type, SaveFile* file);
void SaveGameDataToFileFunction(SaveFile* file, const void* value, uint32_t size);
uint32_t BGSSaveLoadFile_GetFilePosition(SaveFile* file);
void BGSSaveLoadFile_SeekSet(SaveFile* file, uint32_t offset);

uint32_t BGSSaveLoadGlobalData_SaveGlobalDataRange(SaveFile* apFile, uint32_t first, uint32_t last)
{
    uint32_t written = 0;
    SaveBuffer saveGameBuffer;
    BGSSaveGameBuffer_ctor(&saveGameBuffer);
    for (uint32_t type = first; type < last; ++type) {
        if (BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveGameBuffer(type, &saveGameBuffer)) {
            SaveGameDataToFileFunction(apFile, &type, 4);
            BGSSaveGameBuffer_Save(&saveGameBuffer, apFile);
            saveGameBuffer.position = 0;
        } else if (type == 1001 || type == 9) {
            SaveGameDataToFileFunction(apFile, &type, 4);
            uint32_t size = 0;
            SaveGameDataToFileFunction(apFile, &size, 4);
            uint32_t start = BGSSaveLoadFile_GetFilePosition(apFile);
            BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveLoadFile(type, apFile);
            size = BGSSaveLoadFile_GetFilePosition(apFile) - start;
            BGSSaveLoadFile_SeekSet(apFile, start - 4);
            SaveGameDataToFileFunction(apFile, &size, 4);
            BGSSaveLoadFile_SeekSet(apFile, start + size);
        } else {
            continue;
        }
        ++written;
    }
    BGSSaveGameBuffer_dtor(&saveGameBuffer);
    return written;
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveGlobalDataRange

// @f4 0x140ce4660  game/savegame/BGSSaveLoadGlobalData.cpp:213
namespace ns_BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveGameBuffer {
// SaveGlobalData: writes one block of global game data by its type, through that system's own handler.
// Returns false for a type with no handler in this build, and reports an unknown type.

class BGSSaveFormBuffer;

extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern void* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern void* appMain;
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;

void BGSSaveLoadGlobalData_SaveLocationData(BGSSaveFormBuffer* buffer);
void TES_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSSaveLoadGlobalData_SaveGlobals(BGSSaveFormBuffer* buffer);
void ProcessLists_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void CombatManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void UISaveLoadStaticData_SaveGame(BGSSaveFormBuffer* buffer);
void BGSCreatedObjectManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSSaveLoadGlobalData_SaveEffects(BGSSaveFormBuffer* buffer);
void MiscStatManager_SaveGame(BGSSaveFormBuffer* buffer);
void* Sky_GetInstance();
void Sky_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void ActorCause_SaveActorCausesList(BGSSaveFormBuffer* buffer);
void TESAudio_SaveGame(BGSSaveFormBuffer* buffer);
void TESWorldSpace_SaveAllSkyCellIDs(BGSSaveFormBuffer* buffer);
void BGSLocation_SaveGameStaticData(BGSSaveFormBuffer* buffer);
void TESQuest_SaveGameStaticData(BGSSaveFormBuffer* buffer);
void BGSStoryTeller_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void TESForm_SaveGameUnloadedFormData(BGSSaveFormBuffer* buffer);
void AnimationObjects_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
bool BGSAnimationSystemUtils_GlobalSaveGame(BGSSaveFormBuffer* buffer);
void PlayerControls_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void MenuTopicManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
void BGSStoryEventManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void IngredientItem_SaveSharedData(BGSSaveFormBuffer* buffer);
void BGSSceneFillerSingleton_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSRangeFormationsSingleton_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void RadioManager_SaveGame(BGSSaveFormBuffer* buffer);
void ProcessLists_SaveTempEffects(void* manager, BGSSaveFormBuffer* buffer);
void AnimationObjects_SaveAnimation(void* manager, BGSSaveFormBuffer* buffer);
void VATS_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void BGSSynchronizedAnimationManager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void Main_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void TESTopicInfo_SaveGameStaticData(BGSSaveFormBuffer* buffer);
void Explosion_Manager_SaveGame(void* manager, BGSSaveFormBuffer* buffer);
void SaveGameWarning_char(const char* format, ...);

bool BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveGameBuffer(uint32_t auiGlobalDataType, BGSSaveFormBuffer* apSaveGameBuffer)
{
    switch (auiGlobalDataType) {
    case 1:
        BGSSaveLoadGlobalData_SaveLocationData(apSaveGameBuffer);
        return true;
    case 2:
        TES_SaveGame(tes_2, apSaveGameBuffer);
        return true;
    case 3:
        BGSSaveLoadGlobalData_SaveGlobals(apSaveGameBuffer);
        return true;
    case 100:
        ProcessLists_SaveGame(BSTSingletonSDMBase_pinstanceS_ProcessLists, apSaveGameBuffer);
        return true;
    case 101:
        CombatManager_SaveGame(BSTSingletonSDMBase_pinstanceS_CombatManager, apSaveGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData_SaveGame(apSaveGameBuffer);
        return true;
    case 4:
        BGSCreatedObjectManager_SaveGame(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, apSaveGameBuffer);
        return true;
    case 5:
        BGSSaveLoadGlobalData_SaveEffects(apSaveGameBuffer);
        return true;
    case 0:
        MiscStatManager_SaveGame(apSaveGameBuffer);
        return true;
    case 6:
        Sky_SaveGame(Sky_GetInstance(), apSaveGameBuffer);
        return true;
    case 103:
        ActorCause_SaveActorCausesList(apSaveGameBuffer);
        return true;
    case 7:
        TESAudio_SaveGame(apSaveGameBuffer);
        return true;
    case 8:
        TESWorldSpace_SaveAllSkyCellIDs(apSaveGameBuffer);
        return true;
    case 105:
        BGSLocation_SaveGameStaticData(apSaveGameBuffer);
        return true;
    case 106:
        TESQuest_SaveGameStaticData(apSaveGameBuffer);
        return true;
    case 10:
        BGSStoryTeller_SaveGame(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, apSaveGameBuffer);
        return true;
    case 11:
        TESForm_SaveGameUnloadedFormData(apSaveGameBuffer);
        return true;
    case 116:
        AnimationObjects_SaveGame(BSTSingletonSDMBase_pinstanceS_AnimationObjects, apSaveGameBuffer);
        return true;
    case 108:
        return BGSAnimationSystemUtils_GlobalSaveGame(apSaveGameBuffer);
    case 109:
        PlayerControls_SaveGame(BSTSingletonSDMBase_pinstanceS_PlayerControls, apSaveGameBuffer);
        return true;
    case 113:
        MenuTopicManager_SaveGame(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, apSaveGameBuffer);
        return true;
    case 110:
        BGSStoryEventManager_SaveGame(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apSaveGameBuffer);
        return true;
    case 111:
        IngredientItem_SaveSharedData(apSaveGameBuffer);
        return true;
    case 114:
        BGSSceneFillerSingleton_SaveGame(BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton, apSaveGameBuffer);
        return true;
    case 115:
        BGSRangeFormationsSingleton_SaveGame(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, apSaveGameBuffer);
        return true;
    case 117:
        RadioManager_SaveGame(apSaveGameBuffer);
        return true;
    case 1000:
        ProcessLists_SaveTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, apSaveGameBuffer);
        return true;
    case 1002:
        AnimationObjects_SaveAnimation(BSTSingletonSDMBase_pinstanceS_AnimationObjects, apSaveGameBuffer);
        return true;
    case 1003:
        VATS_SaveGame(BSTSingletonSDMBase_pinstanceS_VATS, apSaveGameBuffer);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager_SaveGame(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, apSaveGameBuffer);
        return true;
    case 1005:
        Main_SaveGame(appMain, apSaveGameBuffer);
        return true;
    case 1006:
        TESTopicInfo_SaveGameStaticData(apSaveGameBuffer);
        return true;
    case 1007:
        Explosion_Manager_SaveGame(BSTSingletonSDMBase_pinstanceS_Explosion, apSaveGameBuffer);
        return true;
    default:
        SaveGameWarning_char("Unknown global data type %u in SaveGlobalData()", auiGlobalDataType);
    case 9:
    case 104:
    case 107:
    case 112:
    case 1001:
        break;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveGameBuffer

// @f4 0x140ce4a80  game/savegame/BGSSaveLoadGlobalData.cpp:266
namespace ns_BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveLoadFile {
// src: string "Unknown global data type %u in SaveGlobalData()": saves global data types 9 and 1001 through a sized
// sub-stream of the save file; returns whether the data was written.

struct SaveFile;

struct SaveStream {
    char pad00[0x30];
};
void SaveStorageWrapper_ctor(SaveStream* stream, SaveFile* file);
void SaveStorageWrapper_dtor(SaveStream* stream);

bool BSInputEnableManager_SaveGame(void* system, SaveStream* stream);
void GameVM_SaveGame(void* system, SaveStream* stream);
void SaveGameWarning_char(const char* format, ...);

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern "C" const char str_Unknown_global_data_type_u_in_SaveGlobal[];

bool BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveLoadFile(uint32_t auiGlobalDataType, SaveFile* apFile)
{
    SaveStream kstorage;
    SaveStorageWrapper_ctor(&kstorage, apFile);
    bool saved;
    switch (auiGlobalDataType) {
    case 9:
        saved = BSInputEnableManager_SaveGame(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &kstorage);
        break;
    case 1001:
        GameVM_SaveGame(BSTSingletonSDMBase_pinstanceS_GameVM, &kstorage);
        saved = true;
        break;
    default:
        SaveGameWarning_char(str_Unknown_global_data_type_u_in_SaveGlobal, auiGlobalDataType);
        saved = false;
        break;
    }
    SaveStorageWrapper_dtor(&kstorage);
    return saved;
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveGlobalData_BGSSaveLoadFile

// @f4 0x140ce4b20  game/savegame/BGSSaveLoadGlobalData.cpp:183
namespace ns_BGSSaveLoadGlobalData_LoadGlobalData_BGSSaveLoadFile {
// src: string "Unknown global data type %u in LoadGlobalData()": reads count global data records from the save file;
// most types load through a work context, types 9 and 1001 through a sized sub-stream.

struct SaveFile;

struct BGSLoadGameBuffer {
    char pad00[0x28];
};
void BGSLoadGameBuffer_ctor(BGSLoadGameBuffer* context);
void BGSLoadGameBuffer_dtor(BGSLoadGameBuffer* context);
void BGSLoadGameBuffer_Load(BGSLoadGameBuffer* context, SaveFile* file);

struct LoadStream {
    char pad00[0x38];
};
void LoadStorageWrapper_ctor(LoadStream* stream, SaveFile* file);
void BSStorage_dtor(LoadStream* stream);

void BGSSaveLoadGlobalData_LoadGlobalData_BGSLoadGameBuffer(uint32_t type, BGSLoadGameBuffer* context);
void LoadGameDataFromFileFunction(SaveFile* file, void* value, uint32_t size);
uint32_t BGSSaveLoadFile_GetFilePosition(SaveFile* file);
void BGSSaveLoadFile_SeekSet(SaveFile* file, uint32_t offset);
void SaveGameWarning_char(const char* format, ...);
void GameVM_LoadGame(void* system, LoadStream* stream);
void BSInputEnableManager_LoadGame(void* system, LoadStream* stream);

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern "C" const char str_Unknown_global_data_type_u_in_LoadGlobal[];

static inline void LoadSizedData(uint32_t type, SaveFile* file)
{
    LoadStream stream;
    LoadStorageWrapper_ctor(&stream, file);
    switch (type) {
    case 9:
        BSInputEnableManager_LoadGame(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &stream);
        break;
    case 1001:
        GameVM_LoadGame(BSTSingletonSDMBase_pinstanceS_GameVM, &stream);
        break;
    default:
        SaveGameWarning_char(str_Unknown_global_data_type_u_in_LoadGlobal, type);
        break;
    }
    BSStorage_dtor(&stream);
}

void BGSSaveLoadGlobalData_LoadGlobalData_BGSSaveLoadFile(SaveFile* apFile, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i) {
        BGSLoadGameBuffer loadGameBuffer;
        BGSLoadGameBuffer_ctor(&loadGameBuffer);
        uint32_t type = 0;
        LoadGameDataFromFileFunction(apFile, &type, 4);
        if (type != 1001 && type != 9) {
            BGSLoadGameBuffer_Load(&loadGameBuffer, apFile);
            BGSSaveLoadGlobalData_LoadGlobalData_BGSLoadGameBuffer(type, &loadGameBuffer);
        } else {
            uint32_t uisize = 0;
            LoadGameDataFromFileFunction(apFile, &uisize, 4);
            uint32_t start = BGSSaveLoadFile_GetFilePosition(apFile);
            LoadSizedData(type, apFile);
            BGSSaveLoadFile_SeekSet(apFile, start + uisize);
        }
        BGSLoadGameBuffer_dtor(&loadGameBuffer);
    }
}
}   // namespace ns_BGSSaveLoadGlobalData_LoadGlobalData_BGSSaveLoadFile

// @f4 0x140ce4c90  game/savegame/BGSSaveLoadGlobalData.cpp:283
namespace ns_BGSSaveLoadGlobalData_LoadGlobalData_BGSLoadGameBuffer {
// LoadGlobalData: reads one block of global game data by its type, through that system's own handler.
// Returns false for a type with no handler in this build, and reports an unknown type.

class BGSLoadFormBuffer;

extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern void* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern void* appMain;
extern void* BSTSingletonSDMBase_pinstanceS_Explosion;

void BGSSaveLoadGlobalData_LoadLocationData(BGSLoadFormBuffer* buffer);
void TES_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSSaveLoadGlobalData_LoadGlobals(BGSLoadFormBuffer* buffer);
void ProcessLists_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void CombatManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void UISaveLoadStaticData_LoadGame(BGSLoadFormBuffer* buffer);
void BGSCreatedObjectManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSSaveLoadGlobalData_LoadEffects(BGSLoadFormBuffer* buffer);
void MiscStatManager_LoadGame(BGSLoadFormBuffer* buffer);
void* Sky_GetInstance();
void Sky_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void ActorCause_LoadActorCausesList(BGSLoadFormBuffer* buffer);
void TESAudio_LoadGame(BGSLoadFormBuffer* buffer);
void TESWorldSpace_LoadAllSkyCellIDs(BGSLoadFormBuffer* buffer);
void BGSLocation_LoadGameStaticData(BGSLoadFormBuffer* buffer);
void TESQuest_LoadGameStaticData(BGSLoadFormBuffer* buffer);
void BGSStoryTeller_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void TESForm_LoadGameUnloadedFormData(BGSLoadFormBuffer* buffer);
void AnimationObjects_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
bool BGSAnimationSystemUtils_GlobalLoadGame(BGSLoadFormBuffer* buffer);
void PlayerControls_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void MenuTopicManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
void BGSStoryEventManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void IngredientItem_LoadSharedData(BGSLoadFormBuffer* buffer);
void BGSSceneFillerSingleton_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSRangeFormationsSingleton_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void RadioManager_LoadGame(BGSLoadFormBuffer* buffer);
void ProcessLists_LoadTempEffects(void* manager, BGSLoadFormBuffer* buffer);
void AnimationObjects_LoadAnimation(void* manager, BGSLoadFormBuffer* buffer);
void VATS_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void BGSSynchronizedAnimationManager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void Main_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void TESTopicInfo_LoadGameStaticData(BGSLoadFormBuffer* buffer);
void Explosion_Manager_LoadGame(void* manager, BGSLoadFormBuffer* buffer);
void SaveGameWarning_char(const char* format, ...);

bool BGSSaveLoadGlobalData_LoadGlobalData_BGSLoadGameBuffer(uint32_t auiGlobalDataType, BGSLoadFormBuffer* apLoadGameBuffer)
{
    switch (auiGlobalDataType) {
    case 1:
        BGSSaveLoadGlobalData_LoadLocationData(apLoadGameBuffer);
        return true;
    case 2:
        TES_LoadGame(tes_2, apLoadGameBuffer);
        return true;
    case 3:
        BGSSaveLoadGlobalData_LoadGlobals(apLoadGameBuffer);
        return true;
    case 100:
        ProcessLists_LoadGame(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 101:
        CombatManager_LoadGame(BSTSingletonSDMBase_pinstanceS_CombatManager, apLoadGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData_LoadGame(apLoadGameBuffer);
        return true;
    case 4:
        BGSCreatedObjectManager_LoadGame(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, apLoadGameBuffer);
        return true;
    case 5:
        BGSSaveLoadGlobalData_LoadEffects(apLoadGameBuffer);
        return true;
    case 0:
        MiscStatManager_LoadGame(apLoadGameBuffer);
        return true;
    case 6:
        Sky_LoadGame(Sky_GetInstance(), apLoadGameBuffer);
        return true;
    case 103:
        ActorCause_LoadActorCausesList(apLoadGameBuffer);
        return true;
    case 7:
        TESAudio_LoadGame(apLoadGameBuffer);
        return true;
    case 8:
        TESWorldSpace_LoadAllSkyCellIDs(apLoadGameBuffer);
        return true;
    case 105:
        BGSLocation_LoadGameStaticData(apLoadGameBuffer);
        return true;
    case 106:
        TESQuest_LoadGameStaticData(apLoadGameBuffer);
        return true;
    case 10:
        BGSStoryTeller_LoadGame(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, apLoadGameBuffer);
        return true;
    case 11:
        TESForm_LoadGameUnloadedFormData(apLoadGameBuffer);
        return true;
    case 116:
        AnimationObjects_LoadGame(BSTSingletonSDMBase_pinstanceS_AnimationObjects, apLoadGameBuffer);
        return true;
    case 108:
        return BGSAnimationSystemUtils_GlobalLoadGame(apLoadGameBuffer);
    case 109:
        PlayerControls_LoadGame(BSTSingletonSDMBase_pinstanceS_PlayerControls, apLoadGameBuffer);
        return true;
    case 113:
        MenuTopicManager_LoadGame(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, apLoadGameBuffer);
        return true;
    case 110:
        BGSStoryEventManager_LoadGame(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apLoadGameBuffer);
        return true;
    case 111:
        IngredientItem_LoadSharedData(apLoadGameBuffer);
        return true;
    case 114:
        BGSSceneFillerSingleton_LoadGame(BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton, apLoadGameBuffer);
        return true;
    case 115:
        BGSRangeFormationsSingleton_LoadGame(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, apLoadGameBuffer);
        return true;
    case 117:
        RadioManager_LoadGame(apLoadGameBuffer);
        return true;
    case 1000:
        ProcessLists_LoadTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 1002:
        AnimationObjects_LoadAnimation(BSTSingletonSDMBase_pinstanceS_AnimationObjects, apLoadGameBuffer);
        return true;
    case 1003:
        VATS_LoadGame(BSTSingletonSDMBase_pinstanceS_VATS, apLoadGameBuffer);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager_LoadGame(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager, apLoadGameBuffer);
        return true;
    case 1005:
        Main_LoadGame(appMain, apLoadGameBuffer);
        return true;
    case 1006:
        TESTopicInfo_LoadGameStaticData(apLoadGameBuffer);
        return true;
    case 1007:
        Explosion_Manager_LoadGame(BSTSingletonSDMBase_pinstanceS_Explosion, apLoadGameBuffer);
        return true;
    default:
        SaveGameWarning_char("Unknown global data type %u in LoadGlobalData()", auiGlobalDataType);
    case 9:
    case 104:
    case 107:
    case 112:
    case 1001:
        break;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_LoadGlobalData_BGSLoadGameBuffer

// @f4 0x140ce5130  game/savegame/BGSSaveLoadGlobalData.cpp:361
namespace ns_BGSSaveLoadGlobalData_InitGlobalDataRange {
// src: string "Unknown global data type %u in InitGlobalData()": runs the global data step for each id in [first, last)
// with a shared work context; unknown ids are reported.

struct StepContext {
    char pad00[0x30];
};
void BGSLoadGameBuffer_ctor(StepContext* context);
void BGSLoadGameBuffer_dtor(StepContext* context);

void TES_FinishLoadGame(void* system, StepContext* context);
void CombatManager_FinishLoadGame(void* system, StepContext* context);
void UISaveLoadStaticData_FinishLoadGame(StepContext* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, StepContext* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, StepContext* context);
void MenuTopicManager_FinishLoadGame(void* system, StepContext* context);
void ProcessLists_FinishLoadTempEffects(void* system, StepContext* context);
void SaveGameWarning_char(const char* format, ...);

extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" const char str_Unknown_global_data_type_u_in_InitGlobal[];

// Steps 1001 and 1003-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

void ProcessLists_InitLoadGame(void* system, StepContext* context);
void ActorCause_InitLoadActorCausesList(StepContext* context);

void BGSSaveLoadGlobalData_InitGlobalDataRange(uint32_t auiStart, uint32_t auiEnd)
{
    StepContext loadGameBuffer;
    BGSLoadGameBuffer_ctor(&loadGameBuffer);
    for (uint32_t id = auiStart; id < auiEnd; ++id) {
        switch (id) {
        case 100:
            ProcessLists_InitLoadGame(BSTSingletonSDMBase_pinstanceS_ProcessLists, &loadGameBuffer);
            break;
        case 103:
            ActorCause_InitLoadActorCausesList(&loadGameBuffer);
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
        case 101: case 102: case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111:
        case 112: case 113: case 114: case 115: case 116: case 117:
        case 1000:
            break;
        case 1001: SkipStep(&loadGameBuffer, 1); break;
        case 1003: SkipStep(&loadGameBuffer, 3); break;
        case 1004: SkipStep(&loadGameBuffer, 4); break;
        case 1005: SkipStep(&loadGameBuffer, 5); break;
        case 1006: SkipStep(&loadGameBuffer, 6); break;
        case 1007: SkipStep(&loadGameBuffer, 7); break;
        default:
            SaveGameWarning_char(str_Unknown_global_data_type_u_in_InitGlobal, id);
            break;
        }
    }
    BGSLoadGameBuffer_dtor(&loadGameBuffer);
}
}   // namespace ns_BGSSaveLoadGlobalData_InitGlobalDataRange

// @f4 0x140ce52a0  game/savegame/BGSSaveLoadGlobalData.cpp:372
namespace ns_BGSSaveLoadGlobalData_InitGlobalData {
// Runs the step for one system id with a work context; returns false for ids with no step, reporting unknown ids.

void BGSLoadGameBuffer_ctor(BGSLoadGameBuffer* context);
void BGSLoadGameBuffer_dtor(BGSLoadGameBuffer* context);

void TES_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void CombatManager_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void UISaveLoadStaticData_FinishLoadGame(BGSLoadGameBuffer* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void MenuTopicManager_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void ProcessLists_FinishLoadTempEffects(void* system, BGSLoadGameBuffer* context);
void SaveGameWarning_char(const char* format, ...);

extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" const char str_Unknown_global_data_type_u_in_InitGlobal[];

// Steps 1001 and 1003-1007 do no work in this build.
static inline void SkipStep(BGSLoadGameBuffer*, int) {}

void ProcessLists_InitLoadGame(void* system, BGSLoadGameBuffer* context);
void ActorCause_InitLoadActorCausesList(BGSLoadGameBuffer* context);

bool BGSSaveLoadGlobalData_InitGlobalData(uint32_t auiGlobalDataType, BGSLoadGameBuffer* apLoadGameBuffer)
{
    switch (auiGlobalDataType) {
    case 100:
        ProcessLists_InitLoadGame(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 103:
        ActorCause_InitLoadActorCausesList(apLoadGameBuffer);
        return true;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
    case 101: case 102: case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111:
    case 112: case 113: case 114: case 115: case 116: case 117:
    case 1000:
        break;
    case 1001: SkipStep(apLoadGameBuffer, 1); break;
    case 1003: SkipStep(apLoadGameBuffer, 3); break;
    case 1004: SkipStep(apLoadGameBuffer, 4); break;
    case 1005: SkipStep(apLoadGameBuffer, 5); break;
    case 1006: SkipStep(apLoadGameBuffer, 6); break;
    case 1007: SkipStep(apLoadGameBuffer, 7); break;
    default:
        SaveGameWarning_char(str_Unknown_global_data_type_u_in_InitGlobal, auiGlobalDataType);
        break;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_InitGlobalData

// @f4 0x140ce53e0  game/savegame/BGSSaveLoadGlobalData.cpp:422
namespace ns_BGSSaveLoadGlobalData_FinishLoadGlobalDataRange {
// Runs one step per system id in [first, last) with a shared work context; unknown ids are reported.

struct StepContext {
    char pad00[0x30];
};
void BGSLoadGameBuffer_ctor(StepContext* context);
void BGSLoadGameBuffer_dtor(StepContext* context);

void TES_FinishLoadGame(void* system, StepContext* context);
void CombatManager_FinishLoadGame(void* system, StepContext* context);
void UISaveLoadStaticData_FinishLoadGame(StepContext* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, StepContext* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, StepContext* context);
void MenuTopicManager_FinishLoadGame(void* system, StepContext* context);
void ProcessLists_FinishLoadTempEffects(void* system, StepContext* context);
void SaveGameWarning_char(const char* format, ...);

extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" const char str_Unknown_global_data_type_u_in_FinishLoad[];

// Steps 1001-1007 do no work in this build.
static inline void SkipStep(StepContext*, int) {}

void BGSSaveLoadGlobalData_FinishLoadGlobalDataRange(uint32_t auiStart, uint32_t auiEnd)
{
    StepContext loadGameBuffer;
    BGSLoadGameBuffer_ctor(&loadGameBuffer);
    for (uint32_t id = auiStart; id < auiEnd; ++id) {
        switch (id) {
        case 2:
            TES_FinishLoadGame(tes_2, &loadGameBuffer);
            break;
        case 101:
            CombatManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_CombatManager, &loadGameBuffer);
            break;
        case 102:
            UISaveLoadStaticData_FinishLoadGame(&loadGameBuffer);
            break;
        case 4:
            BGSCreatedObjectManager_PerformQueuedDeletes(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager);
            break;
        case 6:
            Sky_FinishLoadGame(Sky_GetInstance(), &loadGameBuffer);
            break;
        case 116:
            AnimationObjects_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_AnimationObjects);
            break;
        case 109:
            PlayerControls_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_PlayerControls, &loadGameBuffer);
            break;
        case 113:
            MenuTopicManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, &loadGameBuffer);
            break;
        case 1000:
            ProcessLists_FinishLoadTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, &loadGameBuffer);
            break;
        case 0: case 1: case 3: case 5: case 7: case 8: case 9: case 10: case 11:
        case 100: case 103: case 104: case 105: case 106: case 107: case 108: case 110: case 111: case 112:
        case 114: case 115: case 117:
            break;
        case 1001: SkipStep(&loadGameBuffer, 1); break;
        case 1002: SkipStep(&loadGameBuffer, 2); break;
        case 1003: SkipStep(&loadGameBuffer, 3); break;
        case 1004: SkipStep(&loadGameBuffer, 4); break;
        case 1005: SkipStep(&loadGameBuffer, 5); break;
        case 1006: SkipStep(&loadGameBuffer, 6); break;
        case 1007: SkipStep(&loadGameBuffer, 7); break;
        default:
            SaveGameWarning_char(str_Unknown_global_data_type_u_in_FinishLoad, id);
            break;
        }
    }
    BGSLoadGameBuffer_dtor(&loadGameBuffer);
}
}   // namespace ns_BGSSaveLoadGlobalData_FinishLoadGlobalDataRange

// @f4 0x140ce5600  game/savegame/BGSSaveLoadGlobalData.cpp:433
namespace ns_BGSSaveLoadGlobalData_FinishLoadGlobalData {
// Runs the step for one system id with a work context; returns false for ids with no step, reporting unknown ids.

void BGSLoadGameBuffer_ctor(BGSLoadGameBuffer* context);
void BGSLoadGameBuffer_dtor(BGSLoadGameBuffer* context);

void TES_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void CombatManager_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void UISaveLoadStaticData_FinishLoadGame(BGSLoadGameBuffer* context);
void BGSCreatedObjectManager_PerformQueuedDeletes(void* system);
void* Sky_GetInstance();
void Sky_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void AnimationObjects_FinishLoadGame(void* system);
void PlayerControls_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void MenuTopicManager_FinishLoadGame(void* system, BGSLoadGameBuffer* context);
void ProcessLists_FinishLoadTempEffects(void* system, BGSLoadGameBuffer* context);
void SaveGameWarning_char(const char* format, ...);

extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" const char str_Unknown_global_data_type_u_in_FinishLoad[];

// Steps 1001-1007 do no work in this build.
static inline void SkipStep(BGSLoadGameBuffer*, int) {}

bool BGSSaveLoadGlobalData_FinishLoadGlobalData(uint32_t auiGlobalDataType, BGSLoadGameBuffer* apLoadGameBuffer)
{
    switch (auiGlobalDataType) {
    case 2:
        TES_FinishLoadGame(tes_2, apLoadGameBuffer);
        return true;
    case 101:
        CombatManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_CombatManager, apLoadGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData_FinishLoadGame(apLoadGameBuffer);
        return true;
    case 4:
        BGSCreatedObjectManager_PerformQueuedDeletes(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager);
        return true;
    case 6:
        Sky_FinishLoadGame(Sky_GetInstance(), apLoadGameBuffer);
        return true;
    case 116:
        AnimationObjects_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_AnimationObjects);
        return true;
    case 109:
        PlayerControls_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_PlayerControls, apLoadGameBuffer);
        return true;
    case 113:
        MenuTopicManager_FinishLoadGame(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, apLoadGameBuffer);
        return true;
    case 1000:
        ProcessLists_FinishLoadTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 0: case 1: case 3: case 5: case 7: case 8: case 9: case 10: case 11:
    case 100: case 103: case 104: case 105: case 106: case 107: case 108: case 110: case 111: case 112:
    case 114: case 115: case 117:
        break;
    case 1001: SkipStep(apLoadGameBuffer, 1); break;
    case 1002: SkipStep(apLoadGameBuffer, 2); break;
    case 1003: SkipStep(apLoadGameBuffer, 3); break;
    case 1004: SkipStep(apLoadGameBuffer, 4); break;
    case 1005: SkipStep(apLoadGameBuffer, 5); break;
    case 1006: SkipStep(apLoadGameBuffer, 6); break;
    case 1007: SkipStep(apLoadGameBuffer, 7); break;
    default:
        SaveGameWarning_char(str_Unknown_global_data_type_u_in_FinishLoad, auiGlobalDataType);
        break;
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_FinishLoadGlobalData

// @f4 0x140ce5810  game/savegame/BGSSaveLoadGlobalData.cpp:483
namespace ns_BGSSaveLoadGlobalData_RevertGlobalData {
extern "C" void BGSLoadGameBuffer_ctor(void* self);
extern "C" void BGSLoadGameBuffer_dtor(void* self);
extern "C" void BGSSaveLoadGlobalData_RevertGlobalData_uint(uint32_t index, void* self, uint8_t flag);

extern "C" void BGSSaveLoadGlobalData_RevertGlobalData(bool abFullRevert)
{
    uint8_t buf[0x30];
    BGSLoadGameBuffer_ctor(buf);
    for (uint32_t i = 0; i < 0xc; ++i) {
        BGSSaveLoadGlobalData_RevertGlobalData_uint(i, buf, abFullRevert);
    }
    BGSLoadGameBuffer_dtor(buf);

    BGSLoadGameBuffer_ctor(buf);
    for (uint32_t i = 0x64; i < 0x76; ++i) {
        BGSSaveLoadGlobalData_RevertGlobalData_uint(i, buf, abFullRevert);
    }
    BGSLoadGameBuffer_dtor(buf);

    BGSLoadGameBuffer_ctor(buf);
    for (uint32_t i = 0x3e8; i < 0x3f0; ++i) {
        BGSSaveLoadGlobalData_RevertGlobalData_uint(i, buf, abFullRevert);
    }
    BGSLoadGameBuffer_dtor(buf);
}
}   // namespace ns_BGSSaveLoadGlobalData_RevertGlobalData

// @f4 0x140ce58d0  game/savegame/BGSSaveLoadGlobalData.cpp:491
namespace ns_BGSSaveLoadGlobalData_RevertGlobalDataRange {
extern "C" void BGSLoadGameBuffer_ctor(void* self);
extern "C" void BGSSaveLoadGlobalData_RevertGlobalData_uint(uint32_t index, void* self, uint8_t flag);
extern "C" void BGSLoadGameBuffer_dtor(void* self);

extern "C" void BGSSaveLoadGlobalData_RevertGlobalDataRange(uint32_t auiStart, uint32_t auiEnd, bool abFullRevert)
{
    uint8_t loadGameBuffer[0x30];
    BGSLoadGameBuffer_ctor(loadGameBuffer);
    if (auiStart < auiEnd) {
        do {
            BGSSaveLoadGlobalData_RevertGlobalData_uint(auiStart, loadGameBuffer, abFullRevert);
            ++auiStart;
        } while (auiStart < auiEnd);
    }
    BGSLoadGameBuffer_dtor(loadGameBuffer);
}
}   // namespace ns_BGSSaveLoadGlobalData_RevertGlobalDataRange

// @f4 0x140ce5940  game/savegame/BGSSaveLoadGlobalData.cpp:501
namespace ns_BGSSaveLoadGlobalData_RevertGlobalData_uint {
struct RevertContext;
struct GlobalDataManager;
extern void SaveGameWarning_char(const char* message, ...);
extern GlobalDataManager* tes_2;
extern void TES_Revert(GlobalDataManager*, RevertContext*);
extern void BGSSaveLoadGlobalData_RevertGlobals();
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void ProcessLists_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern void CombatManager_Revert(GlobalDataManager*, RevertContext*);
extern void UISaveLoadStaticData_Revert(RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void BSInputEnableManager_Revert(GlobalDataManager*);
extern void BGSSaveLoadGlobalData_RevertEffects();
extern void MiscStatManager_Revert();
extern GlobalDataManager* Sky_GetInstance();
extern void Sky_Revert(GlobalDataManager*, RevertContext*);
extern void ActorCause_RevertActorCausesList(RevertContext*);
extern void TESAudio_Revert(RevertContext*);
extern void BGSLocation_RevertStaticData(RevertContext*);
extern void TESQuest_RevertStaticData(RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
extern void AttractionObjectLOSManager_Clear(GlobalDataManager*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern void BGSStoryTeller_Revert(GlobalDataManager*, RevertContext*);
extern void TESForm_RevertUnloadedFormData(RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_AnimationObjects;
extern void AnimationObjects_ReleaseAnimationObjects(GlobalDataManager*);
extern GlobalDataManager* pDetectionManager;
extern void DetectionManager_Clear(GlobalDataManager*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void PlayerControls_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void MenuTopicManager_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern void BGSStoryEventManager_Revert(GlobalDataManager*, RevertContext*);
extern void IngredientItem_RevertSharedData(RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
extern void BGSSceneFillerSingleton_Revert(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton;
extern void BGSRangeFormationsSingleton_Revert(GlobalDataManager*, RevertContext*);
extern void RadioManager_Revert();
extern void ProcessLists_RevertTempEffects(GlobalDataManager*, RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void GameVM_Revert(GlobalDataManager*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_VATS;
extern void VATS_SetMagicTimeSlowdown(GlobalDataManager*, float, float);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern void BGSSynchronizedAnimationManager_Revert(GlobalDataManager*);
extern GlobalDataManager* appMain;
extern void Main_Revert(GlobalDataManager*, RevertContext*);
extern void TESTopicInfo_RevertStaticData(RevertContext*);
extern GlobalDataManager* BSTSingletonSDMBase_pinstanceS_Explosion;
extern void Explosion_Manager_Revert(GlobalDataManager*);

bool BGSSaveLoadGlobalData_RevertGlobalData_uint(unsigned auiGlobalDataType, RevertContext* apLoadGameBuffer, bool abFullRevert) {
    switch (auiGlobalDataType) {
    case 2:
        TES_Revert(tes_2, apLoadGameBuffer);
        return true;
    case 3:
        if (!abFullRevert) return false;
        BGSSaveLoadGlobalData_RevertGlobals();
        return true;
    case 100:
        ProcessLists_Revert(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 101:
        CombatManager_Revert(BSTSingletonSDMBase_pinstanceS_CombatManager, apLoadGameBuffer);
        return true;
    case 102:
        UISaveLoadStaticData_Revert(apLoadGameBuffer);
        return true;
    case 9:
        BSInputEnableManager_Revert(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager);
        return true;
    case 5:
        BGSSaveLoadGlobalData_RevertEffects();
        return true;
    case 0:
        MiscStatManager_Revert();
        return true;
    case 6:
        Sky_Revert(Sky_GetInstance(), apLoadGameBuffer);
        return true;
    case 103:
        ActorCause_RevertActorCausesList(apLoadGameBuffer);
        return true;
    case 7:
        TESAudio_Revert(apLoadGameBuffer);
        return true;
    case 105:
        BGSLocation_RevertStaticData(apLoadGameBuffer);
        return true;
    case 106:
        TESQuest_RevertStaticData(apLoadGameBuffer);
        return true;
    case 107:
        AttractionObjectLOSManager_Clear(BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager);
        return true;
    case 10:
        BGSStoryTeller_Revert(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, apLoadGameBuffer);
        return true;
    case 11:
        TESForm_RevertUnloadedFormData(apLoadGameBuffer);
        return true;
    case 116:
        AnimationObjects_ReleaseAnimationObjects(BSTSingletonSDMBase_pinstanceS_AnimationObjects);
        return true;
    case 104:
        DetectionManager_Clear(pDetectionManager);
        return true;
    case 109:
        PlayerControls_Revert(BSTSingletonSDMBase_pinstanceS_PlayerControls, apLoadGameBuffer);
        return true;
    case 113:
        MenuTopicManager_Revert(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, apLoadGameBuffer);
        return true;
    case 110:
        BGSStoryEventManager_Revert(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), apLoadGameBuffer);
        return true;
    case 111:
        IngredientItem_RevertSharedData(apLoadGameBuffer);
        return true;
    case 114:
        BGSSceneFillerSingleton_Revert(BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton, apLoadGameBuffer);
        return true;
    case 115:
        BGSRangeFormationsSingleton_Revert(BSTSingletonSDMBase_pinstanceS_BGSRangeFormationsSingleton, apLoadGameBuffer);
        return true;
    case 117:
        RadioManager_Revert();
        return true;
    case 1000:
        ProcessLists_RevertTempEffects(BSTSingletonSDMBase_pinstanceS_ProcessLists, apLoadGameBuffer);
        return true;
    case 1001:
        GameVM_Revert(BSTSingletonSDMBase_pinstanceS_GameVM);
        return true;
    case 1003:
        VATS_SetMagicTimeSlowdown(BSTSingletonSDMBase_pinstanceS_VATS, 0.0f, 1.0f);
        return true;
    case 1004:
        BGSSynchronizedAnimationManager_Revert(BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager);
        return true;
    case 1005:
        Main_Revert(appMain, apLoadGameBuffer);
        return true;
    case 1006:
        TESTopicInfo_RevertStaticData(apLoadGameBuffer);
        return true;
    case 1007:
        Explosion_Manager_Revert(BSTSingletonSDMBase_pinstanceS_Explosion);
        return true;
    case 1:
    case 4:
    case 8:
    case 108:
    case 112:
    case 1002:
        return false;
    default:
        SaveGameWarning_char("Unknown global data type %u in RevertGlobalData()", auiGlobalDataType);
        return false;
    }
}
}   // namespace ns_BGSSaveLoadGlobalData_RevertGlobalData_uint

// @f4 0x140ce5d50  game/savegame/BGSSaveLoadGlobalData.cpp:564
namespace ns_BGSSaveLoadGlobalData_SaveLocationData {
class TESWorldSpace;

class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *self, const TESForm *apForm, unsigned int aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *self, const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char *Buffer;
    unsigned iBufferSize, iBufferPosition;
    template <class T>
    void Save(const T *source, unsigned bytes, unsigned flags = 0) {
        if (bytes != sizeof(T)) {
            BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(T), flags);
            return;
        }
        T value = *source;
        unsigned end = iBufferPosition + sizeof(T);
        if (end > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }
    void Save(const NiPoint3 *source, unsigned bytes, unsigned flags = 0) {
        if (bytes != sizeof(NiPoint3)) {
            BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(NiPoint3), flags);
            return;
        }
        float x = source->x;
        float y = source->y;
        float z = source->z;
        unsigned end = iBufferPosition + sizeof(NiPoint3);
        if (end > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        NiPoint3 *pDest = reinterpret_cast<NiPoint3 *>(Buffer + iBufferPosition);
        pDest->x = x;
        pDest->y = y;
        pDest->z = z;
        iBufferPosition = end;
    }
};

class TES {
public:
    char tesState[0x48];
    int iCurrentGridX;
    int iCurrentGridY;
};

class PlayerCharacter : public TESObjectREFR {
public:
    void CheckBorderRegion();
};

struct SaveLoadManager {
    char managerState[0xfa0];
    unsigned uiNextID;
};

extern const TESWorldSpace *TES_GetWorldSpace(const TES *self);
extern const TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *self);
extern PlayerCharacter *pPlayer_2;
extern TES *tes_2;
extern SaveLoadManager *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class BGSSaveLoadGlobalData {
public:
    static void SaveLocationData(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140ce5d50
void BGSSaveLoadGlobalData::SaveLocationData(BGSSaveGameBuffer *apSaveGameBuffer) {
    pPlayer_2->CheckBorderRegion();
    unsigned int uinextID = BSTSingletonSDMBase_pinstanceS_TESDataHandler->uiNextID;
    apSaveGameBuffer->Save(&uinextID, sizeof(uinextID));
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, reinterpret_cast<const TESForm *>(TES_GetWorldSpace(tes_2)), 0);
    int icurrentGridX = tes_2->iCurrentGridX;
    int icurrentGridY = tes_2->iCurrentGridY;
    apSaveGameBuffer->Save(&icurrentGridX, sizeof(icurrentGridX));
    apSaveGameBuffer->Save(&icurrentGridY, sizeof(icurrentGridY));
    const TESForm *playerLocation = reinterpret_cast<const TESForm *>(TESObjectREFR_GetWorldSpace(pPlayer_2));
    if (!playerLocation)
        playerLocation = reinterpret_cast<const TESForm *>(pPlayer_2->pParentCell);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, playerLocation, 0);
    NiPoint3 kPlayerPosition = pPlayer_2->data.Location;
    apSaveGameBuffer->Save(&kPlayerPosition, sizeof(kPlayerPosition));
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveLocationData

// @f4 0x140ce5ee0  game/savegame/BGSSaveLoadGlobalData.cpp:600
namespace ns_BGSSaveLoadGlobalData_LoadLocationData {
struct Position { float x, y, z; };
class TESForm {
public:
    virtual void Destroy();
    char formHeader[0xc];
    unsigned formId;
    unsigned short changeFlags;
    unsigned char formType;
};
class TESWorldSpace : public TESForm {
public:
    char worldData[0x88 - sizeof(TESForm)];
    unsigned char worldFlags;
};
class TESObjectCELL : public TESForm {};
class TESObjectREFR : public TESForm {
public:
    char referenceData[0x28 - sizeof(TESForm)];
    unsigned handleCount;
    char referenceState[0x8c];
    TESObjectCELL* parentCell;
    Position rotation;
    unsigned transformFlags;
    Position position;
};
struct WorldManager {
    char state[0x48];
    int gridX, gridY;
    char gridState[8];
    void* bufferedCell;
};
struct SaveGameManager { char state[0x360]; unsigned flags; };
struct CellEvent { unsigned playerHandle, cellId, flags; };
struct BGSPlayerMusicChanger {
    virtual void Destroy();
    virtual void ProcessEvent(CellEvent* event, unsigned flags);
};
struct LoadBuffer;
struct DataHandler;
struct LocationManager;
extern WorldManager* tes_2;
extern TESObjectREFR* pPlayer_2;
extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern SaveGameManager* pSaveLoadGame;
extern LocationManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern bool bEnableBorderRegion_uValue_str;
extern const char* sSaveGameSafeMarkerID_uValue_str;
extern unsigned BSUntypedPointerHandle_21_5_hNull;

void BGSLoadGameBuffer_LoadDataEndian(LoadBuffer*, void*, unsigned size, unsigned alignment);
void BGSLoadGameBuffer_LoadFormID(LoadBuffer*, unsigned* id);
TESForm* TESForm_GetFormByNumericID(unsigned id);
void TES_SetWorldSpace(WorldManager*, TESWorldSpace*, bool);
void PlayerCharacter_PositionPlayer(TESObjectREFR*, Position*, Position*, TESObjectCELL*, bool);
void PlayerCharacter_PositionPlayerExterior(TESObjectREFR*, Position*, Position*, TESWorldSpace*, bool);
bool TESWorldSpace_GetHasBorderRegion(TESWorldSpace*);
bool TESWorldSpace_IsPointInBorderRegion(TESWorldSpace*, Position*);
bool TESWorldSpace_IsCoordValidForFixedWorld(TESWorldSpace*, Position*);
TESObjectCELL* TESWorldSpace_GetCellFromKey(TESWorldSpace*, unsigned grid);
void PlayerCharacter_ClearCellsIfTargetNotLoaded(TESObjectREFR*, TESObjectCELL*, TESWorldSpace*);
void TES_UpdateCurrentGridCell(WorldManager*, Position*, unsigned, unsigned);
TESObjectCELL* TESDataHandler_GetCellFromCellCoord(DataHandler*, int x, int y, TESWorldSpace*, bool create);
void* TESObjectCELL_Get3D(TESObjectCELL*);
void TESObjectCELL_RemoveReference(TESObjectCELL*, TESObjectREFR*);
void TES_LeaveInterior(WorldManager*, Position*);
BGSPlayerMusicChanger* BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(unsigned* handle, TESObjectREFR*);
void TES_ClearAllCells(WorldManager*, bool enable, bool force);
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR*);
TESObjectCELL* TESWorldSpace_LoadCell(TESWorldSpace*, int x, int y);
TESObjectCELL* TESDataHandler_NewCell(DataHandler*, int x, int y, unsigned flags, TESWorldSpace*);
void TESObjectCELL_GetCOCPlacementInfo(TESObjectCELL*, Position*, Position*, bool);
void DeferredDeleter_DeleteAll();
void NiObjectGarbage_ClearAll(unsigned);
void BGSDynamicPersistenceManager_RunQueuedTasks(LocationManager*);

static inline TESForm* ReadForm(LoadBuffer* buffer) {
    unsigned id = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &id);
    return TESForm_GetFormByNumericID(id);
}

static inline short GridCoordinate(float component) {
    float whole = static_cast<float>(static_cast<int>(component));
    if (!(component - whole >= 0.0f))
        whole -= 1.0f;
    return static_cast<short>(static_cast<int>(whole) >> 12);
}

void BGSSaveLoadGlobalData_LoadLocationData(LoadBuffer* apLoadGameBuffer)
{
    unsigned uinextID;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uinextID, 4, 4);
    TESWorldSpace* savedWorld = dynamic_cast<TESWorldSpace*>(ReadForm(apLoadGameBuffer));
    int icurrentGridX, icurrentGridY;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &icurrentGridX, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &icurrentGridY, 4, 4);
    TESForm* location = ReadForm(apLoadGameBuffer);
    Position playerLocation;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &playerLocation, sizeof(playerLocation), 4);
    if (location && location->formType == 0x3f) {
        if (savedWorld) TES_SetWorldSpace(tes_2, savedWorld, true);
        TESObjectCELL* cell = static_cast<TESObjectCELL*>(location);
        if (pPlayer_2->parentCell != cell)
            PlayerCharacter_PositionPlayer(pPlayer_2, &playerLocation, &pPlayer_2->rotation, cell, false);
        tes_2->gridX = icurrentGridX;
        tes_2->gridY = icurrentGridY;
    } else {
        if (location && location->formType == 0x4a) {
            TESWorldSpace* world = static_cast<TESWorldSpace*>(location);
            if (savedWorld) {
                TES_SetWorldSpace(tes_2, savedWorld, true);
                tes_2->bufferedCell = 0;
                if (savedWorld->worldFlags & 0x40) {
                    tes_2->gridX = 0x7fffffff;
                    tes_2->gridY = 0x7fffffff;
                }
            }
            if (!TESWorldSpace_GetHasBorderRegion(world) || !bEnableBorderRegion_uValue_str ||
                (TESWorldSpace_IsPointInBorderRegion(world, &playerLocation) && TESWorldSpace_IsCoordValidForFixedWorld(world, &playerLocation))) {
                PlayerCharacter_ClearCellsIfTargetNotLoaded(pPlayer_2, TESWorldSpace_GetCellFromKey(world,
                    (static_cast<unsigned>(icurrentGridX) << 16) | static_cast<unsigned short>(icurrentGridY)), world);
                TES_SetWorldSpace(tes_2, world, true);
                Position origin = { float(static_cast<short>(icurrentGridX) * 4096),
                    float(static_cast<short>(icurrentGridY) * 4096), 0.0f };
                TES_UpdateCurrentGridCell(tes_2, &origin, 0, 0);
                short x = GridCoordinate(playerLocation.x);
                short y = GridCoordinate(playerLocation.y);
                TESObjectCELL* cell = TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, x, y, world, false);
                if (!cell || !TESObjectCELL_Get3D(cell)) {
                    if (pPlayer_2->parentCell) TESObjectCELL_RemoveReference(pPlayer_2->parentCell, pPlayer_2);
                    TES_LeaveInterior(tes_2, &origin);
                    cell = TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, x, y, world, true);
                }
                if (cell) {
                    BGSPlayerMusicChanger* queue = BSTSingletonImplicit_BGSPlayerMusicChanger_QInstance();
                    unsigned cellId = cell->formId;
                    unsigned handle;
                    if (pPlayer_2 && !(pPlayer_2->handleCount & 0x3ff))
                        handle = BSUntypedPointerHandle_21_5_hNull;
                    else {
                        unsigned playerHandle;
                        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&playerHandle, pPlayer_2);
                        handle = playerHandle;
                    }
                    CellEvent event = { handle, cellId, 0 };
                    queue->ProcessEvent(&event, 0);
                    pSaveLoadGame->flags |= 0x20;
                    PlayerCharacter_PositionPlayer(pPlayer_2, &playerLocation, &pPlayer_2->rotation, cell, false);
                    pSaveLoadGame->flags &= ~0x20;
                    goto finished;
                }
            }
        }
        pSaveLoadGame->flags |= 0x40;
        if (pPlayer_2->parentCell) TESObjectCELL_RemoveReference(pPlayer_2->parentCell, pPlayer_2);
        TES_ClearAllCells(tes_2, false, false);
        TESObjectREFR* marker = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(strtol(sSaveGameSafeMarkerID_uValue_str, 0, 16)));
        if (marker) {
            Position start = { marker->position.x, marker->position.y, marker->position.z };
            Position rotation = { marker->rotation.x, marker->rotation.y, marker->rotation.z };
            TESObjectCELL* cell = marker->parentCell;
            TESWorldSpace* world = TESObjectREFR_GetWorldSpace(marker);
            if (world) {
                PlayerCharacter_PositionPlayerExterior(pPlayer_2, &start, &rotation, world, true);
                goto finished;
            }
            if (cell) {
                PlayerCharacter_PositionPlayer(pPlayer_2, &start, &rotation, cell, true);
                goto finished;
            }
        }
        TESWorldSpace* world = dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(0x3c));
        if (world) {
            TESObjectCELL* cell = TESWorldSpace_GetCellFromKey(world, 0);
            if (!cell) cell = TESWorldSpace_LoadCell(world, 0, 0);
            if (!cell) cell = TESDataHandler_NewCell(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0, 0, 0, world);
            if (cell) {
                Position rotation;
                TESObjectCELL_GetCOCPlacementInfo(cell, &playerLocation, &rotation, true);
                PlayerCharacter_PositionPlayer(pPlayer_2, &playerLocation, &rotation, cell, false);
            }
        }
    }
finished:
    TES_ClearAllCells(tes_2, true, false);
    DeferredDeleter_DeleteAll();
    NiObjectGarbage_ClearAll(0);
    BGSDynamicPersistenceManager_RunQueuedTasks(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager);
}
}   // namespace ns_BGSSaveLoadGlobalData_LoadLocationData

// @f4 0x140ce6480  game/savegame/BGSSaveLoadGlobalData.cpp:816
namespace ns_BGSSaveLoadGlobalData_SaveGlobals {
// Reads a value from the object (BGSSaveGameBuffer_StartVariableSizedValue), asks the manager in BSTSingletonSDMBase_pinstanceS_TESDataHandler for entry 0xb about the object
// (the answer comes back in a small request struct), then passes both on to BGSSaveGameBuffer_SaveVariableSizedValue_2. Real names unknown.

struct Object;
struct Manager;

struct Request
{
    Object* object;   // 00
    uint32_t result;           // 08
};

extern Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Object* object);
void TESDataHandler_ForEachFormOfType_SaveGlobalsFunctor(Manager* manager, uint32_t kind, Request* request);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Object* object, uint32_t result, uint32_t value);

void BGSSaveLoadGlobalData_SaveGlobals(Object* apSaveGameBuffer)
{
    uint32_t value = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
    uint32_t result;
    {
        Request func;
        func.object = apSaveGameBuffer;
        func.result = 0;
        TESDataHandler_ForEachFormOfType_SaveGlobalsFunctor(BSTSingletonSDMBase_pinstanceS_TESDataHandler, GLOB_ID, &func);
        result = func.result;
    }
    BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, result, value);
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveGlobals

// @f4 0x140ce6800  game/savegame/BGSSaveLoadGlobalData.cpp:913
namespace ns_BGSSaveLoadGlobalData_RevertGlobals {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class TESGlobal;

// src: PC_PDB_2019 (BGSConstructFormsInAllFilesMap::AddForm)
class BGSConstructFormsInAllFilesMap
{
public:
    void AddForm(TESForm* apForm, unsigned int auiFile) throw();
};

// src: reasoned (the save/load manager: the forms-in-all-files map at 0x1a8)
class BGSSaveLoadGame
{
public:
    char cData[0x1a8];
    BGSConstructFormsInAllFilesMap kConstructFormsInAllFilesMap;   // 0x1a8
};

// src: reasoned (the data handler: the globals at 0x170)
class TESDataHandler
{
public:
    char cData[0x170];
    BSTArray<TESGlobal*> kGlobals;   // 0x170
};

extern BGSSaveLoadGame* pSaveLoadGame;   // the save/load manager
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // the data handler

class BGSSaveLoadGlobalData
{
protected:
    static void RevertGlobals();
};

// Re-registers every global with the forms-in-all-files map.
// src: PC_PDB_2019 0x140ce6800
void BGSSaveLoadGlobalData::RevertGlobals()
{
    ScopedMemoryContext kContext(0x58);
    BGSConstructFormsInAllFilesMap* pMap = &pSaveLoadGame->kConstructFormsInAllFilesMap;
    if (pMap)
    {
        const BSTArray<TESGlobal*>& rGlobals = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kGlobals;
        for (BSTArray<TESGlobal*>::const_iterator it = rGlobals.begin(), itEnd = rGlobals.end(); it != itEnd; ++it)
        {
            TESGlobal* pGlobal = *it;
            if (pGlobal)
                pMap->AddForm(reinterpret_cast<TESForm*>(pGlobal), 0);
        }
    }
}
}   // namespace ns_BGSSaveLoadGlobalData_RevertGlobals

// @f4 0x140ce68d0  game/savegame/BGSSaveLoadGlobalData.cpp:928
namespace ns_BGSSaveLoadGlobalData_SaveEffects {
class BGSSaveGameBuffer;
extern unsigned int BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer *self);
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *self, const TESForm *apForm, unsigned int aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer *self, unsigned int aiVariableValue, unsigned int aiPosition);
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *self, const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *Buffer;
  unsigned iBufferSize, iBufferPosition;
  template <class T>
  void Save(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes != sizeof(T)) {
      BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(T), flags);
      return;
    }
    T value = *source;
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      BGSSaveGameBuffer_ExpandBuffer(this, end);
    *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
    iBufferPosition = end;
  }
};

class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstance {
public:
  virtual ~ImageSpaceModifierInstance();
  virtual void DeleteThis(); virtual void GetRTTI(); virtual void v18(); virtual void v20(); virtual void IsSwitchNode();
  virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
  virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
  virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
  virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary();
  virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void IsExpired();
  virtual void Apply(); virtual void PrintInfo();
  virtual ImageSpaceModifierInstanceForm *IsForm();
  char pad08[0x10 - 0x08];
  float fStrength;   // +0x10
  char pad14[0x20 - 0x14];
  float fAge;        // +0x20
  unsigned uiFlags;  // +0x24
};
class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
  TESForm *pImod;    // +0x28
};

class ImageSpaceManager {
public:
  char pad[0xa0];
  BSSimpleList<ImageSpaceModifierInstance *> kActiveEffects;  // +0xa0
};
extern ImageSpaceManager *tes_2;
extern float ImageSpaceModifierInstanceForm_fCrossFadeAge;
extern float ImageSpaceModifierInstanceForm_fCrossFadeDuration;

class BGSSaveLoadGlobalData {
protected:
  static void SaveEffects(BGSSaveGameBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140ce68d0
void BGSSaveLoadGlobalData::SaveEffects(BGSSaveGameBuffer *apSaveGameBuffer)
{
  unsigned count = 0;
  unsigned start = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
  for (BSSimpleList<ImageSpaceModifierInstance *> *node = &tes_2->kActiveEffects; node; node = node->m_pkNext) {
    ImageSpaceModifierInstance *instance = node->m_item;
    if (instance && !(instance->uiFlags & 1)) {
      ImageSpaceModifierInstanceForm *form = instance->IsForm();
      if (form) {
        float fstrength = form->fStrength;
        apSaveGameBuffer->Save(&fstrength, sizeof(fstrength));
        float fimodAge = form->fAge;
        apSaveGameBuffer->Save(&fimodAge, sizeof(fimodAge));
        unsigned uiflags = form->uiFlags;
        apSaveGameBuffer->Save(&uiflags, sizeof(uiflags));
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, form->pImod, 0);
        ++count;
      }
    }
  }
  BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, count, start);
  apSaveGameBuffer->Save(&ImageSpaceModifierInstanceForm_fCrossFadeAge, 4);
  apSaveGameBuffer->Save(&ImageSpaceModifierInstanceForm_fCrossFadeDuration, 4);
}
}   // namespace ns_BGSSaveLoadGlobalData_SaveEffects

// @f4 0x140ce6a90  game/savegame/BGSSaveLoadGlobalData.cpp:969
namespace ns_BGSSaveLoadGlobalData_LoadEffects {
class BGSLoadGameBuffer;
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    float m20; // +0x20
    int m24; // +0x24
};

extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESImageSpaceModifier_RTTI_Type_Descriptor[];
extern unsigned char ImageSpaceModifierInstanceForm_fCrossFadeDuration[];
extern unsigned char ImageSpaceModifierInstanceForm_fCrossFadeAge[];
void* TESForm_GetFormByNumericID(int);
Object* ImageSpaceModifierInstanceForm_Trigger(void*, float, int);
void* ImageSpaceModifierInstanceForm_SetCrossFadeFromSaveGame(Object*);
void* ImageSpaceModifierInstanceForm_SetPreviousCrossFadeFromSaveGame(Object*);
void* BGSLoadGameBuffer_LoadFormID(void*, void*);
int BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* RTDynamicCast(void*, int, void*, void*, int);

void BGSSaveLoadGlobalData_LoadEffects(BGSLoadGameBuffer* apLoadGameBuffer)
{
    int result = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    {
        int fstrength;
        int fage;
        int uiflags;
        int tmp4;
        if (result != 0)
        {
            unsigned __int64 cur = (unsigned int)result;
            do
            {
                fstrength = 0;
                BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fstrength, 4, 4);
                fage = 0;
                BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fage, 4, 4);
                uiflags = 0;
                BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiflags, 4, 4);
                tmp4 = 0;
                BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &tmp4);
                void* result6 = TESForm_GetFormByNumericID(tmp4);
                void* result7 = RTDynamicCast(result6, 0, TESForm_RTTI_Type_Descriptor, TESImageSpaceModifier_RTTI_Type_Descriptor, 0);
                if (result7 != 0)
                {
                    Object* result8 = (Object*)(ImageSpaceModifierInstanceForm_Trigger(result7, (*(float*)&fstrength), 0));
                    if (result8 != 0)
                    {
                        result8->m20 = (*(float*)&fage);
                        result8->m24 = uiflags;
                        if ((uiflags & 2) != 0)
                        {
                            ImageSpaceModifierInstanceForm_SetCrossFadeFromSaveGame(result8);
                        }
                        if ((uiflags & 4) != 0)
                        {
                            ImageSpaceModifierInstanceForm_SetPreviousCrossFadeFromSaveGame(result8);
                        }
                    }
                }
                cur = cur - 1;
            } while ((cur) != 0);
        }
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, ImageSpaceModifierInstanceForm_fCrossFadeAge, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, ImageSpaceModifierInstanceForm_fCrossFadeDuration, 4, 4);
}
}   // namespace ns_BGSSaveLoadGlobalData_LoadEffects

// @f4 0x140ce6d70  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// BGSSaveLoadGlobalData_lambda_1f14cd2c_operator_call: notify the optional object, then report success.
int BGSSaveLoadGlobalData_lambda_1f14cd2c_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140ce6da0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSSaveLoadGlobalData_lambda_1f14cd2c_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140ce6de0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadGlobalData_lambda_0c791da3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadGlobalData_lambda_0c791da3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_0c791da3_operator_call

// @f4 0x140ce6e60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadGlobalData_lambda_44d266a9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadGlobalData_lambda_44d266a9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_44d266a9_operator_call

// @f4 0x140ce6ee0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadGlobalData_lambda_a500873d_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_NiNode(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct LocalVisitor {
    uint32_t id;

    bool BGSSaveLoadGlobalData_lambda_a500873d_operator_call(void* const* object);
};

bool LocalVisitor::BGSSaveLoadGlobalData_lambda_a500873d_operator_call(void* const* aHandle)
{
    if (*aHandle != NULL)
    {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->handles, *aHandle, id);
    }
    return false;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_a500873d_operator_call

// @f4 0x140ce6f70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_e59b3065_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadGlobalData_lambda_e59b3065_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_e59b3065_operator_call

// @f4 0x140ce6f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_e59b3065_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadGlobalData_lambda_e59b3065_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_e59b3065_helper_func_cdecl

// @f4 0x140ce6fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_d992606e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalData_lambda_d992606e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_d992606e_operator_call

// @f4 0x140ce7030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_d992606e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalData_lambda_d992606e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_d992606e_helper_func_cdecl

// @f4 0x140ce70d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_da37b124_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalData_lambda_da37b124_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_da37b124_operator_call

// @f4 0x140ce7120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadGlobalData_lambda_da37b124_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSSaveLoadGlobalData_lambda_da37b124_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSSaveLoadGlobalData_lambda_da37b124_helper_func_cdecl

// @f4 0x140ce7180  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESGlobal_BGSSaveLoadGlobalData: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESGlobal_BGSSaveLoadGlobalData(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140ce71a0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESGlobal_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESGlobal_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESGlobal_BSIntToType

// @f4 0x140ce71c0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator

// @f4 0x140ce7290  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_AddToGlobalsMapFunctor {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int AddToGlobalsMapFunctor_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && AddToGlobalsMapFunctor_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_AddToGlobalsMapFunctor

// @f4 0x140ce7300  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_RevertGlobalsFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};



// The forms built in every file.  src: modding community (Buffout 4 PDB, name)
class BGSConstructFormsInAllFilesMap {
public:
    // BGSConstructFormsInAllFilesMap::AddForm  // src: modding community (Buffout 4 PDB)
    void BGSConstructFormsInAllFilesMap_AddForm(TESForm* form, uint32_t fileIndex);
};

namespace {
// Adds each global to the map of forms built in every file.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct RevertGlobalsFunctor {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        map->BGSConstructFormsInAllFilesMap_AddForm(form, 0);
        return BSContainer::kContinue;
    }

    BGSConstructFormsInAllFilesMap* map;
};
}

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<`anonymous_namespace'::RevertGlobalsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType_RevertGlobalsFunctor(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType_RevertGlobalsFunctor<RevertGlobalsFunctor>(ENUM_FORM_ID type, RevertGlobalsFunctor& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_RevertGlobalsFunctor

// @f4 0x140ce7370  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_SaveGlobalsFunctor {
class TESFile;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

};

struct BGSHotloadCompletedEvent;


template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
class TESObjectList;
template <class Char, int N, class Policy>
class BSStringT
{
    Char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class TESGlobal : public TESForm
{
public:
    // Names inferred from the editor ID and float value record chunks.
    BSStringT<char, -1, DynamicMemoryManagementPol> formEditorID;
    float fValue;
    bool IsConstant() const { return (iFormFlags & 0x40) != 0; } // name inferred
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm*, unsigned);
    // Inline writers (names and the multi-value path inferred; the multi-value path folds away here).
    void SaveDataEndian(const void*, unsigned, unsigned, unsigned);

    void SaveData(const float* values, unsigned length, unsigned version)
    {
        if (length == 1) {
            float value = *values;
            unsigned end = uiPosition + sizeof(value);
            if (end > uiCapacity)
                ExpandBuffer(end);
            *reinterpret_cast<float*>(pBuffer + uiPosition) = value;
            uiPosition = end;
        } else {
            SaveDataEndian(values, length, sizeof(float), version);
        }
    }

protected:
    void ExpandBuffer(unsigned);
    // Field names inferred from buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

namespace
{
    struct SaveGlobalsFunctor
    {
        // Names inferred from the form write and saved-record count.
        BGSSaveGameBuffer* pBuffer;
        unsigned uiCount;

        void operator()(TESForm* form)
        {
            TESGlobal* global = static_cast<TESGlobal*>(form);
            if (global && !global->IsConstant()) {
                pBuffer->SaveFormID(global, 0);
                float value = global->fValue;
                pBuffer->SaveData(&value, 1, 0);
                ++uiCount;
            }
        }
    };
}

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140ce7370
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, SaveGlobalsFunctor&);
}   // namespace ns_TESDataHandler_ForEachFormOfType_SaveGlobalsFunctor

// @f4 0x140ce7430  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESGlobal_BSTScatterTableScrapAllocator {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_TESGlobal_BSTScatterTableScrapAllocator(Map* m, DestroyFn aFunctor, bool abFreeMemory) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                aFunctor(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESGlobal_BSTScatterTableScrapAllocator

// @f4 0x140ce74d0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESImageSpaceModifier {
// src: RTTI
class TESImageSpaceModifier : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESImageSpaceModifier; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESImageSpaceModifier(Reader* reader, TESImageSpaceModifier** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESImageSpaceModifier*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESImageSpaceModifier

// @f4 0x140ce7530  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESGlobal_bool(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint8_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESGlobal_bool(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x140ce76a0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_TESGlobal_bool(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESGlobal_bool_BSTScatterTableScrapAllocator_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESGlobal_bool(table);
    }
}

// @f4 0x140ce7730  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_TESGlobal_bool_ctor {
extern const char BSTScatterTableKernel_deadbeef_TESGlobal_bool[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_TESGlobal_bool_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_TESGlobal_bool;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_TESGlobal_bool_ctor

// @f4 0x140ce7790  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_TESGlobal {
struct MemoryManager;

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_TESGlobal_bool;
void MemoryManager_UpdateInitState(MemoryManager*,int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_TESGlobal(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_TESGlobal_bool;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((MemoryManager*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_TESGlobal

// @f4 0x140ce77f0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_TESGlobal {
extern const char BSTScatterTableKernel_deadbeef_TESGlobal_bool[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_TESGlobal(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_TESGlobal_bool;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_TESGlobal

// @f4 0x140ce78c0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_TESGlobal {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_TESGlobal(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_TESGlobal

// @f4 0x140ce7900  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_TESGlobal_bool_ctor {
struct MemoryManager;

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_TESGlobal_bool;
void MemoryManager_UpdateInitState(MemoryManager*,int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_TESGlobal_bool_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_TESGlobal_bool;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((MemoryManager*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_TESGlobal_bool_ctor

// @f4 0x140ce79f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESGlobal_bool {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESGlobal_bool(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_TESGlobal_bool(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_TESGlobal_bool(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESGlobal_bool

// @f4 0x140ce7b50  game/savegame/BGSSaveLoadGlobalData.cpp:831
namespace ns_AddToGlobalsMapFunctor_operator_call {
// src: reasoned name; a stored pointer and its collision chain.
struct PointerTableEntry {
    void* value;
    PointerTableEntry* next;
};

// src: reasoned name; storage used by the insertion and growth operations.
struct PointerTable {
    uint64_t hashPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint32_t generation;
    void* sentinel;
    void* entries;
};

// src: reasoned name; the table follows the owning object's header.
struct PointerTableOwner {
    uint64_t header;
    PointerTable table;
};

// src: reasoned name; indirect access to the table owner.
struct PointerTableHandle {
    PointerTableOwner* owner;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* value, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(PointerTable* table, void* entries, uint32_t hash,
                         PointerTableEntry* value, bool* insert, bool* position);
extern void BSTScatterTableBase_Rehash_TESGlobal_bool(PointerTable* table);

// src: reasoned name; inserts a non-null pointer, growing the table as needed.
uint32_t AddToGlobalsMapFunctor_operator_call(PointerTableHandle* handle, void* value)
{
    PointerTableEntry pglobal;
    pglobal.value = value;
    if (value) {
        PointerTable* table = &handle->owner->table;
        bool insert = true;
        uint32_t hashValue;
        bool position;
        BSCRC32_GenerateCRC_uint64(&hashValue, value, 0);
        uint32_t hash = hashValue;
        while (!BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(table, table->entries, hash, &pglobal, &insert, &position)) {
            BSTScatterTableBase_Rehash_TESGlobal_bool(table);
        }
    }
    return true;
}
}   // namespace ns_AddToGlobalsMapFunctor_operator_call

// @f4 0x140ce7c20  game/savegame/BGSSaveLoadGlobalData.cpp:898
namespace ns_RevertGlobalsFunctor_operator_call {
void BGSConstructFormsInAllFilesMap_AddForm(char*, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t RevertGlobalsFunctor_operator_call(char* arg0, void* apForm)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    BGSConstructFormsInAllFilesMap_AddForm(value1, apForm, 0);
    return BSContainer::Continue;
}
}   // namespace ns_RevertGlobalsFunctor_operator_call

// @f4 0x140ce7c40  game/savegame/BGSSaveLoadGlobalData.cpp:796
namespace ns_SaveGlobalsFunctor_operator_call {
struct Object
{
    uint8_t pad0[0x10]; // +0x0
    uint32_t flags; // +0x10
    uint8_t pad14[0x1c]; // +0x14
    float fvalue; // +0x30
};

struct Buffer
{
    uint8_t pad0[8]; // +0x0
    void* data; // +0x8
    uint32_t capacity; // +0x10
    uint32_t pos; // +0x14
};

struct Functor
{
    Buffer* buffer; // +0x0
    uint32_t count; // +0x8
};

struct FloatHolder
{
    volatile float value; // +0x0
};

void BGSSaveGameBuffer_SaveFormID_TESForm(Buffer*, void*, int);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

int SaveGlobalsFunctor_operator_call(Functor* self, Object* apForm)
{
    unsigned int rawflags = apForm->flags;
    unsigned int shifted = rawflags >> (unsigned char)6;
    unsigned char bit = (unsigned char)((unsigned char)shifted & (unsigned char)1);
    if (bit == 0)
    {
        BGSSaveGameBuffer_SaveFormID_TESForm(self->buffer, apForm, 0);
        float fvalue = apForm->fvalue;
        FloatHolder holder;
        holder.value = fvalue;
        Buffer* buffer = self->buffer;
        uint32_t newpos = buffer->pos + 4;
        if (newpos > buffer->capacity)
            BGSSaveGameBuffer_ExpandBuffer(buffer, (int)newpos);
        uint32_t pos = buffer->pos;
        *(float*)(pos + (uintptr_t)buffer->data) = fvalue;
        buffer->pos = newpos;
        ++self->count;
    }
    return BSContainer::Continue;
}
}   // namespace ns_SaveGlobalsFunctor_operator_call

// @f4 0x140ce7cc0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESGlobal_bool(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140ce7ea0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<TESGlobal*, bool>: one slot of the hash table.
struct TESGlobalBoolEntry {
    void* key;
    bool value;
    TESGlobalBoolEntry* next;
};

// BSTScatterTableKernel for keys TESGlobal* and values bool: the counts of a hash table.
struct TESGlobalBoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESGlobalBoolEntry* GetNewEntry(TESGlobalBoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESGlobalBoolEntry* TESGlobalBoolEntryKernel::GetNewEntry(TESGlobalBoolEntry* entries)
{
    TESGlobalBoolEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x140ce7f40  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESGlobal_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_TESGlobal_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESGlobal_Hash

// @f4 0x140ce7fb0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESGlobal_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESGlobal_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESGlobal_bool

// @f4 0x140ce7fc0  shared/tesforms/world/ImageSpaceModifierInstance.h:72
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    float unk20;
};

float ImageSpaceModifierInstance_QAge(C* self)
{
    return self->unk20;
}

// @f4 0x140ce7fd0  shared/tesforms/world/ImageSpaceModifierInstance.h:101
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
};
int ImageSpaceModifierInstance_QFlags(const UnknownRecord* record)
{
    return record->unk24;
}

// @f4 0x140ce7fe0  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged; the identity accessor.
void* BSTScatterTableDefaultKVStorage_TESGlobal_bool_QKey(void* object)
{
    return object;
}

// @f4 0x140ce7ff0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_TESGlobal_bool_BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}

// @f4 0x140ce8000  shared/tesforms/world/ImageSpaceModifierInstance.h:95
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    bool flag : 1;
};
bool ImageSpaceModifierInstance_QPermanent(const Record* record)
{
    return record->flag;
}

// @f4 0x140ce8010  shared/tesforms/world/ImageSpaceModifierInstance.h:66
struct Self {
    void* f000; void* f008;
    float value;
};

// src: reasoned - field accessor at offset 0x10
float ImageSpaceModifierInstance_QStrength(Self* self)
{
    return self->value;
}

// @f4 0x140ce8020  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESGlobal_bool {
extern char BSTScatterTableKernel_deadbeef_TESGlobal_bool;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_TESGlobal_bool() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_TESGlobal_bool() const
{
    return &BSTScatterTableKernel_deadbeef_TESGlobal_bool;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESGlobal_bool

// @f4 0x140ce8030  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESGlobal_bool_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESGlobal_bool_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESGlobal_bool_QValue

// @f4 0x140ce8040  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESGlobal_bool {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESGlobal_bool(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESGlobal_bool

// @f4 0x140ce8050  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESGlobal_bool {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_TESGlobal_bool();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESGlobal(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_TESGlobal_bool()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESGlobal(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESGlobal_bool

// @f4 0x140ce8120  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESGlobal_BSTDefaultScrapScatterTable {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESGlobal_BSTDefaultScrapScatterTable(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESGlobal_BSTDefaultScrapScatterTable

// @f4 0x140ce8170  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESGlobal_BSTScatterTableScrapAllocator {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_TESGlobal_BSTScatterTableScrapAllocator(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESGlobal_BSTScatterTableScrapAllocator

// @f4 0x140ce8190  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESGlobal_BSTScatterTableScrapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESGlobal_BSTScatterTableScrapAllocator(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESGlobal_BSTScatterTableScrapAllocator(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESGlobal_BSTScatterTableScrapAllocator

// @f4 0x140ce8200  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESGlobal {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESGlobal_bool(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESGlobal(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESGlobal_bool(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESGlobal

// @f4 0x140ce8350  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESGlobal {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESGlobal_bool(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESGlobal(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESGlobal_bool_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESGlobal_bool(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESGlobal

// @f4 0x142a9c560  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData

// @f4 0x142a9c590  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSaveLoadGlobalData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9c5a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData

// @f4 0x142a9c5b0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData);
}

// @f4 0x142a9c5c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData

// @f4 0x142a9c5d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData

// @f4 0x142a9c5e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData

// @f4 0x142a9c5f0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData

// @f4 0x142a9c610  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData

// @f4 0x142a9c630  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData

// @f4 0x142a9c650  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData();

void init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData

// @f4 0x142a9c670  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData

// @f4 0x142a9c690  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData

// @f4 0x142a9c6b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData {

extern FixedString BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
extern void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData();
FixedString* BSFixedString_ctor(FixedString* destination);
int atexit_atonexit(void (*cleanup)());

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData

// @f4 0x142a9c6d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData

// @f4 0x142a9c6f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData

// @f4 0x142a9c710  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData

// @f4 0x142a9c730  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData {
void BSFixedString_ctor(void* dst);
void atexit_atonexit(void* target);

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
extern unsigned char atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData;

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(&atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData

// @f4 0x142a9c750  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData

// @f4 0x142a9c770  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData);
}

// @f4 0x142a9c790  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSSaveLoadGlobalData {
extern float DEG_1_BGSSaveLoadGlobalData;
extern float real_41700000;
extern float DEG_15_BGSSaveLoadGlobalData;

void init_DEG_15_BGSSaveLoadGlobalData()
{
	DEG_15_BGSSaveLoadGlobalData = real_41700000 * DEG_1_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_DEG_15_BGSSaveLoadGlobalData

// @f4 0x142a9c7b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSSaveLoadGlobalData {
extern float DEG_TO_RAD_BGSSaveLoadGlobalData;
extern float DEG_1_BGSSaveLoadGlobalData;

void init_DEG_1_BGSSaveLoadGlobalData()
{
    DEG_1_BGSSaveLoadGlobalData = DEG_TO_RAD_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_DEG_1_BGSSaveLoadGlobalData

// @f4 0x142a9c7d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSSaveLoadGlobalData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSaveLoadGlobalData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSSaveLoadGlobalData, 0);
}

// @f4 0x142a9c7e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadGlobalData {
extern float fHk2BSScaleSC_BGSSaveLoadGlobalData;
extern float fBS2HkScaleSC_BGSSaveLoadGlobalData;

float init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadGlobalData()
{
    fBS2HkScaleSC_BGSSaveLoadGlobalData = 1.0f / fHk2BSScaleSC_BGSSaveLoadGlobalData;
    return 1.0f / fHk2BSScaleSC_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSaveLoadGlobalData

// @f4 0x142a9c800  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadGlobalData {
extern float DEG_15_BGSSaveLoadGlobalData;
extern float fMaxAngleToConsiderForwardC_BGSSaveLoadGlobalData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadGlobalData()
{
    fMaxAngleToConsiderForwardC_BGSSaveLoadGlobalData = DEG_15_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSaveLoadGlobalData

// @f4 0x142a9c820  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadGlobalData {
extern float DEG_1_BGSSaveLoadGlobalData;
extern float fSmallAngleS_BGSSaveLoadGlobalData;

void init_Movement_Constants_fSmallAngleS_BGSSaveLoadGlobalData()
{
    fSmallAngleS_BGSSaveLoadGlobalData = DEG_1_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSaveLoadGlobalData

// @f4 0x142a9c840  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadGlobalData {
extern float DEG_1_BGSSaveLoadGlobalData;
extern float fSmallAngleSpeedS_BGSSaveLoadGlobalData;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadGlobalData()
{
    fSmallAngleSpeedS_BGSSaveLoadGlobalData = DEG_1_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSaveLoadGlobalData

// @f4 0x142a9c860  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSSaveLoadGlobalData;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSSaveLoadGlobalData, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData

// @f4 0x142a9c890  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSSaveLoadGlobalData[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData();

void init_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSSaveLoadGlobalData, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData

// @f4 0x142a9c8c0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSSaveLoadGlobalData;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSSaveLoadGlobalData, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData

// @f4 0x142a9c8f0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSSaveLoadGlobalData;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSSaveLoadGlobalData, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData

// @f4 0x142a9c920  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData

// @f4 0x142a9c950  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadGlobalData {
extern float fBS2HkScaleSC_BGSSaveLoadGlobalData;
extern float vBS2HkScaleSC_BGSSaveLoadGlobalData;
extern float vBS2HkScaleSC_m128_f32_1_BGSSaveLoadGlobalData;
extern float vBS2HkScaleSC_m128_f32_2_BGSSaveLoadGlobalData;

void init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadGlobalData()
{
	vBS2HkScaleSC_BGSSaveLoadGlobalData = fBS2HkScaleSC_BGSSaveLoadGlobalData;
	vBS2HkScaleSC_m128_f32_1_BGSSaveLoadGlobalData = fBS2HkScaleSC_BGSSaveLoadGlobalData;
	vBS2HkScaleSC_m128_f32_2_BGSSaveLoadGlobalData = fBS2HkScaleSC_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSaveLoadGlobalData

// @f4 0x142a9c980  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadGlobalData {
extern float fHk2BSScaleSC_BGSSaveLoadGlobalData;
extern float vHk2BSScaleSC_BGSSaveLoadGlobalData;
extern float vHk2BSScaleSC_m128_f32_1_BGSSaveLoadGlobalData;
extern float vHk2BSScaleSC_m128_f32_2_BGSSaveLoadGlobalData;

void init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadGlobalData()
{
	vHk2BSScaleSC_BGSSaveLoadGlobalData = fHk2BSScaleSC_BGSSaveLoadGlobalData;
	vHk2BSScaleSC_m128_f32_1_BGSSaveLoadGlobalData = fHk2BSScaleSC_BGSSaveLoadGlobalData;
	vHk2BSScaleSC_m128_f32_2_BGSSaveLoadGlobalData = fHk2BSScaleSC_BGSSaveLoadGlobalData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSaveLoadGlobalData

// @f4 0x142bd7fe0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSaveLoadGlobalData

// @f4 0x142bd8040
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSSaveLoadGlobalData()
{
}

// @f4 0x142bd8050
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSSaveLoadGlobalData

// @f4 0x142bd8060
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSSaveLoadGlobalData

// @f4 0x142bd8070
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSSaveLoadGlobalData

// @f4 0x142bd8080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSSaveLoadGlobalData

// @f4 0x142bd8090
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSSaveLoadGlobalData

// @f4 0x142bd80a0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureRangeParamTypes_BGSSaveLoadGlobalData

// @f4 0x142bd80b0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData

// @f4 0x142bd80c0
namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureRangeExecState_IProcedureTreeExecState_TypeName_BGSSaveLoadGlobalData

// @f4 0x142bd80d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSSaveLoadGlobalData

// @f4 0x142bd80e0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData

// @f4 0x142bd80f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSSaveLoadGlobalData

// @f4 0x142bd8100
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData

// @f4 0x142bd8110
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSSaveLoadGlobalData

// @f4 0x142bd8120
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSSaveLoadGlobalData

// @f4 0x142bd8130
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSSaveLoadGlobalData

// @f4 0x142bd8140
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }

// @f4 0x142bd8150
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSSaveLoadGlobalData

// @f4 0x142bd8160
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSSaveLoadGlobalData;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData() { BSFixedString_dtor(&sBaseObjectNameC_BGSSaveLoadGlobalData); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSSaveLoadGlobalData

// @f4 0x142bd8170
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSSaveLoadGlobalData;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData() { BSFixedString_dtor(&sEmptyStateNameC_BGSSaveLoadGlobalData); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSSaveLoadGlobalData

// @f4 0x142bd8180
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSSaveLoadGlobalData;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData() { BSFixedString_dtor(&sSelfVarNameC_BGSSaveLoadGlobalData); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSSaveLoadGlobalData

// @f4 0x142bd8190
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSSaveLoadGlobalData;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData() { BSFixedString_dtor(&sStateVarNameC_BGSSaveLoadGlobalData); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSSaveLoadGlobalData

// @f4 0x142bd81a0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSSaveLoadGlobalData
