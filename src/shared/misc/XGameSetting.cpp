// Functions of shared/misc/XGameSetting in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140254bb0  shared/misc/XGameSetting.cpp:135
namespace ns_GameSettingCollection_ReadSetting_Setting {
extern void (*GameSettingCollection_RWPolicy)(void* handle); // an imported function, called through its pointer

// Reasoned: passes the handle at 0x110 to the import.
struct GameSettingCollection
{
    void GameSettingCollection_ReadSetting();

    uint8_t unk000[0x110];
    void*   pHandle; // 0x110
};

void GameSettingCollection::GameSettingCollection_ReadSetting()
{
    GameSettingCollection_RWPolicy(pHandle);
}
}   // namespace ns_GameSettingCollection_ReadSetting_Setting

// @f4 0x140254bd0  shared/misc/XGameSetting.cpp:145
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool GameSettingCollection_Open(Obj* self) { return self->m_value != 0; }

// @f4 0x140254bf0  shared/misc/XGameSetting.cpp:154
namespace ns_GameSettingCollection_Close {
// Stand-in for INISettingCollection.
struct GameSettingCollection {
    char pad000[0x110];
    void* pHandle;  // 110

    bool GameSettingCollection_Close();
};

// src: RTTI - INISettingCollection, virtual function slot 6: close (forget the file handle); always succeeds.
bool GameSettingCollection::GameSettingCollection_Close()
{
    pHandle = NULL;
    return true;
}
}   // namespace ns_GameSettingCollection_Close

// @f4 0x140254d50  shared/misc/XGameSetting.cpp:35
// Always false (a trivial override).
bool DefaultWriteSetting()
{
    return false;
}

// @f4 0x140254d60  shared/misc/XGameSetting.cpp:40
// src: PC_PDB_2019 0x140254d60
extern "C" bool TESFile_NextChunk(void* file);            // TESFile::NextChunk
extern "C" int  TESFile_GetTESChunk(void* file);            // TESFile::GetTESChunk
extern "C" bool TESFile_GetChunkData_uint(void* file, void* dst, unsigned int size); // GetChunkData
extern "C" void BGSLocalizedString_ctor(void* local);           // BGSLocalizedString ctor
extern "C" void BGSLocalizedString_LoadChunk(void* local, void* file); // LoadChunk
extern "C" const char* BGSLocalizedString_QString(const void* local); // GetTextAfterLocalizationId
extern "C" void Setting_operator_assign_char(void* setting, const char* text); // Setting::operator=
extern "C" void BSFixedStringCS_dtor(void* local);           // BSFixedStringCS destructor
extern "C" void SettingHandlerMap_SettingUpdated(const void* setting);   // SettingUpdated
extern "C" int  Setting_DataType(const char* key);       // Setting::DataType

bool DefaultReadSetting(TESFile* apFile, Setting& arSetting)
{
    bool result = false;
    if (apFile) {
        TESFile_NextChunk(apFile);
        if (TESFile_GetTESChunk(apFile) == 0x41544144) {
            unsigned char raw[8];
            switch (Setting_DataType(arSetting.pKey)) {
            case 6: {
                BGSLocalizedString_ctor(raw);
                BGSLocalizedString_LoadChunk(raw, apFile);
                Setting_operator_assign_char(&arSetting, BGSLocalizedString_QString(raw));
                result = true;
                BSFixedStringCS_dtor(raw);
                break;
            }
            case 5:
                result = TESFile_GetChunkData_uint(apFile, raw, 4);
                if (result) {
                    arSetting.uValue.f = *(float*)raw;
                    SettingHandlerMap_SettingUpdated(&arSetting);
                }
                break;
            case 0:
            case 3:
            case 4:
                result = TESFile_GetChunkData_uint(apFile, raw, 4);
                if (result) {
                    arSetting.uValue.i = *(int*)raw;
                    SettingHandlerMap_SettingUpdated(&arSetting);
                }
                break;
            }
        }
    }
    return result;
}

// @f4 0x140254ea0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_XGameSetting_lambda_d778b045_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool XGameSetting_lambda_d778b045_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_XGameSetting_lambda_d778b045_operator_call

// @f4 0x140254f30  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool XGameSetting_lambda_4a016c36_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140254f50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_XGameSetting_lambda_4a016c36_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool XGameSetting_lambda_4a016c36_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_XGameSetting_lambda_4a016c36_helper_func_cdecl

// @f4 0x140254f80  bsmain/Setting.h:210
namespace ns_Setting_operator_assign_float {
struct FloatHolder {
    void* unk00;
    float value;
};

void SettingHandlerMap_SettingUpdated(FloatHolder* self);

FloatHolder* Setting_operator_assign_float(FloatHolder* self, float afValue)
{
    self->value = afValue;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}
}   // namespace ns_Setting_operator_assign_float

// @f4 0x140254fc0  bsmain/Setting.h:574
struct Object;
struct Local8;

struct Object
{
	char pad00[0x128];
	unsigned __int64 u128;
};

struct Local8
{
	unsigned __int64 u0;
};

unsigned char BSTBTreePolicy_Search_Setting(unsigned __int64, unsigned __int64, void*);

unsigned char SettingCollectionMap_Setting_Get(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	unsigned __int64 u1282 = apThis->u128;
	kLocal8.u0 = auiArg2;
	if (u1282)
	{
	unsigned char setting = BSTBTreePolicy_Search_Setting(u1282, auiArg1, &kLocal8);
	return (unsigned char)setting;
	}
	return 0;
}

// @f4 0x1429bd150  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_XGameSetting;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_XGameSetting(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_XGameSetting);
}

// @f4 0x142b60b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_XGameSetting {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_XGameSetting()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_XGameSetting
