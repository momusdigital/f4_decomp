// Functions of game/script/bindings/BGSUtilityBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>
#include <intrin.h>
#include <cstdint>
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "shared/MessageObject.h"
#include "shared/PapyrusVariable.h"
#include "shared/StringHandle.h"
#include "MemoryManager.h"
#include "types/Main.h"

// @f4 0x141451a60  game/script/bindings/BGSUtilityBindings.cpp:59
namespace ns_BGSUtilityBindings_lambda_ac92e720_operator_call {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool BGSUtilityBindings_lambda_ac92e720_operator_call(Holder* holder, void* arArgs)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, arArgs, holder->unknown008);
    return true;
}
}   // namespace ns_BGSUtilityBindings_lambda_ac92e720_operator_call

// @f4 0x141451c40  game/script/bindings/BGSUtilityBindings.cpp:76
namespace ns_BGSUtilityBindings_lambda_322960b9_operator_call {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool BGSUtilityBindings_lambda_322960b9_operator_call(Holder* holder, void* arArgs)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, arArgs, holder->unknown008);
    return true;
}
}   // namespace ns_BGSUtilityBindings_lambda_322960b9_operator_call

// @f4 0x141451c80  game/script/bindings/BGSUtilityBindings.cpp:84
namespace ns_BGSUtilityBindings_lambda_2c634954_operator_call {
// Stand-in for the owner: two object pointers, each resolved through the same lookup.
struct Owner
{
    void* first;
    void* second;
};

// Text buffer the formatting helper writes into; its result pointer follows the text.
struct FormatBuffer
{
    char text[0x400];
    const char* result;
    uint32_t length;
    FormatBuffer() : result(0), length(0) {}
};

extern char str_Failed_to_call_global_function_s_s_scrip;
extern char str_empty;

void* BSFixedString_QString(void* object);

void BSFixedString_operator_shl(BSFixedString* target, const char* text);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* buffer, const char* format, void* second, void* first);

// Generic: format a name from two looked-up objects, falling back to a fixed text when the result is empty.
void BGSUtilityBindings_lambda_2c634954_operator_call(Owner* owner, BSFixedString* arError, void* unusedContext)
{
    FormatBuffer buffer;
    void* first = BSFixedString_QString(owner->second);
    void* second = BSFixedString_QString(owner->first);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, &str_Failed_to_call_global_function_s_s_scrip, second, first);
    const char* text = buffer.result ? buffer.result : &str_empty;
    BSFixedString_operator_shl(arError, text);
}
}   // namespace ns_BGSUtilityBindings_lambda_2c634954_operator_call

// @f4 0x141451e80  game/script/bindings/BGSUtilityBindings.cpp:123
namespace ns_GameScript_st_Utility_GetCurrentRealTime {
namespace BSScript { class IVirtualMachine; }
extern uint64_t appTimer_uiLastTime;   // milliseconds since the game started

namespace GameScript {

// src: STRING "GetCurrentRealTime" (native function of the script class Utility)
float st_Utility_GetCurrentRealTime(BSScript::IVirtualMachine*, unsigned int, void*)
{
    return appTimer_uiLastTime * 0.001f;
}

}
}   // namespace ns_GameScript_st_Utility_GetCurrentRealTime

// @f4 0x141451eb0  game/script/bindings/BGSUtilityBindings.cpp:135
namespace ns_GameScript_st_Utility_GetCurrentStackID {
// Same code as 0x1428ca780 (matched). Original name unknown.

int GameScript_st_Utility_GetCurrentStackID(int apVM, int auiStackID)
{
    (void)apVM;
    return auiStackID;
}
}   // namespace ns_GameScript_st_Utility_GetCurrentStackID

// @f4 0x141451f00  game/script/bindings/BGSUtilityBindings.cpp:178
namespace ns_GameScript_GetSetting {
extern void* SettingT_INIPrefSettingCollection_pCollection;
extern void* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void SettingT_INIPrefSettingCollection_InitCollection();
void* SettingCollectionList_Setting_GetPtr(void*, void*);
void* BSFixedString_QString(void*);

void GameScript_GetSetting(void* astrName)
{
    void* result = BSFixedString_QString(astrName);
    SettingT_INISettingCollection_InitCollection();
    if (SettingCollectionList_Setting_GetPtr(SettingT_INISettingCollection_pCollection, result) == 0) {
        void* result2 = BSFixedString_QString(astrName);
        SettingT_INIPrefSettingCollection_InitCollection();
        SettingCollectionList_Setting_GetPtr(SettingT_INIPrefSettingCollection_pCollection, result2);
    }
}
}   // namespace ns_GameScript_GetSetting

// @f4 0x1414520a0  game/script/bindings/BGSUtilityBindings.cpp:218
namespace ns_GameScript_st_Utility_SetINIFloat {
typedef uint64_t vfunc_t(...);

int BSsprintf(char *, unsigned __int64, char const *, ...);
void GameScript_st_Utility_SetINIFloat(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, float a5);

extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
extern uint8_t * SettingT_INIPrefSettingCollection_pCollection;
extern uint8_t * SettingT_INISettingCollection_pCollection;
void SettingT_INISettingCollection_InitCollection();

void SettingT_INIPrefSettingCollection_InitCollection();
uint8_t * SettingCollectionList_Setting_GetPtr(uint8_t *, char *);
uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);

void SettingHandlerMap_SettingUpdated(uint8_t *);
uint32_t Setting_DataType(char *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);

void GameScript_st_Utility_SetINIFloat(int64_t *apVM,uint32_t auiStackID,uint64_t a3,uint8_t *arg1, float arg2)
{
    uint32_t SVar1;
    char *v2;
    uint8_t *ptr;
    char *v4;
    struct { uint8_t **f0; char *f1; } m_s428;
    uint8_t s418[16];
    char sbuffer [1024];

    v2 = ((char *)(((BSFixedString *)(arg1))->QString()));
    SettingT_INISettingCollection_InitCollection();
    ptr = SettingCollectionList_Setting_GetPtr(SettingT_INISettingCollection_pCollection,v2);
    if (ptr == (uint8_t *)0x0) {
        v2 = ((char *)(((BSFixedString *)(arg1))->QString()));
        SettingT_INIPrefSettingCollection_InitCollection();
        ptr = SettingCollectionList_Setting_GetPtr(SettingT_INIPrefSettingCollection_pCollection,v2);
        if (ptr == (uint8_t *)0x0) {
            v2 = ((char *)(((BSFixedString *)(arg1))->QString()));
            v4 = "INI setting \"%s\" does not exist";
            goto LAB;
        }
    }
    SVar1 = Setting_DataType(*(char **)(ptr + 0x10));
    if (SVar1 == 5) {
        *(float *)(ptr + 8) = arg2;
        SettingHandlerMap_SettingUpdated(ptr);
        return;
    }
    v2 = ((char *)(((BSFixedString *)(arg1))->QString()));
    v4 = "INI setting \"%s\" is not a float";
LAB:
    BSsprintf(sbuffer, 0x400, (char const *)(v4), v2);
    BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s428.f0);
    m_s428.f0 = (uint8_t **)(&BSScript_Internal_CachedErrorMessageImpl_char_vftable_2);
    m_s428.f1 = sbuffer;
    BSFixedString_ctor(s418);
    (*(vfunc_t *)(*(vfunc_t **)(*apVM + 0x1e0)))(apVM,&m_s428.f0,auiStackID,2);
    BSFixedString_dtor(s418);
    BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s428.f0);
    return;
}
}   // namespace ns_GameScript_st_Utility_SetINIFloat

// @f4 0x1414521e0  game/script/bindings/BGSUtilityBindings.cpp:245
namespace ns_GameScript_st_Utility_SetINIInt {
// GameScript::`anonymous namespace'::st_Utility_SetINIInt  // src: PDB 1.10.155
// Sets an int-valued INI setting, or posts a cached error to the VM's logger.

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl<char *>  // src: PDB 1.10.155
//   +0x00 vftable
//   +0x08 Message
//   +0x10 sCachedValue
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

// Setting holds its union value at +8 and its name key at +0x10.  // src: PDB 1.10.155
struct Setting
{
    char reserved[8];
    int value;
    int reserved2;
    const char* pKey;
};

extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];  // CachedErrorMessageImpl<char *> vftable
extern const char str_INI_setting_s_does_not_exist[];            // "INI setting \"%s\" does not exist"
extern const char str_INI_setting_s_is_not_an_int[];            // "INI setting \"%s\" is not an int"
extern void* SettingT_INIPrefSettingCollection_pCollection;                   // INIPrefSettingCollection::pCollection
extern void* SettingT_INISettingCollection_pCollection;                   // INISettingCollection::pCollection

extern "C" {
const char* BSFixedString_QString(BSFixedString* self);                       // BSFixedString::QString
void SettingT_INISettingCollection_InitCollection();                                                 // SettingT<INISettingCollection>::InitCollection
void SettingT_INIPrefSettingCollection_InitCollection();                                                 // SettingT<INIPrefSettingCollection>::InitCollection
Setting* SettingCollectionList_Setting_GetPtr(void* collection, const char* name);            // SettingCollectionList<Setting>::GetPtr
int Setting_DataType(const char* key);                                   // Setting::DataType
void SettingHandlerMap_SettingUpdated(Setting* setting);                                 // SettingHandlerMap::SettingUpdated
int BSsprintf_char_uint64(char* buffer, unsigned int size, const char* format, const char* value); // BSsprintf
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);                         // ICachedErrorMessage ctor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);                         // ICachedErrorMessage dtor
void BSFixedString_ctor(BSFixedString* self);                              // BSFixedString ctor
void BSFixedString_dtor(BSFixedString* self);                              // BSFixedString dtor
}

void GameScript_st_Utility_SetINIInt(IVirtualMachine* apVM, unsigned int auiStackID, void*, BSFixedString* arg1, int arg2)
{
    CachedErrorMessage msg;
    char sbuffer[1024];

    const char* name = BSFixedString_QString(arg1);
    SettingT_INISettingCollection_InitCollection();
    Setting* setting = SettingCollectionList_Setting_GetPtr(SettingT_INISettingCollection_pCollection, name);
    if (setting == nullptr)
    {
        name = BSFixedString_QString(arg1);
        SettingT_INIPrefSettingCollection_InitCollection();
        setting = SettingCollectionList_Setting_GetPtr(SettingT_INIPrefSettingCollection_pCollection, name);
        if (setting == nullptr)
        {
            name = BSFixedString_QString(arg1);
            BSsprintf_char_uint64(sbuffer, 0x400, str_INI_setting_s_does_not_exist, name);
            goto post_error;
        }
    }

    if (Setting_DataType(setting->pKey) == 3)
    {
        setting->value = arg2;
        SettingHandlerMap_SettingUpdated(setting);
        return;
    }

    name = BSFixedString_QString(arg1);
    BSsprintf_char_uint64(sbuffer, 0x400, str_INI_setting_s_is_not_an_int, name);

post_error:
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
    msg.Message = sbuffer;
    BSFixedString_ctor(&msg.sCachedValue);

    // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
        apVM, &msg, auiStackID, 2);

    BSFixedString_dtor(&msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace ns_GameScript_st_Utility_SetINIInt

// @f4 0x141452460  game/script/bindings/BGSUtilityBindings.cpp:299
namespace ns_GameScript_latentST_Utility_Wait {
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;

void GameScript_TimerEventHandler_WaitLatent(void* manager, float amount, int kind, void* target);

// src: reasoned; GameScript_TimerEventHandler_WaitLatent on the global manager with the amount, kind and target; returns true. Name unknown.
bool GameScript_latentST_Utility_Wait(void* apVM, int auiStackID, void* unused, float arg1)
{
    GameScript_TimerEventHandler_WaitLatent(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, arg1, auiStackID, apVM);
    return true;
}
}   // namespace ns_GameScript_latentST_Utility_Wait

// @f4 0x141452490  game/script/bindings/BGSUtilityBindings.cpp:310
namespace ns_GameScript_latentST_Utility_WaitGameTime {
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;

void GameScript_TimerEventHandler_WaitGameTimeLatent(void* manager, float amount, int kind, void* target);

// src: reasoned; GameScript_TimerEventHandler_WaitGameTimeLatent on the global manager with the amount, kind and target; returns true. Name unknown.
bool GameScript_latentST_Utility_WaitGameTime(void* apVM, int auiStackID, void* unused, float arg1)
{
    GameScript_TimerEventHandler_WaitGameTimeLatent(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, arg1, auiStackID, apVM);
    return true;
}
}   // namespace ns_GameScript_latentST_Utility_WaitGameTime

// @f4 0x1414524c0  game/script/bindings/BGSUtilityBindings.cpp:321
namespace ns_GameScript_latentST_Utility_WaitMenuMode {
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;

void GameScript_TimerEventHandler_WaitMenuModeLatent(void* manager, float amount, int kind, void* target);

// src: reasoned; GameScript_TimerEventHandler_WaitMenuModeLatent on the global manager with the amount, kind and target; returns true. Name unknown.
bool GameScript_latentST_Utility_WaitMenuMode(void* apVM, int auiStackID, void* unused, float arg1)
{
    GameScript_TimerEventHandler_WaitMenuModeLatent(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, arg1, auiStackID, apVM);
    return true;
}
}   // namespace ns_GameScript_latentST_Utility_WaitMenuMode

// @f4 0x1414524f0  game/script/bindings/BGSUtilityBindings.cpp:489
namespace ns_GameScript_latentST_Utility_CaptureFrameRate {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void* BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern "C" const char str_CaptureFrameRate_not_supported_on_non_be[];

struct Cls {
    uint8_t unk00[0x1e0];
};

struct CachedErrorMessage {
    void* vftable;
    const char* message;
};

extern "C" bool GameScript_latentST_Utility_CaptureFrameRate(Cls* apVM, uint32_t auiStackID)
{
    CachedErrorMessage msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.message = str_CaptureFrameRate_not_supported_on_non_be;
    uint8_t buf[0x10];
    BSFixedString_ctor(buf);
    void** vtbl = *reinterpret_cast<void***>(apVM);
    reinterpret_cast<void(*)(void*, CachedErrorMessage*, uint32_t, int)>(vtbl[0x3c])(apVM, &msg, auiStackID, 2);
    BSFixedString_dtor(buf);
    BSScript_ICachedErrorMessage_dtor(&msg);
    return true;
}
}   // namespace ns_GameScript_latentST_Utility_CaptureFrameRate

// @f4 0x141452570  game/script/bindings/BGSUtilityBindings.cpp:506
namespace ns_GameScript_st_Utility_StartFrameRateCapture {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern "C" void* str_StartFrameRateCapture_not_supported_on_n;

struct CachedErrorMessage {
    void* vtable;
    void* unk08;
};

extern "C" void GameScript_st_Utility_StartFrameRateCapture(void* apVM, uint32_t auiStackID)
{
    CachedErrorMessage msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.unk08 = &str_StartFrameRateCapture_not_supported_on_n;

    uint8_t buffer[0x10];
    BSFixedString_ctor(buffer);

    void** vtable = *reinterpret_cast<void***>(apVM);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(apVM, &msg, auiStackID, 2);

    BSFixedString_dtor(buffer);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace ns_GameScript_st_Utility_StartFrameRateCapture

// @f4 0x1414525f0  game/script/bindings/BGSUtilityBindings.cpp:520
namespace ns_GameScript_st_Utility_EndFrameRateCapture {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern "C" void* str_EndFrameRateCapture_not_supported_on_non;

struct CachedErrorMessage {
    void* vtable;
    void* unk08;
};

extern "C" void GameScript_st_Utility_EndFrameRateCapture(void* apVM, uint32_t auiStackID)
{
    CachedErrorMessage msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.unk08 = &str_EndFrameRateCapture_not_supported_on_non;

    uint8_t buffer[0x10];
    BSFixedString_ctor(buffer);

    void** vtable = *reinterpret_cast<void***>(apVM);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(apVM, &msg, auiStackID, 2);

    BSFixedString_dtor(buffer);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace ns_GameScript_st_Utility_EndFrameRateCapture

// @f4 0x141452670  game/script/bindings/BGSUtilityBindings.cpp:535
namespace ns_GameScript_st_Utility_GetAverageFrameRate {
// GameScript::`anonymous namespace'::st_Utility_GetAverageFrameRate  // src: PDB 1.10.155
// Frame-rate capture is not available in this build, so the function posts a cached
// error to the VM's logger and returns zero.

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl<const char *>  // src: PDB 1.10.155
//   +0x00 vftable
//   +0x08 Message
//   +0x10 sCachedValue
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];  // CachedErrorMessageImpl<const char *> vftable
extern const char str_GetAverageFrameRate_not_supported_on_non[];           // "GetAverageFrameRate not supported on non-betaversion builds."

extern "C" {
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);  // ICachedErrorMessage ctor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);  // ICachedErrorMessage dtor
void BSFixedString_ctor(BSFixedString* self);       // BSFixedString ctor
void BSFixedString_dtor(BSFixedString* self);       // BSFixedString dtor
}

// GameScript_st_Utility_GetAverageFrameRate  // src: PDB 1.10.155
float GameScript_st_Utility_GetAverageFrameRate(IVirtualMachine* apVM, unsigned int auiStackID, void*)
{
    CachedErrorMessage msg;

    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.Message = str_GetAverageFrameRate_not_supported_on_non;
    BSFixedString_ctor(&msg.sCachedValue);

    // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
        apVM, &msg, auiStackID, 2);

    BSFixedString_dtor(&msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&msg);
    return 0.0f;
}
}   // namespace ns_GameScript_st_Utility_GetAverageFrameRate

// @f4 0x1414526f0  game/script/bindings/BGSUtilityBindings.cpp:552
namespace ns_GameScript_st_Utility_GetMinFrameRate {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_GetMinFrameRate_not_supported_on_non_bet;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: returns zero after reporting the error message.
float GameScript_st_Utility_GetMinFrameRate(IVirtualMachine* apVM, unsigned int auiStackID)
{
    CachedErrorMessageImpl errorMessage;
    BSScript_ICachedErrorMessage_ctor(&errorMessage);
    errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    errorMessage.message = &str_GetMinFrameRate_not_supported_on_non_bet;
    BSFixedString_ctor(&errorMessage.name);
    apVM->LogError(&errorMessage, auiStackID, 2);
    BSFixedString_dtor(&errorMessage.name);
    BSScript_ICachedErrorMessage_dtor(&errorMessage);
    return 0.0f;
}
}   // namespace ns_GameScript_st_Utility_GetMinFrameRate

// @f4 0x141452770  game/script/bindings/BGSUtilityBindings.cpp:569
namespace ns_GameScript_st_Utility_GetMaxFrameRate {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_GetMaxFrameRate_not_supported_on_non_bet;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: returns zero after reporting the error message.
float GameScript_st_Utility_GetMaxFrameRate(IVirtualMachine* apVM, unsigned int auiStackID)
{
    CachedErrorMessageImpl errorMessage;
    BSScript_ICachedErrorMessage_ctor(&errorMessage);
    errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    errorMessage.message = &str_GetMaxFrameRate_not_supported_on_non_bet;
    BSFixedString_ctor(&errorMessage.name);
    apVM->LogError(&errorMessage, auiStackID, 2);
    BSFixedString_dtor(&errorMessage.name);
    BSScript_ICachedErrorMessage_dtor(&errorMessage);
    return 0.0f;
}
}   // namespace ns_GameScript_st_Utility_GetMaxFrameRate

// @f4 0x1414527f0  game/script/bindings/BGSUtilityBindings.cpp:590
namespace ns_GameScript_st_Utility_EnterTestData {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern "C" void* str_EnterTestData_not_supported_on_Win32_non;

struct CachedErrorMessage {
    void* vtable;
    void* unk08;
};

extern "C" void GameScript_st_Utility_EnterTestData(void* apVM, uint32_t auiStackID)
{
    CachedErrorMessage msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.unk08 = &str_EnterTestData_not_supported_on_Win32_non;

    uint8_t buffer[0x10];
    BSFixedString_ctor(buffer);

    void** vtable = *reinterpret_cast<void***>(apVM);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(apVM, &msg, auiStackID, 2);

    BSFixedString_dtor(buffer);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace ns_GameScript_st_Utility_EnterTestData

// @f4 0x141452870  game/script/bindings/BGSUtilityBindings.cpp:645
namespace ns_GameScript_st_Utility_PostStartUpTimes {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern "C" void* str_PostStartUpTimes_not_supported_on_non_be;

struct CachedErrorMessage {
    void* vtable;
    void* unk08;
};

extern "C" void GameScript_st_Utility_PostStartUpTimes(void* apVM, uint32_t auiStackID)
{
    CachedErrorMessage msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.unk08 = &str_PostStartUpTimes_not_supported_on_non_be;

    uint8_t buffer[0x10];
    BSFixedString_ctor(buffer);

    void** vtable = *reinterpret_cast<void***>(apVM);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(apVM, &msg, auiStackID, 2);

    BSFixedString_dtor(buffer);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace ns_GameScript_st_Utility_PostStartUpTimes

// @f4 0x1414528f0  game/script/bindings/BGSUtilityBindings.cpp:720
namespace ns_GameScript_st_Utility_GetCurrentMemory {
// GameScript::`anonymous namespace'::st_Utility_GetCurrentMemory  // src: PDB 1.10.155
// Leaves the result empty and posts a cached error to the VM's logger.

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl<const char *>  // src: PDB 1.10.155
//   +0x00 vftable
//   +0x08 Message
//   +0x10 sCachedValue
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];  // CachedErrorMessageImpl<const char *> vftable
extern const char str_GetCurrentMemory_not_supported_when_memo[];           // "GetCurrentMemory not supported when memory tracking is disabled."

extern "C" {
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);  // ICachedErrorMessage ctor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);  // ICachedErrorMessage dtor
void BSFixedString_ctor(BSFixedString* self);       // BSFixedString ctor
void BSFixedString_dtor(BSFixedString* self);       // BSFixedString dtor
}

// GameScript_st_Utility_GetCurrentMemory  // src: PDB 1.10.155
BSFixedString* GameScript_st_Utility_GetCurrentMemory(BSFixedString* result, IVirtualMachine* apVM, unsigned int auiStackID, void*)
{
    CachedErrorMessage msg;

    BSFixedString_ctor(result);
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.Message = str_GetCurrentMemory_not_supported_when_memo;
    BSFixedString_ctor(&msg.sCachedValue);

    // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
        apVM, &msg, auiStackID, 2);

    BSFixedString_dtor(&msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&msg);
    return result;
}
}   // namespace ns_GameScript_st_Utility_GetCurrentMemory

// @f4 0x141452980  game/script/bindings/BGSUtilityBindings.cpp:737
namespace ns_GameScript_st_Utility_GetBudgetCount {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern "C" void* str_GetBudgetCount_not_supported_when_memory;

struct CachedErrorMessageImpl {
    void* vtable;
    void* unk08;
};

extern "C" int GameScript_st_Utility_GetBudgetCount(void* apVM, uint32_t auiStackID)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(apVM);
    CachedErrorMessageImpl msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    msg.unk08 = &str_GetBudgetCount_not_supported_when_memory;
    uint8_t buf[0x10];
    BSFixedString_ctor(buf);
    void** vtable = *reinterpret_cast<void***>(p);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(p, &msg, auiStackID, 2);
    BSFixedString_dtor(buf);
    BSScript_ICachedErrorMessage_dtor(&msg);
    return 0;
}
}   // namespace ns_GameScript_st_Utility_GetBudgetCount

// @f4 0x141452a90  game/script/bindings/BGSUtilityBindings.cpp:784
namespace ns_GameScript_st_Utility_GetBudgetLimit {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_GetBudgetLimit_not_supported_when_memory;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

void* GameScript_st_Utility_GetBudgetLimit(void* result, void* apVM, uint32_t auiStackID)
{
    BSFixedString_ctor(result);

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = &str_GetBudgetLimit_not_supported_when_memory;
    BSFixedString_ctor(&message.cachedMessage);

    void** vmVtable = *(void***)apVM;
    typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
    ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
    report(apVM, &message, auiStackID, 2);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
    return result;
}
}   // namespace ns_GameScript_st_Utility_GetBudgetLimit

// @f4 0x141452b20  game/script/bindings/BGSUtilityBindings.cpp:813
namespace ns_GameScript_st_Utility_OverBudget {
// src: reasoned name (from its error string). Script native stub used when memory tracking is disabled: reports
// "OverBudget not supported when memory tracking is disabled." as an error on the calling stack and returns false.

extern const char str_OverBudget_not_supported_when_memory_tra[];   // "OverBudget not supported when memory tracking is disabled."

void BSFixedString_ctor(void* string) throw();   // BSFixedString default constructor

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    ~BSFixedString() throw();

    const char* data;
};

namespace BSScript
{
    namespace Internal
    {
        class CachedErrorMessage;
        void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message) throw();   // CachedErrorMessage()
        void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message) throw();   // ~CachedErrorMessage

        // src: RTTI (BSScript::Internal::CachedErrorMessage)
        class __declspec(novtable) CachedErrorMessage
        {
        public:
            CachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
            virtual ~CachedErrorMessage() throw() { BSScript_ICachedErrorMessage_dtor(this); }
        };

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<const char*>)
        template <class T>
        class CachedErrorMessageImpl : public CachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T value) : value(value) {}

            T value;                  // 08
            BSFixedString message;    // 10
        };
    }

    enum ErrorSeverity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2
    };

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk40();
        virtual void Unk41();
        virtual void Unk42();
        virtual void Unk43();
        virtual void Unk44();
        virtual void Unk45();
        virtual void Unk46();
        virtual void Unk47();
        virtual void Unk48();
        virtual void Unk49();
        virtual void Unk50();
        virtual void Unk51();
        virtual void Unk52();
        virtual void Unk53();
        virtual void Unk54();
        virtual void Unk55();
        virtual void Unk56();
        virtual void Unk57();
        virtual void Unk58();
        virtual void Unk59();
        virtual void TraceStack(const Internal::CachedErrorMessage& message, uint32_t stackID, ErrorSeverity severity);
        void Trace(const Internal::CachedErrorMessage& message, uint32_t stackID, ErrorSeverity severity) throw()
        {
            TraceStack(message, stackID, severity);
        }
    };
}

bool OverBudgetNotSupported(BSScript::IVirtualMachine* apVM, uint32_t auiStackID)
{
    apVM->Trace(BSScript::Internal::CachedErrorMessageImpl<const char*>(str_OverBudget_not_supported_when_memory_tra), auiStackID, BSScript::kError);
    return false;
}
}   // namespace ns_GameScript_st_Utility_OverBudget

// @f4 0x141452c30  game/script/bindings/BGSUtilityBindings.cpp:869
namespace ns_GameScript_BindUtilityToScript {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5,
        kVariable = 6
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct IVirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void GameScript_latentST_Utility_CallGlobalFunction();
NativeFunction* BSScript_NativeFunction3_ctor_StaticFunctionTag_bool_BSFixedString(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
extern const void* const BSScript_NativeLatentFunction3_vftable_StaticFunctionTag[];
void GameScript_st_Utility_CallGlobalFunctionNoWait();
NativeFunction* BSScript_NativeFunction3_ctor_StaticFunctionTag_BSFixedString_ArrayWrapper(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_st_Utility_GameTimeToString();
extern const void* const BSScript_NativeFunction1_vftable_BSFixedString_float[];
void GameScript_BindUtilityToScript_st_Utility_GetCurrentGameTime_Utility_GetCurrentGameTime();
extern const void* const BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_vftable[];
void GameScript_st_Utility_GetCurrentRealTime();
void GameScript_st_Utility_GetCurrentStackID();
extern const void* const BSScript_NativeFunction0_BSScript_StaticFunctionTag_unsigned_int_vftable[];
void GameScript_BindUtilityToScript_st_Utility_IsInMenuMode_Utility_IsInMenuMode();
extern const void* const BSScript_NativeFunction0_BSScript_StaticFunctionTag_bool_vftable[];
void GameScript_BindUtilityToScript_st_Utility_RandomInt_Utility_RandomInt();
extern const void* const BSScript_NativeFunction2_BSScript_StaticFunctionTag_int_int_int_vftable[];
void GameScript_BindUtilityToScript_st_Utility_RandomFloat_Utility_RandomFloat();
extern const void* const BSScript_NativeFunction2_vftable_StaticFunctionTag_float[];
void GameScript_st_Utility_SetINIBool();
extern const void* const BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_bool[];
void GameScript_st_Utility_SetINIFloat();
extern const void* const BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_float[];
void GameScript_st_Utility_SetINIInt();
extern const void* const BSScript_NativeFunction2_vftable_StaticFunctionTag_int[];
void GameScript_st_Utility_SetINIString();
extern const void* const BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString[];
void GameScript_latentST_Utility_Wait();
extern const void* const BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_vftable[];
extern const void* const BSScript_NativeLatentFunction1_vftable_StaticFunctionTag[];
void GameScript_latentST_Utility_WaitGameTime();
void GameScript_latentST_Utility_WaitMenuMode();
void GameScript_latentST_Utility_CaptureFrameRate();
extern const void* const BSScript_NativeFunction1_vftable_bool_uint[];
extern const void* const BSScript_NativeLatentFunction1_vftable_uint[];
void GameScript_st_Utility_StartFrameRateCapture();
extern const void* const BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable[];
void GameScript_st_Utility_EndFrameRateCapture();
void GameScript_st_Utility_GetAverageFrameRate();
void GameScript_st_Utility_GetMinFrameRate();
void GameScript_st_Utility_GetMaxFrameRate();
void GameScript_st_Utility_EnterTestData();
NativeFunction* BSScript_NativeFunction5_ctor_StaticFunctionTag_BSFixedString(NativeFunction*, const char*, const char*, NativeCallback, IVirtualMachine*&);
void GameScript_st_Utility_PostStartUpTimes();
void GameScript_st_Utility_GetCurrentMemory();
extern const void* const BSScript_NativeFunction0_vftable[];
void GameScript_st_Utility_GetBudgetCount();
void GameScript_st_Utility_GetCurrentBudget();
extern const void* const BSScript_NativeFunction1_vftable_BSFixedString_uint[];
void GameScript_st_Utility_GetBudgetLimit();
void GameScript_st_Utility_OverBudget();
void GameScript_st_Utility_GetBudgetName();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, true, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, true, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, true, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     IVirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}


inline NativeFunction* ConstructLatentObjectFunction(NativeFunction *function, ObjectFunctionConstructor construct, const char* name,
    const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine, const void *dispatch, ScriptType::Kind result)
{
    construct(function, name, scriptClass, callback, machine);
        function->dispatch = dispatch;
        function->returnType = ScriptType(result);
        function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentObjectFunction(ObjectFunctionConstructor construct, const char *name, const char *scriptClass,
    NativeCallback callback, IVirtualMachine*& machine, const void *dispatch, ScriptType::Kind result)
{
    NativeFunction *function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructLatentObjectFunction(function, construct, name, scriptClass, callback, machine, dispatch, result) : 0;
}

void GameScript_BindUtilityToScript(IVirtualMachine*& apVM)
{
    AllocationContext context;
    context.Enter(0x17);
    apVM->BindNativeMethod(NewLatentObjectFunction(BSScript_NativeFunction3_ctor_StaticFunctionTag_bool_BSFixedString, "CallGlobalFunction", "Utility", GameScript_latentST_Utility_CallGlobalFunction, apVM, BSScript_NativeLatentFunction3_vftable_StaticFunctionTag, ScriptType::kVariable));
    apVM->SetCallableFromTasklets("Utility", "CallGlobalFunction", true);
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction3_ctor_StaticFunctionTag_BSFixedString_ArrayWrapper, "CallGlobalFunctionNoWait", "Utility", GameScript_st_Utility_CallGlobalFunctionNoWait, apVM));
    apVM->SetCallableFromTasklets("Utility", "CallGlobalFunctionNoWait", true);
    apVM->BindNativeMethod(NewFunction1("GameTimeToString", "Utility", GameScript_st_Utility_GameTimeToString, BSScript_NativeFunction1_vftable_BSFixedString_float, ScriptType::kString, ScriptType::kFloat));
    apVM->BindNativeMethod(NewFunction0("GetCurrentGameTime", "Utility", GameScript_BindUtilityToScript_st_Utility_GetCurrentGameTime_Utility_GetCurrentGameTime, BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_vftable, ScriptType::kFloat));
    apVM->BindNativeMethod(NewFunction0("GetCurrentRealTime", "Utility", GameScript_st_Utility_GetCurrentRealTime, BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_vftable, ScriptType::kFloat));
    apVM->BindNativeMethod(NewFunction0("GetCurrentStackID", "Utility", GameScript_st_Utility_GetCurrentStackID, BSScript_NativeFunction0_BSScript_StaticFunctionTag_unsigned_int_vftable, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction0("IsInMenuMode", "Utility", GameScript_BindUtilityToScript_st_Utility_IsInMenuMode_Utility_IsInMenuMode, BSScript_NativeFunction0_BSScript_StaticFunctionTag_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction2("RandomInt", "Utility", GameScript_BindUtilityToScript_st_Utility_RandomInt_Utility_RandomInt, BSScript_NativeFunction2_BSScript_StaticFunctionTag_int_int_int_vftable, ScriptType::kInteger, ScriptType::kInteger, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction2("RandomFloat", "Utility", GameScript_BindUtilityToScript_st_Utility_RandomFloat_Utility_RandomFloat, BSScript_NativeFunction2_vftable_StaticFunctionTag_float, ScriptType::kFloat, ScriptType::kFloat, ScriptType::kFloat));
    apVM->BindNativeMethod(NewFunction2("SetINIBool", "Utility", GameScript_st_Utility_SetINIBool, BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_bool, ScriptType::kNone, ScriptType::kString, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewFunction2("SetINIFloat", "Utility", GameScript_st_Utility_SetINIFloat, BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_float, ScriptType::kNone, ScriptType::kString, ScriptType::kFloat));
    apVM->BindNativeMethod(NewFunction2("SetINIInt", "Utility", GameScript_st_Utility_SetINIInt, BSScript_NativeFunction2_vftable_StaticFunctionTag_int, ScriptType::kNone, ScriptType::kString, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction2("SetINIString", "Utility", GameScript_st_Utility_SetINIString, BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString, ScriptType::kNone, ScriptType::kString, ScriptType::kString));
    apVM->BindNativeMethod(NewLatentFunction1("Wait", "Utility", GameScript_latentST_Utility_Wait, BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_vftable, BSScript_NativeLatentFunction1_vftable_StaticFunctionTag, ScriptType::kNone, ScriptType::kFloat));
    apVM->BindNativeMethod(NewLatentFunction1("WaitGameTime", "Utility", GameScript_latentST_Utility_WaitGameTime, BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_vftable, BSScript_NativeLatentFunction1_vftable_StaticFunctionTag, ScriptType::kNone, ScriptType::kFloat));
    apVM->BindNativeMethod(NewLatentFunction1("WaitMenuMode", "Utility", GameScript_latentST_Utility_WaitMenuMode, BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_vftable, BSScript_NativeLatentFunction1_vftable_StaticFunctionTag, ScriptType::kNone, ScriptType::kFloat));
    apVM->BindNativeMethod(NewLatentFunction1("CaptureFrameRate", "Utility", GameScript_latentST_Utility_CaptureFrameRate, BSScript_NativeFunction1_vftable_bool_uint, BSScript_NativeLatentFunction1_vftable_uint, ScriptType::kString, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction0("StartFrameRateCapture", "Utility", GameScript_st_Utility_StartFrameRateCapture, BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewFunction0("EndFrameRateCapture", "Utility", GameScript_st_Utility_EndFrameRateCapture, BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewFunction0("GetAverageFrameRate", "Utility", GameScript_st_Utility_GetAverageFrameRate, BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_vftable, ScriptType::kFloat));
    apVM->BindNativeMethod(NewFunction0("GetMinFrameRate", "Utility", GameScript_st_Utility_GetMinFrameRate, BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_vftable, ScriptType::kFloat));
    apVM->BindNativeMethod(NewFunction0("GetMaxFrameRate", "Utility", GameScript_st_Utility_GetMaxFrameRate, BSScript_NativeFunction0_BSScript_StaticFunctionTag_float_vftable, ScriptType::kFloat));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction5_ctor_StaticFunctionTag_BSFixedString, "EnterTestData", "Utility", GameScript_st_Utility_EnterTestData, apVM));
    apVM->BindNativeMethod(NewFunction0("PostStartUpTimes", "Utility", GameScript_st_Utility_PostStartUpTimes, BSScript_NativeFunction0_BSScript_StaticFunctionTag_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewFunction0("GetCurrentMemory", "Utility", GameScript_st_Utility_GetCurrentMemory, BSScript_NativeFunction0_vftable, ScriptType::kString));
    apVM->BindNativeMethod(NewFunction0("GetBudgetCount", "Utility", GameScript_st_Utility_GetBudgetCount, BSScript_NativeFunction0_BSScript_StaticFunctionTag_unsigned_int_vftable, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction1("GetCurrentBudget", "Utility", GameScript_st_Utility_GetCurrentBudget, BSScript_NativeFunction1_vftable_BSFixedString_uint, ScriptType::kString, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction1("GetBudgetLimit", "Utility", GameScript_st_Utility_GetBudgetLimit, BSScript_NativeFunction1_vftable_BSFixedString_uint, ScriptType::kString, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction1("OverBudget", "Utility", GameScript_st_Utility_OverBudget, BSScript_NativeFunction1_vftable_bool_uint, ScriptType::kBoolean, ScriptType::kInteger));
    apVM->BindNativeMethod(NewFunction1("GetBudgetName", "Utility", GameScript_st_Utility_GetBudgetName, BSScript_NativeFunction1_vftable_BSFixedString_uint, ScriptType::kString, ScriptType::kInteger));
    context.Leave();
}
}   // namespace ns_GameScript_BindUtilityToScript

// @f4 0x1414540d0  game/script/bindings/BGSUtilityBindings.cpp:875
namespace ns_GameScript_BindUtilityToScript_st_Utility_GetCurrentGameTime_Utility_GetCurrentGameTime {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
void Calendar_GetDaysPassedExact(void*);

void GameScript_BindUtilityToScript_st_Utility_GetCurrentGameTime_Utility_GetCurrentGameTime()
{
    Calendar_GetDaysPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar);
}
}   // namespace ns_GameScript_BindUtilityToScript_st_Utility_GetCurrentGameTime_Utility_GetCurrentGameTime

// @f4 0x1414540f0  game/script/bindings/BGSUtilityBindings.cpp:878
namespace ns_GameScript_BindUtilityToScript_st_Utility_IsInMenuMode_Utility_IsInMenuMode {
namespace BSScript { class IVirtualMachine; }
extern Main* appMain;   // the running game

namespace GameScript {

// src: STRING "IsInMenuMode" (native function of the script class Utility)
bool st_Utility_IsInMenuMode(BSScript::IVirtualMachine*, unsigned int, void*)
{
    return appMain->bInMenuMode;
}

}
}   // namespace ns_GameScript_BindUtilityToScript_st_Utility_IsInMenuMode_Utility_IsInMenuMode

// @f4 0x141454110  game/script/bindings/BGSUtilityBindings.cpp:879
namespace ns_GameScript_BindUtilityToScript_st_Utility_RandomInt_Utility_RandomInt {
namespace BSScript { class IVirtualMachine; }
namespace BSRandom { int Int(int aiMin, int aiMax); }

namespace GameScript {

// src: STRING "RandomInt" (native function of the script class Utility)
int st_Utility_RandomInt(BSScript::IVirtualMachine*, unsigned int, void*, int arg1, int arg2)
{
    int low = arg1;
    int high = arg2;
    if (arg1 > arg2)
    {
        low = arg2;
        high = arg1;
    }
    return BSRandom::Int(low, high + 1);
}

}
}   // namespace ns_GameScript_BindUtilityToScript_st_Utility_RandomInt_Utility_RandomInt

// @f4 0x141454130  game/script/bindings/BGSUtilityBindings.cpp:880
namespace ns_GameScript_BindUtilityToScript_st_Utility_RandomFloat_Utility_RandomFloat {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

void BSRandom_Float(float, float);

void GameScript_BindUtilityToScript_st_Utility_RandomFloat_Utility_RandomFloat(void* apArg1, void* apArg2, void* apArg3, float arg1, float arg2)
{
    float value = arg1;
    float value2 = arg2;
    if (arg1 > arg2)
    {
        value = arg2;
        value2 = arg1;
    }
    BSRandom_Float(value, value2);
}
}   // namespace ns_GameScript_BindUtilityToScript_st_Utility_RandomFloat_Utility_RandomFloat

// @f4 0x141454670  bsscript/BSScriptIVirtualMachine.h:548
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_78 {
// A lazily formatted script error message: the captured text and the cached string.  src: RTTI
struct CachedErrorMessage {
    const void* const* vtable;
    const char* capture;
    void* message;
};

struct ScriptErrorSink;
typedef void (*ReportErrorFn)(ScriptErrorSink* sink, CachedErrorMessage* error,
                                       uint32_t severity, uint32_t stackId);

struct ScriptErrorSink {
    void** vtable;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(void** str);
void BSFixedString_dtor(void** str);

// src: reasoned name (wraps a plain-text message in a cached script error and reports it through virtual slot 60)
void ReportScriptErrorText(ScriptErrorSink* sink, const char* aFunctorOrString, uint32_t aStackID,
                                    uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    error.capture = aFunctorOrString;
    BSFixedString_ctor(&error.message);
    reinterpret_cast<ReportErrorFn>(sink->vtable[60])(sink, &error, aStackID, aSeverity);
    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_78

// @f4 0x141454790  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_322960b9 {
// std_Callable_obj_ApplyX_lambda_322960b9: visitor body. Forwards each visited item to the captured target together with
// the captured context, and keeps visiting.

struct VisitTarget
{
    void BSScript_ArrayWrapper_GetArrayCopy(void* a_item, void* a_context);
};

struct ForwardVisitor
{
    bool std_Callable_obj_ApplyX_lambda_322960b9(void* a_item);

    VisitTarget* target;
    void* context;
};

bool ForwardVisitor::std_Callable_obj_ApplyX_lambda_322960b9(void* _V0)
{
    target->BSScript_ArrayWrapper_GetArrayCopy(_V0, context);
    return true;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_322960b9

// @f4 0x1414547b0  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_ac92e720 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool std_Callable_obj_ApplyX_lambda_ac92e720(Holder* holder, void* _V0)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, _V0, holder->unknown008);
    return true;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_ac92e720

// @f4 0x1414549b0  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_ac92e720 {
// The callable a function wrapper keeps at offset 0x18: a vtable and the
// captured pair copied out of the source callable.
// src: RTTI (the _Func_impl vtable names the lambda type)
struct Captured
{
    void* first;   // 0x00
    void* second;  // 0x08
};

struct Callable
{
    void* vtable;     // 0x00
    Captured value;   // 0x08
    void* pad18;      // 0x18
};

// src: RTTI (std::_Func_class: three-pointer storage, then _Impl at 0x18)
struct Handler
{
    unsigned char space[0x18];
    Callable* callable;   // 0x18
};

class ScrapHeap;

// The engine heap, whose per-thread scrap heap serves these small blocks.
struct MemoryManager
{
    ScrapHeap* GetThreadScrapHeap();
};

// Per-call state word of the thread-scrap allocator.
struct ScrapState
{
    volatile uint32_t state;
    ScrapState() : state(0) {}
};

extern "C" void* std_Func_impl_vftable_lambda_ac92e720[];  // src: RTTI - the callable's vtable
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern "C" void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

// Builds the callable for the wrapper: allocates a block from the thread scrap
// heap and installs the callable's vtable and captured pair.  The wrapper is
// left empty when the block cannot be allocated.
extern "C" void std_Func_class_Reset_alloc_lambda_ac92e720(Handler* self, const Captured* _Val)
{
    ScrapState state;
    void* block = 0;
    Callable* callable = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap* heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    block = ScrapHeap_Allocate(heap, sizeof(Callable), 8);
    callable = (Callable*)block;

    Callable* installed;
    if (callable)
    {
        callable->vtable = std_Func_impl_vftable_lambda_ac92e720;
        callable->value = *_Val;
        installed = callable;
    }
    else
    {
        installed = 0;
    }
    self->callable = installed;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_ac92e720

// @f4 0x141454b30  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_ctor

// @f4 0x141454b70  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_BGSUtilityBindings {
// Thread's memory-context id.
extern __declspec(thread) int etMemContextS;


// A script type id: the raw kind in the low half of a pointer-sized value.
union TypeInfo
{
    TypeInfo(uint32_t typeKind) : raw(0) { kind = typeKind; }

    TypeInfo& operator=(TypeInfo other)
    {
        raw = other.raw;
        return *this;
    }

    uint64_t raw;
    uint32_t kind;
};

// One parameter of a native function: its name and its type.
struct NativeFunctionParam
{
    BSFixedString name;
    TypeInfo type;
};

struct VDescTable
{
    NativeFunctionParam* data;
    uint64_t unk08;
};

typedef BSFixedString (*NativeStringCallback)(void* tag, uint32_t value);

// Sets the thread's memory context for a scope and restores the previous one on exit.
struct MemoryContextScope
{
    MemoryContextScope(int context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    int saved;
};

extern const void* BSScript_NativeFunction1_vftable_BSFixedString_uint[];

// Stands in for BSScript::NativeFunction1<StaticFunctionTag, BSFixedString, unsigned int> (src: RTTI).
struct NativeFunction1StringUInt
{
    const void* const* vtable;
    uint32_t unk08;
    BSFixedString functionName;
    BSFixedString objectName;
    BSFixedString stateName;
    TypeInfo returnType;
    VDescTable params;
    uint8_t isStatic;
    uint8_t unk41;
    uint16_t unk42;
    uint32_t unk44;
    BSFixedString docString;
    NativeStringCallback callback;

    NativeFunction1StringUInt* BSScript_NativeFunction1_ctor_BGSUtilityBindings(const char* name, const char* className, NativeStringCallback function);
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction1StringUInt* function, const char* name, const char* className, bool isStatic,
                   uint32_t paramCount);

// Constructor: a static native function returning a string (type 2) that takes one unsigned int (type 3).
NativeFunction1StringUInt* NativeFunction1StringUInt::BSScript_NativeFunction1_ctor_BGSUtilityBindings(const char* asName, const char* asObjName,
                                                                    NativeStringCallback apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, true, 1);
    callback = apStub;
    vtable = BSScript_NativeFunction1_vftable_BSFixedString_uint;
    MemoryContextScope scope(0x12);
    returnType = TypeInfo(2);
    params.data[0].type = TypeInfo(3);
    return this;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_BGSUtilityBindings

// @f4 0x141454c10  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_BSFixedString_float {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_vftable_BSFixedString_float[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_BSFixedString_float(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_vftable_BSFixedString_float;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(2);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_BSFixedString_float

// @f4 0x141454cb0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_bool {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_vftable_bool_uint[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction1_ctor_StaticFunctionTag_bool(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 1);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction1_vftable_bool_uint;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_ctor_StaticFunctionTag_bool

// @f4 0x141454d50  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_BSScript_StaticFunctionTag_int_int_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_BSScript_StaticFunctionTag_int_int_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_BSScript_StaticFunctionTag_int_int_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_BSScript_StaticFunctionTag_int_int_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_BSScript_StaticFunctionTag_int_int_int_ctor

// @f4 0x141454e10  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_BGSUtilityBindings {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_BGSUtilityBindings(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_BGSUtilityBindings

// @f4 0x141454ec0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_ctor_StaticFunctionTag_BSFixedString_bool {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_bool[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction2_ctor_StaticFunctionTag_BSFixedString_bool(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 2);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction2_vftable_StaticFunctionTag_BSFixedString_bool;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_StaticFunctionTag_BSFixedString_bool

// @f4 0x141454f70  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_BSFixedString_ArrayWrapper {
// The engine's thread-local guard word used while script values are built.
extern "C" __declspec(thread) uint32_t etMemContextS;

// An eight-byte Papyrus value; the low word carries the type tag.  src: reasoned name
union TypeInfo {
    uint64_t uData;    // +0x00
    uint32_t type;   // +0x00
};

// Storage block behind a parameter list: a count followed by 16-byte entries
// whose first eight bytes are the type tag.  src: reasoned name
struct TypeEntry {
    TypeInfo type;     // +0x00
    uint64_t value;     // +0x08
};

struct TypeBlock {
    uint32_t  count;      // +0x00
    uint32_t  pad;        // +0x04
    TypeEntry entries[1]; // +0x08
};

// Inline array of parameter type entries.  src: reasoned name
struct VDescTable {
    TypeBlock* pEntries;      // +0x00
    uint16_t   usParamCount;      // +0x08
    uint16_t   usTotalEntries;   // +0x0a
};

// A native script function object with three parameters.
// src: reasoned name (BSScript::NativeFunction3)
struct NativeFunction {
    void*     vtbl;        // +0x00
    char      pad08[0x20];
    TypeInfo returnType;  // +0x28
    VDescTable params;      // +0x30
    char      pad40[0x10];
    void*     fn;          // +0x50
};

// Saves the thread-local word and restores it when it goes out of scope.
// src: reasoned name
struct TlsGuard {
    uint32_t saved;

    explicit TlsGuard(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~TlsGuard() { etMemContextS = saved; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, uint32_t);

// The vtable of
// BSScript::NativeFunction3<StaticFunctionTag, void, const BSFixedString&,
//                           const BSFixedString&, ArrayWrapper<Variable>>.
// src: RTTI
extern "C" char BSScript_NativeFunction3_vftable_ArrayWrapper[];

// Builds a native script function taking two strings and an array.
// src: reasoned name
NativeFunction* BSScript_NativeFunction3_ctor_StaticFunctionTag_BSFixedString_ArrayWrapper(NativeFunction* self, const char* asName, const char* asObjName,
                              void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(self, asName, asObjName, true, 3);
    self->fn = apStub;
    self->vtbl = BSScript_NativeFunction3_vftable_ArrayWrapper;

    TlsGuard guard(0x12);

    // The function returns nothing.
    TypeInfo ret;
    ret.uData = 0;
    ret.type = 0;
    TypeInfo& retType = self->returnType;
    retType = ret;

    // First parameter: a string.
    TypeInfo first;
    first.uData = 0;
    first.type = 2;
    self->params.pEntries->entries[0].type = first;

    // Second parameter: a string.
    TypeInfo second;
    second.uData = 0;
    second.type = 2;
    self->params.pEntries->entries[1].type = second;

    // Third parameter: an array of variables.
    TypeInfo third;
    third.uData = 0;
    third.type = 6;
    TypeInfo thirdType = third;
    thirdType.type = 0x10;
    self->params.pEntries->entries[2].type = thirdType;

    return self;
}
}   // namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_BSFixedString_ArrayWrapper

// @f4 0x141455050  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_bool_BSFixedString {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

struct BSTSmartPointerIntrusiveRefCount;

// Holds a counted reference to an intrusively reference-counted object.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    T* ptr;
};

namespace BSScript
{
    class Variable;
    struct StackFrame;
    struct StaticFunctionTag;

    // A script array argument or result holding elements of the given type.
    template <class T>
    class ArrayWrapper
    {
    public:
        void* array;
    };

    // Switches the thread's memory context for the lifetime of the scope.
    struct MemoryContextScope
    {
        uint32_t previous;
        explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
        ~MemoryContextScope() { etMemContextS = previous; }
    };

    // src: RTTI (ObjectTypeInfo), reference counted
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    // A Papyrus type id; the low word holds the raw type.
    class TypeInfo
    {
    public:
        TypeInfo() {}
        // src: PC_PDB_2019 0x1426fcb40
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray);

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    inline TypeInfo MakeType(uint32_t type)
    {
        TypeInfo info;
        info.raw = 0;
        info.type = type;
        return info;
    }

    // The array type whose elements have the given raw type.
    inline TypeInfo MakeArrayType(TypeInfo element)
    {
        TypeInfo info;
        info.raw = element.raw;
        info.type = element.type + 10;
        return info;
    }

    struct ParameterInfo
    {
        const char* name;
        TypeInfo type;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& objectType);

        long refCount;
    };

    // Papyrus type of a parameter holding a form of the given form type.
    inline TypeInfo FormParameterType(IVirtualMachine* vm, uint32_t formType)
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        return vm->GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : MakeType(1);
    }

    namespace NF_util
    {
        // src: RTTI (??_7NativeFunctionBase@NF_util@BSScript@@6B@)
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t numParams);

        public:
            uint32_t unk08;
            const char* name;
            const char* objectName;
            const char* stateName;
            TypeInfo returnType;
            ParameterInfo* params;
            uint16_t numParams;
            uint16_t unk3A;
            uint32_t unk3C;
            bool isStatic;
            bool unk41;
            bool unk42;
            uint32_t unk44;
            const char* docString;
        };
    }

    template <class Base, class Result, class Arg1, class Arg2, class Arg3>
    class NativeFunction3 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2, Arg3);

        NativeFunction3(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x141455050
    template <>
    NativeFunction3<StaticFunctionTag, bool, const BSFixedString&, const BSFixedString&, ArrayWrapper<Variable>>::NativeFunction3(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, true, 3)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(5);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(2);
        paramType = &params[1].type;
        *paramType = MakeType(2);
        paramType = &params[2].type;
        *paramType = MakeArrayType(MakeType(6));
    }
}
}   // namespace ns_BSScript_NativeFunction3_ctor_StaticFunctionTag_bool_BSFixedString

// @f4 0x141455130  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction5_ctor_StaticFunctionTag_BSFixedString {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction5_vftable_StaticFunctionTag_BSFixedString[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction5_ctor_StaticFunctionTag_BSFixedString(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, true, 5);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction5_vftable_StaticFunctionTag_BSFixedString;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		VDescTable& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(2);
		kArray[2].kType = TypeInfo(2);
		kArray[3].kType = TypeInfo(2);
		kArray[4].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction5_ctor_StaticFunctionTag_BSFixedString

// @f4 0x141455230  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction1_ctor_StaticFunctionTag_BSFixedString {
class BSFixedString;

namespace BSScript
{
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct StaticFunctionTag;

    // Stand-in for the latent-function base class; its constructor is BSScript_NativeFunction1_ctor_StaticFunctionTag_bool.
    class NativeLatentFunctionBase_BSScript_NativeFunction1_ctor_StaticFunctionTag_bool
    {
    public:
        NativeLatentFunctionBase_BSScript_NativeFunction1_ctor_StaticFunctionTag_bool(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunctionBase_BSScript_NativeFunction1_ctor_StaticFunctionTag_bool();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        char pad30[0x10];
        bool flag;                   // 0x40
        char pad41;
        bool latent;                 // 0x42
    };

    // src: RTTI (vtable ??_7?$NativeLatentFunction1@UStaticFunctionTag@BSScript@@AEBVBSFixedString@@I@BSScript@@6B@)
    template <class Base, class R, class A1>
    class NativeLatentFunction1 : public NativeLatentFunctionBase_BSScript_NativeFunction1_ctor_StaticFunctionTag_bool
    {
    public:
        NativeLatentFunction1(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra);
        virtual ~NativeLatentFunction1();
    };
}

template <>
BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag, const BSFixedString&, uint32_t>::NativeLatentFunction1(const char* name, const char* className, uint32_t parameterCount, TypeInfo extra)
    : NativeLatentFunctionBase_BSScript_NativeFunction1_ctor_StaticFunctionTag_bool(name, className, parameterCount, extra)
{
    extra = TypeInfo(2);
    returnType = extra;
    bool* l = &latent;
    *l = true;
}
}   // namespace ns_BSScript_NativeLatentFunction1_ctor_StaticFunctionTag_BSFixedString

// @f4 0x141455280  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction1_ctor_StaticFunctionTag {
extern const unsigned char BSScript_NativeLatentFunction1_vftable_StaticFunctionTag[];

// src: PDB 1.10.155
struct TypeInfo {
    union {
        int rawType;
        void* complexTypeInfo;
    } data;
};

// src: PDB 1.10.155
struct NativeLatentFunction {
    void* vftable;
    unsigned int refCount;
    unsigned int reserved;
    const char* name;
    const char* objName;
    const char* stateName;
    TypeInfo retType;
    unsigned char descTable[0x10];
    bool isStatic;
    bool callableFromTasklet;
    bool latent;

    // BSScript::NativeLatentFunction1<BSScript::StaticFunctionTag,void,float>::NativeLatentFunction1 // src: PDB 1.10.155
    NativeLatentFunction* BSScript_NativeLatentFunction1_ctor(const char* name, const char* objName, void* stub, TypeInfo retType);
};

extern "C" void BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_ctor(NativeLatentFunction* self, const char* name, const char* objName, void* stub, TypeInfo retType);

NativeLatentFunction* NativeLatentFunction::BSScript_NativeLatentFunction1_ctor(const char* asName, const char* asObjName, void* apStub, TypeInfo apVM)
{
    BSScript_NativeFunction1_BSScript_StaticFunctionTag_bool_float_ctor(this, asName, asObjName, apStub, apVM);
    this->vftable = (void*)BSScript_NativeLatentFunction1_vftable_StaticFunctionTag;
    apVM.data.complexTypeInfo = nullptr;
    apVM.data.rawType = 0;
    this->retType = apVM;
    bool* latent = &this->latent;
    *latent = true;
    return this;
}
}   // namespace ns_BSScript_NativeLatentFunction1_ctor_StaticFunctionTag

// @f4 0x1414552d0  bsscript/bsscriptnativelatentfunctionimpl.inl:59
namespace ns_BSScript_NativeLatentFunction3_ctor_StaticFunctionTag {
extern const void* const BSScript_NativeLatentFunction3_vftable_StaticFunctionTag; // ??_7?$NativeLatentFunction3@UStaticFunctionTag@BSScript@@VVariable@2@AEBVBSFixedString@@AEBV4@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction3<BSScript::StaticFunctionTag, Variable, ...> (vtable ??_7?$NativeLatentFunction3@UStaticFunctionTag@BSScript@@VVariable@2@AEBVBSFixedString@@AEBV4@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@): a latent native member function of BSScript::StaticFunctionTag.
class StaticFunctionTagLatentNativeFunction3
{
public:
    typedef void* Callback;

    StaticFunctionTagLatentNativeFunction3(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction3_ctor_StaticFunctionTag_bool_BSFixedString(BSScript::StaticFunctionTagLatentNativeFunction3* function, const char* name, const char* className,
                   BSScript::StaticFunctionTagLatentNativeFunction3::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction3<BSScript::StaticFunctionTag, Variable, ...> vtable); Variable is script type 6
StaticFunctionTagLatentNativeFunction3::StaticFunctionTagLatentNativeFunction3(const char* asName, const char* asObjName, Callback apStub, TypeInfo apVM)
{
    BSScript_NativeFunction3_ctor_StaticFunctionTag_bool_BSFixedString(this, asName, asObjName, apStub, apVM);
    vtable = &BSScript_NativeLatentFunction3_vftable_StaticFunctionTag;
    apVM = TypeInfo(6); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = apVM;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction3_ctor_StaticFunctionTag

// @f4 0x1414553c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_dtor {

struct Holder {
    char unknown000[0x10];
    BSFixedString member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_dtor();
};

void BSFixedString_dtor(BSFixedString* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_dtor

// @f4 0x1414554c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2c634954 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2c634954 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2c634954* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2c634954* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2c634954* CachedErrorMessageImpl_2c634954::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_2c634954

// @f4 0x141455530
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_BGSUtilityBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_BGSUtilityBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_BGSUtilityBindings

// @f4 0x141455590
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BSFixedString_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BSFixedString_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BSFixedString_float

// @f4 0x1414555f0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_bool_BGSUtilityBindings {
struct MemoryManager;
struct StaticNativeFunction;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(StaticNativeFunction* function);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct StaticNativeFunction
{
    StaticNativeFunction* BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_bool_BGSUtilityBindings(uint32_t deleteFlags);
};

StaticNativeFunction* StaticNativeFunction::BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_bool_BGSUtilityBindings(uint32_t deleteFlags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_StaticFunctionTag_bool_BGSUtilityBindings

// @f4 0x141455650
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_int {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_int(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_int

// @f4 0x1414556b0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSUtilityBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSUtilityBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSUtilityBindings

// @f4 0x141455710
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_bool

// @f4 0x141455770
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_ArrayWrapper {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_ArrayWrapper(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_BSFixedString_ArrayWrapper

// @f4 0x1414557d0
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_bool_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_bool_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_StaticFunctionTag_bool_BSFixedString

// @f4 0x141455830
namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction5_scalar_deleting_dtor_StaticFunctionTag_BSFixedString

// @f4 0x141455890
namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_StaticFunctionTag_BSFixedString {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeLatentFunction1_scalar_deleting_dtor_StaticFunctionTag_BSFixedString(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_StaticFunctionTag_BSFixedString

// @f4 0x1414558f0
struct ManagedObject;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_NF_util_NativeFunctionBase_dtor(ManagedObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ManagedObject* BSScript_NativeLatentFunction1_scalar_deleting_dtor_StaticFunctionTag(ManagedObject* object, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x141455950
namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_StaticFunctionTag {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction3_scalar_deleting_dtor_StaticFunctionTag(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction3_scalar_deleting_dtor_StaticFunctionTag

// @f4 0x1414559b0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_322960b9 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSScrapArray[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_322960b9(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_322960b9(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSScrapArray;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_322960b9

// @f4 0x141455a00
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ac92e720 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_ac92e720(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ac92e720

// @f4 0x141455a50  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_int {
extern "C" {
    uint32_t BSScript_TypeInfo_GetRawType(const void* var);
    void BSScript_Variable_Cleanup(void* var);
}

struct TypeInfo {
    uint64_t raw;
    TypeInfo(uint32_t t = 0) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = t; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;

    Variable(TypeInfo t) : type(t), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other) {
        TypeInfo t = type;
        uint64_t v = value;
        type = other.type;
        other.type = t;
        value = other.value;
        other.value = v;
    }
};

// Invokes a native static script function and packs its return value into outResult.
// src: PC_PDB_2019 0x141455a50
bool CallStub(
    Variable& self,
    int32_t (*apStub)(void*, uint32_t, void*, int32_t, int32_t),
    int32_t p1,
    int32_t p2,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    (void)self;
    int32_t ret = apStub(apVM, auiStackID, nullptr, p1, p2);
    Variable temp(TypeInfo(3));
    if (BSScript_TypeInfo_GetRawType(&temp) == 3) {
        temp.value = static_cast<uint32_t>(ret);
    }
    temp.Swap(arRetValue);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_int

// @f4 0x141455ae0  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_BSFixedString_BGSUtilityBindings {
void BSFixedString_dtor(BSFixedString* s) throw();

struct TypeInfo
{
    explicit TypeInfo(uint32_t t) throw() : raw(0) { type = t; }
    TypeInfo(const TypeInfo& o) throw() : raw(o.raw) {}
    union { uint64_t raw; uint32_t type; };
};

struct Variant
{
    Variant(TypeInfo t) throw() : info(t), value(0) {}
    TypeInfo info;
    union { int64_t value; int32_t i; };
};

void BSScript_Variable_FromString(Variant* v, BSFixedString* s) throw();
void BSScript_Variable_Cleanup(Variant* v) throw();

typedef BSFixedString* (*Callback)(BSFixedString* result, void* b, uint32_t c, uint32_t zero, uint32_t a);

struct Variable { uint64_t type; int64_t value; };

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_BSFixedString_BGSUtilityBindings(void* unused, Callback apStub, uint32_t p1, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    BSFixedString s;
    BSFixedString* r = apStub(&s, apVM, auiStackID, 0, p1);
    Variant v(TypeInfo(2));
    BSScript_Variable_FromString(&v, r);
    Variable* o = arRetValue;
    uint64_t t = o->type;
    o->type = v.info.raw;
    int64_t ov = o->value;
    v.info.raw = t;
    int64_t nv = v.value;
    v.value = ov;
    o->value = nv;
    BSScript_Variable_Cleanup(&v);
    BSFixedString_dtor(&s);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_BSFixedString_BGSUtilityBindings

// @f4 0x141455b80  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BSFixedString_float {
void BSFixedString_dtor(BSFixedString* s) throw();

struct TypeInfo
{
    explicit TypeInfo(uint32_t t) throw() : raw(0) { type = t; }
    TypeInfo(const TypeInfo& o) throw() : raw(o.raw) {}
    union { uint64_t raw; uint32_t type; };
};

struct Variant
{
    Variant(TypeInfo t) throw() : info(t), value(0) {}
    TypeInfo info;
    union { int64_t value; int32_t i; };
};

void BSScript_Variable_FromString(Variant* v, BSFixedString* s) throw();
void BSScript_Variable_Cleanup(Variant* v) throw();

typedef BSFixedString* (*Callback)(BSFixedString* result, void* b, uint32_t c, uint32_t zero, float a);

struct Variable { uint64_t type; int64_t value; };

bool BSScript_NativeFunction1_StubHandler_CallStub_BSFixedString_float(void* unused, Callback apStub, float p1, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    BSFixedString s;
    BSFixedString* r = apStub(&s, apVM, auiStackID, 0, p1);
    Variant v(TypeInfo(2));
    BSScript_Variable_FromString(&v, r);
    Variable* o = arRetValue;
    uint64_t t = o->type;
    o->type = v.info.raw;
    int64_t ov = o->value;
    v.info.raw = t;
    int64_t nv = v.value;
    v.value = ov;
    o->value = nv;
    BSScript_Variable_Cleanup(&v);
    BSFixedString_dtor(&s);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BSFixedString_float

// @f4 0x141455c20  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSUtilityBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_BGSUtilityBindings: calls a callback that takes no item, with two extra values; then the script result is reset to a copy
// of the empty value (a static built on first use). Always returns true.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

bool BSScript_NativeFunction2_StubHandler_CallStub_BGSUtilityBindings(ItemSource*, ItemCallback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2);
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSUtilityBindings

// @f4 0x141455cd0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_BSFixedString {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, void* first, void* second, void* third, void* fourth, void* fifth);

// src: reasoned name (calls the static native function pointer with no base object and 5 arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, void* p1, void* p2, void* p3, void* p4, void* p5, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2, p3, p4, p5);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_BSFixedString

// @f4 0x141455db0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString {
struct PapyrusVariable;
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
    PapyrusVariable(const PapyrusVariable& other)
    {
        rawType = 0;
        type = 0;
        value = 0;
        BSScript_Variable_Assign(this, &other);
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, void* first, void* second, PapyrusVariable third);

// src: reasoned name (calls the static native function pointer with no base object and three arguments, the last a variable, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, void* p1, void* p2, PapyrusVariable p3, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2, p3);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    {
        PapyrusVariable none;
        BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
        uint64_t swapped = arRetValue->rawType;
        arRetValue->rawType = none.rawType;
        none.rawType = swapped;
        swapped = none.value;
        none.value = arRetValue->value;
        arRetValue->value = swapped;
        BSScript_Variable_Cleanup(&none);
    }
    BSScript_Variable_Cleanup(&p3);
    return true;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString

// @f4 0x141455ec0  bsscript/bsscriptnativefunctionimpl.inl:130
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_BSFixedString_bool_1 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* base, void* first, bool second);

// src: reasoned name (calls the static native function pointer with no base object and 2 arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction apStub, void* p1, bool p2, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    apStub(apVM, auiStackID, 0, p1, p2);
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return true;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_BSFixedString_bool_1

// @f4 0x141455f70  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_bool {
namespace BSScript {

union TypeInfo {
public:
    enum RawType : unsigned int { RawType_None = 0, RawType_Bool = 5 };
    uint64_t value;
    struct {
        RawType rawType;
        unsigned int unused;
    } fields;
    RawType GetRawType() const;
};

class IVirtualMachine {};

class Variable {
    void Assign(const Variable& other);
    void Cleanup();
public:
    TypeInfo VarType;
    uint64_t uiValue;
    void CopyFrom(const Variable& other) { Assign(other); }
    void Dispose() { Cleanup(); }
};

} // namespace BSScript

typedef bool (*StubFn)(BSScript::IVirtualMachine*, unsigned int, void*,
                       const BSFixedString&, const BSFixedString&,
                       BSScript::Variable*);

bool BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_bool(BSScript::Variable& arSelf, StubFn apStub,
                   const BSFixedString& p1, const BSFixedString& p2,
                   BSScript::Variable* p3, BSScript::IVirtualMachine* apVM,
                   unsigned int auiStackID, BSScript::Variable& arRetValue)
{
    BSScript::Variable temp;
    temp.VarType.value = 0;
    temp.VarType.fields.rawType = BSScript::TypeInfo::RawType_None;
    temp.uiValue = 0;
    temp.CopyFrom(*p3);

    bool result = apStub(apVM, auiStackID, 0, p1, p2, &temp);

    union TypeBits {
        uint64_t bits;
        BSScript::TypeInfo type;
    };
    TypeBits t;
    t.bits = 0;
    t.type.fields.rawType = BSScript::TypeInfo::RawType_Bool;
    BSScript::Variable out;
    out.VarType = t.type;
    out.uiValue = 0;

    uint64_t newValue;
    if (out.VarType.GetRawType() == BSScript::TypeInfo::RawType_Bool)
        newValue = result ? 1 : 0;
    else
        newValue = out.uiValue;

    uint64_t newType = out.VarType.value;
    uint64_t oldType = arRetValue.VarType.value;
    arRetValue.VarType.value = newType;
    out.uiValue = arRetValue.uiValue;
    out.VarType.value = oldType;
    arRetValue.uiValue = newValue;
    out.Dispose();
    p3->Dispose();
    return true;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_bool

// @f4 0x141456060  bsscript/bsscriptnativefunctionimpl.inl:100
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BGSUtilityBindings {
// src: reasoned name unknown; kept as the placeholder.

struct TypeInfo
{
    uint64_t raw;
    TypeInfo(uint32_t t) : raw(0) { *(uint32_t*)&raw = t; }
};

struct Variable
{
    TypeInfo type;
    uint64_t value;
    Variable(TypeInfo t) : type(t), value(0) {}
};

int BSScript_TypeInfo_GetRawType(Variable* var);
void BSScript_Variable_Cleanup(Variable* var);

typedef bool (*LocalFn)(void* obj, uint32_t a, uint32_t b, uint32_t c);

bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BGSUtilityBindings(void* unused, LocalFn apStub, uint32_t p1, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool r = apStub(apVM, auiStackID, 0, p1);
    Variable tmp(TypeInfo(5));
    if (BSScript_TypeInfo_GetRawType(&tmp) == 5)
        tmp.value = r != 0;
    uint64_t a = arRetValue->type.raw;
    arRetValue->type.raw = tmp.type.raw;
    uint64_t b = arRetValue->value;
    tmp.type.raw = a;
    uint64_t v = tmp.value;
    tmp.value = b;
    arRetValue->value = v;
    BSScript_Variable_Cleanup(&tmp);
    return true;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BGSUtilityBindings

// @f4 0x141456100  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSUtilityBindings_lambda_2c634954_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSUtilityBindings_lambda_2c634954_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_GetErrorMsg

// @f4 0x141456180  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BSFixedString_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BSFixedString_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BSFixedString_uint

// @f4 0x141456190  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BSFixedString_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BSFixedString_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BSFixedString_float

// @f4 0x1414561a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_bool_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_bool_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_bool_uint

// @f4 0x1414561b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_BSScript_StaticFunctionTag_int_int_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_BSScript_StaticFunctionTag_int_int_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_BSScript_StaticFunctionTag_int_int_int_HasStub

// @f4 0x1414561c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString

// @f4 0x1414561d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_bool {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_bool(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_StaticFunctionTag_BSFixedString_bool

// @f4 0x1414561e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_StaticFunctionTag_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_BSFixedString

// @f4 0x1414561f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_bool_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_StaticFunctionTag_bool_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_StaticFunctionTag_bool_BSFixedString

// @f4 0x141456200  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction5_HasStub_StaticFunctionTag_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_StaticFunctionTag_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction5_HasStub_StaticFunctionTag_BSFixedString

// @f4 0x141456210  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BSFixedString_BGSUtilityBindings {
class BSFixedString;

namespace BSScript {

struct StaticFunctionTag;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_BSFixedString_BGSUtilityBindings(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    uint32_t arg1 = 0 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_BSFixedString_BGSUtilityBindings(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_BSFixedString_BGSUtilityBindings

// @f4 0x1414562c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BSFixedString_float {
class BSFixedString;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_BSFixedString_float(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BSFixedString_float(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BSFixedString_float

// @f4 0x141456360  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_bool_BGSUtilityBindings {
namespace BSScript {

struct StaticFunctionTag;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BGSUtilityBindings(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    uint32_t arg1 = 0 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_StaticFunctionTag_bool_BGSUtilityBindings(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_StaticFunctionTag_bool_BGSUtilityBindings

// @f4 0x141456410  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_int {
namespace BSScript
{
class IVirtualMachine;
class StackFrame;

class Variable;

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};

} // namespace Internal

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    void Swap(Variable& arOther)
    {
        TypeInfo kType = varType;
        varType = arOther.varType;
        arOther.varType = kType;
        unsigned __int64 uiValue = value.u;
        value.u = arOther.value.u;
        arOther.value.u = uiValue;
    }

    TypeInfo varType;
    union
    {
        int i;
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<int>
{
    static int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
            return arVar.value.i;
        return 0;
    }
    static int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction2)
template <class Self, class R, class A1, class A2> class NativeFunction2
{
public:
    struct DummyStruct
    {
    };

    template <class SR, class SA1, class SA2, int N, class D> class StubHandler
    {
    public:
        static bool CallStub(Variable& arSelf, SR (*apStub)(IVirtualMachine*, unsigned int, void*, SA1, SA2), SA1 aArg1, SA2 aArg2, Internal::VirtualMachine* apVM, unsigned int auiStackID,
                             Variable& arRetVal);
    };

    typedef StubHandler<R, A1, A2, 1, DummyStruct> Handler;

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, void*, A1, A2);
};

// src: PC_PDB_2019 0x141456410
template <>
bool NativeFunction2<StaticFunctionTag, int, int, int>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.pParent->GetPageForFrame(&arStackFrame);
    int p1 = TypeTraits<int>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    int p2 = TypeTraits<int>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    return Handler::CallStub(arSelf, pStub, p1, p2, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_int

// @f4 0x141456500  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSUtilityBindings {
// A script function written against the native-function template: it is handed the caller's
// argument block, reads the two interned names the script passed, and invokes the function it
// wraps with them.  A name the caller left out reads as the shared empty name, not as null.
class StringTable;    // the caller's interned-string table; only passed to the accessors
class ScriptValue;    // one argument slot; this function only ever moves the pointer around

struct StackFrame
{
    StringTable* rkParent;         // 0x00
    char pad0008[0x30];           // 0x08
    unsigned int uiSize;   // 0x38
};

// What this handler wraps.  Only the function pointer is read here.
struct NativeFunctionHandler
{
    char pad0000[0x50];           // 0x00
    void* function;               // 0x50
};

extern "C" {

// The empty name, interned once for the process; the flag is set before it is built, and the
// build is registered to be undone on the way out.
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* text);   // intern a name
void atexit_BSFixedString_QEmptyString_empty();                                                 // lets go of that name
void atexit_atonexit(void (*cleanup)());                                // run cleanup at exit

unsigned int BSScript_Stack_GetPageForFrame(StringTable* strings, const void* text);
ScriptValue* BSScript_Stack_GetStackFrameVariable(StringTable* strings, const void* text, unsigned int argument,
                           unsigned int pool);
const BSFixedString* BSScript_Variable_AsStringReference(ScriptValue* value);

void BSScript_NativeFunction2_StubHandler_CallStub_BGSUtilityBindings(void* caller, void* function, const BSFixedString* firstName,
                   const BSFixedString* secondName, void* argumentBlock,
                   unsigned int argumentCount, void* result);
}

void BSScript_NativeFunction2_MarshallAndDispatch_BGSUtilityBindings(NativeFunctionHandler* self, void* arSelf, void* arVM,
                   unsigned int auiStackID, void* arRetVal, const StackFrame* arStackFrame)
{
    const BSFixedString* firstName;
    const BSFixedString* secondName;
    unsigned int pool = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);

    if (arStackFrame->uiSize > 0)
    {
        firstName = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, pool));
    }
    else
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        firstName = &BSFixedString_QEmptyString_empty;
    }

    if (arStackFrame->uiSize > 1)
    {
        secondName = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 1, pool));
    }
    else
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        secondName = &BSFixedString_QEmptyString_empty;
    }

    BSScript_NativeFunction2_StubHandler_CallStub_BGSUtilityBindings(arSelf, self->function, firstName, secondName, arVM, auiStackID,
                  arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSUtilityBindings

// @f4 0x141456640  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_BSFixedString_bool {

struct Item {
    void* unk00;
    void* unk08;
};

struct StackFrame {
    void* rkParent;
    uint8_t unk08[0x30];
    uint32_t uiSize;
};

struct Source {
    uint8_t unk00[0x50];
    void* unk50;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern char atexit_BSFixedString_QEmptyString_empty_address;

void BSFixedString_ctor_char(BSFixedString* self, const char* text);
uint32_t BSScript_Stack_GetPageForFrame(void* obj, StackFrame* container);
Item* BSScript_Stack_GetStackFrameVariable(void* obj, StackFrame* container, uint32_t which, uint32_t index);
BSFixedString* BSScript_Variable_AsStringReference(Item* item);
void atexit_atonexit(void* obj);
uint32_t BSScript_TypeInfo_GetRawType(Item* item);
void BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_BSFixedString_bool_1(void* a, void* b, BSFixedString* name, bool flag, void* c, uint32_t d, void* e);

void BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_BSFixedString_bool(Source* source, void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);

    BSFixedString* name;
    if (arStackFrame->uiSize > 0)
    {
        name = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, index));
    }
    else
    {
        name = &BSFixedString_QEmptyString_empty;
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
        }
    }

    bool flag;
    if (arStackFrame->uiSize > 1)
    {
        Item* item = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 1, index);
        if (BSScript_TypeInfo_GetRawType(item) == 5)
            flag = item->unk08 != 0;
        else
            flag = false;
    }
    else
        flag = false;

    BSScript_NativeFunction2_StubHandler_CallStub_StaticFunctionTag_BSFixedString_bool_1(arSelf, source->unk50, name, flag, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_StaticFunctionTag_BSFixedString_bool

// @f4 0x141456760  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_BSFixedString_ArrayWrapper {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty_address)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
void BSScript_TypeTraits_GetFromStackFrame(Variable* out, const StackFrame* frame, uint32_t idx, uint32_t baseIdx, void* vm);
void BSScript_Variable_Assign(Variable* dst, const Variable* src);
void BSScript_Variable_Cleanup(Variable* var);
bool BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString(Variable* self, void* callback, const BSFixedString* a0, const BSFixedString* a1, Variable* a2, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty_address));
    }
    return &BSFixedString_QEmptyString_empty;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141456760
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    const BSFixedString* a0 = UnpackString(arStackFrame, 0, baseIdx);
    const BSFixedString* a1 = UnpackString(arStackFrame, 1, baseIdx);
    Variable p3;
    BSScript_TypeTraits_GetFromStackFrame(&p3, &arStackFrame, 2, baseIdx, arVM);
    Variable copyArr2;
    copyArr2.type = 0;
    copyArr2.raw = 0;
    *reinterpret_cast<uint32_t*>(&copyArr2.type) = 0;
    BSScript_Variable_Assign(&copyArr2, &p3);
    bool ok = BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_BSFixedString(&arSelf, this->callback, a0, a1, &copyArr2, arVM, auiStackID, &arRetVal);
    BSScript_Variable_Cleanup(&p3);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_BSFixedString_ArrayWrapper

// @f4 0x141456900  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_bool_BSFixedString_ArrayWrapper {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty_address)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
void BSScript_TypeTraits_GetFromStackFrame(Variable* out, const StackFrame* frame, uint32_t idx, uint32_t baseIdx, void* vm);
void BSScript_Variable_Assign(Variable* dst, const Variable* src);
void BSScript_Variable_Cleanup(Variable* var);
bool BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_bool(Variable* self, void* callback, const BSFixedString* a0, const BSFixedString* a1, Variable* a2, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty_address));
    }
    return &BSFixedString_QEmptyString_empty;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141456900
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    const BSFixedString* a0 = UnpackString(arStackFrame, 0, baseIdx);
    const BSFixedString* a1 = UnpackString(arStackFrame, 1, baseIdx);
    Variable p3;
    BSScript_TypeTraits_GetFromStackFrame(&p3, &arStackFrame, 2, baseIdx, arVM);
    Variable copyArr2;
    copyArr2.type = 0;
    copyArr2.raw = 0;
    *reinterpret_cast<uint32_t*>(&copyArr2.type) = 0;
    BSScript_Variable_Assign(&copyArr2, &p3);
    bool ok = BSScript_NativeFunction3_StubHandler_CallStub_StaticFunctionTag_bool(&arSelf, this->callback, a0, a1, &copyArr2, arVM, auiStackID, &arRetVal);
    BSScript_Variable_Cleanup(&p3);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_StaticFunctionTag_bool_BSFixedString_ArrayWrapper

// @f4 0x141456aa0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_StaticFunctionTag_BSFixedString {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty_address)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
bool BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_BSFixedString(Variable* self, void* callback, const BSFixedString* a0, const BSFixedString* a1, const BSFixedString* a2, const BSFixedString* a3, const BSFixedString* a4, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty_address));
    }
    return &BSFixedString_QEmptyString_empty;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141456aa0
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    const BSFixedString* a0 = UnpackString(arStackFrame, 0, baseIdx);
    const BSFixedString* a1 = UnpackString(arStackFrame, 1, baseIdx);
    const BSFixedString* a2 = UnpackString(arStackFrame, 2, baseIdx);
    const BSFixedString* a3 = UnpackString(arStackFrame, 3, baseIdx);
    const BSFixedString* a4 = UnpackString(arStackFrame, 4, baseIdx);
    return BSScript_NativeFunction5_StubHandler_CallStub_StaticFunctionTag_BSFixedString(&arSelf, this->callback, a0, a1, a2, a3, a4, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_StaticFunctionTag_BSFixedString

// @f4 0x141456d20  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_322960b9 {
// A single word of lock-free state in the thread scrap allocator; the qualifier
// reflects that the word is shared with other threads.
typedef volatile int ScrapStateWord;

extern "C" {
extern int MemoryManager_Instance_uiinitFence;        // scrap-heap state flag
extern char MemoryManager_Instance_cbuffer;       // thread scrap allocator anchor
extern char std_Func_impl_vftable_lambda_322960b9;       // vtable of the impl class
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, unsigned int, unsigned int);
}

struct CallableImpl {
    void* vtable;
    void* first;
    void* second;
};

// std_Func_impl_Copy_lambda_322960b9: clone the callable into fresh (or caller-provided) storage.  src: RTTI.
CallableImpl* std_Func_impl_Copy_lambda_322960b9(CallableImpl* self, void* storage)
{
    ScrapStateWord state = 0;
    if (!storage) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* allocator = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        storage = ScrapHeap_Allocate(allocator, 0x20, 8);
    }
    if (storage) {
        *(void**)storage = &std_Func_impl_vftable_lambda_322960b9;
        CallableImpl* copy = (CallableImpl*)storage;
        copy->first = self->first;
        copy->second = self->second;
    }
    return (CallableImpl*)storage;
}
}   // namespace ns_std_Func_impl_Copy_lambda_322960b9

// @f4 0x141456da0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ac92e720 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ac92e720;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ac92e720bdcfda16adb3c5b4c31a2c2a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ac92e720_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ac92e720;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ac92e720

// @f4 0x141456e20  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_322960b9 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_322960b9...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda322960b9FuncImpl
{
    virtual Lambda322960b9FuncImpl* _Copy(void* where) = 0;
    virtual Lambda322960b9FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda322960b9FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda322960b9FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_322960b9

// @f4 0x141456e80  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ac92e720 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ac92e720...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaac92e720FuncImpl
{
    virtual Lambdaac92e720FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaac92e720FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaac92e720FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaac92e720FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ac92e720

// @f4 0x141456ee0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_322960b9 {
// src: RTTI (std::_Func_impl of a lambda returning bool and taking BSScrapArray<BSScript::Variable>&); the captures
struct LambdaImpl {
    void* vtable;     // 00
    void* capture0;   // 08
    void* capture1;   // 10
};

void BSScript_ArrayWrapper_GetArrayCopy(void* a, void* arguments, void* b);

// src: RTTI (slot 2, _Do_call, of std::_Func_impl<lambda, ..., bool, BSScrapArray<BSScript::Variable>&>); runs the body, returns true.
bool std_Func_impl_Do_call_lambda_322960b9(LambdaImpl* impl, void* _V0)
{
    BSScript_ArrayWrapper_GetArrayCopy(impl->capture0, _V0, impl->capture1);
    return true;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_322960b9

// @f4 0x141456f00  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_ac92e720 {
// src: RTTI (std::_Func_impl of a lambda returning bool and taking BSScrapArray<BSScript::Variable>&); the captures
struct LambdaImpl {
    void* vtable;     // 00
    void* capture0;   // 08
    void* capture1;   // 10
};

void BSScript_ArrayWrapper_GetArrayCopy(void* a, void* arguments, void* b);

// src: RTTI (slot 2, _Do_call, of a second such std::_Func_impl); runs the body, returns true.
bool std_Func_impl_Do_call_lambda_ac92e720(LambdaImpl* impl, void* _V0)
{
    BSScript_ArrayWrapper_GetArrayCopy(impl->capture0, _V0, impl->capture1);
    return true;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_ac92e720

// @f4 0x141456f60  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_322960b9 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_322960b9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_322960b9

// @f4 0x141456f70  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ac92e720 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ac92e720(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ac92e720

// @f4 0x141456f80  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_322960b9 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_322960b9;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_322960b94ee4fd4c4057c4420b7e75cf>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_322960b9_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_322960b9;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_322960b9

// @f4 0x141457000  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ac92e720 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ac92e720;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ac92e720bdcfda16adb3c5b4c31a2c2a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ac92e720_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ac92e720;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_ac92e720

// @f4 0x141457080  VC/functional:239
// src: reasoned name

extern unsigned char lambda_322960b9_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_322960b9()
{
    return lambda_322960b9_RTTI_Type_Descriptor;
}

// @f4 0x141457090  VC/functional:239
// src: reasoned name

extern unsigned char lambda_ac92e720_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_ac92e720()
{
    return lambda_ac92e720_RTTI_Type_Descriptor;
}

// @f4 0x1414570a0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_322960b9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_322960b9(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_322960b9

// @f4 0x1414570f0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ac92e720 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_ac92e720(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ac92e720

// @f4 0x141457140  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_322960b9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_322960b9(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_322960b9

// @f4 0x141457190  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ac92e720 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_ac92e720(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ac92e720

// @f4 0x142add660  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSUtilityBindings {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSUtilityBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSUtilityBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSUtilityBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSUtilityBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSUtilityBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSUtilityBindings

// @f4 0x142add690  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSUtilityBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSUtilityBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSUtilityBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSUtilityBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSUtilityBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSUtilityBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSUtilityBindings

// @f4 0x142add6c0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSUtilityBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSUtilityBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSUtilityBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSUtilityBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSUtilityBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSUtilityBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSUtilityBindings

// @f4 0x142add6f0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSUtilityBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSUtilityBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSUtilityBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSUtilityBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSUtilityBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSUtilityBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSUtilityBindings

// @f4 0x142add720  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSUtilityBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSUtilityBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSUtilityBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSUtilityBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSUtilityBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSUtilityBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSUtilityBindings

// @f4 0x142bfb390
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSUtilityBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSUtilityBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSUtilityBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSUtilityBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSUtilityBindings

// @f4 0x142bfb3a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSUtilityBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSUtilityBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSUtilityBindings); }

// @f4 0x142bfb3b0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSUtilityBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSUtilityBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSUtilityBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSUtilityBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSUtilityBindings

// @f4 0x142bfb3c0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSUtilityBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSUtilityBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSUtilityBindings() { BSFixedString_dtor(&sStateVarNameC_BGSUtilityBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSUtilityBindings

// @f4 0x142bfb3d0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSUtilityBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSUtilityBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSUtilityBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSUtilityBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSUtilityBindings
