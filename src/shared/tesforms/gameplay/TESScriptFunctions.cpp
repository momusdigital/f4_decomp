// Functions of shared/tesforms/gameplay/TESScriptFunctions in the original source (src: PDB 1.10.155).
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <limits.h>
#include "BSFixedString.h"
#include <emmintrin.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <stdlib.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <float.h>
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "shared/ActorHandle.h"
#include "shared/BSISoundDescriptor.h"
#include "shared/CallFrame.h"
#include "shared/ConditionCheckParams.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Local.h"
#include "shared/OwnerStandIn.h"
#include "shared/ReferenceHandle.h"
#include "shared/StringData.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiObjectNET.h"
#include "SEX.h"
#include "shared/ConsoleLog.h"
#include "shared/HandleManager.h"
#include "AIProcess.h"
#include "shared/ProcessLists.h"
#include "BSHandleRefObject.h"
#include "shared/ScriptParameter.h"
#include "shared/EffectSetting.h"
#include "fields/TESObjectREFR.h"
#include "types/Script.h"
#include "types/TESActorBaseData.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiCamera.h"
#include "types/TaskQueueInterface.h"
#include "types/ActiveEffect.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSHeadPart.h"
#include "types/TESFullName.h"
#include "types/ExtraDataList.h"
#include "types/TESFaction.h"
#include "types/BGSKeyword.h"
#include "types/BGSEquipSlot.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/MapMarkerData.h"
#include "types/BGSSoundCategory.h"
#include "types/BGSSoundOutput.h"
#include "types/REFR_LOCK.h"
#include "types/TESCombatStyle.h"
#include "types/BGSMessage.h"
#include "types/BGSStoryEvent.h"
#include "shared/BGSPackageDataList.h"
#include "shared/Form.h"
#include "types/hknpCharacterContext.h"
#include "types/bhkCharacterController.h"
#include "types/ScrapHeap.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/CombatController.h"
#include "types/BGSDialogueBranch.h"
#include "types/CastPowerItem.h"
#include "types/BipedAnim.h"
#include "types/DoorTeleportData.h"
#include "types/BSPathingSolution.h"
#include "types/DialoguePackage.h"
#include "enums/ANIM_GROUP_ENUM.h"
#include "enums/BGSBodyPartDefs.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/OBJECT_ACTION.h"
#include "enums/RESET_3D_FLAGS.h"
#include "enums/TOPIC_INFO_RESULT_SCRIPT.h"
#include "shared/BGSSaveLoadManager.h"

// @f4 0x1404ee9c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptFunctions_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_lambda_3917b636_operator_call

// @f4 0x1404eea10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESScriptFunctions_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptFunctions_lambda_4b841932_operator_call

// @f4 0x1404eea80  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESScriptFunctions_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1404eeae0  bsmain/Setting.h:728
// TESScriptFunctions_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESScriptFunctions_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESScriptFunctions_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x1404eeb50  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESScriptFunctions_lambda_317c8dda_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1404eeb80  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESScriptFunctions_lambda_317c8dda_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1404eebb0  shared/tesforms/gameplay/TESScriptFunctions.cpp:374
// Always false (a trivial override).
bool Script_UnimplementedFunction()
{
    return false;
}

// @f4 0x1404eebc0  shared/tesforms/gameplay/TESScriptFunctions.cpp:520
namespace ns_Script_BuildMessageBoxStringFromParameters {
struct ScriptValue {
  float value;
};
struct Script;
struct TESObjectREFR;
struct ScriptLocals;
struct ScriptParameter;
extern bool Script_GetValue(float *value, const char *code, unsigned *offset,
                          TESObjectREFR *reference, TESObjectREFR *target,
                          Script *script, ScriptLocals *locals, bool parseOnly);
extern bool BGSMessage_IsValidMessageText(const char *format);
int FormatTextBuffer(char *output, size_t size, const char *format, ...);

bool Script_BuildMessageBoxStringFromParameters(const ScriptParameter *, const char *apCompiledParams,
                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                   Script *apScript, ScriptLocals *apScriptLocals, void *,
                   unsigned *auiOffset, const char *apText, char *apBuffer,
                   size_t aBufferLength) {
  short count = *reinterpret_cast<const short *>(apCompiledParams + *auiOffset);
  *auiOffset += sizeof(short);
  ScriptValue dValues[10] = {{}};
  for (short i = 0; i < count; ++i) {
    dValues[i].value = 0;
    if (!Script_GetValue(&dValues[i].value, apCompiledParams, auiOffset, apRefObject, apContainer,
                       apScript, apScriptLocals, true))
      return false;
  }
  if (BGSMessage_IsValidMessageText(apText))
    FormatTextBuffer(apBuffer, aBufferLength, apText, dValues[0].value, dValues[1].value,
                     dValues[2].value, dValues[3].value, dValues[4].value,
                     dValues[5].value, dValues[6].value, dValues[7].value,
                     dValues[8].value, dValues[9].value);
  else
    FormatTextBuffer(apBuffer, aBufferLength, apText);
  return true;
}
}   // namespace ns_Script_BuildMessageBoxStringFromParameters

// @f4 0x1404eedf0  shared/tesforms/gameplay/TESScriptFunctions.cpp:555
namespace ns_Script_BuildMessageBoxButtonsFromParameters {
template <class T> inline T smaller(T a, T b) { return b < a ? b : a; }

struct Heap;
extern Heap MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(Heap *, unsigned *);
extern void *MemoryManager_Allocate(Heap *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(Heap *, void *, bool);

inline Heap *getHeap() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return &MemoryManager_Instance_cbuffer;
}
struct ScriptString {
  char *data;
  unsigned short length, capacity;
  void assign(const char *text) {
    size_t characters = strlen(text);
    size_t required = characters + 1;
    char *oldData = data;
    if (required > capacity) {
      size_t bytes = smaller<size_t>(required, size_t(-1) / sizeof(*data));
      data = static_cast<char *>(MemoryManager_Allocate(getHeap(), bytes, 0, false));
      size_t allocated = data ? bytes : 0;
      capacity = static_cast<unsigned short>(
          allocated <= USHRT_MAX ? allocated : USHRT_MAX);
      required = smaller<size_t>(required, capacity);
    }
    if (required <= characters)
      characters = required - 1;
    if (data) {
      if (capacity >= 1) {
        size_t available = smaller<size_t>(characters, capacity);
        if (text + characters > data && data + available > text)
          memmove_s(data, available, text, characters);
        else
          memcpy_s(data, available, text, characters);
        data[characters] = 0;
        length = static_cast<unsigned short>(
            characters <= USHRT_MAX ? characters : USHRT_MAX);
      } else {
        length = 0;
      }
      if (oldData != data && oldData)
        MemoryManager_Deallocate(getHeap(), oldData, false);
    }
  }
  void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char *text, size_t length);
};
struct ScriptParameter {
  const char *name;
  unsigned type, optional;
};
struct Reference;
extern bool Script_ParseParameters(const ScriptParameter *, const char *, unsigned *,
                          Reference *, Reference *, Script *, ScriptLocals *,
                          ...);
extern const char *sOk_uValue_str;

bool Script_BuildMessageBoxButtonsFromParameters(const ScriptParameter *, const char *apCompiledParams, Reference *apRefObject,
                   Reference *apContainer, Script *apScript, ScriptLocals *apScriptLocals,
                   double *, unsigned &auiOffset, ScriptString *aButtons) {
  short count = *reinterpret_cast<const short *>(apCompiledParams + auiOffset);
  auiOffset += sizeof(count);
  for (short i = 0; i < count; ++i) {
    ScriptParameter tempparam = {"String", 0, 0};
    char pMessage[512];
    if (!Script_ParseParameters(&tempparam, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, pMessage))
      return false;
    aButtons[i].assign(pMessage);
  }
  if (count < 1)
    aButtons->BSStringT_char_1_DynamicMemoryManagementPol_Set(sOk_uValue_str, 0);
  return true;
}
}   // namespace ns_Script_BuildMessageBoxButtonsFromParameters

// @f4 0x1404ef080  shared/tesforms/gameplay/TESScriptFunctions.cpp:593
namespace ns_Script_HandleMessageMenu {
// Same code as 0x1404e5100 (matched). Original name unknown.
extern unsigned char Script_m_cButtonValue;
void Script_HandleMessageMenu(char acButtonPressed)
{
    Script_m_cButtonValue = acButtonPressed;
}
}   // namespace ns_Script_HandleMessageMenu

// @f4 0x1404ef3b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:605
namespace ns_Script_ShowHelpMessageFunction {
struct SCRIPT_PARAMETER;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct BGSMessage;

bool Script_ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned int&, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
void BSFixedString_ctor_char(void*, const char*);
void HelpMessageManager_ResetHelpMessage(void*, const BSFixedString&);
const BSFixedString& BSFixedString_QEmptyString();
void HelpMessageManager_AddHelpMessage(void*, void*, const BSFixedString&, float, float, int, const BSFixedString&, int);
void BSFixedString_dtor(void*);
extern void* BSTSingletonSDMBase_pinstanceS_HelpMessageManager;

bool Script_ShowHelpMessageFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    BGSMessage* pmessage;
    char cevent[0x200];
    float fduration;
    float finterval;
    int imaxTimes;
    memset(cevent, 0, 0x200);
    fduration = 0.0f;
    finterval = 0.0f;
    imaxTimes = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmessage, cevent, &fduration, &finterval, &imaxTimes))
        return false;
    if (!pmessage)
        return false;
    BSFixedString strevent;
    BSFixedString_ctor_char(&strevent, cevent);
    void* mgr = BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
    HelpMessageManager_ResetHelpMessage(mgr, strevent);
    mgr = BSTSingletonSDMBase_pinstanceS_HelpMessageManager;
    const BSFixedString& empty = BSFixedString_QEmptyString();
    HelpMessageManager_AddHelpMessage(mgr, pmessage, strevent, fduration, finterval, imaxTimes, empty, 0);
    BSFixedString_dtor(&strevent);
    return true;
}
}   // namespace ns_Script_ShowHelpMessageFunction

// @f4 0x1404ef510  shared/tesforms/gameplay/TESScriptFunctions.cpp:639
namespace ns_Script_GetButtonPressedFunction {


// stand-in: TESForm (only the flags and form id are used here)
class TESForm {
public:
    bool IsTemporary() const { return (m_formFlags >> 14) & 1; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10 (bit 14: temporary)
    uint32_t m_formID;                  // 14
};

class TESObjectREFR : public TESForm {};
class Script : public TESForm {};

extern int8_t Script_m_cButtonValue;                        // button pressed in the last script message box (-1: none)
extern uint32_t Script_m_iButtonOwner;                      // form id of the script or reference that showed it

// src: string in the executable (console command table: GetButtonPressed)
bool Cmd_GetButtonPressed_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    uint32_t ownerID;
    if (apRefObject && !apRefObject->IsTemporary())
        ownerID = apRefObject->m_formID;
    else if (apScript)
        ownerID = apScript->m_formID;
    else
        return false;

    if (Script_m_cButtonValue > -1 && ownerID == Script_m_iButtonOwner) {
        afReturnValue = Script_m_cButtonValue;
        Script_m_cButtonValue = -1;
        Script_m_iButtonOwner = 0;
        return true;
    }
    afReturnValue = -1.0f;
    return true;
}
}   // namespace ns_Script_GetButtonPressedFunction

// @f4 0x1404ef590  shared/tesforms/gameplay/TESScriptFunctions.cpp:15277
namespace ns_Script_IsWaterObjectFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_IsWaterObjectConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_IsWaterObjectFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsWaterObjectConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsWaterObjectFunction

// @f4 0x1404ef5d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:679
namespace ns_Script_GetDistanceFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetDistanceConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetDistanceFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pTargRef = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTargRef))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetDistanceConditionFunction(pTargRef, 0, afReturnValue);
}
}   // namespace ns_Script_GetDistanceFunction

// @f4 0x1404ef670  shared/tesforms/gameplay/TESScriptFunctions.cpp:713
namespace ns_Script_GetWithinDistanceFunction {
class Script;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetWithinDistanceConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition

// src: string in the executable (console command table: GetWithinDistance)
bool Cmd_GetWithinDistance_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESObjectREFR* ptargref = 0;
    float fdist = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ptargref,
            &fdist))
        return false;
    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return Script_GetWithinDistanceConditionFunction(kdata, ptargref, (void*)(uintptr_t)(uint32_t)fdist, afReturnValue);
}
}   // namespace ns_Script_GetWithinDistanceFunction

// @f4 0x1404ef720  shared/tesforms/gameplay/TESScriptFunctions.cpp:747
namespace ns_Script_GetWithinActivateDistanceFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetWithinActivateDistanceConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetWithinActivateDistanceFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* ptargref = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ptargref))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetWithinActivateDistanceConditionFunction(ptargref, 0, afReturnValue);
}
}   // namespace ns_Script_GetWithinActivateDistanceFunction

// @f4 0x1404f0050  shared/tesforms/gameplay/TESScriptFunctions.cpp:1296
namespace ns_Script_DropItemFunction {
struct BSTSmallArrayHeapAllocatorCore
{
    uint32_t capacity : 31;
    uint32_t local : 1;
};

struct TESObjectREFR
{
    virtual void unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk005();
    virtual void unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk050();
    virtual void unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unk076();
    virtual void unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void invoke(uint32_t* first, BSTSmallArrayHeapAllocatorCore* second);
};

struct CallResult
{
    uint32_t code;
    uint32_t subcode;
};

struct DataArray
{
    BSTSmallArrayHeapAllocatorCore flags;
    uint32_t unk04;
    void* cleanup;
    uint64_t unk10;
    uint32_t size;
    uint32_t unk1c;
    void* owner;
    uint32_t code;
    uint32_t type;
    __m128i zero;
    uint64_t unk40;
};

bool Script_ParseParameters(void* context, void* arg2, void* arg8, TESObjectREFR* target,
                   void* arg4, void* arg5, void* arg6,
                   void** pItem, CallResult* result);

void BSTArrayBase_ctor(uint32_t* size);
void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* flags);
void BSTArrayBase_dtor(uint32_t* size);

bool Script_DropItemFunction(void* apParameters, void* apCompiledParams, TESObjectREFR* apRefObject,
                   void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pItem = 0;
    CallResult iCount;

    iCount.code = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pItem, &iCount))
        return false;

    if (apRefObject != 0) {
        void* owner = pItem;
        uint32_t code = iCount.code;
        DataArray data;
        BSTSmallArrayHeapAllocatorCore* bits = &data.flags;
        bits->capacity = 0;
        bits->local = 1;

        BSTArrayBase_ctor(&data.size);

        __m128i zeroVec = {0};
        data.zero = zeroVec;
        data.owner = owner;
        data.code = code;
        data.type = 3;
        data.unk40 = 0;

        apRefObject->invoke(&iCount.subcode, &data.flags);

        if (data.flags.local || data.cleanup != 0) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&data.flags);
            data.size = 0;
        }

        BSTArrayBase_dtor(&data.size);
    }

    return true;
}
}   // namespace ns_Script_DropItemFunction

// @f4 0x1404f0410  shared/tesforms/gameplay/TESScriptFunctions.cpp:1132
namespace ns_Script_RemoveAllItemsFunction {


// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    void CheckForQuestTargetUpdate(TESObjectREFR* ref);     // notes that the inventory of a reference changed
};

extern PlayerCharacter* pPlayer_2;  // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: RemoveAllItems)
bool Cmd_RemoveAllItems_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESObjectREFR* pMoveToContainer = 0;
    uint32_t iownership = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pMoveToContainer,
            &iownership))
        return false;
    uint8_t retain = 0;
    if (iownership)
        retain = 1;
    if (apRefObject) {
        apRefObject->RemoveAllItems(pMoveToContainer, retain != 0);
        pPlayer_2->CheckForQuestTargetUpdate(apRefObject);
    }
    return true;
}
}   // namespace ns_Script_RemoveAllItemsFunction

// @f4 0x1404f04d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8248
namespace ns_Script_OnActivateFunction {


// Reads the command's arguments from the compiled script data.
bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const void* scriptData, uint32_t* opcodeOffsetPtr,
                   TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals,
                   ...);

// Console command handler: reports whether flag 2 is set on the reference, then clears flags 1 and 2.
bool Script_OnActivateFunction(const SCRIPT_PARAMETER* apParameters, const void* apCompiledParams, TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result,
                   unsigned int& auiOffset)
{
    result = 0.0f;
    TESForm* form = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &form))
        return false;
    if (apRefObject)
    {
        if (apRefObject->GetAction(OBJECT_ACTION_ACTIVATE))
            result = 1.0f;
        apRefObject->ClearAction(OBJECT_ACTION_USE_DEFAULT);
        apRefObject->ClearAction(OBJECT_ACTION_ACTIVATE);
    }
    return true;
}
}   // namespace ns_Script_OnActivateFunction

// @f4 0x1404f0580  shared/tesforms/gameplay/TESScriptFunctions.cpp:8284
namespace ns_Script_OnOpenFunction {
bool ScriptLocals_CheckActionFlag( void* target, void* param, uint32_t mask );

bool Script_OnOpenFunction(
    void*,
    void*,
    void* apRefObject,
    void*,
    void*,
    void* apScriptLocals,
    float* afReturnValue )
{
    *afReturnValue = 0.0f;
    if ( apRefObject != nullptr && apScriptLocals != nullptr )
    {
        if ( ScriptLocals_CheckActionFlag( apScriptLocals, nullptr, 0x10000 ) )
        {
            *afReturnValue = 1.0f;
        }
    }
    return true;
}
}   // namespace ns_Script_OnOpenFunction

// @f4 0x1404f05d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8301
namespace ns_Script_OnCloseFunction {
uint64_t ScriptLocals_CheckActionFlag(uint64_t, uint32_t, uint32_t);

uint8_t Script_OnCloseFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (!(apRefObject == 0)) {
        if (!(apScriptLocals == 0)) {
            const uint64_t callResult1 = ScriptLocals_CheckActionFlag(apScriptLocals, 0, 0x20000);
            if (!(static_cast<uint8_t>(callResult1) == 0)) {
                *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_Script_OnCloseFunction

// @f4 0x1404f0620  shared/tesforms/gameplay/TESScriptFunctions.cpp:8318
namespace ns_Script_OnGrabFunction {
struct ConditionParameters;
struct ConditionSource;
struct ConditionState;
struct ObjectReference;
struct ReferenceList;

bool ScriptLocals_CheckActionFlag(ReferenceList* references, ObjectReference* target, uint32_t flags);

bool Script_OnGrabFunction(const ConditionParameters*, const uint8_t*, ObjectReference* apRefObject,
    ConditionSource*, ConditionState*, ReferenceList* apScriptLocals, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && ScriptLocals_CheckActionFlag(apScriptLocals, 0, 0x80000))
        *afReturnValue = 1.0f;
    return true;
}
}   // namespace ns_Script_OnGrabFunction

// @f4 0x1404f0670  shared/tesforms/gameplay/TESScriptFunctions.cpp:8352
namespace ns_Script_OnDestructionStageChangeFunction {


// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool OnDestructionStageChangeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x1404f0670
bool Script::OnDestructionStageChangeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    afReturnValue = 0.0f;
    uint32_t istage = 0x80000000;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &istage)) {
        return false;
    }
    afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(nullptr, 0x200000)) {
        afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_OnDestructionStageChangeFunction

// @f4 0x1404f0720  shared/tesforms/gameplay/TESScriptFunctions.cpp:8335
namespace ns_Script_OnReleaseFunction {
uint64_t ScriptLocals_CheckActionFlag(uint64_t, uint32_t, uint32_t);

uint8_t Script_OnReleaseFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (!(apRefObject == 0)) {
        if (!(apScriptLocals == 0)) {
            const uint64_t callResult1 = ScriptLocals_CheckActionFlag(apScriptLocals, 0, 0x100000);
            if (!(static_cast<uint8_t>(callResult1) == 0)) {
                *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_Script_OnReleaseFunction

// @f4 0x1404f0770  shared/tesforms/gameplay/TESScriptFunctions.cpp:1355
namespace ns_Script_ActivateFunction {
class Script;
class TESBoundObject;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    bool IsDisabled() const { return (m_formFlags >> 11) & 1; }

    TESObjectREFR* GetActionRef();     // the reference that activates this one by default
    bool GetAction(uint32_t flag);  // whether an activation flag is set
    void SetAction(uint32_t flag);  // sets an activation flag
    void ClearAction(uint32_t flag);  // clears an activation flag
    bool ActivateRef(TESObjectREFR* activator, TESBoundObject* object, int32_t count, bool defaultProcessingOnly,
        bool fromPrefab, bool looping);  // activates the reference

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10 (bit 11: disabled)
};

extern TESObjectREFR* pPlayer_2;                // the player
extern __declspec(thread) uint32_t irecursecount;   // how deeply Activate commands are nested on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Activate)
bool Cmd_Activate_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* thisObj,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESObjectREFR* pTargRef = 0;
    uint32_t runOnActivate = 0;
    if (pPlayer_2 == thisObj)
        return false;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, thisObj, apContainer, apScript, apScriptLocals, &pTargRef, &runOnActivate))
        return false;
    if (!thisObj || irecursecount > 5)
        return true;
    ++irecursecount;
    if (!pTargRef)
        pTargRef = thisObj->GetActionRef();
    if (pTargRef && !pTargRef->IsDisabled()) {
        if (runOnActivate == 0) {
            const bool wasSet = thisObj->GetAction(OBJECT_ACTION_USE_DEFAULT);
            if (!wasSet)
                thisObj->SetAction(OBJECT_ACTION_USE_DEFAULT);
            thisObj->SetAction(OBJECT_ACTION_ACTIVATE);
            thisObj->ActivateRef(pTargRef, 0, 1, false, false, false);
            thisObj->ClearAction(OBJECT_ACTION_ACTIVATE);
            if (!wasSet)
                thisObj->ClearAction(OBJECT_ACTION_USE_DEFAULT);
        } else {
            thisObj->ActivateRef(pTargRef, 0, 1, false, false, false);
        }
    }
    --irecursecount;
    return true;
}
}   // namespace ns_Script_ActivateFunction

// @f4 0x1404f0910  shared/tesforms/gameplay/TESScriptFunctions.cpp:1322
namespace ns_Script_IsActionRefFunction {

// stand-in: TESObjectREFR (only the action reference is used here)
class TESObjectREFR {
public:
    TESObjectREFR* GetActionRef();     // the reference this one is acting on
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsActionRef)
bool Cmd_IsActionRef_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result, uint32_t& auiOffset)
{
    result = 0;
    TESObjectREFR* ref = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ref))
        return false;
    if (apRefObject && ref && ref == apRefObject->GetActionRef())
        result = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsActionRef >> %0.2f", result);
    return true;
}
}   // namespace ns_Script_IsActionRefFunction

// @f4 0x1404f0bb0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1602
// Always true (a trivial override).
bool Script_ShowViewerStringsFunction()
{
    return true;
}

// @f4 0x1404f0bc0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1647
// Always true (a trivial override).
bool Script_TriggerHUDShudderFunction()
{
    return true;
}

// @f4 0x1404f0bd0  shared/tesforms/gameplay/TESScriptFunctions.cpp:23851
namespace ns_Script_ToggleDialogSubtitle {

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the process lists (only the subtitle switch is used here)
struct ProcessLists {
    uint8_t pad00[0x37];
    bool m_showDialogSubtitles;         // 37
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;                 // the process lists singleton

// src: string in the executable (console command table: ShowDialogSubtitles)
bool Cmd_ShowDialogSubtitles_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    uint32_t iFlag = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iFlag))
        return false;
    BSTSingletonSDMBase_pinstanceS_ProcessLists->m_showDialogSubtitles = iFlag != 0;
    return true;
}
}   // namespace ns_Script_ToggleDialogSubtitle

// @f4 0x1404f0c40  shared/tesforms/gameplay/TESScriptFunctions.cpp:1421
namespace ns_Script_PurgeCellBuffers {
extern void* tes_2;

void TES_PurgeBufferedCells(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool Script_PurgeCellBuffers(void* apParameters, void* const& apCompiledParams)
{
    TES_PurgeBufferedCells(tes_2, apCompiledParams);
    return true;
}
}   // namespace ns_Script_PurgeCellBuffers

// @f4 0x1404f0c60  shared/tesforms/gameplay/TESScriptFunctions.cpp:23828
class Arg2;

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
};

void BSShaderProperty_ToggleMotionBlurRecurse(unsigned __int64);

unsigned char Script_ToggleMotionBlur(void*, void*, Arg2* apArg2)
{
	if (apArg2)
	{
	unsigned __int64 r0 = apArg2->V140();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BSShaderProperty_ToggleMotionBlurRecurse(v0);
	}
	}
	return 1;
}

// @f4 0x1404f0c90  shared/tesforms/gameplay/TESScriptFunctions.cpp:1843
namespace ns_Script_IsUniqueFunction {
// A 0x70-byte request built on the stack.
struct ConditionCheckParams {
    uint8_t data[0x70];
};
// Build the request from its source.
void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* request, void* source);
// Run the request.
void Script_IsUniqueConditionFunction(ConditionCheckParams* request, void* a2, void* a3, void* a4);

// Build a request from the third argument and run it with the seventh.
void Script_IsUniqueFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsUniqueConditionFunction(&kdata, NULL, NULL, afReturnValue);
}
}   // namespace ns_Script_IsUniqueFunction

// @f4 0x1404f0cd0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1762
namespace ns_Script_HasLoaded3DFunction {
struct ConditionCheckParams
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_HasLoaded3DConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_HasLoaded3DFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_HasLoaded3DConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_HasLoaded3DFunction

// @f4 0x1404f0d10  shared/tesforms/gameplay/TESScriptFunctions.cpp:1777
namespace ns_Script_GetActorValueFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetActorValueConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetActorValueFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pinfo = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pinfo))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetActorValueConditionFunction(pinfo, 0, afReturnValue);
}
}   // namespace ns_Script_GetActorValueFunction

// @f4 0x1404f0db0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1811
namespace ns_Script_GetActorValuePercentFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetActorValuePercentConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetActorValuePercentFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pinfo = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pinfo))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetActorValuePercentConditionFunction(pinfo, 0, afReturnValue);
}
}   // namespace ns_Script_GetActorValuePercentFunction

// @f4 0x1404f0e50  shared/tesforms/gameplay/TESScriptFunctions.cpp:1857
namespace ns_Script_GetPermanentActorValueFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetPermanentActorValueConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetPermanentActorValueFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pinfo = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pinfo))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetPermanentActorValueConditionFunction(pinfo, 0, afReturnValue);
}
}   // namespace ns_Script_GetPermanentActorValueFunction

// @f4 0x1404f0ef0  shared/tesforms/gameplay/TESScriptFunctions.cpp:2282
namespace ns_Script_GetBaseActorValueFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetBaseActorValueConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetBaseActorValueFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pinfo = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pinfo))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetBaseActorValueConditionFunction(pinfo, 0, afReturnValue);
}
}   // namespace ns_Script_GetBaseActorValueFunction

// @f4 0x1404f10d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1881
namespace ns_Script_SetSizeFunction {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ActorProcess;

bool Script_ParseParameters(const ScriptParameter*, const uint8_t*, uint32_t*, TESObjectREFR*,
                  TESObjectREFR*, Script*, ScriptLocals*, ...);
ActorProcess* Actor_GetCharController(Actor*);
void bhkCharacterController_SetSize(ActorProcess*, float);

bool Script_SetSizeFunction(const ScriptParameter* apParameters, const uint8_t* apCompiledParams,
                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                   ScriptLocals* apScriptLocals, float*, unsigned int& auiOffset)
{
    float fvalue = 0.0f;
    const bool extracted = Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer,
                                        apScript, apScriptLocals, &fvalue);
    if (!extracted) {
        return extracted;
    }

    if (Actor* actor = dynamic_cast<Actor*>(apRefObject)) {
        if (ActorProcess* process = Actor_GetCharController(actor)) {
            bhkCharacterController_SetSize(process, fvalue);
        }
    }
    return true;
}
}   // namespace ns_Script_SetSizeFunction

// @f4 0x1404f1180  shared/tesforms/gameplay/TESScriptFunctions.cpp:1913
namespace ns_Script_ModActorValueFunction {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct ScriptLogger;
struct ObjectReference;
struct EffectTarget;

typedef const char* (*GetReferenceName)(ObjectReference*);
typedef void (*ApplyEffect)(EffectTarget*, uint32_t, ObjectReference*, float);

struct EffectTarget
{
    ApplyEffect* operations;

    void Apply(ObjectReference* effect, float magnitude)
    {
        operations[6](this, 0, effect, magnitude);
    }
};

struct ObjectReference
{
    GetReferenceName* operations;
    uint8_t referenceState[0x50];
    EffectTarget effects;
    uint8_t effectState[0x10c];
    uint32_t flags;

    bool IsUnavailable() const { return (flags >> 3) & 1; }

    const char* GetName()
    {
        return operations[0x1d0 / sizeof(GetReferenceName)](this);
    }
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Actor_Value_s_cannot_be_modified_in_scri[];
void ConsoleLog_PrintLine(ScriptLogger* logger, const char* format, ...);
bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);

bool Script_ModActorValueFunction(const ScriptParameters* apParameters, const uint8_t* apCompiledParams,
                   ObjectReference* apRefObject, ObjectReference* apContainer, Script* apScript,
                   ScriptState* apScriptLocals, double* afReturnValue, unsigned int& auiOffset)
{
    ObjectReference* pinfo = 0;
    float fvalue = 0.0f;
    const bool parsed = Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer,
                                    apScript, apScriptLocals, &pinfo, &fvalue);
    if (!parsed)
        return parsed;

    if (apRefObject && pinfo)
    {
        if (!pinfo->IsUnavailable())
        {
            apRefObject->effects.Apply(pinfo, fvalue);
            return true;
        }
        if (Script_m_bSystemOutput)
        {
            ScriptLogger* logger = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            ConsoleLog_PrintLine(logger, str_Actor_Value_s_cannot_be_modified_in_scri, pinfo->GetName());
        }
    }
    return true;
}
}   // namespace ns_Script_ModActorValueFunction

// @f4 0x1404f15c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:2022
namespace ns_Script_RestoreActorValueFunction {
class Script;

// stand-in: ActorValueInfo (TESForm virtuals up to the editor id; only the fields used here)
class ActorValueInfo {
public:
    virtual ~ActorValueInfo();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf28(); virtual void vf30(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf190(); virtual void vf198(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();          // 1d0

    bool IsEnumeration() const { return (m_avFlags >> 2) & 1; }
    bool IsScriptLocked() const { return (m_avFlags >> 3) & 1; }

    uint8_t pad08[0x16c - 0x08];
    uint32_t m_avFlags;                 // 16c (bit 2: takes one of a fixed set of whole values, bit 3: not for scripts)
    uint8_t pad170[0x178 - 0x170];
    uint32_t m_numEnumValues;           // 178
};

// stand-in: ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual void GetActorValue(); virtual void GetPermanentActorValue(); virtual void GetBaseActorValue();
    virtual void SetBaseActorValue(); virtual void ModBaseActorValue(); virtual void ModActorValue(); virtual void GetModifier();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);   // 40
    virtual void SetActorValue(const ActorValueInfo& info, float value);   // 48
};

// stand-in: TESObjectREFR (only its actor value owner is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0x58];
    ActorValueOwner m_actorValueOwner;  // 58
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: RestoreValue)
bool Cmd_RestoreValue_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    ActorValueInfo* pinfo = 0;
    float fvalue = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pinfo, &fvalue))
        return false;

    if (apRefObject && pinfo) {
        if (!pinfo->IsScriptLocked()) {
            apRefObject->m_actorValueOwner.RestoreActorValue(*pinfo, fvalue);
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("Actor Value '%s' cannot be modified in scripts or the console.", pinfo->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_RestoreActorValueFunction

// @f4 0x1404f16b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:2362
namespace ns_Script_GetGameSettingFunction {
struct SettingLookup {
  Setting **result;
};
struct SettingTable;
struct SettingIndex {
  void *allocator;
  unsigned height, order;
  SettingTable *root;
};
extern GameSettingCollection *SettingT_GameSettingCollection_pCollection;
extern void *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern void SettingT_GameSettingCollection_InitCollection();
extern BSFixedString *BSFixedString_ctor_char(BSFixedString *, const char *);
extern void BSFixedString_dtor(BSFixedString *);
extern void BSTBTreePolicy_Search_Setting(SettingTable *, const BSFixedString &,
                          SettingLookup &);
extern int Setting_DataType(const char *);
extern bool Script_ParseParameters(void *, void *, void *, void *, void *, void *,
                          void *, ...);
extern void ConsoleLog_PrintLine(void *, const char *, ...);
// src: STRING GameSetting console messages.
bool Script_GetGameSettingFunction(void *apParameters, void *apCompiledParams, void *apRefObject, void *apContainer,
                   void *apScript, void *apScriptLocals, float *result, void *auiOffset) {
  char settingName[512];
  *result = 0;
  if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                     settingName))
    return false;
  SettingT_GameSettingCollection_InitCollection();
  GameSettingCollection *collection = SettingT_GameSettingCollection_pCollection;
  Setting *found = 0;
  BSFixedString key;
  BSFixedString *fixed = BSFixedString_ctor_char(&key, settingName);
  SettingLookup lookup = {&found};
  SettingTable *table =
      reinterpret_cast<const SettingIndex *>(collection->Settings)->root;
  if (table)
    BSTBTreePolicy_Search_Setting(table, *fixed, lookup);
  BSFixedString_dtor(&key);
  Setting *setting = found;
  if (setting) {
    switch (Setting_DataType(setting->pKey)) {
    case 3:
      *result = static_cast<float>(setting->uValue.i);
      if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> %i", setting->pKey,
                      setting->uValue.i);
      break;
    case 5:
      *result = setting->uValue.f;
      if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> %.2f", setting->pKey,
                      setting->uValue.f);
      break;
    case 6:
      if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> '%s'", setting->pKey,
                      setting->uValue.str);
      break;
    default:
      if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> UNKNOWN TYPE",
                      setting->pKey);
    }
  } else if (Script_m_bSystemOutput)
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> NOT FOUND", settingName);
  return true;
}
}   // namespace ns_Script_GetGameSettingFunction

// @f4 0x1404f1900  shared/tesforms/gameplay/TESScriptFunctions.cpp:2414
namespace ns_Script_SetGameSettingFunction {
// SetGameSetting console command: looks a game setting up by name, parses the new value by the setting's type,
// stores it and echoes the result to the console.


// A game setting: vtable, value, then the name (whose first letter gives the type).
class Setting
{
public:
    enum Type
    {
        kType_Bool = 0,
        kType_Char = 1,
        kType_UChar = 2,
        kType_Int = 3,
        kType_UInt = 4,
        kType_Float = 5,
        kType_String = 6,
        kType_RGB = 7,
        kType_RGBA = 8,
    };

    virtual void Unk_00();

    union
    {
        bool b;
        int32_t i;
        uint32_t u;
        float f;
        char* s;
    } value;          // 08
    const char* name; // 10
};

// Collects the setting a lookup finds.
struct SettingFinder
{
    explicit SettingFinder(Setting** a_result) : result(a_result) {}

    Setting** result;
};

class SettingMap;

class GameSettingCollection
{
public:
    void* unk000[0x25];  // 000
    SettingMap* settings; // 128
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern Setting fSurvivalCompassLocationMaxDist;
extern Setting fSurvivalPerceptionCompassBase;
extern Setting fSurvivalPerceptionCompassMult;
extern Setting bEnableConsoleMenuDuringSurvival;

bool Script_ParseParameters(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, TESObjectREFR* thisObj,
                   void* containingObj, void* scriptObj, void* locals, ...);
void SettingT_GameSettingCollection_InitCollection();
BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
void BSFixedString_dtor(BSFixedString* string);
void BSTBTreePolicy_Search_Setting(SettingMap* map, BSFixedString* key, SettingFinder& finder);
int Setting_DataType(const char* name);
void SettingHandlerMap_SettingUpdated(Setting* setting);
void Setting_operator_assign_char(Setting* setting, const char* text);
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

// Looks a game setting up by name.
inline Setting* GetGameSetting(const char* settingName)
{
    SettingT_GameSettingCollection_InitCollection();
    GameSettingCollection* collection = SettingT_GameSettingCollection_pCollection;
    Setting* setting = 0;
    BSFixedString name;
    BSFixedString* key = BSFixedString_ctor_char(&name, settingName);
    SettingFinder finder(&setting);
    if (collection->settings)
        BSTBTreePolicy_Search_Setting(collection->settings, key, finder);
    BSFixedString_dtor(&name);
    return setting;
}

bool Script_SetGameSettingFunction(void* apParameters, void* apCompiledParams, TESObjectREFR* apRefObject, void* apContainer, void* apScript,
                   void* apScriptLocals, double* afReturnValue, uint32_t* auiOffset)
{
    char settingName[512];
    char settingValue[512];
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, settingName,
                       settingValue))
        return false;

    Setting* setting = GetGameSetting(settingName);

    if (setting == &fSurvivalCompassLocationMaxDist || setting == &fSurvivalPerceptionCompassBase || setting == &fSurvivalPerceptionCompassMult)
        setting = 0;
    if (setting == &bEnableConsoleMenuDuringSurvival || !setting) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> NOT FOUND", settingName);
        return true;
    }

    switch (Setting_DataType(setting->name)) {
    case Setting::kType_Int:
        setting->value.i = atoi(settingValue);
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> %i", setting->name, setting->value.i);
        return true;
    case Setting::kType_UInt:
        setting->value.u = atoi(settingValue);
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> %u", setting->name, setting->value.u);
        return true;
    case Setting::kType_Float:
        setting->value.f = (float)atof(settingValue);
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> %.2f", setting->name, setting->value.f);
        return true;
    case Setting::kType_String:
        Setting_operator_assign_char(setting, settingValue);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> '%s'", setting->name, setting->value.s);
        return true;
    case Setting::kType_RGB:
        setting->value.u = strtoul(settingValue, 0, 16) << 8;
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> %06x", setting->name, setting->value.u >> 8);
        return true;
    case Setting::kType_RGBA:
        setting->value.u = strtoul(settingValue, 0, 16);
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> %08x", setting->name, setting->value.u);
        return true;
    case Setting::kType_Bool:
        setting->value.b = atoi(settingValue) != 0;
        SettingHandlerMap_SettingUpdated(setting);
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> %i", setting->name, setting->value.i);
        return true;
    default:
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GameSetting %s >> UNKNOWN TYPE", settingName);
        return true;
    }
}
}   // namespace ns_Script_SetGameSettingFunction

// @f4 0x1404f1d10  shared/tesforms/gameplay/TESScriptFunctions.cpp:2559
namespace ns_Script_GetINISettingFunction {
struct SettingCollection;

struct Setting {
    enum Type { Boolean, Character, UnsignedCharacter, Integer, UnsignedInteger, Float, String, RGB, RGBA };
    void* vtable;
    union {
        bool boolean;
        int integer;
        float number;
        const char* string;
        uint32_t color;
    } value;
    const char* name;
};

bool Script_ParseParameters(const ScriptParameter*, const void*, uint32_t*, TESObjectREFR*,
                   TESObjectREFR*, Script*, ScriptLocals*, ...);
void SettingT_INISettingCollection_InitCollection();
void SettingT_INIPrefSettingCollection_InitCollection();
extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern SettingCollection* SettingT_INIPrefSettingCollection_pCollection;
Setting* SettingCollectionList_Setting_GetPtr(SettingCollection*, const char*);
Setting::Type Setting_DataType(const char*);
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
void ConsoleLog_PrintLine(ConsoleLog*, const char*, ...);

// src: INISetting console messages, argument decoding and typed script result.
bool GetINISetting(const ScriptParameter* apParameters, const void* apCompiledParams, TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                   float* afReturnValue, uint32_t* auiOffset)
{
    char settingName[512];
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, settingName))
        return false;

    SettingT_INISettingCollection_InitCollection();
    Setting* setting = SettingCollectionList_Setting_GetPtr(SettingT_INISettingCollection_pCollection, settingName);
    if (!setting) {
        SettingT_INIPrefSettingCollection_InitCollection();
        setting = SettingCollectionList_Setting_GetPtr(SettingT_INIPrefSettingCollection_pCollection, settingName);
    }
    if (!setting) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "INISetting %s >> NOT FOUND", settingName);
        return true;
    }

    switch (Setting_DataType(setting->name)) {
    case Setting::Integer:
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "INISetting %s >> %i", settingName, setting->value.integer);
        *afReturnValue = static_cast<float>(setting->value.integer);
        break;
    case Setting::Float:
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "INISetting %s >> %.2f", settingName, setting->value.number);
        *afReturnValue = setting->value.number;
        break;
    case Setting::String:
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "INISetting %s >> '%s'", settingName, setting->value.string);
        break;
    case Setting::Boolean:
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "INISetting %s >> %i", settingName, setting->value.boolean ? 1 : 0);
        *afReturnValue = static_cast<float>(setting->value.boolean);
        break;
    case Setting::RGB:
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "INISetting %s >> %06x", settingName, setting->value.color >> 8);
        *afReturnValue = static_cast<float>(setting->value.color >> 8);
        break;
    case Setting::RGBA:
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "INISetting %s >> %08x", settingName, setting->value.color);
        *afReturnValue = static_cast<float>(setting->value.color);
        break;
    default:
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "INISetting %s >> UNKNOWN TYPE", settingName);
    }
    return true;
}
}   // namespace ns_Script_GetINISettingFunction

// @f4 0x1404f2400  shared/tesforms/gameplay/TESScriptFunctions.cpp:2095
namespace ns_Script_KillActorFunction {
class TESObjectREFR;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

// stand-in: TBO_InstanceData (refcounted instance data of an object)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;           // 08
};

// stand-in: BGSObjectInstance (an object with its instance data)
struct BGSObjectInstance {
    void BGSObjectInstance_ctor_TESForm(TESForm* object, TBO_InstanceData* data);    // the constructor

    TESForm* m_object;                  // 00
    TBO_InstanceData* m_instanceData;   // 08
};

// stand-in: HitData (what a hit did)
struct HitData {
    void HitData_ctor();               // the constructor
    void HitData_dtor();               // the destructor

    uint8_t pad00[0xc4];
    uint32_t m_flags;                   // c4
    uint8_t padc8[0xd0 - 0xc8];
    uint32_t m_dealtDamage;             // d0
    uint8_t padd4[0xe0 - 0xd4];
};

class ActorValueInfo;

// stand-in: ActorValueOwner (the actor value interface of an actor)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(ActorValueInfo* value);     // 08: the current value
    virtual void GetPermanentActorValue();
    virtual void GetBaseActorValue();
    virtual void SetBaseActorValue();
    virtual void ModBaseActorValue();
    virtual void ModActorValue(int32_t modifier, ActorValueInfo* value, float delta);   // 30: changes a modifier
};

// stand-in: the interface at Actor+0x110
class ActorState {
public:
    virtual ~ActorState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual bool DoGetEulerAngles();               // 20: whether the actor is dead
};

// stand-in: the magic effect whose value the kill restores
class EffectSetting {
public:
    uint8_t pad00[0x100];
    ActorValueInfo* m_primaryValue;     // 100
    uint8_t pad108[0x114 - 0x108];
    uint8_t m_flags;                    // 114
};

// stand-in: the race-like data returned by GetBodyPartData
class ActorKillData {
public:
    EffectSetting* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(uint32_t index);   // an effect of this data
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf028();
    virtual void vf030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf190();
    virtual void vf198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf260();
    virtual void vf268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf380();
    virtual void vf388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual bool IsChild();               // 3f0
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf458();
    virtual void vf460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf508();
    virtual void vf510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState(bool arg);       // 828

    uint8_t pad08[0x58 - 0x08];
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void Kill(Actor* killer, float damage, bool sendEvent, bool ragdollInstant);  // kills the actor
    ActorKillData* GetBodyPartData();
    bool IsDeferredKill();
    void DismemberLimbs(HitData& hit, BGSObjectInstance& weapon, uint32_t arg3, bool arg4, bool arg5, bool arg6);   // applies a hit

    ActorValueOwner m_actorValueOwner;  // 58
    uint8_t pad60[0x110 - 0x60];
    ActorState m_actorState;            // 110
    uint8_t pad118[0x130 - 0x118];
    uint32_t m_lifeFlags;               // 130
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
};

extern PlayerCharacter* pPlayer_2;              // the player

// src: string in the executable (console command table: KillActor)
bool Cmd_KillActor_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* pKiller = 0;
    int32_t eLimb = -1;
    int32_t eCauseDeath = -1;
    Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pKiller, &eLimb, &eCauseDeath);
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    if (actor && !actor->m_actorState.DoGetEulerAngles()) {
        if (actor == pPlayer_2 && actor->IsChild())
            eLimb = -1;
        if ((actor->m_lifeFlags & 0x1e0000) == 0xe0000)
            actor->SetLifeState(false);
        actor->Kill(pKiller, 0.0f, true, false);
        ActorKillData* data = actor->GetBodyPartData();
        if (data) {
            EffectSetting* effect = data->BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(BGSBodyPartDefs::LIMB_TORSO);
            if (effect && (effect->m_flags & 8) && (effect->m_flags & 0x40) && !actor->IsDeferredKill()) {
                ActorValueInfo* value = effect->m_primaryValue;
                BGSObjectInstance source;
                source.BGSObjectInstance_ctor_TESForm(0, 0);
                HitData hitData;
                hitData.HitData_ctor();
                actor->m_actorValueOwner.ModActorValue(2, value, actor->m_actorValueOwner.GetActorValue(value));
                hitData.m_flags |= 0x80;
                hitData.m_dealtDamage = 0;
                actor->DismemberLimbs(hitData, source, BGSBodyPartDefs::CAUSE_OF_DEATH_EXPLOSION, false, false, false);
                hitData.HitData_dtor();
                TBO_InstanceData* instanceData = source.m_instanceData;
                if (instanceData && _InterlockedDecrement(&instanceData->m_refCount) == 0)
                    delete instanceData;
            }
        }
    }
    return true;
}
}   // namespace ns_Script_KillActorFunction

// @f4 0x1404f2830  shared/tesforms/gameplay/TESScriptFunctions.cpp:2216
namespace ns_Script_ResurrectActorFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf028(); virtual void vf030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vf190(); virtual void vf198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void vf260(); virtual void vf268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void vf380(); virtual void vf388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf458();
    virtual void vf460(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin();
    virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void vf508(); virtual void vf510(); virtual void GetCurrentBiped();
    virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList();
    virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok();
    virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete();
    virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell();
    virtual void IsDead(); virtual void ProcessInWater(); virtual void ApplyCurrent(); virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl(); virtual void HasKeywordHelper(); virtual void PlayPickUpSound(); virtual void GetHeading();
    virtual void SetAvoidanceDisabled(); virtual void DrawWeaponMagicHands(); virtual void SetPosition(); virtual void KillDying();
    virtual void Resurrect(bool resetInventory, bool attach3D);

    NiAVObject* Get3D();        // the reference's loaded 3D
};

// stand-in: Actor
class Actor : public TESObjectREFR {
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ResurrectActor)
bool Cmd_ResurrectActor_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    int32_t iGetupResurect = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iGetupResurect))
        return false;
    if (actor) {
        const bool has3D = actor->Get3D() != 0;
        actor->Resurrect(true, has3D);
    }
    return true;
}
}   // namespace ns_Script_ResurrectActorFunction

// @f4 0x1404f2910  shared/tesforms/gameplay/TESScriptFunctions.cpp:20784
namespace ns_Script_ResetReferenceFunction {
class Script;
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class Actor;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf028();
    virtual void vf030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf190();
    virtual void vf198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf260();
    virtual void vf268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf380();
    virtual void vf388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D(bool arg1, bool arg2);   // 440
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf458();
    virtual void* vf460();              // 460: the loaded 3D data
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf508();
    virtual void vf510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory(bool arg);       // 588
    virtual void GetCurrent3D();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool arg);       // 600
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition(const NiPoint3* position, bool arg2);   // 650: moves an actor
    virtual void KillDying();
    virtual void Resurrect(bool arg1, bool arg2);   // 660
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState(uint32_t state);     // 828

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    TESWorldSpace* GetWorldSpace();     // the reference's worldspace
    void MoveRefToNewSpace(TESObjectCELL* cell, TESWorldSpace* worldSpace);    // sets the reference's cell
    void SetLocationOnReference(const NiPoint3* position);  // moves the reference
    void MoveToEditorLocation(void* arg1, void* arg2);    // moves the reference to its editor location

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xb8 - 0x1b];
    TESObjectCELL* m_parentCell;        // b8
    uint8_t padc0[0xd0 - 0xc0];
    NiPoint3 m_position;                // d0
};

// stand-in: Actor
class AIProcess;
class Actor : public TESObjectREFR {
public:
    void FadeOut();
    void SetCurrentTarget(TESObjectREFR* target);
    void RecalcLeveledActor(int32_t arg);

    uint8_t pade0[0x300 - 0xe0];
    AIProcess* m_currentProcess;             // 300
};

// stand-in: TES (the loaded world)
class TES {
public:
    bool IsCellLoaded(TESObjectCELL* cell, bool arg2);    // whether a cell is attached
    uint32_t GetCellPriority(TESObjectCELL* cell, bool arg2);
};

// stand-in: the manager at BSTSingletonSDMBase_pinstanceS_ModelLoader
class CellLoadManager {
public:
    void ModelLoader_QueueReference(TESObjectREFR* ref, uint32_t arg2, uint32_t arg3);
};

extern TES* tes_2;                          // the loaded world
extern CellLoadManager* BSTSingletonSDMBase_pinstanceS_ModelLoader;

// src: string in the executable (console command table: ResetReference)
bool Cmd_ResetReference_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* thisObj,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESObjectREFR* target = 0;
    if (thisObj) {
        if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, thisObj, apContainer, apScript, apScriptLocals, &target))
            return false;
        Actor* actor = thisObj->AsActor();
        if (actor) {
            if (target && actor->IsDead(false) && actor->m_currentProcess) {
                if (actor->vf460()) {
                    actor->SetLifeState(5);
                    actor->FadeOut();
                    actor->SetCurrentTarget(target);
                    return true;
                }
                actor->SetPosition(&target->m_position, true);
                TESObjectCELL* cell = target->m_parentCell;
                actor->MoveRefToNewSpace(cell, target->GetWorldSpace());
                actor->Resurrect(true, true);
                return true;
            }
            actor->RecalcLeveledActor(-1);
            if (actor->vf460())
                actor->Set3D(false, true);
            actor->Resurrect(false, false);
        }
        thisObj->ResetInventory(false);
        if (target)
            thisObj->SetLocationOnReference(&target->m_position);
        else
            thisObj->MoveToEditorLocation(0, 0);
        TESObjectCELL* cell = thisObj->m_parentCell;
        if (cell) {
            if (thisObj->vf460() && !tes_2->IsCellLoaded(cell, false)) {
                thisObj->Set3D(false, true);
                return true;
            }
            if (!thisObj->vf460() && tes_2->IsCellLoaded(cell, false)) {
                CellLoadManager* manager = BSTSingletonSDMBase_pinstanceS_ModelLoader;
                manager->ModelLoader_QueueReference(thisObj, tes_2->GetCellPriority(cell, false), 0);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_ResetReferenceFunction

// @f4 0x1404f2b90  shared/tesforms/gameplay/TESScriptFunctions.cpp:2057
namespace ns_Script_ForceActorValueFunction {
class Script;

// stand-in: ActorValueInfo (TESForm virtuals up to the editor id; only the fields used here)
class ActorValueInfo {
public:
    virtual ~ActorValueInfo();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf28(); virtual void vf30(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf190(); virtual void vf198(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();          // 1d0

    bool IsEnumeration() const { return (m_avFlags >> 2) & 1; }
    bool IsScriptLocked() const { return (m_avFlags >> 3) & 1; }

    uint8_t pad08[0x16c - 0x08];
    uint32_t m_avFlags;                 // 16c (bit 2: takes one of a fixed set of whole values, bit 3: not for scripts)
    uint8_t pad170[0x178 - 0x170];
    uint32_t m_numEnumValues;           // 178
};

// stand-in: ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);            // 08
    virtual float GetPermanentActorValue(const ActorValueInfo& info);   // 10
    virtual float GetBaseActorValue(const ActorValueInfo& info);        // 18
    virtual void SetBaseActorValue(); virtual void ModBaseActorValue();
    virtual void ModActorValue(uint32_t modifier, const ActorValueInfo& info, float delta);   // 30
    virtual void GetModifier();
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);   // 40
    virtual void SetActorValue(const ActorValueInfo& info, float value);   // 48
};

// stand-in: TESObjectREFR (only its actor value owner is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0x58];
    ActorValueOwner m_actorValueOwner;  // 58
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ForceValue)
bool Cmd_ForceValue_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    ActorValueInfo* pinfo = 0;
    float fvalue = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pinfo, &fvalue))
        return false;

    if (apRefObject && pinfo) {
        if (!pinfo->IsScriptLocked()) {
            float current = apRefObject->m_actorValueOwner.GetActorValue(*pinfo);
            apRefObject->m_actorValueOwner.ModActorValue(0, *pinfo, fvalue - current);
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("Actor Value '%s' cannot be modified in scripts or the console.", pinfo->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_ForceActorValueFunction

// @f4 0x1404f2ca0  shared/tesforms/gameplay/TESScriptFunctions.cpp:17037
// Always true (a trivial override).
bool Script_RadioShutOffFunction()
{
    return true;
}

// @f4 0x1404f2cb0  shared/tesforms/gameplay/TESScriptFunctions.cpp:17050
namespace ns_Script_IsGoreDisabledFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_IsGoreDisabledConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_IsGoreDisabledFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsGoreDisabledConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsGoreDisabledFunction

// @f4 0x1404f2cf0  shared/tesforms/gameplay/TESScriptFunctions.cpp:17062
namespace ns_Script_GetActorsInHighFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetActorsInHighConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetActorsInHighFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetActorsInHighConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetActorsInHighFunction

// @f4 0x1404f2d30  shared/tesforms/gameplay/TESScriptFunctions.cpp:17073
namespace ns_Script_GetFullyEnabledActorsInHighFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetFullyEnabledActorsInHighConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetFullyEnabledActorsInHighFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetFullyEnabledActorsInHighConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetFullyEnabledActorsInHighFunction

// @f4 0x1404f2d70  shared/tesforms/gameplay/TESScriptFunctions.cpp:17084
namespace ns_Script_GetActorStaggerDirectionFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetActorStaggerDirectionConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetActorStaggerDirectionFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetActorStaggerDirectionConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetActorStaggerDirectionFunction

// @f4 0x1404f2db0  shared/tesforms/gameplay/TESScriptFunctions.cpp:17095
namespace ns_Script_GetActorStaggerMagnitudeFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetActorStaggerMagnitudeConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetActorStaggerMagnitudeFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetActorStaggerMagnitudeConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetActorStaggerMagnitudeFunction

// @f4 0x1404f2df0  shared/tesforms/gameplay/TESScriptFunctions.cpp:17106
namespace ns_Script_WornCoversBipedSlotFunction {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;


ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* context, ObjectReference* subject);
bool Script_ParseParameters(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ObjectReference** references, uint32_t* selector);
bool Script_WornCoversBipedSlotConditionFunction(ConditionCheckParams* context, const void* selector,
    const void* conditionData, float* result);

bool Script_WornCoversBipedSlotFunction(const ConditionParameters* apParameters, const uint8_t* apCompiledParams,
    ObjectReference* apRefObject, ConditionSource* apContainer, ConditionState* apScript,
    ObjectReference** apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    uint32_t uislot = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uislot))
        return false;

    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    const void* parsedSelector = reinterpret_cast<const void*>(static_cast<uintptr_t>(uislot));
    return Script_WornCoversBipedSlotConditionFunction(&kdata, parsedSelector, 0, &afReturnValue);
}
}   // namespace ns_Script_WornCoversBipedSlotFunction

// @f4 0x1404f2e80  shared/tesforms/gameplay/TESScriptFunctions.cpp:17127
namespace ns_Script_GetInventoryValueFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetInventoryValueConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetInventoryValueFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetInventoryValueConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetInventoryValueFunction

// @f4 0x1404f2ec0  shared/tesforms/gameplay/TESScriptFunctions.cpp:10117
namespace ns_Script_SetEssentialFunction {


// stand-in: TESNPC (only the actor base data is used here)
class TESNPC {
public:
    uint8_t pad00[0x68];
    TESActorBaseData m_actorData;       // 68
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetEssential)
bool Cmd_SetEssential_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result, uint32_t& auiOffset)
{
    result = 0;
    TESNPC* pactorbase = 0;
    int32_t essential = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pactorbase,
            &essential))
        return false;
    if (pactorbase) {
        const bool isEssential = essential > 0;
        TESActorBaseData* data = &pactorbase->m_actorData;
        if (isEssential)
            data->SetFlagBit(0x800, false, true);
        data->SetFlagBit(2, isEssential, true);
    }
    return true;
}
}   // namespace ns_Script_SetEssentialFunction

// @f4 0x1404f2f90  shared/tesforms/gameplay/TESScriptFunctions.cpp:2866
namespace ns_Script_RotateFunction {



// stand-in: NiAVObject (only the local rotation is used here)
class NiAVObject {
public:
    uint8_t pad00[0x30];
    NiMatrix3 m_localRotate;            // 30
};

// stand-in: TESObjectREFR (virtuals up to the 3D getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf028(); virtual void vf030(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf190(); virtual void vf198(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void vf260();
    virtual void vf268(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene();
    virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight();
    virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void vf380();
    virtual void vf388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok();
    virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D();
    virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf458();
    virtual NiAVObject* GetCurrent3D(); // 460

    void SetAngleOnReferenceX(float angle);    // sets the X angle
    void SetAngleOnReferenceY(float angle);    // sets the Y angle
    void SetAngleOnReferenceZ(float angle);    // sets the Z angle
    NiMatrix3 GetOrientation();          // the rotation matrix of the angles

    uint8_t pad08[0xc0 - 0x08];
    NiPoint3 m_angle;                   // c0
};

extern float DEG_TO_RAD_TESScriptFunctions;             // radians per degree
extern float appTimer_fDelta;             // the seconds the last frame took
extern float DEG_360_TESScriptFunctions;             // 2 pi

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Rotate)
bool Cmd_Rotate_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char cAxis;
    int32_t iSpeed = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis, &iSpeed))
        return false;
    if (apRefObject) {
        NiAVObject* obj = apRefObject->GetCurrent3D();
        if (obj) {
            float angle = 0.0f;
            switch (cAxis) {
            case 'X': angle = apRefObject->m_angle.x; break;
            case 'Y': angle = apRefObject->m_angle.y; break;
            case 'Z': angle = apRefObject->m_angle.z; break;
            }
            angle += iSpeed * DEG_TO_RAD_TESScriptFunctions * appTimer_fDelta;
            while (angle >= DEG_360_TESScriptFunctions)
                angle -= DEG_360_TESScriptFunctions;
            while (!(angle >= 0.0f))
                angle += DEG_360_TESScriptFunctions;
            switch (cAxis) {
            case 'X': apRefObject->SetAngleOnReferenceX(angle); break;
            case 'Y': apRefObject->SetAngleOnReferenceY(angle); break;
            case 'Z': apRefObject->SetAngleOnReferenceZ(angle); break;
            }
            obj->m_localRotate = apRefObject->GetOrientation();
        }
    }
    return true;
}
}   // namespace ns_Script_RotateFunction

// @f4 0x1404f3160  shared/tesforms/gameplay/TESScriptFunctions.cpp:2945
namespace ns_Script_GetPosFunction {
struct ConditionCheckParams {
    unsigned char data[0x68];
};

bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, char* out);
unsigned char* InitializeFieldsFromArgumentAt0And8And10And18And20And28And30And64And38And40And48And50And58And60(unsigned char* fields, unsigned long long arg);
bool Cmd_GetPos_Eval(ConditionCheckParams& params, int axis, void* unused, float& result);

bool Script_GetPosFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue, void* auiOffset)
{
    char cAxis;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis))
        return false;
    ConditionCheckParams kdata;
    InitializeFieldsFromArgumentAt0And8And10And18And20And28And30And64And38And40And48And50And58And60(kdata.data, (unsigned long long)apRefObject);
    int64_t a = cAxis;
    return Cmd_GetPos_Eval(kdata, (int)a, 0, afReturnValue);
}
}   // namespace ns_Script_GetPosFunction

// @f4 0x1404f31f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:2969
namespace ns_Script_SetPosFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the task queue the main thread runs
class TaskQueueInterface {
public:
    void TaskQueueInterface_QueueScriptFunctionCall(uint32_t type, ...);     // queues a task
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPos)
bool Cmd_SetPos_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char cAxis;
    float fPos = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis, &fPos))
        return false;
    TaskQueueInterface_pInstance->TaskQueueInterface_QueueScriptFunctionCall(0x1007, apRefObject, (int32_t)cAxis, fPos);
    return true;
}
}   // namespace ns_Script_SetPosFunction

// @f4 0x1404f3290  shared/tesforms/gameplay/TESScriptFunctions.cpp:3002
namespace ns_Script_ModPosFunction {
struct ScriptParameters;
struct ReferenceCommandQueue;

struct Position
{
    float x;
    float y;
    float z;
};

struct TESObjectREFR
{
    const Position& GetPosition() const
    {
        return *reinterpret_cast<const Position*>(reinterpret_cast<const uint8_t*>(this) + 0xd0);
    }
};

extern ReferenceCommandQueue* TaskQueueInterface_pInstance;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode,
    uint32_t* offset, TESObjectREFR* subject, TESObjectREFR* container, Script* script,
    ScriptLocals* locals, ...);
void TaskQueueInterface_QueueScriptFunctionCall(ReferenceCommandQueue* queue, uint32_t command, TESObjectREFR* subject, ...);

bool Script_ModPosFunction(const ScriptParameters* apParameters, const uint8_t* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char cAxis;
    float fPos = 0.0f;
    const bool parsed = Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer,
        apScript, apScriptLocals, &cAxis, &fPos);
    if (!parsed)
        return parsed;

    if (apRefObject)
    {
        switch (cAxis)
        {
        case 'X':
            fPos += apRefObject->GetPosition().x;
            break;
        case 'Y':
            fPos += apRefObject->GetPosition().y;
            break;
        case 'Z':
            fPos += apRefObject->GetPosition().z;
            break;
        }
    }
    const uint32_t setPosition = 0x1007;
    TaskQueueInterface_QueueScriptFunctionCall(TaskQueueInterface_pInstance, setPosition, apRefObject, cAxis, fPos);
    return true;
}
}   // namespace ns_Script_ModPosFunction

// @f4 0x1404f3380  shared/tesforms/gameplay/TESScriptFunctions.cpp:3088
namespace ns_Script_GetStartingPosFunction {
class Script;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetStartingPosConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetStartingPos)

// src: string in the executable (console command table: GetStartingPos)
bool Cmd_GetStartingPos_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char cAxis;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis))
        return false;
    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return Script_GetStartingPosConditionFunction(kdata, (void*)(intptr_t)cAxis, 0, afReturnValue);
}
}   // namespace ns_Script_GetStartingPosFunction

// @f4 0x1404f3410  shared/tesforms/gameplay/TESScriptFunctions.cpp:3112
namespace ns_Script_GetAngleFunction {
class Script;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetAngleConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetAngle)

// src: string in the executable (console command table: GetAngle)
bool Cmd_GetAngle_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char cAxis;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis))
        return false;
    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return Script_GetAngleConditionFunction(kdata, (void*)(intptr_t)cAxis, 0, afReturnValue);
}
}   // namespace ns_Script_GetAngleFunction

// @f4 0x1404f34a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:3140
namespace ns_Script_GetRelativeAngleFunction {
// Reads a script command's arguments into the variables whose addresses follow.
bool Script_ParseParameters(void* paramInfo, void* scriptData, uint32_t* opcodeOffset, void* thisObject, void* containingObject,
                   void* script, void* locals, ...);

// The helper object a command builds on the target reference to do its work.
struct CommandHelper {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

void ConditionCheckParams_ctor_TESObjectREFR(CommandHelper* helper, void* thisObject);
bool Script_GetRelativeAngleConditionFunction(CommandHelper* helper, void* form, int64_t option, double* result);

// Script command: reads a form and a one-character option, then runs the helper on the target reference with them.
// Returns true when the arguments could not be read.
bool Script_GetRelativeAngleFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript,
                   void* apScriptLocals, double* arfReturnValue, uint32_t* aruiOffset)
{
    void* ptargRef = 0;
    char caxis;
    if (Script_ParseParameters(apParameters, apCompiledParams, aruiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ptargRef,
                      &caxis)) {
        CommandHelper kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetRelativeAngleConditionFunction(&kdata, ptargRef, caxis, arfReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetRelativeAngleFunction

// @f4 0x1404f3540  shared/tesforms/gameplay/TESScriptFunctions.cpp:3162
namespace ns_Script_GetStartingAngleFunction {

// Reference state captured for an angle query.
class TESQuest;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
                   TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);
ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* query, TESObjectREFR* reference);
bool Script_GetStartingAngleConditionFunction(ConditionCheckParams* query, int64_t axis, void* unused, float* result);

// Reads an axis letter and returns the reference's starting angle around that axis.
// src: STRING "GetStartingAngle" (the command's name in its script function entry)
bool Cmd_GetStartingAngle_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                  TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                                  uint32_t& auiOffset)
{
    char cAxis;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis))
        return false;
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetStartingAngleConditionFunction(&kdata, cAxis, 0, &afReturnValue);
}
}   // namespace ns_Script_GetStartingAngleFunction

// @f4 0x1404f35d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:3186
namespace ns_Script_SetAngleFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the task queue the main thread runs
class TaskQueueInterface {
public:
    void TaskQueueInterface_QueueScriptFunctionCall(uint32_t type, ...);     // queues a task
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetAngle)
bool Cmd_SetAngle_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char cAxis;
    float fDegrees = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis, &fDegrees))
        return false;
    TaskQueueInterface_pInstance->TaskQueueInterface_QueueScriptFunctionCall(0x1009, apRefObject, (int32_t)cAxis, fDegrees);
    return true;
}
}   // namespace ns_Script_SetAngleFunction

// @f4 0x1404f3670  shared/tesforms/gameplay/TESScriptFunctions.cpp:3256
namespace ns_Script_ModAngleFunction {
// Script command: parses the axis argument and, for a reference, reports the reference's rotation about that axis
// in degrees.

struct OBJ_REFR
{
	float Angle_x;  // 00
	float Angle_y;  // 04
	float Angle_z;  // 08
};

class TESObjectREFR
{
public:
	uint64_t unk000;  // 000
	uint64_t SourceFiles_pArray;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t pSinksA_pBuffer;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t pPendingRegistersA_pBuffer;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t pPendingUnregistersA_pBuffer;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t pParentCell;  // 0B8
	OBJ_REFR angle;  // C0
};

bool Script_ParseParameters(const void* a_paramInfo, const void* a_scriptData, uint32_t& a_opcodeOffset, TESObjectREFR* a_ref,
	TESObjectREFR* a_container, void* a_script, void* a_locals, ...);
void TaskQueueInterface_QueueScriptFunctionCall(void* a_log, uint32_t a_messageID, TESObjectREFR* a_ref, ...);

extern void* TaskQueueInterface_pInstance;
extern const float RAD_TO_DEG_TESScriptFunctions;

bool Script_ModAngleFunction(const SCRIPT_PARAMETER* apParameters, const void* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
	Script* apScript, ScriptLocals* apScriptLocals, double& afReturnValue, uint32_t& auiOffset)
{
	char caxis;
	float fdegrees = 0.0f;
	if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &caxis,
			&fdegrees))
		return false;
	if (apRefObject) {
		switch (caxis) {
		case 'X':
			fdegrees += apRefObject->angle.Angle_x * RAD_TO_DEG_TESScriptFunctions;
			break;
		case 'Y':
			fdegrees += apRefObject->angle.Angle_y * RAD_TO_DEG_TESScriptFunctions;
			break;
		case 'Z':
			fdegrees += apRefObject->angle.Angle_z * RAD_TO_DEG_TESScriptFunctions;
			break;
		}
		TaskQueueInterface_QueueScriptFunctionCall(TaskQueueInterface_pInstance, 0x1009, apRefObject, caxis, fdegrees);
	}
	return true;
}
}   // namespace ns_Script_ModAngleFunction

// @f4 0x1404f3760  shared/tesforms/gameplay/TESScriptFunctions.cpp:3292
#pragma push_macro("FOUR_SLOTS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma push_macro("SIXTEEN_SLOTS")
#define NIPOINT4_SPECIAL_MEMBERS
namespace DirectX {
void XMScalarSinCos(float *, float *, float);
}
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;
extern const __m128 DirectX_g_XMNegateY, DirectX_g_XMNegateZ, DirectX_g_XMNegateX;

namespace RotationMatrix {
static inline NiMatrix3 X(float angle) {
  float sinAngle, cosAngle;
  DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
  NiMatrix3 rotation;
  const __m128 row = _mm_shuffle_ps(_mm_set_ss(cosAngle), _mm_set_ss(sinAngle), 0xc3);
  _mm_store_ps(rotation.m_pEntry[1].m_pt, row);
  _mm_store_ps(rotation.m_pEntry[2].m_pt,
               _mm_mul_ps(_mm_shuffle_ps(row, row, 0xd8), DirectX_g_XMNegateY));
  _mm_store_ps(rotation.m_pEntry[0].m_pt, DirectX_g_XMIdentityR0);
  return rotation;
}
static inline NiMatrix3 Y(float angle) {
  float sinAngle, cosAngle;
  DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
  NiMatrix3 rotation;
  const __m128 row = _mm_shuffle_ps(_mm_set_ss(sinAngle), _mm_set_ss(cosAngle), 0xcc);
  _mm_store_ps(rotation.m_pEntry[2].m_pt, row);
  _mm_store_ps(rotation.m_pEntry[0].m_pt,
               _mm_mul_ps(_mm_shuffle_ps(row, row, 0xc6), DirectX_g_XMNegateZ));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, DirectX_g_XMIdentityR1);
  return rotation;
}
static inline NiMatrix3 Z(float angle) {
  float sinAngle, cosAngle;
  DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
  NiMatrix3 rotation;
  const __m128 row = _mm_unpacklo_ps(_mm_set_ss(cosAngle), _mm_set_ss(sinAngle));
  _mm_store_ps(rotation.m_pEntry[0].m_pt, row);
  _mm_store_ps(rotation.m_pEntry[1].m_pt,
               _mm_mul_ps(_mm_shuffle_ps(row, row, 0xe1), DirectX_g_XMNegateX));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, DirectX_g_XMIdentityR2);
  return rotation;
}
}
static inline NiMatrix3 multiply(const NiMatrix3 &lhs, const NiMatrix3 &rhs) {
  NiMatrix3 result;
  __m128 x = _mm_load_ps(lhs.m_pEntry[0].m_pt);
  __m128 y = _mm_load_ps(lhs.m_pEntry[1].m_pt);
  __m128 a = _mm_load_ps(rhs.m_pEntry[0].m_pt);
  __m128 b = _mm_load_ps(rhs.m_pEntry[1].m_pt);
  __m128 z = _mm_load_ps(lhs.m_pEntry[2].m_pt);
  __m128 columns[3];
  __m128 xWeights[3];
  xWeights[0] = _mm_shuffle_ps(a, a, 0);
  columns[0] = _mm_mul_ps(_mm_shuffle_ps(a, a, 85), y);
  columns[0] = _mm_add_ps(_mm_mul_ps(xWeights[0], x), columns[0]);
  columns[0] = _mm_add_ps(columns[0], _mm_mul_ps(_mm_shuffle_ps(a, a, 170), z));
  __m128 c = _mm_load_ps(rhs.m_pEntry[2].m_pt);
  xWeights[1] = _mm_shuffle_ps(b, b, 0);
  columns[1] = _mm_mul_ps(_mm_shuffle_ps(b, b, 85), y);
  columns[1] = _mm_add_ps(columns[1], _mm_mul_ps(xWeights[1], x));
  columns[1] = _mm_add_ps(columns[1], _mm_mul_ps(_mm_shuffle_ps(b, b, 170), z));
  xWeights[2] = _mm_shuffle_ps(c, c, 0);
  columns[2] = _mm_mul_ps(_mm_shuffle_ps(c, c, 85), y);
  columns[2] = _mm_add_ps(columns[2], _mm_mul_ps(xWeights[2], x));
  columns[2] = _mm_add_ps(columns[2], _mm_mul_ps(_mm_shuffle_ps(c, c, 170), z));
  _mm_store_ps(result.m_pEntry[0].m_pt, columns[0]);
  _mm_store_ps(result.m_pEntry[1].m_pt, columns[1]);
  _mm_store_ps(result.m_pEntry[2].m_pt, columns[2]);
  return result;
}

// These four calls share the primary reference vtable. The point getters return
// their results in caller storage, and the scene getter returns a pointer.
class ReferenceScene {
public:
#define FOUR_SLOTS(name) virtual void name##a(); virtual void name##b(); virtual void name##c(); virtual void name##d();
#define SIXTEEN_SLOTS(name) FOUR_SLOTS(name##a) FOUR_SLOTS(name##b) FOUR_SLOTS(name##c) FOUR_SLOTS(name##d)
    SIXTEEN_SLOTS(formA) SIXTEEN_SLOTS(formB) SIXTEEN_SLOTS(formC) SIXTEEN_SLOTS(formD)
    SIXTEEN_SLOTS(refA) SIXTEEN_SLOTS(refB) FOUR_SLOTS(refC) FOUR_SLOTS(refD)
    virtual void ReferenceMethod();
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    SIXTEEN_SLOTS(sceneA) SIXTEEN_SLOTS(sceneB)
    virtual NiAVObject* Get3D() const;
#undef SIXTEEN_SLOTS
#undef FOUR_SLOTS
};
extern const NiMatrix3 NiMatrix3_IDENTITY;

// src: PC_PDB_2019 0x1404f3760
bool Script::SetAtStartFunction(const SCRIPT_PARAMETER *apParameters,
                                const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned &auiOffset) {
  if (apRefObject) {
    ReferenceScene *ref = reinterpret_cast<ReferenceScene *>(apRefObject);
    NiAVObject *object = ref->Get3D();
    if (object) {
      NiMatrix3 rotMatrix;
      rotMatrix = NiMatrix3_IDENTITY;
      ref->SetStartingPosition(NiPoint3::ZERO);

      rotMatrix = multiply(RotationMatrix::X(-ref->GetStartingAngle().x), rotMatrix);
      rotMatrix = multiply(RotationMatrix::Y(-ref->GetStartingAngle().y), rotMatrix);
      rotMatrix = multiply(RotationMatrix::Z(-ref->GetStartingAngle().z), rotMatrix);
      object->m_kLocal.m_Translate = ref->GetStartingLocation();
      object->m_kLocal.m_Rotate = rotMatrix;
    }
  }
  return true;
}
#pragma pop_macro("FOUR_SLOTS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma pop_macro("SIXTEEN_SLOTS")

// @f4 0x1404f3c30  shared/tesforms/gameplay/TESScriptFunctions.cpp:3037
namespace ns_Script_SetPosBase {
class NiAVObject {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    NiPoint3 translate60;
};

struct NiUpdateData {
    float fTime;
    uint64_t pCamera;
    uint64_t unk10;
    uint32_t FadeNodeDepth;
};

class TESObjectREFR {
public:
    virtual void vfunc000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vfunc005();
    virtual void vfunc006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vfunc050();
    virtual void vfunc051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vfunc076();
    virtual void vfunc077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vfunc112();
    virtual void vfunc113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vfunc139();
    virtual NiAVObject* Get3D();

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    NiPoint3 posD0;
};



void TESObjectREFR_SetLocationOnReference(TESObjectREFR* ref, const NiPoint3* pos);
bhkCharacterController* Actor_GetCharController(Actor* actor);
uint32_t hknpCharacterContext_getState(const hknpCharacterContext* context);
void bhkCharacterController_SetPosition_NiPoint3(bhkCharacterController* controller, const NiPoint3* pos);
void bhkNPCollisionObject_ResetSim(NiAVObject* node, bool flag);
void NiAVObject_Update(NiAVObject* node, NiUpdateData* data);

void Script_SetPosBase(TESObjectREFR* apRefObject, char acAxis, float afValue)
{
    if (apRefObject) {
        NiPoint3 pos = apRefObject->posD0;
        switch (acAxis) {
        case 'X':
            pos.x = afValue;
            break;
        case 'Y':
            pos.y = afValue;
            break;
        case 'Z':
            pos.z = afValue;
            break;
        }

        TESObjectREFR_SetLocationOnReference(apRefObject, &pos);

        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor) {
            bhkCharacterController* controller = Actor_GetCharController(actor);
            if (controller) {
                if (hknpCharacterContext_getState(&controller->Context) != 4)
                    bhkCharacterController_SetPosition_NiPoint3(controller, &pos);
            }
        }

        NiAVObject* node = apRefObject->Get3D();
        if (node) {
            node->translate60 = pos;
            bhkNPCollisionObject_ResetSim(node, true);
            NiUpdateData UpdateData;
            UpdateData.fTime = 0.0f;
            UpdateData.pCamera = 0;
            UpdateData.unk10 = 0;
            UpdateData.FadeNodeDepth = 0;
            NiAVObject_Update(node, &UpdateData);
        }
    }
}
}   // namespace ns_Script_SetPosBase

// @f4 0x1404f3d70  shared/tesforms/gameplay/TESScriptFunctions.cpp:3210
namespace ns_Script_SetAngleBase {


// Parameters of a scene graph update.
struct NiUpdateData {
    NiUpdateData() : fTime(0.0f), pCamera(0), pCuller(0), uiFlags(0) {}

    float fTime;
    NiCamera* pCamera;
    void* pCuller;
    uint32_t uiFlags;
};

class NiAVObject {
public:
    void NiAVObject_Update(NiUpdateData& arData);  // Update

    uint8_t objectData[0x30];
    NiMatrix3 localRotate;
};

class bhkNPCollisionObject {
public:
    static void ResetSim(NiAVObject* apObject, bool abRecursive);
};

class TESObjectREFR;

// The reference's virtual function table (only the slot used here is named).
struct TESObjectREFRVTable {
    void* earlierEntries[140];
    NiAVObject* (*Get3D)(const TESObjectREFR* apThis);
};

class TESObjectREFR {
public:
    NiAVObject* Get3D() const { return vtable->Get3D(this); }
    void SetAngleOnReferenceX(float afAngle);
    void SetAngleOnReferenceY(float afAngle);
    void SetAngleOnReferenceZ(float afAngle);
    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;

    TESObjectREFRVTable* vtable;
};

class Script {
public:
    static void SetAngleBase(TESObjectREFR* apRefObject, char acAxis, float afValue);
};

// Degrees to radians.
extern const float DEG_TO_RAD_TESScriptFunctions;

// Sets one rotation angle of a reference (given in degrees) and moves its loaded 3D to match.  src: PC_PDB_2019 0x1404f3d70
void Script::SetAngleBase(TESObjectREFR* apRefObject, char acAxis, float afValue)
{
    if (!apRefObject)
        return;
    float fAngle = afValue * DEG_TO_RAD_TESScriptFunctions;
    switch (acAxis) {
    case 'X':
        apRefObject->SetAngleOnReferenceX(fAngle);
        break;
    case 'Y':
        apRefObject->SetAngleOnReferenceY(fAngle);
        break;
    case 'Z':
        apRefObject->SetAngleOnReferenceZ(fAngle);
        break;
    }
    NiAVObject* p3D = apRefObject->Get3D();
    if (p3D) {
        NiMatrix3 rot;
        p3D->localRotate = apRefObject->GetOrientation(rot);
        bhkNPCollisionObject::ResetSim(p3D, true);
        NiUpdateData UpdateData;
        p3D->NiAVObject_Update(UpdateData);
    }
}
}   // namespace ns_Script_SetAngleBase

// @f4 0x1404f3e90  shared/tesforms/gameplay/TESScriptFunctions.cpp:3722
// Prepares the object for its virtual call.  src: reasoned name
extern "C" void TESObjectREFR_SetScale(void* aSelf);

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0x148];
    void (*m_pfn148)(void* aSelf, bool aFlag);  // 0x148
};

// The object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;  // 0x00
};

// Prepares the object and notifies it.
// src: reasoned name
void Script_SetScaleBase(Self* self)
{
    if (self == NULL)
        return;

    TESObjectREFR_SetScale(self);
    self->m_pVtbl->m_pfn148(self, true);
}

// @f4 0x1404f3ec0  shared/tesforms/gameplay/TESScriptFunctions.cpp:13432
// The effect's vtable; slot 140 is at +0x460.  src: reasoned name
struct EffectVtbl {
    void* m_pad000[0x460 / 8];
    void* (*GetResult)(void* pSelf, float value);   // +0x460
};

// The effect object.  src: reasoned name
struct Effect {
    EffectVtbl* m_pVTable;   // +0x00
};

// The callback sink.  src: traced callee
extern "C" void bhkWorld_DoObjects(void* a1, void* a2, void* a3);

// The callback function.  src: traced function
extern "C" void SetRBMass();

// The parameter block passed to the callback.  src: reasoned name
struct Params {
    uint64_t m_uField00;   // +0x00
    uint32_t m_uField08;   // +0x08
    uint8_t m_pad00c[4];
    float m_fField10;      // +0x10
    uint8_t m_pad014[0x24];
    uint8_t m_ucField38;   // +0x38
};

// Applies the effect through the callback.  src: reasoned name
void Script_SetRigidBodyMassBase(Effect* self, float value)
{
    Params params;
    params.m_fField10 = value;
    params.m_uField00 = 0;
    params.m_uField08 = 0xb;
    params.m_ucField38 = 1;

    void* result = self->m_pVTable->GetResult(self, value);
    bhkWorld_DoObjects(result, &params, SetRBMass);
}

// @f4 0x1404f3f10  shared/tesforms/gameplay/TESScriptFunctions.cpp:13808
void TESObjectREFR_DamageObject(void*, void*, unsigned char);

void Script_DamageObjectBase(void* apArg1, void* apArg2)
{
    TESObjectREFR_DamageObject(apArg1, apArg2, 1);
}

// @f4 0x1404f3f20  shared/tesforms/gameplay/TESScriptFunctions.cpp:3342
namespace ns_Script_GetCurrentTimeFunction {
struct Localm78;

struct Localm78
{
	char pad00[0x68];
};

void ConditionCheckParams_ctor_TESCondition(void*);
void Script_GetCurrentTimeConditionFunction(void*, unsigned int, unsigned int, unsigned __int64);

void Script_GetCurrentTimeFunction(void*, void*, void*, void*, void*, void*, unsigned __int64 afReturnValue)
{
	Localm78 kdata;
	ConditionCheckParams_ctor_TESCondition(&kdata);
	Script_GetCurrentTimeConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetCurrentTimeFunction

// @f4 0x1404f3f60  shared/tesforms/gameplay/TESScriptFunctions.cpp:3358
namespace ns_Script_GetSecondsPassedFunction {
// Initialises the scratch record.  src: reasoned name
extern "C" void* ConditionCheckParams_ctor_TESCondition(void* aRecord);

// Fills the scratch record and reports the result.  src: reasoned name
extern "C" void Script_GetSecondsPassedConditionFunction(void* aRecord, void* a2, void* a3, void* a4);

// The scratch record.  src: reasoned name
struct Scratch
{
    char m_auData[0x70];
};

// Builds the scratch record and reports it.
// src: reasoned name
void Script_GetSecondsPassedFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    Scratch kdata;
    ConditionCheckParams_ctor_TESCondition(&kdata);
    Script_GetSecondsPassedConditionFunction(&kdata, apScript, 0, afReturnValue);
}
}   // namespace ns_Script_GetSecondsPassedFunction

// @f4 0x1404f3fa0  shared/tesforms/gameplay/TESScriptFunctions.cpp:3374
namespace ns_Script_PlayGroupFunction {

class BSFixedString {
public:
  BSFixedString(const char *apString) throw();
  ~BSFixedString() throw();
  const char *QString() const throw();
  const char *pString;
};

class NiControllerSequence {
  struct Methods {
    void *methods[40];
    void (*Deactivate)(NiControllerSequence *, float, bool) throw();
  } *methods;

public:
  bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime,
                NiControllerSequence *pkTimeSyncSeq, bool bTransition) throw();
  void Deactivate(float fEaseOutTime, bool bTransition) throw() {
    methods->Deactivate(this, fEaseOutTime, bTransition);
  }
  char pad08[8];
  BSFixedString name;
  char pad18[0x54];
  float fOffset;
};

class NiControllerManager {
public:
  static NiControllerManager *GetNiControllerManager(const NiObjectNET *apObject) throw();
  char pad00[0x10];
  unsigned short usFlags;
  char pad12[0x3e];
  NiControllerSequence **ppSequences;
  unsigned short usSequenceCapacity;
  unsigned short usSequenceCount;
};
extern NiControllerSequence *NiControllerManager_GetSequenceByName(NiControllerManager *self,
                                           const BSFixedString &kName) throw();

class TESObjectREFR {
  struct Methods {
    void *slots00[13];
    bool (*AddChange)(TESObjectREFR *, unsigned int) throw();
    void *slots0e[27];
    void (*SetAltered)(TESObjectREFR *, bool) throw();
    void *slots2a[98];
    NiAVObject *(*Get3D)(const TESObjectREFR *) throw();
  } *methods;

public:
  bool AddChange(unsigned int auiChangeFlags) throw() { return methods->AddChange(this, auiChangeFlags); }
  void SetAltered(bool abAltered) throw() { methods->SetAltered(this, abAltered); }
  NiAVObject *Get3D() const throw() { return methods->Get3D(this); }
};

extern const char *animGroupInfo[];

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &,
                              TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *,
                              ...) throw();
  static bool PlayGroupFunction(const SCRIPT_PARAMETER *apParameters,
                                const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x1404f3fa0
bool Script::PlayGroupFunction(const SCRIPT_PARAMETER *apParameters,
                               const char *apCompiledParams, TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript,
                               ScriptLocals *apScriptLocals, float &afReturnValue,
                               unsigned int &auiOffset) {
  int eAnimGroup;
  int iFlags = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                       apScript, apScriptLocals, &eAnimGroup, &iFlags))
    return false;
  if (apRefObject) {
    apRefObject->AddChange(0x10000000);
    if (eAnimGroup != ANIM_GROUP_NONE) {
      NiAVObject *p3D = apRefObject->Get3D();
      if (p3D) {
        NiControllerManager *pManager = NiControllerManager::GetNiControllerManager(
            p3D);
        if (pManager) {
          NiControllerSequence *pSequence =
              NiControllerManager_GetSequenceByName(pManager, BSFixedString(animGroupInfo[eAnimGroup]));
          if (pSequence) {
            for (unsigned int i = 0; i < pManager->usSequenceCount; ++i) {
              NiControllerSequence *pOther = pManager->ppSequences[i];
              if (_stricmp(pOther->name.QString(), animGroupInfo[0]))
                pOther->Deactivate(0.0f, false);
            }
            if (iFlags)
              pSequence->Activate(0, true, 1.0f, iFlags * 0.1f, 0, false);
            else
              pSequence->Activate(0, false, 1.0f, 0.0f, 0, false);
            pSequence->fOffset = -FLT_MAX;
            pManager->usFlags |= 8;
          }
        }
      }
    }
    apRefObject->SetAltered(true);
  }
  return true;
}
}   // namespace ns_Script_PlayGroupFunction

// @f4 0x1404f41a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:3453
namespace ns_Script_LoopGroupFunction {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

class TESIdleForm;

// src: string in the executable (console command table: LoopGroup)
bool Cmd_LoopGroup_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESIdleForm* eAnimGroup;
    uint32_t iLoops = 0;
    uint32_t iFlags = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &eAnimGroup, &iLoops, &iFlags))
        return false;
    return true;
}
}   // namespace ns_Script_LoopGroupFunction

// @f4 0x1404f4210  shared/tesforms/gameplay/TESScriptFunctions.cpp:3528
// Always true (a trivial override).
bool Script_SkipAnimFunction()
{
    return true;
}

// @f4 0x1404f4220  shared/tesforms/gameplay/TESScriptFunctions.cpp:3542
namespace ns_Script_StartCombatFunction {
class Script;
class TESObjectREFR;
class Actor;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

void* AllocateDefaultAlignedBytes(size_t size);

class CombatController;

// stand-in: the combat package a forced combat start pushes (0x38 bytes)
class CombatPackage {
public:
    CombatPackage* CombatTargetSelectorPreferred_ctor(CombatController* controller, Actor* target, uint32_t arg3);  // the constructor

    uint8_t pad00[0x38];
};

// stand-in: CombatController
class CombatController {
public:
    bool IsActoraCombatTarget(Actor* target);  // whether the actor already fights a target
    void SetInactive(bool arg);
    void SetDefaultTargetSelector(CombatPackage* package);    // starts a combat package
};

class TESPackage;

// stand-in: AIProcess
class AIProcess {
public:
    void SetIsAggressor(bool arg);
    void EnterCombat(Actor* actor, Actor* target, uint32_t arg3);   // sets the combat target
    TESPackage* GetCurrentPackageSpell();        // the running package
};

// stand-in: the handler returned by Actor::vf3e0
class ActorPackageHandler {
public:
    void MagicCaster_CastSpell(TESPackage* package, Actor* actor, uint32_t arg3);
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf028();
    virtual void vf030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf190();
    virtual void vf198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf260();
    virtual void vf268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf380();
    virtual void vf388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual ActorPackageHandler* GetMagicCaster(uint32_t type);  // 3e0
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf458();
    virtual void vf460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf508();
    virtual void vf510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool arg);       // 600: whether the actor is dead
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsinDialogue();
    bool IsInCombatantFaction();
    void* GetCrimeTrackingFaction();
    void SetPlayerResistingArrest(bool arg1, void* arg2);

    bool IsFlag30() const { return (m_flags2d0 >> 30) & 1; }

    uint8_t pad08[0x2d0 - 0x08];
    uint32_t m_flags2d0;                // 2d0
    uint8_t pad2d4[0x300 - 0x2d4];
    AIProcess* m_currentProcess;        // 300
    uint8_t pad308[0x328 - 0x308];
    CombatController* m_combatController;   // 328
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
public:
    bool IsSleepingorResting();
    void InterruptSleep();
};

// stand-in: ProcessLists
class ProcessLists {
public:
    void RemoveActorFromTempChangeList(Actor* actor);
};

extern PlayerCharacter* pPlayer_2;              // the player
extern Actor* TESObjectREFR_pPlayerRefr;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;                 // the process lists

// src: string in the executable (console command table: StartCombat)
bool Cmd_StartCombat_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* pTarget = 0;
    int32_t uiflags = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTarget, &uiflags))
        return false;
    if (apRefObject && apRefObject != TESObjectREFR_pPlayerRefr) {
        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor && !actor->IsDead(false) && pTarget && !pTarget->IsDead(false) && actor->m_currentProcess
            && pTarget->m_currentProcess) {
            if (actor->IsinDialogue() && pTarget != pPlayer_2)
                return true;
            if (pTarget == pPlayer_2 && pPlayer_2->IsSleepingorResting()) {
                pPlayer_2->InterruptSleep();
                BSTSingletonSDMBase_pinstanceS_ProcessLists->RemoveActorFromTempChangeList(actor);
            }
            bool updated = false;
            if (!actor->IsFlag30()) {
                updated = true;
                if (actor->m_currentProcess)
                    actor->m_currentProcess->SetIsAggressor(updated);
            }
            if (!actor->IsInCombatantFaction() && !updated)
                actor->SetPlayerResistingArrest(true, actor->GetCrimeTrackingFaction());
            if (!actor->m_combatController || !actor->m_combatController->IsActoraCombatTarget(pTarget)) {
                if (actor->m_currentProcess) {
                    actor->m_currentProcess->EnterCombat(actor, pTarget, 0);
                    if (actor->m_combatController)
                        actor->m_combatController->SetInactive(false);
                }
            }
            if (actor->m_combatController) {
                if (uiflags) {
                    CombatPackage* package = 0;
                    void* memory = AllocateDefaultAlignedBytes(sizeof(CombatPackage));
                    if (memory)
                        package = ((CombatPackage*)memory)->CombatTargetSelectorPreferred_ctor(actor->m_combatController, pTarget, 1);
                    actor->m_combatController->SetDefaultTargetSelector(package);
                }
                if (actor->m_currentProcess->GetCurrentPackageSpell()) {
                    ActorPackageHandler* handler = actor->GetMagicCaster(4);
                    if (handler)
                        handler->MagicCaster_CastSpell(actor->m_currentProcess->GetCurrentPackageSpell(), actor, 0);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_Script_StartCombatFunction

// @f4 0x1404f44c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:3629
namespace ns_Script_StopCombatFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf028();
    virtual void vf030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf190();
    virtual void vf198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf260();
    virtual void vf268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf380();
    virtual void vf388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf458();
    virtual void vf460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf508();
    virtual void vf510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();               // 800: stops the actor's combat

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: CombatController (what runs an actor's combat)
struct CombatController {
    uint8_t pad00[0x189];
    bool m_stopRequested;               // 189
};

class ExtraDataList;

// stand-in: Actor (virtuals up to 0x800)
class Actor : public TESObjectREFR {
public:
    void SetAngryAtPlayer(bool clearAlarm);    // stops the combat alarm on the actor

    uint8_t pad20[0x100 - 0x20];
    ExtraDataList* m_extraList;         // 100
    uint8_t pad108[0x328 - 0x108];
    CombatController* m_combatController;   // 328
};

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    void RemovePlayerCrimeListExtra(Actor* actor);   // clears the combat data of the actor
};

extern Actor* TESObjectREFR_pPlayerRefr;            // the actor a combat is forced on

// src: string in the executable (console command table: StopCombat)
bool Cmd_StopCombat_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    if (apRefObject) {
        Actor* actor = apRefObject->AsActor();
        if (actor) {
            if (actor->m_combatController)
                actor->m_combatController->m_stopRequested = true;
            else if (actor == TESObjectREFR_pPlayerRefr)
                actor->StopCombat();
            actor->m_extraList->RemovePlayerCrimeListExtra(actor);
            actor->SetAngryAtPlayer(false);
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace ns_Script_StopCombatFunction

// @f4 0x1404f4540  shared/tesforms/gameplay/TESScriptFunctions.cpp:3656
namespace ns_Script_StopCombatAlarmOnActorFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor (virtuals up to 0x800)
class Actor : public TESObjectREFR {
public:
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf028();
    virtual void vf030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf190();
    virtual void vf198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf260();
    virtual void vf268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf380();
    virtual void vf388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf458();
    virtual void vf460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf508();
    virtual void vf510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();               // 800: stops the actor's combat
    void SetAngryAtPlayer(bool clearAlarm);    // stops the combat alarm on the actor
};

// stand-in: the crime and alarm manager
class CrimeManager {
public:
    void ProcessLists_StopCombatandAlarmonActor(Actor* actor, bool keepCrimes);  // stops the alarms raised on an actor
};

extern CrimeManager* BSTSingletonSDMBase_pinstanceS_ProcessLists;     // the crime manager singleton

// src: string in the executable (console command table: StopCombatAlarmOnActor)
bool Cmd_StopCombatAlarmOnActor_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    if (apRefObject) {
        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor) {
            BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessLists_StopCombatandAlarmonActor(actor, false);
            actor->StopCombat();
            actor->SetAngryAtPlayer(false);
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace ns_Script_StopCombatAlarmOnActorFunction

// @f4 0x1404f45c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:3684
namespace ns_Script_GetScaleFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetScaleConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetScaleFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetScaleConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetScaleFunction

// @f4 0x1404f4600  shared/tesforms/gameplay/TESScriptFunctions.cpp:3701
namespace ns_Script_SetScaleFunction {


extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetScale)
bool Cmd_SetScale_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float fScale = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fScale))
        return false;
    TaskQueueInterface_pInstance->QueueScriptFunctionCall(0x113c, apRefObject, fScale);
    return true;
}
}   // namespace ns_Script_SetScaleFunction

// @f4 0x1404f4750  shared/tesforms/gameplay/TESScriptFunctions.cpp:3771
namespace ns_Script_GetLOSFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetLOSConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetLOSFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pTarget = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTarget))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetLOSConditionFunction(pTarget, 0, afReturnValue);
}
}   // namespace ns_Script_GetLOSFunction

// @f4 0x1404f47f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:3795
namespace ns_Script_AddSpellFunction {
// src: PC_PDB_2019 0x1404f47f0

class ConsoleLog;
class Actor;

extern "C" char        MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" ConsoleLog*  BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" Actor*       pPlayer_2;
extern "C" char const*  sAddItemtoSpellList_uValue_str;

extern "C" void MemoryManager_UpdateInitState(char* apHeap, unsigned int* apFence);

class SpellItem;
class Script;
enum SCRIPT_PARAM_TYPE
{
    SCRIPT_PARAM_TYPE_NONE = 0
};



class Actor : public TESObjectREFR
{
public:
    bool AddSpell(SpellItem* apSpell);
};


class Script : public TESForm
{
public:
    static bool ParseParameters(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool AddSpellFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                 TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                 Script* apScript, ScriptLocals* apScriptLocals,
                                 float& afReturnValue, unsigned int& auiOffset);
};

// Full-name sub-object embedded in a magic item at +0x68.
class TESFullName
{
public:
    virtual void f00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void f05();
    virtual void f06();
    virtual void GetFullNameLength();
    virtual char const* GetFullName() const;
};

class SpellItem
{
public:
    virtual void f00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void f05();
    virtual void f06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    char pad[0x5c];
    TESFullName fullName;   // +0x68
};

class ConsoleLog
{
public:
    void PrintLine(char const* apFormat, ...);
};


class BSString
{
public:
    char*          pString;
    unsigned short sLen;
    unsigned short sMaxLen;

};

namespace SendHUDMessage
{
    void ShowHUDMessage(char const* apText, char const* apUnused, bool abFlag1, bool abFlag2);
}

int FormatBSString(BSString* apString, char const* apFormat, ...);

bool Script::AddSpellFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                              Script* apScript, ScriptLocals* apScriptLocals,
                              float& afReturnValue, unsigned int& auiOffset)
{
    SpellItem* pSpellItem = 0;
    if (!Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                                 apContainer, apScript, apScriptLocals, &pSpellItem))
        return false;

    if (apRefObject && pSpellItem)
    {
        Actor* pActor = dynamic_cast<Actor*>(apRefObject);
        if (pActor)
        {
            if (pActor->AddSpell(pSpellItem))
            {
                afReturnValue = 1.0f;
                ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                pLog->PrintLine("Spell '%s' added to %s",
                                pSpellItem->fullName.GetFullName(),
                                pActor->GetBaseFullName());
                if (pActor == pPlayer_2)
                {
                    BSString xstring;
                    xstring.pString = 0;
                    xstring.sLen = 0;
                    xstring.sMaxLen = 0;
                    FormatBSString(&xstring, "%s %s",
                                   pSpellItem->fullName.GetFullName(), sAddItemtoSpellList_uValue_str);
                    char* text = xstring.pString;
                    SendHUDMessage::ShowHUDMessage(text ? text : "", 0, true, true);
                    if (text)
                    {
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(text, false);
                    }
                }
            }
            else
            {
                ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                pLog->PrintLine("Spell '%s' not added to %s",
                                pSpellItem->fullName.GetFullName(),
                                pActor->GetBaseFullName());
            }
        }
    }
    return true;
}
}   // namespace ns_Script_AddSpellFunction

// @f4 0x1404f49f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:3840
namespace ns_Script_RemoveSpellFunction {
class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void slot5();
    virtual void slot6();
    virtual void GetFullNameLength();
    virtual const char* GetName();
};

struct SpellItem
{
    char field_00[0x68];
    TESFullName nameSource;
};

struct Console;

extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

extern bool Script_ParseParameters(void* context, void* source, Console* console, TESObjectREFR* target, void* argument4,
                          void* argument5, void* argument6, SpellItem** spell);
extern bool Actor_RemoveSpell(Actor* actor, SpellItem* spell);
extern const char* TESObjectREFR_GetBaseFullName(Actor* actor);
extern void ConsoleLog_PrintLine(Console* console, const char* format, const char* spellName, const char* actorName);

bool Script_RemoveSpellFunction(void* apParameters, void* apCompiledParams, TESObjectREFR* apRefObject, void* apContainer, void* apScript,
                   void* apScriptLocals, float* afReturnValue, Console* auiOffset)
{
    SpellItem* pSpellItem = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pSpellItem))
        return false;
    if (apRefObject && pSpellItem) {
        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor) {
            if (Actor_RemoveSpell(actor, pSpellItem)) {
                *afReturnValue = 1.0f;
                SpellItem* removedSpell = pSpellItem;
                Console* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                const char* actorName = TESObjectREFR_GetBaseFullName(actor);
                ConsoleLog_PrintLine(log, "Spell '%s' removed from %s", removedSpell->nameSource.GetName(), actorName);
            } else {
                SpellItem* missingSpell = pSpellItem;
                Console* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                const char* actorName = TESObjectREFR_GetBaseFullName(actor);
                ConsoleLog_PrintLine(log, "Spell '%s' not found in %s", missingSpell->nameSource.GetName(), actorName);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_RemoveSpellFunction

// @f4 0x1404f4b20  shared/tesforms/gameplay/TESScriptFunctions.cpp:3877
namespace ns_Script_CastFunction {
class Script;
class Actor;
class TESObjectCELL;
class TESObjectREFR;
class MagicCaster;

// stand-in: MagicItem (virtuals up to the spell type getter)
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf028(); virtual void vf030(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf190(); virtual void vf198(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void IsBoundAnimObject(); virtual void GetWaterType(); virtual void IsAutoCalc();
    virtual void SetAutoCalc(); virtual void vf270(); virtual void UnClone3D(); virtual void IsMarker();
    virtual void IsOcclusionMarker(); virtual void vf290(); virtual void IncRef(); virtual void DecRef();
    virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData(); virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible(); virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType(); virtual void GetObjectVoiceType();
    virtual void GetSoundForTag(); virtual void vf2F0(); virtual void vf2F8(); virtual void GetActivateText();
    virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D(); virtual void OnCheckModels();
    virtual void OnCopyReference(); virtual void OnFinishScale();
    virtual int32_t GetSpellType();     // 338
};

// stand-in: MagicCaster
class MagicCaster {
public:
    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate(MagicItem* spell, bool noHitEffectArt, TESObjectREFR* target, float effectiveness,
        bool hostileEffectivenessOnly, float magnitudeOverride, Actor* blameActor);    // 10

    void MagicCaster_InterruptCast(bool a1);        // finishes the caster's current cast
};

// stand-in: TESObjectREFR (virtuals up to the magic caster getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf028(); virtual void vf030(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf190(); virtual void vf198(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void vf260();
    virtual void vf268(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene();
    virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight();
    virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void vf380();
    virtual void vf388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual MagicCaster* GetMagicCaster(uint32_t source);    // 3e0

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xb8 - 0x1b];
    TESObjectCELL* m_parentCell;        // b8
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void SetSelectedSpell(uint32_t source, MagicItem* spell);  // puts the spell in the actor's hand for the source
};

// stand-in: TES (the loaded world)
class TES {
public:
    bool TES_IsCellLoaded(TESObjectCELL* cell, bool a2);       // whether the cell is loaded
};

extern TES* tes_2;              // the loaded world singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Cast)
bool Cmd_Cast_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    MagicItem* pspell = 0;
    TESObjectREFR* ptarget = 0;
    uint32_t icastingSource = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pspell, &ptarget, &icastingSource))
        return false;
    if (apRefObject) {
        Actor* actor = apRefObject->AsActor();
        if (actor && pspell && icastingSource <= 3) {
            const int32_t type = pspell->GetSpellType();
            if (type != 1 && type != 4 && type != 10) {
                actor->SetSelectedSpell(icastingSource, pspell);
                MagicCaster* caster = actor->GetMagicCaster(icastingSource);
                if (caster) {
                    TESObjectCELL* cell = apRefObject->m_parentCell;
                    if (cell && tes_2->TES_IsCellLoaded(cell, true) && tes_2->TES_IsCellLoaded(cell, false)) {
                        caster->MagicCaster_InterruptCast(false);
                        caster->CastSpellImmediate(pspell, false, ptarget, 1.0f, false, 0.0f, 0);
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace ns_Script_CastFunction

// @f4 0x1404f4cc0  shared/tesforms/gameplay/TESScriptFunctions.cpp:3926
namespace ns_Script_CastImmediateOnSelfFunction {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct Cell;
struct CellManager;
struct TESObjectREFR;

struct AnimationChannel;
typedef void (*PlayAnimation)(AnimationChannel*, TESObjectREFR*, uint32_t,
    TESObjectREFR*, float, bool, float, void*);

struct TESObjectREFR
{
    uint32_t State()
    {
        typedef uint32_t (*GetState)(TESObjectREFR*);
        GetState** table = reinterpret_cast<GetState**>(this);
        return (*table)[0x338 / sizeof(GetState)](this);
    }

    AnimationChannel* Channel(uint32_t category)
    {
        typedef AnimationChannel* (*GetChannel)(TESObjectREFR*, uint32_t);
        GetChannel** table = reinterpret_cast<GetChannel**>(this);
        return (*table)[0x3e0 / sizeof(GetChannel)](this, category);
    }

    Cell* ParentCell()
    {
        return *reinterpret_cast<Cell**>(reinterpret_cast<uint8_t*>(this) + 0xb8);
    }
};

extern CellManager* tes_2;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    TESObjectREFR* subject, TESObjectREFR* caller, Script* script, ScriptState* state, ...);
void MagicCaster_InterruptCast(AnimationChannel* channel, bool preserveState);
bool TES_IsCellLoaded(CellManager* manager, Cell* cell, bool requireComplete);

bool Script_CastImmediateOnSelfFunction(const ScriptParameters* apParameters, const uint8_t* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptState* apScriptLocals, double* afReturnValue, unsigned int& auiOffset)
{
    TESObjectREFR* pSpell = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pSpell))
        return false;

    if (apRefObject && pSpell && pSpell->State() != 4)
    {
        AnimationChannel* channel = apRefObject->Channel(3);
        if (channel)
        {
            MagicCaster_InterruptCast(channel, false);
            Cell* cell = apRefObject->ParentCell();
            if (cell && TES_IsCellLoaded(tes_2, cell, true) &&
                TES_IsCellLoaded(tes_2, cell, false))
            {
                PlayAnimation** operations = reinterpret_cast<PlayAnimation**>(channel);
                (*operations)[2](channel, pSpell, 0, apRefObject, 1.0f, false, 0.0f, 0);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_CastImmediateOnSelfFunction

// @f4 0x1404f4e00  shared/tesforms/gameplay/TESScriptFunctions.cpp:3973
namespace ns_Script_DispelFunction {
class MagicItem;

// stand-in: MagicTarget (the part of an actor that magic effects are applied to)
class MagicTarget {
public:
    bool Dispel(MagicItem* spell, uint32_t& casterHandle, ActiveEffect* except);   // dispels the spell's effects
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad08[0x110 - 0x08];
    MagicTarget m_magicTarget;          // 110
};

bool MagicItem_HasScript(MagicItem* spell, Script* script);   // whether the script belongs to the spell's own effects

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;    // the invalid reference handle

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Dispel)
bool Cmd_Dispel_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    MagicItem* pSpell = 0;
    TESObjectREFR* pTarget = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pSpell, &pTarget))
        return false;
    if (apRefObject && pSpell) {
        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor) {
            uint32_t casterHandle = BSUntypedPointerHandle_21_5_hNull;
            actor->m_magicTarget.Dispel(pSpell, casterHandle, 0);
            if (MagicItem_HasScript(pSpell, apScript))
                return false;
        }
    }
    return true;
}
}   // namespace ns_Script_DispelFunction

// @f4 0x1404f4ef0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4007
namespace ns_Script_DispelAllSpellsFunction {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t MagicTarget_DispelAllSpells(uint64_t, uint32_t);

extern unsigned char Actor_RTTI_Type_Descriptor[];
extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];

uint8_t Script_DispelAllSpellsFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject)
{
    if (apRefObject == 0) {
        return 1;
    }
    const uint64_t callResult1 = RTDynamicCast(apRefObject, 0, reinterpret_cast<uintptr_t>(TESObjectREFR_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(Actor_RTTI_Type_Descriptor), 0);
    if (callResult1 == 0) {
        return 1;
    }
    MagicTarget_DispelAllSpells(callResult1 + 0x110, 0);
    return 1;
}
}   // namespace ns_Script_DispelAllSpellsFunction

// @f4 0x1404f4f40  shared/tesforms/gameplay/TESScriptFunctions.cpp:19245
namespace ns_Script_HasEquippedSpellFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
// A block of working storage that the callees fill in.
struct WorkBlock {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};

bool Script_ParseParameters(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, uint32_t* index);
void ConditionCheckParams_ctor_TESObjectREFR(WorkBlock* block, void* a3);
bool Script_HasEquippedSpellConditionFunction(WorkBlock* block, uint64_t index, void* unused, void* a7);

bool Script_HasEquippedSpellFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    uint32_t uiCastingSource = 0xffffffffU;
    if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiCastingSource)) {
        WorkBlock kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_HasEquippedSpellConditionFunction(&kdata, uiCastingSource, 0, afReturnValue);
    }
    return false;
}
}   // namespace ns_Script_HasEquippedSpellFunction

// @f4 0x1404f4fe0  shared/tesforms/gameplay/TESScriptFunctions.cpp:19354
namespace ns_Script_GetCurrentCastingTypeFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
// A block of working storage that the callees fill in.
struct WorkBlock {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};

bool Script_ParseParameters(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, uint32_t* index);
void ConditionCheckParams_ctor_TESObjectREFR(WorkBlock* block, void* a3);
bool Script_GetCurrentCastingTypeConditionFunction(WorkBlock* block, uint64_t index, void* unused, void* a7);

bool Script_GetCurrentCastingTypeFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    uint32_t uiCastingSource = 0xffffffffU;
    if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiCastingSource)) {
        WorkBlock kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetCurrentCastingTypeConditionFunction(&kdata, uiCastingSource, 0, afReturnValue);
    }
    return false;
}
}   // namespace ns_Script_GetCurrentCastingTypeFunction

// @f4 0x1404f5080  shared/tesforms/gameplay/TESScriptFunctions.cpp:19391
namespace ns_Script_GetCurrentDeliveryTypeFunction {
struct ScriptParameters;
struct ScriptState;
struct ObjectReference;


bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);
ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* context, ObjectReference* subject);
bool Script_GetCurrentDeliveryTypeConditionFunction(ConditionCheckParams* context, const void* deliverySlot, const void* conditionData, float* result);

bool Script_GetCurrentDeliveryTypeFunction(const ScriptParameters* apParameters, const uint8_t* apCompiledParams, ObjectReference* apRefObject,
                  ObjectReference* apContainer, Script* apScript, ScriptState* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    uint32_t uiCastingSource = UINT32_MAX;
    if (Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiCastingSource))
    {
        ConditionCheckParams kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        const void* slot = reinterpret_cast<const void*>(static_cast<uintptr_t>(uiCastingSource));
        return Script_GetCurrentDeliveryTypeConditionFunction(&kdata, slot, 0, &afReturnValue);
    }
    return false;
}
}   // namespace ns_Script_GetCurrentDeliveryTypeFunction

// @f4 0x1404f5120  shared/tesforms/gameplay/TESScriptFunctions.cpp:19281
namespace ns_Script_IsCurrentSpellFunction {
class Script;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_IsCurrentSpellConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (IsCurrentSpell)

// src: string in the executable (console command table: IsCurrentSpell)
bool Cmd_IsCurrentSpell_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t uiCastingSource = -1;
    TESForm* pcheckSpell = 0;
    if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiCastingSource,
            &pcheckSpell)) {
        ConditionCheckParams kdata;
        kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
        return Script_IsCurrentSpellConditionFunction(kdata, (void*)(uintptr_t)(uint32_t)uiCastingSource, pcheckSpell, afReturnValue);
    }
    return false;
}
}   // namespace ns_Script_IsCurrentSpellFunction

// @f4 0x1404f51d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:19317
namespace ns_Script_CurrentSpellHasKeywordFunction {
class Script;
class BGSKeyword;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_CurrentSpellHasKeywordConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (SpellHasKeyword)

// src: string in the executable (console command table: SpellHasKeyword)
bool Cmd_SpellHasKeyword_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t uiCastingSource = -1;
    BGSKeyword* pkeyword = 0;
    if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiCastingSource,
            &pkeyword)) {
        ConditionCheckParams kdata;
        kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
        return Script_CurrentSpellHasKeywordConditionFunction(kdata, (void*)(uintptr_t)(uint32_t)uiCastingSource, pkeyword, afReturnValue);
    }
    return false;
}
}   // namespace ns_Script_CurrentSpellHasKeywordFunction

// @f4 0x1404f5280  shared/tesforms/gameplay/TESScriptFunctions.cpp:20861
namespace ns_Script_GetEquippedItemTypeFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
// A block of working storage that the callees fill in.
struct WorkBlock {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};

bool Script_ParseParameters(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, uint32_t* index);
void ConditionCheckParams_ctor_TESObjectREFR(WorkBlock* block, void* a3);
bool Script_GetEquippedItemTypeConditionFunction(WorkBlock* block, uint64_t index, void* unused, void* a7);

bool Script_GetEquippedItemTypeFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    uint32_t uiCastingSource = 0xffffffffU;
    if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &uiCastingSource)) {
        WorkBlock kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetEquippedItemTypeConditionFunction(&kdata, uiCastingSource, 0, afReturnValue);
    }
    return false;
}
}   // namespace ns_Script_GetEquippedItemTypeFunction

// @f4 0x1404f5320  shared/tesforms/gameplay/TESScriptFunctions.cpp:4027
namespace ns_Script_PlaySoundFunction {


// stand-in: BSSoundHandle
struct BSSoundHandle {
    BSSoundHandle() : m_soundID(0xffffffff), m_assumeSuccess(false), m_state(0) {}

    bool Play();                   // plays the sound

    uint32_t m_soundID;                 // 00
    bool m_assumeSuccess;               // 04
    uint8_t m_state;                    // 05
};

// stand-in: BSAudioManager
class BSAudioManager {
public:
    bool GetSoundHandle(BSSoundHandle* handle, BSISoundDescriptor* descriptor, float volume, uint32_t flags, void* a5);
                                                    // builds a sound from a descriptor
};

BSAudioManager* BSAudioManager_QInstance();        // the audio manager singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PlaySound)
bool Cmd_PlaySound_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* psoundForm = 0;
    int32_t isystem = 0;
    if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &psoundForm, &isystem)) {
        if (psoundForm && psoundForm->cFormType == 0x84) {
            BSSoundHandle hsound;
            BSAudioManager_QInstance()->GetSoundHandle(&hsound, (BGSSoundDescriptorForm*)psoundForm, 0.0f, 0x12, 0);
            hsound.Play();
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace ns_Script_PlaySoundFunction

// @f4 0x1404f53f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4058
namespace ns_Script_PlaySound3DFunction {

// stand-in: TESForm
class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x20 - 0x1b];
};


// stand-in: TESObjectREFR (virtuals up to the 3D getter)
class TESObjectREFR : public TESForm {
public:
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf028(); virtual void vf030(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf190(); virtual void vf198(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void vf260();
    virtual void vf268(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene();
    virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight();
    virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void vf380();
    virtual void vf388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok();
    virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D();
    virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf458();
    virtual NiAVObject* GetCurrent3D(); // 460

    uint8_t pad20[0xd0 - 0x20];
    NiPoint3 m_position;                // d0
};

// stand-in: BSSoundHandle
struct BSSoundHandle {
    BSSoundHandle() : m_soundID(0xffffffff), m_assumeSuccess(false), m_state(0) {}

    bool SetObjectToFollow(NiAVObject* node);   // makes the sound follow a node
    bool Play();                   // plays the sound

    uint32_t m_soundID;                 // 00
    bool m_assumeSuccess;               // 04
    uint8_t m_state;                    // 05
};

// stand-in: BSAudioManager
class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3* position);  // the volume a sound gets at a position
    bool GetSoundHandle(BSSoundHandle* handle, BSISoundDescriptor* descriptor, float volume, uint32_t flags, void* a5);
                                                    // builds a sound from a descriptor
};

BSAudioManager* BSAudioManager_QInstance();        // the audio manager singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PlaySound3D)
bool Cmd_PlaySound3D_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* psoundForm = 0;
    if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &psoundForm)) {
        if (apRefObject && apRefObject->GetCurrent3D() && psoundForm && psoundForm->m_formType == 0x84) {
            BSSoundHandle hsound;
            const float volume = BSAudioManager_QInstance()->GetListenerDistance(&apRefObject->m_position);
            BSAudioManager_QInstance()->GetSoundHandle(&hsound, (BGSSoundDescriptorForm*)psoundForm, volume, 0x11, 0);
            hsound.SetObjectToFollow(apRefObject->GetCurrent3D());
            hsound.Play();
        }
        return true;
    }
    return false;
}
}   // namespace ns_Script_PlaySound3DFunction

// @f4 0x1404f5530  shared/tesforms/gameplay/TESScriptFunctions.cpp:4090
namespace ns_Script_RemoveMusicFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;

bool Script_ParseParameters(void* object, void* parent, void* target, void* source, void* entry, void* buffer, void* context, void** result);
void TESAudio_ScriptedMusicState_Remove(void* manager, void* item);

bool Script_RemoveMusicFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pmusic;
    if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmusic))
        TESAudio_ScriptedMusicState_Remove(BSTSingletonSDMBase_pinstanceS_TESAudio, pmusic);
    return true;
}
}   // namespace ns_Script_RemoveMusicFunction

// @f4 0x1404f5590  shared/tesforms/gameplay/TESScriptFunctions.cpp:4113
namespace ns_Script_AddMusicFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;

bool Script_ParseParameters(void* object, void* parent, void* target, void* source, void* entry, void* buffer, void* context, void** result);
void TESAudio_ScriptedMusicState_Add(void* manager, void* item);

bool Script_AddMusicFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pmusic;
    if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmusic))
        TESAudio_ScriptedMusicState_Add(BSTSingletonSDMBase_pinstanceS_TESAudio, pmusic);
    return true;
}
}   // namespace ns_Script_AddMusicFunction

// @f4 0x1404f56c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4167
// Always true (a trivial override).
bool Script_CalcPathToPointFunction()
{
    return true;
}

// @f4 0x1404f6250  shared/tesforms/gameplay/TESScriptFunctions.cpp:4415
namespace ns_Script_MenuModeFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct ConditionTarget {
    uint8_t data[0x70];
};

bool Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, int*);
void ConditionCheckParams_ctor_TESCondition(ConditionTarget*);
bool Script_GetMenuModeConditionFunction(ConditionTarget*, int64_t, void*, void*);

bool Script_MenuModeFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    int iMenuModeType = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iMenuModeType))
    {
        return false;
    }
    ConditionTarget kdata;
    ConditionCheckParams_ctor_TESCondition(&kdata);
    return Script_GetMenuModeConditionFunction(&kdata, (int64_t)iMenuModeType, nullptr, afReturnValue);
}
}   // namespace ns_Script_MenuModeFunction

// @f4 0x1404f62e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4438
struct GlobalObject
{
    uint8_t unk000[0x1e0];
    uint32_t count;
};

extern GlobalObject* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

bool Script_GameModeFunction(void* unused1, void* unused2, void* unused3, void* unused4, void* unused5, void* unused6, float* out)
{
    GlobalObject* obj = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (obj != NULL && obj->count > 0)
    {
        *out = 0.0f;
        return true;
    }
    *out = 1.0f;
    return true;
}

// @f4 0x1404f6320  shared/tesforms/gameplay/TESScriptFunctions.cpp:4454
uint8_t Script_ScriptEffectStartFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (!(apScriptLocals == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apScriptLocals + 0x20);
        if (!(value2 == 0)) {
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2);
            if (!(value3 == 0)) {
                *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}

// @f4 0x1404f6360  shared/tesforms/gameplay/TESScriptFunctions.cpp:4471
uint8_t Script_ScriptEffectFinishFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (!(apScriptLocals == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apScriptLocals + 0x20);
        if (!(value2 == 0)) {
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x1);
            if (!(value3 == 0)) {
                *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}

// @f4 0x1404f63a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4488
uint8_t Script_ScriptEffectUpdateFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (!(apScript == 0)) {
        if (!(apScript + 0x20 == 0)) {
            const uint8_t value2 = *reinterpret_cast<const uint8_t*>(apScript + 0x31);
            if (!(value2 == 0)) {
                *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}

// @f4 0x1404f63e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4505
uint8_t Script_ScriptEffectElapsedTimeFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (apScriptLocals == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(apScriptLocals + 0x20);
    if (value2 == 0) {
        return 1;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x4);
    *reinterpret_cast<uint32_t*>(afReturnValue) = value3;
    return 1;
}

// @f4 0x1404f67b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4652
namespace ns_Script_GetDisabledFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetDisabledConditionFunction(ConditionCheckParams* state, uint64_t value, int mode, uint64_t extra);

void Script_GetDisabledFunction(void* apParameters, void* apCompiledParams, void* apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetDisabledConditionFunction(&kdata, apScriptLocals, 0, afReturnValue);
}
}   // namespace ns_Script_GetDisabledFunction

// @f4 0x1404f67f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4667
namespace ns_Script_GetLockedFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetLockedConditionFunction(ConditionCheckParams* state, uint64_t value, int mode, uint64_t extra);

void Script_GetLockedFunction(void* apParameters, void* apCompiledParams, void* apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetLockedConditionFunction(&kdata, apScriptLocals, 0, afReturnValue);
}
}   // namespace ns_Script_GetLockedFunction

// @f4 0x1404f6830  shared/tesforms/gameplay/TESScriptFunctions.cpp:4682
namespace ns_Script_GetLockLevelFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetLockLevelConditionFunction(ConditionCheckParams* state, uint64_t value, int mode, uint64_t extra);

void Script_GetLockLevelFunction(void* apParameters, void* apCompiledParams, void* apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetLockLevelConditionFunction(&kdata, apScriptLocals, 0, afReturnValue);
}
}   // namespace ns_Script_GetLockLevelFunction

// @f4 0x1404f6870  shared/tesforms/gameplay/TESScriptFunctions.cpp:4697
namespace ns_Script_GetIsLockBrokenFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetIsLockBrokenConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetIsLockBrokenFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetIsLockBrokenConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsLockBrokenFunction

// @f4 0x1404f68b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4623
namespace ns_Script_DisableAllActors {

// stand-in: the engine's dynamic array (only indexing is used here)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    bool IsDisabled() const { return (m_flags >> 11) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;                   // 10
    uint8_t pad14[0x20 - 0x14];
    BSHandleRefObject m_handleRefObject;    // 20
};

// stand-in: Actor
class Actor : public TESObjectREFR {
};

// stand-in: ScriptLocals (the variables of a running script)
class ScriptLocals {
public:
    uint8_t pad00[0x08];
    uint8_t m_flags;                    // 08
};

// stand-in: ProcessLists (the actors in each process level)
class ProcessLists {
public:
    uint8_t pad00[0xa0];
    BSTArray<ActorHandle>* m_allActorHandles;   // a0: the four process level arrays
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;                 // the process lists

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& handle, Actor*& actor);    // looks up an actor by handle (adds a reference)
void Script_AddPendingDisabledReference(TESObjectREFR* ref, bool fade);  // disables a reference

inline Actor* LookupActor(const ActorHandle& handle)
{
    Actor* actor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, actor);
    return actor;
}

// src: string in the executable (console command table: DisableAllActors)
bool Cmd_DisableAllActors_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* self = dynamic_cast<Actor*>(apRefObject);
    for (uint32_t level = 0; level < 4; ++level) {
        for (uint32_t i = 0; i < BSTSingletonSDMBase_pinstanceS_ProcessLists->m_allActorHandles[level].size; ++i) {
            Actor* actor = LookupActor(BSTSingletonSDMBase_pinstanceS_ProcessLists->m_allActorHandles[level][i]);
            if (actor) {
                if (actor != self && !actor->IsDisabled()) {
                    Script_AddPendingDisabledReference(actor, false);
                    apScriptLocals->m_flags |= 1;
                }
                actor->m_handleRefObject.DecRefHandle();
            }
        }
    }
    return true;
}
}   // namespace ns_Script_DisableAllActors

// @f4 0x1404f69e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4712
namespace ns_Script_GetIsFormTypeFunction {

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectREFR (only the base object is used here)
class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xe0 - 0x20];
    TESForm* m_baseObject;              // e0
};

// stand-in: an entry of the form type table (indexed by form type)
struct FormTypeInfo {
    const char* m_name;                 // 00 (four-letter record name)
    uint8_t pad08[0x18 - 0x08];
};

extern FormTypeInfo formEnumString_0_pFormString[];                // the form type table

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GetIsFormType)
bool Cmd_GetIsFormType_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    afReturnValue = 0;
    char input[512] = "";
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, input))
        return false;

    if (!strcmp(formEnumString_0_pFormString[apRefObject->m_baseObject->m_formType].m_name, input))
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Get Is Form Type >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsFormTypeFunction

// @f4 0x1404f6b30  shared/tesforms/gameplay/TESScriptFunctions.cpp:4742
namespace ns_Script_GetIsVoiceTypeFunction {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;


ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* context, ObjectReference* subject);
bool Script_ParseParameters(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ObjectReference** references, Form** target);
bool Script_GetIsVoiceTypeConditionFunction(ConditionCheckParams* context, Form* target,
    uint32_t flags, float* result);

bool Script_GetIsVoiceTypeFunction(const ConditionParameters* apParameters, const uint8_t* apCompiledParams,
    ObjectReference* apRefObject, ConditionSource* apContainer, ConditionState* apScript,
    ObjectReference** apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Form* pobject = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pobject))
        return false;

    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetIsVoiceTypeConditionFunction(&kdata, pobject, 0, &afReturnValue);
}
}   // namespace ns_Script_GetIsVoiceTypeFunction

// @f4 0x1404f6bd0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4762
namespace ns_Script_PlaceAtMeFunction {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct BoundObject;

struct NiRefObject
{
    virtual void Dispose();
    virtual void Delete();
    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            Delete();
    }
};

class TESFileArray;
struct TESObjectREFR
{
    void* operations;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint16_t loadState;
    uint32_t changeFlags;
    NiRefObject lifetime;
};

extern TESObjectREFR* pPlayer_2;

bool Script_ParseParameters(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    TESObjectREFR* subject, TESObjectREFR* caller, Script* script, ScriptState* state, ...);
ReferenceHandle* ScriptUtil_PlaceAtMeFunctionBase_int(ReferenceHandle* handle, TESObjectREFR* anchor, BoundObject* object,
    uint32_t count, uint32_t persist, uint32_t initiallyDisabled, float scale, bool preventActivation);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle* handle, TESObjectREFR** result);
void Script_PutNumericIDInFloat(const uint32_t* formId, uint32_t* result);

bool Script_PlaceAtMeFunction(const ScriptParameters* apParameters, const uint8_t* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptState* apScriptLocals, uint32_t* result, unsigned int& auiOffset)
{
    *result = 0;
    BoundObject* pitem = 0;
    uint32_t icount = 1;
    uint32_t idistance = 0;
    uint32_t idirection = 0;
    uint32_t preventActivation = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
        &pitem, &icount, &idistance, &idirection, &preventActivation))
    {
        return false;
    }

    if (!apRefObject)
        apRefObject = pPlayer_2;
    ReferenceHandle handle;
    const ReferenceHandle* created = ScriptUtil_PlaceAtMeFunctionBase_int(&handle, apRefObject, pitem, icount, idistance,
        idirection, 1.0f, preventActivation != 0);
    TESObjectREFR* spplacedref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(created, &spplacedref);
    TESObjectREFR* reference = spplacedref;
    if (reference)
    {
        uint32_t iid = reference->iFormID;
        Script_PutNumericIDInFloat(&iid, result);
        reference->lifetime.Release();
    }
    return true;
}
}   // namespace ns_Script_PlaceAtMeFunction

// @f4 0x1404f7430  shared/tesforms/gameplay/TESScriptFunctions.cpp:5255
namespace ns_Script_Autosave {
struct Script_Autosave_Target;

void BGSSaveLoadManager_QueueSaveLoadTask(Script_Autosave_Target* target, int flag);

extern uint8_t bAllowScriptedAutosave_uValue_str;
extern Script_Autosave_Target* pSaveLoadManager;

// Notifies the global target when the setting is enabled; always reports success.
bool Script_Autosave()
{
    if (bAllowScriptedAutosave_uValue_str) {
        BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager, BGSSaveLoadManager::QUEUED_AUTO_SAVE);
    }
    return true;
}
}   // namespace ns_Script_Autosave

// @f4 0x1404f7460  shared/tesforms/gameplay/TESScriptFunctions.cpp:5270
namespace ns_Script_ForceSave {
extern uint8_t bAllowScriptedForceSave_uValue_str;
extern void* pSaveLoadManager;

uint8_t BGSSaveLoadManager_CanSave(void*, uint32_t);
void BGSSaveLoadManager_QueueSaveLoadTask(void*, uint32_t);

bool Script_ForceSave(void*, uint32_t apCompiledParams)
{
    if (bAllowScriptedForceSave_uValue_str != 0) {
        if (BGSSaveLoadManager_CanSave(pSaveLoadManager, apCompiledParams | 0xffffffff) != 0) {
            BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager, BGSSaveLoadManager::QUEUED_FORCE_SAVE);
        }
    }
    return true;
}
}   // namespace ns_Script_ForceSave

// @f4 0x1404f74a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:5287
namespace ns_Script_CopySaveGames {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
extern "C" __declspec(dllimport) int _stricmp(const char*, const char*);

extern char str_empty[];
extern void* pSaveLoadManager;

bool Script_ParseParameters(void*, void*, void*, void*, void*, void*, void*, char*);
void BGSSaveLoadManager_CopySaveGames(void*, bool);

bool Script_CopySaveGames(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    char parg[512];
    char* dst = parg;
    const char* src = str_empty;
    char c;
    do
    {
        c = *src++;
        *dst++ = c;
    } while (c != 0);

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, parg))
    {
        return false;
    }

    if (pSaveLoadManager)
    {
        if (_stricmp(parg, "ms") == 0)
        {
            BGSSaveLoadManager_CopySaveGames(pSaveLoadManager, true);
            return true;
        }
        BGSSaveLoadManager_CopySaveGames(pSaveLoadManager, false);
    }
    return true;
}
}   // namespace ns_Script_CopySaveGames

// @f4 0x1404f7560  shared/tesforms/gameplay/TESScriptFunctions.cpp:5320
namespace ns_Script_SexChange {
class Script;
class TESObjectREFR;
class Actor;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters


// stand-in: the scrap heap allocator of a BSScrapArray
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_heap;                       // 00
    void* data;                         // 08
    uint32_t capacity;                  // 10
};

void BSTArrayBase_ctor(BSTArrayBase* array);            // BSTArrayBase constructor
void BSTArrayBase_dtor(BSTArrayBase* array);            // BSTArrayBase destructor
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);  // frees a scrap array's block

// stand-in: BSScrapArray<BGSHeadPart*> (constructed and destroyed by hand, see BSTArray.h)
class HeadPartArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// stand-in: TESActorBaseData
class TESActorBaseData {
public:
    void SetFlagBit(uint32_t flag, bool set, bool arg3);    // sets an actor base flag
};

class TESRace;

void TESNPC_FillCharGenPresetList(TESRace* race, SEX sex, HeadPartArray& headParts);  // the default head parts of a race

// stand-in: TESNPC
class TESNPC {
public:
    SEX GetSex();
    void CopyHeadData(BGSHeadPart* headPart, bool arg2);
    void ClearHeadParts();
    void GenerateFlattenedHeadPartArray(HeadPartArray& headParts);
    void CopyHeadPartsFrom(HeadPartArray& headParts);
    void ResetFacialBoneValues();
    void FreeTintingData(bool arg);
    void ReplaceInvalidFacePresets(bool arg);

    uint8_t pad00[0x68];
    TESActorBaseData m_actorData;       // 68
    uint8_t pad69[0x1b8 - 0x69];
    TESRace* m_race;                    // 1b8
};

// stand-in: the loaded 3D data of a reference
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf018();
    virtual void vf020();               // 20
};


// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf028();
    virtual void vf030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf190();
    virtual void vf198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf260();
    virtual void vf268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf380();
    virtual void vf388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf458();
    virtual NiObject* vf460();     // 460

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESNPC* m_baseForm;                 // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    SEX GetSex();                // the actor's sex
    void Reset3D(uint32_t arg1, uint32_t arg2, bool arg3, uint32_t arg4);   // resets the actor's 3D

    uint8_t pade8[0x300 - 0xe8];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
};

extern PlayerCharacter* pPlayer_2;              // the player
extern Actor* TESObjectREFR_pPlayerRefr;

// src: string in the executable (console command table: SexChange)
bool Cmd_SexChange_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t isex = -1;
    uint32_t iuseDefaultPreset = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &isex, &iuseDefaultPreset))
        return false;
    Actor* actor = pPlayer_2;
    if (apRefObject && apRefObject->AsActor())
        actor = (Actor*)apRefObject;
    if (actor && actor->GetSex() != isex) {
        TESNPC* npc = actor->m_baseForm;
        SEX newSex = SEX_MALE;
        NiObject* loaded = actor->vf460();
        if (loaded)
            loaded->vf020();
        if (isex == -1) {
            if (actor->GetSex() == SEX_MALE)
                newSex = SEX_FEMALE;
        } else if (isex == SEX_FEMALE) {
            newSex = SEX_FEMALE;
        }
        npc->m_actorData.SetFlagBit(1, newSex == SEX_FEMALE, true);
        HeadPartArray headParts;
        if (actor == TESObjectREFR_pPlayerRefr && iuseDefaultPreset) {
            headParts.m_heap = 0;
            headParts.data = 0;
            headParts.capacity = 0;
            BSTArrayBase_ctor(&headParts);
            TESRace* race = npc->m_race;
            TESNPC_FillCharGenPresetList(race, npc->GetSex(), headParts);
            npc->CopyHeadData(*(BGSHeadPart**)headParts.data, true);
            if (headParts.data) {
                BSScrapArrayAllocator_Deallocate(&headParts);
                headParts.size = 0;
            }
            BSTArrayBase_dtor(&headParts);
        } else {
            npc->ClearHeadParts();
            headParts.m_heap = 0;
            headParts.data = 0;
            headParts.capacity = 0;
            BSTArrayBase_ctor(&headParts);
            npc->GenerateFlattenedHeadPartArray(headParts);
            npc->CopyHeadPartsFrom(headParts);
            if (headParts.data) {
                BSScrapArrayAllocator_Deallocate(&headParts);
                headParts.size = 0;
            }
            BSTArrayBase_dtor(&headParts);
        }
        npc->ResetFacialBoneValues();
        npc->FreeTintingData(false);
        npc->ReplaceInvalidFacePresets(false);
        if (actor->m_currentProcess)
            actor->m_currentProcess->Set3DUpdateFlag(RESET_SKELETON);
        actor->Reset3D(0, 0, true, 0);
    }
    return true;
}
}   // namespace ns_Script_SexChange

// @f4 0x1404f7790  shared/tesforms/gameplay/TESScriptFunctions.cpp:17586
namespace ns_Script_SetLastExtDoorActivated {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
// The console command's argument parser.  src: reasoned name
extern "C" bool Script_ParseParameters(void* a1, void* a2, void* a3, void* a4,
                              void* a5, void* a6, void* a7, void* a8);

// Reads the current value of the argument.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* pValue, void* pArgument);

// Applies the value to the target.  src: reasoned name
extern "C" void AIProcess_SetDoorActivated(void* pTarget, uint32_t* pValue, bool bFlag);

// The default value used when the argument has no explicit one.
// src: reasoned name
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

// The object holding the target at +0x300.  src: reasoned name
struct TargetHolder {
    uint8_t pad000[0x300];
    void* m_pTarget;   // +0x300
};
extern "C" TargetHolder* pPlayer_2;

// Console handler: sets the requested value on the target.
// src: reasoned name
bool Script_SetLastExtDoorActivated(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer,
                   void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pTarget = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTarget))
        return false;

    uint32_t uiValue;
    if (pTarget != NULL &&
        (*(uint32_t*)((char*)pTarget + 0x28) & 0x3ff) == 0)
        uiValue = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&uiValue, pTarget);

    AIProcess_SetDoorActivated(pPlayer_2->m_pTarget, &uiValue, false);
    return true;
}
}   // namespace ns_Script_SetLastExtDoorActivated

// @f4 0x1404f7830  shared/tesforms/gameplay/TESScriptFunctions.cpp:5417
namespace ns_Script_GetDisease {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetDiseaseConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetDisease(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetDiseaseConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetDisease

// @f4 0x1404f7870  shared/tesforms/gameplay/TESScriptFunctions.cpp:5436
namespace ns_Script_GetClothingValue {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetClothingValueConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetClothingValue(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetClothingValueConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetClothingValue

// @f4 0x1404f78b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:5456
namespace ns_Script_SameFaction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_SameFactionConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_SameFaction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pTargActor = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTargActor))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_SameFactionConditionFunction(pTargActor, 0, afReturnValue);
}
}   // namespace ns_Script_SameFaction

// @f4 0x1404f7950  shared/tesforms/gameplay/TESScriptFunctions.cpp:5484
namespace ns_Script_SameRace {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;

struct ConditionContext
{
    ObjectReference* subject;
    void* parameters[11];
    uint32_t flags;
    bool swapSubjectAndTarget;
};

ConditionContext* ConditionCheckParams_ctor_TESObjectREFR(ConditionContext* context, ObjectReference* subject);
bool Script_ParseParameters(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ObjectReference** references, ObjectReference** target);
bool Script_SameRaceConditionFunction(ConditionContext* context, ObjectReference* target,
    uint32_t flags, float* result);

bool Script_SameRace(const ConditionParameters* apParameters, const uint8_t* apCompiledParams,
    ObjectReference* apRefObject, ConditionSource* apContainer, ConditionState* apScript,
    ObjectReference** apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    ObjectReference* pTargActor = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTargActor))
        return false;

    ConditionContext kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_SameRaceConditionFunction(&kdata, pTargActor, 0, &afReturnValue);
}
}   // namespace ns_Script_SameRace

// @f4 0x1404f79f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:5512
namespace ns_Script_SameSex {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_SameSexConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_SameSex(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pTargActor = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTargActor))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_SameSexConditionFunction(pTargActor, 0, afReturnValue);
}
}   // namespace ns_Script_SameSex

// @f4 0x1404f7a90  shared/tesforms/gameplay/TESScriptFunctions.cpp:5541
namespace ns_Script_SameFactionAsPC {
void ConditionCheckParams_ctor_TESObjectREFR(void* buffer, uint64_t value);
void Script_SameFactionConditionFunction(void* buffer, uint64_t source, uint64_t index, uint64_t result);

extern uint64_t pPlayer_2;

void Script_SameFactionAsPC(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    uint8_t kdata[0x70];
    uint64_t source = pPlayer_2;
    ConditionCheckParams_ctor_TESObjectREFR(kdata, apRefObject);
    Script_SameFactionConditionFunction(kdata, source, 0, afReturnValue);
}
}   // namespace ns_Script_SameFactionAsPC

// @f4 0x1404f7ae0  shared/tesforms/gameplay/TESScriptFunctions.cpp:5563
namespace ns_Script_SameRaceAsPC {
void ConditionCheckParams_ctor_TESObjectREFR(void* buffer, uint64_t value);
void Script_SameRaceConditionFunction(void* buffer, uint64_t source, uint64_t index, uint64_t result);

extern uint64_t pPlayer_2;

void Script_SameRaceAsPC(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    uint8_t kdata[0x70];
    uint64_t source = pPlayer_2;
    ConditionCheckParams_ctor_TESObjectREFR(kdata, apRefObject);
    Script_SameRaceConditionFunction(kdata, source, 0, afReturnValue);
}
}   // namespace ns_Script_SameRaceAsPC

// @f4 0x1404f7b30  shared/tesforms/gameplay/TESScriptFunctions.cpp:5585
namespace ns_Script_SameSexAsPC {
void ConditionCheckParams_ctor_TESObjectREFR(void* buffer, uint64_t value);
void Script_SameSexConditionFunction(void* buffer, uint64_t source, uint64_t index, uint64_t result);

extern uint64_t pPlayer_2;

void Script_SameSexAsPC(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    uint8_t kdata[0x70];
    uint64_t source = pPlayer_2;
    ConditionCheckParams_ctor_TESObjectREFR(kdata, apRefObject);
    Script_SameSexConditionFunction(kdata, source, 0, afReturnValue);
}
}   // namespace ns_Script_SameSexAsPC

// @f4 0x1404f7b80  shared/tesforms/gameplay/TESScriptFunctions.cpp:5609
namespace ns_Script_GetDetected {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetDetectedConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetDetected(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pTargActor = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTargActor))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetDetectedConditionFunction(pTargActor, 0, afReturnValue);
}
}   // namespace ns_Script_GetDetected

// @f4 0x1404f7c20  shared/tesforms/gameplay/TESScriptFunctions.cpp:5637
namespace ns_Script_GetDead {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetDeadConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetDead(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetDeadConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetDead

// @f4 0x1404f7c60  shared/tesforms/gameplay/TESScriptFunctions.cpp:5656
namespace ns_Script_GetDying {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetDyingConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetDying(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetDyingConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetDying

// @f4 0x1404f7ca0  shared/tesforms/gameplay/TESScriptFunctions.cpp:5676
namespace ns_Script_GetItemCount {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetItemCountConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetItemCount(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pform = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pform))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetItemCountConditionFunction(pform, 0, afReturnValue);
}
}   // namespace ns_Script_GetItemCount

// @f4 0x1404f7d40  shared/tesforms/gameplay/TESScriptFunctions.cpp:5703
namespace ns_Script_GetComponentCount {
struct ScriptState;
struct ScriptReference;

// Decoder state for a script operand list; the first field is the owning script's cursor.
class TESQuest;

bool Script_ParseParameters(ScriptState* script, void* data, void* limit, int32_t* position, void* arg5, void* arg6, void* arg7, ScriptReference** reference);
ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* cursor, int32_t* position);
bool Script_GetComponentCountConditionFunction(ConditionCheckParams* cursor, ScriptReference* reference, void* container, int32_t* result);

// Reads one reference operand from a script and, when it resolves, applies the operand cursor to it.
bool Script_GetComponentCount(ScriptState* apParameters, void* apCompiledParams, int32_t* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, int32_t* afReturnValue, void* auiOffset)
{
    ScriptReference* pform = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pform))
    {
        return false;
    }
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetComponentCountConditionFunction(&kdata, pform, 0, afReturnValue);
}
}   // namespace ns_Script_GetComponentCount

// @f4 0x1404f7de0  shared/tesforms/gameplay/TESScriptFunctions.cpp:5730
namespace ns_Script_GetKeywordItemCount {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetKeywordItemCountConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetKeywordItemCount(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pkeyword = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pkeyword))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetKeywordItemCountConditionFunction(pkeyword, 0, afReturnValue);
}
}   // namespace ns_Script_GetKeywordItemCount

// @f4 0x1404f7e80  shared/tesforms/gameplay/TESScriptFunctions.cpp:18037
namespace ns_Script_WornApparelHasKeywordCountFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_WornApparelHasKeywordCountConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_WornApparelHasKeywordCountFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pkeyword = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pkeyword))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_WornApparelHasKeywordCountConditionFunction(pkeyword, 0, afReturnValue);
}
}   // namespace ns_Script_WornApparelHasKeywordCountFunction

// @f4 0x1404f7f20  shared/tesforms/gameplay/TESScriptFunctions.cpp:18070
namespace ns_Script_GetItemHealthPercentFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetItemHealthPercentConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetItemHealthPercentFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetItemHealthPercentConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetItemHealthPercentFunction

// @f4 0x1404f7f60  shared/tesforms/gameplay/TESScriptFunctions.cpp:5872
namespace ns_Script_GetGold {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetGoldConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetGold(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetGoldConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetGold

// @f4 0x1404f7fa0  shared/tesforms/gameplay/TESScriptFunctions.cpp:5892
namespace ns_Script_GetSleeping {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetSleepingConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetSleeping(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetSleepingConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetSleeping

// @f4 0x1404f7fe0  shared/tesforms/gameplay/TESScriptFunctions.cpp:5912
namespace ns_Script_GetSitting {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetSittingConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetSitting(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetSittingConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetSitting

// @f4 0x1404f8020  shared/tesforms/gameplay/TESScriptFunctions.cpp:5932
namespace ns_Script_IsCurrentFurnitureRef {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_IsCurrentFurnitureRefConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_IsCurrentFurnitureRef(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pref = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pref))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_IsCurrentFurnitureRefConditionFunction(pref, 0, afReturnValue);
}
}   // namespace ns_Script_IsCurrentFurnitureRef

// @f4 0x1404f80c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:5958
namespace ns_Script_IsCurrentFurnitureObj {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
// Request block filled in place by ConditionCheckParams_ctor_TESObjectREFR (source pointer, then cleared state).
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_IsCurrentFurnitureObjConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_IsCurrentFurnitureObj(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pfurniture = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfurniture))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_IsCurrentFurnitureObjConditionFunction(pfurniture, 0, afReturnValue);
}
}   // namespace ns_Script_IsCurrentFurnitureObj

// @f4 0x1404f8160  shared/tesforms/gameplay/TESScriptFunctions.cpp:5994
namespace ns_Script_CurrentFurnitureHasKeyword {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_CurrentFurnitureHasKeywordConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_CurrentFurnitureHasKeyword(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pkeyword = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pkeyword))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_CurrentFurnitureHasKeywordConditionFunction(pkeyword, 0, afReturnValue);
}
}   // namespace ns_Script_CurrentFurnitureHasKeyword

// @f4 0x1404f8200  shared/tesforms/gameplay/TESScriptFunctions.cpp:6020
namespace ns_Script_GetTalkedToPC {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(LocalState* state, void* source);
void Script_GetTalkedToPCConditionFunction(LocalState* state, int mode, int options, uint64_t value);

void Script_GetTalkedToPC(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    LocalState kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetTalkedToPCConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetTalkedToPC

// @f4 0x1404f8240  shared/tesforms/gameplay/TESScriptFunctions.cpp:6039
namespace ns_Script_GetTalkedToPCParam {
class Script;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void ConditionCheckParams_ctor_TESCondition();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetTalkedToPCConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetTalkedToPCParam)

// src: string in the executable (console command table: GetTalkedToPCParam)
bool Cmd_GetTalkedToPCParam_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESObjectREFR* pTarget = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTarget))
        return false;
    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESCondition();
    return Script_GetTalkedToPCConditionFunction(kdata, pTarget, 0, afReturnValue);
}
}   // namespace ns_Script_GetTalkedToPCParam

// @f4 0x1404f82d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6067
namespace ns_Script_GetQuestRunning {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetQuestRunningConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetQuestRunning(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pQuest = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pQuest))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetQuestRunningConditionFunction(pQuest, 0, afReturnValue);
}
}   // namespace ns_Script_GetQuestRunning

// @f4 0x1404f8370  shared/tesforms/gameplay/TESScriptFunctions.cpp:6094
namespace ns_Script_GetQuestCompleted {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetQuestCompletedConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetQuestCompleted(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pQuest = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pQuest))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetQuestCompletedConditionFunction(pQuest, 0, afReturnValue);
}
}   // namespace ns_Script_GetQuestCompleted

// @f4 0x1404f8410  shared/tesforms/gameplay/TESScriptFunctions.cpp:19487
namespace ns_Script_IsBleedingOutFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_IsBleedingOutConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_IsBleedingOutFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsBleedingOutConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsBleedingOutFunction

// @f4 0x1404f8450  shared/tesforms/gameplay/TESScriptFunctions.cpp:19512
namespace ns_Script_GetNoBleedoutRecoveryFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetNoBleedoutRecoveryConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetNoBleedoutRecoveryFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetNoBleedoutRecoveryConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetNoBleedoutRecoveryFunction

// @f4 0x1404f8490  shared/tesforms/gameplay/TESScriptFunctions.cpp:19537
namespace ns_Script_SetNoBleedoutRecoveryFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetNoBleedoutRecovery)
bool Cmd_SetNoBleedoutRecovery_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* thisObj,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* actor = thisObj ? thisObj->AsActor() : 0;
    int32_t noRecovery = 0;
    if (actor && Script_ParseParameters(apParameters, apCompiledParams, auiOffset, thisObj, apContainer, apScript, apScriptLocals,
            &noRecovery)) {
        actor->SetNoBleedoutRecovery(noRecovery != 0);
        return true;
    }
    return false;
}
}   // namespace ns_Script_SetNoBleedoutRecoveryFunction

// @f4 0x1404f8510  shared/tesforms/gameplay/TESScriptFunctions.cpp:23518
namespace ns_Script_GetAllowFlyingFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetAllowFlyingConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetAllowFlyingFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetAllowFlyingConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetAllowFlyingFunction

// @f4 0x1404f8550  shared/tesforms/gameplay/TESScriptFunctions.cpp:24497
namespace ns_Script_GetCanFlyHereFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetCanFlyHereConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetCanFlyHereFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetCanFlyHereConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetCanFlyHereFunction

// @f4 0x1404f8590  shared/tesforms/gameplay/TESScriptFunctions.cpp:21851
void* Actor_GetCrimeTrackingFaction(StringData* string);
void Actor_SetPlayerResistingArrest(StringData* string, uint8_t flag, void* value);

bool Script_SetResistingArrestFunction(void* apParameters, void* apCompiledParams, StringData* string)
{
    if (string != 0) {
        StringData* target = (string->terminator == 'A') ? string : 0;
        if (target != 0) {
            void* value = Actor_GetCrimeTrackingFaction(target);
            Actor_SetPlayerResistingArrest(target, 1, value);
        }
    }
    return true;
}

// @f4 0x1404f85e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:21882
namespace ns_Script_IsCastingFunction {
class Script;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_IsCastingConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (IsCasting)

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCasting)
bool Cmd_IsCasting_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue, uint32_t& arOffset)
{
    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    const bool casting = Script_IsCastingConditionFunction(kdata, apScriptLocals, 0, arReturnValue);
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Actor %s casting.", casting ? "is" : "is not");
    return casting;
}
}   // namespace ns_Script_IsCastingFunction

// @f4 0x1404f8670  shared/tesforms/gameplay/TESScriptFunctions.cpp:23542
namespace ns_Script_IsScenePackageRunningFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_IsScenePackageRunningConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_IsScenePackageRunningFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsScenePackageRunningConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsScenePackageRunningFunction

// @f4 0x1404f86b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:24360
namespace ns_Script_IsUnlockedDoorFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_IsUnlockedDoorConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_IsUnlockedDoorFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsUnlockedDoorConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsUnlockedDoorFunction

// @f4 0x1404f86f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6120
namespace ns_Script_GetStage {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetStageConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetStage(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pQuest = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pQuest))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetStageConditionFunction(pQuest, 0, afReturnValue);
}
}   // namespace ns_Script_GetStage

// @f4 0x1404f8790  shared/tesforms/gameplay/TESScriptFunctions.cpp:6147
namespace ns_Script_GetStageDone {
class Script;
class TESQuest;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetStageDoneConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetStageDone)

// src: string in the executable (console command table: GetStageDone)
bool Cmd_GetStageDone_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESQuest* pQuest = 0;
    int32_t iIndex = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pQuest, &iIndex))
        return false;

    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return Script_GetStageDoneConditionFunction(kdata, pQuest, (void*)(intptr_t)iIndex, afReturnValue);
}
}   // namespace ns_Script_GetStageDone

// @f4 0x1404f8830  shared/tesforms/gameplay/TESScriptFunctions.cpp:6223
namespace ns_Script_StartQuestFunction {
struct Localm10;
struct Type1_0;
struct Localm18;

struct Localm10
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xf8];
	unsigned int uf8;
};

struct Localm18
{
	unsigned char u0;
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
unsigned __int64 TESQuest_EnsureQuestStarted(Type1_0*, void*, unsigned char);

unsigned char Script_StartQuestFunction(unsigned __int64 apParameters, unsigned __int64 apCompiledParams, unsigned __int64 apRefObject, unsigned __int64 apContainer, unsigned __int64 apScript, unsigned __int64 apScriptLocals, void*, unsigned __int64 auiOffset)
{
	Localm18 bthrowaway;
	Localm10 pquest;
	pquest.p0 = 0;
	unsigned char parseParameters = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest);
	if (!(unsigned char)parseParameters)
	{
	return (unsigned char)parseParameters;
	}
	Type1_0* v0 = pquest.p0;
	unsigned __int64 v2;
	v2 = parseParameters;
	if (v0)
	{
	unsigned __int64 v1;
	v1 = parseParameters;
	if (v0->uf8 == 0xffffffff)
	{
	bthrowaway.u0 = 0;
	unsigned __int64 ensureQuestStarted = TESQuest_EnsureQuestStarted(v0, &bthrowaway, 1);
	v1 = ensureQuestStarted;
	}
	v2 = v1;
	}
	return 1;
}
}   // namespace ns_Script_StartQuestFunction

// @f4 0x1404f88c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6262
namespace ns_Script_StopQuestFunction {
struct ScriptParameter;
struct Script;
struct ScriptLocals;

struct TESQuest
{
    bool NeedsUpdate() const
    {
        const size_t updateFlagsOffset = 0xf4;
        const uint8_t* record = reinterpret_cast<const uint8_t*>(this);
        return (record[updateFlagsOffset] & 1) != 0;
    }
};

bool Script_ParseParameters(const ScriptParameter* parameters, const char* bytecode, uint32_t* offset,
                   TESQuest* subject, TESQuest* container, Script* script,
                   ScriptLocals* locals, TESQuest** target);
void TESQuest_SetEnabled(TESQuest* target, bool needsUpdate);

bool Script_StopQuestFunction(const ScriptParameter* apParameters, const char* apCompiledParams,
                   TESQuest* apRefObject, TESQuest* apContainer, Script* apScript,
                   ScriptLocals* apScriptLocals, double*, unsigned int& auiOffset)
{
    TESQuest* pQuest = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pQuest))
        return false;

    if (pQuest && pQuest->NeedsUpdate())
        TESQuest_SetEnabled(pQuest, false);
    return true;
}
}   // namespace ns_Script_StopQuestFunction

// @f4 0x1404f8940  shared/tesforms/gameplay/TESScriptFunctions.cpp:6176
namespace ns_Script_SetStageFunction {

// echo script results to the console (per thread)
extern __declspec(thread) bool Script_m_bSystemOutput;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// "SetStage ignored - please start the game or go into a cell first"
extern const char str_SetStage_ignored_please_start_the_game_o[];

// set once a game is running (a save loaded or a cell entered)
extern bool Main_bGameSystemsShouldUpdate;

class TESQuest
{
public:
    char pad00[0xf4];
    uint8_t ucFlags;      // +0xf4, bit 0: start game enabled
    char padf5[3];
    int32_t iInstanceID;  // +0xf8
};

namespace REFREventCallbacks
{
    class IEventCallback
    {
    public:
        virtual ~IEventCallback();
        volatile long lRefCount;
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement((long*)&p->lRefCount) == 0)
            delete p;
    }
    T* pObject;
};

// the std::_Func_base of a BSTThreadScrapFunction<void(BSFixedString&)>
class __declspec(novtable) ScrapFunctionImplBase
{
public:
    virtual ScrapFunctionImplBase* _Copy(void* apWhere);
    virtual ScrapFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSFixedString& arString);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);
};

// vftable of the _Func_impl holding SetStageFunction's lambda
extern const void* const std_Func_impl_vftable_lambda_fad6a62d[];

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&)
    {
    }
    ~BSTThreadScrapSTLAllocator() {}

    T* allocate(size_t auiCount);
};

// SetStageFunction's lambda (captures nothing)
struct SetStageLambda
{
};

class __declspec(novtable) Lambdafad6a62dFuncImpl : public ScrapFunctionImplBase
{
public:
    Lambdafad6a62dFuncImpl(const SetStageLambda&) { *(const void**)this = std_Func_impl_vftable_lambda_fad6a62d; }
    Lambdafad6a62dFuncImpl(const SetStageLambda&, const BSTThreadScrapSTLAllocator<void>&) { *(const void**)this = std_Func_impl_vftable_lambda_fad6a62d; }
};

template <class F>
class BSTThreadScrapFunction;

template <>
class BSTThreadScrapFunction<void(BSFixedString&)>
{
public:
    template <class _Fx>
    explicit BSTThreadScrapFunction(_Fx _Func)
    {
        _Reset_alloc(_Func, BSTThreadScrapSTLAllocator<void>());
    }
    ~BSTThreadScrapFunction()
    {
        if (_Impl)
            _Impl->_Delete_this(!_Local());
    }
    template <class _Fty, class _Alloc>
    void _Reset_alloc(const _Fty& _Val, _Alloc _Ax)
    {
        _Do_alloc(_Val, _Ax);
    }
    template <class _Fty, class _Alloc>
    void _Do_alloc(const _Fty& _Val, _Alloc _Ax)
    {
        void* _Vptr = 0;
        Lambdafad6a62dFuncImpl* _Ptr = 0;
        if (sizeof(Lambdafad6a62dFuncImpl) <= sizeof(_Space))
        {
            _Vptr = &_Space;
            _Ptr = ::new (_Vptr) Lambdafad6a62dFuncImpl(_Val);
        }
        else
        {
            BSTThreadScrapSTLAllocator<Lambdafad6a62dFuncImpl> _Al = _Ax;
            _Vptr = _Al.allocate(1);
            _Ptr = ::new (_Vptr) Lambdafad6a62dFuncImpl(_Val, _Al);
        }
        _Impl = _Ptr;
    }
    bool _Local() const { return _Impl == (const void*)&_Space; }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    ScrapFunctionImplBase* _Impl;
};

class GameVM
{
public:
    void SetQuestStage(const TESQuest* apQuest, uint16_t ausStage, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& arspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& arFunctor);
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetStageFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset) throw();
};

// src: PC_PDB_2019 0x1404f8940
bool Script::SetStageFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset) throw()
{
    *(uint32_t*)&afReturnValue = 0;
    TESQuest* pquest = 0;
    int stageIndex = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, &stageIndex))
        return false;
    if (!pquest || (pquest->ucFlags & 1) || pquest->iInstanceID == -1)
    {
        if (!Main_bGameSystemsShouldUpdate)
        {
            pquest = 0;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_SetStage_ignored_please_start_the_game_o);
        }
        if (pquest)
            BSTSingletonSDMBase_pinstanceS_GameVM->SetQuestStage(pquest, (uint16_t)stageIndex, BSTSmartPointer<REFREventCallbacks::IEventCallback>(), BSTThreadScrapFunction<void(BSFixedString&)>(SetStageLambda()));
    }
    return true;
}
}   // namespace ns_Script_SetStageFunction

// @f4 0x1404f8ab0  shared/tesforms/gameplay/TESScriptFunctions.cpp:22155
namespace ns_Script_UpdateQuestInstanceGlobalFunction {
class BGSQuestInstanceText;

// src: RTTI; layout verified from TESGlobal::Load (0x1404df030) and TESGlobal::GetTextForParsedSubTag (0x1404df220).
class TESGlobal : public TESForm
{
public:
    float GetValue() const { return fValue; }

    char* pFormEditorID;          // 0x20 (BSStringT::pData)
    uint16_t sFormEditorIDLen;    // 0x28
    uint16_t sFormEditorIDMaxLen; // 0x2a
    uint32_t pad2C;               // 0x2c
    float fValue;                 // 0x30
};

// src: PC_PDB_2019 0x1405d96c0 (TESQuest::UpdateCurrentInstanceGlobal and TESQuest layout).
class TESQuest : public TESForm
{
public:
    // src: PC_PDB_2019 0x1405d96c0
    bool UpdateCurrentInstanceGlobal(TESGlobal* apGlobal);
    unsigned int GetCurrentInstanceID() const { return uiCurrentInstanceID; }

    unsigned int uiLastVisitorID;                                      // 0x20 (BGSStoryManagerTreeForm)
    unsigned int pad24;                                                // 0x24
    void* pFullNameVftable;                                            // 0x28 (TESFullName / BaseFormComponent)
    BSFixedString cFullName;                                           // 0x30 (TESFullName)
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA; // 0x38
    unsigned int uiCurrentInstanceID;                                  // 0x50
};

// src: PC_PDB_2019 0x141262e90 (ConsoleLog::PrintLine)
class ConsoleLog : public BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 0x141262e90
    void PrintLine(const char* apFormat, ...);
    static ConsoleLog* QInstance();
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;             // src: PC_PDB_2019, ConsoleLog::pinstanceS
extern __declspec(thread) bool Script_m_bSystemOutput; // src: reasoned, per-thread console mode flag

inline ConsoleLog* ConsoleLog::QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_ConsoleLog;
}

// src: PC_PDB_2019 0x1404e37d0, 0x1404f8ab0
class Script : public TESForm
{
public:
    // src: PC_PDB_2019 0x1404e37d0
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        unsigned int& arOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
        Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool UpdateQuestInstanceGlobalFunction(const SCRIPT_PARAMETER* apParameters,
        const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
        Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue, unsigned int& arOffset);
};

// src: PC_PDB_2019 0x1404f8ab0
bool Script::UpdateQuestInstanceGlobalFunction(const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
    Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue, unsigned int& arOffset)
{
    arReturnValue = 0.0f;
    TESQuest* pquest = nullptr;
    TESGlobal* pglobal = nullptr;
    bool bRet = true;
    if (!ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer,
            apScript, apScriptLocals, &pquest, &pglobal))
    {
        bRet = false;
    }
    else
    {
        if (pquest && pquest->UpdateCurrentInstanceGlobal(pglobal))
        {
            arReturnValue = 1.0f;
            if (Script_m_bSystemOutput)
            {
                ConsoleLog::QInstance()->PrintLine("%s[%u].%s >> %.02f",
                    pquest->GetFormEditorID(), pquest->GetCurrentInstanceID(),
                    pglobal->GetFormEditorID(), pglobal->GetValue());
            }
        }
        else if (Script_m_bSystemOutput)
        {
            ConsoleLog::QInstance()->PrintLine("UpdateQuestInstanceGlobal >> FAILED");
        }
    }
    return bRet;
}
}   // namespace ns_Script_UpdateQuestInstanceGlobalFunction

// @f4 0x1404f8c30  shared/tesforms/gameplay/TESScriptFunctions.cpp:6318
namespace ns_Script_GetFactionRankDifference {
class Script;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetFactionRankDifferenceConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetFactionRankDifference)


// src: string in the executable (console command table: GetFactionRankDifference)
bool Cmd_GetFactionRankDifference_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* pfaction = 0;
    TESObjectREFR* pactor = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction,
            &pactor))
        return false;
    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return Script_GetFactionRankDifferenceConditionFunction(kdata, pfaction, pactor, afReturnValue);
}
}   // namespace ns_Script_GetFactionRankDifference

// @f4 0x1404f8cd0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6347
namespace ns_Script_GetAlarmed {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetAlarmedConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetAlarmed(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetAlarmedConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetAlarmed

// @f4 0x1404f8d10  shared/tesforms/gameplay/TESScriptFunctions.cpp:6367
namespace ns_Script_GetIsPleasant {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetIsPleasantConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetIsPleasant(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetIsPleasantConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsPleasant

// @f4 0x1404f8d50  shared/tesforms/gameplay/TESScriptFunctions.cpp:6386
namespace ns_Script_GetIsCloudy {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetIsCloudyConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetIsCloudy(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetIsCloudyConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsCloudy

// @f4 0x1404f8d90  shared/tesforms/gameplay/TESScriptFunctions.cpp:6405
namespace ns_Script_GetIsRaining {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetIsRainingConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetIsRaining(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetIsRainingConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsRaining

// @f4 0x1404f8dd0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6424
namespace ns_Script_GetIsSnowing {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetIsSnowingConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetIsSnowing(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetIsSnowingConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsSnowing

// @f4 0x1404f8e10  shared/tesforms/gameplay/TESScriptFunctions.cpp:6443
namespace ns_Script_GetWindSpeedFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetWindSpeedConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetWindSpeedFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetWindSpeedConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetWindSpeedFunction

// @f4 0x1404f8e50  shared/tesforms/gameplay/TESScriptFunctions.cpp:6462
namespace ns_Script_GetWeatherPercentFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetWeatherPercentConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetWeatherPercentFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetWeatherPercentConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetWeatherPercentFunction

// @f4 0x1404f8e90  shared/tesforms/gameplay/TESScriptFunctions.cpp:6481
namespace ns_Script_GetIsCurrentWeatherFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetIsCurrentWeatherConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetIsCurrentWeatherFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pWeather = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pWeather))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetIsCurrentWeatherConditionFunction(pWeather, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsCurrentWeatherFunction

// @f4 0x1404f8f30  shared/tesforms/gameplay/TESScriptFunctions.cpp:6504
namespace ns_Script_GetAttacked {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetAttackedConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetAttacked(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetAttackedConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetAttacked

// @f4 0x1404f8f70  shared/tesforms/gameplay/TESScriptFunctions.cpp:6524
namespace ns_Script_GetIsCreature {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetIsCreatureConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetIsCreature(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetIsCreatureConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsCreature

// @f4 0x1404f8fb0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6544
namespace ns_Script_GetShouldAttack {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetShouldAttackConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetShouldAttack(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pactor = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pactor))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetShouldAttackConditionFunction(pactor, 0, afReturnValue);
}
}   // namespace ns_Script_GetShouldAttack

// @f4 0x1404f9050  shared/tesforms/gameplay/TESScriptFunctions.cpp:6571
namespace ns_Script_GetShouldHelp {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetShouldHelpConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetShouldHelp(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pactor = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pactor))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetShouldHelpConditionFunction(pactor, 0, afReturnValue);
}
}   // namespace ns_Script_GetShouldHelp

// @f4 0x1404f90f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6598
namespace ns_Script_IsHostileToActorFunction {
struct QueryContext;
struct QueryTarget;
struct QuerySource;
struct QueryResult;
struct QueryFilter;


bool Script_ParseParameters(QueryContext* context, QueryTarget* target, void* options, QuerySource* source, void* first,
                   void* second, void* third, QueryResult** result);
void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* request, QuerySource* source);
bool Script_IsHostileToActorConditionFunction(ConditionCheckParams* request, QueryResult* result, void* reserved, QueryFilter* filter);

// Resolves the query and, when it succeeds, runs a request for the resolved result.
bool Script_IsHostileToActorFunction(QueryContext* apParameters, QueryTarget* apCompiledParams, QuerySource* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                   ScriptLocals* apScriptLocals, QueryFilter* afReturnValue, void* auiOffset)
{
    QueryResult* pactor = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pactor))
    {
        return false;
    }
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsHostileToActorConditionFunction(&kdata, pactor, 0, afReturnValue);
}
}   // namespace ns_Script_IsHostileToActorFunction

// @f4 0x1404f9190  shared/tesforms/gameplay/TESScriptFunctions.cpp:6625
namespace ns_Script_GetInCell {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetInCellConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetInCell(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pcell = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pcell))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetInCellConditionFunction(pcell, 0, afReturnValue);
}
}   // namespace ns_Script_GetInCell

// @f4 0x1404f9230  shared/tesforms/gameplay/TESScriptFunctions.cpp:6653
namespace ns_Script_GetInCellParam {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, ...);

struct QueryBuilder {
    uint8_t unk00[0x70];
};

void ConditionCheckParams_ctor_TESObjectREFR(QueryBuilder* builder, void* c);
bool Script_GetInCellConditionFunction(QueryBuilder* builder, void* second, void* first, void* g);

// Runs the lookup and then the query built for c.
bool Script_GetInCellParam(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset) {
    void* pref = 0;
    void* pcell = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pcell, &pref)) {
        return false;
    }
    QueryBuilder kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetInCellConditionFunction(&kdata, pcell, pref, afReturnValue);
}
}   // namespace ns_Script_GetInCellParam

// @f4 0x1404f92d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6682
namespace ns_Script_GetInWorldspace {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetInWorldspaceConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetInWorldspace(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pworld = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pworld))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetInWorldspaceConditionFunction(pworld, 0, afReturnValue);
}
}   // namespace ns_Script_GetInWorldspace

// @f4 0x1404f9370  shared/tesforms/gameplay/TESScriptFunctions.cpp:6709
namespace ns_Script_SetCellPublicFunction {
struct Localm18;

struct Localm18
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, void*);
unsigned __int64 TESObjectCELL_SetPublic(unsigned __int64, unsigned char);

unsigned char Script_SetCellPublicFunction(unsigned __int64 apParameters, unsigned __int64 apCompiledParams, unsigned __int64 apRefObject, unsigned __int64 apContainer, unsigned __int64 apScript, unsigned __int64 apScriptLocals, void*, unsigned __int64 auiOffset)
{
	Localm18 iFlag;
	iFlag.u8 = 0;
	iFlag.u0 = 0;
	unsigned char parseParameters = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iFlag.u8, &iFlag);
	if (!(unsigned char)parseParameters)
	{
	return (unsigned char)parseParameters;
	}
	unsigned __int64 v0 = iFlag.u8;
	unsigned __int64 v1;
	v1 = parseParameters;
	if (v0)
	{
	unsigned __int64 setPublic = TESObjectCELL_SetPublic(v0, (int)iFlag.u0 > 0);
	v1 = setPublic;
	}
	return 1;
}
}   // namespace ns_Script_SetCellPublicFunction

// @f4 0x1404f93f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6738
namespace ns_Script_GetInSameCell {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetInSameCellConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetInSameCell(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* ptargetref = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ptargetref))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetInSameCellConditionFunction(ptargetref, 0, afReturnValue);
}
}   // namespace ns_Script_GetInSameCell

// @f4 0x1404f9490  shared/tesforms/gameplay/TESScriptFunctions.cpp:6765
namespace ns_Script_GetIsClass {
struct Script;
struct TESClass;


char Script_ParseParameters(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    unsigned int* auiOffset,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    TESClass** apClass);

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* apParams, TESObjectREFR* apRefObject);

char Script_GetIsClassConditionFunction(
    ConditionCheckParams* apParams,
    TESClass* apClass,
    void* apUnused,
    float* afReturnValue);

// Script::GetIsClass  // src: PDB 1.10.155
char Script_GetIsClass(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float& afReturnValue,
    unsigned int& auiOffset)
{
    TESClass* pclass = nullptr;
    ConditionCheckParams kdata;

    char result = Script_ParseParameters(
        apParameters, apCompiledParams, &auiOffset,
        apRefObject, apContainer, apScript, apScriptLocals, &pclass);
    if (result == 0)
        return result;

    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetIsClassConditionFunction(&kdata, pclass, nullptr, &afReturnValue);
}
}   // namespace ns_Script_GetIsClass

// @f4 0x1404f9530  shared/tesforms/gameplay/TESScriptFunctions.cpp:6792
namespace ns_Script_GetIsRace {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetIsRaceConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetIsRace(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* prace = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &prace))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetIsRaceConditionFunction(prace, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsRace

// @f4 0x1404f95d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6819
namespace ns_Script_GetIsCreatureType {
class Script;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetIsCreatureTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIsCreatureType)

// src: string in the executable (console command table: GetIsCreatureType)
bool Cmd_GetIsCreatureType_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t itype = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &itype))
        return false;
    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return Script_GetIsCreatureTypeConditionFunction(kdata, (void*)(intptr_t)itype, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsCreatureType

// @f4 0x1404f9660  shared/tesforms/gameplay/TESScriptFunctions.cpp:6847
namespace ns_Script_GetIsSex {
class Script;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetIsSexConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIsSex)

// src: string in the executable (console command table: GetIsSex)
bool Cmd_GetIsSex_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t esex;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &esex))
        return false;
    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return Script_GetIsSexConditionFunction(kdata, (void*)(intptr_t)esex, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsSex

// @f4 0x1404f96f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6874
namespace ns_Script_GetIsPlayableRace {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetIsPlayableRaceConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetIsPlayableRace(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetIsPlayableRaceConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsPlayableRace

// @f4 0x1404f9730  shared/tesforms/gameplay/TESScriptFunctions.cpp:6893
namespace ns_Script_GetInFaction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetInFactionConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetInFaction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pfaction = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetInFactionConditionFunction(pfaction, 0, afReturnValue);
}
}   // namespace ns_Script_GetInFaction

// @f4 0x1404f97d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6923
namespace ns_Script_GetIsID {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;


ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* context, ObjectReference* subject);
bool Script_ParseParameters(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ObjectReference** references, ObjectReference** target);
bool Script_GetIsIDConditionFunction(ConditionCheckParams* context, ObjectReference* target,
    uint32_t flags, float* result);

bool Script_GetIsID(const ConditionParameters* apParameters, const uint8_t* apCompiledParams,
    ObjectReference* apRefObject, ConditionSource* apContainer, ConditionState* apScript,
    ObjectReference** apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    ObjectReference* pobject = 0;
    const bool extracted = Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pobject);
    if (!extracted)
        return extracted;

    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetIsIDConditionFunction(&kdata, pobject, 0, &afReturnValue);
}
}   // namespace ns_Script_GetIsID

// @f4 0x1404f9870  shared/tesforms/gameplay/TESScriptFunctions.cpp:6979
namespace ns_Script_GetIsChild {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetIsChildConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetIsChild(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetIsChildConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsChild

// @f4 0x1404f98b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:7000
namespace ns_Script_GetIsUsedItem {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetIsUsedItemConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetIsUsedItem(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pobject = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pobject))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetIsUsedItemConditionFunction(pobject, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsUsedItem

// @f4 0x1404f9950  shared/tesforms/gameplay/TESScriptFunctions.cpp:7027
namespace ns_Script_GetIsUsedItemType {
class Script;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetIsUsedItemTypeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIsUsedItemType)

// src: string in the executable (console command table: GetIsUsedItemType)
bool Cmd_GetIsUsedItemType_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    uint8_t formtype;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &formtype))
        return false;
    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return Script_GetIsUsedItemTypeConditionFunction(kdata, (void*)(uintptr_t)formtype, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsUsedItemType

// @f4 0x1404f99e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6951
namespace ns_Script_IsInListFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_IsInListConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_IsInListFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pformlist = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pformlist))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_IsInListConditionFunction(pformlist, 0, afReturnValue);
}
}   // namespace ns_Script_IsInListFunction

// @f4 0x1404f9a80  shared/tesforms/gameplay/TESScriptFunctions.cpp:7054
namespace ns_Script_GetIsRef {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetIsRefConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetIsRef(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pobjRef = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pobjRef))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetIsRefConditionFunction(pobjRef, 0, afReturnValue);
}
}   // namespace ns_Script_GetIsRef

// @f4 0x1404f9b20  shared/tesforms/gameplay/TESScriptFunctions.cpp:7082
namespace ns_Script_GetFactionRank {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetFactionRankConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetFactionRank(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pfaction = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetFactionRankConditionFunction(pfaction, 0, afReturnValue);
}
}   // namespace ns_Script_GetFactionRank

// @f4 0x1404f9bc0  shared/tesforms/gameplay/TESScriptFunctions.cpp:7109
namespace ns_Script_SetFactionRank {


extern Actor* pPlayer_2;                        // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetFactionRank)
bool Cmd_SetFactionRank_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESFaction* pFaction = 0;
    int32_t iRank = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pFaction, &iRank))
        return false;

    afReturnValue = 0;
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    if (actor && pFaction)
        actor->SetFactionRank(pFaction, (int8_t)iRank);
    return true;
}
}   // namespace ns_Script_SetFactionRank

// @f4 0x1404f9c80  shared/tesforms/gameplay/TESScriptFunctions.cpp:7141
namespace ns_Script_ModFactionRank {


extern Actor* pPlayer_2;                        // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ModFactionRank)
bool Cmd_ModFactionRank_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESFaction* pFaction = 0;
    int32_t iModify = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pFaction, &iModify))
        return false;

    afReturnValue = 0;
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    if (actor && pFaction)
        actor->ModFactionRank(pFaction, (int8_t)iModify, actor == pPlayer_2);
    return true;
}
}   // namespace ns_Script_ModFactionRank

// @f4 0x1404f9d50  shared/tesforms/gameplay/TESScriptFunctions.cpp:7173
namespace ns_Script_GetFactionReaction {




// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GetFactionReaction)
bool Cmd_GetFactionReaction_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result, uint32_t& auiOffset)
{
    result = 0;
    TESFaction* pfaction = 0;
    TESFaction* other = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction, &other))
        return false;
    if (pfaction && other) {
        const float reaction = (float)pfaction->GetFactionReaction(other);
        result = reaction;
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%.20s reaction to %.20s is %.1f", pfaction->GetFullName(), other->GetFullName(), reaction);
        }
    }
    return true;
}
}   // namespace ns_Script_GetFactionReaction

// @f4 0x1404f9e90  shared/tesforms/gameplay/TESScriptFunctions.cpp:7206
namespace ns_Script_SetFactionReaction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
// Script_SetFactionReaction: asks Script_ParseParameters (with seven of the eight arguments) for two objects and a 32-bit value; when it
// answers false, so does this function. Otherwise the result is set to 0 and, when both objects came back,
// TESFaction_SetFactionReaction gets them with the value; the answer is then true. The objects are private stand-ins in own words.

class FirstObject;
class SecondObject;

bool Script_ParseParameters(void* first, void* second, void* eighth, void* third, void* fourth, void* fifth, void* sixth,
                   FirstObject** firstObject, SecondObject** secondObject, uint32_t* value);
void TESFaction_SetFactionReaction(FirstObject* firstObject, SecondObject* secondObject, uint32_t value);

bool Script_SetFactionReaction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue,
                   void* auiOffset)
{
    FirstObject* pFaction = 0;
    SecondObject* pFactionTarget = 0;
    uint32_t iReaction = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pFaction, &pFactionTarget, &iReaction))
        return false;
    afReturnValue = 0.0f;
    if (pFactionTarget && pFaction)
        TESFaction_SetFactionReaction(pFaction, pFactionTarget, iReaction);
    return true;
}
}   // namespace ns_Script_SetFactionReaction

// @f4 0x1404f9f30  shared/tesforms/gameplay/TESScriptFunctions.cpp:7314
namespace ns_Script_ModFactionReaction {
struct ScriptCommand;
struct ScriptContext;
struct ScriptObject;
struct ScriptState;
struct ScriptLocals;
struct ScriptArguments;
struct ScriptRunner;
struct Target;
struct Source;

bool Script_ParseParameters(ScriptCommand* command, ScriptContext* context, ScriptRunner* runner,
                   ScriptObject* object, ScriptState* state, ScriptLocals* locals,
                   ScriptArguments* arguments, Target** target, Source** source, uint32_t* count);
void TESFaction_ModFactionReaction(Target* target, Source* source, uint32_t count);

bool Script_ModFactionReaction(ScriptCommand* apParameters, ScriptContext* apCompiledParams, ScriptObject* apRefObject,
                   ScriptState* apContainer, ScriptLocals* apScript, ScriptArguments* apScriptLocals,
                   uint32_t* afReturnValue, ScriptRunner* auiOffset)
{
    Target* pFaction = 0;
    Source* pFactionTarget = 0;
    uint32_t iReaction = 0;
    const bool extracted = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                                         apScript, apScriptLocals, &pFaction, &pFactionTarget, &iReaction);
    if (!extracted)
        return extracted;

    *afReturnValue = 0;
    if (pFactionTarget && pFaction)
        TESFaction_ModFactionReaction(pFaction, pFactionTarget, iReaction);
    return true;
}
}   // namespace ns_Script_ModFactionReaction

// @f4 0x1404f9fd0  shared/tesforms/gameplay/TESScriptFunctions.cpp:7405
namespace ns_Script_GetGlobalValue {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetGlobalValueConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetGlobalValue(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pglobal = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pglobal))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetGlobalValueConditionFunction(pglobal, 0, afReturnValue);
}
}   // namespace ns_Script_GetGlobalValue

// @f4 0x1404fa070  shared/tesforms/gameplay/TESScriptFunctions.cpp:7433
namespace ns_Script_GetRandomPercent {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetRandomPercentConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetRandomPercent(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetRandomPercentConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetRandomPercent

// @f4 0x1404fa0b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:7452
namespace ns_Script_GetLevel {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetLevelConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetLevel(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetLevelConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetLevel

// @f4 0x1404fa0f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9827
namespace ns_Script_GetDayOfWeekFunction {
// Zero-initializes the 0x68-byte working state.  src: traced callee
extern "C" void* ConditionCheckParams_ctor_TESCondition(void* pState);

// Fills the working state and writes the result through pOut.  src: traced
// callee
extern "C" void Script_GetDayOfWeekConditionFunction(void* pState, void* pUnused1, void* pUnused2,
                              void* pOut);

// The 0x68-byte working state.  src: reasoned name
struct WorkingState {
    uint8_t m_pad00[0x68];
};

// Evaluates the state into the seventh argument.  src: reasoned name
//
// The live pointer is the seventh argument, so it arrives on the stack at
// E+0x38 (rsp+0xd0 after the 0x98-byte frame); the first six arguments are
// unused.
void Script_GetDayOfWeekFunction(void* apParameters, void* apCompiledParams, void* apRefObject,
                   void* apContainer, void* apScript, void* apScriptLocals,
                   void* afReturnValue)
{
    WorkingState kdata;

    ConditionCheckParams_ctor_TESCondition(&kdata);
    Script_GetDayOfWeekConditionFunction(&kdata, NULL, NULL, afReturnValue);
}
}   // namespace ns_Script_GetDayOfWeekFunction

// @f4 0x1404fa130  shared/tesforms/gameplay/TESScriptFunctions.cpp:7471
namespace ns_Script_GetDeadCount {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetDeadCountConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetDeadCount(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pactorbase = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pactorbase))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetDeadCountConditionFunction(pactorbase, 0, afReturnValue);
}
}   // namespace ns_Script_GetDeadCount

// @f4 0x1404fa1d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:7498
namespace ns_Script_AddMarkerToMap {


// stand-in: ObjectRefHandle (returned through memory, so it is not a plain struct)
struct ObjectRefHandle {
    ObjectRefHandle();

    uint32_t m_handle;
};

// stand-in: TESObjectREFR (virtuals up to AddChange)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf028(); virtual void vf030(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t changeFlags);   // 68

    MapMarkerData* GetMapMarkerData();     // the reference's map marker data
    ObjectRefHandle GetHandle();    // a handle to the reference
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void SendHUDMessage_ShowHUDMessage(const char* message, const char* sound, bool a3, bool a4);   // shows a HUD message
void TravelMarkerStateChange_NotifyOfChange(const ObjectRefHandle& marker, MapMarkerData* data, uint32_t a3, bool changed);   // reports the marker change

extern const char* sMapMarkerAdded_uValue_str;       // the format of the "marker added" message

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: AddToMap)
bool Cmd_AddToMap_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    bool changed = false;
    TESObjectREFR* pmarker = 0;
    uint32_t iEnableFastTravel = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmarker, &iEnableFastTravel))
        return false;
    if (pmarker && pmarker->GetMapMarkerData()) {
        if (!pmarker->GetMapMarkerData()->GetVisible())
            changed = true;
        pmarker->GetMapMarkerData()->SetVisible(true);
        pmarker->AddChange(0x80000000);
        if (iEnableFastTravel) {
            if (!pmarker->GetMapMarkerData()->GetTravelLoc())
                changed = true;
            pmarker->GetMapMarkerData()->SetTravelLoc(true);
        }
        if (changed) {
            char mapAdded[260];
            const char* format = sMapMarkerAdded_uValue_str;
            FormatTextBuffer(mapAdded, sizeof(mapAdded), format, pmarker->GetMapMarkerData()->GetLocationName());
            SendHUDMessage_ShowHUDMessage(mapAdded, 0, true, true);
            TravelMarkerStateChange_NotifyOfChange(pmarker->GetHandle(), pmarker->GetMapMarkerData(), 0, changed);
        }
    }
    afReturnValue = 1.0f;
    return true;
}
}   // namespace ns_Script_AddMarkerToMap

// @f4 0x1404fa370  shared/tesforms/gameplay/TESScriptFunctions.cpp:7544
namespace ns_Script_StartConversation {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
// Starts a dialogue-style interaction between two references once the target query succeeds.

class ActorState {
public:
    virtual void Unk_000();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual int GetLifeState();  // 120
};

class TESFileArray;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR {
public:
    virtual void Unk_000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk_032();
    virtual void Unk_033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk_04C();
    virtual void Unk_04D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk_070();
    virtual void Unk_071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk_08B();
    virtual void Unk_08C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk_0A1();
    virtual void Unk_0A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk_0B3();
    virtual void Unk_0B4();
    virtual void Unk_0B5();
    virtual void Unk_0B6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void StartInteraction(TESObjectREFR* other, void* first, void* second);  // 7A8
    TESFileArray* SourceFiles_pArray;
    uint32_t formFlags;    // 10
    uint32_t formID;       // 14
    uint16_t sInGameFormFlags;
    uint8_t formType;      // 1A
    uint8_t unk01B;
    uint32_t unk01C;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* pSinksA_pBuffer;
    void* unk070;
    void* unk078;
    void* pPendingRegistersA_pBuffer;
    void* unk088;
    void* unk090;
    void* pPendingUnregistersA_pBuffer;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    TESObjectCELL* pParentCell;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    TESBoundObject* data_pObjectReference;
    void* unk0E8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList_pPtr;
    void* unk108;
    void* unk110;
    void* pPostUpdateDispelList;
    void* unk120;
    ActorState actorState;  // 128
};

class TESForm;
class MovementControllerNPC;
class TESPackage;
class TESFaction;
class TESRace;
class Perks;
class TESQuestStageItem;
class TESWorldSpace;
class PlayerCharacter : public TESObjectREFR {
public:
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* pSinksA_pBuffer;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* pPendingUnregistersA_pBuffer;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* pPendingRegistersA_pBuffer;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController_pPtr;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    void* AVStorage_BaseValuesA_pBuffer;
    void* unk340;
    void* unk348;
    void* AVStorage_ModifiersA_pBuffer;
    void* unk358;
    void* unk360;
    void* unk368;
    BGSDialogueBranch* pExclusiveBranch;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BipedAnim* spBiped_pPtr;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4A0;
    void* unk4A8;
    void* unk4B0;
    void* unk4B8;
    void* unk4C0;
    void* unk4C8;
    void* unk4D0;
    void* unk4D8;
    void* unk4E0;
    void* unk4E8;
    void* unk4F0;
    void* unk4F8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5A0;
    void* unk5A8;
    void* unk5B0;
    void* unk5B8;
    void* unk5C0;
    void* unk5C8;
    void* unk5D0;
    void* unk5D8;
    void* unk5E0;
    void* unk5E8;
    void* unk5F0;
    void* unk5F8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* CrimeGoldMap_pTerminator;
    void* unk658;
    void* CrimeGoldMap_pTable;
    void* unk668;
    void* unk670;
    void* unk678;
    void* StolenItemValueMap_pTerminator;
    void* unk688;
    void* StolenItemValueMap_pTable;
    void* unk698;
    void* unk6A0;
    void* unk6A8;
    void* unk6B0;
    void* unk6B8;
    void* unk6C0;
    void* unk6C8;
    void* unk6D0;
    void* unk6D8;
    void* FactionOwnerFriendsMap_pTerminator;
    void* unk6E8;
    void* FactionOwnerFriendsMap_pTable;
    void* unk6F8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* CurrentMapMarkers_pBuffer;
    void* unk740;
    void* unk748;
    void* VelocityArray_pBuffer;
    void* unk758;
    void* unk760;
    void* RunesCast_pBuffer;
    void* unk770;
    void* unk778;
    void* pAnimationImageSpaceModifierA_pBuffer;
    void* unk788;
    void* unk790;
    void* pAnimationImageSpaceInstanceA_pBuffer;
    void* unk7A0;
    void* unk7A8;
    void* PlayerLights_pBuffer;
    void* unk7B8;
    void* unk7C0;
    TESQuestStageItem* listQuestLog_m_item;
    void* listQuestLog_m_pkNext;
    void* listObjectives_pBuffer;
    void* unk7E0;
    void* unk7E8;
    void* unk7F0;
    void* unk7F8;
    void* unk800;
    void* QuestTargets_pTerminator;
    void* unk810;
    void* QuestTargets_pTable;
    void* unk820;
    void* unk828;
    void* unk830;
    void* CurrentSayOnceInfosMap_pTerminator;
    void* unk840;
    void* CurrentSayOnceInfosMap_pTable;
    void* unk850;
    void* unk858;
    void* unk860;
    void* CurrentSpeechRepeatMap_pTerminator;
    void* unk870;
    void* CurrentSpeechRepeatMap_pTable;
    void* unk880;
    void* DroppedRefList_m_pkNext;
    void* unk890;
    void* unk898;
    void* RandomDoorSpaceMap_m_ppkHashTable;
    void* unk8A8;
    TESWorldSpace* pCachedWorldspace;
    void* unk8B8;
    void* unk8C0;
    void* unk8C8;
    void* unk8D0;
    void* unk8D8;
    void* unk8E0;
    TESWorldSpace* kQueuedTargetLoc_pWorld;
    TESObjectCELL* kQueuedTargetLoc_pInterior;
    DoorTeleportData* kQueuedTargetLoc_pTransitionTel;
    void* unk900;
    void* unk908;
    void* unk910;
    TESObjectREFR* kQueuedTargetLoc_pWalkThroughDoor;
    void* kQueuedTargetLoc_pfnArrivalFunc;
    void* kQueuedTargetLoc_iArrivalFuncData;
    void* unk930;
    void* unk938;
    void* unk940;
    TESWorldSpace* QueuedFlightLoc_pWorld;
    TESObjectCELL* QueuedFlightLoc_pInterior;
    DoorTeleportData* QueuedFlightLoc_pTransitionTel;
    void* unk960;
    void* unk968;
    void* unk970;
    TESObjectREFR* QueuedFlightLoc_pWalkThroughDoor;
    void* QueuedFlightLoc_pfnArrivalFunc;
    void* QueuedFlightLoc_iArrivalFuncData;
    void* unk990;
    void* unk998;
    void* unk9A0;
    void* unk9A8;
    void* unk9B0;
    void* unk9B8;
    BSPathingSolution* pFlightMountPathingSolution;
    TESObjectCELL* pFlightMountPreloadCell;
    void* unk9D0;
    void* RumorTopicInfoList_pBuffer;
    void* unk9E0;
    void* unk9E8;
    void* unk9F0;
    DialoguePackage* pClosestConversation;
    void* lastScene;  // A00
};

struct TESPackage {
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t PackData_iPackFlags;
    uint8_t PackData_cPackType;  // 24
};

// Topic data block used while the interaction is set up.
struct PackageLocation {
    void* unk00;
    void* unk08;
    void* unk10;
    void* pObject;
};

extern PlayerCharacter* pPlayer_2;

bool Script_ParseParameters(void* arg1, void* arg2, void* arg8, TESObjectREFR* speaker, void* arg4, void* arg5, void* arg6,
    TESObjectREFR** target, void** unk29, void** firstTopic, void** secondTopic, bool* flag1, bool* flag2);
void PackageLocation_ctor(PackageLocation* state);
void PackageLocation_SetLocReference(PackageLocation* state, void* topic);
void PackageLocation_dtor(PackageLocation* state);
TESPackage* Actor_GetCurrentPackage(TESObjectREFR* actor);
void TESObjectREFR_ActivateRef(TESObjectREFR* speaker, TESObjectREFR* target, void* topic, int mode, bool a, bool b, bool c);

bool Script_StartConversation(void* apParameters, void* apCompiledParams, TESObjectREFR* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    TESObjectREFR* ptarget = 0;
    void* ptopic = 0;
    void* pLocationSpeaker = 0;
    void* pLocationTarget = 0;
    bool bHeadTrack = true;
    bool bMove = false;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ptarget, &ptopic, &pLocationSpeaker, &pLocationTarget, &bHeadTrack, &bMove))
        return false;
    if (apRefObject && ptarget && !(bool)((apRefObject->formFlags >> 11) & 1) && !(bool)((ptarget->formFlags >> 11) & 1)) {
        PackageLocation tempFirstLoc;
        PackageLocation tempSecondLoc;
        PackageLocation* firstState = 0;
        PackageLocation* secondState = 0;
        PackageLocation_ctor(&tempFirstLoc);
        PackageLocation_ctor(&tempSecondLoc);
        if (pLocationSpeaker) {
            firstState = &tempFirstLoc;
            PackageLocation_SetLocReference(&tempFirstLoc, pLocationSpeaker);
        }
        if (pLocationTarget) {
            secondState = &tempSecondLoc;
            PackageLocation_SetLocReference(&tempSecondLoc, pLocationTarget);
        }
        TESObjectREFR* actor = apRefObject->formType == 0x41 ? apRefObject : 0;
        TESObjectREFR* other = 0;
        if (ptarget && ptarget->formType == 0x41)
            other = ptarget;
        if (actor && other && !(bool)((actor->formFlags >> 11) & 1) && !(bool)((other->formFlags >> 11) & 1) &&
            actor->actorState.GetLifeState() != 7) {
            PlayerCharacter* player = pPlayer_2;
            if (actor == player) {
                TESObjectREFR_ActivateRef(other, player, 0, 1, false, false, false);
            } else {
                actor->StartInteraction(other, firstState, secondState);
                TESPackage* scene = Actor_GetCurrentPackage(actor);
                if (scene && scene->PackData_cPackType == 0x1c)
                    pPlayer_2->lastScene = scene;
            }
        } else {
            TESObjectREFR_ActivateRef(apRefObject, ptarget, 0, 1, false, false, false);
        }
        PackageLocation_dtor(&tempSecondLoc);
        PackageLocation_dtor(&tempFirstLoc);
    }
    return true;
}
}   // namespace ns_Script_StartConversation

// @f4 0x1404fa590  shared/tesforms/gameplay/TESScriptFunctions.cpp:7864
namespace ns_Script_AddTopicFunction {


// stand-in: TESTopic (only the data pointer is used here)
struct TESTopic {
    uint8_t pad00[0x38];
    BGSDialogueBranch* m_data;                  // 38
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: AddTopic)
bool Cmd_AddTopic_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESTopic* ptopic = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ptopic))
        return false;
    if (ptopic)
        ptopic->m_data->uiFlags |= 1;
    return true;
}
}   // namespace ns_Script_AddTopicFunction

// @f4 0x1404fa600  shared/tesforms/gameplay/TESScriptFunctions.cpp:7616
namespace ns_Script_SayFunction {
class AIProcess;
class Actor;
class BGSDefaultObjectManager;
class BSSoundHandle;
class DialogueItem;
class PlayerCharacter;
class Script;
class ScriptLocals;
class TESForm;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;
struct SCRIPT_PARAMETER;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(const BSPointerHandle &h) throw() { this->handle = h.handle; }
  BSPointerHandle(unsigned n) throw() { this->handle = n; }
  BSPointerHandle() throw() { this->handle = 0; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&refCount));
  }
  void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
    if ((count & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned refCount;
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[8];
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  char pad1b[5];
  bool IsDeleted() const { return (formFlags >> 5) & 1; }
  bool IsDisabled() const { return (formFlags >> 11) & 1; }
};

class TESBoundObject : public TESForm {};
class TESNPC : public TESBoundObject {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void RefSlot01();
  virtual void RefSlot02();
  virtual void RefSlot03();
  virtual void RefSlot04();
  virtual void RefSlot05();
  virtual void RefSlot06();
  virtual void RefSlot07();
  virtual void RefSlot08();
  virtual void RefSlot09();
  virtual void RefSlot0a();
  virtual void RefSlot0b();
  virtual void RefSlot0c();
  virtual void RefSlot0d();
  virtual void RefSlot0e();
  virtual void RefSlot0f();
  virtual void RefSlot10();
  virtual void RefSlot11();
  virtual void RefSlot12();
  virtual void RefSlot13();
  virtual void RefSlot14();
  virtual void RefSlot15();
  virtual void RefSlot16();
  virtual void RefSlot17();
  virtual void RefSlot18();
  virtual void RefSlot19();
  virtual void RefSlot1a();
  virtual void RefSlot1b();
  virtual void RefSlot1c();
  virtual void RefSlot1d();
  virtual void RefSlot1e();
  virtual void RefSlot1f();
  virtual void RefSlot20();
  virtual void RefSlot21();
  virtual void RefSlot22();
  virtual void RefSlot23();
  virtual void RefSlot24();
  virtual void RefSlot25();
  virtual void RefSlot26();
  virtual void RefSlot27();
  virtual void RefSlot28();
  virtual void RefSlot29();
  virtual void RefSlot2a();
  virtual void RefSlot2b();
  virtual void RefSlot2c();
  virtual void RefSlot2d();
  virtual void RefSlot2e();
  virtual void RefSlot2f();
  virtual void RefSlot30();
  virtual void RefSlot31();
  virtual void RefSlot32();
  virtual void RefSlot33();
  virtual void RefSlot34();
  virtual void RefSlot35();
  virtual void RefSlot36();
  virtual void RefSlot37();
  virtual void RefSlot38();
  virtual void RefSlot39();
  virtual void RefSlot3a();
  virtual void RefSlot3b();
  virtual void RefSlot3c();
  virtual void RefSlot3d();
  virtual void RefSlot3e();
  virtual void RefSlot3f();
  virtual void RefSlot40();
  virtual void RefSlot41();
  virtual void RefSlot42();
  virtual void RefSlot43();
  virtual void RefSlot44();
  virtual void RefSlot45();
  virtual void RefSlot46();
  virtual void RefSlot47();
  virtual void RefSlot48();
  virtual void RefSlot49();
  virtual void RefSlot4a();
  virtual void RefSlot4b();
  virtual void RefSlot4c();
  virtual void RefSlot4d();
  virtual void RefSlot4e();
  virtual void RefSlot4f();
  virtual void RefSlot50();
  virtual void UpdateSoundCallBack(bool);
  virtual void RefSlot52();
  virtual void RefSlot53();
  virtual void RefSlot54();
  virtual void RefSlot55();
  virtual void RefSlot56();
  virtual void RefSlot57();
  virtual void RefSlot58();
  virtual void RefSlot59();
  virtual void RefSlot5a();
  virtual void RefSlot5b();
  virtual void RefSlot5c();
  virtual void RefSlot5d();
  virtual void RefSlot5e();
  virtual void RefSlot5f();
  virtual void RefSlot60();
  virtual void RefSlot61();
  virtual void RefSlot62();
  virtual void RefSlot63();
  virtual void RefSlot64();
  virtual void RefSlot65();
  virtual void RefSlot66();
  virtual void RefSlot67();
  virtual void RefSlot68();
  virtual void RefSlot69();
  virtual void RefSlot6a();
  virtual void RefSlot6b();
  virtual void RefSlot6c();
  virtual void RefSlot6d();
  virtual void RefSlot6e();
  virtual void RefSlot6f();
  virtual void RefSlot70();
  virtual void RefSlot71();
  virtual void RefSlot72();
  virtual void RefSlot73();
  virtual void RefSlot74();
  virtual void RefSlot75();
  virtual void RefSlot76();
  virtual void RefSlot77();
  virtual void RefSlot78();
  virtual void RefSlot79();
  virtual void RefSlot7a();
  virtual void RefSlot7b();
  virtual void RefSlot7c();
  virtual void RefSlot7d();
  virtual void RefSlot7e();
  virtual void RefSlot7f();
  virtual void RefSlot80();
  virtual void RefSlot81();
  virtual void RefSlot82();
  virtual void RefSlot83();
  virtual void RefSlot84();
  virtual void RefSlot85();
  virtual void RefSlot86();
  virtual void RefSlot87();
  virtual void RefSlot88();
  virtual void RefSlot89();
  virtual void RefSlot8a();
  virtual void RefSlot8b();
  virtual void *Get3D() const;
  virtual void RefSlot8d();
  virtual void RefSlot8e();
  virtual void RefSlot8f();
  virtual void RefSlot90();
  virtual void RefSlot91();
  virtual void RefSlot92();
  virtual void RefSlot93();
  virtual void RefSlot94();
  virtual void RefSlot95();
  virtual void RefSlot96();
  virtual void RefSlot97();
  virtual void RefSlot98();
  virtual void RefSlot99();
  virtual void RefSlot9a();
  virtual void RefSlot9b();
  virtual void RefSlot9c();
  virtual void RefSlot9d();
  virtual void RefSlot9e();
  virtual void RefSlot9f();
  virtual void RefSlota0();
  virtual void RefSlota1();
  virtual void RefSlota2();
  virtual void RefSlota3();
  virtual void RefSlota4();
  virtual void RefSlota5();
  virtual void RefSlota6();
  virtual void RefSlota7();
  virtual void RefSlota8();
  virtual void RefSlota9();
  virtual void SetObjectReference(TESBoundObject *);
  virtual void RefSlotab();
  virtual void RefSlotac();
  virtual void RefSlotad();
  virtual void RefSlotae();
  virtual void RefSlotaf();
  virtual void RefSlotb0();
  virtual void RefSlotb1();
  virtual void RefSlotb2();
  virtual void RefSlotb3();
  virtual void RefSlotb4();
  virtual void RefSlotb5();
  virtual void RefSlotb6();
  virtual void RefSlotb7();
  virtual void RefSlotb8();
  virtual void RefSlotb9();
  virtual void RefSlotba();
  virtual void RefSlotbb();
  virtual void RefSlotbc();
  virtual void RefSlotbd();
  virtual void RefSlotbe();
  virtual void RefSlotbf();
  virtual bool IsDead(bool) const;
  void SetBaseObject(TESBoundObject *obj) throw() { SetObjectReference(obj); }
  char referenceData[0xd0 - 0x30];
  NiPoint3 location;
  static ObjectHandle CreateReference(unsigned char, bool) throw();
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x130 - sizeof(TESObjectREFR)];
  unsigned int actorState;
  char processState[0x300 - 0x134];
  AIProcess *currentProcess;
  char voiceState[0x38c - 0x308];
  float voiceTimer;
};
class PlayerCharacter : public Actor {};
class AIProcess {
public:
  enum HEAD_TRACK_TYPE { ScriptTarget = 4 };
  ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE) const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(const ObjectHandle &h) throw();
  NiPointer() throw() : ptr(0) {}
  NiPointer(const NiPointer &o) throw() : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

// One slot of the handle manager's table.
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // Resolves a handle; a stale handle is cleared.
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.handle = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }

  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

extern PlayerCharacter *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern ObjectHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *) throw();
struct SCRIPT_PARAMETER;
class BGSDefaultObjectManager {
public:
  char objectData[0x628];
  BGSSoundOutput *playerVoice;
};
class TESQuest;
class DialogueItem {
public:
  DialogueItem() throw();
  ~DialogueItem() throw();
  BSTArrayHeapAllocator responseBuffer;
  BSTArrayBase responses;
  TESTopicInfo *pInfo;
  TESTopic *topic;
  TESQuest* speakerData;
  TESObjectREFR* response;
  int responseIndex;
  unsigned short flags;
  bool state;
};
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() throw() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
};
extern bool Script_ParseParameters(struct SCRIPT_PARAMETER const *arg0, char const *arg1,
                          unsigned int &arg2, class TESObjectREFR *arg3,
                          class TESObjectREFR *arg4, class Script *arg5,
                          class ScriptLocals *arg6, ...) throw();
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
extern void AIProcess_ClearLipAnim(AIProcess *self, class Actor *apActor) throw();
extern void AIProcess_ClearDialogTarget(AIProcess *self) throw();
extern int Actor_GetCurrentProcessType(Actor const *self) throw();
extern void AIProcess_ClearScriptHeadTrackTarget(AIProcess *self, class Actor *apForActor) throw();
extern void AIProcess_SetActionHeadTrackTarget(AIProcess *self, class Actor *apForActor,
                          class TESObjectREFR *apRef) throw();
extern void AIProcess_ClearGreetingInfoData(AIProcess *self) throw();
extern bool PlayerCharacter_IsSleepingorResting(PlayerCharacter *self) throw();
extern int Actor_GetProcessLevel(Actor const *self) throw();
extern bool Actor_GetEssential(Actor const *self, bool abIncludeProtected) throw();
extern bool AIProcess_ProcessGreet_TESTopic(AIProcess *self, class Actor *apActor,
                          class TESTopic *apGreetTopic,
                          class TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack) throw();
extern void Actor_VoiceSoundFunctionEx(Actor *self, class BSSoundHandle &arOutHandle,
                          class TESTopic *apTopic, class Actor *apTarget,
                          class BGSSoundOutput *apOutputModel,
                          bool abNeverSubtitle, bool abForceCorrectDuration,
                          bool abSayTo) throw();
extern void Actor_SayToCallBack(void *apContext, bool abSucceeded) throw();
extern bool TESTopic_InitDialogueItem(TESTopic *self, class DialogueItem &arOutItem,
                          class TESObjectREFR *apSpeaker,
                          class TESObjectREFR *apTarget,
                          class TESTopicInfo *apInfo,
                          class TESTopic *apPreviousTopic,
                          void *apConversationList) throw();
extern bool DialogueItem_FirstResponse(DialogueItem *self) throw();
extern void DialogueItem_RunResult(DialogueItem *self, int aeScript,
                          bool abMenuWaiting) throw();
extern void AIProcess_SetDoingSayTo(AIProcess *self, bool abFlag) throw();
extern void TESForm_SetTemporary(TESForm *self) throw();
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *self,
                          class NiPoint3 const &arPoint) throw();
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *self, class TESTopic *apTopic) throw();
extern class DialogueItem *TESTopic_CreateDialogueItem(TESTopic *self,
                                         class TESObjectREFR *apSpeaker,
                                         class TESObjectREFR *apTarget,
                                         class TESTopicInfo *apInfo,
                                         class TESTopic *apPreviousTopic,
                                         void *apConversationList) throw();
extern bool TESTopicInfo_QHasCustomOutputModel(TESTopicInfo const *self) throw();
extern class BGSSoundOutput *TESTopicInfo_GetSoundOutputModel(TESTopicInfo const *self) throw();
extern bool TESObjectREFR_VoiceSoundFunction(TESObjectREFR *self, class BSSoundHandle &arOutHandle,
                          class TESTopic *apTopic, class Actor *apTarget,
                          class BGSSoundOutput const *apOutputModel,
                          class BGSSoundCategory const *apCategory) throw();
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(void *aHandle) throw();
extern void TESObjectREFR_SetSayToTopicInfo(TESObjectREFR *, DialogueItem *, BGSSoundOutput *,
                          BGSSoundCategory *) throw();
class Script {
public:
  static bool SayFunction(const SCRIPT_PARAMETER *, const char *,
                          TESObjectREFR *, TESObjectREFR *, Script *,
                          ScriptLocals *, float &, unsigned &);
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

template <>
inline NiPointer<TESObjectREFR>::NiPointer(const ObjectHandle &h) throw()
    : ptr(0) {
  RefrHandles::GetSmartPointer(h, *this);
}
static inline ObjectHandle HandleFor(TESObjectREFR *ref) throw() {
  if (ref && !(ref->refCount & 0x3ff))
    return ObjectHandle(BSUntypedPointerHandle_21_5_hNull);
  return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
}
// src: PC_PDB_2019 0x1404fa600
bool Script::SayFunction(const SCRIPT_PARAMETER *apParameters,
                         const char *apCompiledParams,
                         TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                         Script *apScript, ScriptLocals *apScriptLocals,
                         float &afReturnValue, unsigned &auiOffset) {
  afReturnValue = 0;
  TESTopic *ptopic = 0;
  int isubtitle = 0;
  TESNPC *pNpc = 0;
  int iPCHead = 0, iAlwaysPlay = 0;
  if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &ptopic, &isubtitle,
                     &pNpc, &iPCHead, &iAlwaysPlay))
    return false;
  bool subtitle = isubtitle != 0;
  BGSSoundOutput *output = iPCHead ? BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().playerVoice : 0;
  bool alwaysPlay = iAlwaysPlay != 0;
  Actor *actor = dynamic_cast<Actor *>(apRefObject);
  if (ptopic) {
    if (actor) {
      if (actor->currentProcess && !actor->IsDead(true)) {
        actor->voiceTimer = -1.0f;
        AIProcess_ClearLipAnim(actor->currentProcess, actor);
        AIProcess_ClearDialogTarget(actor->currentProcess);
        if (Actor_GetCurrentProcessType(actor) == 0) {
          NiPointer<TESObjectREFR> spcurrentScriptTarget(
              actor->currentProcess->GetCurrentHeadTrackTarget(
                  AIProcess::ScriptTarget));
          AIProcess_ClearScriptHeadTrackTarget(actor->currentProcess, actor);
          AIProcess_SetActionHeadTrackTarget(actor->currentProcess, actor,
                        spcurrentScriptTarget.ptr);
          AIProcess_ClearGreetingInfoData(actor->currentProcess);
        } else if (iPCHead) {
          BSSoundHandle aSoundHand;
          Actor_VoiceSoundFunctionEx(actor, aSoundHand, ptopic, actor, output, alwaysPlay,
                        false, true);
          Actor_SayToCallBack((void *)(size_t)actor->formID, true);
          actor->UpdateSoundCallBack(true);
          return true;
        }
        if (!PlayerCharacter_IsSleepingorResting(pPlayer_2) && !Actor_GetProcessLevel(actor) &&
            !(Actor_GetEssential(actor, true) &&
              ((actor->actorState >> 17) & 15) == 7)) {
          AIProcess_ProcessGreet_TESTopic(actor->currentProcess, actor, ptopic, 0, subtitle,
                        false, true, true);
        } else {
          DialogueItem voice;
          if (TESTopic_InitDialogueItem(ptopic, voice, actor, 0, 0, 0, 0)) {
            DialogueItem_FirstResponse(&voice);
            DialogueItem_RunResult(&voice, TIRS_BEGIN, false);
            DialogueItem_RunResult(&voice, TIRS_END, false);
          }
        }
      } else if (actor->currentProcess)
        AIProcess_SetDoingSayTo(actor->currentProcess, false);
    } else if (apRefObject && pNpc) {
      BGSSoundOutput *selected = output;
      ObjectHandle htempactor = TESObjectREFR::CreateReference(0x41, false);
      NiPointer<TESObjectREFR> sptempactor;
      RefrHandles::GetSmartPointer(htempactor, sptempactor);
      Actor *temp = static_cast<Actor *>(sptempactor.ptr);
      TESForm_SetTemporary(temp);
      temp->SetBaseObject(pNpc);
      TESObjectREFR_SetLocationOnReference(temp, apRefObject->location);
      TESObjectREFR_SetSayToTopic(apRefObject, ptopic);
      DialogueItem *item = TESTopic_CreateDialogueItem(ptopic, temp, 0, 0, 0, 0);
      if (item) {
        TESTopicInfo *info;
        if (!selected && (info = item->pInfo) && TESTopicInfo_QHasCustomOutputModel(info))
          selected = TESTopicInfo_GetSoundOutputModel(info);
        TESObjectREFR_SetSayToTopicInfo(apRefObject, item, selected, 0);
      }
      BSSoundHandle aSoundHand;
      TESObjectREFR_VoiceSoundFunction(temp, aSoundHand, ptopic, temp, selected, 0);
      ObjectHandle h = HandleFor(temp);
      BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(&h);
    } else if (apRefObject->Get3D()) {
      TESObjectREFR_SetSayToTopic(apRefObject, ptopic);
      DialogueItem *item = TESTopic_CreateDialogueItem(ptopic, apRefObject, 0, 0, 0, 0);
      if (item) {
        TESTopicInfo *info = item->pInfo;
        if (info && TESTopicInfo_QHasCustomOutputModel(info))
          output = TESTopicInfo_GetSoundOutputModel(info);
        TESObjectREFR_SetSayToTopicInfo(apRefObject, item, output, 0);
      }
      BSSoundHandle aSoundHand;
      TESObjectREFR_VoiceSoundFunction(apRefObject, aSoundHand, ptopic, 0, output, 0);
    }
  }
  return true;
}
}   // namespace ns_Script_SayFunction

// @f4 0x1404faeb0  shared/tesforms/gameplay/TESScriptFunctions.cpp:7847
namespace ns_Script_EvaluatePackageFunction {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t Actor_EvaluatePackage(uint64_t, uint32_t, uint32_t);

extern unsigned char Actor_RTTI_Type_Descriptor[];
extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];

uint8_t Script_EvaluatePackageFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject)
{
    const uint64_t callResult1 = RTDynamicCast(apRefObject, 0, reinterpret_cast<uintptr_t>(TESObjectREFR_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(Actor_RTTI_Type_Descriptor), 0);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 11)) & 1) != 0)) {
            if (!((static_cast<uint8_t>((value2 >> 5)) & 1) != 0)) {
                Actor_EvaluatePackage(callResult1, 0, 0);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_Script_EvaluatePackageFunction

// @f4 0x1404faf10  shared/tesforms/gameplay/TESScriptFunctions.cpp:7830
namespace ns_Script_ResetAIFunction {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t Actor_EvaluatePackage(uint64_t, uint32_t, uint8_t);

extern unsigned char Actor_RTTI_Type_Descriptor[];
extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];

uint8_t Script_ResetAIFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject)
{
    const uint64_t callResult1 = RTDynamicCast(apRefObject, 0, reinterpret_cast<uintptr_t>(TESObjectREFR_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(Actor_RTTI_Type_Descriptor), 0);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 11)) & 1) != 0)) {
            if (!((static_cast<uint8_t>((value2 >> 5)) & 1) != 0)) {
                Actor_EvaluatePackage(callResult1, 0, 1);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_Script_ResetAIFunction

// @f4 0x1404faf70  shared/tesforms/gameplay/TESScriptFunctions.cpp:15939
namespace ns_Script_SendAssaultAlarmFunction {
struct ScriptParam;
struct TESForm;
struct TESObjectREFR;
struct Actor;


struct TESForm {
    uint8_t headerBytes[0x1A];
    uint8_t formType;
    uint8_t tailBytes[0x05];
};

struct TESObjectREFR : public TESForm {
    BSHandleRefObject handleRefObject;
};

struct Actor : public TESObjectREFR {
    uint8_t actorDataBeforeFlags[0x2D0 - sizeof(TESObjectREFR)];
    uint32_t actorFlags;
    uint8_t actorDataBeforeProcess[0x300 - 0x2D4];
    AIProcess* currentProcess;

    bool IsFlag30Set() const {
        return ((actorFlags >> 30) & 1) != 0;
    }

    static Actor* FromRef(TESObjectREFR* ref) {
        return (ref->formType == 0x41) ? static_cast<Actor*>(ref) : nullptr;
    }
};

template <class T>
class NiPointer {
public:
    T* ptr;

    explicit NiPointer(T* adoptedPtr = nullptr) : ptr(adoptedPtr) {}

    ~NiPointer() {
        if (ptr) {
            ptr->handleRefObject.DecRefCount();
        }
    }

    T* Get() const {
        return ptr;
    }
};

struct ObjectRefHandle {
    uint32_t handle;
};

extern "C" bool Script_ParseParameters(const ScriptParam* paramInfo,
                              const char* scriptData,
                              uint32_t& opcodeOffsetPtr,
                              TESObjectREFR* thisObj,
                              TESObjectREFR* containingObj,
                              Script* scriptObj,
                              ScriptLocals* locals,
                              ...);
extern "C" void Actor_AttackAlarm(Actor* actor, Actor* target, bool flag);
extern "C" void AIProcess_EnterCombat(AIProcess* process, Actor* actor, Actor* target, void* extra);
extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ObjectRefHandle& handle, Actor** outRef);
extern "C" ObjectRefHandle* ProcessLists_GetActorRefInHigh_TESFaction(ProcessLists* lists,
                                          ObjectRefHandle* outHandle,
                                          TESForm* form,
                                          bool flag1,
                                          bool flag2);

extern "C" Actor* pPlayer_2;
extern "C" ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// Script command execute handler  // src: reasoned
bool Script_SendAssaultAlarmFunction(const ScriptParam* apParameters,
                   const char* apCompiledParams,
                   TESObjectREFR* thisObj,
                   TESObjectREFR* apContainer,
                   Script* apScript,
                   ScriptLocals* apScriptLocals,
                   double&,
                   uint32_t& auiOffset) {
    Actor* pactor = nullptr;
    TESForm* pfaction = nullptr;

    Script_ParseParameters(apParameters,
                  apCompiledParams,
                  auiOffset,
                  thisObj,
                  apContainer,
                  apScript,
                  apScriptLocals,
                  &pactor,
                  &pfaction);

    if (!thisObj) {
        return true;
    }

    Actor* selfActor = Actor::FromRef(thisObj);
    if (!selfActor) {
        return true;
    }

    if (!pactor && !pfaction) {
        Actor_AttackAlarm(selfActor, pPlayer_2, false);
        if (!selfActor->IsFlag30Set()) {
            AIProcess_EnterCombat(selfActor->currentProcess, selfActor, pPlayer_2, nullptr);
        }
        return true;
    }

    if (pactor && pactor != pPlayer_2) {
        Actor_AttackAlarm(pactor, pPlayer_2, false);
        if (!pactor->IsFlag30Set()) {
            AIProcess_EnterCombat(pactor->currentProcess, pactor, pPlayer_2, nullptr);
        }
        return true;
    }

    if (pfaction) {
        ObjectRefHandle handle;
        const ObjectRefHandle* resolvedHandle =
            ProcessLists_GetActorRefInHigh_TESFaction(BSTSingletonSDMBase_pinstanceS_ProcessLists, &handle, pfaction, true, true);
        Actor* spactor = nullptr;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(*resolvedHandle, &spactor);
        NiPointer<Actor> foundActor(spactor);
        if (foundActor.Get()) {
            Actor_AttackAlarm(foundActor.Get(), pPlayer_2, false);
            if (!foundActor.Get()->IsFlag30Set()) {
                AIProcess_EnterCombat(foundActor.Get()->currentProcess,
                              foundActor.Get(),
                              pPlayer_2,
                              nullptr);
            }
        }
    }

    return true;
}
}   // namespace ns_Script_SendAssaultAlarmFunction

// @f4 0x1404fb240  shared/tesforms/gameplay/TESScriptFunctions.cpp:13101
namespace ns_Script_GetPCMiscStat {
uint64_t Script_ParseParameters(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void ConditionCheckParams_ctor_TESObjectREFR(uint64_t, uint64_t);
void Script_GetPCMiscStatConditionFunction(uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t
Script_GetPCMiscStat(uint64_t apParameters,uint64_t apCompiledParams,uint64_t apRefObject,uint64_t apContainer,
             uint64_t apScript,uint64_t apScriptLocals,uint64_t afReturnValue,uint64_t auiOffset)

{
  char parseParameters;
  uint32_t uistatID [4];
  uint8_t kdata [112];

  uistatID[0] = 0;
  parseParameters = (char)(Script_ParseParameters((uint64_t)(apParameters),(uint64_t)(apCompiledParams),(uint64_t)(auiOffset),(uint64_t)(apRefObject),(uint64_t)(apContainer),(uint64_t)(apScript),(uint64_t)(apScriptLocals),(uint64_t)(uistatID)));
  if (parseParameters == '\0') {
    return 0;
  }
  ConditionCheckParams_ctor_TESObjectREFR((uint64_t)(kdata),(uint64_t)(apRefObject));
  Script_GetPCMiscStatConditionFunction((uint64_t)(kdata),(uint64_t)(uistatID[0]),(uint64_t)(0),(uint64_t)(afReturnValue));
  return 1;
}
}   // namespace ns_Script_GetPCMiscStat

// @f4 0x1404fb2e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:13122
namespace ns_Script_GetPairedAnimationFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetPairedAnimationConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_GetPairedAnimationFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetPairedAnimationConditionFunction(&kdata, 0, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_GetPairedAnimationFunction

// @f4 0x1404fb320  shared/tesforms/gameplay/TESScriptFunctions.cpp:7887
namespace ns_Script_SetAlertFunction {


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetAlert)
bool Cmd_SetAlert_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t iIsAlert = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iIsAlert))
        return false;
    if (apRefObject) {
        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor)
            actor->SetAlert(iIsAlert > 0);
    }
    return true;
}
}   // namespace ns_Script_SetAlertFunction

// @f4 0x1404fb3c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:7919
namespace ns_Script_GetAlertFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetAlertConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetAlertFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetAlertConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetAlertFunction

// @f4 0x1404fb400  shared/tesforms/gameplay/TESScriptFunctions.cpp:7996
namespace ns_Script_LookFunction {
class Script;
class Actor;

// stand-in: ObjectRefHandle (returned through memory, so it is not a plain struct)
struct ObjectRefHandle {
    ObjectRefHandle();

    uint32_t m_handle;
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf028(); virtual void vf030(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t changeFlags);   // 68

    ObjectRefHandle GetHandle();    // a handle to the reference
    void SetTargeted(bool a1);        // marks the reference as looked at

    uint8_t pad08[0xd0 - 0x08];
    NiPoint3 m_position;                // d0
};

ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(TESObjectREFR* ref);  // a handle to a reference

// stand-in: AIProcess (only the look target is used here)
class AIProcess {
public:
    void SetScriptHeadTrackTarget(Actor* actor, TESObjectREFR* target);    // makes the actor look at a target
    void AIProcess_SetPathLookAtTarget(const ObjectRefHandle& target);          // sets the head-tracking target
};

// stand-in: what the actor keeps at +0x100 (its look controller)
class ExtraDataList {
public:
    void ExtraDataList_SetHeadTrackTargetExtra(const ObjectRefHandle& target);          // sets the look target
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void SetLookAtTarget(const NiPoint3& position, float a2, float a3, float a4);  // turns the head toward a point

    uint8_t pade0[0x100 - 0xe0];
    ExtraDataList* m_lookController;  // 100
    uint8_t pad108[0x300 - 0x108];
    AIProcess* m_currentProcess;        // 300
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Look)
bool Cmd_Look_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESObjectREFR* pTarget = 0;
    uint32_t iFaceTarget = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTarget, &iFaceTarget))
        return false;
    if (apRefObject && pTarget) {
        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor && actor->m_currentProcess) {
            if (iFaceTarget == 0) {
                actor->m_currentProcess->SetScriptHeadTrackTarget(actor, pTarget);
                ExtraDataList* look = actor->m_lookController;
                look->ExtraDataList_SetHeadTrackTargetExtra(pTarget->GetHandle());
            } else {
                actor->SetLookAtTarget(pTarget->m_position, FLT_MIN, 1.0f, 1.0f);
                AIProcess* process = actor->m_currentProcess;
                process->AIProcess_SetPathLookAtTarget(BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(pTarget));
                pTarget->SetTargeted(true);
            }
            actor->AddChange(0x80000000);
        }
    }
    return true;
}
}   // namespace ns_Script_LookFunction

// @f4 0x1404fb560  shared/tesforms/gameplay/TESScriptFunctions.cpp:8042
namespace ns_Script_StopLookFunction {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t ExtraDataList_SetHeadTrackTargetExtra(uint64_t, uint64_t);
uint64_t AIProcess_ClearScriptHeadTrackTarget(uint64_t, uint64_t);
uint64_t Actor_ClearLookAtTarget(uint64_t);
uint64_t AIProcess_SetPathLookAtTarget(uint64_t, uint64_t);

extern unsigned char Actor_RTTI_Type_Descriptor[];
extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint8_t Script_StopLookFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject)
{
    uint32_t outputValue1;
    if (!(apRefObject == 0)) {
        const uint64_t callResult481 = RTDynamicCast(apRefObject, 0, reinterpret_cast<uintptr_t>(TESObjectREFR_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(Actor_RTTI_Type_Descriptor), 0);
        if (!(callResult481 == 0)) {
            const uint32_t value611 = BSUntypedPointerHandle_21_5_hNull;
            outputValue1 = value611;
            const uint64_t value761 = *reinterpret_cast<const uint64_t*>(callResult481 + 0x100);
            ExtraDataList_SetHeadTrackTargetExtra(value761, reinterpret_cast<uintptr_t>(&outputValue1));
            const uint64_t value881 = *reinterpret_cast<const uint64_t*>(callResult481 + 0x300);
            if (!(value881 == 0)) {
                AIProcess_ClearScriptHeadTrackTarget(value881, callResult481);
                Actor_ClearLookAtTarget(callResult481);
                const uint32_t value1161 = BSUntypedPointerHandle_21_5_hNull;
                const uint64_t value1221 = *reinterpret_cast<const uint64_t*>(callResult481 + 0x300);
                outputValue1 = value1161;
                AIProcess_SetPathLookAtTarget(value1221, reinterpret_cast<uintptr_t>(&outputValue1));
            }
        }
    }
    return 1;
}
}   // namespace ns_Script_StopLookFunction

// @f4 0x1404fb610  shared/tesforms/gameplay/TESScriptFunctions.cpp:8073
namespace ns_Script_CheckFlagFunction {
uint64_t ScriptLocals_CheckActionFlag(uint64_t, uint64_t, uint32_t);

uint64_t Script_CheckFlagFunction(uint64_t aiFlag, uint64_t apRefObject, uint64_t apActionForm, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (apRefObject == 0) {
        return apActionForm;
    }
    if (apScriptLocals == 0) {
        return apActionForm;
    }
    const uint64_t callResult1 = ScriptLocals_CheckActionFlag(apScriptLocals, apActionForm, static_cast<uint32_t>(aiFlag));
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
    return callResult1;
}
}   // namespace ns_Script_CheckFlagFunction

// @f4 0x1404fb660  shared/tesforms/gameplay/TESScriptFunctions.cpp:8085
namespace ns_Script_OnAddFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pContainer = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pContainer))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pContainer, 1))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnAddFunction

// @f4 0x1404fb710  shared/tesforms/gameplay/TESScriptFunctions.cpp:8179
namespace ns_Script_OnEquipFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pContainer = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pContainer))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pContainer, 2))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnEquipFunction

// @f4 0x1404fb7c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8202
namespace ns_Script_OnUnequipFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pContainer = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pContainer))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pContainer, 8))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnUnequipFunction

// @f4 0x1404fb870  shared/tesforms/gameplay/TESScriptFunctions.cpp:8225
namespace ns_Script_OnDropFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pContainer = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pContainer))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pContainer, 4))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnDropFunction

// @f4 0x1404fb920  shared/tesforms/gameplay/TESScriptFunctions.cpp:8385
namespace ns_Script_OnHitFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pActor = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pActor))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pActor, 128))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnHitFunction

// @f4 0x1404fb9d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8444
namespace ns_Script_OnHitWithFunction {


namespace {
// Sets the return value when a form of the list carries the action flag.  src: PC_PDB_2019 `anonymous-namespace'::CheckFlagFunctor
struct CheckFlagFunctor {
    TESObjectREFR& rRefObject;
    ScriptLocals& rScriptLocals;
    float& rReturnValue;
};
}

// A list of forms.  src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    // ForEachInList<CheckFlagFunctor>.  src: PC_PDB_2019 0x140514ac0
    void ForEachInList(CheckFlagFunctor& arFunc);
};

class Script;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool OnHitWithFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x1404fb9d0
bool Script::OnHitWithFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* phitform = nullptr;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &phitform)) {
        return false;
    }
    if (phitform && phitform->cFormType == 0x5e) {
        CheckFlagFunctor func = { *apRefObject, *apScriptLocals, afReturnValue };
        static_cast<BGSListForm*>(phitform)->ForEachInList(func);
    } else {
        afReturnValue = 0.0f;
        if (apRefObject && apScriptLocals && apScriptLocals->CheckActionFlag(phitform, 0x100)) {
            afReturnValue = 1.0f;
        }
    }
    return true;
}
}   // namespace ns_Script_OnHitWithFunction

// @f4 0x1404fbac0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8478
namespace ns_Script_OnDeathFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pActor = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pActor))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pActor, 16))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnDeathFunction

// @f4 0x1404fbb70  shared/tesforms/gameplay/TESScriptFunctions.cpp:8525
namespace ns_Script_OnMurderFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pActor = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pActor))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pActor, 32))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnMurderFunction

// @f4 0x1404fbc20  shared/tesforms/gameplay/TESScriptFunctions.cpp:8548
namespace ns_Script_OnCombatEndFunction {
uint64_t ScriptLocals_CheckActionFlag(uint64_t, uint32_t, uint32_t);

uint8_t Script_OnCombatEndFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (!(apRefObject == 0)) {
        if (!(apScriptLocals == 0)) {
            const uint64_t callResult1 = ScriptLocals_CheckActionFlag(apScriptLocals, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40));
            if (!(static_cast<uint8_t>(callResult1) == 0)) {
                *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_Script_OnCombatEndFunction

// @f4 0x1404fbc70  shared/tesforms/gameplay/TESScriptFunctions.cpp:8583
namespace ns_Script_OnPackageStartFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pPackage = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pPackage))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pPackage, 512))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnPackageStartFunction

// @f4 0x1404fbd20  shared/tesforms/gameplay/TESScriptFunctions.cpp:8606
namespace ns_Script_OnPackageEndFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pPackage = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pPackage))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pPackage, 1024))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnPackageEndFunction

// @f4 0x1404fbdd0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8629
namespace ns_Script_OnPackageChangeFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pPackage = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pPackage))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pPackage, 2048))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnPackageChangeFunction

// @f4 0x1404fbe80  shared/tesforms/gameplay/TESScriptFunctions.cpp:8652
namespace ns_Script_OnLoadFunction {
uint64_t ScriptLocals_CheckActionFlag(uint64_t, uint32_t, uint32_t);

uint8_t Script_OnLoadFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (!(apRefObject == 0)) {
        if (!(apScriptLocals == 0)) {
            const uint64_t callResult1 = ScriptLocals_CheckActionFlag(apScriptLocals, 0, 0x1000);
            if (!(static_cast<uint8_t>(callResult1) == 0)) {
                *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_Script_OnLoadFunction

// @f4 0x1404fbed0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8680
namespace ns_Script_OnMagicEffectHitFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 peffectSetting = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &peffectSetting))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, peffectSetting, 8192))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnMagicEffectHitFunction

// @f4 0x1404fbf80  shared/tesforms/gameplay/TESScriptFunctions.cpp:8108
namespace ns_Script_OnSellFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pSeller = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pSeller))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pSeller, 16384))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnSellFunction

// @f4 0x1404fc030  shared/tesforms/gameplay/TESScriptFunctions.cpp:8703
namespace ns_Script_OnTriggerFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, void** out);
bool ScriptLocals_CheckActionFlag(void* a, void* b, uint32_t flags);

bool Script_OnTriggerFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, float* afReturnValue, void* auiOffset)
{
    void* pTriggerRef = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTriggerRef))
        return false;
    *afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pTriggerRef, 0x10000000))
            *afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_OnTriggerFunction

// @f4 0x1404fc0e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8726
namespace ns_Script_OnTriggerEnterFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pTriggerRef = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTriggerRef))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pTriggerRef, 536870912))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnTriggerEnterFunction

// @f4 0x1404fc190  shared/tesforms/gameplay/TESScriptFunctions.cpp:8749
namespace ns_Script_OnTriggerLeaveFunction {
// Script::OnTriggerLeaveFunction  // src: PDB 1.10.155
// Called with the script's parameters; parses them, then reports 1.0 in the
// return value when the triggering reference carries the action flag.

struct SCRIPT_PARAMETER;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;

// Script::ParseParameters  // src: PDB 1.10.155
bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int* auiOffset,
                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                   ScriptLocals* apScriptLocals, TESObjectREFR** appTriggerRef);
// ScriptLocals::CheckActionFlag  // src: PDB 1.10.155
bool ScriptLocals_CheckActionFlag(ScriptLocals* apScriptLocals, TESObjectREFR* apTriggerRef, unsigned int auiFlag);

bool Script_OnTriggerLeaveFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                   float* afReturnValue, unsigned int& auiOffset)
{
    TESObjectREFR* pTriggerRef = nullptr;
    bool result = Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript,
                                apScriptLocals, &pTriggerRef);
    if (!result)
        return result;
    *afReturnValue = 0.0f;
    if (apRefObject != nullptr && apScriptLocals != nullptr
        && ScriptLocals_CheckActionFlag(apScriptLocals, pTriggerRef, 0x40000000u))
    {
        *afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_OnTriggerLeaveFunction

// @f4 0x1404fc240  shared/tesforms/gameplay/TESScriptFunctions.cpp:8501
namespace ns_Script_OnStartCombatFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pActor = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pActor))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pActor, 32768))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_OnStartCombatFunction

// @f4 0x1404fc2f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8132
namespace ns_Script_ActorOnEquipFunction {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;
struct ReferenceList;

bool Script_ParseParameters(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ReferenceList* references, ObjectReference** target);
bool ScriptLocals_CheckActionFlag(ReferenceList* references, ObjectReference* target, uint32_t flags);

bool Script_ActorOnEquipFunction(const ConditionParameters* apParameters, const uint8_t* apCompiledParams,
    ObjectReference* apRefObject, ConditionSource* apContainer, ConditionState* apScript,
    ReferenceList* apScriptLocals, float* afReturnValue, unsigned int& auiOffset)
{
    ObjectReference* pObject = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pObject))
        return false;

    *afReturnValue = 0.0f;
    if (apRefObject && apScriptLocals && ScriptLocals_CheckActionFlag(apScriptLocals, pObject, 2))
        *afReturnValue = 1.0f;
    return true;
}
}   // namespace ns_Script_ActorOnEquipFunction

// @f4 0x1404fc3a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8155
namespace ns_Script_ActorOnUnequipFunction {
extern "C" char Script_ParseParameters(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char ScriptLocals_CheckActionFlag(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat(void* apParameters, void* apCompiledParams, __int64 apRefObject, __int64 apContainer,
    __int64 apScript, void* apScriptLocals, float* afReturnValue, __int64 auiOffset)
{
    __int64 pObject = 0;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pObject))
    {
        return 0;
    }

    *afReturnValue = 0.0f;
    if (apRefObject != 0 && apScriptLocals != 0)
    {
        if (ScriptLocals_CheckActionFlag(apScriptLocals, pObject, 8))
        {
            *afReturnValue = 1.0f;
        }
    }
    return 1;
}
}   // namespace ns_Script_ActorOnUnequipFunction

// @f4 0x1404fc450  shared/tesforms/gameplay/TESScriptFunctions.cpp:8666
namespace ns_Script_OnResetFunction {
uint64_t ScriptLocals_CheckActionFlag(uint64_t, uint32_t, uint32_t);

uint8_t Script_OnResetFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (!(apRefObject == 0)) {
        if (!(apScriptLocals == 0)) {
            const uint64_t callResult1 = ScriptLocals_CheckActionFlag(apScriptLocals, 0, 0x80000000u);
            if (!(static_cast<uint8_t>(callResult1) == 0)) {
                *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_Script_OnResetFunction

// @f4 0x1404fc4a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8563
namespace ns_Script_OnSayToDoneFunction {
uint64_t Script_ParseParameters(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t ScriptLocals_CheckActionFlag(uint64_t, uint64_t, uint32_t);

uint8_t Script_OnSayToDoneFunction(uint64_t apParameters, uint64_t apCompiledParams, uint64_t apRefObject, uint64_t apContainer, uint64_t apScript, uint64_t apScriptLocals, uint64_t afReturnValue, uint64_t auiOffset)
{
    uint64_t pTopic;
    pTopic = 0;
    Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, reinterpret_cast<uintptr_t>(&pTopic));
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (!(apRefObject == 0)) {
        if (!(apScriptLocals == 0)) {
            const uint64_t value4 = pTopic;
            const uint64_t callResult2 = ScriptLocals_CheckActionFlag(apScriptLocals, value4, 0x40000);
            if (!(static_cast<uint8_t>(callResult2) == 0)) {
                *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_Script_OnSayToDoneFunction

// @f4 0x1404fc550  shared/tesforms/gameplay/TESScriptFunctions.cpp:8773
namespace ns_Script_EnablePlayerControlsFunction {

// stand-in: an input enable layer
struct BSInputEnableLayer {
    uint32_t m_layerID;                 // 00
};

// stand-in: BSInputEnableManager
class BSInputEnableManager {
public:
    void BSInputEnableManager_AllocateNewLayer(BSInputEnableLayer** layer, const char* name);   // creates an input layer
    void BSInputEnableManager_EnableUserEvent(uint32_t layerID, uint32_t userEvents, bool enable, int32_t context);   // enables user events on a layer
    void BSInputEnableManager_EnableOtherEvent(uint32_t layerID, uint32_t otherEvents, bool enable, int32_t context);  // enables other events on a layer
};

extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;     // the input enable manager singleton
extern BSInputEnableLayer* ScriptUtil_pEnableLayer;       // the input layer of console and old script commands

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: EnablePlayerControls)
bool Cmd_EnablePlayerControls_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    uint32_t imovement = 1;
    uint32_t iactivate = 1;
    uint32_t ifighting = 1;
    uint32_t ipov = 1;
    uint32_t ilooking = 1;
    uint32_t isneaking = 1;
    uint32_t imenu = 1;
    uint32_t ijournal = 1;
    uint32_t ivats = 1;
    uint32_t ifavorites = 1;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &imovement,
            &ifighting, &ipov, &ilooking, &isneaking, &imenu, &iactivate, &ijournal, &ivats, &ifavorites))
        return false;
    uint32_t userEvents = 0;
    uint32_t otherEvents = 0;
    if (imovement)
        userEvents |= 0x401;
    if (ifighting)
        userEvents |= 0x40;
    if (ilooking)
        userEvents |= 2;
    if (isneaking)
        userEvents |= 0x80;
    if (imenu)
        userEvents |= 0x100;
    if (ipov)
        otherEvents |= 8;
    if (ijournal)
        otherEvents |= 1;
    if (iactivate)
        otherEvents |= 2;
    if (ivats)
        otherEvents |= 0x10;
    if (ifavorites)
        otherEvents |= 0x20;
    if (!ScriptUtil_pEnableLayer)
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_AllocateNewLayer(&ScriptUtil_pEnableLayer, "Console/old script system");
    if (ScriptUtil_pEnableLayer) {
        if (userEvents)
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_EnableUserEvent(ScriptUtil_pEnableLayer->m_layerID, userEvents, true, 3);
        if (otherEvents)
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_EnableOtherEvent(ScriptUtil_pEnableLayer->m_layerID, otherEvents, true, 3);
    }
    return true;
}
}   // namespace ns_Script_EnablePlayerControlsFunction

// @f4 0x1404fc740  shared/tesforms/gameplay/TESScriptFunctions.cpp:8825
namespace ns_Script_DisablePlayerControlsFunction {
struct Console;
struct TESObjectREFR;
struct SettingsManager;

struct SettingHandle {
    int id;
};

extern SettingsManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern SettingHandle* ScriptUtil_pEnableLayer;

extern bool Script_ParseParameters(void* context, void* source, Console* console, TESObjectREFR* target, void* argument4,
                          void* argument5, void* argument6, int* flagA, int* flagB, int* flagC, int* flagD,
                          int* flagE, int* flagF, int* flagG, int* flagH, int* flagI, int* flagJ);
extern void BSInputEnableManager_AllocateNewLayer(SettingsManager* manager, SettingHandle** handle, const char* name);
extern void BSInputEnableManager_EnableUserEvent(SettingsManager* manager, int id, uint32_t flags, int unused, int mode);
extern void BSInputEnableManager_EnableOtherEvent(SettingsManager* manager, int id, uint32_t flags, int unused, int mode);

bool Script_DisablePlayerControlsFunction(void* apParameters, void* apCompiledParams, TESObjectREFR* apRefObject, void* apContainer, void* apScript,
                   void* apScriptLocals, float* afReturnValue, Console* auiOffset)
{
    int imovement = 1;
    int iactivate = 1;
    int ifighting = 1;
    int ipov = 0;
    int ilooking = 0;
    int isneaking = 0;
    int imenu = 0;
    int ijournal = 0;
    int ivats = 1;
    int ifavorites = 1;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &imovement, &ifighting, &ipov,
                       &ilooking, &isneaking, &imenu, &iactivate, &ijournal, &ivats, &ifavorites))
        return false;
    uint32_t first = 0;
    if (imovement)
        first = 0x401;
    if (ifighting)
        first |= 0x40;
    if (ilooking)
        first |= 2;
    if (isneaking)
        first |= 0x80;
    if (imenu)
        first |= 0x100;
    uint32_t second = 0;
    if (ipov)
        second = 8;
    if (ijournal)
        second |= 1;
    if (iactivate)
        second |= 2;
    if (ivats)
        second |= 0x10;
    if (ifavorites)
        second |= 0x20;
    if (!ScriptUtil_pEnableLayer)
        BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &ScriptUtil_pEnableLayer, "Console/old script system");
    if (ScriptUtil_pEnableLayer) {
        if (first)
            BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, ScriptUtil_pEnableLayer->id, first, 0, 3);
        if (second)
            BSInputEnableManager_EnableOtherEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, ScriptUtil_pEnableLayer->id, second, 0, 3);
    }
    return true;
}
}   // namespace ns_Script_DisablePlayerControlsFunction

// @f4 0x1404fc920  shared/tesforms/gameplay/TESScriptFunctions.cpp:8876
namespace ns_Script_GetPlayerControlsDisabledFunction {
class Script;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void ConditionCheckParams_ctor_TESCondition();               // the constructor: no subject or target

    uint8_t data[0x70];
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetPlayerControlsDisabledConditionFunction(ConditionCheckParams& params, void* controls, void* param2, float& result);  // the condition

// src: string in the executable (console command table: GetPlayerControlsDisabled)
bool Cmd_GetPlayerControlsDisabled_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
    uint32_t& auiOffset)
{
    uint32_t controls = 0;
    uint32_t imovement = 1;
    uint32_t iactivate = 1;
    uint32_t ifighting = 1;
    uint32_t ipov = 1;
    uint32_t ilooking = 1;
    uint32_t isneaking = 1;
    uint32_t imenu = 1;
    uint32_t ijournal = 1;
    uint32_t ivats = 1;
    uint32_t ifavorites = 1;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &imovement,
            &ifighting, &ipov, &ilooking, &isneaking, &imenu, &iactivate, &ijournal, &ivats, &ifavorites))
        return false;

    if (imovement)
        controls = 0x401;
    if (ifighting)
        controls |= 0x40;
    if (ilooking)
        controls |= 0x2;
    if (isneaking)
        controls |= 0x80;
    if (imenu)
        controls |= 0x100;

    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESCondition();
    Script_GetPlayerControlsDisabledConditionFunction(kdata, (void*)(uintptr_t)controls, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_GetPlayerControlsDisabledFunction

// @f4 0x1404fca80  shared/tesforms/gameplay/TESScriptFunctions.cpp:8918
namespace ns_Script_GetHeadingAngleFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
unsigned char Script_GetHeadingAngleConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_GetHeadingAngleFunction(unsigned __int64 apParameters, unsigned __int64 apCompiledParams, unsigned __int64 apRefObject, unsigned __int64 apContainer, unsigned __int64 apScript, unsigned __int64 apScriptLocals, unsigned __int64 afReturnValue, unsigned __int64 auiOffset)
{
	Localm88 pTarget;
	pTarget.u0 = 0;
	unsigned char parseParameters = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTarget);
	if (!(unsigned char)parseParameters)
	{
	return (unsigned char)parseParameters;
	}
	if (apRefObject)
	{
	if (pTarget.u0)
	{
	ConditionCheckParams_ctor_TESObjectREFR(&pTarget.k10, apRefObject);
	unsigned char headingAngleConditionFunction = Script_GetHeadingAngleConditionFunction(&pTarget.k10, pTarget.u0, 0, afReturnValue);
	return (unsigned char)headingAngleConditionFunction;
	}
	}
	return 1;
}
}   // namespace ns_Script_GetHeadingAngleFunction

// @f4 0x1404fcb30  shared/tesforms/gameplay/TESScriptFunctions.cpp:8997
namespace ns_Script_IsWeaponMagicOutFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_IsWeaponMagicOutConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_IsWeaponMagicOutFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_IsWeaponMagicOutConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsWeaponMagicOutFunction

// @f4 0x1404fcb80  shared/tesforms/gameplay/TESScriptFunctions.cpp:9015
namespace ns_Script_IsWeaponInListFunction {
struct ObjectReference;
struct ScriptEventList;
struct FormList;
struct ConditionTarget;


bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, ...);
ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* context, ObjectReference* subject);
bool Script_IsWeaponInListConditionFunction(ConditionCheckParams* context, FormList* weapons, ConditionTarget* target, float* result);

bool Script_IsWeaponInListFunction(const ScriptParameter* apParameters, const uint8_t* apCompiledParams,
    ObjectReference* apRefObject, ObjectReference* apContainer, Script* apScript,
    ScriptEventList* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    FormList* pformlist = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pformlist))
    {
        return false;
    }

    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsWeaponInListConditionFunction(&kdata, pformlist, 0, &afReturnValue);
}
}   // namespace ns_Script_IsWeaponInListFunction

// @f4 0x1404fccd0  shared/tesforms/gameplay/TESScriptFunctions.cpp:8970
namespace ns_Script_PlayIdleFunction {

// src: RTTI
class TESIdleForm : public TESForm {
};

struct IdleManager;

struct Actor {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01B[0x2e5];
    IdleManager* idleManager;
};

bool Script_ParseParameters(void* arg1, void* arg2, void* arg8, Actor* target, void* arg4, void* arg5, void* arg6,
                   char* buffer, void** extra);
TESForm* TESForm_GetFormByEditorID_char(const char* name);
bool AIProcess_SetupSpecialIdle(IdleManager* manager, Actor* actor, uint32_t type, TESIdleForm* idle,
                   bool queue, void* extra);

// Resolves an idle by name for an actor target and plays it; anything else counts as handled.
bool Script_PlayIdleFunction(void* apParameters, void* apCompiledParams, Actor* target, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue,
                   void* auiOffset)
{
    Actor* actor = nullptr;
    if (target && target->formType == 0x41)
        actor = target;
    void* extra = nullptr;
    if (actor && actor->idleManager) {
        char pidleFormName[0x200];
        if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, target, apContainer, apScript, apScriptLocals, pidleFormName, &extra)) {
            TESIdleForm* idle = dynamic_cast<TESIdleForm*>(TESForm_GetFormByEditorID_char(pidleFormName));
            if (idle) {
                IdleManager* manager = actor->idleManager;
                return AIProcess_SetupSpecialIdle(manager, actor, DO_ACTION_IDLE, idle, true, extra);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_PlayIdleFunction

// @f4 0x1404fcdd0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9039
namespace ns_Script_IsTorchOutFunction {
struct Source;

struct Request
{
    void ConditionCheckParams_ctor_TESObjectREFR(Source* source); // constructor
    bool Script_IsTorchOutConditionFunction(void* unk1, void* unk2, void* result);

    uint64_t unk00[14];
};

// Console function: evaluates the request built from the third argument; succeeds trivially without one.
bool Script_IsTorchOutFunction(void* apParameters, void* apCompiledParams, Source* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Request kdata;
        kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
        return kdata.Script_IsTorchOutConditionFunction(NULL, NULL, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsTorchOutFunction

// @f4 0x1404fce20  shared/tesforms/gameplay/TESScriptFunctions.cpp:9057
namespace ns_Script_IsShieldOutFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_IsShieldOutConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_IsShieldOutFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_IsShieldOutConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsShieldOutFunction

// @f4 0x1404fce70  shared/tesforms/gameplay/TESScriptFunctions.cpp:9076
namespace ns_Script_IsFacingUpFunction {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;


ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* context, ObjectReference* subject);
bool Script_IsFacingUpConditionFunction(ConditionCheckParams* context, ObjectReference* target,
    uint32_t flags, float* result);

bool Script_IsFacingUpFunction(const ConditionParameters*, const uint8_t*, ObjectReference* apRefObject,
    ConditionSource*, ConditionState*, ObjectReference**, float* afReturnValue)
{
    if (apRefObject)
    {
        ConditionCheckParams kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_IsFacingUpConditionFunction(&kdata, 0, 0, afReturnValue);
    }

    return true;
}
}   // namespace ns_Script_IsFacingUpFunction

// @f4 0x1404fcec0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9094
namespace ns_Script_IsLeftUpFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_IsLeftUpConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_IsLeftUpFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_IsLeftUpConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsLeftUpFunction

// @f4 0x1404fcf10  shared/tesforms/gameplay/TESScriptFunctions.cpp:9112
namespace ns_Script_GetKnockedStateFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_GetKnockedStateConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_GetKnockedStateFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetKnockedStateConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetKnockedStateFunction

// @f4 0x1404fcf60  shared/tesforms/gameplay/TESScriptFunctions.cpp:9130
namespace ns_Script_GetKnockStateEnumFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_GetKnockStateEnumConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_GetKnockStateEnumFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetKnockStateEnumConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetKnockStateEnumFunction

// @f4 0x1404fcfb0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9148
namespace ns_Script_GetAttackStateFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_GetAttackStateConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_GetAttackStateFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetAttackStateConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetAttackStateFunction

// @f4 0x1404fd000  shared/tesforms/gameplay/TESScriptFunctions.cpp:9166
namespace ns_Script_GetWeaponAnimTypeFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_GetWeaponAnimTypeConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_GetWeaponAnimTypeFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetWeaponAnimTypeConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetWeaponAnimTypeFunction

// @f4 0x1404fd050  shared/tesforms/gameplay/TESScriptFunctions.cpp:9184
namespace ns_Script_IsWeaponSkillTypeFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	int u0;
	char pad04[0xc];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
unsigned char Script_IsWeaponSkillTypeConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_IsWeaponSkillTypeFunction(unsigned __int64 apParameters, unsigned __int64 apCompiledParams, unsigned __int64 apRefObject, unsigned __int64 apContainer, unsigned __int64 apScript, unsigned __int64 apScriptLocals, unsigned __int64 afReturnValue, unsigned __int64 auiOffset)
{
	Localm88 iActorValueIndex;
	iActorValueIndex.u0 = 0;
	unsigned char parseParameters = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iActorValueIndex);
	if (!(unsigned char)parseParameters)
	{
	return (unsigned char)parseParameters;
	}
	if (apRefObject)
	{
	ConditionCheckParams_ctor_TESObjectREFR(&iActorValueIndex.k10, apRefObject);
	unsigned char weaponSkillTypeConditionFunction = Script_IsWeaponSkillTypeConditionFunction(&iActorValueIndex.k10, iActorValueIndex.u0, 0, afReturnValue);
	return (unsigned char)weaponSkillTypeConditionFunction;
	}
	return 1;
}
}   // namespace ns_Script_IsWeaponSkillTypeFunction

// @f4 0x1404fd0f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9209
namespace ns_Script_GetCurrentAIPackageFunction {
// Script::GetCurrentAIPackageFunction  // src: PDB 1.10.155

struct Script;


extern "C" ConditionCheckParams* __fastcall ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* apParams,
    TESObjectREFR* apRefObject);

extern "C" char __fastcall Script_GetCurrentAIPackageConditionFunction(ConditionCheckParams* apParams, void* apUnk1,
    void* apUnk2, float* afReturnValue);

char __fastcall Script_GetCurrentAIPackageFunction(const void* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float* afReturnValue)
{
    char result;

    if (apRefObject)
    {
        ConditionCheckParams kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        result = Script_GetCurrentAIPackageConditionFunction(&kdata, nullptr, nullptr, afReturnValue);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_Script_GetCurrentAIPackageFunction

// @f4 0x1404fd140  shared/tesforms/gameplay/TESScriptFunctions.cpp:9227
namespace ns_Script_IsWaitingFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_IsWaitingConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_IsWaitingFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_IsWaitingConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsWaitingFunction

// @f4 0x1404fd190  shared/tesforms/gameplay/TESScriptFunctions.cpp:9245
namespace ns_Script_IsIdlePlayingFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_IsIdlePlayingConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_IsIdlePlayingFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_IsIdlePlayingConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsIdlePlayingFunction

// @f4 0x1404fd1e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9434
namespace ns_Script_IsTalkingFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
bool Script_IsTalkingConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_IsTalkingFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    if (apRefObject == nullptr)
        return false;
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsTalkingConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsTalkingFunction

// @f4 0x1404fd230  shared/tesforms/gameplay/TESScriptFunctions.cpp:24525
namespace ns_Script_GetPlayerDialogueInPutFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetPlayerDialogueInPutConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetPlayerDialogueInPutFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetPlayerDialogueInPutConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetPlayerDialogueInPutFunction

// @f4 0x1404fd270  shared/tesforms/gameplay/TESScriptFunctions.cpp:24550
namespace ns_Script_GetPlayerWalkawayFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetPlayerWalkawayConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetPlayerWalkawayFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetPlayerWalkawayConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetPlayerWalkawayFunction

// @f4 0x1404fd2b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:6290
namespace ns_Script_CompleteQuestFunction {
class ScriptLocals;
struct ScriptVM;
struct StackFrame;
struct ScriptObject;
struct CallTarget;
struct CallArgs;
struct CallResult;
struct CreatedObject;

bool Script_ParseParameters(ScriptVM* vm, StackFrame* frame, CallTarget* target, ScriptObject* object, CallArgs* args,
                   CallResult* result, void* callback, CreatedObject** created);
void TESQuest_SetCompleted(CreatedObject* created, bool release);

// Dispatches the call; on success releases the object it created, if any.
bool Script_CompleteQuestFunction(ScriptVM* apParameters, StackFrame* apCompiledParams, ScriptObject* apRefObject, CallArgs* apContainer, CallResult* apScript, ScriptLocals* apScriptLocals,
                   uint32_t afReturnValue, CallTarget* auiOffset)
{
    CreatedObject* pQuest = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pQuest))
        return false;
    if (pQuest)
        TESQuest_SetCompleted(pQuest, true);
    return true;
}
}   // namespace ns_Script_CompleteQuestFunction

// @f4 0x1404fd320  shared/tesforms/gameplay/TESScriptFunctions.cpp:9263
namespace ns_Script_LockFunction {

// stand-in: REFR_LOCK (the lock data of a door or container)
struct REFR_LOCK {
    void SetLocked(bool locked);    // locks or unlocks

    int8_t m_baseLevel;                 // 00
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf028(); virtual void vf030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetHasChanged(bool changed);

    REFR_LOCK* GetLock();         // the reference's lock
    REFR_LOCK* AddLock();         // adds a lock to the reference
    bool GetAction(int32_t state);  // whether the reference's open state is this one
    void BGSOpenCloseForm_SetOpenState(int32_t state, bool snap);  // sets the open state
    void AddLockChange();               // updates the lock's 3D state
    TESObjectREFR* GetTeleport();     // the door on the other side
    const char* GetBaseFullName();        // the reference's display name
    void DoorTeleportData_SetConnectedCellsPublic(TESObjectREFR* from, bool unlocked);    // copies the lock state from the linked door
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: Lock)
bool Cmd_Lock_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* thisObj,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    if (!thisObj)
        return false;
    int32_t level = 0;
    int32_t iLockAsOwner = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, thisObj, apContainer, apScript, apScriptLocals, &level,
            &iLockAsOwner))
        return false;
    if (thisObj->GetAction(OBJECT_ACTION_OPEN))
        thisObj->BGSOpenCloseForm_SetOpenState(0, true);
    REFR_LOCK* lock = thisObj->GetLock();
    if (!lock)
        lock = thisObj->AddLock();
    if (lock) {
        if (level)
            lock->m_baseLevel = (int8_t)level;
        lock->SetLocked(true);
        thisObj->AddLockChange();
        if (iLockAsOwner > 0) {
            TESObjectREFR* door = thisObj->GetTeleport();
            if (door)
                door->DoorTeleportData_SetConnectedCellsPublic(thisObj, false);
        }
        thisObj->SetHasChanged(true);
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        log->PrintLine("Locked %s with lock level %d", thisObj->GetBaseFullName(), level);
    }
    return true;
}
}   // namespace ns_Script_LockFunction

// @f4 0x1404fd480  shared/tesforms/gameplay/TESScriptFunctions.cpp:9320
namespace ns_Script_UnlockFunction {


// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf028(); virtual void vf030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetHasChanged(bool changed);

    REFR_LOCK* GetLock();         // the reference's lock
    void AddLockChange();               // updates the lock's 3D state
    TESObjectREFR* GetTeleport();     // the door on the other side
    const char* GetBaseFullName();        // the reference's display name
    void DoorTeleportData_SetConnectedCellsPublic(TESObjectREFR* from, bool unlocked);    // copies the lock state from the linked door
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: UnLock)
bool Cmd_UnLock_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* thisObj,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    if (!thisObj)
        return false;
    int32_t linkedDoors = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, thisObj, apContainer, apScript, apScriptLocals, &linkedDoors))
        return false;
    REFR_LOCK* lock = thisObj->GetLock();
    if (lock) {
        lock->SetLocked(false);
        thisObj->AddLockChange();
        if (linkedDoors > 0) {
            TESObjectREFR* door = thisObj->GetTeleport();
            if (door)
                door->DoorTeleportData_SetConnectedCellsPublic(thisObj, true);
        }
        thisObj->SetHasChanged(true);
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        log->PrintLine("Unlocked %s ", thisObj->GetBaseFullName());
    }
    return true;
}
}   // namespace ns_Script_UnlockFunction

// @f4 0x1404fd580  shared/tesforms/gameplay/TESScriptFunctions.cpp:9391
namespace ns_Script_GetCrimeFunction {
class Script;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_GetCrimeConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition

// src: string in the executable (console command table: GetCrime)
bool Cmd_GetCrime_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result, uint32_t& auiOffset)
{
    result = 0;
    TESObjectREFR* pCriminal = 0;
    int32_t crimeType = -1;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pCriminal,
            &crimeType))
        return false;

    if (apRefObject) {
        ConditionCheckParams kdata;
        kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
        return Script_GetCrimeConditionFunction(kdata, pCriminal, (void*)(intptr_t)crimeType, result);
    }
    return true;
}
}   // namespace ns_Script_GetCrimeFunction

// @f4 0x1404fd660  shared/tesforms/gameplay/TESScriptFunctions.cpp:9364
namespace ns_Script_GetCrimeKnownFunction {
class Script;

// stand-in: the process lists (only the crime query is used here)
class ProcessLists {
public:
    // whether the witness knows of a crime of this type by the criminal against the victim
    bool IsCrimeinGlobalCrimeList(Actor* victim, Actor* criminal, Actor* witness, uint32_t crimeType, void* param5,
        uint32_t param6);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;                 // the process lists singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GetCrimeKnown)
bool Cmd_GetCrimeKnown_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result, uint32_t& auiOffset)
{
    result = 0;
    uint32_t crimeType = 0;
    Actor* pCriminal = 0;
    Actor* pVictim = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &crimeType,
            &pCriminal, &pVictim))
        return false;

    ProcessLists* processLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    if (processLists->IsCrimeinGlobalCrimeList(pVictim, pCriminal, dynamic_cast<Actor*>(apRefObject), crimeType, 0, 0))
        result = 1.0f;
    return true;
}
}   // namespace ns_Script_GetCrimeKnownFunction

// @f4 0x1404fd770  shared/tesforms/gameplay/TESScriptFunctions.cpp:9420
namespace ns_Script_IsGuard {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
bool Script_IsGuardConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_IsGuard(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    if (apRefObject == nullptr)
        return false;
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsGuardConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsGuard

// @f4 0x1404fd7c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:2247
namespace ns_Script_GetStaminaPercentageFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetStaminaPercentageConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetStaminaPercentageFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetStaminaPercentageConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetStaminaPercentageFunction

// @f4 0x1404fd800  shared/tesforms/gameplay/TESScriptFunctions.cpp:2264
namespace ns_Script_GetHealthPercentageFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetHealthPercentageConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetHealthPercentageFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetHealthPercentageConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetHealthPercentageFunction

// @f4 0x1404fd840  shared/tesforms/gameplay/TESScriptFunctions.cpp:9452
namespace ns_Script_GetCurrentAIProcedureFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_GetCurrentAIProcedureConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_GetCurrentAIProcedureFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetCurrentAIProcedureConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetCurrentAIProcedureFunction

// @f4 0x1404fd890  shared/tesforms/gameplay/TESScriptFunctions.cpp:9470
namespace ns_Script_GetTrespassWarningLevelFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_GetTrespassWarningLevelConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_GetTrespassWarningLevelFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetTrespassWarningLevelConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetTrespassWarningLevelFunction

// @f4 0x1404fd8e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9488
namespace ns_Script_IsTrespassingFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_IsTrespassingConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_IsTrespassingFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_IsTrespassingConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsTrespassingFunction

// @f4 0x1404fd930  shared/tesforms/gameplay/TESScriptFunctions.cpp:9506
namespace ns_Script_IsInMyOwnedCellFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_IsInMyOwnedCellConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_IsInMyOwnedCellFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_IsInMyOwnedCellConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsInMyOwnedCellFunction

// @f4 0x1404fd980  shared/tesforms/gameplay/TESScriptFunctions.cpp:9524
namespace ns_Script_IsContinuingPackagePCNearFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* out, void* src);
bool Script_IsContinuingPackagePCNearConditionFunction(ConditionCheckParams* temp, uint32_t a, uint32_t b, void* arg);

bool Script_IsContinuingPackagePCNearFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        ConditionCheckParams kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_IsContinuingPackagePCNearConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsContinuingPackagePCNearFunction

// @f4 0x1404fd9d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9544
namespace ns_Script_CanHaveFlamesFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_CanHaveFlamesConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_CanHaveFlamesFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_CanHaveFlamesConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_CanHaveFlamesFunction

// @f4 0x1404fda20  shared/tesforms/gameplay/TESScriptFunctions.cpp:9562
namespace ns_Script_HasFlamesFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_HasFlamesConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_HasFlamesFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_HasFlamesConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_HasFlamesFunction

// @f4 0x1404fdb70  shared/tesforms/gameplay/TESScriptFunctions.cpp:9612
namespace ns_Script_RemoveFlamesFunction {
class Script;

// stand-in: NiAVObject (only the virtual at 0x20 is used here)
class NiAVObject {
public:
    virtual void vf00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf18();
    virtual NiAVObject* vf20();         // 20
};

bool TESObjectREFR_RemoveAddonNodes(NiAVObject* object);             // removes the flames attached to a 3D object

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf028();
    virtual void vf030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf190();
    virtual void vf198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf260();
    virtual void vf268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf380();
    virtual void vf388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf458();
    virtual NiAVObject* vf460();        // 460 the current 3D
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: RemoveFlames)
bool Cmd_RemoveFlames_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    if (apRefObject && apRefObject->vf460()) {
        NiAVObject* root = apRefObject->vf460();
        if (root)
            afReturnValue = (float)TESObjectREFR_RemoveAddonNodes(root->vf20());
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("RemoveFlames >> %0.2f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_RemoveFlamesFunction

// @f4 0x1404fdc20  shared/tesforms/gameplay/TESScriptFunctions.cpp:9635
namespace ns_Script_GetOpenStateFunction {
void ConditionCheckParams_ctor_TESObjectREFR(Local* self, void* source);
bool Script_GetOpenStateConditionFunction(Local* self, void* arg1, void* arg2, void* arg3);

bool Script_GetOpenStateFunction(void* apParameters, unsigned int apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    if (apRefObject)
    {
        Local kdata;
        ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
        return Script_GetOpenStateConditionFunction(&kdata, 0, 0, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetOpenStateFunction

// @f4 0x1404fdc70  shared/tesforms/gameplay/TESScriptFunctions.cpp:9755
namespace ns_Script_MoveToFunction {


extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: MoveToMarker)
bool Cmd_MoveToMarker_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESObjectREFR* pTargRef = 0;
    float fX = 0;
    float fY = 0;
    float fZ = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTargRef,
            &fX, &fY, &fZ))
        return false;
    if (pTargRef)
        TaskQueueInterface_pInstance->QueueScriptFunctionCall(0x109e, apRefObject, pTargRef, fX, fY, fZ);
    return true;
}
}   // namespace ns_Script_MoveToFunction

// @f4 0x1404fe220  shared/tesforms/gameplay/TESScriptFunctions.cpp:9786
namespace ns_Script_GetIsCurrentPackageFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
unsigned char Script_GetIsCurrentPackageConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_GetIsCurrentPackageFunction(unsigned __int64 apParameters, unsigned __int64 apCompiledParams, unsigned __int64 apRefObject, unsigned __int64 apContainer, unsigned __int64 apScript, unsigned __int64 apScriptLocals, unsigned __int64 afReturnValue, unsigned __int64 auiOffset)
{
	Localm88 pPackage;
	pPackage.u0 = 0;
	unsigned char parseParameters = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pPackage);
	if (!(unsigned char)parseParameters)
	{
	return (unsigned char)parseParameters;
	}
	if (apRefObject)
	{
	if (pPackage.u0)
	{
	ConditionCheckParams_ctor_TESObjectREFR(&pPackage.k10, apRefObject);
	unsigned char isCurrentPackageConditionFunction = Script_GetIsCurrentPackageConditionFunction(&pPackage.k10, pPackage.u0, 0, afReturnValue);
	return (unsigned char)isCurrentPackageConditionFunction;
	}
	}
	return 1;
}
}   // namespace ns_Script_GetIsCurrentPackageFunction

// @f4 0x1404fe2d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9811
namespace ns_Script_AddFaceAnimNoteFunction {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
void ConsoleLog_PrintLine(void*, const char*);

bool Script_AddFaceAnimNoteFunction()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Add Face Anim Note no longer supported");
    return true;
}
}   // namespace ns_Script_AddFaceAnimNoteFunction

// @f4 0x1404fe300  shared/tesforms/gameplay/TESScriptFunctions.cpp:9851
namespace ns_Script_WakeUpPCFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    bool IsSleeping() const { return (m_flagsdfd & 4) != 0; }
    void InterruptSleep();               // wakes the player up now
    void PlayerCharacter_Sleep(int32_t hours);  // wakes the player up after some hours

    uint8_t pad000[0xdfd];
    uint8_t m_flagsdfd;                 // dfd
};

extern PlayerCharacter* pPlayer_2;              // the player

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: WakeUpPC)
bool Cmd_WakeUpPC_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t iHours = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iHours))
        return false;
    if (pPlayer_2->IsSleeping()) {
        if (iHours < 0)
            iHours = 0;
        if (iHours == 0)
            pPlayer_2->InterruptSleep();
        else
            pPlayer_2->PlayerCharacter_Sleep(iHours);
    }
    return true;
}
}   // namespace ns_Script_WakeUpPCFunction

// @f4 0x1404fe3a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9839
namespace ns_Script_IsPCSleepingFunction {
// Zero-initializes the 0x68-byte working state.  src: traced callee
extern "C" void* ConditionCheckParams_ctor_TESCondition(void* pState);

// Fills the working state and writes the result through pOut.  src: traced
// callee (sibling of Script_GetDayOfWeekConditionFunction)
extern "C" void Script_IsPCSleepingConditionFunction(void* pState, void* pUnused1, void* pUnused2,
                              void* pOut);

// The 0x68-byte working state.  src: reasoned name
struct WorkingState {
    uint8_t m_pad00[0x68];
};

// Evaluates the state into the seventh argument.  src: reasoned name
// (sibling of 0x1404fa0f0; differs only in the filler call)
void Script_IsPCSleepingFunction(void* apParameters, void* apCompiledParams, void* apRefObject,
                   void* apContainer, void* apScript, void* apScriptLocals,
                   void* afReturnValue)
{
    WorkingState kdata;

    ConditionCheckParams_ctor_TESCondition(&kdata);
    Script_IsPCSleepingConditionFunction(&kdata, NULL, NULL, afReturnValue);
}
}   // namespace ns_Script_IsPCSleepingFunction

// @f4 0x1404fe3e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9885
namespace ns_Script_IsPCAMurdererFunction {
// Initialises the scratch record.  src: reasoned name
extern "C" void* ConditionCheckParams_ctor_TESCondition(void* aRecord);

// Fills the scratch record and copies the result to the output.
// src: reasoned name
extern "C" void Script_IsPCAMurdererConditionFunction(void* aRecord, void* a2, void* a3, void* aOut);

// The scratch record.  src: reasoned name
struct Scratch
{
    char m_auData[0x70];
};

// Builds the scratch record and reports it through the output.
// src: reasoned name
void Script_IsPCAMurdererFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue)
{
    Scratch kdata;
    ConditionCheckParams_ctor_TESCondition(&kdata);
    Script_IsPCAMurdererConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsPCAMurdererFunction

// @f4 0x1404fe420  shared/tesforms/gameplay/TESScriptFunctions.cpp:9897
namespace ns_Script_SetCombatStyleFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void SetCombatStyle(TESCombatStyle* style);  // sets the combat style of the actor
    void ReDressIfNeeded(bool arg);       // refreshes the combat controller
    bool IsInCombat() const { return ((m_flags2d0 >> 26) & 1) != 0; }

    uint8_t pad008[0x2d0 - 0x08];
    uint32_t m_flags2d0;                // 2d0
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetCombatStyle)
bool Cmd_SetCombatStyle_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESCombatStyle* pcombatStyle = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pcombatStyle))
        return false;
    if (apRefObject) {
        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor) {
            actor->SetCombatStyle(pcombatStyle);
            if (actor->IsInCombat())
                actor->ReDressIfNeeded(false);
        }
    }
    return true;
}
}   // namespace ns_Script_SetCombatStyleFunction

// @f4 0x1404fe4e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:9935
namespace ns_Script_SelectPlayerSpellFunction {


// stand-in: a SpellItem up to its TESFullName component
class SpellItemBase : public TESForm {
public:
    uint8_t pad20[0x68 - 0x20];
};


// stand-in: SpellItem
class SpellItem : public SpellItemBase, public TESFullName {};

// stand-in: ActorEquipManager (only the spell equip is used here)
class ActorEquipManager {
public:
    void EquipSpell(Actor* actor, SpellItem* spell, uint32_t slot);  // equips a spell in a hand
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;            // the equip manager singleton
extern Actor* pPlayer_2;                        // the player


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SelectPlayerSpell)
bool Cmd_SelectPlayerSpell_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* pparamForm = 0;
    uint32_t iwhichHand = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pparamForm, &iwhichHand))
        return false;
    if (pparamForm && iwhichHand <= 3) {
        SpellItem* spell = dynamic_cast<SpellItem*>(pparamForm);
        if (spell)
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipSpell(pPlayer_2, spell, iwhichHand);
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Player %s Spell set to %s", iwhichHand == 0 ? "Left" : "Right",
                !spell ? "NONE" : spell->GetFullName());
    }
    return true;
}
}   // namespace ns_Script_SelectPlayerSpellFunction

// @f4 0x1404fe600  shared/tesforms/gameplay/TESScriptFunctions.cpp:9978
namespace ns_Script_EquipSpellFunction {




// The form part of a spell up to its name (MagicItem and its bases).
class MagicItemBase : public TESForm
{
public:
    char cData20[0x68 - 0x20];
};

// src: PC_PDB_2019 (SpellItem: its TESFullName at 0x68)
class SpellItem : public MagicItemBase, public TESFullName
{
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    enum
    {
        FORM_TYPE_ACHR = 0x41
    };

    const char* GetBaseFullName() const;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
};

namespace MagicSystem
{
    enum CastingSource
    {
        CASTING_SOURCE_LEFT_HAND = 0,
        CASTING_SOURCE_RIGHT_HAND = 1,
        CASTING_SOURCE_VOICE = 2,
        CASTING_SOURCE_INSTANT = 3
    };
}

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    bool EquipSpell(Actor* apActor, SpellItem* apSpell, MagicSystem::CastingSource aeSource);
};

// src: PC_PDB_2019 (ConsoleLog)
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;          // the equip manager
extern PlayerCharacter* pPlayer_2;            // the player
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                 // the console log
extern __declspec(thread) bool Script_m_bSystemOutput;     // the thread's script runs from the console
extern const char str_NONE[];                // "NONE"
extern const char str_Left[];                // "Left"
extern const char str_Right[];                // "Right"
extern const char str_s_s_Spell_set_to_s[];                // "%s %s Spell set to %s"

// src: PC_PDB_2019 (Script)
class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool EquipSpellFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset);
};

// The EquipSpell console command: puts the spell in the given hand (casting source) and reports it in the console.
// src: PC_PDB_2019 0x1404fe600
bool Script::EquipSpellFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = true;
    Actor* pActor = apRefObject->cFormType == TESObjectREFR::FORM_TYPE_ACHR ? static_cast<Actor*>(apRefObject) : 0;
    if (pActor)
    {
        TESForm* pparamForm = 0;
        unsigned int iwhichHand = 0;
        if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pparamForm, &iwhichHand))
        {
            if (pparamForm && iwhichHand <= MagicSystem::CASTING_SOURCE_INSTANT)
            {
                SpellItem* pSpell = dynamic_cast<SpellItem*>(pparamForm);
                if (pSpell)
                    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipSpell(pPlayer_2, pSpell, static_cast<MagicSystem::CastingSource>(iwhichHand));
                if (Script_m_bSystemOutput)
                {
                    const char* pSpellName;
                    if (!pSpell)
                        pSpellName = str_NONE;
                    else
                        pSpellName = pSpell->GetFullName();
                    ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    const char* pHand = iwhichHand == MagicSystem::CASTING_SOURCE_LEFT_HAND ? str_Left : str_Right;
                    pLog->PrintLine(str_s_s_Spell_set_to_s, pActor->GetBaseFullName(), pHand, pSpellName);
                }
            }
        }
        else
            bResult = false;
    }
    return bResult;
}
}   // namespace ns_Script_EquipSpellFunction

// @f4 0x1404fe8e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:5844
namespace ns_Script_GetEquippedFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetEquippedConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetEquippedFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pObject = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pObject))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetEquippedConditionFunction(pObject, 0, afReturnValue);
}
}   // namespace ns_Script_GetEquippedFunction

// @f4 0x1404fe980  shared/tesforms/gameplay/TESScriptFunctions.cpp:10159
namespace ns_Script_WaitFunction {
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    uint8_t unk008[0xF8];
    ExtraDataList*   extraList; // 0x100
    uint8_t unk108[0x8];
};

class Actor : public TESObjectREFR
{
public:
    uint8_t unk110[0x1F0];
    AIProcess*   currentProcess; // 0x300
};

struct TESPackage
{
    uint8_t unk00[0x24];
    uint8_t procedureType; // 0x24
};

bool        Script_ParseParameters(const void* paramInfo, const void* scriptData, uint32_t* opcodeOffsetPtr,
                          TESObjectREFR* thisObj, TESObjectREFR* containingObj, void* scriptObj, void* locals, ...);
TESPackage* Actor_GetPackageSetAsPcurrent(Actor* actor);
TESPackage* ExtraDataList_GetPackageExtra(void* extraList);
void        TESPackage_SetWaiting(TESPackage* package, bool enable);
void        AIProcess_SetProcedureIndexRunning(void* process, int32_t value);

// Execute handler of the "Wait" script command (one Package parameter): when the calling actor is running that
// package, updates it (and for procedure type 2 the actor's process) according to its procedure type.
// src: STRING "Wait" (script command table entry; named after the Fallout 3 / New Vegas command handlers)
bool Cmd_Wait_Execute(const void* apParameters, const void* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                      void* apScript, void* apScriptLocals, double* afReturnValue, uint32_t* auiOffset)
{
    TESPackage* pPackage = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pPackage))
        return false;

    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    if (actor && pPackage)
    {
        if (Actor_GetPackageSetAsPcurrent(actor) == pPackage || ExtraDataList_GetPackageExtra(actor->extraList) == pPackage)
        {
            uint8_t type = pPackage->procedureType;
            if (type == 2)
            {
                TESPackage_SetWaiting(pPackage, true);
                AIProcess_SetProcedureIndexRunning(actor->currentProcess, 2);
            }
            else if (type == 7 || type == 1)
            {
                TESPackage_SetWaiting(pPackage, true);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_WaitFunction

// @f4 0x1404fec30  shared/tesforms/gameplay/TESScriptFunctions.cpp:10146
namespace ns_Script_IsSwimming {
// Builds a temporary reference wrapper (0x68 bytes: the form in the first slot,
// zeroed scratch fields after it) and asks whether the referenced actor is
// swimming; when it is, the reported value at out is set to 1.0.
void ConditionCheckParams_ctor_TESObjectREFR(void* self, void* form);
bool Script_IsSwimmingConditionFunction(void* self, int32_t unused1, int32_t unused2, float* out);

bool Script_IsSwimming(void* apParameters, void* apCompiledParams, void* apRefObject, int32_t apContainer, int32_t apScript, int32_t apScriptLocals, float* afReturnValue)
{
    if (!apRefObject)
        return false;

    uint8_t kdata[0x68];
    ConditionCheckParams_ctor_TESObjectREFR(kdata, apRefObject);
    return Script_IsSwimmingConditionFunction(kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsSwimming

// @f4 0x1404fec80  shared/tesforms/gameplay/TESScriptFunctions.cpp:10254
namespace ns_Script_GetPlayerSleepHours {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter (only the fields used here)
struct PlayerCharacter {
    uint8_t pad000[0xb6c];
    uint32_t m_sleepSeconds;            // b6c
    uint8_t padb70[0xbac - 0xb70];
    int32_t m_amountSoldStolen;         // bac
    uint8_t padbb0[0xdfc - 0xbb0];
    uint8_t m_flagsDFC;                 // dfc (bit 5: show quest items)
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern PlayerCharacter* pPlayer_2;              // the player

// src: string in the executable (console command table: GetPCSleepHours)
bool Cmd_GetPCSleepHours_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    afReturnValue = (float)(int32_t)((pPlayer_2->m_sleepSeconds + 3599) / 3600);
    return true;
}
}   // namespace ns_Script_GetPlayerSleepHours

// @f4 0x1404fecc0  shared/tesforms/gameplay/TESScriptFunctions.cpp:10267
namespace ns_Script_SetPlayerSleepHours {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
extern void* pPlayer_2;

struct ResultData
{
    uint32_t unknown000;
};

bool Script_ParseParameters(void* object, void* parent, void* target, void* source, void* entry, void* buffer, void* context, ResultData* result);
void PlayerCharacter_Sleep(void* manager, uint32_t value);

bool Script_SetPlayerSleepHours(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    ResultData inumber;
    inumber.unknown000 = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &inumber))
        return false;
    PlayerCharacter_Sleep(pPlayer_2, inumber.unknown000);
    return true;
}
}   // namespace ns_Script_SetPlayerSleepHours

// @f4 0x1404fed30  shared/tesforms/gameplay/TESScriptFunctions.cpp:10286
namespace ns_Script_GetAmountStolenSoldFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetAmountStolenSoldConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_GetAmountStolenSoldFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetAmountStolenSoldConditionFunction(&kdata, 0, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_GetAmountStolenSoldFunction

// @f4 0x1404fed70  shared/tesforms/gameplay/TESScriptFunctions.cpp:10300
namespace ns_Script_ModAmountStolenSoldFunction {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter (only the fields used here)
struct PlayerCharacter {
    uint8_t pad000[0xb6c];
    uint32_t m_sleepSeconds;            // b6c
    uint8_t padb70[0xbac - 0xb70];
    int32_t m_amountSoldStolen;         // bac
    uint8_t padbb0[0xdfc - 0xbb0];
    uint8_t m_flagsDFC;                 // dfc (bit 5: show quest items)
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern PlayerCharacter* pPlayer_2;              // the player

// src: string in the executable (console command table: ModAmountSoldStolen)
bool Cmd_ModAmountSoldStolen_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t inumber = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &inumber))
        return false;
    pPlayer_2->m_amountSoldStolen += inumber;
    return true;
}
}   // namespace ns_Script_ModAmountStolenSoldFunction

// @f4 0x1404fede0  shared/tesforms/gameplay/TESScriptFunctions.cpp:10319
namespace ns_Script_GetPCExpelledFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
void Script_GetPCExpelledConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_GetPCExpelledFunction(unsigned __int64 apParameters, unsigned __int64 apCompiledParams, unsigned __int64 apRefObject, unsigned __int64 apContainer, unsigned __int64 apScript, unsigned __int64 apScriptLocals, unsigned __int64 afReturnValue, unsigned __int64 auiOffset)
{
	Localm88 pfaction;
	pfaction.u0 = 0;
	unsigned char parseParameters = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction);
	if (!(unsigned char)parseParameters)
	{
	return (unsigned char)parseParameters;
	}
	ConditionCheckParams_ctor_TESObjectREFR(&pfaction.k10, apRefObject);
	Script_GetPCExpelledConditionFunction(&pfaction.k10, pfaction.u0, 0, afReturnValue);
	return 1;
}
}   // namespace ns_Script_GetPCExpelledFunction

// @f4 0x1404fee80  shared/tesforms/gameplay/TESScriptFunctions.cpp:10339
namespace ns_Script_SetPCExpelledFunction {


// stand-in: the object TESObjectCELL_GetOwner runs on
class FactionStateHolder {
public:
    void TESObjectCELL_GetOwner();               // refreshes after a faction change
};

// stand-in: the singleton at pPlayer_2
struct FactionManager {
    uint8_t pad00[0xb8];
    FactionStateHolder* m_b8;           // b8
};

extern FactionManager* pPlayer_2;

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPCExpelled)
bool Cmd_SetPCExpelled_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESFaction* pfaction = 0;
    int32_t ivalue = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction, &ivalue))
        return false;
    if (pfaction) {
        if (ivalue) {
            pfaction->SetFlag(4, true);
            FactionStateHolder* holder = pPlayer_2->m_b8;
            if (holder) {
                holder->TESObjectCELL_GetOwner();
                return true;
            }
        } else {
            pfaction->SetFlag(4, false);
        }
    }
    return true;
}
}   // namespace ns_Script_SetPCExpelledFunction

// @f4 0x1404fef30  shared/tesforms/gameplay/TESScriptFunctions.cpp:10403
namespace ns_Script_GetPCFactionMurderFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
void Script_GetPCFactionMurderConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_GetPCFactionMurderFunction(unsigned __int64 apParameters, unsigned __int64 apCompiledParams, unsigned __int64 apRefObject, unsigned __int64 apContainer, unsigned __int64 apScript, unsigned __int64 apScriptLocals, unsigned __int64 afReturnValue, unsigned __int64 auiOffset)
{
	Localm88 pfaction;
	pfaction.u0 = 0;
	unsigned char parseParameters = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction);
	if (!(unsigned char)parseParameters)
	{
	return (unsigned char)parseParameters;
	}
	ConditionCheckParams_ctor_TESObjectREFR(&pfaction.k10, apRefObject);
	Script_GetPCFactionMurderConditionFunction(&pfaction.k10, pfaction.u0, 0, afReturnValue);
	return 1;
}
}   // namespace ns_Script_GetPCFactionMurderFunction

// @f4 0x1404fefd0  shared/tesforms/gameplay/TESScriptFunctions.cpp:10426
namespace ns_Script_SetPCFactionMurderFunction {


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPCFactionMurder)
bool Cmd_SetPCFactionMurder_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESFaction* pfaction = 0;
    int32_t ivalue = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction,
            &ivalue))
        return false;
    if (pfaction) {
        if (ivalue)
            pfaction->SetFlag(0x20, true);
        else
            pfaction->SetFlag(0x20, false);
    }
    return true;
}
}   // namespace ns_Script_SetPCFactionMurderFunction

// @f4 0x1404ff060  shared/tesforms/gameplay/TESScriptFunctions.cpp:10453
namespace ns_Script_GetPlayerEnemyofFactionFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
void Script_GetPlayerEnemyofFactionConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_GetPlayerEnemyofFactionFunction(unsigned __int64 apParameters, unsigned __int64 apCompiledParams, unsigned __int64 apRefObject, unsigned __int64 apContainer, unsigned __int64 apScript, unsigned __int64 apScriptLocals, unsigned __int64 afReturnValue, unsigned __int64 auiOffset)
{
	Localm88 pfaction;
	pfaction.u0 = 0;
	unsigned char parseParameters = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction);
	if (!(unsigned char)parseParameters)
	{
	return (unsigned char)parseParameters;
	}
	ConditionCheckParams_ctor_TESObjectREFR(&pfaction.k10, apRefObject);
	Script_GetPlayerEnemyofFactionConditionFunction(&pfaction.k10, pfaction.u0, 0, afReturnValue);
	return 1;
}
}   // namespace ns_Script_GetPlayerEnemyofFactionFunction

// @f4 0x1404ff100  shared/tesforms/gameplay/TESScriptFunctions.cpp:10474
namespace ns_Script_SetPlayerEnemyofFactionFunction {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ObjectReference;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
                  uint32_t* offset, ObjectReference* reference, ObjectReference* owner,
                  Script* script, ScriptLocals* locals, ...);
void TESFaction_SetPCAnEnemy(ObjectReference* reference, bool disabled, bool update);

bool Script_SetPlayerEnemyofFactionFunction(const ScriptParameter* apParameters, const uint8_t* apCompiledParams,
                  ObjectReference* apRefObject, ObjectReference* apContainer,
                  Script* apScript, ScriptLocals* apScriptLocals, double* afReturnValue, unsigned int& auiOffset)
{
    ObjectReference* pfaction = 0;
    int32_t ivalue = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer,
                       apScript, apScriptLocals, &pfaction, &ivalue))
    {
        return false;
    }

    if (pfaction)
    {
        if (ivalue)
        {
            TESFaction_SetPCAnEnemy(pfaction, true, true);
        }
        else
        {
            TESFaction_SetPCAnEnemy(pfaction, false, true);
        }
    }
    return true;
}
}   // namespace ns_Script_SetPlayerEnemyofFactionFunction

// @f4 0x1404ff190  shared/tesforms/gameplay/TESScriptFunctions.cpp:10500
namespace ns_Script_GetPCFactionAttackFunction {
struct Reference;


bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
    Reference* subject, Reference* parent, Script* script, ScriptLocals* locals, ...);
ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* context, Reference* subject);
bool Script_GetPCFactionAttackConditionFunction(ConditionCheckParams* context, Form* faction, void* conditionData, float* result);

bool Script_GetPCFactionAttackFunction(const ScriptParameter* apParameters, const uint8_t* apCompiledParams, Reference* apRefObject,
    Reference* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    Form* pfaction = 0;
    bool extracted = Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction);
    if (!extracted)
        return extracted;

    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetPCFactionAttackConditionFunction(&kdata, pfaction, 0, &afReturnValue);
    return true;
}
}   // namespace ns_Script_GetPCFactionAttackFunction

// @f4 0x1404ff230  shared/tesforms/gameplay/TESScriptFunctions.cpp:10521
namespace ns_Script_SetPCFactionAttackFunction {
struct Script;
struct ScriptEventList;
struct ScriptParameters;
struct WorldReference;

bool Script_ParseParameters(const ScriptParameters* parameters, const char* arguments,
                 uint32_t* offset, WorldReference* reference, WorldReference* callingReference,
                 Script* script, ScriptEventList* events, WorldReference** target, uint32_t* enabled);
void TESFaction_SetFlag(WorldReference* target, uint32_t flags, bool enabled);

bool Script_SetPCFactionAttackFunction(const ScriptParameters* apParameters, const char* apCompiledParams,
                  WorldReference* apRefObject, WorldReference* apContainer,
                  Script* apScript, ScriptEventList* apScriptLocals, double*, unsigned int& auiOffset)
{
    WorldReference* pfaction = 0;
    uint32_t ivalue = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pfaction, &ivalue))
        return false;

    if (pfaction)
    {
        if (ivalue)
            TESFaction_SetFlag(pfaction, 0x10, true);
        else
            TESFaction_SetFlag(pfaction, 0x10, false);
    }
    return true;
}
}   // namespace ns_Script_SetPCFactionAttackFunction

// @f4 0x1404ff2c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:10549
namespace ns_Script_GetDestroyedFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetDestroyedConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_GetDestroyedFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetDestroyedConditionFunction(&kdata, 0, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_GetDestroyedFunction

// @f4 0x1404ff300  shared/tesforms/gameplay/TESScriptFunctions.cpp:10565
namespace ns_Script_SetDestroyedFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
// Runs the check Script_ParseParameters and, when it succeeds and a target is given, tells the target whether the check
// reported a non-zero result.

struct TESObjectREFR
{
	void TESForm_SetDestroyed(bool a_flag);
};

bool Script_ParseParameters(void* a_first, void* a_second, void* a_eighth, TESObjectREFR* a_target, void* a_fourth,
                   void* a_fifth, void* a_sixth, int32_t* a_result);

bool Script_SetDestroyedFunction(void* apParameters, void* apCompiledParams, TESObjectREFR* apRefObject, void* apContainer, void* apScript, void* apScriptLocals,
                   void* afReturnValue, void* auiOffset)
{
	int32_t ivalue = 0;
	if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ivalue))
		return false;
	if (apRefObject) {
		if (ivalue)
			apRefObject->TESForm_SetDestroyed(true);
		else
			apRefObject->TESForm_SetDestroyed(false);
	}
	return true;
}
}   // namespace ns_Script_SetDestroyedFunction

// @f4 0x1404ff390  shared/tesforms/gameplay/TESScriptFunctions.cpp:10591
namespace ns_Script_GetActionRefFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    TESObjectREFR* GetActionRef();     // the reference's action reference

    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
};

void Script_PutNumericIDInFloat(uint32_t& formID, float& result);   // stores a form ID as a script reference result


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActionRef)
bool Cmd_GetActionRef_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result, uint32_t& auiOffset)
{
    result = 0;
    uint32_t formID = 0;
    if (apRefObject && apRefObject->GetActionRef()) {
        formID = apRefObject->GetActionRef()->m_formID;
        Script_PutNumericIDInFloat(formID, result);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetActionRef >> (%08x)", formID);
    return true;
}
}   // namespace ns_Script_GetActionRefFunction

// @f4 0x1404ff430  shared/tesforms/gameplay/TESScriptFunctions.cpp:10618
namespace ns_Script_GetSelfFunction {
struct ScriptParameters;
struct ScriptBytecode;
struct ScriptContext;
struct ScriptExecutionState;
struct ScriptLog;

struct FormHeader
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t type;
};

struct TESObjectREFR
{
    FormHeader form;

    const FormHeader* BaseForm() const
    {
        return *reinterpret_cast<const FormHeader* const*>(
            reinterpret_cast<const unsigned char*>(this) + 0xe0);
    }
};

extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern ScriptLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool TESObjectREFR_GetRefPersists(const TESObjectREFR* reference);
bool TESContainer_ContainerCanHoldType(uint8_t formType);
void Script_PutNumericIDInFloat(const uint32_t* formId, uint32_t* result);
void ConsoleLog_PrintLine(ScriptLog* log, const char* format, ...);

bool Script_GetSelfFunction(const ScriptParameters* apParameters, ScriptBytecode* apCompiledParams,
                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                   ScriptContext* apScript, ScriptExecutionState* apScriptLocals, uint32_t* result,
                   unsigned int& auiOffset)
{
    *result = 0;
    uint32_t formId = 0;
    if (apRefObject && (TESObjectREFR_GetRefPersists(apRefObject) || !TESContainer_ContainerCanHoldType(apRefObject->BaseForm()->type)))
    {
        formId = apRefObject->form.formId;
        Script_PutNumericIDInFloat(&formId, result);
    }

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetSelf >> (%08x)", formId);
    return true;
}
}   // namespace ns_Script_GetSelfFunction

// @f4 0x1404ff4d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:10715
namespace ns_Script_GetContainerFunction {
class Script;

void Script_PutNumericIDInFloat(uint32_t& formID, float& result);   // stores a form ID as a script reference result


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetContainer)
bool Cmd_GetContainer_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result, uint32_t& auiOffset)
{
    result = 0;
    uint32_t formID = 0;
    if (apRefObject && apContainer) {
        formID = apContainer->iFormID;
        Script_PutNumericIDInFloat(formID, result);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetContainer >>(%08x)", formID);
    return true;
}
}   // namespace ns_Script_GetContainerFunction

// @f4 0x1404ff550  shared/tesforms/gameplay/TESScriptFunctions.cpp:10649
namespace ns_Script_GetCombatTargetFunction {

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
    uint8_t pad18[0x20 - 0x18];
    BSHandleRefObject m_handleRefObject;    // 20
};

class Actor;

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad30[0x380 - 0x30];
    ActorHandle m_combatTarget;         // 380
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& handle, Actor*& actor);    // looks up an actor by handle (adds a reference)

// looks up the actor a handle stands for; the caller releases it
inline Actor* LookupActor(const ActorHandle& handle)
{
    Actor* actor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, actor);
    return actor;
}

void Script_PutNumericIDInFloat(const uint32_t& formID, float& result);  // stores a form ID as a script result


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetCombatTarget)
bool Cmd_GetCombatTarget_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result, uint32_t& auiOffset)
{
    result = 0;
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    uint32_t formID = 0;
    if (actor) {
        ActorHandle handle = actor->m_combatTarget;
        Actor* target = LookupActor(handle);
        if (target) {
            formID = target->m_formID;
            Script_PutNumericIDInFloat(formID, result);
            target->m_handleRefObject.DecRefHandle();
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetCombatTarget >> (%08x)", formID);
    return true;
}
}   // namespace ns_Script_GetCombatTargetFunction

// @f4 0x1404ff640  shared/tesforms/gameplay/TESScriptFunctions.cpp:10682
namespace ns_Script_GetPackageTargetFunction {
extern __declspec(thread) bool Script_m_bSystemOutput;

struct Log;
extern Log* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// src: RTTI
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0xc];
    uint32_t formID;
    uint8_t unk18[0x8];
    struct HandleRef {
        virtual ~HandleRef();
        virtual void DeleteThis();

        volatile long refCount;
    } handleRef;
};

void* Actor_GetCurrentPackageTarget(Actor* actor, uint32_t* handle);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* handle, TESObjectREFR** reference);
void Script_PutNumericIDInFloat(const uint32_t* source, uint32_t* destination);
void ConsoleLog_PrintLine(Log* log, const char* format, ...);

// Papyrus GetPackageTarget: the form id of the actor's current package target, 0 if none.
bool Script_GetPackageTargetFunction(void* apParameters, void* apCompiledParams, TESObjectREFR* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint32_t* result)
{
    *result = 0;
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    uint32_t formID = 0;
    if (actor) {
        uint32_t handle;
        void* targetHandle = Actor_GetCurrentPackageTarget(actor, &handle);
        TESObjectREFR* sptarget = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(targetHandle, &sptarget);
        TESObjectREFR* target = sptarget;
        if (target) {
            formID = target->formID;
            Script_PutNumericIDInFloat(&formID, result);
            TESObjectREFR::HandleRef* handleRef = &target->handleRef;
            if ((_InterlockedDecrement(&handleRef->refCount) & 0x3ff) == 0)
                handleRef->DeleteThis();
        }
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetPackageTarget >> (%08x)", formID);
    return true;
}
}   // namespace ns_Script_GetPackageTargetFunction

// @f4 0x1404ff730  shared/tesforms/gameplay/TESScriptFunctions.cpp:10742
namespace ns_Script_GetParentRefFunction {
class Script;

// stand-in: ObjectRefHandle (returned by value)
struct ObjectRefHandle {
    ObjectRefHandle(const ObjectRefHandle& other);

    uint32_t m_handle;                  // 00
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    ObjectRefHandle GetEnableStateParent();    // the handle of the enable state parent

    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
    uint8_t pad18[0x20 - 0x18];
    BSHandleRefObject m_handleRefObject;    // 20
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& handle, TESObjectREFR*& ref);  // looks up a reference by handle (adds a reference)

// looks up the reference a handle stands for; the caller releases it
inline TESObjectREFR* LookupReference(const ObjectRefHandle& handle)
{
    TESObjectREFR* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, ref);
    return ref;
}

void Script_PutNumericIDInFloat(const uint32_t& formID, float& result);  // stores a form ID as a script result


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetParentRef)
bool Cmd_GetParentRef_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result, uint32_t& auiOffset)
{
    result = 0;
    uint32_t formID = 0;
    if (apRefObject && apRefObject->GetEnableStateParent().m_handle != 0) {
        TESObjectREFR* parent = LookupReference(apRefObject->GetEnableStateParent());
        if (parent) {
            formID = parent->m_formID;
            Script_PutNumericIDInFloat(formID, result);
            parent->m_handleRefObject.DecRefHandle();
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetParentRef >> (%08x)", formID);
    return true;
}
}   // namespace ns_Script_GetParentRefFunction

// @f4 0x1404ff810  shared/tesforms/gameplay/TESScriptFunctions.cpp:10773
namespace ns_Script_HasLinkedRefFunction {
class Script;
class BGSKeyword;


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool Script_HasLinkedRefConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition

// src: string in the executable (console command table: HasLinkedRef)
bool Cmd_HasLinkedRef_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result, uint32_t& auiOffset)
{
    result = 0;
    BGSKeyword* keyword = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &keyword))
        return false;
    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return Script_HasLinkedRefConditionFunction(kdata, keyword, 0, result);
}
}   // namespace ns_Script_HasLinkedRefFunction

// @f4 0x1404ff8c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:10799
namespace ns_Script_GetLinkedRefFunction {

// stand-in: TESObjectREFR (only the form ID and the linked reference are used here)
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
};

void Script_PutNumericIDInFloat(uint32_t& formID, float& result);   // stores a form ID as a script reference result

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLinkedRef)
bool Cmd_GetLinkedRef_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& result, uint32_t& auiOffset)
{
    result = 0;
    BGSKeyword* pKeyword = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pKeyword))
        return false;
    uint32_t formID = 0;
    if (apRefObject) {
        TESObjectREFR* linked = apRefObject->GetLinkedRef(pKeyword);
        if (linked) {
            formID = linked->m_formID;
            Script_PutNumericIDInFloat(formID, result);
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetLinkedRef >> (%08x)", formID);
    return true;
}
}   // namespace ns_Script_GetLinkedRefFunction

// @f4 0x1404ff9b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:10836
namespace ns_Script_GetForceRun {

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool GetForceRun() const { return (m_boolFlags >> 29) & 1; }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetForceRun)
bool Cmd_GetForceRun_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    afReturnValue = 0;
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    if (actor && actor->GetForceRun())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetForceRun >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetForceRun

// @f4 0x1404ffa50  shared/tesforms/gameplay/TESScriptFunctions.cpp:10860
namespace ns_Script_SetForceRun {

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void SetForceRun(bool forceRun)
    {
        if (forceRun)
            m_boolFlags |= 0x20000000;
        else
            m_boolFlags &= ~0x20000000;
    }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
};


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetForceRun)
bool Cmd_SetForceRun_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    if (actor) {
        afReturnValue = 1.0f;
        uint32_t ivalue = 0;
        if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ivalue))
            return false;
        actor->SetForceRun(ivalue != 0);
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("SetForceRun >> %i", ivalue);
    }
    return true;
}
}   // namespace ns_Script_SetForceRun

// @f4 0x1404ffb70  shared/tesforms/gameplay/TESScriptFunctions.cpp:10891
namespace ns_Script_GetForceSneak {

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool GetForceSneak() const { return (m_boolFlags >> 30) & 1; }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetForceSneak)
bool Cmd_GetForceSneak_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    afReturnValue = 0;
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    if (actor && actor->GetForceSneak())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetForceSneak >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetForceSneak

// @f4 0x1404ffc10  shared/tesforms/gameplay/TESScriptFunctions.cpp:10917
namespace ns_Script_SetForceSneak {

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void SetForceSneak(bool forceSneak)
    {
        if (forceSneak)
            m_boolFlags |= 0x40000000;
        else
            m_boolFlags &= ~0x40000000;
    }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
};


bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetForceSneak)
bool Cmd_SetForceSneak_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    if (actor) {
        afReturnValue = 1.0f;
        uint32_t ivalue = 0;
        if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ivalue))
            return false;
        actor->SetForceSneak(ivalue != 0);
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("SetForceSneak >> %i", ivalue);
    }
    return true;
}
}   // namespace ns_Script_SetForceSneak

// @f4 0x1404ffd30  shared/tesforms/gameplay/TESScriptFunctions.cpp:10952
namespace ns_Script_AdvanceLevelFunction {
// The global settings object.  src: reasoned name
extern "C" void* pPlayer_2;

// Reads the object's current index.  src: reasoned name
extern "C" unsigned short Actor_GetLevel(void* aObject);

// Applies the new index to the object.  src: reasoned name
extern "C" void PlayerCharacter_SetLevel(void* aObject, unsigned short aIndex);

// Advances the object's index.
// src: reasoned name
bool Script_AdvanceLevelFunction()
{
    void* obj = pPlayer_2;
    if (obj != NULL)
    {
        unsigned short index = Actor_GetLevel(obj);
        PlayerCharacter_SetLevel(obj, index + 1);
    }

    return true;
}
}   // namespace ns_Script_AdvanceLevelFunction

// @f4 0x1404ffd70  shared/tesforms/gameplay/TESScriptFunctions.cpp:10971
namespace ns_Script_HasMagicEffectFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_HasMagicEffectConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_HasMagicEffectFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* peffectSetting = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &peffectSetting))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_HasMagicEffectConditionFunction(peffectSetting, 0, afReturnValue);
}
}   // namespace ns_Script_HasMagicEffectFunction

// @f4 0x1404ffe10  shared/tesforms/gameplay/TESScriptFunctions.cpp:10998
namespace ns_Script_IsSpellTargetFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_IsSpellTargetConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_IsSpellTargetFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pmagicItem = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmagicItem))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_IsSpellTargetConditionFunction(pmagicItem, 0, afReturnValue);
}
}   // namespace ns_Script_IsSpellTargetFunction

// @f4 0x1404ffeb0  shared/tesforms/gameplay/TESScriptFunctions.cpp:11025
namespace ns_Script_GetSpellUsageNumberFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* ConditionCheckParams_ctor_TESObjectREFR(void* source);
    bool Script_GetSpellUsageNumberConditionFunction(void* found, void* extra, void* context);
};

bool Script_ParseParameters(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool Script_GetSpellUsageNumberFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pmagicItem = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmagicItem))
        return false;
    RequestBlock kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    return kdata.Script_GetSpellUsageNumberConditionFunction(pmagicItem, 0, afReturnValue);
}
}   // namespace ns_Script_GetSpellUsageNumberFunction

// @f4 0x1404fff50  shared/tesforms/gameplay/TESScriptFunctions.cpp:11052
namespace ns_Script_GetVATSModeFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetVATSModeConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetVATSModeFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetVATSModeConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetVATSModeFunction

// @f4 0x1404fff90  shared/tesforms/gameplay/TESScriptFunctions.cpp:11068
namespace ns_Script_GetVATSQueuedTargetCountUniqueFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetVATSQueuedTargetCountUniqueConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetVATSQueuedTargetCountUniqueFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetVATSQueuedTargetCountUniqueConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetVATSQueuedTargetCountUniqueFunction

// @f4 0x1404fffd0  shared/tesforms/gameplay/TESScriptFunctions.cpp:11084
namespace ns_Script_GetVATSTargetHeightFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetVATSTargetHeightConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

void Script_GetVATSTargetHeightFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetVATSTargetHeightConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetVATSTargetHeightFunction

// @f4 0x140500010  shared/tesforms/gameplay/TESScriptFunctions.cpp:11101
namespace ns_Script_GetTargetHeightFunction {

// src: reasoned
extern uint64_t BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// src: reasoned
extern __declspec(thread) uint8_t Script_m_bSystemOutput;

// src: reasoned
extern "C" bool Script_ParseParameters(const void* paramInfo,
                               const void* scriptData,
                               void* opcodeOffsetPtr,
                               void* thisObj,
                               void* containingObj,
                               void* scriptObj,
                               void* locals,
                               void** refOut);
extern "C" void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* target, void* thisObj);
extern "C" void Script_GetTargetHeightConditionFunction(ConditionCheckParams* target, void* refObj, uint32_t unusedFlag, float* result);
extern "C" void ConsoleLog_PrintLine(uint64_t logChannel, const char* fmt, ...);

// src: reasoned
bool Script_GetTargetHeightFunction(const SCRIPT_PARAMETER* apParameters,
                   const void* apCompiledParams,
                   TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer,
                   Script* apScript,
                   ScriptLocals* apScriptLocals,
                   float& afReturnValue,
                   void* auiOffset) {
    void* ptargetRef = 0;
    if (!Script_ParseParameters(apParameters,
                       apCompiledParams,
                       auiOffset,
                       apRefObject,
                       apContainer,
                       apScript,
                       apScriptLocals,
                       &ptargetRef)) {
        return false;
    }

    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetTargetHeightConditionFunction(&kdata, ptargetRef, 0, &afReturnValue);

    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Target Height >> %0.2f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetTargetHeightFunction

// @f4 0x1405000f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:11129
namespace ns_Script_GetDefaultOpenFunction {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// The GetDefaultOpen condition, evaluated into result.
bool Script_GetDefaultOpenConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetDefaultOpen" (help "Returns 1 if this object is open by default."), opcode 0x10d7; this is the
// command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetDefaultOpen on the calling reference; when it succeeds and console echo is on, prints the result.
bool Cmd_GetDefaultOpen_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    ConditionCheckParams kdata;
    kdata.ConditionCheckParams_ctor_TESObjectREFR(apRefObject);
    if (!Script_GetDefaultOpenConditionFunction(kdata, NULL, NULL, afReturnValue)) {
        return false;
    }
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetDefaultOpen >> %0.2f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetDefaultOpenFunction

// @f4 0x140500180  shared/tesforms/gameplay/TESScriptFunctions.cpp:11148
namespace ns_Script_SetDefaultOpenFunction {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class ExtraDataList;

extern void* pSaveLoadGame;  // the save/load change tracker

// The base form class's virtual functions up to slot 14 (vtable offset 0x70); the earlier slots are not used here.
class TESForm {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void RemoveChange(uint32_t changeFlags);  // 13
    virtual void AddChange(uint32_t changeFlags);     // 14
};

bool TESObjectREFR_GetAction(TESObjectREFR* ref, uint32_t flag);     // whether a reference flag is set
void TESObjectREFR_SetAction(TESObjectREFR* ref, uint32_t flag);     // sets a reference flag
void TESObjectREFR_ClearAction(TESObjectREFR* ref, uint32_t flag);     // clears a reference flag
void ExtraDataList_RemoveSavedAnimation(ExtraDataList* extraList);              // updates the extra data after the change
void ExtraDataList_RemoveLastFinishedSequence(ExtraDataList* extraList);              // and refreshes it
bool BGSSaveLoadGame_GetChange(void* tracker, TESObjectREFR* ref, uint32_t changeFlags);  // whether the change differs from the saved state
void BGSOpenCloseForm_SetOpenState(TESObjectREFR* ref, bool open, bool unk);                 // opens or closes the reference

// src: STRING "SetDefaultOpen" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Sets whether the calling reference is open by default (reference flag 8), records the change for the save game when
// it changed, and opens or closes the reference to match.
bool Cmd_SetDefaultOpen_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t ivalue = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ivalue)) {
        return false;
    }
    if (apRefObject) {
        const bool wasOpen = TESObjectREFR_GetAction(apRefObject, OBJECT_ACTION_OPEN_BY_DEFAULT);
        if (ivalue) {
            TESObjectREFR_SetAction(apRefObject, OBJECT_ACTION_OPEN_BY_DEFAULT);
        } else {
            TESObjectREFR_ClearAction(apRefObject, OBJECT_ACTION_OPEN_BY_DEFAULT);
        }
        const bool isOpen = TESObjectREFR_GetAction(apRefObject, OBJECT_ACTION_OPEN_BY_DEFAULT);
        ExtraDataList_RemoveSavedAnimation(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(apRefObject) + 0x100));
        ExtraDataList_RemoveLastFinishedSequence(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(apRefObject) + 0x100));
        if (wasOpen != isOpen) {
            if (BGSSaveLoadGame_GetChange(pSaveLoadGame, apRefObject, 0x400000)) {
                reinterpret_cast<TESForm*>(apRefObject)->AddChange(0x400000);
            } else {
                reinterpret_cast<TESForm*>(apRefObject)->RemoveChange(0x400000);
            }
        }
        BGSOpenCloseForm_SetOpenState(apRefObject, isOpen, true);
    }
    if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("SetDefaultOpen >> %i", ivalue);
    }
    return true;
}
}   // namespace ns_Script_SetDefaultOpenFunction

// @f4 0x1405002d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:11206
namespace ns_Script_SetOpenStateFunction {
class Script;
class ExtraDataList;

// stand-in: TESObjectREFR (only the extra data is used here)
class TESObjectREFR {
public:
    int32_t BGSOpenCloseForm_GetOpenState();            // the open state (1-2 opening or open, 3-4 closing or closed)
    void ActivateRef(TESObjectREFR* actionRef, TESForm* item, int32_t count, bool defaultProcessingOnly,
        bool fromScript, bool looping);  // activates the reference
    bool SetLastFinishedSequence(const char* eventName);  // sends an animation graph event

    void* m_vtable;                     // 00
    uint8_t pad08[0x100 - 0x08];
    ExtraDataList* m_extraList;         // 100
};

bool RemoveSavedAnimationExtraData(ExtraDataList* list);

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetOpenState)
bool Cmd_SetOpenState_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    uint32_t ivalue = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ivalue))
        return false;
    if (apRefObject) {
        const char* eventName;
        if (ivalue) {
            if (apRefObject->BGSOpenCloseForm_GetOpenState() > 2)
                apRefObject->ActivateRef(0, 0, 1, false, false, false);
            eventName = "Open";
        } else {
            if (apRefObject->BGSOpenCloseForm_GetOpenState() < 3)
                apRefObject->ActivateRef(0, 0, 1, false, false, false);
            eventName = "Close";
        }
        apRefObject->SetLastFinishedSequence(eventName);
        RemoveSavedAnimationExtraData(apRefObject->m_extraList);
    }
    return true;
}
}   // namespace ns_Script_SetOpenStateFunction

// @f4 0x1405003d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:11253
// Always true (a trivial override).
bool Script_ShowClassMenu()
{
    return true;
}

// @f4 0x1405003e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:11281
namespace ns_Script_ShowRaceMenu {
struct ScriptParameter;
struct TESForm;
struct TESObjectREFR;
struct PlayerCharacter;
struct Script;
struct ScriptLocals;

extern PlayerCharacter* pPlayer_2;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
                  TESObjectREFR* subject, TESObjectREFR* containingReference, Script* script,
                  ScriptLocals* locals, ...);
void LooksMenuUtils_ShowLooksMenu(TESObjectREFR* subject, uint32_t mode, TESObjectREFR* firstReference,
                  TESObjectREFR* secondReference, TESForm* appearancePreset);

bool Script_ShowRaceMenu(const ScriptParameter* apParameters, const uint8_t* apCompiledParams, TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                   float*, unsigned int& auiOffset)
{
    TESObjectREFR* ptarget1 = nullptr;
    uint32_t uiint = 0;
    TESForm* pvendor = nullptr;

    if (pPlayer_2 && Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer,
                                       apScript, apScriptLocals, &ptarget1, &uiint, &pvendor))
    {
        LooksMenuUtils_ShowLooksMenu(ptarget1, uiint, nullptr, nullptr, pvendor);
        return true;
    }
    return false;
}
}   // namespace ns_Script_ShowRaceMenu

// @f4 0x140500480  shared/tesforms/gameplay/TESScriptFunctions.cpp:11306
// Always true (a trivial override).
bool Script_ShowNameMenu()
{
    return true;
}

// @f4 0x140500490  shared/tesforms/gameplay/TESScriptFunctions.cpp:11345
namespace ns_Script_ShowBarterMenu {
struct ParameterInfo;
class Script;
struct ScriptEventList;
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};
class BGSTalkingActivator : public TESBoundObject {};
struct ObjectReference
{
    uint8_t formHeader[0x1a];
    uint8_t formType;
    uint8_t referenceState[0xc5];
    TESBoundObject* baseObject;
};
struct Actor;

extern ObjectReference* pPlayer_2;
bool Script_ParseParameters(const ParameterInfo*, const void*, uint32_t*, ObjectReference*, ObjectReference*, Script*, ScriptEventList*, uint32_t*);
Actor* BGSTalkingActivator_GetTempRef(BGSTalkingActivator* activator);
void BarterMenu_OpenBarterMenu(Actor* actor);

bool Script_ShowBarterMenu(const ParameterInfo* apParameters, const void* apCompiledParams,
                   ObjectReference* subject, ObjectReference* apContainer,
                   Script* apScript, ScriptEventList* apScriptLocals, double*,
                   unsigned int& auiOffset)
{
    uint32_t argument = 0;
    Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, subject, apContainer, apScript, apScriptLocals, &argument);
    if (subject && subject != pPlayer_2)
    {
        Actor* actor = subject->formType == 0x41 ? reinterpret_cast<Actor*>(subject) : 0;
        if (!actor)
        {
            BGSTalkingActivator* activator = dynamic_cast<BGSTalkingActivator*>(subject->baseObject);
            if (activator)
                actor = BGSTalkingActivator_GetTempRef(activator);
        }
        if (actor)
            BarterMenu_OpenBarterMenu(actor);
    }
    return true;
}
}   // namespace ns_Script_ShowBarterMenu

// @f4 0x140500540  shared/tesforms/gameplay/TESScriptFunctions.cpp:14016
// Always true (a trivial override).
bool Script_ShowRepairMenuFunction()
{
    return true;
}

// @f4 0x140500550  shared/tesforms/gameplay/TESScriptFunctions.cpp:11376
namespace ns_Script_ShowGenericMenu {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
// opens a generic Scaleform menu
void GenericMenu_ShowGenericMenu_uint(const char* movieName, const char* string1, const char* string2, int32_t int1, int32_t int2,
    TESObjectREFR* ref, void* callback, bool a8, bool a9);

// src: string in the executable (console command table: ShowGenericMenu)
bool Cmd_ShowGenericMenu_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue, uint32_t& arOffset)
{
    char pstring[260];                // the .swf name without ".swf"
    char pstring2[260];
    char pstring3[260];
    int32_t ui1;
    int32_t ui2;
    pstring2[0] = 0;
    pstring3[0] = 0;
    ui1 = 0;
    ui2 = 0;
    bool parsed = false;
    if (Script_ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript, apScriptLocals, pstring,
            pstring2, pstring3, &ui1, &ui2)) {
        parsed = true;
        GenericMenu_ShowGenericMenu_uint(pstring, pstring2, pstring3, ui1, ui2, apRefObject, 0, false, false);
    } else if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Failed to extract the parameters.");
    }
    return parsed;
}
}   // namespace ns_Script_ShowGenericMenu

// @f4 0x140500680  shared/tesforms/gameplay/TESScriptFunctions.cpp:11428
namespace ns_Script_GetPersuasionNumberFunction {
// Callees bound by address in the shared symbol map.
void* ConditionCheckParams_ctor_TESObjectREFR(void* object, void* value);
bool Script_GetPersuasionNumberConditionFunction(void* object, int first, int second, int* result);

// Stand-in for the local aggregate built by the first call.  src: layout inferred from the callee's field stores
struct LocalRecord {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

bool Script_GetPersuasionNumberFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, int* afReturnValue)
{
    LocalRecord kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetPersuasionNumberConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetPersuasionNumberFunction

// @f4 0x1405006c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:11446
namespace ns_Script_GetTotalPersuasionNumberFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetTotalPersuasionNumberConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetTotalPersuasionNumberFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetTotalPersuasionNumberConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetTotalPersuasionNumberFunction

// @f4 0x140500700  shared/tesforms/gameplay/TESScriptFunctions.cpp:11465
namespace ns_Script_GetVampireFeedFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetVampireFeedConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetVampireFeedFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetVampireFeedConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetVampireFeedFunction

// @f4 0x140500740  shared/tesforms/gameplay/TESScriptFunctions.cpp:11486
namespace ns_Script_GetCannibalFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetCannibalConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetCannibalFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetCannibalConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetCannibalFunction

// @f4 0x140500780  shared/tesforms/gameplay/TESScriptFunctions.cpp:11602
// Always true (a trivial override).
bool Script_GetIsClassDefaultFunction()
{
    return true;
}

// @f4 0x140500790  shared/tesforms/gameplay/TESScriptFunctions.cpp:11628
// Always true (a trivial override).
bool Script_GetIsMyClassDefaultFunction()
{
    return true;
}

// @f4 0x1405007a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:11326
// Always true (a trivial override).
bool Script_ShowSpellmakingMenu()
{
    return true;
}

// @f4 0x1405007b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:11667
namespace ns_Script_SetGhostFunction {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ScriptLogger;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
bool Script_ParseParameters(const ScriptParameter* parameters, const char* bytecode,
                   uint32_t* offset, TESObjectREFR* subject, TESObjectREFR* container,
                   Script* script, ScriptLocals* locals, int32_t* ghost);
void Actor_SetGhost(Actor* actor, bool ghost);
void ConsoleLog_PrintLine(ScriptLogger* logger, const char* format, ...);

bool Script_SetGhostFunction(const ScriptParameter* apParameters, const char* apCompiledParams,
                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                   ScriptLocals* apScriptLocals, float*, unsigned int& auiOffset)
{
    int32_t ivalue = 0;
    bool parsed = Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ivalue);
    if (!parsed)
    {
        return parsed;
    }
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    if (actor)
    {
        Actor_SetGhost(actor, ivalue > 0);
    }
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "SetGhost >> %d", ivalue);
    }
    return true;
}
}   // namespace ns_Script_SetGhostFunction

// @f4 0x140500880  shared/tesforms/gameplay/TESScriptFunctions.cpp:11647
namespace ns_Script_GetGhostFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetGhostConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetGhostFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetGhostConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetGhostFunction

// @f4 0x140500bf0  shared/tesforms/gameplay/TESScriptFunctions.cpp:11810
namespace ns_Script_UnequipAllFunction {
extern "C" void* Actor_RTTI_Type_Descriptor;
extern "C" void* TESObjectREFR_RTTI_Type_Descriptor;
extern "C" void* RTDynamicCast(void* obj, void* type, void* target, void* source, int flags);
extern "C" void Actor_UnequipAll(void* self);

extern "C" bool Script_UnequipAllFunction(void* apParameters, void* apCompiledParams, void* apRefObject)
{
    if (apRefObject != nullptr) {
        void* result = RTDynamicCast(apRefObject, nullptr, &TESObjectREFR_RTTI_Type_Descriptor, &Actor_RTTI_Type_Descriptor, 0);
        if (result != nullptr) {
            Actor_UnequipAll(result);
        }
    }
    return true;
}
}   // namespace ns_Script_UnequipAllFunction

// @f4 0x140500c40  shared/tesforms/gameplay/TESScriptFunctions.cpp:11830
namespace ns_Script_UnEquipItemFunction {


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;
class ActorEquipManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern PlayerCharacter* pPlayer_2;      // the player
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;        // the player's reference as the equip code compares it
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;    // the equip manager
extern const char* sUnequipItemOnPlayer_uValue_str;           // the "unequipped" message word

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The reference class's virtual functions up to slot 114 (vtable offset 0x390); the earlier slots are not used here.
class TESObjectREFRVirtuals114 {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk112();
    virtual void Unk113();
    virtual void PrepareItemChange(TESForm* item, void* unk);  // 114
};

// Shared, reference-counted instance data of an object (count at +8); the last release deletes it.
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;  // 08
};

// An object together with its instance data, holding a reference on the data.
class BGSObjectInstance {
public:
    BGSObjectInstance* BGSObjectInstance_ctor_TESForm(TESForm* object, TBO_InstanceData* instanceData);  // constructor

    TESForm* object;                  // 00
    TBO_InstanceData* instanceData;   // 08
};

// A heap-allocated text buffer.
struct UnequipItemString {
    char* data;        // 00
    uint32_t sizes;    // 08
};

// Drops one reference on instance data (as an exchange-add), deleting it with the last one.
inline void UnequipItemRelease(TBO_InstanceData* data)
{
    if (data && _InterlockedExchangeAdd(&data->refCount, -1) - 1 == 0) {
        delete data;
    }
}

bool TESObjectREFR_WearingObject(TESObjectREFR* ref, TESForm* item, uint32_t* count);       // whether the reference holds the item
BGSEquipSlot* Actor_GetMagicEquipSlot(Actor* actor, uint32_t slot);                     // the actor's equip slot by index
// Unequips an object instance from an actor.
bool ActorEquipManager_UnequipObject(ActorEquipManager* manager, Actor* actor, BGSObjectInstance* instance, uint32_t count,
                   BGSEquipSlot* slot, uint32_t stackID, bool queue, bool preventEquip, bool playSounds, bool applyNow,
                   void* replacedSlot);
const char* TESFullName_GetFullName_TESForm(TESForm* item);                                     // the item's display name
void BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(UnequipItemString* text, const char* format, ...);         // formats into the buffer
void SendHUDMessage_ShowHUDMessage(const char* text, const char* sound, bool unk1, bool unk2);  // shows a HUD message
void PlayerCharacter_UpdatePlayer3d(PlayerCharacter* player);                                  // refreshes the player's inventory menus

// src: STRING "%s %s." with the "unequipped" message (this handler's player message); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Unequips an item the calling actor holds (from an equip slot index, 4 by default), optionally preventing it from
// being re-equipped; for the player it shows the "<item> unequipped." message unless told not to.
bool Cmd_UnequipItem_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                             TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                             ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* pItem = NULL;
    int32_t iFlag = 0;
    uint32_t uihand = 4;
    uint32_t iHideMessageFlag = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pItem,
                       &iFlag, &uihand, &iHideMessageFlag)) {
        return false;
    }
    if (apRefObject) {
        TESForm* const object = pItem;
        Actor* actor = AsActor(apRefObject);
        const bool preventEquip = iFlag > 0;
        if (object && actor) {
            uint32_t uiequippedStackIdx = 0;
            if (TESObjectREFR_WearingObject(apRefObject, object, &uiequippedStackIdx)) {
                reinterpret_cast<TESObjectREFRVirtuals114*>(apRefObject)->PrepareItemChange(object, NULL);
                BGSEquipSlot* slot = Actor_GetMagicEquipSlot(actor, uihand);
                UnequipItemString msg;
                BGSObjectInstance instance;
                instance.BGSObjectInstance_ctor_TESForm(object, NULL);
                ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, actor, &instance, 1, slot, 0xFFFFFFFF, true, preventEquip, true, false, NULL);
                UnequipItemRelease(instance.instanceData);
                if (actor == TESObjectREFR_pPlayerRefr && !iHideMessageFlag) {
                    msg.data = NULL;
                    msg.sizes = 0;
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&msg, "%s %s.", TESFullName_GetFullName_TESForm(pItem), sUnequipItemOnPlayer_uValue_str);
                    char* message = msg.data;
                    SendHUDMessage_ShowHUDMessage(message ? message : "", NULL, true, true);
                    PlayerCharacter_UpdatePlayer3d(pPlayer_2);
                    if (message) {
                        if (MemoryManager_Instance_uiinitFence != 2) {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Instance_cbuffer.Deallocate(message, false);
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace ns_Script_UnEquipItemFunction

// @f4 0x140500eb0  shared/tesforms/gameplay/TESScriptFunctions.cpp:11879
namespace ns_Script_UnEquipItemSlotFunction {
// src: PDB 1.10.155
// Script::UnEquipItemSlotFunction (TESScriptFunctions.obj)

struct SCRIPT_PARAMETER;
class Script;
struct ScriptLocals;
class TESObjectREFR;

extern "C" bool Script_ParseParameters(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    unsigned int* auiOffset,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    unsigned int* auiSlot);

bool Script_UnEquipItemSlotFunction(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float& afReturnValue,
    unsigned int& auiOffset)
{
    unsigned int islot[4];

    if (!Script_ParseParameters(
            apParameters,
            apCompiledParams,
            &auiOffset,
            apRefObject,
            apContainer,
            apScript,
            apScriptLocals,
            islot))
    {
        return false;
    }

    if (apRefObject != nullptr)
    {
        typedef void (*UnequipArmorFromSlot_t)(TESObjectREFR*, unsigned int, unsigned int);
        void** vtable = *(void***)apRefObject;
        ((UnequipArmorFromSlot_t)vtable[0x74])(apRefObject, islot[0], 0);
    }

    return true;
}
}   // namespace ns_Script_UnEquipItemSlotFunction

// @f4 0x140500f30  shared/tesforms/gameplay/TESScriptFunctions.cpp:11902
namespace ns_Script_SetClassFunction {
struct SCRIPT_PARAMETER;
// The interpreter that fills the output slot.  src: reasoned name
extern "C" bool Script_ParseParameters(void* a1, const void* a2, void* a3, void* a4,
                              unsigned long long a5, unsigned long long a6,
                              unsigned long long a7, void** a8);

// The runtime cast helper.  src: symbol (__RTDynamicCast thunk)
extern "C" void* RTDynamicCast(void* inptr, int vfDelta, void* srcType, void* tgtType, int isReference);

// The casts' type descriptors.  src: RTTI
extern "C" char Actor_RTTI_Type_Descriptor[];   // ??_R0?AVActor@@@8
extern "C" char TESObjectREFR_RTTI_Type_Descriptor[];   // ??_R0?AVTESObjectREFR@@@8
extern "C" char TESNPC_RTTI_Type_Descriptor[];   // ??_R0?AVTESNPC@@@8
extern "C" char TESBoundObject_RTTI_Type_Descriptor[];   // ??_R0?AVTESBoundObject@@@8

// The object a placed reference points at.  src: reasoned name

void TESNPC_SetClass(void* a1, void* a2);
void Actor_InitValues(void* a1);

// Evaluates the arguments, then applies the result to the reference's base object.
// src: reasoned name
bool Script_SetClassFunction(void* apParameters, const void* apCompiledParams, TESObjectREFR* apRefObject, unsigned long long apContainer,
                   unsigned long long apScript, unsigned long long apScriptLocals, unsigned long long afReturnValue,
                   void* auiOffset)
{
    void* pClass = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pClass))
        return false;

    if (apRefObject)
    {
        void* actor = RTDynamicCast(apRefObject, 0, TESObjectREFR_RTTI_Type_Descriptor, Actor_RTTI_Type_Descriptor, 0);
        if (actor)
        {
            if (pClass)
            {
                void* npc = RTDynamicCast(((TESObjectREFR*)actor)->data.pObjectReference, 0,
                                          TESBoundObject_RTTI_Type_Descriptor, TESNPC_RTTI_Type_Descriptor, 0);
                if (npc)
                {
                    TESNPC_SetClass(npc, pClass);
                    Actor_InitValues(actor);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_Script_SetClassFunction

// @f4 0x140501010  shared/tesforms/gameplay/TESScriptFunctions.cpp:11936
namespace ns_Script_SetUnconsciousFunction {


// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast; virtuals up to 0x800)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf028(); virtual void vf030(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf190(); virtual void vf198(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void vf260();
    virtual void vf268(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene();
    virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight();
    virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void vf380();
    virtual void vf388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok();
    virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D();
    virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf458(); virtual void vf460();
    virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel();
    virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation(); virtual void CollectPickNodes();
    virtual void vf508(); virtual void vf510(); virtual void GetCurrentBiped(); virtual void SetBiped();
    virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList(); virtual void DestroyInventoryList();
    virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok(); virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete(); virtual void Disable();
    virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void vf598(); virtual void vf5A0();
    virtual void vf5A8(); virtual void vf5B0(); virtual void OnAddCellPerformQueueReference(); virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell(); virtual void IsDead();
    virtual void ProcessInWater(); virtual void ApplyCurrent(); virtual void GetDecalGroup(); virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper(); virtual void PlayPickUpSound(); virtual void GetHeading(); virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands(); virtual void SetPosition(); virtual void KillDying(); virtual void Resurrect();
    virtual void PutActorInChairBedQuick(); virtual void PutActorOnMountQuick(); virtual void Update(); virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState(); virtual void UpdateCharacterControllerSimulationSettings(); virtual void PotentiallyFixRagdollState(); virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow(); virtual void SetCrimeGoldValue(); virtual void ModCrimeGoldValue(); virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue(); virtual void GoToPrison(); virtual void ServePrisonTime(); virtual void PayFine();
    virtual void GetCurrentEyeLevel(); virtual void SetInDialoguewithPlayer(); virtual void GetCannibal(); virtual void SetCannibal();
    virtual void GetVampireFeed(); virtual void SetVampireFeed(); virtual void InitiateVampireFeedPackage(); virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading(); virtual void GetEyeAngles(); virtual void GetEyeVector(); virtual void SetRefraction();
    virtual void GetAcrobatics(); virtual void Get3DUpdateFlag(); virtual void DropObject(); virtual void PickUpObject();
    virtual void AttachArrow(); virtual void DetachArrow(); virtual void ReloadWeapon(); virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction(); virtual void GetCombatGroup(); virtual void SetCombatGroup(); virtual void CheckValidTarget();
    virtual void InitiateDialogue(); virtual void EndDialogue(); virtual void SetUpTalkingActivatorActor(); virtual void InitiateFlee();
    virtual void InitiateGetUpPackage(); virtual void PutCreatedPackage(); virtual void UpdateAlpha(); virtual void SetAlpha();
    virtual void GetAlpha(); virtual void IsInCombat(); virtual void UpdateCombat();
    virtual void StopCombatAlarm();     // 800
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint32_t GetLifeState() const { return (m_boolBits >> 17) & 0xf; }

    void SetUnconscious(bool unconscious);   // sets whether the actor is unconscious
    void Actor_ClearPath();                   // stops the actor's current actions

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolBits;                // 130 (bits 17-20: life state)
    uint8_t pad134[0x300 - 0x134];
    AIProcess* m_currentProcess;        // 300
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetUnconscious)
bool Cmd_SetUnconscious_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    uint32_t iCount = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iCount))
        return false;
    if (apRefObject) {
        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor) {
            if (iCount) {
                actor->StopCombatAlarm();
                if (actor->GetLifeState() != 3 && actor->m_currentProcess)
                    actor->m_currentProcess->SetCurrentProcessIdle(0);
                actor->SetUnconscious(true);
                actor->Actor_ClearPath();
                if (actor->m_currentProcess)
                    actor->m_currentProcess->SetIdleTimer(-1.0f);
            } else {
                if (actor->GetLifeState() == 3 && actor->m_currentProcess)
                    actor->m_currentProcess->SetCurrentProcessIdle(0);
                actor->SetUnconscious(false);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_SetUnconsciousFunction

// @f4 0x140501150  shared/tesforms/gameplay/TESScriptFunctions.cpp:11984
namespace ns_Script_GetUnconsciousFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetUnconsciousConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetUnconsciousFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetUnconsciousConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetUnconsciousFunction

// @f4 0x140501190  shared/tesforms/gameplay/TESScriptFunctions.cpp:12000
namespace ns_Script_SetRestrainedFunction {
class Script;

class TESFaction;


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void Actor_SetRestrained(Actor* actor, bool restrained);  // sets whether the actor is restrained
void Actor_ClearPath(Actor* actor);                   // refreshes the actor after being restrained

// src: STRING "SetRestrained" (help "A value of 1 will be restrained."), opcode 0x10f3; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Restrains (nonzero) or frees (zero) the calling actor.
bool Cmd_SetRestrained_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                               TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                               ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t iCount = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iCount)) {
        return false;
    }
    if (apRefObject) {
        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        if (actor) {
            if (iCount) {
                Actor_SetRestrained(actor, true);
                Actor_ClearPath(actor);
            } else {
                Actor_SetRestrained(actor, false);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_SetRestrainedFunction

// @f4 0x140501250  shared/tesforms/gameplay/TESScriptFunctions.cpp:12034
namespace ns_Script_GetRestrainedFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetRestrainedConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetRestrainedFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetRestrainedConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetRestrainedFunction

// @f4 0x140501290  shared/tesforms/gameplay/TESScriptFunctions.cpp:12049
namespace ns_Script_ForceFleeFunction {
// Reference: saved confirmed F03 script command FUN_0052a970; target has pointer arguments and an Actor operation with target-specific defaults.
class TESFileArray;
class TESBoundObject;
class BGSInventoryList;
class TESObjectREFR {public:
virtual void slot0();
virtual void GetFormComponentType();
virtual void InitializeDataComponent();
virtual void ClearDataComponent();
virtual void InitComponent();
virtual void slot5();
virtual void slot6();
virtual void InitializeData();
virtual void ClearData();
virtual void Load();
virtual void LoadPartial();
virtual void LoadEdit();
virtual void CreateDuplicateForm();
virtual void AddChange();
virtual void RemoveChange();
virtual void FindInFileFast();
virtual void CheckSaveGame();
virtual void SaveGame();
virtual void LoadGame();
virtual void InitLoadGame();
virtual void FinishLoadGame();
virtual void Revert();
virtual void InitItemImpl();
virtual void GetRevertFile();
virtual void GetDescriptionOwnerFile();
virtual void GetSavedFormType();
virtual void GetFormDetailedString();
virtual void GetKnown();
virtual void GetRandomAnim();
virtual void GetPlayable();
virtual void IsHeadingMarker();
virtual void IsHeadtrackMarker();
virtual void GetDangerous();
virtual void QHasCurrents();
virtual void GetObstacle();
virtual void QIsLODLandObject();
virtual void GetOnLocalMap();
virtual void GetMustUpdate();
virtual void SetOnLocalMap();
virtual void GetIgnoredBySandbox();
virtual void SetDelete();
virtual void SetAltered();
virtual void SaveObjectBound();
virtual void LoadObjectBound();
virtual void SavePreviewTransform();
virtual void LoadPreviewTransform();
virtual void IsBoundObject();
virtual void IsObject();
virtual void IsMagicItem();
virtual void IsWater();
virtual void slot50();
virtual void slot51();
virtual void GetRefCount();
virtual void GetTextForParsedSubTag();
virtual void Copy();
virtual void BelongsInGroup();
virtual void CreateGroupData();
virtual void GetFormEditorIDLength();
virtual void GetFormEditorID();
virtual void SetFormEditorID();
virtual void IsParentForm();
virtual void IsParentFormTree();
virtual void IsFormTypeChild();
virtual void LoopingActivate();
virtual void Activate();
virtual void SetFormID();
virtual void GetObjectTypeName();
virtual void QAvailableInGame();
virtual void GetObjectTemplate();
virtual void GetPreviewTransform();
virtual void GetSoundTagComponent();
virtual void GetFilledSlots();
virtual void GetFilledSlotsImpl();
virtual void GetDesirability();
virtual void Predestroy();
virtual void PreModelLoaderQueueing();
virtual void slot76();
virtual void slot77();
virtual void IsTalking();
virtual void ForceEditorLocation();
virtual void Update3DPosition();
virtual void UpdateSoundCallBack();
virtual void SetDialoguewithPlayer();
virtual void AddDynamicIdleCRC();
virtual void GetPreviousDynamicIdleCRCS();
virtual void GetFullLODRef();
virtual void SetFullLODRef();
virtual void GetSequencer();
virtual void QCanUpdateSync();
virtual void GetAllowPromoteToPersistent();
virtual void DoesFloat();
virtual void CheckForCurrentAliasPackage();
virtual void GetCurrentScene();
virtual void SetCurrentScene();
virtual void UpdateInDialogue();
virtual void GetExclusiveBranch();
virtual void SetExclusiveBranch();
virtual void StopCurrentDialogue();
virtual void FadeCurrentDialogue();
virtual void PauseCurrentDialogue();
virtual void ResumeCurrentDialogue();
virtual void SetActorCause();
virtual void GetActorCause();
virtual void GetActorWidthOrRefDiameter();
virtual void GetActorHeightOrRefBound();
virtual void GetStartingAngle();
virtual void GetStartingLocation();
virtual void SetStartingPosition();
virtual void UpdateRefLight();
virtual void RemoveItem();
virtual void AddWornOutfitImpl();
virtual void AddWornItem();
virtual void slot112();
virtual void slot113();
virtual void SetEquipStateLocked();
virtual void SendContainerChangedEvent();
virtual void UnequipArmorFromSlot();
virtual void RemoveAllObjectsWorn();
virtual void PostRemoveWornObject();
virtual void Set3DUpdateFlag();
virtual void ClearAll3DUpdateFlags();
virtual void AdjustItemWeight();
virtual void AddObjecttoContainer();
virtual void GetLookingAtLocation();
virtual void GetMagicCaster();
virtual void GetMagicTarget();
virtual void IsChild();
virtual void GetTemplateActorBase();
virtual void SetTemplateActorBase();
virtual void GetFaceNodeSkinned();
virtual void GetFaceNode();
virtual void ClampToGround();
virtual void DetachHavok();
virtual void InitHavok();
virtual void Load3D();
virtual void Release3DRelatedData();
virtual void Set3D();
virtual void ShouldBackgroundClone();
virtual void IsReadyForAttach();
virtual void slot139();
virtual void slot140();
virtual void GetFullyLoaded3D();
virtual void Is3rdPersonVisible();
virtual void PopulateGraphProjectsToLoad();
virtual void GetTESModel();
virtual void GetVisualsRace();
virtual void GetPhysicsTransform();
virtual void GetBoundMin();
virtual void GetBoundMax();
virtual void GetBehaviorRootNameOverrides();
virtual void GetBehaviorRootNameReplacement();
virtual void GetBehaviorRootData();
virtual void OnHeadInitialized();
virtual void InitNonNPCAnimation();
virtual void CheckAndFixSkinAndBoneOrder();
virtual void ModifyAnimationUpdateData();
virtual void ShouldSaveAnimationOnUnloading();
virtual void ShouldSaveAnimationOnSaving();
virtual void ShouldPerformRevert();
virtual void UpdateAnimation();
virtual void CollectPickNodes();
virtual void slot161();
virtual void slot162();
virtual void GetCurrentBiped();
virtual void SetBiped();
virtual void AttachWeapon();
virtual void RemoveWeapon();
virtual void CreateInventoryList();
virtual void DestroyInventoryList();
virtual void SetRunsInLow();
virtual void SetObjectReference();
virtual void MoveHavok();
virtual void GetLinearVelocity();
virtual void ApplyMovementDelta();
virtual void SetActionComplete();
virtual void SetMovementComplete();
virtual void Disable();
virtual void ResetInventory();
virtual void GetCurrent3D();
virtual void slot179();
virtual void slot180();
virtual void slot181();
virtual void slot182();
virtual void OnAddCellPerformQueueReference();
virtual void DoMoveToHigh();
virtual void TryMoveToMiddleLow();
virtual void TryChangeSkyCellActorsProcessLevel();
virtual void SetDisplayGeometry();
virtual void TryUpdateActorLastSeenTime();
virtual void SaveGameTest();
virtual void GetSaveParentCell();
virtual void SetParentCell();
virtual void IsDead();
virtual void ProcessInWater();
virtual void ApplyCurrent();
virtual void GetDecalGroup();
virtual void InitDefaultWornImpl();
virtual void HasKeywordHelper();
virtual void PlayPickUpSound();
virtual void GetHeading();
virtual void SetAvoidanceDisabled();
virtual void DrawWeaponMagicHands();
virtual void SetPosition();
virtual void KillDying();
virtual void Resurrect();
virtual void PutActorInChairBedQuick();
virtual void PutActorOnMountQuick();
virtual void Update();
virtual void UpdateNoAI();
virtual void UpdateMotionDrivenState();
virtual void UpdateCharacterControllerSimulationSettings();
virtual void PotentiallyFixRagdollState();
virtual void UpdateNonRenderSafe();
virtual void ShouldHandleEquipNow();
virtual void SetCrimeGoldValue();
virtual void ModCrimeGoldValue();
virtual void RemoveCrimeGoldValue();
virtual void GetCrimeGoldValue();
virtual void GoToPrison();
virtual void ServePrisonTime();
virtual void PayFine();
virtual void GetCurrentEyeLevel();
virtual void SetInDialoguewithPlayer();
virtual void GetCannibal();
virtual void SetCannibal();
virtual void GetVampireFeed();
virtual void SetVampireFeed();
virtual void InitiateVampireFeedPackage();
virtual void InitiateCannibalPackage();
virtual void GetEyeHeading();
virtual void GetEyeAngles();
virtual void GetEyeVector();
virtual void SetRefraction();
virtual void GetAcrobatics();
virtual void Get3DUpdateFlag();
virtual void DropObject();
virtual void PickUpObject();
virtual void AttachArrow();
virtual void DetachArrow();
virtual void ReloadWeapon();
virtual void UseAmmo();
virtual void CalculateCachedOwnerIsInCombatantFaction();
virtual void GetCombatGroup();
virtual void SetCombatGroup();
virtual void CheckValidTarget();
virtual void InitiateDialogue();
virtual void EndDialogue();
virtual void SetUpTalkingActivatorActor();
virtual void Operation(unsigned,unsigned,unsigned,bool,void*,void*,float,float);
virtual void InitiateGetUpPackage();
virtual void PutCreatedPackage();
virtual void UpdateAlpha();
virtual void SetAlpha();
virtual void GetAlpha();
virtual bool Blocked();
TESFileArray* SourceFiles_pArray;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* pSinksA_pBuffer;
void* field70;
void* field78;
void* pPendingRegistersA_pBuffer;
void* field88;
void* field90;
void* pPendingUnregistersA_pBuffer;
void* fielda0;
void* fielda8;
void* fieldb0;
TESObjectCELL* pParentCell;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
TESBoundObject* data_pObjectReference;
void* fielde8;
LOADED_REF_DATA* pLoadedData;
BGSInventoryList* pInventoryList;
ExtraDataList* spExtraList_pPtr;
void* field108;
void* field110;
void* pPostUpdateDispelList;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* pEditorLocForm;
void* pEditorLocation;
};
class Actor:public TESObjectREFR {public:void* process;};extern TESObjectREFR* pPlayer_2;extern const float real_bf800000;
extern bool Script_ParseParameters(void*,void*,unsigned*,TESObjectREFR*,void*,void*,void*,...);
bool Script_ForceFleeFunction(void* apParameters,void* apCompiledParams,TESObjectREFR* apRefObject,void* apContainer,void* apScript,void* apScriptLocals,double* afReturnValue,unsigned* auiOffset){void* pref=0;void* pcell=0;if(!Script_ParseParameters(apParameters,apCompiledParams,auiOffset,apRefObject,apContainer,apScript,apScriptLocals,&pcell,&pref))return false;if(apRefObject!=pPlayer_2 && apRefObject){Actor* actor=dynamic_cast<Actor*>(apRefObject);if(actor && actor->process && !actor->Blocked())actor->Operation(0,0,0,true,pcell,pref,real_bf800000,real_bf800000);}return true;}
}   // namespace ns_Script_ForceFleeFunction

// @f4 0x1405013a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12087
namespace ns_Script_GetOffersServiceNowFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_GetOffersServiceConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_GetOffersServiceNowFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_GetOffersServiceConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_GetOffersServiceNowFunction

// @f4 0x1405013e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1436
namespace ns_Script_SetActiveWeather {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESWeather;

// The object 0x140128cb0 returns; it applies a weather to the world.
class WeatherHost {
public:
    void Sky_SetWeatherExternal(TESWeather* weather, bool forceOverride, bool quiet);  // switches the active weather
};

WeatherHost* Sky_GetInstance();  // the weather host

extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes command results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetWeather" (short name "sw", help "Sets the active weather to the specified type"), opcode 0x1104; this
// is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Switches to the given weather; the optional integer makes it an override, and console echo decides the verbosity.
bool Cmd_SetWeather_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                            TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue,
                            uint32_t& auiOffset)
{
    TESWeather* pnewWeather = NULL;
    int32_t ioverride = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pnewWeather, &ioverride)) {
        return false;
    }
    bool quiet = !Script_m_bSystemOutput;
    bool overrideWeather = ioverride != 0;
    Sky_GetInstance()->Sky_SetWeatherExternal(pnewWeather, overrideWeather, quiet);
    return true;
}
}   // namespace ns_Script_SetActiveWeather

// @f4 0x1405014a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1476
namespace ns_Script_ReleaseWeatherOverride {
void* Sky_GetInstance();
void Sky_ReleaseWeatherOverride(void*);

bool Script_ReleaseWeatherOverride()
{
    Sky_ReleaseWeatherOverride(Sky_GetInstance());
    return true;
}
}   // namespace ns_Script_ReleaseWeatherOverride

// @f4 0x1405014c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12241
namespace ns_Script_IsTimePassingFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsTimePassingConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsTimePassingFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsTimePassingConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsTimePassingFunction

// @f4 0x140501500  shared/tesforms/gameplay/TESScriptFunctions.cpp:12257
// Always true (a trivial override).
bool Script_TrapUpdateFunction()
{
    return true;
}

// @f4 0x140501510  shared/tesforms/gameplay/TESScriptFunctions.cpp:12280
namespace ns_Script_DoTrapFunction {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// What a trap hit passes to the reference it hits (only the members set here; the rest stay unset).
struct TrapHitData {
    uint32_t sourceHandle;   // 00  handle of the trap reference
    float value04;           // 04
    float value08;           // 08
    float value0C;           // 0C
    float value10;           // 10
    float value14;           // 14
    float value18;           // 18
    bool flag1C;             // 1C
    uint8_t pad1D[0x23];     // 1D
    uint32_t unk40;          // 40
};

// The reference class's virtual functions up to slot 112 (vtable offset 0x380); the earlier slots are not used here.
class TESObjectREFRVirtuals112 {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void TakeTrapHit(TrapHitData* hit);  // 112
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the invalid handle

uint32_t* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* handle, TESObjectREFR* ref);  // makes a handle for a reference

// src: STRING "DoTrap" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Hits the calling reference with a trap: the trap reference and seven parsed values go into the hit data.
bool Cmd_DoTrap_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                        TESObjectREFR* refObject, TESObjectREFR* apContainer, Script* apScript,
                        ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    if (refObject) {
        TESObjectREFR* ptrap = NULL;
        float value1 = 0;
        float fleveledDamage = 0;
        float fpushback = 0;
        float fdeathPushback = 0;
        float fminVelocity = 0;
        float fstagger = 0;
        int32_t icontinuous = 0;
        if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, refObject, apContainer, apScript, apScriptLocals, &ptrap,
                          &value1, &fleveledDamage, &fpushback, &fdeathPushback, &fminVelocity, &icontinuous, &fstagger)) {
            uint32_t handle;
            if (ptrap && (*reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(ptrap) + 0x28) & 0x3FF) == 0) {
                handle = BSUntypedPointerHandle_21_5_hNull;
            } else {
                uint32_t made;
                BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&made, ptrap);
                handle = made;
            }
            TrapHitData data;
            data.sourceHandle = handle;
            data.value04 = value1;
            data.value08 = fleveledDamage;
            data.value0C = fminVelocity;
            data.value10 = fpushback;
            data.value14 = fdeathPushback;
            data.value18 = fstagger;
            data.flag1C = icontinuous != 0;
            data.unk40 = 0;
            reinterpret_cast<TESObjectREFRVirtuals112*>(refObject)->TakeTrapHit(&data);
        }
    }
    return true;
}
}   // namespace ns_Script_DoTrapFunction

// @f4 0x140501680  shared/tesforms/gameplay/TESScriptFunctions.cpp:12318
namespace ns_Script_UseSkillFunction {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
// The target of the follow-up call (virtual 0x840).
class PlayerCharacter
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk032();
    virtual void Unk033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk070();
    virtual void Unk071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState();
    virtual void HasBeenAttacked();
    virtual void SetBeenAttacked();
    virtual void Apply(void* object, float amount, void* extra); // 0x840
};

extern PlayerCharacter* pPlayer_2;

bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, void** object, float* amount);

// Reasoned: runs the check; when it reports an object and a positive amount, applies it.
bool Script_UseSkillFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* pinfo = NULL;
    float fValue = 0.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pinfo, &fValue))
        return false;
    if (pinfo && fValue > 0.0f)
        pPlayer_2->Apply(pinfo, fValue, NULL);
    return true;
}
}   // namespace ns_Script_UseSkillFunction

// @f4 0x140501730  shared/tesforms/gameplay/TESScriptFunctions.cpp:12342
namespace ns_Script_IncrementSkillFunction {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class ActorValueInfo;
class BGSNote;

class PlayerCharacter {
public:
    void IncrementSkill(ActorValueInfo* skill, int32_t points);  // raises one of the player's skills
    void PlayerCharacter_AddNote(BGSNote* note);                          // adds a note (holotape) to the player
};

extern PlayerCharacter* pPlayer_2;  // the player


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "IncrementPCSkill" (short name "IncPCS", help "Increase the player's skill by one point. [IncrementSkill onehanded]"), opcode 0x110f; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Raises the given player skill by one point.
bool Cmd_IncrementPCSkill_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                  TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                  ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    ActorValueInfo* pinfo = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pinfo)) {
        return false;
    }
    pPlayer_2->IncrementSkill(pinfo, 1);
    return true;
}
}   // namespace ns_Script_IncrementSkillFunction

// @f4 0x1405017b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12365
namespace ns_Script_UpdateLevelFunction {
class Script;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    uint16_t Actor_GetLevel();           // the player's level
    void UpdateLevel();               // advances the player's level for the experience gained
};

extern PlayerCharacter* pPlayer_2;  // the player

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: UpdateLevel)
bool Cmd_UpdateLevel_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    const uint16_t oldLevel = pPlayer_2->Actor_GetLevel();
    pPlayer_2->UpdateLevel();
    const uint16_t newLevel = pPlayer_2->Actor_GetLevel();
    if (newLevel > oldLevel && Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Player Level advanced from %u to %u", oldLevel, newLevel);
    return true;
}
}   // namespace ns_Script_UpdateLevelFunction

// @f4 0x140501830  shared/tesforms/gameplay/TESScriptFunctions.cpp:12388
namespace ns_Script_SetCanPCFastTravelFunction {

// One layer of input enabling; its first field is the layer's id.
struct BSInputEnableLayer {
    uint32_t layerID;  // 00
};

// src: public modding-community class name. Grants and blocks groups of user input per layer.
class BSInputEnableManager {
public:
    void AllocateNewLayer(BSInputEnableLayer** layer, const char* debugName);                    // allocates a layer
    void EnableOtherEvent(uint32_t layerID, uint32_t flags, bool enable, uint32_t priority);  // sets flags on a layer
};

extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;  // the input-enable manager
extern BSInputEnableLayer* ScriptUtil_pEnableLayer;     // the layer the console and old scripts use

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "EnableFastTravel" (short name "EnableFast"), opcode 0x1111; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Allows (nonzero) or blocks (zero) fast travel through the console's input-enable layer, creating the layer first.
bool Cmd_EnableFastTravel_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                  TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                  ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t ienable = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &ienable)) {
        return false;
    }
    if (!ScriptUtil_pEnableLayer) {
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->AllocateNewLayer(&ScriptUtil_pEnableLayer, "Console/old script system");
        if (!ScriptUtil_pEnableLayer) {
            return true;
        }
    }
    BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableOtherEvent(ScriptUtil_pEnableLayer->layerID, 4, ienable != 0, 3);
    return true;
}
}   // namespace ns_Script_SetCanPCFastTravelFunction

// @f4 0x1405018f0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1161
namespace ns_Script_GetOwnershipFunction {

// The global holder of the default target form at +0xE0.
struct DefaultTargetHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    TESForm* defaultTarget;
};

// Evaluation context built on the stack from the calling reference.
class TESQuest;

extern DefaultTargetHolder* pPlayer_2;

bool Script_ParseParameters(void* paramInfo, void* scriptData, uint32_t* opcodeOffsetPtr, TESObjectREFR* thisObj, void* containingObj, void* script, void* locals, ...);
ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* context, TESObjectREFR* subject);
void Script_GetOwnershipConditionFunction(ConditionCheckParams* context, TESForm* target, uint32_t flags, float* result);

// Script command: reads an optional form argument (default target when absent) and evaluates it for the calling reference.
bool Script_GetOwnershipFunction(void* apParameters, void* apCompiledParams, TESObjectREFR* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, float& result, uint32_t* auiOffset)
{
    result = 0.0f;
    TESForm* form = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &form)) {
        return false;
    }
    if (!form) {
        form = pPlayer_2->defaultTarget;
    }
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetOwnershipConditionFunction(&kdata, form, 0, &result);
    return true;
}
}   // namespace ns_Script_GetOwnershipFunction

// @f4 0x1405019c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1182
extern "C" {
extern void* pPlayer_2;

bool Script_ParseParameters(void* a1, void* a2, void* a3, void* a4,
                   void* a5, void* a6, void* a7, void** a8);
void ExtraDataList_SetOwnership(void* a1, void* a2, void* a3);
}

struct GlobalDefaults {
    char pad[0xe0];
    void* fallback;
};

struct TargetObject {
    void** vtable;
    char pad[0xf8];
    void* field100;
};

extern "C" bool Script_SetOwnershipFunction(void* apParameters, void* apCompiledParams, TargetObject* apRefObject, void* apContainer,
                              void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset)
{
    void* result = nullptr;

    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &result))
        return false;

    if (!result)
        result = ((GlobalDefaults*)pPlayer_2)->fallback;

    if (apRefObject) {
        ExtraDataList_SetOwnership(apRefObject->field100, result, nullptr);
        void (__fastcall* fn)(TargetObject*, uint32_t) =
            (void (__fastcall*)(TargetObject*, uint32_t))apRefObject->vtable[13];
        fn(apRefObject, 0x40);
    }
    return true;
}

// @f4 0x140501a70  shared/tesforms/gameplay/TESScriptFunctions.cpp:1206
namespace ns_Script_GetActorRefOwnerFunction {
class Script;

// stand-in: TESForm (only the name getters and the form ID are used here)
class TESForm {
public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf028();
    virtual void vf030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf190();
    virtual void vf198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual int32_t GetFormEditorIDLength();            // 1c8 whether the form has a full name to show
    virtual const char* GetFormEditorID();        // 1d0 the full name

    const char* TESObjectREFR_GetBaseFullName();        // the editor name

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
};

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    TESForm* GetOwnerAsRef();           // the owner of the reference
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x100];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton

// src: string in the executable (console command table: IsActorRefOwner)
bool Cmd_IsActorRefOwner_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    afReturnValue = 0;
    TESForm* owner = apRefObject->m_extraList->GetOwnerAsRef();
    if (owner) {
        afReturnValue = 1.0f;
        const char* name = owner->GetFormEditorIDLength() ? owner->GetFormEditorID() : owner->TESObjectREFR_GetBaseFullName();
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("%s (%08x) is the owner.", name, owner->m_formID);
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Not owned by a ref.");
    }
    return true;
}
}   // namespace ns_Script_GetActorRefOwnerFunction

// @f4 0x140501b10  shared/tesforms/gameplay/TESScriptFunctions.cpp:1230
namespace ns_Script_SetActorRefOwnerFunction {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
// The context object that receives the result; slot 13 of its vtable takes a state flag.
class TESObjectREFR
{
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void SetStateFlag(uint32_t flag);
};

bool Script_ParseParameters(void* first, void* second, void* source, TESObjectREFR* context, void* fourth, void* fifth,
                   void* sixth, void** result);
void ExtraDataList_SetOwnership(void* holder, void* result, bool replace);

extern void* pPlayer_2;

// Runs Script_ParseParameters; on success hands its result (or the default one) to the context's holder and flags the context.
bool Script_SetActorRefOwnerFunction(void* apParameters, void* apCompiledParams, TESObjectREFR* apRefObject, void* apContainer, void* apScript, void* apScriptLocals,
                   void* afReturnValue, void* auiOffset)
{
    void* powner = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &powner))
        return false;
    if (!powner)
        powner = pPlayer_2;
    if (apRefObject)
    {
        ExtraDataList_SetOwnership(*(void* *)&((fields::TESObjectREFR *)apRefObject)->spExtraList_pPtr, powner, false);
        apRefObject->SetStateFlag(0x40);
    }
    return true;
}
}   // namespace ns_Script_SetActorRefOwnerFunction

// @f4 0x140501bb0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1254
extern bool ExtraDataList_HasOwnerRef(const void *value);
// src: reasoned seven-argument condition callback, writing a numeric boolean.
bool EvaluateReferencedObjectCondition(void *, void *, const void *reference,
    void *, void *, void *, float *result) {
  *result = 0.0f;
  const void *value = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(reference) + 0x100);
  if (ExtraDataList_HasOwnerRef(value))
    *result = 1.0f;
  return true;
}

// @f4 0x140501bf0  shared/tesforms/gameplay/TESScriptFunctions.cpp:24838
namespace ns_Script_IsTimeSpanSunriseFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsTimeSpanSunriseConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsTimeSpanSunriseFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsTimeSpanSunriseConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsTimeSpanSunriseFunction

// @f4 0x140501c30  shared/tesforms/gameplay/TESScriptFunctions.cpp:24864
namespace ns_Script_IsTimeSpanMorningFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsTimeSpanMorningConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsTimeSpanMorningFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsTimeSpanMorningConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsTimeSpanMorningFunction

// @f4 0x140501c70  shared/tesforms/gameplay/TESScriptFunctions.cpp:24890
namespace ns_Script_IsTimeSpanAfternoonFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsTimeSpanAfternoonConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsTimeSpanAfternoonFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsTimeSpanAfternoonConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsTimeSpanAfternoonFunction

// @f4 0x140501cb0  shared/tesforms/gameplay/TESScriptFunctions.cpp:24916
namespace ns_Script_IsTimeSpanEveningFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsTimeSpanEveningConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsTimeSpanEveningFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsTimeSpanEveningConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsTimeSpanEveningFunction

// @f4 0x140501cf0  shared/tesforms/gameplay/TESScriptFunctions.cpp:24942
namespace ns_Script_IsTimeSpanSunsetFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsTimeSpanSunsetConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsTimeSpanSunsetFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsTimeSpanSunsetConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsTimeSpanSunsetFunction

// @f4 0x140501d30  shared/tesforms/gameplay/TESScriptFunctions.cpp:24968
namespace ns_Script_IsTimeSpanNightFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsTimeSpanNightConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsTimeSpanNightFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsTimeSpanNightConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsTimeSpanNightFunction

// @f4 0x140501d70  shared/tesforms/gameplay/TESScriptFunctions.cpp:24994
namespace ns_Script_IsTimeSpanMidnightFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsTimeSpanMidnightConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsTimeSpanMidnightFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsTimeSpanMidnightConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsTimeSpanMidnightFunction

// @f4 0x140501db0  shared/tesforms/gameplay/TESScriptFunctions.cpp:25020
namespace ns_Script_IsTimeSpanDayAnyFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsTimeSpanDayAnyConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsTimeSpanDayAnyFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsTimeSpanDayAnyConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsTimeSpanDayAnyFunction

// @f4 0x140501df0  shared/tesforms/gameplay/TESScriptFunctions.cpp:25046
namespace ns_Script_IsTimeSpanNightAnyFunction {
void ConditionCheckParams_ctor_TESObjectREFR(CallFrame* control, const void* input);
uintptr_t Script_IsTimeSpanNightAnyConditionFunction(CallFrame* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t Script_IsTimeSpanNightAnyFunction(void*, void*, const void* apRefObject, void*, void*, void*, void* afReturnValue)
{
    CallFrame kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    return Script_IsTimeSpanNightAnyConditionFunction(&kdata, 0, 0, afReturnValue);
}
}   // namespace ns_Script_IsTimeSpanNightAnyFunction

// @f4 0x140501e30  shared/tesforms/gameplay/TESScriptFunctions.cpp:12413
namespace ns_Script_GetCellOwnershipFunction {
struct ObjectReference;
struct OwnerForm;

struct PlayerCharacter
{
    unsigned char stateBeforeOwner[0xe0];
    OwnerForm* defaultOwner;
};


extern PlayerCharacter* pPlayer_2;

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* caller, Script* script,
                   ScriptLocals* locals, ...);
ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* context, ObjectReference* subject);
bool Script_GetCellOwnershipConditionFunction(ConditionCheckParams* context, ObjectReference* reference, OwnerForm* owner,
                   float* result);

bool Script_GetCellOwnershipFunction(const ScriptParameter* apParameters, const uint8_t* apCompiledParams,
                   ObjectReference* apRefObject, ObjectReference* apContainer, Script* apScript,
                   ScriptLocals* apScriptLocals, float* result, unsigned int& auiOffset)
{
    *result = 0.0f;
    ObjectReference* pcell = 0;
    OwnerForm* owner = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                       &pcell, &owner))
        return false;

    if (!owner)
        owner = pPlayer_2->defaultOwner;

    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetCellOwnershipConditionFunction(&kdata, pcell, owner, result);
    return true;
}
}   // namespace ns_Script_GetCellOwnershipFunction

// @f4 0x140501f10  shared/tesforms/gameplay/TESScriptFunctions.cpp:12436
namespace ns_Script_SetCellOwnershipFunction {
struct ProcessLists {
    uint8_t unk00[0xe0];
    void* defaultTarget;
};

extern ProcessLists* pPlayer_2;

bool Script_ParseParameters(void* a, void* b, void* h, void* c, void* d, void* e, void* f, void** second, void** first);
void TESObjectCELL_SetCellOwnership(void* second, void* first);

// Runs the lookup and notifies the found object with its target (or the default target).
bool Script_SetCellOwnershipFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue, void* auiOffset) {
    void* powner = 0;
    void* pcell = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pcell, &powner)) {
        return false;
    }
    if (!powner) {
        powner = pPlayer_2->defaultTarget;
    }
    if (pcell) {
        TESObjectCELL_SetCellOwnership(pcell, powner);
    }
    return true;
}
}   // namespace ns_Script_SetCellOwnershipFunction

// @f4 0x140501fa0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12463
namespace ns_Script_IsHorseStolenFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_IsHorseStolenConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_IsHorseStolenFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsHorseStolenConditionFunction(&kdata, 0, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_IsHorseStolenFunction

// @f4 0x140501fe0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12477
namespace ns_Script_SetCellFullNameFunction {

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters


// stand-in: TESFullName (a form's display name)
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void nameVf008();
    virtual void nameVf010();
    virtual void nameVf018();
    virtual void nameVf020();
    virtual void nameVf028();
    virtual void nameVf030();
    virtual void nameVf038();
    virtual const char* nameVf040();        // 40: the full name

    void SetFullName(const char* name);   // sets the full name

    uint8_t pad08[0x10 - 0x08];
};


// stand-in: a form with a name (the second parameter)
class TESNamedForm : public TESForm, public TESFullName {
};

// src: string in the executable (console command table: SetCellFullName)
bool Cmd_SetCellFullName_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESObjectCELL* pcell = 0;
    TESNamedForm* pmessage = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pcell, &pmessage))
        return false;
    if (pcell && pmessage) {
        pcell->SetFullName(pmessage->nameVf040());
        pcell->AddChange(4);
    }
    return true;
}
}   // namespace ns_Script_SetCellFullNameFunction

// @f4 0x140502090  shared/tesforms/gameplay/TESScriptFunctions.cpp:12502
namespace ns_Script_SetActorFullNameFunction {
class Actor;

// stand-in: TESForm (virtuals up to AddChange)
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf28();
    virtual void vf30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t changeFlags);   // 68

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};



// stand-in: a TESNPC up to its TESFullName component
class TESNPCBase : public TESForm {
public:
    uint8_t pad20[0x120 - 0x20];
};

// stand-in: TESNPC
class TESNPC : public TESNPCBase, public TESFullName {};

// stand-in: a BGSTalkingActivator up to its TESFullName component
class BGSTalkingActivatorBase : public TESForm {
public:
    uint8_t pad20[0x68 - 0x20];
};

// stand-in: BGSTalkingActivator
class BGSTalkingActivator : public BGSTalkingActivatorBase, public TESFullName {};

// stand-in: TESObjectREFR (only the form type and the base object are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* GetActorBase();            // the actor's base object
};

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetActorFullName)
bool Cmd_SetActorFullName_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* thisObj,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    BGSMessage* message = 0;
    if (thisObj) {
        if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, thisObj, apContainer, apScript, apScriptLocals, &message))
            return false;
        if (message) {
            Actor* actor = thisObj->AsActor();
            if (actor) {
                const char* name = message->GetFullName();
                actor->GetActorBase()->SetFullName(name);
                actor->GetActorBase()->AddChange(0x20);
                return true;
            }
            TESForm* base = thisObj->m_baseObject;
            if (base->m_formType == 0x1c) {
                ((BGSTalkingActivator*)base)->SetFullName(message->GetFullName());
                base->AddChange(4);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_SetActorFullNameFunction

// @f4 0x1405021a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12542
namespace ns_Script_IsSneakingFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_IsSneakingConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_IsSneakingFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsSneakingConditionFunction(&kdata, 0, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_IsSneakingFunction

// @f4 0x1405021e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12556
namespace ns_Script_IsRunningFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_IsRunningConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_IsRunningFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsRunningConditionFunction(&kdata, 0, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_IsRunningFunction

// @f4 0x140502220  shared/tesforms/gameplay/TESScriptFunctions.cpp:12570
namespace ns_Script_IsSprintingFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_IsSprintingConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_IsSprintingFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsSprintingConditionFunction(&kdata, 0, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_IsSprintingFunction

// @f4 0x140502260  shared/tesforms/gameplay/TESScriptFunctions.cpp:12584
namespace ns_Script_GetWantBlockingFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetWantBlockingConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_GetWantBlockingFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetWantBlockingConditionFunction(&kdata, 0, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_GetWantBlockingFunction

// @f4 0x1405022a0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12598
namespace ns_Script_IsBlockingFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_IsBlockingConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_IsBlockingFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsBlockingConditionFunction(&kdata, 0, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_IsBlockingFunction

// @f4 0x1405022e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12612
namespace ns_Script_GetFriendHitFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_GetFriendHitConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_GetFriendHitFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_GetFriendHitConditionFunction(&kdata, 0, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_GetFriendHitFunction

// @f4 0x140502320  shared/tesforms/gameplay/TESScriptFunctions.cpp:12626
namespace ns_Script_IsInCombatFunction {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	int u0;
	char pad04[0xc];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char Script_ParseParameters(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void ConditionCheckParams_ctor_TESObjectREFR(void*, unsigned __int64);
void Script_IsInCombatConditionFunction(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char Script_IsInCombatFunction(unsigned __int64 apParameters, unsigned __int64 apCompiledParams, unsigned __int64 apRefObject, unsigned __int64 apContainer, unsigned __int64 apScript, unsigned __int64 apScriptLocals, unsigned __int64 afReturnValue, unsigned __int64 auiOffset)
{
	Localm88 iflag;
	iflag.u0 = 0;
	unsigned char parseParameters = Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iflag);
	if (!(unsigned char)parseParameters)
	{
	return (unsigned char)parseParameters;
	}
	ConditionCheckParams_ctor_TESObjectREFR(&iflag.k10, apRefObject);
	Script_IsInCombatConditionFunction(&iflag.k10, iflag.u0, 0, afReturnValue);
	return 1;
}
}   // namespace ns_Script_IsInCombatFunction

// @f4 0x1405023c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12645
namespace ns_Script_SetPackageDurationFunction {


// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad08[0x300 - 0x08];
    AIProcess* m_currentProcess;        // 300
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetPackDuration)
bool Cmd_SetPackDuration_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float fvalue = 0;
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fvalue))
        return false;
    if (actor) {
        if (actor->m_currentProcess)
            actor->m_currentProcess->SetPackageEndTimerValue(fvalue);
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Package duration is set to  %.02f ", fvalue);
    }
    return true;
}
}   // namespace ns_Script_SetPackageDurationFunction

// @f4 0x1405024e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12672
namespace ns_Script_PlayMagicShader {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;
class TES;
class TESObjectCELL;

extern PlayerCharacter* pPlayer_2;  // the player
extern TES* tes_2;              // the world/cell manager
extern __declspec(thread) uint32_t etMemContextS;  // this thread's current allocation context

// The reference class's virtual functions up to slot 140 (vtable offset 0x460); the earlier slots are not used here.
class TESObjectREFRVirtuals140 {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk112();
    virtual void Unk113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk139();
    virtual NiAVObject* Get3D();  // 140
};

bool TES_IsCellLoaded(TES* tes, TESObjectCELL* cell, bool unk);  // whether the cell is loaded
// Plays a visual form (an effect shader or an art object) on a reference.
void ReferenceEffect_InstantiateTransientHitEffect_TESEffectShader(TESObjectREFR* ref, TESForm* visual, float duration, void* unk1, bool unk2, bool unk3, void* unk4,
                   bool unk5);

// src: STRING "PlayMagicShaderVisuals" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Plays an effect shader on the calling reference (or the player) for the given duration (default -1) when its cell
// is loaded and it has 3D. The thread's allocation context is set to 0x5C while it plays.
bool Cmd_PlayMagicShaderVisuals_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                        ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float ftime = -1.0f;
    TESForm* pshader = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pshader,
                       &ftime)) {
        return false;
    }
    if (!apRefObject) {
        apRefObject = reinterpret_cast<TESObjectREFR*>(pPlayer_2);
    }
    if (TES_IsCellLoaded(tes_2, *reinterpret_cast<TESObjectCELL**>(reinterpret_cast<char*>(apRefObject) + 0xB8), false) &&
        reinterpret_cast<TESObjectREFRVirtuals140*>(apRefObject)->Get3D()) {
        const uint32_t savedContext = etMemContextS;
        etMemContextS = 0x5C;
        ReferenceEffect_InstantiateTransientHitEffect_TESEffectShader(apRefObject, pshader, ftime, NULL, false, false, NULL, false);
        etMemContextS = savedContext;
    }
    return true;
}
}   // namespace ns_Script_PlayMagicShader

// @f4 0x1405027c0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12815
namespace ns_Script_StopMagicShader {
class Script;
class TESEffectShader;

// stand-in: TESObjectREFR (only the display name is used here)
class TESObjectREFR {
public:
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name
};

// stand-in: the manager of the running effect shaders and art objects
class ReferenceEffectController {
public:
    void ProcessLists_FinishShaderEffect(TESObjectREFR* target, TESEffectShader* shader);  // stops the shader on the target
};

extern ReferenceEffectController* BSTSingletonSDMBase_pinstanceS_ProcessLists;    // the reference effect manager
extern TESObjectREFR* pPlayer_2;    // the player reference


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton

bool Script_ParseParameters(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: StopMagicShaderVisuals)
bool Cmd_StopMagicShaderVisuals_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float ftime = -1.0f;
    TESEffectShader* pshader = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pshader,
            &ftime))
        return false;
    if (!apRefObject)
        apRefObject = pPlayer_2;
    BSTSingletonSDMBase_pinstanceS_ProcessLists->ProcessLists_FinishShaderEffect(apRefObject, pshader);
    if (apRefObject->TESObjectREFR_GetBaseFullName()) {
        ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        log->ConsoleLog_PrintLine("Shader effect has been removed from %s", apRefObject->TESObjectREFR_GetBaseFullName());
        return true;
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Shader effect has been removed from reference");
    return true;
}
}   // namespace ns_Script_StopMagicShader

// @f4 0x1405028b0  shared/tesforms/gameplay/TESScriptFunctions.cpp:12845
namespace ns_Script_StopMagicEffect {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;

extern PlayerCharacter* pPlayer_2;  // the player
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;     // the process lists, which play effect shaders and art on references

void ProcessLists_FinishModelEffect(ProcessLists* manager, TESObjectREFR* target, void* effectShader);  // stops an effect shader on a reference
void ProcessLists_FinishShaderEffect(ProcessLists* manager, TESObjectREFR* target, void* artObject);     // stops an art object on a reference
const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);                                 // a reference's display name, or NULL

// A pointer member of an object.
inline void* PointerAt(const void* object, uint32_t offset)
{
    return *reinterpret_cast<void* const*>(static_cast<const char*>(object) + offset);
}

// src: STRING "StopMagicEffectVisuals" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Stops the effect shader and art object of a magic effect on the calling reference (or the player). They come from
// the effect's visual data (+0x138) when it has some, otherwise from the effect itself (+0x108 and +0xA8).
bool Cmd_StopMagicEffectVisuals_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                        ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float ftime = -1.0f;
    EffectSetting* peffect = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &peffect,
                       &ftime)) {
        return false;
    }
    if (!apRefObject) {
        apRefObject = reinterpret_cast<TESObjectREFR*>(pPlayer_2);
    }
    if (peffect) {
        void* visuals = PointerAt(peffect, 0x138);
        void* effectShader = visuals ? PointerAt(visuals, 0x20) : PointerAt(peffect, 0x108);
        void* artObject = visuals ? PointerAt(visuals, 0x28) : PointerAt(peffect, 0xA8);
        if (effectShader) {
            ProcessLists_FinishModelEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, apRefObject, effectShader);
        }
        if (artObject) {
            ProcessLists_FinishShaderEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, apRefObject, artObject);
        }
        if (Script_m_bSystemOutput) {
            if (TESObjectREFR_GetBaseFullName(apRefObject)) {
                ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                console->ConsoleLog_PrintLine("Visual effect has been removed from %s", TESObjectREFR_GetBaseFullName(apRefObject));
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Visual effect has been removed from reference");
            }
        }
    }
    return true;
}
}   // namespace ns_Script_StopMagicEffect

// @f4 0x140502a10  shared/tesforms/gameplay/TESScriptFunctions.cpp:12935
namespace ns_Script_PreloadMagicEffect {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class EffectSetting;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PreloadMagicEffect", opcode 0x1163; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Magic Effect argument; this build does nothing further with it.
bool Cmd_PreloadMagicEffect_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                    ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    EffectSetting* peffectSetting = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &peffectSetting)) {
        return false;
    }
    return true;
}
}   // namespace ns_Script_PreloadMagicEffect

// @f4 0x140502a70  shared/tesforms/gameplay/TESScriptFunctions.cpp:12961
namespace ns_Script_SetActorAlpha {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;

class Actor
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk032();
    virtual void Unk033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk070();
    virtual void Unk071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateProcessState();

    unsigned int unk08;
    unsigned int unk0C;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char formType;
    char pad1B[0x300 - 0x1B];
    AIProcess* currentProcess;
};

extern Actor* pPlayer_2;

bool Script_ParseParameters(void* vm, void* stackId, void* arg8, Actor* ref, void* arg4, void* arg5, void* arg6,
                   float* value, int* mode);
void AIProcess_SetAlphaMult(AIProcess* process, float value);

// Reads a value and mode through Script_ParseParameters, clamps the value to [0, 1] (offset when the mode
// is zero) and hands it to the target actor's process, defaulting to pPlayer_2 when no
// reference is given.
bool Script_SetActorAlpha(void* apParameters, void* apCompiledParams, Actor* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue,
                   void* auiOffset)
{
    float fpercent = 0.0f;
    int ifade = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fpercent, &ifade)) {
        return false;
    }

    if (!apRefObject) {
        apRefObject = pPlayer_2;
    }
    Actor* actor = apRefObject->formType == 0x41 ? apRefObject : 0;
    if (actor && apRefObject->currentProcess) {
        float lower = 0.0f;
        if (fpercent >= 0.0f) {
            lower = fpercent;
        }
        fpercent = lower > 1.0f ? 1.0f : lower;
        if (ifade == 0) {
            fpercent += 2.0f;
        }
        AIProcess_SetAlphaMult(apRefObject->currentProcess, fpercent);
        apRefObject->UpdateProcessState();
    }
    return true;
}
}   // namespace ns_Script_SetActorAlpha

// @f4 0x140502b80  shared/tesforms/gameplay/TESScriptFunctions.cpp:12994
namespace ns_Script_ResetCellFunction {


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ResetInterior", opcode 0x1127; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Resets the given interior cell.
bool Cmd_ResetInterior_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                               TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                               ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESObjectCELL* pcell = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pcell)) {
        return false;
    }
    if (pcell) {
        pcell->SetDetachTime(-1, false);
    }
    return true;
}
}   // namespace ns_Script_ResetCellFunction

// @f4 0x140502c00  shared/tesforms/gameplay/TESScriptFunctions.cpp:3474
namespace ns_Script_IsAnimPlayingFunction {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class NiControllerManager;

// The reference class's virtual functions up to slot 140 (vtable offset 0x460); the earlier slots are not used here.
class TESObjectREFRVirtuals140 {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk112();
    virtual void Unk113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk139();
    virtual NiAVObject* Get3D();  // 140
};

// A scene graph object's virtual functions up to slot 4 (vtable offset 0x20); the earlier slots are not used here.
class NiObjectVirtuals4 {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void* AsNode();  // 4
};

// An animation sequence (only its state is used: nonzero while it plays).
struct NiControllerSequenceState {
    uint8_t pad00[0x68];  // 00
    int32_t state;        // 68
};

// The controller manager's sequence list (+0x50) and its count (+0x5A).
struct NiControllerManager {
    uint8_t pad00[0x50];                     // 00
    NiControllerSequenceState** m_kSequenceArray_m_pBase;   // 50
    uint16_t m_kSequenceArray_m_usMaxSize;                          // 58
    uint16_t m_kSequenceArray_m_usSize;                          // 5A
};

extern const char* animGroupInfo[];  // the animation group names, indexed by group

NiControllerManager* NiControllerManager_GetNiControllerManager(void* node);                            // the node's controller manager
NiControllerSequenceState* NiControllerManager_GetSequenceByName(NiControllerManager* manager, void* name);  // a sequence by name
void* BSFixedString_ctor_char(void* string, const char* text);                                // makes a string from text; returns it
void BSFixedString_dtor(void* string);                                                   // destroys the string

// src: STRING "IsAnimPlaying" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Sets result to 1 when the calling reference is playing the given animation group, or any animation when no group
// (0xFF) is given, and reports it when console echo is on.
bool Cmd_IsAnimPlaying_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                               TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                               ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    int32_t eAnimGroup = ANIM_GROUP_NONE;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &eAnimGroup)) {
        return false;
    }
    afReturnValue = 0.0f;
    if (apRefObject) {
        NiAVObject* root = reinterpret_cast<TESObjectREFRVirtuals140*>(apRefObject)->Get3D();
        NiControllerManager* manager = NiControllerManager_GetNiControllerManager(root ? reinterpret_cast<NiObjectVirtuals4*>(root)->AsNode() : NULL);
        if (manager) {
            if (eAnimGroup == ANIM_GROUP_NONE) {
                for (uint32_t i = 0; i < manager->m_kSequenceArray_m_usSize; ++i) {
                    NiControllerSequenceState* sequence = manager->m_kSequenceArray_m_pBase[i];
                    if (sequence && sequence->state != 0) {
                        afReturnValue = 1.0f;
                    }
                }
            } else {
                void* name;
                NiControllerSequenceState* sequence = NiControllerManager_GetSequenceByName(manager, BSFixedString_ctor_char(&name, animGroupInfo[eAnimGroup]));
                BSFixedString_dtor(&name);
                if (sequence && sequence->state != 0) {
                    afReturnValue = 1.0f;
                }
            }
        }
        if (Script_m_bSystemOutput) {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsAnimPlaying -> %1.0f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_IsAnimPlayingFunction

// @f4 0x140502d80  shared/tesforms/gameplay/TESScriptFunctions.cpp:13018
// Always true (a trivial override).
bool Script_EnableLinkedPathPointsFunction()
{
    return true;
}

// @f4 0x140502d90  shared/tesforms/gameplay/TESScriptFunctions.cpp:13033
// Always true (a trivial override).
bool Script_DisableLinkedPathPointsFunction()
{
    return true;
}

// @f4 0x140502da0  shared/tesforms/gameplay/TESScriptFunctions.cpp:13048
namespace ns_Script_IsInInteriorFunction {

void ConditionCheckParams_ctor_TESObjectREFR(ConditionCheckParams* state, void* source);
void Script_IsInInteriorConditionFunction(ConditionCheckParams* state, int mode, int options, uint64_t value);

bool Script_IsInInteriorFunction(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals, uint64_t afReturnValue)
{
    ConditionCheckParams kdata;
    ConditionCheckParams_ctor_TESObjectREFR(&kdata, apRefObject);
    Script_IsInInteriorConditionFunction(&kdata, 0, 0, afReturnValue);
    return true;
}
}   // namespace ns_Script_IsInInteriorFunction

// @f4 0x140502de0  shared/tesforms/gameplay/TESScriptFunctions.cpp:1453
namespace ns_Script_ForceWeather {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESWeather;

// src: public modding-community class name. The sky, which owns the current weather.
class Sky {
public:
    void TaskQueueInterface_QueueForceWeather(TESWeather* weather, bool forceOverride);  // forces the weather without a transition
};

extern Sky* TaskQueueInterface_pInstance;  // the sky

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ForceWeather" (short name "fw", help "Forces the active weather to the specified type, without transition."), opcode 0x112d; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Forces the given weather at once; the optional integer makes it an override.
bool Cmd_ForceWeather_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESWeather* pnewWeather = NULL;
    int32_t ioverride = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pnewWeather, &ioverride)) {
        return false;
    }
    TaskQueueInterface_pInstance->TaskQueueInterface_QueueForceWeather(pnewWeather, ioverride != 0);
    return true;
}
}   // namespace ns_Script_ForceWeather

// @f4 0x140502e60  shared/tesforms/gameplay/TESScriptFunctions.cpp:23877
namespace ns_Script_ToggleActorAI {
class Script;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsAIProcessing() const { return (m_boolFlags >> 1) & 1; }
    void SetProcessMe(bool processing, bool arg2);    // turns the actor's AI processing on or off

    uint8_t pad08[0x2d0 - 0x08];
    uint32_t m_boolFlags;               // 2d0
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: ToggleActorsAI)
bool Cmd_ToggleActorsAI_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    Actor* actor = dynamic_cast<Actor*>(apRefObject);
    if (actor) {
        actor->SetProcessMe(!actor->IsAIProcessing(), false);
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s processing is  %s", actor->TESObjectREFR_GetBaseFullName(), actor->IsAIProcessing() ? "On" : "Off");
        }
    }
    return true;
}
}   // namespace ns_Script_ToggleActorAI
