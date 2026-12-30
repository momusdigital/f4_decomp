// Functions of shared/tesforms/gameplay/TESConditionFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "BaseFormComponent.h"
#include <intrin.h>
#include <cstring>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <stdint.h>
#include "Actor.h"
#include "BSTArray.h"
#include <type_traits>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <math.h>
#include <emmintrin.h>
#include <stdlib.h>
#include "BSHandleRefObject.h"
#include "shared/ActorHandle.h"
#include "shared/ConsoleLog.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ConditionCheckParams.h"
#include "shared/Form.h"
#include "shared/BGSPackageDataList.h"
#include "SEX.h"
#include "NiAVObject.h"
#include "shared/EffectSetting.h"
#include "AIProcess.h"
#include "shared/FACTION_RANK.h"
#include "shared/FixedString.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/HandleRefObject.h"
#include "NiPointer.h"
#include "shared/BGSEquipIndex.h"
#include "shared/SmartPtr.h"
#include "fields/BGSEquipSlot.h"
#include "types/TESFaction.h"
#include "BSTArray_inst.h"
#include "types/TESActorBaseData.h"
#include "types/Sky.h"
#include "types/MapMarkerData.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/TESObjectARMA.h"
#include "types/TESModel.h"
#include "types/TESObjectCELL.h"
#include "types/Calendar.h"
#include "types/TESClass.h"
#include "types/BGSListForm.h"
#include "types/BGSStoryEvent.h"
#include "types/BGSPerk.h"
#include "types/BGSKeyword.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSLocation.h"
#include "types/TESFullName.h"
#include "types/BGSScene.h"
#include "types/BGSBaseAlias.h"
#include "types/DetectionData.h"
#include "ActorState.h"
#include "types/Script.h"
#include "types/ExtraDataList.h"
#include "types/CombatGroup.h"
#include "types/BGSEquipSlot.h"
#include "types/PlayerCamera.h"
#include "types/Console.h"
#include "types/BGSPackageDataValidationContext.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "types/TESTopicInfo.h"
#include "types/TESWaterForm.h"
#include "enums/BSContainer.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/FALLOUT_BEHAVIORS.h"
#include "enums/MagicSystem.h"
#include "enums/TIMESPAN.h"
#include "types/BGSRelationship.h"
#include "types/SpecialRefMetaData.h"

// @f4 0x1404c6d20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESConditionFunctions_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESConditionFunctions_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESConditionFunctions_lambda_3917b636_operator_call

// @f4 0x1404c6d70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESConditionFunctions_lambda_4b841932_operator_call {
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

bool TESConditionFunctions_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESConditionFunctions_lambda_4b841932_operator_call

// @f4 0x1404c6e70  shared/tesforms/gameplay/TESConditionFunctions.cpp:5054
namespace ns_Script_HasBeenEatenConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasBeenEaten, condition function)
bool Cmd_HasBeenEaten_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef->AsActor()) {
        if (arData.m_actionRef) {
            Actor* actor = arData.m_actionRef->AsActor();
            if (actor && actor->GetHasBeenEaten())
                afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Actor has been eaten >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_HasBeenEatenConditionFunction

// @f4 0x1404c6f10  shared/tesforms/gameplay/TESConditionFunctions.cpp:5079
namespace ns_Script_HasBeenReadConditionFunction {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectBOOK (only the flags are used here)
class TESObjectBOOK : public TESForm {
public:
    bool HasBeenRead() const { return (m_bookFlags & 8) != 0; }

    uint8_t pad20[0x170 - 0x20];
    uint8_t m_bookFlags;                // 170 (bit 3: read)
};

// stand-in: TESObjectREFR (only the base object is used here)
class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xe0 - 0x20];
    TESForm* m_baseObject;              // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasBeenRead, condition function)
bool Cmd_HasBeenRead_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        TESForm* base = arData.m_actionRef->m_baseObject;
        if (base->m_formType == 0x1e)
            afReturnValue = ((TESObjectBOOK*)base)->HasBeenRead() ? 1.0f : 0.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Book has been read >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_HasBeenReadConditionFunction

// @f4 0x1404c6fa0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6744
namespace ns_Script_GetWeaponHealthPercConditionFunction {
// The debug-output enable flag at .tls offset 0x830.  src: data in the executable
extern "C" { extern __declspec(thread) uint8_t Script_m_bSystemOutput; }

// The debug log.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// The formatted debug print.  src: traced callee
extern "C" void ConsoleLog_PrintLine(void* log, const char* format, ...);

// Logs the weapon-health percentage when debug output is enabled.  src: reasoned name
bool Script_GetWeaponHealthPercConditionFunction(void* arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetWeaponHealthPerc >> %0.2f", afReturnValue);

    return true;
}
}   // namespace ns_Script_GetWeaponHealthPercConditionFunction

// @f4 0x1404c6ff0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6713
namespace ns_Script_GetMapMarkerVisibleConditionFunction {


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetMapMarkerVisible, condition function)
bool Cmd_GetMapMarkerVisible_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        MapMarkerData* marker = arData.m_actionRef->GetMapMarkerData();
        if (marker && marker->GetVisible()) {
            afReturnValue = 1.0f;
            if (marker->GetTravelLoc())
                afReturnValue = 2.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("marker state = %.0f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetMapMarkerVisibleConditionFunction

// @f4 0x1404c7090  shared/tesforms/gameplay/TESConditionFunctions.cpp:6626
namespace ns_Script_GetIsUsedItemEquipTypeConditionFunction {
struct InstanceData;


// stand-in: TESObjectREFR (only the base object and the extra data are used here)
class TESObjectREFR {
public:
    uint8_t pad00[0xe0];
    TESForm* m_baseObject;              // e0
    uint8_t pad0e8[0x100 - 0xe8];
    ExtraDataList* m_extraList;         // 100
};

InstanceData* ExtraDataList_GetInstanceData(ExtraDataList* extra);  // the instance data stored in the extra data
TESForm* BGSEquipType_GetEquipSlotForForm(TESForm* item, InstanceData* data);  // the equip slot an item uses

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsUsedItemEquipType, condition function)
bool Cmd_GetIsUsedItemEquipType_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    TESForm* slot = (TESForm*)apParam1;
    afReturnValue = 0;
    if (arData.m_actionRef) {
        InstanceData* data = ExtraDataList_GetInstanceData(arData.m_actionRef->m_extraList);
        if (BGSEquipType_GetEquipSlotForForm(arData.m_actionRef->m_baseObject, data) == slot)
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        const char* value = afReturnValue > 0.0f ? "true" : "false";
        log->ConsoleLog_PrintLine("GetIsUsedItemEquipType '%s' >> %s", slot->GetFormEditorID(), value);
    }
    return true;
}
}   // namespace ns_Script_GetIsUsedItemEquipTypeConditionFunction

// @f4 0x1404c7160  shared/tesforms/gameplay/TESConditionFunctions.cpp:6571
namespace ns_Script_GetThreatRatioConditionFunction {

// stand-in: TESObjectREFR (virtuals up to the editor ID getter; only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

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
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();  // 1d0

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetThreatRatio, condition function)
bool Cmd_GetThreatRatio_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    Actor* target = (Actor*)apParam1;
    if (actor && target) {
        const float ratio = actor->CalculateCombatStrength(target) / target->CalculateCombatStrength(actor);
        afReturnValue = ratio;
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("GetThreatRatio: '%s' to '%s' >> %.2f", actor->GetFormEditorID(), target->GetFormEditorID(), ratio);
        }
    } else if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetThreatRatio >> FAILED");
    }
    return true;
}
}   // namespace ns_Script_GetThreatRatioConditionFunction

// @f4 0x1404c7290  shared/tesforms/gameplay/TESConditionFunctions.cpp:6597
namespace ns_Script_GetIsAlignmentConditionFunction {
// src: RTTI (class key)

// Console and condition functions.  src: RTTI
class Script {
public:
    static bool GetIsAlignmentConditionFunction(ConditionCheckParams& params, void* param1, void* param2, float& result);
};

// A condition that always evaluates to 0.  src: modding community (Buffout 4 PDB)
bool Script::GetIsAlignmentConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    return true;
}
}   // namespace ns_Script_GetIsAlignmentConditionFunction

// @f4 0x1404c72a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6554
namespace ns_Script_GetDestructionStageConditionFunction {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    int32_t BGSDestructibleObjectForm_CalcDestructionStage();            // the reference's destruction stage
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDestructionStage, condition function)
bool Cmd_GetDestructionStage_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = -1.0f;
    if (arData.m_actionRef)
        afReturnValue = (float)arData.m_actionRef->BGSDestructibleObjectForm_CalcDestructionStage();
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetDestructionStage >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetDestructionStageConditionFunction

// @f4 0x1404c7320  shared/tesforms/gameplay/TESConditionFunctions.cpp:6537
namespace ns_Script_IsPlayerGrabbedRefConditionFunction {
struct Object;
struct Object2;
struct SmartPtr;
struct NiRefObject;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0xb5c];
    int mb5c; // +0xb5c
};

struct SmartPtr
{
    void* ptr; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount; // +0x8
};

extern Object2* __restrict pPlayer_2;
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*, void*, Object*);

bool Script_IsPlayerGrabbedRefConditionFunction(void* arData, void* __restrict apArg2, void* apParam2, Object* afReturnValue)
{
    SmartPtr spgrab;
    int tmp2;
    afReturnValue->m0 = 0;
    tmp2 = pPlayer_2->mb5c;
    spgrab.ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&tmp2, &spgrab, apParam2, afReturnValue);
    void* grabbed = spgrab.ptr;
    if (apArg2 != 0 && grabbed == apArg2)
    {
        afReturnValue->m0 = 0x3f800000;
    }
    if (grabbed != 0)
    {
        NiRefObject* sub = (NiRefObject*)((uint8_t*)grabbed + 0x20);
        unsigned long result2 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
    return true;
}
}   // namespace ns_Script_IsPlayerGrabbedRefConditionFunction

// @f4 0x1404c73b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:430
namespace ns_Script_GetInZoneConditionFunction {
struct EncounterZone;
struct WorldSpace;
struct Location;
struct ConsoleLog;

struct Reference
{
    uint8_t baseReference[0xb8];
    Location* location;
};

struct ConditionSubject
{
    Reference* reference;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

EncounterZone* TESObjectCELL_GetEncounterZone(Location* location);
WorldSpace* TESObjectREFR_GetWorldSpace(Reference* reference);
EncounterZone* TESWorldSpace_GetEncounterZone(WorldSpace* world);
void ConsoleLog_PrintLine(ConsoleLog* console, const char* format, ...);

bool Script_GetInZoneConditionFunction(const ConditionSubject& arData, const EncounterZone* apParam1,
                    const void*, float* afReturnValue)
{
    const float outsideZone = 0.0f;
    memcpy(afReturnValue, &outsideZone, sizeof(outsideZone));
    EncounterZone* zone = 0;

    if (arData.reference && apParam1)
    {
        Location* location = arData.reference->location;
        if (location)
        {
            zone = TESObjectCELL_GetEncounterZone(location);
        }
        if (!zone)
        {
            WorldSpace* world = TESObjectREFR_GetWorldSpace(arData.reference);
            if (world)
            {
                zone = TESWorldSpace_GetEncounterZone(world);
            }
        }
        if (zone == apParam1)
        {
            *afReturnValue = 1.0f;
        }
    }

    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetInZone >> %0.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetInZoneConditionFunction

// @f4 0x1404c7480  shared/tesforms/gameplay/TESConditionFunctions.cpp:466
namespace ns_Script_GetVelocityConditionFunction {
class Actor;

// one component of a vector, selected with a lane mask (the mask-and-broadcast form Havok uses)
inline float GetMaskedComponent(__m128 v, const __m128* maskPtr)
{
    const __m128 mask = _mm_load_ps((const float*)maskPtr);
    const __m128 a = _mm_and_ps(mask, v);
    const __m128 b = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
    const __m128 c = _mm_or_ps(_mm_shuffle_ps(b, b, 0xb1), b);
    return _mm_cvtss_f32(c);
}

extern const __m128 hkVector4fComparison_maskToComparison_4_TESConditionFunctions;      // lane mask of x
extern const __m128 hkVector4fComparison_maskToComparison_8_TESConditionFunctions;      // lane mask of y
extern const __m128 hkVector4fComparison_maskToComparison_16_TESConditionFunctions;      // lane mask of z
extern float fHk2BSScaleSC_TESConditionFunctions;             // game units per Havok unit

// stand-in: bhkCharacterController (only the velocity is used here)
class bhkCharacterController {
public:
    uint8_t pad00[0x160];
    __m128 m_velocity;                  // 160
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const;
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams;
struct Script { static bool GetVelocityConditionFunction(ConditionCheckParams&, void*, void*, float&); };
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: PC_PDB_2019 0x1404c7480
bool Script::GetVelocityConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    const char axis = (char)(intptr_t)apParam1;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    if (actor) {
        bhkCharacterController* controller = actor->GetCharController();
        if (controller) {
            NiPoint3 v;
            v.x = GetMaskedComponent(controller->m_velocity, &hkVector4fComparison_maskToComparison_4_TESConditionFunctions) * fHk2BSScaleSC_TESConditionFunctions;
            v.y = GetMaskedComponent(controller->m_velocity, &hkVector4fComparison_maskToComparison_8_TESConditionFunctions) * fHk2BSScaleSC_TESConditionFunctions;
            v.z = GetMaskedComponent(controller->m_velocity, &hkVector4fComparison_maskToComparison_16_TESConditionFunctions) * fHk2BSScaleSC_TESConditionFunctions;
            const float x = v.x, y = v.y, z = v.z;
            switch (axis) {
            case 'X':
                afReturnValue = x;
                break;
            case 'Y':
                afReturnValue = y;
                break;
            case 'Z':
                afReturnValue = z;
                break;
            }
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetVelocity >> (%C) %0.2f", axis, afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVelocityConditionFunction

// @f4 0x1404c75b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6391
namespace ns_Script_IsWaterObjectConditionFunction {
// stand-in: TESForm (virtuals up to 0x258)
class TESForm {
public:
    virtual ~TESForm();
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
    virtual void IsBoundAnimObject();
    virtual void* GetWaterType();              // 258: the water data of the form
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsWaterObject, condition function)
bool Cmd_IsWaterObject_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && arData.m_actionRef->m_baseForm->GetWaterType())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsWaterActivator >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsWaterObjectConditionFunction

// @f4 0x1404c7630  shared/tesforms/gameplay/TESConditionFunctions.cpp:347
namespace ns_Script_GetDistanceConditionFunction {
// Condition function: the distance between the subject and another reference. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned int uint32_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESForm
{
public:
    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

class TESObjectREFR : public TESForm
{
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag
float TESObjectREFR_GetDistanceFromReference(TESObjectREFR* reference, TESObjectREFR* other, bool flag, bool eitherHasFlag14);

bool Script_GetDistanceConditionFunction(ConditionCheckParams& arData, TESObjectREFR* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.actionRef && apParam1)
    {
        bool eitherHasFlag14 = arData.actionRef->TestFlag(14) || apParam1->TestFlag(14);
        afReturnValue = TESObjectREFR_GetDistanceFromReference(arData.actionRef, apParam1, true, eitherHasFlag14);
    }
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("GetDistance >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetDistanceConditionFunction

// @f4 0x1404c7810  shared/tesforms/gameplay/TESConditionFunctions.cpp:513
namespace ns_Script_GetPosConditionFunction {
// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetPos, condition function)
bool Cmd_GetPos_Eval(ConditionCheckParams& arData, int32_t apParam1, void* apParam2, float& afReturnValue)
{
    TESObjectREFR* ref = arData.m_actionRef;
    if (ref) {
        NiPoint3 position = ref->data.Location;
        switch (apParam1) {
        case 'X':
            afReturnValue = position.x;
            break;
        case 'Y':
            afReturnValue = position.y;
            break;
        case 'Z':
            afReturnValue = position.z;
            break;
        }
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPos: %c >> %0.2f", apParam1, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetPosConditionFunction

// @f4 0x1404c78b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:548
namespace ns_Script_GetAngleConditionFunction {
// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

extern float RAD_TO_DEG_TESConditionFunctions;                         // degrees per radian (180 / pi)

// src: string in the executable (console command table: GetAngle, condition function)
bool Cmd_GetAngle_Eval(ConditionCheckParams& arData, int32_t apParam1, void* apParam2, float& afReturnValue)
{
    TESObjectREFR* ref = arData.m_actionRef;
    if (ref) {
        switch (apParam1) {
        case 'X':
            afReturnValue = RAD_TO_DEG_TESConditionFunctions * ref->data.Angle.x;
            break;
        case 'Y':
            afReturnValue = RAD_TO_DEG_TESConditionFunctions * ref->data.Angle.y;
            break;
        case 'Z':
            afReturnValue = RAD_TO_DEG_TESConditionFunctions * ref->data.Angle.z;
            break;
        }
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetAngle: %c >> %0.2f", apParam1, afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetAngleConditionFunction

// @f4 0x1404c7960  shared/tesforms/gameplay/TESConditionFunctions.cpp:627
namespace ns_Script_GetStartingPosConditionFunction {
// An object placed in the world; only the function that gives its starting position is used here.
class TESObjectREFR {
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void Unk4C();
    virtual void Unk4D();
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
    virtual NiPoint3 GetStartingPosition();
};


// What a condition function is run on.
struct ConditionSubject {
    TESObjectREFR* reference;
};

void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

// Whether the calling thread echoes condition results to the console.
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Condition function: one coordinate of the subject's starting position; the axis is the letter X, Y or Z.
// src: STRING "GetStartingPos: %c >> %0.2f"
bool GetStartingPos(ConditionSubject* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    TESObjectREFR* reference = arData->reference;
    int32_t axis = static_cast<int32_t>(reinterpret_cast<intptr_t>(apParam1));
    if (reference) {
        NiPoint3 pos = reference->GetStartingPosition();
        switch (axis) {
        case 'X':
            *afReturnValue = pos.x;
            break;
        case 'Y':
            *afReturnValue = pos.y;
            break;
        case 'Z':
            *afReturnValue = pos.z;
            break;
        }
        if (Script_m_bSystemOutput) {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetStartingPos: %c >> %0.2f", axis, *afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetStartingPosConditionFunction

// @f4 0x1404c7b80  shared/tesforms/gameplay/TESConditionFunctions.cpp:660
namespace ns_Script_GetStartingAngleConditionFunction {
extern float RAD_TO_DEG_TESConditionFunctions;

struct Vtbl {
    uint8_t pad[0x348];
    void (*fn348)(void*, float*);
};

struct TESObjectREFR {
    Vtbl* vtbl;
};

struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
};

bool Script_GetStartingAngleConditionFunction(ConditionCheckParams& arData, uint64_t apParam1, void* apParam2, float* afReturnValue)
{
    TESObjectREFR* obj = arData.pActionRef;
    float pos[4];
    if (obj != nullptr) {
        obj->vtbl->fn348(obj, pos);
        switch ((int)apParam1) {
        case 0x58:
            *afReturnValue = RAD_TO_DEG_TESConditionFunctions * pos[0];
            break;
        case 0x59:
            *afReturnValue = RAD_TO_DEG_TESConditionFunctions * pos[1];
            break;
        case 0x5a:
            *afReturnValue = RAD_TO_DEG_TESConditionFunctions * pos[2];
            break;
        default:
            break;
        }
    }
    return true;
}
}   // namespace ns_Script_GetStartingAngleConditionFunction

// @f4 0x1404c7c20  shared/tesforms/gameplay/TESConditionFunctions.cpp:690
namespace ns_Script_GetMenuModeConditionFunction {
// Condition function: 1 while any menu has put the game in menu mode. Logs with console output on.
// Paired with Skyrim SE's MenuMode condition through the script-function table; written from the Fallout 4 code.


// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.

class UI;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;                              // UI::singleton (src: CommonLibF4 UI.h, id 548587)

class UI
{
public:
    static UI* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }          // src: CommonLibF4 UI.h

    unsigned char unknown000[0x1E0];
    uint32_t menuMode;                   // src: CommonLibF4 UI.h
};


class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag

bool Script_GetMenuModeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = UI::GetSingleton()->menuMode > 0 ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("MenuMode >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetMenuModeConditionFunction

// @f4 0x1404c7c90  shared/tesforms/gameplay/TESConditionFunctions.cpp:704
namespace ns_Script_GetSecondsPassedConditionFunction {
// stand-in: what a condition function is evaluated on

// stand-in: the timer the seconds are counted on
struct ConditionTimer {
    uint8_t pad00[0x30];
    bool m_started;                     // 30
    uint8_t pad31[0x50 - 0x31];
    float m_seconds;                    // 50
};

extern float appTimer_fDelta;             // the seconds passed this frame


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetSecondsPassed, condition function)
bool Cmd_GetSecondsPassed_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    ConditionTimer* timer = (ConditionTimer*)apParam1;
    if (timer && timer->m_started && timer->m_seconds > 0.0f)
        afReturnValue = timer->m_seconds;
    else
        afReturnValue = appTimer_fDelta;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetSecondsPassed >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetSecondsPassedConditionFunction

// @f4 0x1404c7d10  shared/tesforms/gameplay/TESConditionFunctions.cpp:822
namespace ns_Script_IsUniqueConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC (the actor base)
class TESNPC {
public:
    bool IsUnique() const { return (m_flags >> 5) & 1; }

    uint8_t pad00[0x70];
    uint32_t m_flags;                   // 70
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* GetActorBase();            // the actor base
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsUnique, condition function)
bool Cmd_IsUnique_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    afReturnValue = 0;
    if (actor && actor->GetActorBase()->IsUnique())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsUnique >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsUniqueConditionFunction

// @f4 0x1404c7da0  shared/tesforms/gameplay/TESConditionFunctions.cpp:723
namespace ns_Script_HasLoaded3DConditionFunction {

struct TESObjectREFR {
    virtual void VFunc000() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void VFunc005() = 0;
    virtual void VFunc006() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange() = 0;
    virtual void RemoveChange() = 0;
    virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0;
    virtual void Revert() = 0;
    virtual void InitItemImpl() = 0;
    virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0;
    virtual void GetSavedFormType() = 0;
    virtual void GetFormDetailedString() = 0;
    virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0;
    virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0;
    virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0;
    virtual void QHasCurrents() = 0;
    virtual void GetObstacle() = 0;
    virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0;
    virtual void GetMustUpdate() = 0;
    virtual void SetOnLocalMap() = 0;
    virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0;
    virtual void SetAltered() = 0;
    virtual void SaveObjectBound() = 0;
    virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0;
    virtual void LoadPreviewTransform() = 0;
    virtual void IsBoundObject() = 0;
    virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0;
    virtual void IsWater() = 0;
    virtual void VFunc050() = 0;
    virtual void VFunc051() = 0;
    virtual void GetRefCount() = 0;
    virtual void GetTextForParsedSubTag() = 0;
    virtual void Copy() = 0;
    virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0;
    virtual void GetFormEditorIDLength() = 0;
    virtual void GetFormEditorID() = 0;
    virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0;
    virtual void IsParentFormTree() = 0;
    virtual void IsFormTypeChild() = 0;
    virtual void LoopingActivate() = 0;
    virtual void Activate() = 0;
    virtual void SetFormID() = 0;
    virtual void GetObjectTypeName() = 0;
    virtual void QAvailableInGame() = 0;
    virtual void GetObjectTemplate() = 0;
    virtual void GetPreviewTransform() = 0;
    virtual void GetSoundTagComponent() = 0;
    virtual void GetFilledSlots() = 0;
    virtual void GetFilledSlotsImpl() = 0;
    virtual void GetDesirability() = 0;
    virtual void Predestroy() = 0;
    virtual void PreModelLoaderQueueing() = 0;
    virtual void VFunc076() = 0;
    virtual void VFunc077() = 0;
    virtual void IsTalking() = 0;
    virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0;
    virtual void UpdateSoundCallBack() = 0;
    virtual void SetDialoguewithPlayer() = 0;
    virtual void AddDynamicIdleCRC() = 0;
    virtual void GetPreviousDynamicIdleCRCS() = 0;
    virtual void GetFullLODRef() = 0;
    virtual void SetFullLODRef() = 0;
    virtual void GetSequencer() = 0;
    virtual void QCanUpdateSync() = 0;
    virtual void GetAllowPromoteToPersistent() = 0;
    virtual void DoesFloat() = 0;
    virtual void CheckForCurrentAliasPackage() = 0;
    virtual void GetCurrentScene() = 0;
    virtual void SetCurrentScene() = 0;
    virtual void UpdateInDialogue() = 0;
    virtual void GetExclusiveBranch() = 0;
    virtual void SetExclusiveBranch() = 0;
    virtual void StopCurrentDialogue() = 0;
    virtual void FadeCurrentDialogue() = 0;
    virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0;
    virtual void SetActorCause() = 0;
    virtual void GetActorCause() = 0;
    virtual void GetActorWidthOrRefDiameter() = 0;
    virtual void GetActorHeightOrRefBound() = 0;
    virtual void GetStartingAngle() = 0;
    virtual void GetStartingLocation() = 0;
    virtual void SetStartingPosition() = 0;
    virtual void UpdateRefLight() = 0;
    virtual void RemoveItem() = 0;
    virtual void AddWornOutfitImpl() = 0;
    virtual void AddWornItem() = 0;
    virtual void VFunc112() = 0;
    virtual void VFunc113() = 0;
    virtual void SetEquipStateLocked() = 0;
    virtual void SendContainerChangedEvent() = 0;
    virtual void UnequipArmorFromSlot() = 0;
    virtual void RemoveAllObjectsWorn() = 0;
    virtual void PostRemoveWornObject() = 0;
    virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0;
    virtual void AdjustItemWeight() = 0;
    virtual void AddObjecttoContainer() = 0;
    virtual void GetLookingAtLocation() = 0;
    virtual void GetMagicCaster() = 0;
    virtual void GetMagicTarget() = 0;
    virtual void IsChild() = 0;
    virtual void GetTemplateActorBase() = 0;
    virtual void SetTemplateActorBase() = 0;
    virtual void GetFaceNodeSkinned() = 0;
    virtual void GetFaceNode() = 0;
    virtual void ClampToGround() = 0;
    virtual void DetachHavok() = 0;
    virtual void InitHavok() = 0;
    virtual void Load3D() = 0;
    virtual void Release3DRelatedData() = 0;
    virtual void Set3D() = 0;
    virtual void ShouldBackgroundClone() = 0;
    virtual void IsReadyForAttach() = 0;
    virtual void VFunc139() = 0;
    virtual void VFunc140() = 0;
    virtual NiAVObject* Get3D() = 0;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern void ConsoleLog_PrintLine(void* console, const char* fmt, ...);

// src: STRING "HasLoaded3D >> %0.2f"
bool HasLoaded3D(TESObjectREFR** arData, void*, void*, float& afReturnValue) {
    afReturnValue = 0.0f;
    if (*arData && (*arData)->Get3D()) {
        afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "HasLoaded3D >> %0.2f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_HasLoaded3DConditionFunction

// @f4 0x1404c7e20  shared/tesforms/gameplay/TESConditionFunctions.cpp:740
namespace ns_Script_GetActorValueConditionFunction {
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

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetValue, condition function)
bool Cmd_GetValue_Eval(ConditionCheckParams& arData, ActorValueInfo* apParam1, void* apParam2, float& afReturnValue)
{
    TESObjectREFR* ref = arData.m_actionRef;
    if (ref) {
        float value = apParam1 ? ref->m_actorValueOwner.GetActorValue(*apParam1) : 0.0f;
        afReturnValue = value;
        if (Script_m_bSystemOutput && apParam1) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("GetActorValue: %s >> %0.2f", apParam1->GetFormEditorID(), value);
        }
    }
    return true;
}
}   // namespace ns_Script_GetActorValueConditionFunction

// @f4 0x1404c7ed0  shared/tesforms/gameplay/TESConditionFunctions.cpp:794
namespace ns_Script_GetActorValuePercentConditionFunction {
class Actor;
class ActorValueInfo;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    float GetActorValuePercentage(const ActorValueInfo& info);   // current value as a fraction of the maximum


};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetValuePercent, condition function)
bool Cmd_GetValuePercent_Eval(ConditionCheckParams& arData, ActorValueInfo* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = AsActor(arData.m_actionRef);
    afReturnValue = 0;
    if (actor)
        afReturnValue = apParam1 ? actor->GetActorValuePercentage(*apParam1) : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetActorValuePercent >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetActorValuePercentConditionFunction

// @f4 0x1404c7f60  shared/tesforms/gameplay/TESConditionFunctions.cpp:861
namespace ns_Script_GetPermanentActorValueConditionFunction {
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

class Actor;

// stand-in: TESNPC (only its actor value owner is used here)
class TESNPC {
public:
    uint8_t pad00[0x130];
    ActorValueOwner m_actorValueOwner;  // 130
};

// stand-in: TESObjectREFR (only the fields used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool UsesBaseActorValues() const { return (m_formFlags >> 11) & 1; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0x58 - 0x1b];
    ActorValueOwner m_actorValueOwner;  // 58
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* GetActorBase();            // the actor's base object
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetPermanentValue, condition function)
bool Cmd_GetPermanentValue_Eval(ConditionCheckParams& arData, ActorValueInfo* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = AsActor(arData.m_actionRef);
    afReturnValue = 0;
    if (arData.m_actionRef && apParam1) {
        if (!arData.m_actionRef->UsesBaseActorValues())
            afReturnValue = arData.m_actionRef->m_actorValueOwner.GetPermanentActorValue(*apParam1);
        else if (actor)
            afReturnValue = actor->GetActorBase()->m_actorValueOwner.GetPermanentActorValue(*apParam1);
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("GetActorValue: %s >> %0.2f", apParam1->GetFormEditorID(), afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetPermanentActorValueConditionFunction

// @f4 0x1404c8050  shared/tesforms/gameplay/TESConditionFunctions.cpp:841
namespace ns_Script_GetBaseActorValueConditionFunction {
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

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetBaseValue, condition function)
bool Cmd_GetBaseValue_Eval(ConditionCheckParams& arData, ActorValueInfo* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        float value = apParam1 ? arData.m_actionRef->m_actorValueOwner.GetBaseActorValue(*apParam1) : 0.0f;
        afReturnValue = value;
        if (Script_m_bSystemOutput && apParam1) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("GetBaseActorValue: %s >> %0.2f", apParam1->GetFormEditorID(), value);
        }
    }
    return true;
}
}   // namespace ns_Script_GetBaseActorValueConditionFunction

// @f4 0x1404c8100  shared/tesforms/gameplay/TESConditionFunctions.cpp:925
namespace ns_Script_GetCurrentTimeConditionFunction {
// Condition function: the current game hour. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.

class Calendar;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;                        // Calendar::singleton (src: CommonLibF4 Calendar.h, id 1444952)

class Calendar
{
public:
    static Calendar* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_Calendar; }    // src: CommonLibF4 Calendar.h
    float GetHour();
};


class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag

bool Script_GetCurrentTimeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    float hour = Calendar::GetSingleton()->GetHour();
    afReturnValue = hour;
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("GetCurrentTime >> %0.2f", hour);
    return true;
}
}   // namespace ns_Script_GetCurrentTimeConditionFunction

// @f4 0x1404c8170  shared/tesforms/gameplay/TESConditionFunctions.cpp:938
namespace ns_Script_GetScaleConditionFunction {
class TESNPC;
class TESObjectREFR;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESNPC* AsNPC() { return m_formType == 0x2d ? (TESNPC*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC
class TESNPC : public TESForm {
public:
    float GetHeight(TESObjectREFR* ref, void* race);   // the scale the base object gives this reference
};

// stand-in: TESObjectREFR (virtuals up to the one whose result the base scale query takes)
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
    virtual void* GetVisualsRace();              // 488

    float GetScale();              // the current scale (reference scale times base scale)

    uint8_t pad08[0xe0 - 0x08];
    TESForm* m_baseObject;              // e0
    uint8_t padE8[0x108 - 0xe8];
    uint16_t m_refScale;                // 108 (percent)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetScale, condition function)
bool Cmd_GetScale_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef) {
        afReturnValue = arData.m_actionRef->m_refScale * 0.01f;
        if (Script_m_bSystemOutput) {
            TESForm* base = arData.m_actionRef->m_baseObject;
            if (base && base->m_formType == 0x2d) {
                const float baseScale = ((TESNPC*)base)->GetHeight(arData.m_actionRef, arData.m_actionRef->GetVisualsRace());
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->ConsoleLog_PrintLine("GetScale >> ( REF * BASE = CURRENT ) ( %0.2f * %0.2f = %0.2f )", afReturnValue, baseScale,
                    arData.m_actionRef->GetScale());
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetScale >> %0.2f", afReturnValue);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetScaleConditionFunction

// @f4 0x1404c83d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1006
namespace ns_Script_GetDisabledConditionFunction {
// Condition function: 1 when the subject reference is disabled (flagged disabled and not enabled through its
// parent, or disabled outright); without a subject, the disabled bit of the parameter's state. Logs with console
// output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESForm
{
public:
    bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }   // kFlag_IsDisabled (src: F4SE GameForms.h)

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

class TESObjectREFR : public TESForm
{
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

// The state the parameter points at when there is no subject: bit 0 of the byte at +8 is its disabled bit.
struct DisableStateParameter
{
    unsigned char unknown000[0x8];
    uint8_t flags;
};

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag
bool Script_IsPendingEnabledReference(TESObjectREFR* reference);
bool Script_IsPendingDisabledReference(TESObjectREFR* reference);

bool Script_GetDisabledConditionFunction(ConditionCheckParams& arData, DisableStateParameter* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.actionRef)
    {
        afReturnValue = 0.0f;
        if ((arData.actionRef->IsDisabled() && !Script_IsPendingEnabledReference(arData.actionRef)) || Script_IsPendingDisabledReference(arData.actionRef))
            afReturnValue = 1.0f;
    }
    else if (apParam1)
    {
        afReturnValue = static_cast<uint8_t>(apParam1->flags & 1);
    }
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("GetDisabled >> %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetDisabledConditionFunction

// @f4 0x1404c8490  shared/tesforms/gameplay/TESConditionFunctions.cpp:1123
namespace ns_Script_GetDiseaseConditionFunction {
// stand-in: MagicTarget (what magic effects are applied to)
class MagicTarget {
public:
    bool IsSpellTypeTarget(uint32_t type);      // whether an effect of a spell type is active on the target
};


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
    virtual MagicTarget* GetMagicTarget();       // 3e8: the reference as a magic target

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDisease, condition function)
bool Cmd_GetDisease_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        MagicTarget* target = arData.m_actionRef->GetMagicTarget();
        if (target && target->IsSpellTypeTarget(MagicSystem::DISEASE))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetDisease >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetDiseaseConditionFunction

// @f4 0x1404c8520  shared/tesforms/gameplay/TESConditionFunctions.cpp:5008
namespace ns_Script_GetVampireFeedConditionFunction {
struct ConditionCheckParams {
	TESObjectREFR* pActionRef;
};

template <unsigned Index>
struct ActorVtableSlot {
};

template <unsigned Index>
struct ActorVtablePrefix : ActorVtablePrefix<Index - 1> {
	virtual void UnmodeledActorMethod(ActorVtableSlot<Index>);
};

template <>
struct ActorVtablePrefix<0> {
	virtual void UnmodeledActorMethod(ActorVtableSlot<0>);
};

// Q14: preserve the Actor vtable prefix through GetVampireFeed.
// src: CommonLibF4
struct PlayerCharacter : ActorVtablePrefix<0xE0> {
	virtual bool GetVampireFeed();
};

struct PlayerHandle {
	PlayerCharacter* m_pObject;
};

extern "C" PlayerHandle pPlayer_2;
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" void ConsoleLog_PrintLine(void* instance, const char* format, ...);
extern __declspec(thread) char Script_m_bSystemOutput;

class Script {
public:
	static bool GetVampireFeedConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404c8520
bool Script::GetVampireFeedConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
	afReturnValue = 0.0f;
	if (arData.pActionRef == reinterpret_cast<TESObjectREFR*>(pPlayer_2.m_pObject))
		afReturnValue = static_cast<float>(pPlayer_2.m_pObject->GetVampireFeed());

	if (Script_m_bSystemOutput != 0)
		ConsoleLog_PrintLine(reinterpret_cast<void*>(BSTSingletonSDMBase_pinstanceS_ConsoleLog), "Player is in Vampire Feed action >> %0.2f", afReturnValue);
	return true;
}
}   // namespace ns_Script_GetVampireFeedConditionFunction

// @f4 0x1404c85b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1151
namespace ns_Script_GetClothingValueConditionFunction {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    float Actor_GetClothingValue();              // the value of the clothing the reference is
    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetClothingValue, condition function)
bool Cmd_GetClothingValue_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    TESObjectREFR* ref = arData.m_actionRef;
    if (ref && ref->m_baseForm->m_formType == 0x2d)
        afReturnValue = ref->Actor_GetClothingValue();
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetClothingValue >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetClothingValueConditionFunction

// @f4 0x1404c8630  shared/tesforms/gameplay/TESConditionFunctions.cpp:1233
namespace ns_Script_SameFactionConditionFunction {
class Actor;
class PlayerCharacter;

struct FACTION_RANK {
  TESFaction *pFaction;
  char cRank;
};

class TESActorBaseData {
public:
  char GetFactionRank(const TESFaction *apFactionC, bool abPC) const throw();
  char pad[0x50];
  BSTArrayHeapAllocator FactionsA;
  BSTArrayBase FactionsABase;
  class iterator {
    FACTION_RANK *item;

  public:
    iterator(FACTION_RANK *p) : item(p) {}
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
    FACTION_RANK &operator*() const { return *item; }
  };
  iterator begin() { return FactionsABase.size == 0 ? 0 : static_cast<FACTION_RANK *>(FactionsA.data); }
  iterator end() {
    return FactionsABase.size == 0 ? 0 : static_cast<FACTION_RANK *>(FactionsA.data) + FactionsABase.size;
  }
};

class TESActorBase {
public:
  char formData[0x68];
  TESActorBaseData actorData;
};

class TESForm {
public:
  virtual ~TESForm();
  char pad[0x12];
  unsigned char formType;
  Actor *AsActor() throw() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
};

class Actor : public TESForm {
public:
  TESActorBase *GetActorBase() const throw();
};

struct ConditionCheckParams {
  TESForm *pActionRef;
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern PlayerCharacter *pPlayer_2;
extern __declspec(thread) bool Script_m_bSystemOutput;

class Script {
public:
  static bool SameFactionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2,
                                           float &afReturnValue);
};

// src: PC_PDB_2019 0x1404c8630
bool Script::SameFactionConditionFunction(ConditionCheckParams &arData, void *apParam1, void *,
                                          float &afReturnValue) {
  afReturnValue = 0.0f;
  if (arData.pActionRef) {
    Actor *pActor = arData.pActionRef->AsActor();
    if (pActor && apParam1) {
      Actor *pOther = static_cast<Actor *>(apParam1);
      TESActorBase *pBase = pActor->GetActorBase();
      TESActorBase *pOtherBase = pOther->GetActorBase();
      if (pBase && pOtherBase) {
        for (FACTION_RANK &rRank : pBase->actorData) {
          if (rRank.pFaction &&
              pOtherBase->actorData.GetFactionRank(rRank.pFaction, pOther == reinterpret_cast<Actor *>(pPlayer_2)) != -1) {
            afReturnValue = 1.0f;
            break;
          }
        }
      }
      if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("SameFaction >> %0.2f", afReturnValue);
    }
  }
  return true;
}
}   // namespace ns_Script_SameFactionConditionFunction

// @f4 0x1404c8750  shared/tesforms/gameplay/TESConditionFunctions.cpp:1274
namespace ns_Script_SameRaceConditionFunction {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct Race : Form {};

struct RaceComponent
{
    const void* vtable;
    const Race* race;
};

// The actor-base components precede TESNPC's race component.
struct NPC : Form
{
    std::aligned_storage<0x48, 8>::type boundObjectData;
    std::aligned_storage<0x68, 8>::type actorBaseData;
    std::aligned_storage<0x18, 8>::type container;
    std::aligned_storage<0x10, 8>::type spellList;
    std::aligned_storage<0xa8, 8>::type aiForm;
    std::aligned_storage<0x10, 8>::type propertySheet;
    RaceComponent raceComponent;
};

struct EventSinkArray
{
    void* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

struct ActorValueEventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemovals;
    int8_t notificationDepth;
};

struct __declspec(align(16)) ReferenceVector
{
    float x;
    float y;
    float z;
};

struct ObjectReference : Form
{
    const void* handleVtable;
    uint32_t referenceCount;
    const void* activeGraphSink;
    const void* animationGraphSink;
    const void* inventoryListSink;
    const void* animationGraphHolder;
    const void* keywordInterface;
    const void* actorValueInterface;
    ActorValueEventSource actorValueEvents;
    void* parentCell;
    ReferenceVector rotation;
    ReferenceVector position;
    const Form* baseForm;
};

struct ConditionTrace;
extern ConditionTrace* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
void ConsoleLog_PrintLine(ConditionTrace* trace, const char* format, ...);

bool Script_SameRaceConditionFunction(const ObjectReference* const* arData, const ObjectReference* apParam1, const void*, float* afReturnValue)
{
    const uint32_t zero = 0;
    memcpy(afReturnValue, &zero, sizeof(*afReturnValue));
    const NPC* otherNPC = 0;
    const NPC* npc = 0;
    if (const ObjectReference* reference = *arData)
    {
        const Form* baseForm = reference->baseForm;
        npc = baseForm->type == 0x2d ? static_cast<const NPC*>(baseForm) : 0;
    }
    if (apParam1)
    {
        const Form* baseForm = apParam1->baseForm;
        otherNPC = baseForm->type == 0x2d ? static_cast<const NPC*>(baseForm) : 0;
    }
    if (npc && otherNPC && npc->raceComponent.race == otherNPC->raceComponent.race)
        *afReturnValue = 1.0f;

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "SameRace >> %0.2f", static_cast<double>(*afReturnValue));
    return true;
}
}   // namespace ns_Script_SameRaceConditionFunction

// @f4 0x1404c8800  shared/tesforms/gameplay/TESConditionFunctions.cpp:1307
namespace ns_Script_SameSexConditionFunction {
class TESNPC;


// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC
class TESNPC : public TESForm {
public:
    SEX GetSex();
};

// stand-in: TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    TESNPC* GetBaseNPC() { return m_baseObject->m_formType == 0x2d ? (TESNPC*)m_baseObject : 0; }

    uint8_t pad1b[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SameSex, condition function)
bool Cmd_SameSex_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESNPC* npc = arData.m_actionRef ? arData.m_actionRef->GetBaseNPC() : 0;
    TESObjectREFR* other = (TESObjectREFR*)apParam1;
    TESNPC* otherNPC = other ? other->GetBaseNPC() : 0;
    if (npc && otherNPC && npc->GetSex() == otherNPC->GetSex())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("SameSex >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_SameSexConditionFunction

// @f4 0x1404c88d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1181
namespace ns_Script_SameFactionAsPCConditionFunction {
extern void* pPlayer_2;
void Script_SameFactionConditionFunction(void*, void*, int);

void Script_SameFactionAsPCConditionFunction(void* arData)
{
    Script_SameFactionConditionFunction(arData, pPlayer_2, 0);
}
}   // namespace ns_Script_SameFactionAsPCConditionFunction

// @f4 0x1404c88f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1198
namespace ns_Script_SameRaceAsPCConditionFunction {
extern void* pPlayer_2;
void Script_SameRaceConditionFunction(void*, void*, int);

void Script_SameRaceAsPCConditionFunction(void* arData)
{
    Script_SameRaceConditionFunction(arData, pPlayer_2, 0);
}
}   // namespace ns_Script_SameRaceAsPCConditionFunction

// @f4 0x1404c8910  shared/tesforms/gameplay/TESConditionFunctions.cpp:1215
namespace ns_Script_SameSexAsPCConditionFunction {
extern void* pPlayer_2;
void Script_SameSexConditionFunction(void*, void*, int);

void Script_SameSexAsPCConditionFunction(void* arData)
{
    Script_SameSexConditionFunction(arData, pPlayer_2, 0);
}
}   // namespace ns_Script_SameSexAsPCConditionFunction

// @f4 0x1404c8930  shared/tesforms/gameplay/TESConditionFunctions.cpp:1340
namespace ns_Script_GetDetectedConditionFunction {
class Actor;


// what a detection check reports
struct DetectionLevels {
    int16_t m_visual;                   // 00
    int16_t m_sound;                    // 02
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    DetectionLevels RequestDetectionLevels(Actor* target, int32_t mode);   // how well this actor detects the target

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDetected, condition function)
bool Cmd_GetDetected_Eval(ConditionCheckParams& params, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    int visual = 0;
    int sound = 0;
    int light = -1;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    Actor* target = AsActor((TESObjectREFR*)apParam1);
    if (actor && target && actor->m_currentProcess && target->m_currentProcess) {
        const DetectionLevels levels = actor->RequestDetectionLevels(target, DETECTION_PRIORITY_NORMAL);
        visual = levels.m_visual;
        sound = levels.m_sound;
        if (visual > 0 || sound > 0)
            afReturnValue = 1.0f;
        light = (int)target->m_currentProcess->GetActorLightLevel();
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetDetected >> visual %i sound %i and light value %i", visual, sound, light);
    return true;
}
}   // namespace ns_Script_GetDetectedConditionFunction

// @f4 0x1404c8a30  shared/tesforms/gameplay/TESConditionFunctions.cpp:1379
namespace ns_Script_GetDeadConditionFunction {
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
    virtual bool IsDead(bool notEssential);  // 600: whether the actor is dead

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDead, condition function)
bool Cmd_GetDead_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->IsDead(true))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetDead >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetDeadConditionFunction

// @f4 0x1404c8ac0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1404
namespace ns_Script_GetDyingConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint32_t GetLifeState() const { return (m_flags >> 17) & 0xf; }

    uint8_t pad1b[0x130 - 0x1b];
    uint32_t m_flags;                   // 130
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDying, condition function)
bool Cmd_GetDying_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->GetLifeState() == 1)
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetDying >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetDyingConditionFunction

// @f4 0x1404c8d40  shared/tesforms/gameplay/TESConditionFunctions.cpp:1506
namespace ns_Script_GetComponentCountConditionFunction {
class BGSComponent;
class BGSInventoryList;

// stand-in: TESObjectREFR (only the inventory queries are used here)
class TESObjectREFR {
public:
    BGSInventoryList* TESObjectREFR_HasContainer();  // the reference's inventory, if it has one
    void GetItemCount(uint32_t& count, BGSComponent* component, bool includeScrap);  // counts a component in the inventory
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetComponentCount, condition function)
bool Cmd_GetComponentCount_Eval(ConditionCheckParams& params, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (!params.m_actionRef->TESObjectREFR_HasContainer()) {
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Calling Reference is not a Container Object");
        return true;
    }
    uint32_t count = 0;
    params.m_actionRef->GetItemCount(count, (BGSComponent*)apParam1, true);
    afReturnValue = (float)count;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetComponentCount >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetComponentCountConditionFunction

// @f4 0x1404c8e30  shared/tesforms/gameplay/TESConditionFunctions.cpp:1539
namespace ns_Script_GetKeywordItemCountConditionFunction {
// "Calling Reference is not a Container Object".  src: string in the executable
extern "C" char str_Calling_Reference_is_not_a_Container_Obj[];
// "GetKeywordItemCount >> %0.2f".  src: string in the executable
extern "C" char str_GetKeywordItemCount_0_2f[];

// The per-thread script log flag.  src: reasoned name
extern "C" __declspec(thread) uint8_t Script_m_bSystemOutput;

// The script log destination.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void* TESObjectREFR_HasContainer(void* object);
uint32_t TESObjectREFR_GetKeywordItemCount(void* object, void* arg, uint32_t a, uint32_t b, uint64_t c);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// Counts the keyword items the calling reference holds.  src: reasoned name
bool Script_GetKeywordItemCountConditionFunction(void** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0;

    if (TESObjectREFR_HasContainer(*arData) == NULL) {
        if (Script_m_bSystemOutput != 0)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Calling_Reference_is_not_a_Container_Obj);
        return true;
    }

    uint32_t count = TESObjectREFR_GetKeywordItemCount(*arData, apParam1, NO_FORM, 0, 0);
    float value = (float)count;
    *afReturnValue = value;
    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_GetKeywordItemCount_0_2f, (double)value);

    return true;
}
}   // namespace ns_Script_GetKeywordItemCountConditionFunction

// @f4 0x1404c8f20  shared/tesforms/gameplay/TESConditionFunctions.cpp:11420
namespace ns_Script_WornApparelHasKeywordCountConditionFunction {
class TESObjectREFR;
class BGSKeyword;
class ConsoleLog;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void* TESObjectREFR_HasContainer(TESObjectREFR* ref);
uint32_t TESObjectREFR_GetKeywordItemCount(TESObjectREFR* ref, BGSKeyword* keyword, uint32_t slotType, bool worn, void* filter);
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

// Condition function: counts the worn apparel items on the subject that carry the given keyword.
bool WornApparelHasKeywordCount(TESObjectREFR** arData, BGSKeyword* apParam1, void* apParam2, float* afReturnValue)  // src: STRING "WornApparelHasKeywordCount >> %0.2f"
{
    *afReturnValue = 0.0f;
    if (*arData) {
        if (!TESObjectREFR_HasContainer(*arData)) {
            if (Script_m_bSystemOutput) {
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Calling Reference is not a Container Object");
                return true;
            }
        } else {
            uint32_t count = TESObjectREFR_GetKeywordItemCount(*arData, apParam1, ARMO_ID, true, 0);
            *afReturnValue = static_cast<float>(count);
            if (Script_m_bSystemOutput)
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "WornApparelHasKeywordCount >> %0.2f", *afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_WornApparelHasKeywordCountConditionFunction

// @f4 0x1404c9020  shared/tesforms/gameplay/TESConditionFunctions.cpp:11453
namespace ns_Script_GetItemHealthPercentConditionFunction {

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetItemHealthPercent, condition function)
bool Cmd_GetItemHealthPercent_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        const float health = arData.m_actionRef->GetItemHealthPercent();
        afReturnValue = health;
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetItemHealthPercent >> %0.2f", health);
    }
    return true;
}
}   // namespace ns_Script_GetItemHealthPercentConditionFunction

// @f4 0x1404c9090  shared/tesforms/gameplay/TESConditionFunctions.cpp:1648
namespace ns_Script_GetGoldConditionFunction {
struct ObjectReference;
struct ItemForm;
struct Inventory;
struct ScriptLog;

struct ConditionCheckParams
{
    ObjectReference* pActionRef;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

ItemForm* TESForm_GetFormByNumericID(uint32_t formId);
Inventory* TESObjectREFR_HasContainer(ObjectReference* reference);
uint32_t TESObjectREFR_GetInventoryObjectCount(ObjectReference* reference, ItemForm* item);
void ConsoleLog_PrintLine(ScriptLog* log, const char* format, ...);

bool Script_GetGoldConditionFunction(ConditionCheckParams& arData, const void* apParam1, const void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    ItemForm* gold = TESForm_GetFormByNumericID(0x0f);
    if (arData.pActionRef && gold && TESObjectREFR_HasContainer(arData.pActionRef))
    {
        const uint32_t goldCount = TESObjectREFR_GetInventoryObjectCount(arData.pActionRef, gold);
        *afReturnValue = static_cast<float>(goldCount);
    }

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetGold >> %0.2f", static_cast<double>(*afReturnValue));
    return true;
}
}   // namespace ns_Script_GetGoldConditionFunction

// @f4 0x1404c9140  shared/tesforms/gameplay/TESConditionFunctions.cpp:1677
namespace ns_Script_GetSleepingConditionFunction {
class Actor;

// stand-in: ActorState (only the sit/sleep state query is used here)
class ActorState {
public:
    virtual ~ActorState();
    virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation(); virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed(); virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed(); virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation(); virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius(); virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch(); virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters(); virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter(); virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll(); virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation(); virtual void DoGetSprinting(); virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState(); virtual void DoSetSitSleepState();
    virtual int32_t GetSitSleepState();             // 120
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the actor state is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x128 - 0x20];
    ActorState m_actorState;            // 128
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetSleeping, condition function)
bool Cmd_GetSleeping_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            switch (actor->m_actorState.GetSitSleepState()) {
            case 5:
            case 6:
                afReturnValue = 2.0f;
                break;
            case 7:
                afReturnValue = 3.0f;
                break;
            case 8:
                afReturnValue = 4.0f;
                break;
            default:
                afReturnValue = 0;
                break;
            }
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetSleeping >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetSleepingConditionFunction

// @f4 0x1404c9200  shared/tesforms/gameplay/TESConditionFunctions.cpp:1720
namespace ns_Script_GetSittingConditionFunction {
class Actor;

// stand-in: ActorState (only the sit/sleep state query is used here)
class ActorState {
public:
    virtual ~ActorState();
    virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation(); virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed(); virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed(); virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation(); virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius(); virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch(); virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters(); virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter(); virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll(); virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation(); virtual void DoGetSprinting(); virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState(); virtual void DoSetSitSleepState();
    virtual int32_t GetSitSleepState();             // 120
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the actor state is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x128 - 0x20];
    ActorState m_actorState;            // 128
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetSitting, condition function)
bool Cmd_GetSitting_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            switch (actor->m_actorState.GetSitSleepState()) {
            case 1:
            case 2:
                afReturnValue = 2.0f;
                break;
            case 3:
                afReturnValue = 3.0f;
                break;
            case 4:
                afReturnValue = 4.0f;
                break;
            default:
                afReturnValue = 0;
                break;
            }
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetSitting >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetSittingConditionFunction

// @f4 0x1404c92c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1764
namespace ns_Script_IsCurrentFurnitureRefConditionFunction {
// addr: 0x1404c92c0
// src: PC_PDB_2019 0x1404c92c0
// src: public symbol name, PC_PDB_2019 0x1404c92c0
// Script::IsCurrentFurnitureRefConditionFunction(arData, apParam1, apParam2, afReturnValue)

struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct Reference
{
    char pad00[0x20];
    NiRefObject handleRefObject;   // 0x20
};

struct SmartPtr;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, SmartPtr& out) throw();
uint32_t* AIProcess_GetCurrentFurniture(void* process, uint32_t* out) throw();

struct SmartPtr
{
    Reference* ptr;
    SmartPtr() {}
    SmartPtr& Lookup(const uint32_t* handle)
    {
        ptr = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
        return *this;
    }
    ~SmartPtr()
    {
        if (ptr) {
            NiRefObject* o = &ptr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
};


struct LocalActor : Form
{
    char pad1b[0x300 - 0x1b];
    void* pCurrentProcess;  // 0x300
};

inline LocalActor* AsActor(Form* form)
{
    return form->formType == 0x41 ? (LocalActor*)form : 0;
}

struct ConditionCheckParams
{
    Form* pActionRef;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct LocalScript
{
    static bool Script_IsCurrentFurnitureRefConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

bool LocalScript::Script_IsCurrentFurnitureRefConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    uint32_t handle;
    afReturnValue = 0.0f;
    LocalActor* actor = (arData.pActionRef ? AsActor(arData.pActionRef) : 0);
    if (actor && SmartPtr().Lookup(AIProcess_GetCurrentFurniture(actor->pCurrentProcess, &handle)).ptr == apParam1)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsCurrentFurnitureRef>> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsCurrentFurnitureRefConditionFunction

// @f4 0x1404c93c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1789
namespace ns_Script_IsCurrentFurnitureObjConditionFunction {
// src: reasoned name for portions of the object layout whose members are unmapped.
template <size_t Words>
struct UnmappedLayout {
    uint64_t word;
    UnmappedLayout<Words - 1> remaining;
};

template <>
struct UnmappedLayout<1> {
    uint64_t word;
};

// src: RTTI and modding community.
enum FormType : uint8_t {
    kFurniture = 0x2A,
    kTerminal = 0x37,
    kActorReference = 0x41,
    kFormList = 0x5E
};

// src: RTTI and modding community.
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: RTTI and modding community.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    static const long kRefCountMask = 0x3FF;

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & kRefCountMask) == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI and modding community.
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    UnmappedLayout<22> unmappedReferenceData;
    TESForm* baseObject;
};

// src: RTTI.

// src: RTTI and modding community.
class Actor : public TESObjectREFR {
public:
    UnmappedLayout<67> unmappedActorData;
    AIProcess* currentProcess;
};

// src: modding community, reference handle and its resolved object.
struct ObjectRefHandle {
    uint32_t handle;
};

extern "C" ObjectRefHandle* AIProcess_GetCurrentFurniture(AIProcess* process, ObjectRefHandle& handle);
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle* handle, TESObjectREFR*& reference);
extern "C" int BGSListForm_GetItemIndex(const TESForm* list, const TESForm* form);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

// src: reasoned name for the subject of a condition.
struct ConditionCheckParams {
    TESObjectREFR* actionRef;
};

// src: reasoned name for the owner of a resolved furniture reference.
class FurnitureReference {
public:
    explicit FurnitureReference(TESObjectREFR* reference) : object(reference) {}

    ~FurnitureReference()
    {
        if (object) {
            object->DecRef();
        }
    }

private:
    FurnitureReference(const FurnitureReference&);
    FurnitureReference& operator=(const FurnitureReference&);

    TESObjectREFR* object;
};

// src: STRING "IsCurrentFurnitureObj>> %0.2f"
bool IsCurrentFurnitureObj(const ConditionCheckParams& context, const void* argument, const void*, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    const TESForm* furniture = static_cast<const TESForm*>(argument);
    if (context.actionRef) {
        TESObjectREFR* subjectRef = context.actionRef;
        Actor* actor = subjectRef->formType == kActorReference ? static_cast<Actor*>(subjectRef) : nullptr;
        if (actor && actor->currentProcess && furniture) {
            ObjectRefHandle handle;
            ObjectRefHandle* currentFurniture = AIProcess_GetCurrentFurniture(actor->currentProcess, handle);
            TESObjectREFR* resolvedFurniture = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(currentFurniture, resolvedFurniture);
            TESObjectREFR* reference = resolvedFurniture;
            FurnitureReference owner(reference);
            if (reference) {
                switch (furniture->formType) {
                case kFurniture:
                case kTerminal:
                    if (reference->baseObject != furniture) {
                        break;
                    }
                    *afReturnValue = 1.0f;
                    break;
                case kFormList:
                    if (BGSListForm_GetItemIndex(furniture, reference->baseObject) < 0) {
                        break;
                    }
                    *afReturnValue = 1.0f;
                    break;
                }
            }
        }
    }

    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsCurrentFurnitureObj>> %0.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsCurrentFurnitureObjConditionFunction

// @f4 0x1404c9600  shared/tesforms/gameplay/TESConditionFunctions.cpp:1875
namespace ns_Script_GetTalkedToPCConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form fields are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool GetTalkedToPC() const { return (m_formFlags >> 6) & 1; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10 (bit 6 on actors: talked to the player)
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;                 // 1a
};

class Actor : public TESObjectREFR {};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetTalkedToPC, condition function)
bool Cmd_GetTalkedToPC_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : (Actor*)apParam1;
    if (actor && actor->GetTalkedToPC())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetTalkedToPC >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetTalkedToPCConditionFunction

// @f4 0x1404c9810  shared/tesforms/gameplay/TESConditionFunctions.cpp:1952
namespace ns_Script_HasVMScriptConditionFunction {

// stand-in: the script virtual machine
class GameVM;

GameVM* BSFixedString_QEmptyString();                // the game's script virtual machine
bool FindPapyrusObjectOnRef(TESObjectREFR* ref, void* quest, void* scriptName, GameVM* vm, void** found);   // whether a reference has a script attached

// stand-in: what a condition function is evaluated on (the subject reference comes first)
class TESQuest;
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
    uint8_t pad08[0x10 - 0x08];
    TESQuest* m_quest;                      // 10
};


// src: string in the executable (console command table: HasVMScript, condition function)
bool Cmd_HasVMScript_Eval(ConditionCheckParams& params, void* apParam1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    if (params.m_actionRef && apParam1) {
        void* found;
        afReturnValue = FindPapyrusObjectOnRef(params.m_actionRef, params.m_quest, apParam1, BSFixedString_QEmptyString(), &found) ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace ns_Script_HasVMScriptConditionFunction

// @f4 0x1404c9890  shared/tesforms/gameplay/TESConditionFunctions.cpp:1979
namespace ns_Script_GetVMScriptVariableConditionFunction {
uint64_t FindPapyrusObjectOnRef(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint8_t Script_GetVMScriptVariableConditionFunction(uint64_t arData, uint64_t apParam1, uint64_t apParam2, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arData);
    if (value2 == 0) {
        return 1;
    }
    if (apParam1 == 0) {
        return 1;
    }
    if (apParam2 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arData + 0x10);
    FindPapyrusObjectOnRef(value2, value3, apParam1, apParam2, afReturnValue);
    return 1;
}
}   // namespace ns_Script_GetVMScriptVariableConditionFunction

// @f4 0x1404c98e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:2007
namespace ns_Script_GetQuestRunningConditionFunction {

// stand-in: TESQuest (only the fields used here)
class QueuedPromoteQuestTask;
class TESQuest {
public:
    bool IsRunning() const { return (m_questFlags & 1) != 0; }
    bool IsStopping() const { return (m_questFlags >> 7) & 1; }

    uint8_t pad00[0xf4];
    uint16_t m_questFlags;              // f4 (bit 0: running, bit 7: stopping)
    uint8_t padF6[0x2d0 - 0xf6];
    QueuedPromoteQuestTask* m_startingTask;               // 2d0 (set while the quest is still starting)
};



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetQuestRunning, condition function)
bool Cmd_GetQuestRunning_Eval(ConditionCheckParams& arData, TESQuest* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1 && apParam1->IsRunning() && !apParam1->IsStopping() && !apParam1->m_startingTask)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetQuestRunning >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetQuestRunningConditionFunction

// @f4 0x1404c9970  shared/tesforms/gameplay/TESConditionFunctions.cpp:2035
namespace ns_Script_GetQuestCompletedConditionFunction {
// Condition function: 1 when the quest is completed. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4, F4SE and the code.

class TESQuest
{
public:
    bool IsCompleted() const { return ((flags >> 1) & 1) != 0; }   // src: F4SE GameForms.h

    unsigned char unknown000[0xF4];
    uint16_t flags;                      // src: F4SE GameForms.h
};


class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag

bool Script_GetQuestCompletedConditionFunction(ConditionCheckParams& arData, TESQuest* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (apParam1 && apParam1->IsCompleted())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("GetQuestCompleted >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetQuestCompletedConditionFunction

// @f4 0x1404c99e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:2065
namespace ns_Script_GetStageConditionFunction {
struct Condition;
struct Quest;
struct ConditionArguments;
struct ScriptLogger;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

uint32_t TESQuest_GetCurrentStage(const Quest* quest);
void ConsoleLog_PrintLine(ScriptLogger* logger, const char* format, ...);

bool Script_GetStageConditionFunction(const Condition* arData, const Quest* apParam1,
                   const ConditionArguments* apParam2, void* afReturnValue)
{
    const float zero = 0.0f;
    memcpy(afReturnValue, &zero, sizeof(zero));
    if (apParam1)
    {
        const float stage = static_cast<float>(TESQuest_GetCurrentStage(apParam1));
        memcpy(afReturnValue, &stage, sizeof(stage));
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetStage >> %0.2f", *static_cast<float*>(afReturnValue));
    return true;
}
}   // namespace ns_Script_GetStageConditionFunction

// @f4 0x1404c9a60  shared/tesforms/gameplay/TESConditionFunctions.cpp:2093
namespace ns_Script_GetStageDoneConditionFunction {
// Condition function: 1 when the quest's stage given as the second parameter is done. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESQuest;


class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag
bool TESQuest_IsStageDone(TESQuest* quest, uint16_t stage);

bool Script_GetStageDoneConditionFunction(ConditionCheckParams& arData, TESQuest* apParam1, uint16_t apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (apParam1 && TESQuest_IsStageDone(apParam1, apParam2))
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("GetStageDone >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetStageDoneConditionFunction

// @f4 0x1404c9ae0  shared/tesforms/gameplay/TESConditionFunctions.cpp:2123
namespace ns_Script_GetFactionRankDifferenceConditionFunction {
class Actor;


// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESFaction* AsFaction() { return m_formType == 0x0e ? (TESFaction*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};




// stand-in: TESNPC (only the actor base data is used here)
class TESNPC {
public:
    uint8_t pad00[0x68];
    TESActorBaseData m_actorData;       // 68
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* GetActorBase();            // the actor's base object
};

extern Actor* pPlayer_2;                        // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetFactionRankDifference, condition function)
bool Cmd_GetFactionRankDifference_Eval(ConditionCheckParams& arData, TESForm* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    Actor* other = (Actor*)apParam2;
    if (!actor || !other)
        return true;
    TESNPC* actorBase = actor->GetActorBase();
    TESNPC* otherBase = other->GetActorBase();
    TESFaction* faction = apParam1 ? apParam1->AsFaction() : 0;
    if (actorBase && otherBase && faction) {
        const int actorRank = actorBase->m_actorData.GetFactionRank(faction, actor == pPlayer_2);
        const int otherRank = otherBase->m_actorData.GetFactionRank(faction, other == pPlayer_2);
        if (actorRank != -1 && otherRank != -1)
            afReturnValue = (float)(actorRank - otherRank);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetFactionRankDifference >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetFactionRankDifferenceConditionFunction

// @f4 0x1404c9c20  shared/tesforms/gameplay/TESConditionFunctions.cpp:2165
namespace ns_Script_GetAlarmedConditionFunction {
// stand-in: TESPackage (only the package type is used here)
struct TESPackage {
    uint8_t pad00[0x24];
    uint8_t m_packageType;              // 24 (0x15: alarm)
};

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESPackage* GetCurrentPackage();        // the package the actor runs now
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetAlarmed, condition function)
bool Cmd_GetAlarmed_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->GetCurrentPackage() && actor->GetCurrentPackage()->m_packageType == 0x15)
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetAlarmed >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetAlarmedConditionFunction

// @f4 0x1404c9cc0  shared/tesforms/gameplay/TESConditionFunctions.cpp:2192
namespace ns_Script_GetIsPleasantConditionFunction {
// Condition function GetIsPleasant: how pleasant the current sky is (blending the current and outgoing weathers
// by the transition).  src: string in the executable ("GetIsPleasant >> %0.2f")

extern __declspec(thread) bool Script_m_bSystemOutput;

struct TESWeather
{
	bool IsPleasant() const { return (weatherFlags & 1) != 0; }

	uint8_t unk000[0xA77];
	uint8_t weatherFlags;  // A77
};

struct Sky
{
	uint64_t    unk000;          // 000
	uint64_t    spRoot_m_pObject;          // 008
	uint64_t    spMoonsRoot_m_pObject;          // 010
	uint64_t    spAuroraRoot_m_pObject;          // 018
	uint64_t    hAurora3d_pEntry;          // 020
	uint64_t    pExtLightingOverride;          // 028
	uint64_t    unk030;          // 030
	uint64_t    unk038;          // 038
	uint64_t    pCurrentClimate;          // 040
	TESWeather* currentWeather;  // 048
	TESWeather* lastWeather;     // 050
	uint64_t pDefaultWeather;  // 058
	uint64_t pOverrideWeather;  // 060
	uint64_t pCurrentRegion;  // 068
	uint64_t pAtmosphere;  // 070
	uint64_t pStars;  // 078
	uint64_t pSun;  // 080
	uint64_t pClouds;  // 088
	uint64_t pMasser;  // 090
	uint64_t pSecunda;  // 098
	uint64_t pPrecip;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t pPrevImageSpace;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	float       transition;      // 360
};

Sky* Sky_GetInstance();  // Sky singleton


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool Script_GetIsPleasantConditionFunction(void* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
	Sky* sky = Sky_GetInstance();
	*afReturnValue = (sky->currentWeather && sky->currentWeather->IsPleasant()) ? sky->transition : 0.0f;
	*afReturnValue += (sky->lastWeather && sky->lastWeather->IsPleasant()) ? 1.0f - sky->transition : 0.0f;
	if (Script_m_bSystemOutput)
		BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsPleasant >> %0.2f", *afReturnValue);
	return true;
}
}   // namespace ns_Script_GetIsPleasantConditionFunction

// @f4 0x1404c9d70  shared/tesforms/gameplay/TESConditionFunctions.cpp:2221
namespace ns_Script_GetIsCloudyConditionFunction {

// stand-in: TESWeather (only the flags are used here)
class TESWeather {
public:
    bool IsCloudy() const { return (m_weatherFlags & 2) != 0; }

    uint8_t pad00[0xa77];
    uint8_t m_weatherFlags;             // a77 (bit 1: cloudy)
};

// stand-in: Sky (only the weathers are used here)
class Sky {
public:
    static Sky* Sky_GetInstance();        // the singleton

    uint8_t pad00[0x48];
    TESWeather* m_currentWeather;       // 48
    TESWeather* m_lastWeather;          // 50
    uint8_t pad58[0x360 - 0x58];
    float m_weatherTransition;          // 360 (0: last weather, 1: current weather)
};



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCloudy, condition function)
bool Cmd_IsCloudy_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Sky* sky = Sky::Sky_GetInstance();
    afReturnValue = sky->m_currentWeather && sky->m_currentWeather->IsCloudy() ? sky->m_weatherTransition : 0.0f;
    afReturnValue = (sky->m_lastWeather && sky->m_lastWeather->IsCloudy() ? 1.0f - sky->m_weatherTransition : 0.0f) + afReturnValue;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsCloudy >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsCloudyConditionFunction

// @f4 0x1404c9e20  shared/tesforms/gameplay/TESConditionFunctions.cpp:2250
namespace ns_Script_GetIsRainingConditionFunction {

Sky* Sky_GetInstance();                   // the sky singleton

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsRaining, condition function)
bool Cmd_IsRaining_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = Sky_GetInstance()->IsRaining() ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsRaining >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsRainingConditionFunction

// @f4 0x1404c9ea0  shared/tesforms/gameplay/TESConditionFunctions.cpp:2276
namespace ns_Script_GetIsSnowingConditionFunction {

Sky* Sky_GetInstance();                   // the sky singleton

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsSnowing, condition function)
bool Cmd_IsSnowing_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = Sky_GetInstance()->IsSnowing() ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsSnowing >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsSnowingConditionFunction

// @f4 0x1404c9f20  shared/tesforms/gameplay/TESConditionFunctions.cpp:4381
namespace ns_Script_GetWindSpeedConditionFunction {
struct ConsoleLog;

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

extern __declspec(thread) bool Script_m_bSystemOutput; // set while console functions should echo their results

struct Weather
{
    uint8_t unk000[0x31C];
    float   windSpeed; // 0x31C
};

// src: modding community (Sky singleton)
struct LocalSky
{
    uint8_t            unk00[0x98];
    Weather* currentWeather; // 0x98
};

extern LocalSky* tes_2;

// Console function GetWindSpeed: the current weather's wind speed.  src: STRING "GetWindSpeed >> %0.2f"
bool Script_GetWindSpeedConditionFunction(void* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (tes_2 && tes_2->currentWeather)
    {
        *afReturnValue = tes_2->currentWeather->windSpeed;
        if (Script_m_bSystemOutput)
        {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetWindSpeed >> %0.2f", *afReturnValue);
        }
        return true;
    }
    return false;
}
}   // namespace ns_Script_GetWindSpeedConditionFunction

// @f4 0x1404c9fa0  shared/tesforms/gameplay/TESConditionFunctions.cpp:2301
namespace ns_Script_GetWeatherPercentConditionFunction {
// The debug-log flag in the module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) unsigned char Script_m_bSystemOutput;

// The log sink.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Returns the weather object for the arguments.  src: reasoned name
extern "C" void* Sky_GetInstance(void* a1, void* a2, void* a3);

// Logs a formatted message.  src: reasoned name
extern "C" void ConsoleLog_PrintLine(void* aLog, const char* aFormat, ...);

// Reports the current weather percentage.
// src: reasoned name
bool Script_GetWeatherPercentConditionFunction(void* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    void* weather = Sky_GetInstance(arData, apParam1, apParam2);
    float value = *(float*)((char*)weather + 0x360);
    *afReturnValue = value;

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetCurrentWeatherPercent >> %0.2f", value);

    return true;
}
}   // namespace ns_Script_GetWeatherPercentConditionFunction

// @f4 0x1404ca010  shared/tesforms/gameplay/TESConditionFunctions.cpp:2320
namespace ns_Script_GetIsCurrentWeatherConditionFunction {

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: BGSListForm
class BGSListForm : public TESForm {
public:
    int32_t BGSListForm_GetItemIndex(TESForm* form);   // the index of a form in the list, -1 if absent
};

// stand-in: Sky
struct Sky {
    uint8_t pad00[0x48];
    TESForm* m_currentWeather;          // 48
};

Sky* Sky_GetInstance();                   // the sky singleton



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsCurrentWeather, condition function)
bool Cmd_GetIsCurrentWeather_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    TESForm* form = (TESForm*)apParam1;
    afReturnValue = 0;
    TESForm* current = Sky_GetInstance()->m_currentWeather;
    if (form && current) {
        if (form->m_formType == 0x39) {
            if (form == current)
                afReturnValue = 1.0f;
        } else if (form->m_formType == 0x5e && ((BGSListForm*)form)->BGSListForm_GetItemIndex(current) != -1) {
            afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsCurrentWeather >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsCurrentWeatherConditionFunction

// @f4 0x1404ca190  shared/tesforms/gameplay/TESConditionFunctions.cpp:8835
namespace ns_Script_GetNoBleedoutRecoveryConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    bool GetNoBleedoutRecovery() const { return (m_flags43C >> 5) & 1; }
    const char* TESObjectREFR_GetBaseFullName();      // the display name

    uint8_t pad20[0x43c - 0x20];
    uint32_t m_flags43C;                // 43c (bit 5: no bleedout recovery)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetNoBleedoutRecovery, condition function)
bool Cmd_GetNoBleedoutRecovery_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    afReturnValue = actor && actor->GetNoBleedoutRecovery() ? 1.0f : 0.0f;
    if (actor && Script_m_bSystemOutput) {
        ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        log->ConsoleLog_PrintLine("%s No Bleedout Recovery is %.1f", actor->TESObjectREFR_GetBaseFullName(), afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetNoBleedoutRecoveryConditionFunction

// @f4 0x1404ca3f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12358
namespace ns_Script_CanProduceForWorkshopConditionFunction {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool Workshop_CanProduce();               // whether the reference can produce resources for a workshop

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: CanProduceForWorkshop, condition function)
bool Cmd_CanProduceForWorkshop_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = arData.m_actionRef && arData.m_actionRef->Workshop_CanProduce() ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("CanProduceForWorkshop >> %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_CanProduceForWorkshopConditionFunction

// @f4 0x1404ca470  shared/tesforms/gameplay/TESConditionFunctions.cpp:12381
namespace ns_Script_GetWorkshopObjectCountConditionFunction {
// stand-in: what a condition function is evaluated on

// stand-in: a workshop object form
class TESBoundObject;

uint32_t Workshop_GetObjectCount(TESBoundObject* object);     // how many of an object the current workshop holds
bool Workshop_QEnabled();                   // whether the player is in workshop mode


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetWorkshopObjectCount, condition function)
bool Cmd_GetWorkshopObjectCount_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1)
        afReturnValue = (float)Workshop_GetObjectCount((TESBoundObject*)apParam1);
    if (Script_m_bSystemOutput) {
        if (!Workshop_QEnabled())
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetObjectCount doesn't work outside of Workshop mode.");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetObjectCount >> %0.f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetWorkshopObjectCountConditionFunction

// @f4 0x1404ca510  shared/tesforms/gameplay/TESConditionFunctions.cpp:2362
namespace ns_Script_GetAttackedConditionFunction {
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
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState();
    virtual bool HasBeenAttacked();               // 830: whether the actor has been attacked

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetAttacked, condition function)
bool Cmd_GetAttacked_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor)
            afReturnValue = (float)actor->HasBeenAttacked();
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetAttacked >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetAttackedConditionFunction

// @f4 0x1404ca5a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:2386
namespace ns_Script_GetIsCreatureConditionFunction {



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsCreature, condition function)
bool Cmd_GetIsCreature_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsCreature >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsCreatureConditionFunction

// @f4 0x1404ca600  shared/tesforms/gameplay/TESConditionFunctions.cpp:2410
namespace ns_Script_GetShouldAttackConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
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
    virtual void Resurrect(); virtual void PutActorInChairBedQuick(); virtual void PutActorOnMountQuick(); virtual void Update();
    virtual void UpdateNoAI(); virtual void UpdateMotionDrivenState(); virtual void UpdateCharacterControllerSimulationSettings(); virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe(); virtual void ShouldHandleEquipNow(); virtual void SetCrimeGoldValue(); virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue(); virtual void GetCrimeGoldValue(); virtual void GoToPrison(); virtual void ServePrisonTime();
    virtual void PayFine(); virtual void GetCurrentEyeLevel(); virtual void SetInDialoguewithPlayer(); virtual void GetCannibal();
    virtual void SetCannibal(); virtual void GetVampireFeed(); virtual void SetVampireFeed(); virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage(); virtual void GetEyeHeading(); virtual void GetEyeAngles(); virtual void GetEyeVector();
    virtual void SetRefraction(); virtual void GetAcrobatics(); virtual void Get3DUpdateFlag(); virtual void DropObject();
    virtual void PickUpObject(); virtual void AttachArrow(); virtual void DetachArrow(); virtual void ReloadWeapon();
    virtual void UseAmmo(); virtual void CalculateCachedOwnerIsInCombatantFaction(); virtual void GetCombatGroup(); virtual void SetCombatGroup();
    virtual void CheckValidTarget(); virtual void InitiateDialogue(); virtual void EndDialogue(); virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee(); virtual void InitiateGetUpPackage(); virtual void PutCreatedPackage(); virtual void UpdateAlpha();
    virtual void SetAlpha(); virtual void GetAlpha();
    virtual bool FUN_7f0();             // whether this reference is in combat

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool GetShouldAttackActor(Actor* target, uint8_t flags);  // whether this actor would start a fight with the target

    uint8_t pad20[0x328 - 0x20];
    CombatGroup* m_combatGroup;         // 328
};

// stand-in: the combat manager
class CombatManager {
public:
    bool GetWantToHelpTarget(Actor* attacker, Actor* target);    // whether the attacker should attack the target
};

extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;    // the combat manager singleton

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetShouldAttack, condition function)
bool Cmd_GetShouldAttack_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    int shouldAttack = 0;
    Actor* target = apParam1 ? ((TESObjectREFR*)apParam1)->AsActor() : 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && target) {
            if (target->FUN_7f0() && target->m_combatGroup) {
                if (BSTSingletonSDMBase_pinstanceS_CombatManager->GetWantToHelpTarget(actor, target))
                    shouldAttack = 100;
            } else if (actor->GetShouldAttackActor(target, 0xff)) {
                shouldAttack = 100;
            }
            afReturnValue = (float)shouldAttack;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetShouldAttack >> %i", shouldAttack);
    return true;
}
}   // namespace ns_Script_GetShouldAttackConditionFunction

// @f4 0x1404ca700  shared/tesforms/gameplay/TESConditionFunctions.cpp:2503
namespace ns_Script_IsHostileToActorConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsHostileToActor, condition function)
bool Cmd_IsHostileToActor_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* target = apParam1 ? ((TESObjectREFR*)apParam1)->AsActor() : 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && target)
            afReturnValue = (float)actor->GetHostileToActor(target);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsHostileToActor >> %i", (int32_t)afReturnValue);
    return true;
}
}   // namespace ns_Script_IsHostileToActorConditionFunction

// @f4 0x1404ca7a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:2463
namespace ns_Script_GetShouldHelpConditionFunction {

// src: PDB 1.10.155
struct ConditionCheckParams
{
    TESForm* pActionRef;
};

extern "C" const char str_GetShouldHelp_i[];             // "GetShouldHelp >> %i"
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                    // ConsoleLog instance  // src: PDB 1.10.155
extern __declspec(thread) char Script_m_bSystemOutput;      // console output enabled  // src: PDB 1.10.155

// Actor::GetShouldHelp  // src: PDB 1.10.155
extern "C" bool Actor_GetShouldHelp(TESForm* apActionRef, TESForm* apActor);

// ConsoleLog::PrintLine  // src: PDB 1.10.155
extern "C" void ConsoleLog_PrintLine(void* apLog, const char* fmt, ...);

// Script::GetShouldHelpConditionFunction  // src: PDB 1.10.155
// True when the actor on the action reference would help the actor passed as
// the first parameter; the numeric result is written to afReturnValue.
char Script_GetShouldHelpConditionFunction(ConditionCheckParams& arData, TESForm* apParam1, void* apParam2, float* afReturnValue)
{
    TESForm* pActionRef = nullptr;
    *afReturnValue = 0.0f;

    TESForm* pParam1Actor = nullptr;
    if (apParam1 != nullptr && apParam1->cFormType == 65)  // 65 = actor form type
        pParam1Actor = apParam1;

    TESForm* pActionRefForm = arData.pActionRef;
    if (pActionRefForm != nullptr)
    {
        pActionRef = (pActionRefForm->cFormType == 65) ? pActionRefForm : nullptr;
        if (pActionRef != nullptr && pParam1Actor != nullptr)
            *afReturnValue = (float)Actor_GetShouldHelp(pActionRef, pParam1Actor);
    }

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_GetShouldHelp_i, (int)*afReturnValue);

    return 1;
}
}   // namespace ns_Script_GetShouldHelpConditionFunction

// @f4 0x1404ca840  shared/tesforms/gameplay/TESConditionFunctions.cpp:2570
namespace ns_Script_GetInCellConditionFunction {
class TESNPC;
class TESObjectREFR;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESNPC* AsNPC() { return m_formType == 0x2d ? (TESNPC*)this : 0; }
    TESClass* AsClass() { return m_formType == 0x0d ? (TESClass*)this : 0; }
    TESObjectCELL* AsCell() { return m_formType == 0x3f ? (TESObjectCELL*)this : 0; }
    TESObjectREFR* AsReference() {
        const int formType = m_formType;
        return formType >= 0x40 && formType <= 0x49 ? (TESObjectREFR*)this : 0;
    }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC (only the class is used here)
class TESNPC : public TESForm {
public:
    uint8_t pad20[0x240 - 0x20];
    TESClass* m_class;                  // 240
};


// stand-in: TESObjectREFR (only the fields used here)
class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xb8 - 0x20];
    TESObjectCELL* m_parentCell;        // b8
    uint8_t padC0[0xe0 - 0xc0];
    TESForm* m_baseObject;              // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInCell, condition function)
bool Cmd_GetInCell_Eval(ConditionCheckParams& arData, TESForm* apParam1, TESForm* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESObjectCELL* cell = apParam1 ? apParam1->AsCell() : 0;
    TESObjectREFR* ref = apParam2 ? apParam2->AsReference() : 0;
    if (!ref)
        ref = arData.m_actionRef;
    if (ref && cell && ref->m_parentCell == cell)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetInCell >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetInCellConditionFunction

// @f4 0x1404ca8e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:2615
namespace ns_Script_GetInWorldspaceConditionFunction {
// Condition function: 1 when the reference is in the given worldspace, or in one of a form list's worldspaces. The
// reference is the other parameter when that is a reference, else the subject. With console output on, it logs.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned char uint8_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
// src: CommonLibF4 TESForms.h (ENUM_FORM_ID; only the values used here)
enum class ENUM_FORM_ID
{
    kREFR = 0x40,
    kACHR,
    kPMIS,
    kPARW,
    kPGRE,
    kPBEA,
    kPFLA,
    kPCON,
    kPBAR,
    kPHZD,
    kWRLD = 0x4A,
    kFLST = 0x5E
};

class TESForm
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }   // src: CommonLibF4 TESForms.h

    // True for the form types of placed references: REFR, ACHR, the projectiles and hazards.
    bool IsReferenceType() const
    {
        switch (GetFormType())
        {
        case ENUM_FORM_ID::kREFR:
        case ENUM_FORM_ID::kACHR:
        case ENUM_FORM_ID::kPMIS:
        case ENUM_FORM_ID::kPARW:
        case ENUM_FORM_ID::kPGRE:
        case ENUM_FORM_ID::kPBEA:
        case ENUM_FORM_ID::kPFLA:
        case ENUM_FORM_ID::kPCON:
        case ENUM_FORM_ID::kPBAR:
        case ENUM_FORM_ID::kPHZD:
            return true;
        default:
            return false;
        }
    }

    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

class TESObjectREFR : public TESForm
{
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag
TESForm* TESObjectREFR_GetWorldSpace(TESObjectREFR* reference);
int BGSListForm_GetItemIndex(TESForm* list, TESForm* form);

bool Script_GetInWorldspaceConditionFunction(ConditionCheckParams& arData, TESForm* apParam1, TESObjectREFR* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    TESObjectREFR* reference = apParam2;
    if (!(apParam2 && apParam2->IsReferenceType()))
        reference = arData.actionRef;
    if (apParam1)
    {
        if (apParam1->GetFormType() == ENUM_FORM_ID::kWRLD)
        {
            TESForm* worldspace = TESObjectREFR_GetWorldSpace(reference);
            if (worldspace && worldspace == apParam1)
                afReturnValue = 1.0f;
        }
        else if (apParam1->GetFormType() == ENUM_FORM_ID::kFLST)
        {
            TESForm* worldspace = TESObjectREFR_GetWorldSpace(reference);
            if (worldspace && BGSListForm_GetItemIndex(apParam1, worldspace) != -1)
                afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("GetInWorldspace >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetInWorldspaceConditionFunction

// @f4 0x1404ca9b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:2529
namespace ns_Script_GetInSameCellConditionFunction {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESObjectREFR* AsReference() {
        const int formType = m_formType;
        return formType >= 0x40 && formType <= 0x49 ? (TESObjectREFR*)this : 0;
    }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a (0x40-0x49: references)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInSameCell, condition function)
bool Cmd_GetInSameCell_Eval(ConditionCheckParams& arData, TESForm* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESObjectREFR* targetRef = apParam1 ? apParam1->AsReference() : 0;
    TESObjectCELL* cell = arData.m_actionRef ? arData.m_actionRef->pParentCell : 0;
    TESObjectCELL* targetCell = targetRef ? targetRef->pParentCell : 0;
    if (cell && targetCell && cell == targetCell)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetInSameCell >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetInSameCellConditionFunction

// @f4 0x1404caa60  shared/tesforms/gameplay/TESConditionFunctions.cpp:2671
namespace ns_Script_GetIsClassConditionFunction {
class TESNPC;
class TESObjectREFR;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESNPC* AsNPC() { return m_formType == 0x2d ? (TESNPC*)this : 0; }
    TESClass* AsClass() { return m_formType == 0x0d ? (TESClass*)this : 0; }
    TESObjectCELL* AsCell() { return m_formType == 0x3f ? (TESObjectCELL*)this : 0; }
    TESObjectREFR* AsReference() {
        const int formType = m_formType;
        return formType >= 0x40 && formType <= 0x49 ? (TESObjectREFR*)this : 0;
    }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC (only the class is used here)
class TESNPC : public TESForm {
public:
    uint8_t pad20[0x240 - 0x20];
    TESClass* m_class;                  // 240
};


// stand-in: TESObjectREFR (only the fields used here)
class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xb8 - 0x20];
    TESObjectCELL* m_parentCell;        // b8
    uint8_t padC0[0xe0 - 0xc0];
    TESForm* m_baseObject;              // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsClass, condition function)
bool Cmd_GetIsClass_Eval(ConditionCheckParams& arData, TESForm* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESNPC* npc = 0;
    if (arData.m_actionRef)
        npc = arData.m_actionRef->m_baseObject->AsNPC();
    TESClass* cls = apParam1 ? apParam1->AsClass() : 0;
    if (npc && cls && npc->m_class == cls)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsClass >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsClassConditionFunction

// @f4 0x1404cab00  shared/tesforms/gameplay/TESConditionFunctions.cpp:2701
namespace ns_Script_GetIsRaceConditionFunction {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct Race : Form {};

struct RaceComponent
{
    const void* vtable;
    const Race* race;
};

// The actor-base components precede TESNPC's race component.
struct NPC : Form
{
    std::aligned_storage<0x48, 8>::type boundObjectData;
    std::aligned_storage<0x68, 8>::type actorBaseData;
    std::aligned_storage<0x18, 8>::type container;
    std::aligned_storage<0x10, 8>::type spellList;
    std::aligned_storage<0xa8, 8>::type aiForm;
    std::aligned_storage<0x10, 8>::type propertySheet;
    RaceComponent raceComponent;
};

struct EventSinkArray
{
    void* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

struct ActorValueEventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemovals;
    int8_t notificationDepth;
};

struct __declspec(align(16)) ReferenceVector
{
    float x;
    float y;
    float z;
};

struct ObjectReference : Form
{
    const void* handleVtable;
    uint32_t referenceCount;
    const void* activeGraphSink;
    const void* animationGraphSink;
    const void* inventoryListSink;
    const void* animationGraphHolder;
    const void* keywordInterface;
    const void* actorValueInterface;
    ActorValueEventSource actorValueEvents;
    void* parentCell;
    ReferenceVector rotation;
    ReferenceVector position;
    const Form* baseForm;
};

struct ConditionTrace;
extern ConditionTrace* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
void ConsoleLog_PrintLine(ConditionTrace* trace, const char* format, ...);

bool Script_GetIsRaceConditionFunction(const ObjectReference* const* arData, const Form* apParam1, const void*, float* afReturnValue)
{
    const uint32_t zero = 0;
    memcpy(afReturnValue, &zero, sizeof(*afReturnValue));
    const Race* race = 0;
    const NPC* npc = 0;
    if (const ObjectReference* reference = *arData)
    {
        const Form* baseForm = reference->baseForm;
        npc = baseForm->type == 0x2d ? static_cast<const NPC*>(baseForm) : 0;
    }
    if (apParam1)
        race = apParam1->type == 0x11 ? static_cast<const Race*>(apParam1) : 0;
    if (npc && race && npc->raceComponent.race == race)
        *afReturnValue = 1.0f;

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetIsRace >> %0.2f", static_cast<double>(*afReturnValue));
    return true;
}
}   // namespace ns_Script_GetIsRaceConditionFunction

// @f4 0x1404caba0  shared/tesforms/gameplay/TESConditionFunctions.cpp:2730
namespace ns_Script_GetIsCreatureTypeConditionFunction {



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsCreatureType, condition function)
bool Cmd_GetIsCreatureType_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsCreatureType >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsCreatureTypeConditionFunction

// @f4 0x1404cac00  shared/tesforms/gameplay/TESConditionFunctions.cpp:2749
namespace ns_Script_GetIsSexConditionFunction {

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC (the actor base)
class TESNPC : public TESForm {
public:
    SEX GetSex();
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsSex, condition function)
bool Cmd_GetIsSex_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        TESNPC* npc = arData.m_actionRef->m_baseForm->m_formType == 0x2d ? (TESNPC*)arData.m_actionRef->m_baseForm : 0;
        if (npc && npc->GetSex() == (int32_t)(uintptr_t)apParam1)
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsSex >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsSexConditionFunction

// @f4 0x1404cac90  shared/tesforms/gameplay/TESConditionFunctions.cpp:2871
namespace ns_Script_GetIsPlayableRaceConditionFunction {
struct TESRace {
    virtual void slot_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void slot_05();
    virtual void slot_06();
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
    virtual bool IsPlayable(void* arg);
};


struct ActorBase : Form {
    uint8_t field_1b[0x1b8 - 0x1b];
    TESRace* race;
};

struct Reference : Form {
    uint8_t field_1b[0xe0 - 0x1b];
    Form* baseObject;
};

struct DiagnosticOutput;

struct ConditionContext {
    Reference* subject;
};

extern Reference* pIsPlayableRaceRef;
extern float fIsPlayableRace;
extern DiagnosticOutput* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern void ConsoleLog_PrintLine(DiagnosticOutput*, const char*, ...);

inline ActorBase* GetActorBase(Reference* subject)
{
    if (subject->baseObject->formType != 0x2d)
        return 0;
    return static_cast<ActorBase*>(subject->baseObject);
}

bool Script_GetIsPlayableRaceConditionFunction(ConditionContext* arData, void*, void*, float* afReturnValue)
{
    if (pIsPlayableRaceRef == arData->subject) {
        *afReturnValue = fIsPlayableRace;
    } else {
        *afReturnValue = 0.0f;
        if (arData->subject) {
            ActorBase* actorBase = GetActorBase(arData->subject);
            if (actorBase) {
                TESRace* race = actorBase->race;
                if (race && race->IsPlayable(0))
                    *afReturnValue = 1.0f;
            }
        }
        float value = *afReturnValue;
        pIsPlayableRaceRef = arData->subject;
        fIsPlayableRace = value;
    }
    if (Script_m_bSystemOutput) {
        DiagnosticOutput* output = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        ConsoleLog_PrintLine(output, "GetIsPlayableRace >> %0.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetIsPlayableRaceConditionFunction

// @f4 0x1404cad70  shared/tesforms/gameplay/TESConditionFunctions.cpp:2920
namespace ns_Script_GetInFactionConditionFunction {
class Actor;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESFaction* AsFaction() { return m_formType == 0x0e ? (TESFaction*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};


// stand-in: TESObjectREFR (virtuals up to Actor's faction query; only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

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
    virtual void GetAlpha(); virtual void IsInCombat(); virtual void UpdateCombat(); virtual void StopCombat();
    virtual void GetUsesAttackPercents(); virtual void GetPowerAttackPercent(); virtual void WeaponSwingCallBack(); virtual void SetActorStartingPosition();
    virtual void SetLifeState(); virtual void HasBeenAttacked(); virtual void SetBeenAttacked(); virtual void UseSkill();
    virtual void IsAtPoint();
    virtual bool IsInFaction(const TESFaction* faction);   // 850

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

class Actor : public TESObjectREFR {};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// the last query, kept because conditions often ask the same thing many times in a row
extern TESFaction* pFaction;                   // faction
extern TESObjectREFR* pInFactionRef;                // reference
extern float fInFaction;                         // result


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInFaction, condition function)
bool Cmd_GetInFaction_Eval(ConditionCheckParams& arData, TESForm* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESFaction* faction = apParam1 ? apParam1->AsFaction() : 0;
    if (arData.m_actionRef == pInFactionRef && faction == pFaction) {
        afReturnValue = fInFaction;
    } else {
        if (!arData.m_actionRef)
            return true;
        Actor* actor = arData.m_actionRef->AsActor();
        if (!actor)
            return true;
        if (actor->IsInFaction(faction))
            afReturnValue = 1.0f;
        TESObjectREFR* ref = arData.m_actionRef;
        float value = afReturnValue;
        pFaction = faction;
        pInFactionRef = ref;
        fInFaction = value;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetInFaction >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetInFactionConditionFunction

// @f4 0x1404cae60  shared/tesforms/gameplay/TESConditionFunctions.cpp:2972
namespace ns_Script_GetIsIDConditionFunction {
extern "C" __declspec(thread) char Script_m_bSystemOutput;

class TESBoundObject;
struct TESObjectREFR {
    char pad00[0x10];   // +0x00
    uint32_t iFormFlags;       // +0x10
    char pad14[0xcc];   // +0x14 .. +0xdf
    TESBoundObject* data_pObjectReference;         // +0xe0
    char pade8[0x18];   // +0xe8 .. +0xff
    ExtraDataList* spExtraList_pPtr;         // +0x100
};

class TESForm {
public:
    virtual void V0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V5();
    virtual void V6();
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
    virtual bool Check();
};

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern void* pOPTidobj;
extern TESObjectREFR* pOPTidref;
extern void* ExtraDataList_GetLevCreaOriginalBase(void*);
extern void ConsoleLog_PrintLine(void*, const char*, ...);

class ConditionCheckParams {
public:
    TESObjectREFR* pActionRef;

    bool Script_GetIsIDConditionFunction(TESForm* p2, int p3, float* out);
};

bool ConditionCheckParams::Script_GetIsIDConditionFunction(TESForm* apParam1, int apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    void* sel = 0;
    if (apParam1 != 0 && apParam1->Check()) {
        sel = apParam1;
    }
    if (pActionRef != 0 && sel != 0) {
        void* x;
        bool bit = (((pActionRef->iFormFlags >> 14) & 1) != 0);
        if (bit || pActionRef != pOPTidref) {
            x = ExtraDataList_GetLevCreaOriginalBase(pActionRef->spExtraList_pPtr);
            if (x == 0) {
                x = pActionRef->data_pObjectReference;
            }
            TESObjectREFR* n = pActionRef;
            pOPTidobj = x;
            pOPTidref = n;
        } else {
            x = pOPTidobj;
        }
        if (x == sel) {
            *afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput != 0) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetIsID >> %0.2f", (double)*afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetIsIDConditionFunction

// @f4 0x1404caf60  shared/tesforms/gameplay/TESConditionFunctions.cpp:2775
namespace ns_Script_GetIsVoiceTypeConditionFunction {
// Condition function: 1 when the subject's voice type is the parameter, or is in the parameter when that is a form
// list. The last subject and its voice type are cached. With console output on, it logs the result.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned char uint8_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
// src: CommonLibF4 TESForms.h (ENUM_FORM_ID; only the values used here)
enum class ENUM_FORM_ID
{
    kFLST = 0x5E,
    kVTYP = 0x65
};

class TESForm
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }   // src: CommonLibF4 TESForms.h

    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

class BGSVoiceType;

class TESObjectREFR : public TESForm
{
public:
    BGSVoiceType* GetVoiceType();
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag
extern TESObjectREFR* pOPTvoiceref;                   // the last subject asked about
extern BGSVoiceType* pOPTvoice;                    // and its voice type
int BGSListForm_GetItemIndex(TESForm* list, BGSVoiceType* form);

bool Script_GetIsVoiceTypeConditionFunction(ConditionCheckParams& arData, TESForm* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.actionRef)
    {
        BGSVoiceType* voice;
        if (arData.actionRef == pOPTvoiceref)
        {
            voice = pOPTvoice;
        }
        else
        {
            voice = arData.actionRef->GetVoiceType();
            pOPTvoiceref = arData.actionRef;
            pOPTvoice = voice;
        }
        if (apParam1)
        {
            switch (apParam1->GetFormType())
            {
            case ENUM_FORM_ID::kFLST:
                if (BGSListForm_GetItemIndex(apParam1, voice) >= 0)
                    afReturnValue = 1.0f;
                break;
            case ENUM_FORM_ID::kVTYP:
                if (reinterpret_cast<TESForm*>(voice) == apParam1)
                    afReturnValue = 1.0f;
                break;
            }
        }
    }
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("GetIsVoiceType >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsVoiceTypeConditionFunction

// @f4 0x1404cb040  shared/tesforms/gameplay/TESConditionFunctions.cpp:3053
namespace ns_Script_GetIsChildConditionFunction {
// Condition function IsChild: the result is 1.0 when the subject is a child, 0.0 otherwise (also when there is no
// subject); prints the result to the console when condition logging is on for this thread.  src: string in the
// executable ("IsChild >> %0.2f")

extern __declspec(thread) bool Script_m_bSystemOutput;

class TESObjectREFR
{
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
	virtual void Unk32();
	virtual void Unk33();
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
	virtual void Unk4C();
	virtual void Unk4D();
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
	virtual void Unk70();
	virtual void Unk71();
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
	virtual bool IsChild();  // 3F0
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct ConditionCheckParams
{
	TESObjectREFR* pActionRef;  // 00
};

bool Script_GetIsChildConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
	*afReturnValue = 0.0f;
	if (arData.pActionRef && arData.pActionRef->IsChild())
		*afReturnValue = 1.0f;
	if (Script_m_bSystemOutput)
		BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsChild >> %0.2f", *afReturnValue);
	return true;
}
}   // namespace ns_Script_GetIsChildConditionFunction

// @f4 0x1404cb0c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:3077
namespace ns_Script_GetIsUsedItemConditionFunction {

// stand-in: TESForm
class TESForm {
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
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject();
    virtual bool IsReference() const;
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vf190(); virtual void vf198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsUsedItem, condition function)
bool Cmd_GetIsUsedItem_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    TESForm* item = (TESForm*)apParam1;
    afReturnValue = 0;
    if (item) {
        if ((item->IsReference() && arData.m_actionRef == (TESObjectREFR*)item)
                || (item->m_formType == 0x5e && ((BGSListForm*)item)->GetItemIndex(arData.m_actionRef) >= 0))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsUsedItem '%s' >> %0.2f", item ? item->GetFormEditorID() : "UNKNOWN", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsUsedItemConditionFunction

// @f4 0x1404cb190  shared/tesforms/gameplay/TESConditionFunctions.cpp:3113
namespace ns_Script_GetIsUsedItemTypeConditionFunction {
struct Data {
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Ref {
    uint8_t pad0[0xe0];
    Data* data;
};

struct IFormFactory {
    virtual void v0();
    virtual void Create();
    virtual void GetFormName();
    virtual void GetFormID();
    virtual void GetObjectName();
    virtual int GetType();
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
IFormFactory* IFormFactory_GetFormFactory(uint32_t type);

bool GetIsUsedItemType(Ref** arData, uint64_t apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (*arData) {
        IFormFactory* o = IFormFactory_GetFormFactory((*arData)->data->type);
        if (o) {
            if (o->GetType() == (int)apParam1) {
                afReturnValue = 1.0f;
            }
        }
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetIsUsedItemType >> %0.2f", (double)afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetIsUsedItemTypeConditionFunction

// @f4 0x1404cb230  shared/tesforms/gameplay/TESConditionFunctions.cpp:3140
namespace ns_Script_GetIsRefConditionFunction {
// Condition function: 1 when the subject is the reference given as the parameter. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
// src: CommonLibF4 TESForms.h (ENUM_FORM_ID; only the values used here)
enum class ENUM_FORM_ID
{
    kREFR = 0x40,
    kACHR,
    kPMIS,
    kPARW,
    kPGRE,
    kPBEA,
    kPFLA,
    kPCON,
    kPBAR,
    kPHZD
};

class TESForm
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }   // src: CommonLibF4 TESForms.h

    // True for the form types of placed references: REFR, ACHR, the projectiles and hazards.
    bool IsReferenceType() const
    {
        switch (GetFormType())
        {
        case ENUM_FORM_ID::kREFR:
        case ENUM_FORM_ID::kACHR:
        case ENUM_FORM_ID::kPMIS:
        case ENUM_FORM_ID::kPARW:
        case ENUM_FORM_ID::kPGRE:
        case ENUM_FORM_ID::kPBEA:
        case ENUM_FORM_ID::kPFLA:
        case ENUM_FORM_ID::kPCON:
        case ENUM_FORM_ID::kPBAR:
        case ENUM_FORM_ID::kPHZD:
            return true;
        default:
            return false;
        }
    }

    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

class TESObjectREFR : public TESForm
{
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag

bool Script_GetIsRefConditionFunction(ConditionCheckParams& arData, TESForm* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    TESForm* reference = 0;
    if (apParam1 && apParam1->IsReferenceType())
        reference = apParam1;
    if (arData.actionRef && reference && arData.actionRef == reference)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("GetIsRef >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsRefConditionFunction

// @f4 0x1404cb2c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:3177
namespace ns_Script_GetFactionRankConditionFunction {


// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {};

extern PlayerCharacter* pPlayer_2;  // the player

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetFactionRank, condition function)
bool Cmd_GetFactionRank_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = -1.0f;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            TESForm* faction = (TESForm*)apParam1;
            if (faction && faction->m_formType == 0xe)
                afReturnValue = (float)actor->GetFactionRank((TESFaction*)faction, actor == pPlayer_2);
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetFactionRank >> %0.2f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetFactionRankConditionFunction

// @f4 0x1404cb360  shared/tesforms/gameplay/TESConditionFunctions.cpp:3208
namespace ns_Script_GetGlobalValueConditionFunction {
// Condition function: the value of the global variable given as the parameter, or -1. Logs with console
// output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.

class TESForm
{
public:
    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

// src: RTTI (TESGlobal)
class TESGlobal : public TESForm
{
public:
    unsigned char unknown01B[0x15];
    float value;                         // src: CommonLibF4 TESForms.h
};


class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag

bool Script_GetGlobalValueConditionFunction(ConditionCheckParams& arData, TESForm* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = -1.0f;
    if (apParam1 && apParam1->formType == 0x0B)
        afReturnValue = static_cast<TESGlobal*>(apParam1)->value;
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("GetGlobalValue >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetGlobalValueConditionFunction

// @f4 0x1404cb3d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:3295
namespace ns_Script_GetRandomPercentConditionFunction {
// Condition function: a random whole number below 100. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.


class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag
uint32_t BSRandom_UnsignedInt_uint(uint32_t range);

bool Script_GetRandomPercentConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = static_cast<float>(BSRandom_UnsignedInt_uint(100));
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("GetRandomPercent >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetRandomPercentConditionFunction

// @f4 0x1404cb440  shared/tesforms/gameplay/TESConditionFunctions.cpp:3314
namespace ns_Script_GetLevelConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    uint16_t GetCalcLevel(bool adjust);    // the level of a leveled reference

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLevel, condition function)
bool Cmd_GetLevel_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        afReturnValue = (float)(actor ? actor->GetLevel() : arData.m_actionRef->GetCalcLevel(false));
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetLevel >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetLevelConditionFunction

// @f4 0x1404cb4d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:3350
namespace ns_Script_GetDeadCountConditionFunction {
// stand-in: TESNPC
class TESNPC;

// stand-in: ProcessLists (the lists of actors being processed)
class ProcessLists {
public:
    uint16_t TES_GetDeadCount(TESNPC* npc);    // how many of an actor base are dead
};

extern ProcessLists* tes_2;     // the process lists singleton

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDeadCount, condition function)
bool Cmd_GetDeadCount_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1) {
        afReturnValue = (float)tes_2->TES_GetDeadCount((TESNPC*)apParam1);
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Dead Count: %0.2f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetDeadCountConditionFunction

// @f4 0x1404cb550  shared/tesforms/gameplay/TESConditionFunctions.cpp:3376
namespace ns_Script_GetAlertConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsAlerted, condition function)
bool Cmd_GetIsAlerted_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            afReturnValue = (float)actor->GetAlert();
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsAlerted: %0.2f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetAlertConditionFunction

// @f4 0x1404cb5d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:3404
namespace ns_Script_GetPlayerControlsDisabledConditionFunction {
struct BSFixedString {
    void *entry;
    void BSFixedString_ctor();
    const char *BSFixedString_QString() const;
    void BSFixedString_dtor();
};
struct ControlMap {
    bool BSInputEnableManager_UserEventEnabled(unsigned mask) const;
    bool BSInputEnableManager_OtherEventEnabled(unsigned mask) const;
};
struct ConsoleManager {
    void ConsoleLog_PrintLine(const char *format, ...);
};
extern ControlMap *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern ConsoleManager *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
void UserEvents_FlagToString(unsigned mask, BSFixedString &name);

// src: STRING "GetPlayerControlsDisabled"
bool GetPlayerControlsDisabled(void *, unsigned apParam1, void *, float &result) {
    result = 0.0f;
    if (BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_UserEventEnabled(apParam1))
        result = 1.0f;
    if (Script_m_bSystemOutput) {
        const unsigned piEventFlagsA[] = {1, 64, 32, 2, 128, 256, 4, 2048};
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPlayerControlsDisabled: %0.2f", result);
        for (unsigned i = 0; i < 8; ++i) {
            const unsigned &group = piEventFlagsA[i];
            BSFixedString name;
            name.BSFixedString_ctor();
            UserEvents_FlagToString(group, name);
            ControlMap *controls = BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
            const char *label = name.BSFixedString_QString();
            ConsoleManager *console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->ConsoleLog_PrintLine("     %s - %s", label,
                controls->BSInputEnableManager_UserEventEnabled(group) ? "Enabled" : "Disabled");
            name.BSFixedString_dtor();
        }
        ConsoleManager *console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("     POV Change - %s",
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_OtherEventEnabled(8) ? "true" : "false");
        console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("     Activation - %s",
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_OtherEventEnabled(2) ? "true" : "false");
        console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("     Journal Tabs - %s",
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_OtherEventEnabled(1) ? "true" : "false");
        console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("     VATS - %s",
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_OtherEventEnabled(16) ? "true" : "false");
        console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("     Favorites - %s",
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_OtherEventEnabled(32) ? "true" : "false");
        console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("     Pipboy Light - %s",
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_OtherEventEnabled(64) ? "true" : "false");
        console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("     Z Key - %s",
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_OtherEventEnabled(128) ? "true" : "false");
        console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("     Running - %s",
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_OtherEventEnabled(256) ? "true" : "false");
        console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("     Cursor - %s",
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_OtherEventEnabled(512) ? "true" : "false");
        console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        console->ConsoleLog_PrintLine("     Sprinting - %s",
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_OtherEventEnabled(1024) ? "true" : "false");
    }
    return true;
}
}   // namespace ns_Script_GetPlayerControlsDisabledConditionFunction

// @f4 0x1404cba90  shared/tesforms/gameplay/TESConditionFunctions.cpp:3499
namespace ns_Script_IsWeaponMagicOutConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    int32_t GetWeaponState() const { return (m_flags134 >> 1) & 7; }

    uint8_t pad20[0x134 - 0x20];
    uint32_t m_flags134;                // 134 (bits 1-3: weapon state)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsWeaponMagicOut, condition function)
bool Cmd_IsWeaponMagicOut_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            if (actor->GetWeaponState() >= 3 || actor->GetWeaponState() == 2)
                afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Is Weapon/Magic Out >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsWeaponMagicOutConditionFunction

// @f4 0x1404cbb20  shared/tesforms/gameplay/TESConditionFunctions.cpp:3527
namespace ns_Script_IsWeaponInListConditionFunction {
// The debug-logging flag in the thread-local block.  src: reasoned name
extern "C" __declspec(thread) uint8_t Script_m_bSystemOutput;

// The logger used by the debug print.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// The debug-print format string.  src: a string in the executable
extern "C" char str_IsWeaponInList_0_2f[];   // "IsWeaponInList >> %0.2f"

// Writes a formatted debug line.  src: traced callee
extern "C" void ConsoleLog_PrintLine(void* logger, const char* format, ...);

// Runs the weapon-in-list query on the list owner.  src: traced callee
extern "C" void AIProcess_ForEachEquippedWeapon_lambda_4e813d3c(void* pOwner, void* pQuery);

// The form reached through the slot.  src: reasoned name
struct WeaponForm {
    uint8_t pad00[0x1a];
    uint8_t m_uc1a;          // +0x1a
    uint8_t pad1b[0x300 - 0x1b];
    void* m_pListOwner300;   // +0x300
};

// The query handed to the list owner.  src: reasoned name
struct ListQuery {
    float* m_pOut;   // +0x00
    void** m_pArg;   // +0x08
};

// Writes the fraction of the weapon list that matches the argument.
// src: reasoned name
bool Script_IsWeaponInListConditionFunction(WeaponForm** self, void* apParam1, void* apParam2, float* afReturnValue)
{
    float zero = 0.0f;
    void* arg = apParam1;
    *afReturnValue = zero;

    if (*self != NULL) {
        WeaponForm* form = *self;
        WeaponForm* found = form->m_uc1a == 0x41 ? form : NULL;
        if (found != NULL && found->m_pListOwner300 != NULL && arg != NULL) {
            ListQuery query;
            query.m_pOut = afReturnValue;
            query.m_pArg = &arg;
            AIProcess_ForEachEquippedWeapon_lambda_4e813d3c(found->m_pListOwner300, &query);
        }
    }

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_IsWeaponInList_0_2f, (double)*afReturnValue);

    return true;
}
}   // namespace ns_Script_IsWeaponInListConditionFunction

// @f4 0x1404cbd20  shared/tesforms/gameplay/TESConditionFunctions.cpp:3589
namespace ns_Script_IsShieldOutConditionFunction {
// src: PC_PDB_2019 0x1404cbd20

class BGSTextureSet;
struct BIPOBJECT {
public:
    TESForm* Parent_pObject;
    TBO_InstanceData* Parent_spInstanceData_pPtr;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiAVObject* pObject;   // 0x30
};

class BipedAnim {
public:
    volatile long iRefCount;
    BIPOBJECT* GetShieldObject() throw();
    ~BipedAnim() throw();
    void IncRef() { _InterlockedIncrement((long*)&iRefCount); }
    void DecRef() {
        if (_InterlockedDecrement((long*)&iRefCount) == 0) {
            this->~BipedAnim();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }
};

class BipedPtr_cbd20 {
public:
    BipedAnim* pPtr;
    BipedPtr_cbd20(const BipedPtr_cbd20& rhs) : pPtr(rhs.pPtr) { if (rhs.pPtr) rhs.pPtr->IncRef(); }
    ~BipedPtr_cbd20() { if (pPtr) pPtr->DecRef(); }
    BipedAnim* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

class Actor {
public:
    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void v028(); virtual void v030(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void v190(); virtual void v198(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void v260(); virtual void v268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void v380(); virtual void v388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v458();
    virtual void v460(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void v508();
    virtual const BipedPtr_cbd20& GetBiped() const;
};

class TESFileArray;
class TESObjectREFR {
public:
    void* vtbl;
    TESFileArray* SourceFiles;
    void* unk10;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;   // 0x1a
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }
};

struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;   // the console log

extern __declspec(thread) bool Script_m_bSystemOutput;

class Script {
public:
    static bool IsShieldOutConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

bool Script::IsShieldOutConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    Actor* pActor = arData.pActionRef ? arData.pActionRef->AsActor() : 0;
    if (pActor) {
        BipedPtr_cbd20 spBiped(pActor->GetBiped());
        if (spBiped) {
            BIPOBJECT* pShield = spBiped->GetShieldObject();
            if (pShield && pShield->pObject)
                afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsShieldOut >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsShieldOutConditionFunction

// @f4 0x1404cbe10  shared/tesforms/gameplay/TESConditionFunctions.cpp:3624
namespace ns_Script_IsFacingUpConditionFunction {
class Actor;
class NiAVObject;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: the node of an actor's skeleton the test uses
class NiAVObject {
public:
    bool bhkUtilFunctions_GetFaceUp(bool arg);       // whether the node points up
};

// stand-in: the fixed-string cache the node names come from
struct NodeNameCache {
    const BSFixedString* BSFixedString_QString();  // the name of the node the test looks at
};

extern NodeNameCache FixedStrings_strBip01Spine;     // the node names

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    NiAVObject* TESObjectREFR_Get3D();        // the root node of the actor
    NiAVObject* TESObjectREFR_GetActorBone(NiAVObject* root, const BSFixedString* name);  // finds a node under the root
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsFacingUp, condition function)
bool Cmd_IsFacingUp_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    if (actor) {
        NiAVObject* root = actor->TESObjectREFR_Get3D();
        NiAVObject* node = actor->TESObjectREFR_GetActorBone(root, FixedStrings_strBip01Spine.BSFixedString_QString());
        if (!node || node->bhkUtilFunctions_GetFaceUp(false))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Is Facing Up >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsFacingUpConditionFunction

// @f4 0x1404cbed0  shared/tesforms/gameplay/TESConditionFunctions.cpp:3655
namespace ns_Script_IsLeftUpConditionFunction {

struct ConditionCheckParams
{
    Form* pActionRef;
};

struct ObjectReference;
struct SceneObject;
struct ConditionLog;

extern FixedString FixedStrings_strBip01Spine;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConditionLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

SceneObject* TESObjectREFR_Get3D(const ObjectReference* reference);
const char* BSFixedString_QString(const FixedString* name);
SceneObject* TESObjectREFR_GetActorBone(ObjectReference* reference, SceneObject* root, const char* name);
bool bhkUtilFunctions_GetLeftUp(const SceneObject* object, const void* context);
void ConsoleLog_PrintLine(ConditionLog* log, const char* format, ...);

bool Script_IsLeftUpConditionFunction(ConditionCheckParams& arData, const void* apParam1, const void* apParam2, void* afReturnValue)
{
    const float down = 0.0f;
    memcpy(afReturnValue, &down, sizeof(down));
    ObjectReference* reference = 0;
    Form* form = arData.pActionRef;
    if (form)
        reference = form->formType == 0x41 ? reinterpret_cast<ObjectReference*>(form) : 0;
    if (reference)
    {
        SceneObject* root = TESObjectREFR_Get3D(reference);
        const char* nodeName = BSFixedString_QString(&FixedStrings_strBip01Spine);
        SceneObject* leftNode = TESObjectREFR_GetActorBone(reference, root, nodeName);
        if (!leftNode || bhkUtilFunctions_GetLeftUp(leftNode, 0))
        {
            const float up = 1.0f;
            memcpy(afReturnValue, &up, sizeof(up));
        }
    }
    if (Script_m_bSystemOutput)
    {
        const float value = *static_cast<const float*>(afReturnValue);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Is Left Up >> %0.2f", value);
    }
    return true;
}
}   // namespace ns_Script_IsLeftUpConditionFunction

// @f4 0x1404cbf90  shared/tesforms/gameplay/TESConditionFunctions.cpp:3690
namespace ns_Script_GetKnockedStateConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    int32_t GetKnockState() const { return (m_flags130 >> 21) & 0xf; }

    uint8_t pad20[0x130 - 0x20];
    uint32_t m_flags130;                // 130 (bits 21-24: knock state)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetKnockedState, condition function)
bool Cmd_GetKnockedState_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            switch (actor->GetKnockState()) {
            case 0:
            case 5:
            case 6:
                afReturnValue = 0;
                break;
            case 3:
            case 4:
                afReturnValue = 1.0f;
                break;
            }
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Get Knocked State >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetKnockedStateConditionFunction

// @f4 0x1404cc030  shared/tesforms/gameplay/TESConditionFunctions.cpp:3734
namespace ns_Script_GetKnockStateEnumConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    int32_t GetKnockState() const { return (m_flags130 >> 21) & 0xf; }

    uint8_t pad20[0x130 - 0x20];
    uint32_t m_flags130;                // 130 (bits 21-24: knock state)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetKnockStateEnum, condition function)
bool Cmd_GetKnockStateEnum_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = -1.0f;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor)
            afReturnValue = (float)actor->GetKnockState();
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Get Knock State (Enum) >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetKnockStateEnumConditionFunction

// @f4 0x1404cc0c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:3769
namespace ns_Script_GetAttackStateConditionFunction {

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

// stand-in: the attack data key returned by GetWeaponEquipIndex
struct AttackStateKey {
    AttackStateKey(const AttackStateKey& other);

    uint32_t m_value;                   // 00
};

// stand-in: TESObjectREFR (only the form type is used here)
class Actor;
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    AttackStateKey GetWeaponEquipIndex(const BGSObjectInstance& weapon);  // the attack key for a weapon
    int32_t GetAttackState(uint32_t key);                            // the attack state for a key
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetAttackState, condition function)
bool Cmd_GetAttackState_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            BGSObjectInstance weapon;
            weapon.BGSObjectInstance_ctor_TESForm(0, 0);
            afReturnValue = (float)actor->GetAttackState(actor->GetWeaponEquipIndex(weapon).m_value);
            TBO_InstanceData* data = weapon.m_instanceData;
            if (data && _InterlockedDecrement(&data->m_refCount) == 0)
                delete data;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Get Attack State >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetAttackStateConditionFunction

// @f4 0x1404cc2c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:3837
namespace ns_Script_IsWeaponSkillTypeConditionFunction {
class ActorValueInfo;
class TESQuest;

// True while condition results are echoed to the console on this thread.
extern __declspec(thread) bool Script_m_bSystemOutput;

// The part of a form every form type starts with.
class TESFileArray;
class TESForm
{
public:
    enum
    {
        kWeaponFormType = 0x2B
    };

    uint8_t GetFormType() const { return cFormType; }

    void* pVtable;
    TESFileArray* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

// Per-instance object data; for a weapon this is its instance data block.
class TBO_InstanceData
{
public:
    uint64_t qwInstanceHeader[36]; // not read here
    ActorValueInfo* pSkill;
};

class TESObjectWEAP : public TESForm
{
public:
    uint64_t qwBoundObjectData[47]; // not read here
    TBO_InstanceData weaponData;
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class TESObjectREFR
{
public:
    TESForm* GetObjectReference() const { return pObjectReference; }

    uint64_t qwReferenceHeader[28]; // not read here
    TESForm* pObjectReference;
    uint64_t qwLocation[3]; // not read here
    ExtraDataList* pExtraList;
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

// ConsoleLog::pinstanceS
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
};

class Script : public TESForm
{
public:
    static bool IsWeaponSkillTypeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
                                                   float& afReturnValue);
};

// src: PC_PDB_2019 0x1404cc2c0
// Condition: 1 when the subject is a weapon whose skill is the given actor value.
bool Script::IsWeaponSkillTypeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2,
                                                float& afReturnValue)
{
    TESObjectREFR* pRef = arData.pActionRef;
    afReturnValue = 0.0f;
    bool bResult = false;
    if (pRef->GetObjectReference()->GetFormType() == TESForm::kWeaponFormType)
    {
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(pRef->GetObjectReference());
        TBO_InstanceData* pInstanceData = pRef->pExtraList->GetInstanceData();
        if (pWeapon)
        {
            if (apParam1)
            {
                ActorValueInfo* pSkill = pInstanceData ? pInstanceData->pSkill : pWeapon->weaponData.pSkill;
                if (apParam1 == pSkill)
                {
                    afReturnValue = 1.0f;
                }
            }
            if (Script_m_bSystemOutput)
            {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Is Weapon Skill Type >> %0.2f", afReturnValue);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_Script_IsWeaponSkillTypeConditionFunction

// @f4 0x1404cc390  shared/tesforms/gameplay/TESConditionFunctions.cpp:3884
namespace ns_Script_GetCurrentAIPackageConditionFunction {
enum PackageType : signed char {
  Explore,
  Follow,
  Escort,
  Eat,
  Sleep,
  Wander,
  Travel,
  Accompany,
  UseItemAt,
  Ambush,
  FleeNonCombat,
  CastMagic,
  Sandbox,
  Patrol,
  Guard,
  Dialogue,
  UseWeapon,
  Find,
  Custom,
  Template,
  Activate,
  Alarm,
  Flee,
  Trespass,
  Spectator,
  Greet,
  GetUp,
  DoNothing,
  InGameDialogue,
  Surface,
  SearchForAttacker,
  AvoidReference
};
struct TESPackage {
  char formAndPackageFlags[0x24];
  PackageType type;
};
struct Actor : TESObjectREFR {
  char actorData[0x300 - sizeof(TESObjectREFR)];
  AIProcess *currentProcess;
  TESPackage *GetCurrentPackage() const;
};
inline Actor *asActor(TESObjectREFR *ref) {
  return ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
}
struct ConditionContext {
  TESObjectREFR *subject;
};
struct ConsoleManager {
  void ConsoleLog_PrintLine(const char *, ...);
};
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleManager *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// src: STRING "GetCurrentAIPackage"
bool GetCurrentAIPackage(const ConditionContext &arData, void *, void *,
                         float &afReturnValue) {
  afReturnValue = 0.0f;
  if (arData.subject) {
    Actor *actor = asActor(arData.subject);
    if (actor && actor->currentProcess && actor->GetCurrentPackage()) {
      switch (actor->GetCurrentPackage()->type) {
      case Explore:
        afReturnValue = 0.0f;
        break;
      case Follow:
        afReturnValue = 1.0f;
        break;
      case Escort:
        afReturnValue = 2.0f;
        break;
      case Eat:
        afReturnValue = 3.0f;
        break;
      case Sleep:
        afReturnValue = 4.0f;
        break;
      case InGameDialogue:
        afReturnValue = 6.0f;
        break;
      case Activate:
        afReturnValue = 7.0f;
        break;
      case Alarm:
        afReturnValue = 8.0f;
        break;
      case Spectator:
        afReturnValue = 9.0f;
        break;
      case Flee:
        afReturnValue = 10.0f;
        break;
      case Trespass:
        afReturnValue = 11.0f;
        break;
      case Greet:
        afReturnValue = 12.0f;
        break;
      case Wander:
        afReturnValue = 13.0f;
        break;
      case Travel:
        afReturnValue = 14.0f;
        break;
      case Accompany:
        afReturnValue = 15.0f;
        break;
      case UseItemAt:
        afReturnValue = 16.0f;
        break;
      case Ambush:
        afReturnValue = 17.0f;
        break;
      case FleeNonCombat:
        afReturnValue = 18.0f;
        break;
      case CastMagic:
        afReturnValue = 19.0f;
        break;
      case GetUp:
        afReturnValue = 21.0f;
        break;
      case DoNothing:
        afReturnValue = 24.0f;
        break;
      case Surface:
        afReturnValue = 28.0f;
        break;
      case SearchForAttacker:
        afReturnValue = 29.0f;
        break;
      case AvoidReference:
        afReturnValue = 32.0f;
        break;
      case UseWeapon:
        afReturnValue = 33.0f;
        break;
      case Dialogue:
        afReturnValue = 34.0f;
        break;
      case Guard:
        afReturnValue = 35.0f;
        break;
      case Sandbox:
        afReturnValue = 36.0f;
        break;
      case Patrol:
        afReturnValue = 37.0f;
        break;
      default:
        afReturnValue = -1.0f;
        break;
      }
    }
  }
  if (Script_m_bSystemOutput)
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Current Process >> %0.2f", afReturnValue);
  return true;
}
}   // namespace ns_Script_GetCurrentAIPackageConditionFunction

// @f4 0x1404cc600  shared/tesforms/gameplay/TESConditionFunctions.cpp:4005
namespace ns_Script_IsWaitingConditionFunction {
// Condition-style query: 1.0 when the referenced actor is waiting, logged when debug output is on.

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct TESForm {
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t flags;
    uint32_t formID;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
};

bool Actor_IsWaiting(TESForm* actor);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

bool Script_IsWaitingConditionFunction(TESForm** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *(uint32_t*)afReturnValue = 0;
    TESForm* form = *arData;
    if (form) {
        TESForm* actor = form->formType == 0x41 ? form : 0;
        if (actor && Actor_IsWaiting(actor)) {
            *afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Is Waiting >> %0.2f", (double)*afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsWaitingConditionFunction

// @f4 0x1404cc680  shared/tesforms/gameplay/TESConditionFunctions.cpp:4035
namespace ns_Script_IsIdlePlayingConditionFunction {
struct ConditionCheckParams;  // src: PDB 1.10.155

extern const char str_Is_Idle_Playing_0_2f[];             // "Is Idle Playing >> %0.2f"
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                     // ConsoleLog instance  // src: PDB 1.10.155
extern __declspec(thread) char Script_m_bSystemOutput;   // per-thread idle-playing flag  // src: PDB 1.10.155

// ConsoleLog::PrintLine  // src: PDB 1.10.155
extern void ConsoleLog_PrintLine(void* apLog, const char* fmt, ...);

// Script::IsIdlePlayingConditionFunction  // src: PDB 1.10.155
char Script_IsIdlePlayingConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Is_Idle_Playing_0_2f, (double)*afReturnValue);

    return 1;
}
}   // namespace ns_Script_IsIdlePlayingConditionFunction

// @f4 0x1404cc6e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4060
namespace ns_Script_GetCrimeConditionFunction {
extern __declspec(thread) bool Script_m_bSystemOutput;  // condition logging enabled for this thread

class TESForm
{
public:
	enum FormType { kNone };
	FormType GetFormType() const { return (FormType)formType; }
	bool IsReferenceType() const
	{
		switch (GetFormType())
		{
		case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
		case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
			return true;
		default:
			return false;
		}
	}

	uint64_t unk00;     // 00
	uint64_t SourceFiles_pArray;     // 08
	uint32_t iFormFlags;     // 10
	uint32_t formID;    // 14
	uint16_t sInGameFormFlags;     // 18
	uint8_t  formType;  // 1A
};

class Actor : public TESForm {};

namespace PackageNS { enum CRIME_TYPE {}; }

class ProcessLists
{
public:
	bool IsCrimeinGlobalCrimeList(Actor* apCriminal, Actor* apVictim, Actor* apWitness, PackageNS::CRIME_TYPE aeType, TESForm* apItem, uint32_t auiValue);
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class ConsoleLog
{
public:
	void PrintLine(const char* a_format, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct ConditionCheckParams
{
	TESForm* pActionRef;   // 00: the subject of the condition
};

class Script
{
public:
	static bool GetCrimeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// Condition: 1 when the subject actor has a recorded crime of the given type (0-6, else any) against the reference in
// parameter 1, 0 otherwise.
// src: PC_PDB_2019 0x1404cc6e0
bool Script::GetCrimeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
	afReturnValue = 0.0f;
	TESForm* pParam1 = static_cast<TESForm*>(apParam1);
	Actor* criminal = 0;
	if (pParam1)
		switch (pParam1->GetFormType())
		{
		case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
		case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
			criminal = static_cast<Actor*>(pParam1);
			break;
		}
	TESForm* ref = arData.pActionRef;
	if (ref)
	{
		Actor* actor = ref->formType == 0x41 ? static_cast<Actor*>(ref) : 0;
		if (actor && criminal)
		{
			bool bFound;
			if ((uint32_t)(uintptr_t)apParam2 <= 6)
				bFound = BSTSingletonSDMBase_pinstanceS_ProcessLists->IsCrimeinGlobalCrimeList(actor, criminal, actor, (PackageNS::CRIME_TYPE)(uint32_t)(uintptr_t)apParam2, 0, 0);
			else
				bFound = BSTSingletonSDMBase_pinstanceS_ProcessLists->IsCrimeinGlobalCrimeList(actor, criminal, actor, (PackageNS::CRIME_TYPE)-1, 0, 0);
			if (bFound)
				afReturnValue = 1.0f;
		}
	}
	if (Script_m_bSystemOutput)
		BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetCrime >> %0.2f", afReturnValue);
	return true;
}
}   // namespace ns_Script_GetCrimeConditionFunction

// @f4 0x1404cc7b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4105
namespace ns_Script_IsGuardConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    bool IsGuard() const { return (m_flags2D0 >> 30) & 1; }

    uint8_t pad20[0x2d0 - 0x20];
    uint32_t m_flags2D0;                // 2d0 (bit 30: guard)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsGuard, condition function)
bool Cmd_IsGuard_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->IsGuard())
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Is Guard >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsGuardConditionFunction

// @f4 0x1404cc830  shared/tesforms/gameplay/TESConditionFunctions.cpp:887
namespace ns_Script_GetStaminaPercentageConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetStaminaPercentage, condition function)
bool Cmd_GetStaminaPercentage_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            const float stamina = actor->GetStaminaPercentage();
            afReturnValue = stamina;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetStaminaPercentage >> %0.2f", stamina);
        }
    }
    return true;
}
}   // namespace ns_Script_GetStaminaPercentageConditionFunction

// @f4 0x1404cc8b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:906
namespace ns_Script_GetHealthPercentageConditionFunction {
// The debug-logging flag in the thread-local block.  src: reasoned name
extern "C" __declspec(thread) uint8_t Script_m_bSystemOutput;

// The logger used by the debug print.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// The debug-print format string.  src: a string in the executable
extern "C" char str_GetHealthPercentage_0_2f[];

// Returns the health value of the form.  src: traced callee
extern "C" float Actor_GetHealthPercentage(void* form);

// Writes a formatted debug line.  src: traced callee
extern "C" void ConsoleLog_PrintLine(void* logger, const char* format, ...);

// The form reached through the slot.  src: reasoned name
struct HealthForm {
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
};

// Writes the form's health percentage to the out value.
// src: reasoned name
bool HealthForm_GetPercentage(void** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    HealthForm* form = (HealthForm*)*arData;
    if (form != NULL) {
        HealthForm* found = form->formType == 0x41 ? form : NULL;
        if (found != NULL) {
            float value = Actor_GetHealthPercentage(found);
            *afReturnValue = value;

            if (Script_m_bSystemOutput != 0)
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_GetHealthPercentage_0_2f, (double)value);
        }
    }
    return true;
}
}   // namespace ns_Script_GetHealthPercentageConditionFunction

// @f4 0x1404cc930  shared/tesforms/gameplay/TESConditionFunctions.cpp:4125
namespace ns_Script_IsTalkingConditionFunction {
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
    virtual bool IsTalking();               // 270: whether the actor is talking

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTalking, condition function)
bool Cmd_IsTalking_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->IsTalking())
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Talking >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsTalkingConditionFunction

// @f4 0x1404cc9c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4145
namespace ns_Script_GetCurrentAIProcedureConditionFunction {
struct TESPackage {
  char packageState[0xc0];
  int procedureTable;
};
extern const int *Procedure_Action[];
struct Actor : TESObjectREFR {
  char actorData[0x300 - sizeof(TESObjectREFR)];
  AIProcess *currentProcess;
  TESPackage *GetCurrentPackage() const;
};
inline Actor *asActor(TESObjectREFR *ref) {
  return ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
}
struct ConditionContext {
  TESObjectREFR *subject;
};
struct ConsoleManager {
  void ConsoleLog_PrintLine(const char *, ...);
};
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleManager *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// src: STRING "GetCurrentAIProcedure"
bool GetCurrentAIProcedure(const ConditionContext &arData, void *, void *,
                           float &afReturnValue) {
  afReturnValue = 0.0f;
  if (arData.subject) {
    Actor *actor = asActor(arData.subject);
    if (actor && actor->currentProcess && actor->GetCurrentPackage()) {
      int table = actor->GetCurrentPackage()->procedureTable;
      int index = actor->currentProcess->GetProcedureIndexRunning();
      switch (Procedure_Action[table][index]) {
      case 0:
        afReturnValue = 0.0f;
        break;
      case 2:
        afReturnValue = 1.0f;
        break;
      case 3:
        afReturnValue = 2.0f;
        break;
      case 12:
        afReturnValue = 3.0f;
        break;
      case 11:
        afReturnValue = 4.0f;
        break;
      case 15:
        afReturnValue = 5.0f;
        break;
      case 19:
        afReturnValue = 6.0f;
        break;
      case 1:
        afReturnValue = 7.0f;
        break;
      case 4:
        afReturnValue = 8.0f;
        break;
      case 17:
        afReturnValue = 9.0f;
        break;
      case 5:
        afReturnValue = 10.0f;
        break;
      case 6:
        afReturnValue = 11.0f;
        break;
      case 7:
        afReturnValue = 12.0f;
        break;
      case 8:
        afReturnValue = 14.0f;
        break;
      case 14:
        afReturnValue = 15.0f;
        break;
      case 9:
        afReturnValue = 16.0f;
        break;
      case 55:
        afReturnValue = 17.0f;
        break;
      case 10:
        afReturnValue = 18.0f;
        break;
      case 13:
        afReturnValue = 19.0f;
        break;
      case 16:
        afReturnValue = 20.0f;
        break;
      case 21:
        afReturnValue = 21.0f;
        break;
      case 22:
        afReturnValue = 22.0f;
        break;
      case 23:
        afReturnValue = 23.0f;
        break;
      case 24:
        afReturnValue = 24.0f;
        break;
      case 26:
        afReturnValue = 27.0f;
        break;
      case 27:
        afReturnValue = 28.0f;
        break;
      case 28:
        afReturnValue = 29.0f;
        break;
      case 29:
        afReturnValue = 30.0f;
        break;
      case 30:
        afReturnValue = 31.0f;
        break;
      case 31:
        afReturnValue = 32.0f;
        break;
      case 32:
        afReturnValue = 33.0f;
        break;
      case 33:
        afReturnValue = 34.0f;
        break;
      case 34:
        afReturnValue = 35.0f;
        break;
      case 35:
        afReturnValue = 36.0f;
        break;
      case 36:
        afReturnValue = 37.0f;
        break;
      case 38:
        afReturnValue = 39.0f;
        break;
      case 39:
        afReturnValue = 40.0f;
        break;
      case 43:
        afReturnValue = 41.0f;
        break;
      case 49:
        afReturnValue = 42.0f;
        break;
      case 48:
        afReturnValue = 43.0f;
        break;
      case 46:
        afReturnValue = 44.0f;
        break;
      case 42:
        afReturnValue = 46.0f;
        break;
      case 40:
        afReturnValue = 47.0f;
        break;
      case 50:
        afReturnValue = 49.0f;
        break;
      case 51:
        afReturnValue = 50.0f;
        break;
      case 54:
        afReturnValue = 51.0f;
        break;
      default:
        afReturnValue = -1.0f;
        break;
      }
    }
  }
  if (Script_m_bSystemOutput)
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Procedure >> %0.2f", afReturnValue);
  return true;
}
}   // namespace ns_Script_GetCurrentAIProcedureConditionFunction

// @f4 0x1404ccd70  shared/tesforms/gameplay/TESConditionFunctions.cpp:4324
namespace ns_Script_GetTrespassWarningLevelConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESPackage
struct TESPackage {
    uint8_t pad00[0x24];
    int8_t m_packageType;               // 24
    uint8_t pad25[0xcc - 0x25];
    int32_t m_warningLevel;             // cc (trespass packages)
};

// stand-in: the trespass data of an actor's process
struct TrespassData {
    uint8_t pad00[0x10];
    int32_t m_warningLevel;             // 10
};

// stand-in: AIProcess
struct AIProcess {
    TrespassData* GetInstanceDataThatIsRunning();      // the trespass data of the running procedure
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESPackage* GetCurrentPackage();        // the package the actor runs

    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetTrespassWarningLevel, condition function)
bool Cmd_GetTrespassWarningLevel_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = -1.0f;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            TESPackage* package = actor->GetCurrentPackage();
            if (package) {
                const int type = package->m_packageType;
                if (type != 0xe) {
                    if (type == 0x17)
                        afReturnValue = (float)package->m_warningLevel;
                } else {
                    AIProcess* process = actor->m_currentProcess;
                    if (process) {
                        TrespassData* data = process->GetInstanceDataThatIsRunning();
                        if (data)
                            afReturnValue = (float)data->m_warningLevel;
                    }
                }
            }
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Procedure >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetTrespassWarningLevelConditionFunction

// @f4 0x1404cce40  shared/tesforms/gameplay/TESConditionFunctions.cpp:4397
namespace ns_Script_IsTrespassingConditionFunction {
class TESFileArray;
struct TESObjectREFR
{
    const void* dispatch;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct Actor : TESObjectREFR
{
    unsigned char actorState[0x41c];
    uint32_t stateFlags;

    bool IsTrespassing() const
    {
        return (stateFlags >> 12) & 1;
    }
};

struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
};

struct ConditionLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConditionLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
void ConsoleLog_PrintLine(ConditionLog* log, const char* format, ...);

bool Script_IsTrespassingConditionFunction(ConditionCheckParams& arData, const void* apParam1,
                   const void* apParam2, void* afReturnValue)
{
    const float defaultValue = 0.0f;
    memcpy(afReturnValue, &defaultValue, sizeof(defaultValue));

    Actor* actor = 0;
    TESObjectREFR* form = arData.pActionRef;
    if (form)
        actor = form->cFormType == 0x41 ? static_cast<Actor*>(form) : 0;
    if (actor && actor->IsTrespassing())
    {
        const float trespassing = 1.0f;
        memcpy(afReturnValue, &trespassing, sizeof(trespassing));
    }

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Is Trespassing Value %0.2f",
                      *static_cast<const float*>(afReturnValue));
    return true;
}
}   // namespace ns_Script_IsTrespassingConditionFunction

// @f4 0x1404ccec0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4417
namespace ns_Script_IsInMyOwnedCellConditionFunction {


// src: PDB 1.10.155
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
};

extern "C" const char str_Is_in_owned_cell_value_0_2f[];             // "Is in owned cell value %0.2f"
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                    // ConsoleLog instance  // src: PDB 1.10.155
extern "C" __declspec(thread) char Script_m_bSystemOutput;  // console output enabled  // src: PDB 1.10.155

// TESObjectCELL::IsActorCellOwner  // src: PDB 1.10.155
extern "C" bool TESObjectCELL_IsActorCellOwner(TESObjectCELL* pCell, TESObjectREFR* pActionRef);

// ConsoleLog::PrintLine  // src: PDB 1.10.155
extern "C" void ConsoleLog_PrintLine(void* apLog, const char* fmt, ...);

// Script::IsInMyOwnedCellConditionFunction  // src: PDB 1.10.155
char Script_IsInMyOwnedCellConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    TESObjectREFR* pActionRef = nullptr;
    *afReturnValue = 0.0f;

    if (arData.pActionRef != nullptr)
    {
        TESObjectREFR* pCandidate = arData.pActionRef;
        pActionRef = (pCandidate->cFormType == 65) ? pCandidate : nullptr;
        if (pActionRef != nullptr)
        {
            TESObjectCELL* pParentCell = pActionRef->pParentCell;
            if (pParentCell != nullptr && TESObjectCELL_IsActorCellOwner(pParentCell, pActionRef))
                *afReturnValue = 1.0f;
        }
    }

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Is_in_owned_cell_value_0_2f, (double)*afReturnValue);

    return 1;
}
}   // namespace ns_Script_IsInMyOwnedCellConditionFunction

// @f4 0x1404ccf50  shared/tesforms/gameplay/TESConditionFunctions.cpp:4436
namespace ns_Script_IsContinuingPackagePCNearConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsContinuingPackagePCNear, condition function)
bool Cmd_IsContinuingPackagePCNear_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor)
            afReturnValue = (float)actor->IsContinuingPackageforPC();
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("is continuing package near PC value %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsContinuingPackagePCNearConditionFunction

// @f4 0x1404ccfe0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4456
namespace ns_Script_CanHaveFlamesConditionFunction {

// stand-in: the flame data a 3D model can have
struct FlameNodeData {
    bool CanHaveFlames() const { return (m_flags >> 4) & 1; }

    uint8_t pad00[0x18];
    uint32_t m_flags;                   // 18
};

FlameNodeData* BSXFlags_Find(NiAVObject* object);   // the flame data of a 3D model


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
    virtual NiAVObject* vf460();        // 460: the reference's 3D

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: CanHaveFlames, condition function)
bool Cmd_CanHaveFlames_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        FlameNodeData* data = BSXFlags_Find(arData.m_actionRef->vf460());
        if (data && data->CanHaveFlames())
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("CanHaveFlames >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_CanHaveFlamesConditionFunction

// @f4 0x1404cd070  shared/tesforms/gameplay/TESConditionFunctions.cpp:4480
namespace ns_Script_HasFlamesConditionFunction {
struct NiObject
{
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void* GetObject();      // slot 4
};

struct TESObjectREFR
{
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void v50();
    virtual void v51();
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
    virtual void v76();
    virtual void v77();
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
    virtual void v112();
    virtual void v113();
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
    virtual void v139();
    virtual NiObject* GetInner();      // slot 0x460 / 8
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern float real_3f800000;

bool TESObjectREFR_HasAddonNodes(void* object);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// Condition function HasFlames (src: STRING "HasFlames >> %0.2f").
bool Script_HasFlamesConditionFunction(TESObjectREFR** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (*arData)
    {
        if ((*arData)->GetInner())
        {
            NiObject* inner = (*arData)->GetInner();
            if (inner)
                *afReturnValue = TESObjectREFR_HasAddonNodes(inner->GetObject()) ? real_3f800000 : 0.0f;
        }
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "HasFlames >> %0.2f", *afReturnValue);
    return true;
}
}   // namespace ns_Script_HasFlamesConditionFunction

// @f4 0x1404cd130  shared/tesforms/gameplay/TESConditionFunctions.cpp:4503
namespace ns_Script_GetOpenStateConditionFunction {
// src: reasoned
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

int BGSOpenCloseForm_GetOpenState(void* reference);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// Condition function: the open state of the target, as a number.  src: "GetOpenState >> %0.2f" string
bool Script_GetOpenStateConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (arData.pActionRef)
        *afReturnValue = (float)BGSOpenCloseForm_GetOpenState(arData.pActionRef);
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetOpenState >> %0.2f", *afReturnValue);
    return true;
}
}   // namespace ns_Script_GetOpenStateConditionFunction

// @f4 0x1404cd1b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4528
namespace ns_Script_GetIsCurrentPackageConditionFunction {
class Actor;
class ExtraDataList;
class TESPackage;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESPackage* AsPackage() { return m_formType == 0x52 ? (TESPackage*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: the package data that names the template a package was made from
struct PackageTemplateData {
    uint8_t pad00[0x30];
    TESPackage* m_template;             // 30
};

// stand-in: TESPackage
class TESPackage : public TESForm {
public:
    bool GetIsCreated();               // whether the package takes its data from the reference
    PackageTemplateData* GetCustomPackageData();   // the template data, if any
};

TESPackage* ExtraDataList_GetPackageExtra(ExtraDataList* list);     // the package stored in the reference's extra data

// stand-in: TESObjectREFR (only the form type and the extra data are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0x100 - 0x1b];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESPackage* GetPackageSetAsPcurrent();        // the current package
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsCurrentPackage, condition function)
bool Cmd_GetIsCurrentPackage_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    TESPackage* package = apParam1 ? ((TESForm*)apParam1)->AsPackage() : 0;
    if (actor && package) {
        TESPackage* current = actor->GetPackageSetAsPcurrent();
        if (current) {
            if (current->GetIsCreated()) {
                TESPackage* stored = ExtraDataList_GetPackageExtra(actor->m_extraList);
                if (stored)
                    current = stored;
            }
            if (current) {
                if (current == package || (current->GetCustomPackageData() && current->GetCustomPackageData()->m_template == package))
                    afReturnValue = 1.0f;
            }
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsCurrentPackage >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsCurrentPackageConditionFunction

// @f4 0x1404cd2b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4563
namespace ns_Script_GetDayOfWeekConditionFunction {
// stand-in: what a condition function is evaluated on


extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;         // the calendar singleton


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDayOfWeek, condition function)
bool Cmd_GetDayOfWeek_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    afReturnValue = (float)BSTSingletonSDMBase_pinstanceS_Calendar->GetDayOfTheWeek();
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetDayOfWeek >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetDayOfWeekConditionFunction

// @f4 0x1404cd320  shared/tesforms/gameplay/TESConditionFunctions.cpp:4580
namespace ns_Script_IsPCSleepingConditionFunction {


// stand-in: the player character (only the sleep flag is used here)
struct PlayerCharacter {
    bool IsSleeping() const { return (m_flagsDFD & 4) != 0; }

    uint8_t pad00[0xdfd];
    uint8_t m_flagsDFD;                 // dfd (bit 2: sleeping)
};

extern PlayerCharacter* pPlayer_2;              // the player


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPCSleeping, condition function)
bool Cmd_IsPCSleeping_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    afReturnValue = pPlayer_2->IsSleeping() ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsPlayerSleeping >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsPCSleepingConditionFunction

// @f4 0x1404cd3a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4596
namespace ns_Script_IsPCAMurdererConditionFunction {
// stand-in: what a condition function is evaluated on

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    bool IsAMurderer();               // whether the player has murdered someone
};

extern PlayerCharacter* pPlayer_2;  // the player


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPCAMurderer, condition function)
bool Cmd_IsPCAMurderer_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    afReturnValue = pPlayer_2->IsAMurderer() ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsPlayerAMurderer >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsPCAMurdererConditionFunction

// @f4 0x1404cd420  shared/tesforms/gameplay/TESConditionFunctions.cpp:1035
namespace ns_Script_GetLockedConditionFunction {
struct Lock
{
    char pad00[0x10];
    uint8_t flags;              // 0x10: bit 0 = locked
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

Lock* TESObjectREFR_GetLock(void* reference);
bool REFR_LOCK_IsBroken(Lock* lock);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// Condition function GetLocked (src: STRING "GetLocked >> %0.f"): 2 when REFR_LOCK_IsBroken accepts the lock,
// 1 when the lock is set, else 0.
bool Script_GetLockedConditionFunction(void** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (*arData)
    {
        Lock* lock = TESObjectREFR_GetLock(*arData);
        if (lock)
        {
            if (REFR_LOCK_IsBroken(lock))
                *afReturnValue = 2.0f;
            else if (lock->flags & 1)
                *afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetLocked >> %0.f", *afReturnValue);
    return true;
}
}   // namespace ns_Script_GetLockedConditionFunction

// @f4 0x1404cd4c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1069
namespace ns_Script_GetLockLevelConditionFunction {
class TESObjectREFR;

// stand-in: REFR_LOCK (the lock data of a reference)
class REFR_LOCK {
public:
    int32_t GetLevel(TESObjectREFR* ref);  // the lock level, adjusted for the reference
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    REFR_LOCK* TESObjectREFR_GetLock();         // the reference's lock data
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLockLevel, condition function)
bool Cmd_GetLockLevel_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        REFR_LOCK* lock = arData.m_actionRef->TESObjectREFR_GetLock();
        if (lock)
            afReturnValue = (float)lock->GetLevel(arData.m_actionRef);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetLockLevel >> %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetLockLevelConditionFunction

// @f4 0x1404cd550  shared/tesforms/gameplay/TESConditionFunctions.cpp:1096
namespace ns_Script_GetIsLockBrokenConditionFunction {
// Thread-local switch that turns the verbose condition tracing on.
extern __declspec(thread) bool Script_m_bSystemOutput;

void* TESObjectREFR_GetLock(void* owner);
bool REFR_LOCK_IsBroken(void* entry);
void ConsoleLog_PrintLine(void* log, const char* format, ...);
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Answers whether the lock referenced by the request is broken and writes the
// answer as 0.0f/1.0f through the result pointer; the call itself always succeeds.
bool Script_GetIsLockBrokenConditionFunction(void** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (*arData != 0) {
        void* found = TESObjectREFR_GetLock(*arData);
        if (found != 0) {
            *afReturnValue = (float)REFR_LOCK_IsBroken(found);
        }
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetIsLockBroken >> %0.f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetIsLockBrokenConditionFunction

// @f4 0x1404cd5e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:1601
namespace ns_Script_GetEquippedConditionFunction {
// TESForm: only the fields this function reads are modelled.  src: reasoned name (TESForm is the engine's base form
// class; the byte at 0x1a is the form-type id the code tests).
struct TESForm {
    void* vtbl;             // 0x000
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;       // 0x01a, form-type id
};

// The vtable slots the function dispatches through.  The byte at 0x170 is the virtual predicate consulted before
// the weight lookup.
struct TESFormVtable {
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168;
    bool (*isEquipped)(TESForm* form); // 0x170
};

// The object that owns the inventory the form is looked up in.
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;        // 0x000
};

// The thread-local debug flag that gates the log message.
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern void ConsoleLog_PrintLine(void* log, const char* format, ...);
extern void BGSListForm_ForEachInList_CheckIfItemIsEquippedFunctor(TESForm* form, float* out);
extern bool TESObjectREFR_WearingObject(void* inventory, TESForm* form, int flags);

struct Scratch {
    float value;
    void* holder;
};

bool Script_GetEquippedConditionFunction(ConditionCheckParams& arData, TESForm* apParam1, float apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (arData.pActionRef && apParam1)
    {
        if (apParam1->formType == 0x5e)
        {
            Scratch func;
            func.holder = arData.pActionRef;
            func.value = 0.0f;
            BGSListForm_ForEachInList_CheckIfItemIsEquippedFunctor(apParam1, &func.value);
            *afReturnValue = func.value;
        }
        else
        {
            TESFormVtable* vtbl = (TESFormVtable*)apParam1->vtbl;
            if (vtbl->isEquipped(apParam1))
            {
                if (TESObjectREFR_WearingObject(arData.pActionRef, apParam1, 0))
                    *afReturnValue = 1.0f;
            }
        }
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetEquipped >> %0.2f", (double)*afReturnValue);
    return true;
}
}   // namespace ns_Script_GetEquippedConditionFunction

// @f4 0x1404cd6c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4613
namespace ns_Script_IsSwimmingConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x128 - 0x1b];
    ActorState m_state;                 // 128
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsSwimming, condition function)
bool Cmd_IsSwimming_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->m_state.DoGetMoveModeBits(0x400))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Is Swimming >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsSwimmingConditionFunction

// @f4 0x1404cd750  shared/tesforms/gameplay/TESConditionFunctions.cpp:4633
namespace ns_Script_GetAmountStolenSoldConditionFunction {
// The debug-log flag in the module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) unsigned char Script_m_bSystemOutput;

// The log sink.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// The player state object.  src: reasoned name
extern "C" void* pPlayer_2;

// Logs a formatted message.  src: reasoned name
extern "C" void ConsoleLog_PrintLine(void* aLog, const char* aFormat, ...);

// Reports the amount the player has stolen and sold.
// src: reasoned name
bool Script_GetAmountStolenSoldConditionFunction(void* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;

    int raw = *(int*)((char*)pPlayer_2 + 0xbac);
    float value = (float)raw;
    *afReturnValue = value;

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Amount stolen the player sold >> %0.2f", value);

    return true;
}
}   // namespace ns_Script_GetAmountStolenSoldConditionFunction

// @f4 0x1404cd7c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:3021
namespace ns_Script_IsInListConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad000[0xe0];
    TESForm* m_baseObject;              // 0e0
    uint8_t pad0e8[0x100 - 0xe8];
    ExtraDataList* m_extraList;         // 100
};


TESForm* ExtraDataList_GetLevCreaOriginalBase(ExtraDataList* extraList);   // the leveled base object stored in the extra data

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInList, condition function)
bool Cmd_IsInList_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    BGSListForm* list = (BGSListForm*)apParam1;
    if (arData.m_actionRef && list) {
        TESForm* form = ExtraDataList_GetLevCreaOriginalBase(arData.m_actionRef->m_extraList);
        if (!form)
            form = arData.m_actionRef->m_baseObject;
        if (form && list->GetItemIndex(form) >= 0)
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsInList >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsInListConditionFunction

// @f4 0x1404cda50  shared/tesforms/gameplay/TESConditionFunctions.cpp:4740
namespace ns_Script_GetDestroyedConditionFunction {
// stand-in: TESObjectREFR (only the form fields used here)
class TESObjectREFR {
public:
    bool IsDestroyed() const { return (m_formFlags >> 23) & 1; }
    bool IsActor() const { return m_formType == 0x41; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetDestroyed, condition function)
bool Cmd_GetDestroyed_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && arData.m_actionRef->IsDestroyed())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetDestroyed >> %.0f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetDestroyedConditionFunction

// @f4 0x1404cdac0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4763
namespace ns_Script_HasMagicEffectConditionFunction {


class Actor;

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
    virtual MagicTarget* GetMagicTarget();       // 3e8 the magic target of the reference

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

class Actor : public TESObjectREFR {};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasMagicEffect, condition function)
bool Cmd_HasMagicEffect_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        EffectSetting* effect = (EffectSetting*)apParam1;
        if (actor && effect && actor->GetMagicTarget()->HasEffect(effect))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Has Magic Effect >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_HasMagicEffectConditionFunction

// @f4 0x1404cdb70  shared/tesforms/gameplay/TESConditionFunctions.cpp:4972
namespace ns_Script_GetDefaultOpenConditionFunction {
struct Object;
struct Arg3;

struct Object
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned int u0;
};

unsigned char TESObjectREFR_GetAction(unsigned __int64, unsigned int);

unsigned char Script_GetDefaultOpenConditionFunction(Object* arData, void*, void*, Arg3* afReturnValue)
{
	if (!arData->u0)
	{
	return 0;
	}
	afReturnValue->u0 = 0;
	unsigned char action = TESObjectREFR_GetAction(arData->u0, 8);
	unsigned __int64 v0 = action;
	if ((unsigned char)v0)
	{
	afReturnValue->u0 = 0x3f800000;
	}
	return 1;
}
}   // namespace ns_Script_GetDefaultOpenConditionFunction

// @f4 0x1404cdbc0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4792
namespace ns_Script_IsSpellTargetConditionFunction {
class MagicItem;

// stand-in: MagicTarget (what magic effects are applied to)
class MagicTarget {
public:
    bool IsSpellTarget(MagicItem* spell);          // whether the target is affected by a spell
};

class Actor;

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
    virtual MagicTarget* GetMagicTarget();       // 3e8 the magic target of the reference

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

class Actor : public TESObjectREFR {};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsSpellTarget, condition function)
bool Cmd_IsSpellTarget_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        MagicItem* spell = (MagicItem*)apParam1;
        if (actor && spell && actor->GetMagicTarget()->IsSpellTarget(spell))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Is Spell Target >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsSpellTargetConditionFunction

// @f4 0x1404cdc70  shared/tesforms/gameplay/TESConditionFunctions.cpp:4822
namespace ns_Script_GetSpellUsageNumberConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

class SpellItem;

// stand-in: the spell usage counts an actor keeps
class SpellUsage {
public:
    float MagicTarget_GetUsageMonitorEffectMagnitude(SpellItem* spell);  // how often the actor has used a spell
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x110 - 0x1b];
    SpellUsage m_spellUsage;            // 110
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetSpellUsageNum, condition function)
bool Cmd_GetSpellUsageNum_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && apParam1)
            afReturnValue = actor->m_spellUsage.MagicTarget_GetUsageMonitorEffectMagnitude((SpellItem*)apParam1);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetSpellUsageNum >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetSpellUsageNumberConditionFunction

// @f4 0x1404cdd00  shared/tesforms/gameplay/TESConditionFunctions.cpp:4851
namespace ns_Script_GetVATSModeConditionFunction {



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// stand-in: the VATS manager (only the mode is used here)
struct VATS {
    uint8_t pad00[0x40];
    int32_t m_mode;                     // 40
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;                         // the VATS singleton

// src: string in the executable (console command table: GetVATSMode, condition function)
bool Cmd_GetVATSMode_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    afReturnValue = (float)BSTSingletonSDMBase_pinstanceS_VATS->m_mode;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VATS Mode >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSModeConditionFunction

// @f4 0x1404cdd70  shared/tesforms/gameplay/TESConditionFunctions.cpp:4873
namespace ns_Script_GetVATSQueuedTargetCountUniqueConditionFunction {
struct ConsoleLog;

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

extern __declspec(thread) bool Script_m_bSystemOutput; // set while console functions should echo their results

struct LocalVATS;
extern LocalVATS* BSTSingletonSDMBase_pinstanceS_VATS; // the VATS singleton

uint32_t VATS_GetQueuedTargetCountUnique(LocalVATS* vats); // the number of unique queued targets

// Console function GetVATSUniqueQueuedTargetCount.  src: STRING "VATS Unique Queued Target Count >> %0.2f"
bool Script_GetVATSQueuedTargetCountUniqueConditionFunction(void* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    *afReturnValue = (float)VATS_GetQueuedTargetCountUnique(BSTSingletonSDMBase_pinstanceS_VATS);
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "VATS Unique Queued Target Count >> %0.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetVATSQueuedTargetCountUniqueConditionFunction

// @f4 0x1404cdf70  shared/tesforms/gameplay/TESConditionFunctions.cpp:4955
uint8_t Script_GetTargetHeightConditionFunction(uint64_t arData, uint64_t apParam1, uint64_t apParam2, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arData);
    if (value2 == 0) {
        return 1;
    }
    if (apParam1 == 0) {
        return 1;
    }
    const float value3 = *reinterpret_cast<const float*>(apParam1 + 0xd8);
    const float value4 = *reinterpret_cast<const float*>(value2 + 0xd8);
    *reinterpret_cast<float*>(afReturnValue) = (value3 - value4);
    return 1;
}

// @f4 0x1404cdfb0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4986
// src: RTTI (class key)


// A condition that always evaluates to 0.  src: modding community (Buffout 4 PDB)
bool Script::GetPersuasionNumberConditionFunction(ConditionCheckParams& params, void* apParam1, void* apParam2, float& result)
{
    result = 0.0f;
    return true;
}

// @f4 0x1404cdfc0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4994
// src: RTTI (class key)


// A condition that always evaluates to 0.  src: modding community (Buffout 4 PDB)
bool Script::GetTotalPersuasionNumberConditionFunction(ConditionCheckParams& params, void* apParam1, void* apParam2, float& result)
{
    result = 0.0f;
    return true;
}

// @f4 0x1404cdfd0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8521
namespace ns_Script_HasEquippedSpellConditionFunction {

struct Holder {
    Form* form;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
bool Actor_HasCastableSpell(Form* actor);

bool HasEquippedSpell(Holder* arData, uint32_t apParam1, void* apParam2, float& afReturnValue)
{
    Form* actor = 0;
    afReturnValue = 0.0f;
    if (arData->form) {
        if (arData->form->formType == 0x41) {
            actor = arData->form;
        }
    }
    if (apParam1 <= 3 && actor) {
        if (Actor_HasCastableSpell(actor)) {
            afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "HasEquippedSpell>> %0.2f", (double)afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_HasEquippedSpellConditionFunction

// @f4 0x1404ce060  shared/tesforms/gameplay/TESConditionFunctions.cpp:8618
namespace ns_Script_GetCurrentCastingTypeConditionFunction {
class Actor;

// stand-in: MagicItem
class MagicItem {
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
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void IsBoundAnimObject(); virtual void GetWaterType();
    virtual void IsAutoCalc(); virtual void SetAutoCalc(); virtual void vf270(); virtual void UnClone3D();
    virtual void IsMarker(); virtual void IsOcclusionMarker(); virtual void vf290(); virtual void IncRef();
    virtual void DecRef(); virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible(); virtual void SetAttachedMarkersVisible(); virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType(); virtual void GetSoundForTag(); virtual void vf2F0(); virtual void vf2F8();
    virtual void GetActivateText(); virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D();
    virtual void OnCheckModels(); virtual void OnCopyReference(); virtual void OnFinishScale(); virtual void GetSpellType();
    virtual void SetCastingType();
    virtual int32_t GetCastingType() const;
};

// stand-in: MagicCaster (casts the spell of one hand or the voice)
struct MagicCaster {
    uint8_t pad00[0x28];
    MagicItem* m_currentSpell;          // 28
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
    virtual MagicCaster* GetMagicCaster(int32_t source);

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x3e8 - 0x20];
    MagicItem* m_selectedSpells[4];     // 3e8 (left, right, other, instant)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetCurrentCastingType, condition function)
bool Cmd_GetCurrentCastingType_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    const int32_t source = (int32_t)(intptr_t)apParam1;
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    MagicItem* spell = 0;
    if (actor) {
        spell = actor->GetMagicCaster(source)->m_currentSpell;
        if (!spell)
            spell = actor->m_selectedSpells[source];
    }
    if (source < 0 || source > 3 || !spell)
        return false;
    afReturnValue = (float)spell->GetCastingType();
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetCurrentCastingType>> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetCurrentCastingTypeConditionFunction

// @f4 0x1404ce140  shared/tesforms/gameplay/TESConditionFunctions.cpp:8747
namespace ns_Script_GetCurrentDeliveryTypeConditionFunction {
// stand-in: MagicItem (only the delivery getter is used here)
class MagicItem {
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void vf270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void vf290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual int32_t GetDelivery();            // 358 the delivery type
};

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x3e8 - 0x1b];
    MagicItem* m_selectedSpells[4];     // 3e8 the spell selected for each casting source
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetCurrentDeliveryType, condition function)
bool Cmd_GetCurrentDeliveryType_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    const int32_t source = (int32_t)(intptr_t)apParam1;
    if ((uint32_t)source > 3 || !actor)
        return false;
    MagicItem* spell = actor->m_selectedSpells[source];
    if (!spell)
        return false;
    afReturnValue = (float)spell->GetDelivery();
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetCurrentDeliveryType>> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetCurrentDeliveryTypeConditionFunction

// @f4 0x1404ce1e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8552
namespace ns_Script_IsCurrentSpellConditionFunction {
class Actor;
class MagicItem;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:

    uint8_t pad20[0x3e8 - 0x20];
    MagicItem* m_selectedSpells[4];          // 3e8 (left, right, voice, instant)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCurrentSpell, condition function)
bool Cmd_IsCurrentSpell_Eval(ConditionCheckParams& arData, int32_t apParam1, MagicItem* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    if (apParam1 >= 0 && apParam1 <= 3 && actor && actor->m_selectedSpells[apParam1] == apParam2)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsCurrentSpell>> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsCurrentSpellConditionFunction

// @f4 0x1404ce270  shared/tesforms/gameplay/TESConditionFunctions.cpp:8584
namespace ns_Script_CurrentSpellHasKeywordConditionFunction {

// stand-in: BGSKeywordForm (the keyword list component of a form)
class BGSKeywordForm {
public:
    virtual void Unk_00();
    virtual bool HasKeyword(BGSKeyword* keyword, TBO_InstanceData* data) const;
};

// stand-in: MagicItem
class MagicItem {
public:
    uint8_t pad00[0x80];
    BGSKeywordForm m_keywordForm;       // 80
};

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x3e8 - 0x1b];
    MagicItem* m_selectedSpells[4];     // 3e8 the spell selected for each casting source
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: SpellHasKeyword, condition function)
bool Cmd_SpellHasKeyword_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        BGSKeyword* keyword = (BGSKeyword*)apParam2;
        if (actor && keyword) {
            MagicItem* spell = actor->m_selectedSpells[(int32_t)(intptr_t)apParam1];
            if (spell && spell->m_keywordForm.HasKeyword(keyword, 0))
                afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("CurrentSpellHasKeyword >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_CurrentSpellHasKeywordConditionFunction

// @f4 0x1404ce320  shared/tesforms/gameplay/TESConditionFunctions.cpp:5021
namespace ns_Script_GetCannibalConditionFunction {
class TESQuest;
namespace BGSMod { namespace Template {
    class Item;
}}

// The parameters every condition function receives (Shared/TESForms/Gameplay/TESConditionFunctions.cpp); the layout is the
// 2019 PDB's. Not in include/ yet.
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;   // 0x00
    TESObjectREFR* pTargetRef;   // 0x08
    const TESQuest* pScopeQuest;   // 0x10
    const BGSStoryEvent* pScopeEvent;   // 0x18
    Actor* pScopeActor;   // 0x20
    const BGSPackageDataList* pRunningPackageData;   // 0x28
    BGSMod::Template::Item* pObjectTemplateItem;   // 0x30
    const TESForm* pExtraForms[5];   // 0x38
    unsigned int uiExtraFormCount;   // 0x60
    bool bOutDispFailure;   // 0x64
};

// The script form (Shared/TESForms/Gameplay/Script.h): TESForm at +0, size 0x80; the condition functions of
// TESConditionFunctions.cpp are its static members. Not in include/ yet.
class Script : public TESForm
{
public:
    unsigned char unk20[0x60];   // 0x20: no member facts for the script's own data

    static bool GetCannibalConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// The player's class. The shared headers carry TESForm's slots only (TESObjectREFR and Actor have no vtable there yet), so
// the slots are laid out by number from the executable's PlayerCharacter vtable; slot 223 is the query this function reads
// (PlayerCharacter's override tests the actor's flags and the current package's type; Actor's returns false).
class PlayerCharacter
{
public:
    virtual void unresolved_vfunc_0();   // slot 0 (+0x0)
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8)
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual void unresolved_vfunc_199();   // slot 199 (+0x638)
    virtual void unresolved_vfunc_200();   // slot 200 (+0x640)
    virtual void unresolved_vfunc_201();   // slot 201 (+0x648)
    virtual void unresolved_vfunc_202();   // slot 202 (+0x650)
    virtual void unresolved_vfunc_203();   // slot 203 (+0x658)
    virtual void unresolved_vfunc_204();   // slot 204 (+0x660)
    virtual void unresolved_vfunc_205();   // slot 205 (+0x668)
    virtual void unresolved_vfunc_206();   // slot 206 (+0x670)
    virtual void unresolved_vfunc_207();   // slot 207 (+0x678)
    virtual void unresolved_vfunc_208();   // slot 208 (+0x680)
    virtual void unresolved_vfunc_209();   // slot 209 (+0x688)
    virtual void unresolved_vfunc_210();   // slot 210 (+0x690)
    virtual void unresolved_vfunc_211();   // slot 211 (+0x698)
    virtual void unresolved_vfunc_212();   // slot 212 (+0x6a0)
    virtual void unresolved_vfunc_213();   // slot 213 (+0x6a8)
    virtual void unresolved_vfunc_214();   // slot 214 (+0x6b0)
    virtual void unresolved_vfunc_215();   // slot 215 (+0x6b8)
    virtual void unresolved_vfunc_216();   // slot 216 (+0x6c0)
    virtual void unresolved_vfunc_217();   // slot 217 (+0x6c8)
    virtual void unresolved_vfunc_218();   // slot 218 (+0x6d0)
    virtual void unresolved_vfunc_219();   // slot 219 (+0x6d8)
    virtual void unresolved_vfunc_220();   // slot 220 (+0x6e0)
    virtual void unresolved_vfunc_221();   // slot 221 (+0x6e8)
    virtual void unresolved_vfunc_222();   // slot 222 (+0x6f0)
    virtual bool IsInCannibalAction();   // slot 223 (+0x6f8)
};

// The intrusive-ref-counted smart pointer to the player (bssystem/bstsmartpointer.h), as the game's global holds it: the
// data handler releases it when it clears its data. The shared headers have only the ExtraDataList specialization so far.
class BSTSmartPointerPlayerCharacter
{
public:
    PlayerCharacter& operator*() const { return *pPtr; }
    PlayerCharacter* operator->() const { return pPtr; }

    PlayerCharacter* pPtr;   // 0x00
};

extern BSTSmartPointerPlayerCharacter pPlayer_2;   // the player

// The console log (ConsoleLog.cpp): its instance and the line printer the condition functions report through. Not in include/ yet.
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;   // ConsoleLog::pinstanceS

// The thread's "log this" flag the debug messages test before they print.
extern __declspec(thread) bool Script_m_bSystemOutput;

// src: PC_PDB_2019 0x1404ce320
bool Script::GetCannibalConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.pActionRef == reinterpret_cast<TESObjectREFR*>(&*pPlayer_2))
    {
        afReturnValue = static_cast<float>(pPlayer_2->IsInCannibalAction());
    }

    if (Script_m_bSystemOutput)
    {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Player is in Cannibal action >> %0.2f", static_cast<double>(afReturnValue));
    }

    return true;
}
}   // namespace ns_Script_GetCannibalConditionFunction

// @f4 0x1404ce3b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5097
namespace ns_Script_GetIsClassDefaultConditionFunction {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESForm* AsClass() { return m_formType == 0xd ? this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    TESForm* CalculateClassCharGen();           // the player's default class
};

extern PlayerCharacter* pPlayer_2;  // the player

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsClassDefault, condition function)
bool Cmd_GetIsClassDefault_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESForm* defaultClass = pPlayer_2->CalculateClassCharGen();
    TESForm* cls = apParam1 ? ((TESForm*)apParam1)->AsClass() : 0;
    if (defaultClass == cls)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsClass >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsClassDefaultConditionFunction

// @f4 0x1404ce450  shared/tesforms/gameplay/TESConditionFunctions.cpp:5119
// src: reasoned - clears the output integer and reports success.
bool ClearOutputAndSucceed(const void*, const void*, const void*, unsigned int* output)
{
    *output = 0;
    return true;
}

// @f4 0x1404ce460  shared/tesforms/gameplay/TESConditionFunctions.cpp:5143
namespace ns_Script_GetGhostConditionFunction {
// src: string in the executable ("GetGhost >> %0.2f"): the GetGhost condition function.
// Sets the result to 1 when the subject is an actor that is a ghost, and echoes it when condition output is on.

struct TESForm
{
    char pad00[0x1a];
    uint8_t formType;      // 1a
};


bool Actor_GetGhost(Actor* actor);                        // the actor's ghost test
void ConsoleLog_PrintLine(void* console, const char* format, ...);   // console print
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                              // console
extern __declspec(thread) bool Script_m_bSystemOutput;            // condition output on for this thread

const uint8_t kFormType_ACHR = 0x41;

bool GetGhost(TESForm** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (*arData)
    {
        TESForm* form = *arData;
        Actor* actor = form->formType == kFormType_ACHR ? (Actor*)form : NULL;
        if (actor && Actor_GetGhost(actor))
            *afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetGhost >> %0.2f", *afReturnValue);
    return true;
}
}   // namespace ns_Script_GetGhostConditionFunction

// @f4 0x1404cea30  shared/tesforms/gameplay/TESConditionFunctions.cpp:12872
namespace ns_Script_IsTimeSpanSunriseConditionFunction {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float Calendar_GetHour();              // the current hour of the day
};

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;         // the calendar singleton

bool Calendar_CheckTimeSpan(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanSunrise, condition function)
bool Cmd_IsTimeSpanSunrise_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = Calendar_CheckTimeSpan(0, BSTSingletonSDMBase_pinstanceS_Calendar->Calendar_GetHour()) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsTimeSpanSunrise: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsTimeSpanSunriseConditionFunction

// @f4 0x1404ceab0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12894
namespace ns_Script_IsTimeSpanMorningConditionFunction {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float Calendar_GetHour();              // the current hour of the day
};

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;         // the calendar singleton

bool Calendar_CheckTimeSpan(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanMorning, condition function)
bool Cmd_IsTimeSpanMorning_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = Calendar_CheckTimeSpan(1, BSTSingletonSDMBase_pinstanceS_Calendar->Calendar_GetHour()) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsTimeSpanMorning: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsTimeSpanMorningConditionFunction

// @f4 0x1404ceb30  shared/tesforms/gameplay/TESConditionFunctions.cpp:12916
namespace ns_Script_IsTimeSpanAfternoonConditionFunction {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float Calendar_GetHour();              // the current hour of the day
};

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;         // the calendar singleton

bool Calendar_CheckTimeSpan(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanAfternoon, condition function)
bool Cmd_IsTimeSpanAfternoon_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = Calendar_CheckTimeSpan(2, BSTSingletonSDMBase_pinstanceS_Calendar->Calendar_GetHour()) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsTimeSpanAfternoon: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsTimeSpanAfternoonConditionFunction

// @f4 0x1404cebb0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12938
namespace ns_Script_IsTimeSpanEveningConditionFunction {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float Calendar_GetHour();              // the current hour of the day
};

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;         // the calendar singleton

bool Calendar_CheckTimeSpan(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanEvening, condition function)
bool Cmd_IsTimeSpanEvening_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = Calendar_CheckTimeSpan(3, BSTSingletonSDMBase_pinstanceS_Calendar->Calendar_GetHour()) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsTimeSpanEvening: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsTimeSpanEveningConditionFunction

// @f4 0x1404cec30  shared/tesforms/gameplay/TESConditionFunctions.cpp:12960
namespace ns_Script_IsTimeSpanSunsetConditionFunction {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float Calendar_GetHour();              // the current hour of the day
};

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;         // the calendar singleton

bool Calendar_CheckTimeSpan(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanSunset, condition function)
bool Cmd_IsTimeSpanSunset_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = Calendar_CheckTimeSpan(4, BSTSingletonSDMBase_pinstanceS_Calendar->Calendar_GetHour()) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsTimeSpanSunset: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsTimeSpanSunsetConditionFunction

// @f4 0x1404cecb0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12982
namespace ns_Script_IsTimeSpanNightConditionFunction {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float Calendar_GetHour();              // the current hour of the day
};

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;         // the calendar singleton

bool Calendar_CheckTimeSpan(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanNight, condition function)
bool Cmd_IsTimeSpanNight_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = Calendar_CheckTimeSpan(5, BSTSingletonSDMBase_pinstanceS_Calendar->Calendar_GetHour()) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsTimeSpanNight: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsTimeSpanNightConditionFunction

// @f4 0x1404ced30  shared/tesforms/gameplay/TESConditionFunctions.cpp:13004
namespace ns_Script_IsTimeSpanMidnightConditionFunction {
extern "C" void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" __declspec(thread) uint8_t Script_m_bSystemOutput;

extern "C" float Calendar_GetHour(void* global);
extern "C" bool Calendar_CheckTimeSpan(int32_t index, float time);
extern "C" void ConsoleLog_PrintLine(void* logger, const char* format, ...);

// Reports whether the current time span is midnight.
extern "C" bool Script_IsTimeSpanMidnightConditionFunction(int32_t arData, int32_t apParam1, int32_t apParam2, float* afReturnValue)
{
    float value = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    float result = Calendar_CheckTimeSpan(TIMESPAN_MIDNIGHT, value) ? 1.0f : 0.0f;
    *afReturnValue = result;
    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsTimeSpanMidnight: %0.f", result);
    return true;
}
}   // namespace ns_Script_IsTimeSpanMidnightConditionFunction

// @f4 0x1404cedb0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13026
namespace ns_Script_IsTimeSpanDayAnyConditionFunction {
// stand-in: Calendar (the game time)
class Calendar {
public:
    float Calendar_GetHour();              // the current hour of the day
};

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;         // the calendar singleton

bool Calendar_CheckTimeSpan(uint32_t span, float hour);      // whether an hour lies in a time span (0 sunrise ... 8 any day)

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsTimeSpanAnyDay, condition function)
bool Cmd_IsTimeSpanAnyDay_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = Calendar_CheckTimeSpan(8, BSTSingletonSDMBase_pinstanceS_Calendar->Calendar_GetHour()) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsTimeSpanDayAny: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsTimeSpanDayAnyConditionFunction

// @f4 0x1404cee30  shared/tesforms/gameplay/TESConditionFunctions.cpp:13048
namespace ns_Script_IsTimeSpanNightAnyConditionFunction {
struct GameClock;
struct ScriptLogger;

extern GameClock* BSTSingletonSDMBase_pinstanceS_Calendar;
extern ScriptLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

float Calendar_GetHour(GameClock* clock);
bool Calendar_CheckTimeSpan(uint32_t period, float time);
void ConsoleLog_PrintLine(ScriptLogger* logger, const char* format, ...);

bool Script_IsTimeSpanNightAnyConditionFunction(void*, void*, void*, float* afReturnValue)
{
    const float time = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    const float isNight = Calendar_CheckTimeSpan(TIMESPAN_NIGHT_ANY, time) ? 1.0f : 0.0f;
    *afReturnValue = isNight;
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsTimeSpanNightAny: %0.f", isNight);
    }
    return true;
}
}   // namespace ns_Script_IsTimeSpanNightAnyConditionFunction

// @f4 0x1404ceeb0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5363
// src: RTTI (class key)


// A condition that always evaluates to 0.  src: modding community (Buffout 4 PDB)
bool Script::IsHorseStolenConditionFunction(ConditionCheckParams& params, void* apParam1, void* apParam2, float& result)
{
    result = 0.0f;
    return true;
}

// @f4 0x1404cf2e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5491
namespace ns_Script_GetFriendHitConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type and the extra data are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x100 - 0x1b];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: Actor
class Actor : public TESObjectREFR {
};

uint32_t CountRecentFriendHits(const ExtraDataList* extra);
const char* TESFullName_GetFullName_TESForm(TESObjectREFR* ref);     // the name of a reference for console output

extern TESObjectREFR* pPlayer_2;    // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetFriendHit, condition function)
bool Cmd_GetFriendHit_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    if (actor) {
        const int32_t hits = CountRecentFriendHits(actor->m_extraList);
        afReturnValue = (float)hits;
        if (Script_m_bSystemOutput) {
            TESObjectREFR* player = pPlayer_2;
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s has hit %s %0.2f times", TESFullName_GetFullName_TESForm(player), TESFullName_GetFullName_TESForm(actor), afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetFriendHitConditionFunction

// @f4 0x1404cf520  shared/tesforms/gameplay/TESConditionFunctions.cpp:5203
// src: RTTI (class key)


// A condition that always evaluates to 0.  src: modding community (Buffout 4 PDB)
bool Script::IsActorUsingATorchConditionFunction(ConditionCheckParams& params, void* apParam1, void* apParam2, float& result)
{
    result = 0.0f;
    return true;
}

// @f4 0x1404cf530  shared/tesforms/gameplay/TESConditionFunctions.cpp:5563
namespace ns_Script_GetPCMiscStatConditionFunction {

class Script
{
public:
    static bool GetPCMiscStatConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

struct BSFixedString
{
    const char* text;
};

struct FindStatByCRC
{
    void* vtable;
    BSFixedString key;
    uint32_t statId;
};

extern "C" {

extern char MiscStatManager_FindStatByCRC_vftable[];
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern const char str_Player_misc_stat_value_02f[];
extern const char str_Misc_stat_d_does_not_exist[];
extern char atexit_BSFixedString_QEmptyString_empty;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void BSFixedString_ctor(void* str);
void BSFixedString_ctor_char(void* str, const char* text);
void BSFixedString_dtor(void* str);
void MiscStatManager_VisitStats(void* finder);
bool MiscStatManager_GetValue(void* str, int* value);
void atexit_atonexit(void* object);
void ConsoleLog_PrintLine(void* logger, const char* format, ...);

}

extern "C" __declspec(thread) char Script_m_bSystemOutput;


// src: PC_PDB_2019 0x1404cf530
bool Script::GetPCMiscStatConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    int ival = 0;
    FindStatByCRC crcfinder;
    crcfinder.vtable = MiscStatManager_FindStatByCRC_vftable;
    BSFixedString_ctor(&crcfinder.key);
    crcfinder.statId = (uint32_t)(uintptr_t)apParam1;
    MiscStatManager_VisitStats(&crcfinder);

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    if (crcfinder.key.text != BSFixedString_QEmptyString_empty.text && MiscStatManager_GetValue(&crcfinder.key, &ival)) {
        float result = (float)ival;
        afReturnValue = result;
        if (Script_m_bSystemOutput != 0) {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Player_misc_stat_value_02f, result);
        }
    } else {
        if (Script_m_bSystemOutput != 0)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Misc_stat_d_does_not_exist, (uint32_t)(uintptr_t)apParam1);
    }

    BSFixedString_dtor(&crcfinder.key);
    return true;
}
}   // namespace ns_Script_GetPCMiscStatConditionFunction

// @f4 0x1404cf660  shared/tesforms/gameplay/TESConditionFunctions.cpp:5586
namespace ns_Script_GetPairedAnimationConditionFunction {
// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}

    uint32_t m_handle;                  // 00
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    ObjectRefHandle TESObjectREFR_GetHandle();    // the reference's handle
};

// stand-in: the manager that tracks paired animations
class PairedAnimationManager {
public:
    bool BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(const ObjectRefHandle& handle);  // whether the reference is in a paired animation
};

extern PairedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;      // the paired animation manager

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetPairedAnimation, condition function)
bool Cmd_GetPairedAnimation_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    PairedAnimationManager* manager = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
    afReturnValue = (float)manager->BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(arData.m_actionRef->TESObjectREFR_GetHandle());
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Paired animation = %.02f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetPairedAnimationConditionFunction

// @f4 0x1404cf7d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5634
namespace ns_Script_GetIdleDoneOnceConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: GetIdleDoneOnce, condition function)
bool Cmd_GetIdleDoneOnce_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess && actor->m_currentProcess->GetIdleDoneOnce())
            afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_GetIdleDoneOnceConditionFunction

// @f4 0x1404cf830  shared/tesforms/gameplay/TESConditionFunctions.cpp:5651
namespace ns_Script_GetNoRumorsConditionFunction {
// Condition function: sets the result to 1.0 when the subject is an actor that passes a test.

class TESFileArray;
struct TESForm
{
    void* vtable;
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct ConditionCheckParams
{
    TESForm* subject;
};

bool Actor_HasNoRumors(TESForm* actor);

bool Script_GetNoRumorsConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *(unsigned int*)afReturnValue = 0;
    TESForm* subject = arData.subject;
    if (subject)
    {
        TESForm* actor = subject->formType == 0x41 ? subject : 0;
        if (actor && Actor_HasNoRumors(actor))
            *afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_GetNoRumorsConditionFunction

// @f4 0x1404cf880  shared/tesforms/gameplay/TESConditionFunctions.cpp:5683
namespace ns_Script_IsActorRidingMountConditionFunction {
// Condition function: sets the result to 1.0 when the subject is an actor that passes a test.

class TESFileArray;
struct TESForm
{
    void* vtable;
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct ConditionCheckParams
{
    TESForm* subject;
};

bool Actor_IsSeatedOnMount(TESForm* actor);

bool Script_IsActorRidingMountConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *(unsigned int*)afReturnValue = 0;
    TESForm* subject = arData.subject;
    if (subject)
    {
        TESForm* actor = subject->formType == 0x41 ? subject : 0;
        if (actor && Actor_IsSeatedOnMount(actor))
            *afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_IsActorRidingMountConditionFunction

// @f4 0x1404cf8d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5706
namespace ns_Script_IsActorBeingRiddenConditionFunction {
// Condition function: sets the result to 1.0 when the subject is an actor that passes a test.

class TESFileArray;
struct TESForm
{
    void* vtable;
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct ConditionCheckParams
{
    TESForm* subject;
};

bool Actor_IsBeingRidden(TESForm* actor);

bool Script_IsActorBeingRiddenConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *(unsigned int*)afReturnValue = 0;
    TESForm* subject = arData.subject;
    if (subject)
    {
        TESForm* actor = subject->formType == 0x41 ? subject : 0;
        if (actor && Actor_IsBeingRidden(actor))
            *afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_IsActorBeingRiddenConditionFunction

// @f4 0x1404cf920  shared/tesforms/gameplay/TESConditionFunctions.cpp:5726
namespace ns_Script_IsInDangerousWaterConditionFunction {


class Actor;

// stand-in: TESObjectREFR (only the form type and the cell are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xb8 - 0x1b];
    TESObjectCELL* m_parentCell;        // b8
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsInWater() const { return ((m_flags2d0 >> 18) & 1) != 0; }

    uint8_t padc0[0x2d0 - 0xc0];
    uint32_t m_flags2d0;                // 2d0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInDangerousWater, condition function)
bool Cmd_IsInDangerousWater_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && arData.m_actionRef->AsActor()) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->IsInWater() && actor->m_parentCell && actor->m_parentCell->GetWaterType()
                && actor->m_parentCell->GetWaterType()->GetDangerous()) {
            afReturnValue = 1.0f;
        }
    }
    return true;
}
}   // namespace ns_Script_IsInDangerousWaterConditionFunction

// @f4 0x1404cf9c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5766
uint8_t Script_GetIgnoreFriendlyHitsConditionFunction(uint64_t arData, uint64_t apParam1, uint64_t apParam2, uint64_t afReturnValue)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arData);
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    if ((1 & static_cast<uint8_t>((value3 >> 0x14))) == 0) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
    return 1;
}

// @f4 0x1404cf9f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5748
namespace ns_Script_IsPlayersLastRiddenMountConditionFunction {
// Script_IsPlayersLastRiddenMountConditionFunction: condition function: 1.0 when the subject's handle equals the player's
// current target handle, 0.0 otherwise. Always succeeds.

struct ObjectHandle
{
    unsigned int value;
};

class PlayerCharacter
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
    virtual void Unk_32();
    virtual void Unk_33();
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
    virtual void Unk_4C();
    virtual void Unk_4D();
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
    virtual void Unk_70();
    virtual void Unk_71();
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
    virtual void Unk_8B();
    virtual void Unk_8C();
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
    virtual void Unk_A1();
    virtual void Unk_A2();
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
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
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
    virtual void UseSkill();
    virtual void IsAtPoint();
    virtual void IsInFaction();
    virtual void HasPerkEntries();
    virtual void ForEachPerkEntry();
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual void IsPowerAttackCoolingDown();
    virtual void HandleHealthDamage();
    virtual void QSpeakingDone();
    virtual void SetSpeakingDone();
    virtual void CalculateLOSLocation();
    virtual void CreateMovementController();
    virtual void ShouldPivotToFaceCamera();
    virtual void GetSpeakingAnimArchType();
    virtual void KillImpl();
    virtual void DoReparentWeapon();
    virtual void DrinkPotion();
    virtual void CheckCast();
    virtual void CheckTempModifiers();
    virtual void SetLastRiddenMount();
    virtual ObjectHandle* GetTargetHandle(ObjectHandle* a_out);
};

extern PlayerCharacter* pPlayer_2;

struct ConditionSubject;

ObjectHandle* TESObjectREFR_GetHandle(ConditionSubject* a_subject, ObjectHandle* a_out);

bool Script_IsPlayersLastRiddenMountConditionFunction(ConditionSubject** a_subject, void* apParam1, void* apParam2, float& a_result)
{
    float* result = &a_result;
    ConditionSubject** subject = a_subject;
    *result = 0.0f;
    ObjectHandle targetHandle;
    ObjectHandle* target = pPlayer_2->GetTargetHandle(&targetHandle);
    ObjectHandle subjectHandle;
    if (TESObjectREFR_GetHandle(*subject, &subjectHandle)->value == target->value) {
        *result = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_IsPlayersLastRiddenMountConditionFunction

// @f4 0x1404cfa60  shared/tesforms/gameplay/TESConditionFunctions.cpp:5785
namespace ns_Script_IsXboxConditionFunction {



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsXBox, condition function)
bool Cmd_IsXBox_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsXBox >> %1.0f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsXboxConditionFunction

// @f4 0x1404cfac0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5808
namespace ns_Script_IsPS3ConditionFunction {



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPS3, condition function)
bool Cmd_IsPS3_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsPS3 >> %1.0f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsPS3ConditionFunction

// @f4 0x1404cfb20  shared/tesforms/gameplay/TESConditionFunctions.cpp:5826
namespace ns_Script_IsPCConditionFunction {



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsWindowsPC, condition function)
bool Cmd_IsWindowsPC_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsPC >> %1.0f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsPCConditionFunction

// @f4 0x1404cfb80  shared/tesforms/gameplay/TESConditionFunctions.cpp:5862
namespace ns_Script_IsEssentialConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: IsEssential, condition function)
bool Cmd_IsEssential_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef->AsActor()) {
        if (arData.m_actionRef) {
            Actor* actor = arData.m_actionRef->AsActor();
            if (actor && actor->GetEssential(false))
                afReturnValue = 1.0f;
        }
    }
    return true;
}
}   // namespace ns_Script_IsEssentialConditionFunction

// @f4 0x1404cfbe0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5881
struct FormObject {
    char pad[0x1a];
    uint8_t formType;
};

struct FormHolder {
    FormObject* form;
    bool Script_IsActorConditionFunction(void* a, void* b, float* result);
};

bool FormHolder::Script_IsActorConditionFunction(void* a, void* b, float* result)
{
    *result = 0.0f;
    FormObject* f = form;
    FormObject* match = f->formType == 0x41 ? f : 0;
    if (match)
        *result = 1.0f;
    return true;
}

// @f4 0x1404cfc10  shared/tesforms/gameplay/TESConditionFunctions.cpp:5899
namespace ns_Script_IsPlayerMovingIntoNewSpaceConditionFunction {
extern uint64_t pPlayer_2;

uint8_t Script_IsPlayerMovingIntoNewSpaceConditionFunction(uint64_t arData, uint64_t apParam1, uint64_t apParam2, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    const uint64_t value2 = pPlayer_2;
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0xdff);
    if ((value3 & 16) != 0) {
        *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
        return 1;
    }
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value2 + 0xdfc);
    if ((value4 & 8) == 0) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
    return 1;
}
}   // namespace ns_Script_IsPlayerMovingIntoNewSpaceConditionFunction

// @f4 0x1404cfc40  shared/tesforms/gameplay/TESConditionFunctions.cpp:5917
namespace ns_Script_GetTimeDeadConditionFunction {
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;

struct Actor;

struct Object
{
    char pad00[0x1a];
    uint8_t formType;               // 0x1a
    char pad1b[0x300 - 0x1b];
    void* process;                  // 0x300
};

struct ConditionCheckParams
{
    Object* pActionRef;
};

float AIProcess_GetDeathTime(void* process);
float Calendar_GetHoursPassedExact(void* manager);

bool Script_GetTimeDeadConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0;
    if (arData.pActionRef)
    {
        Object* object = arData.pActionRef;
        Object* actor = object->formType == 0x41 ? object : 0;
        if (actor && actor->process)
        {
            float remaining = AIProcess_GetDeathTime(actor->process);
            if (remaining > 0.0f)
                *afReturnValue = Calendar_GetHoursPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar) - remaining;
        }
    }
    return true;
}
}   // namespace ns_Script_GetTimeDeadConditionFunction

// @f4 0x1404cfcc0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5944
namespace ns_Script_GetLastPlayerActionConditionFunction {
// The global settings object.  src: reasoned name
extern "C" void* pPlayer_2;

// Reads the current level.  src: reasoned name
extern "C" int PlayerCharacter_GetRecentAction(void* aSettings);

// Converts the current level to a float.
// src: reasoned name
bool Script_GetLastPlayerActionConditionFunction(void* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    int level = PlayerCharacter_GetRecentAction(pPlayer_2);
    *afReturnValue = (float)level;
    return true;
}
}   // namespace ns_Script_GetLastPlayerActionConditionFunction

// @f4 0x1404cfd00  shared/tesforms/gameplay/TESConditionFunctions.cpp:5958
namespace ns_Script_IsPlayerActionActiveConditionFunction {
struct Condition;
struct ConditionArguments;
struct PlayerCharacter;
struct ScriptLog;

extern PlayerCharacter* pPlayer_2;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool PlayerCharacter_IsActionInList(const PlayerCharacter* player, int32_t action);
void ConsoleLog_PrintLine(ScriptLog* log, const char* format, ...);

bool Script_IsPlayerActionActiveConditionFunction(const Condition*, int32_t apParam1, const ConditionArguments*, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    *afReturnValue = static_cast<float>(PlayerCharacter_IsActionInList(pPlayer_2, apParam1));
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsActionInList >> %0.2f", static_cast<double>(*afReturnValue));
    return true;
}
}   // namespace ns_Script_IsPlayerActionActiveConditionFunction

// @f4 0x1404cfd80  shared/tesforms/gameplay/TESConditionFunctions.cpp:5976
namespace ns_Script_GetTalkingActivatorActorConditionFunction {
struct Form
{
    void* dispatch;
    uint64_t flags;
    uint32_t id;
    uint32_t fileIndex;
    uint16_t revision;
    uint8_t type;
};

struct Reference
{
    uint8_t referenceState[0xe0];
    Form* baseForm;
};

struct ConditionSubject
{
    Reference* reference;
};

const Form* BGSTalkingActivator_GetTempRef(const Form* baseForm);

bool Script_GetTalkingActivatorActorConditionFunction(const ConditionSubject& arData, const Form* apParam1, void*, void* afReturnValue)
{
    const float noMatch = 0.0f;
    memcpy(afReturnValue, &noMatch, sizeof(noMatch));
    Reference* reference = arData.reference;
    if (reference && reference->baseForm->type == 0x1c)
    {
        if (BGSTalkingActivator_GetTempRef(reference->baseForm) == apParam1)
        {
            const float match = 1.0f;
            memcpy(afReturnValue, &match, sizeof(match));
        }
    }
    return true;
}
}   // namespace ns_Script_GetTalkingActivatorActorConditionFunction

// @f4 0x1404cfde0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5999
namespace ns_Script_GetHitLocationConditionFunction {
// stand-in: HitData (what the actor was last hit by)
struct HitData {
    bool IsCritical() const { return (m_flags >> 3) & 1; }

    uint8_t pad00[0xc4];
    uint32_t m_flags;                   // c4
    uint8_t pad0c8[0xd0 - 0xc8];
    int32_t m_location;                 // d0
};
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    HitData* GetLastHitData();           // the data of the last hit the actor took
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: GetHitLocation, condition function)
bool Cmd_GetHitLocation_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = -1.0f;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->GetLastHitData())
            afReturnValue = (float)actor->GetLastHitData()->m_location;
    }
    return true;
}
}   // namespace ns_Script_GetHitLocationConditionFunction

// @f4 0x1404cfe50  shared/tesforms/gameplay/TESConditionFunctions.cpp:6036
namespace ns_Script_IsPC1stPersonConditionFunction {
// stand-in: what a condition function is evaluated on


extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;     // the player camera singleton

// stand-in: the camera state holder checked first
struct CameraStates {
    uint8_t pad00[0x40];
    uint32_t m_count;                   // 40
};

extern CameraStates* BSTSingletonSDMBase_pinstanceS_VATS;

// stand-in: PlayerCharacter (virtuals up to 0x470)
class PlayerCharacter {
public:
    virtual ~PlayerCharacter();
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
    virtual bool Is3rdPersonVisible();               // 470: whether the player is in third person
};

extern PlayerCharacter* pPlayer_2;  // the player


// src: string in the executable (console command table: IsPC1stPerson, condition function)
bool Cmd_IsPC1stPerson_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (BSTSingletonSDMBase_pinstanceS_VATS->m_count) {
        afReturnValue = BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetVATSReturnsTo1stPerson() ? 1.0f : 0.0f;
        return true;
    }
    if (!pPlayer_2->Is3rdPersonVisible())
        afReturnValue = 1.0f;
    return true;
}
}   // namespace ns_Script_IsPC1stPersonConditionFunction

// @f4 0x1404cfed0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6052
struct GameSettings {
    char pad[0xb0];
    uint8_t enabled;
};

extern GameSettings* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;

bool Script_IsCameraUnderWaterConditionFunction(void* a, void* b, void* c, float* out)
{
    *out = 0.0f;
    if (BSTSingletonSDMBase_pinstanceS_TESWaterSystem->enabled)
        *out = 1.0f;
    return true;
}

// @f4 0x1404cff00  shared/tesforms/gameplay/TESConditionFunctions.cpp:6066
namespace ns_Script_GetCauseofDeathConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t TESObjectREFR_GetCauseofDeath();            // how the actor died
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetCauseofDeath, condition function)
bool Cmd_GetCauseofDeath_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = -1.0f;
    if (arData.m_actionRef->AsActor()) {
        if (arData.m_actionRef) {
            Actor* actor = arData.m_actionRef->AsActor();
            if (actor)
                afReturnValue = (float)actor->TESObjectREFR_GetCauseofDeath();
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Cause of death is >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetCauseofDeathConditionFunction

// @f4 0x1404cffa0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6084
namespace ns_Script_IsLimbGoneConditionFunction {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct Actor : Form {};
bool TESObjectREFR_GetDismembered(const Actor* actor, uint32_t flagIndex);

bool Script_IsLimbGoneConditionFunction(const Form* const* arData, uint32_t apParam1, const void*, float* afReturnValue)
{
    memset(afReturnValue, 0, sizeof(*afReturnValue));
    if (const Form* form = *arData)
    {
        const Actor* actor = form->type == 0x41 ? static_cast<const Actor*>(form) : 0;
        if (actor && TESObjectREFR_GetDismembered(static_cast<const Actor*>(form), apParam1))
            *afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_IsLimbGoneConditionFunction

// @f4 0x1404cfff0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6106
namespace ns_Script_GetKillingBlowLimbConditionFunction {
// Stand-in for the object whose +0x00 field points at a limb holder.
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;   // +0x00: limb-holder pointer
};


struct TagView {
    char reserved[0x1a];
    char code;      // +0x1a: same tag, read through a second view
};

// The holder's +0x100 extra-data list is inspected by the callee.  src: GetDismemberedLimbsExtraData
extern "C" int TESObjectREFR_GetLastHitLimb(TESObjectREFR* holder);
// Debug console sink; the format string is passed straight through.
extern "C" void ConsoleLog_PrintLine(void* sink, const char* format, ...);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Thread-local debug verbosity byte; the name records its original TLS offset.  src: disassembly
extern __declspec(thread) char Script_m_bSystemOutput_global;

// Reasoned name from the debug string "Last hit limb is >> %0.0f" (src: a string in the executable).
bool Script_GetKillingBlowLimbConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    // Write the IEEE-754 bit pattern of -1.0f as an integer word.
    *(uint32_t*)afReturnValue = 0xbf800000u;
    TESObjectREFR* p = arData.pActionRef;
    TagView* q = (TagView*)arData.pActionRef;
    if ((p->cFormType == 'A') ? p : nullptr) {
        if (q) {
            if (TESObjectREFR* r = (q->code == 'A') ? p : nullptr) {
                *afReturnValue = (float)TESObjectREFR_GetLastHitLimb(r);
            }
        }
    }
    if (Script_m_bSystemOutput_global) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Last hit limb is >> %0.0f", (double)*afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetKillingBlowLimbConditionFunction

// @f4 0x1404d0090  shared/tesforms/gameplay/TESConditionFunctions.cpp:6126
namespace ns_Script_GetKillerConditionFunction {
class Actor;

// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}
    bool operator==(const ObjectRefHandle& other) const { return m_handle == other.m_handle; }

    uint32_t m_handle;                  // 00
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
    ObjectRefHandle GetHandle();    // the handle of this reference
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    virtual bool IsDead(bool arg);       // whether the actor is dead

    uint8_t pad20[0x384 - 0x20];
    ObjectRefHandle m_killer;           // 384
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsKiller, condition function)
bool Cmd_IsKiller_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    TESObjectREFR* killer = (TESObjectREFR*)apParam1;
    if (actor) {
        if (actor->IsDead(false) && killer) {
            const uint32_t killerHandle = actor->m_killer.m_handle;
            if (killer->GetHandle().m_handle == killerHandle)
                afReturnValue = 1.0f;
        }
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsKiller >> %0.2f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetKillerConditionFunction

// @f4 0x1404d0150  shared/tesforms/gameplay/TESConditionFunctions.cpp:6148
namespace ns_Script_GetKillerObjectConditionFunction {
struct Actor;
struct ActorProcess;
struct Weapon;
struct WeaponInstance;
struct ConditionLogger;

struct ActorVtable
{
    void (*baseMethods[192])();
    bool (*isCombatReady)(Actor* actor, bool allowPending);
};

class TESFileArray;
struct Actor
{
    const ActorVtable* vtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;

    ActorProcess* GetProcess() const
    {
        const size_t processOffset = 0x300;
        return *reinterpret_cast<ActorProcess* const*>(reinterpret_cast<const char*>(this) + processOffset);
    }

    ExtraDataList* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + extraDataOffset);
    }
};

struct ConditionCheckParams
{
    Actor* pActionRef;
};

struct ExtraDismemberedLimbs
{
    void* vtable;
    ExtraDismemberedLimbs* pNext;
    uint8_t extraType;
    uint32_t flags;
    void* cause;
    void* DismemberedLimbs_pBuffer;
    void* projectile;
    void* attackData;
    WeaponInstance* pDeathObject;
};

ExtraDismemberedLimbs* ExtraDataList_GetDismembermentExtra(ExtraDataList* list);
int32_t BGSListForm_GetItemIndex(const Weapon* weapon, const WeaponInstance* instance);
void ConsoleLog_PrintLine(ConditionLogger* logger, const char* format, ...);

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConditionLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool Script_GetKillerObjectConditionFunction(ConditionCheckParams& arData, const Weapon* apParam1, const void* apParam2, float* afReturnValue)
{
    Actor* reference = arData.pActionRef;
    if (reference)
    {
        Actor* actor = reference->formType == 0x41 ? reference : 0;
        if (actor && actor->GetProcess() && actor->vtable->isCombatReady(actor, false) && apParam1)
        {
            WeaponInstance* instance = ExtraDataList_GetDismembermentExtra(actor->GetExtraData())->pDeathObject;
            if (instance && BGSListForm_GetItemIndex(apParam1, instance) >= 0)
            {
                *afReturnValue = 1.0f;
            }
        }
    }

    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsKillerObject >> %0.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetKillerObjectConditionFunction

// @f4 0x1404d0220  shared/tesforms/gameplay/TESConditionFunctions.cpp:6170
extern "C" int TESReactionForm_GetFactionCombatRelation(void* self, void* param);

extern "C" bool Script_GetFactionCombatReactionConditionFunction(void* unused_rcx, void* rdx, void* r8, float* r9)
{
    if (r8 != nullptr && rdx != nullptr) {
        int result = TESReactionForm_GetFactionCombatRelation(reinterpret_cast<uint8_t*>(rdx) + 0x30, r8);
        *r9 = static_cast<float>(result);
    }
    return true;
}

// @f4 0x1404d0260  shared/tesforms/gameplay/TESConditionFunctions.cpp:6205
namespace ns_Script_GetIsMovingConditionFunction {
class TESQuest;
class Actor;
namespace BGSMod { namespace Template {
    class Item;
}}

// src: PC_PDB_2019 0x1404d0260
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    BGSMod::Template::Item* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

extern const NiPoint3 NiPoint3_ZERO;

// src: RTTI. The movement queries are named for the speed and rotation they return.
struct IMovementState
{
    virtual void UnresolvedSlot0();
    virtual void UnresolvedSlot1();
    virtual void UnresolvedSlot2();
    virtual void UnresolvedSlot3();
    virtual void UnresolvedSlot4();
    virtual float DoGetMovementSpeed() const;
    virtual void UnresolvedSlot6();
    virtual void UnresolvedSlot7();
    virtual void UnresolvedSlot8();
    virtual void DoGetMovementRotation(NiPoint3& rotation) const;

    // src: reasoned name for querying the rotation with its default value.
    NiPoint3 GetMovementRotation() const
    {
        NiPoint3 rotation = NiPoint3_ZERO;
        DoGetMovementRotation(rotation);
        return rotation;
    }
};

// src: RTTI. The movement interface is the primary base of ActorState.
class ActorState : public IMovementState
{
};


// src: RTTI. Partial declaration through the movement interface.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 0x1404d0260
class Script : public TESForm
{
public:
    static bool GetIsMovingConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

extern const float real_40a00000;
extern const float real_40490fdb;
extern const float real_c0490fdb;
extern const float real_40c90fdb;
extern const float real_3f490fdb;
extern const float real_4016cbe4;
extern const float real_c016cbe4;

// src: PC_PDB_2019 0x1404d0260
bool Script::GetIsMovingConditionFunction(ConditionCheckParams& arData, void*, void*, float& afReturnValue)
{
    const unsigned char actorFormType = 0x41; // src: modding community, ACHR.
    Actor* actor = 0;
    afReturnValue = 0.0f;

    // Q14: Keep the action reference load after initializing the condition result.
    const uintptr_t actionRefAddress = reinterpret_cast<uintptr_t>(arData.pActionRef);
    TESObjectREFR* actionRef = reinterpret_cast<TESObjectREFR*>(actionRefAddress);
    if (actionRef)
        actor = actionRef->cFormType == actorFormType ? static_cast<Actor*>(actionRef) : actor;
    if (!actor)
        return true;

    const IMovementState& movement = *static_cast<Actor*>(actionRef);
    if (!(movement.DoGetMovementSpeed() >= real_40a00000))
        return true;

    // src: reasoned names for the direction results selected by the rotation angle.
    enum MovingDirection
    {
        movingForward = 1,
        movingBackward = 2,
        movingLeft = 3,
        movingRight = 4
    };

    float movAngle = movement.GetMovementRotation().z;
    if (movAngle > real_40490fdb)
        movAngle = fmodf(movAngle - real_c0490fdb, real_40c90fdb) - real_40490fdb;
    else if (!(movAngle >= real_c0490fdb))
        movAngle = fmodf(movAngle - real_c0490fdb, real_40c90fdb) + real_40490fdb;

    const float absAngle = movAngle < 0.0f ? -movAngle : movAngle;
    if (!(absAngle >= real_3f490fdb))
    {
        afReturnValue = movingForward;
        return true;
    }

    if (movAngle > 0.0f)
    {
        if (movAngle >= real_4016cbe4)
        {
            afReturnValue = movingBackward;
            return true;
        }
        afReturnValue = movingRight;
        return true;
    }
    else if (movAngle > real_c016cbe4)
    {
        afReturnValue = movingLeft;
        return true;
    }

    afReturnValue = movingBackward;
    return true;
}
}   // namespace ns_Script_GetIsMovingConditionFunction

// @f4 0x1404d0450  shared/tesforms/gameplay/TESConditionFunctions.cpp:6276
namespace ns_Script_ExistsConditionFunction {
struct Object;
struct Arg3;

struct Object
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned int u0;
};

unsigned char Script_ExistsConditionFunction(Object* arData, unsigned __int64 apParam1, void*, Arg3* afReturnValue)
{
	unsigned __int64 v0 = arData->u0;
	if (v0)
	{
	if (v0 != apParam1)
	{
	afReturnValue->u0 = 0x3f800000;
	return 1;
	}
	}
	afReturnValue->u0 = 0;
	return 1;
}
}   // namespace ns_Script_ExistsConditionFunction

// @f4 0x1404d0480  shared/tesforms/gameplay/TESConditionFunctions.cpp:6293
// Reasoned: a script condition: 1 when the reference is empty, else 0.
bool Script_DoesNotExistConditionFunction(void* const* reference, void* unk2, void* unk3, float* result)
{
    if (*reference)
        *result = 0.0f;
    else
        *result = 1.0f;
    return true;
}

// @f4 0x1404d04a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6309
namespace ns_Script_GetGroupMemberCountConditionFunction {
struct ActorStats {
    uint8_t unk00[0x30];
    uint32_t level;
};

class TESObjectREFR {
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual void v32();
    virtual void v33();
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
    virtual void v4c();
    virtual void v4d();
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
    virtual void v70();
    virtual void v71();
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
    virtual void v8b();
    virtual void v8c();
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
    virtual void va1();
    virtual void va2();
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
    virtual void vb3();
    virtual void vb4();
    virtual void vb5();
    virtual void vb6();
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
    virtual ActorStats* GetStats();

    uint8_t unk08[0x12];
    uint8_t formType;
};

__forceinline TESObjectREFR* AsActor(TESObjectREFR* ref) {
    return ref->formType == 0x41 ? ref : 0;
}

// Script condition: the subject actor's level.
bool Script_GetGroupMemberCountConditionFunction(TESObjectREFR* const& arData, void* apParam1, void* apParam2, float& afReturnValue) {
    afReturnValue = 0;
    TESObjectREFR* actor = arData ? AsActor(arData) : 0;
    if (actor) {
        ActorStats* stats = actor->GetStats();
        if (stats) {
            afReturnValue = static_cast<float>(stats->level);
        }
    }
    return true;
}
}   // namespace ns_Script_GetGroupMemberCountConditionFunction

// @f4 0x1404d0500  shared/tesforms/gameplay/TESConditionFunctions.cpp:6328
// The object the value is read from.  src: reasoned name
struct SourceObject;

// The part of the vtable this function uses.  src: reasoned name
struct SourceVtable
{
    void* m_pUnused[0x790 / 8];
    void* (*m_pGetValue)(SourceObject* aSelf);
};

struct SourceObject
{
    SourceVtable* m_pVtable;    // +0x00
    char pad08[0x12];           // +0x08
    unsigned char m_ucField1A;  // +0x1A
};

// The object that holds the source.  src: reasoned name
struct ValueOwner
{
    SourceObject* m_pField0;  // +0x00
};

// The record the value is read from.  src: reasoned name
struct ValueRecord
{
    char pad0[0x18];
    unsigned int m_uiField18;  // +0x18
};

// Reads the source's value into the caller's slot when it is the wanted kind.
// src: reasoned name
bool Script_GetGroupTargetCountConditionFunction(ValueOwner* self, void* aArg2, void* aArg3, float* aOut)
{
    *(int*)aOut = 0;

    SourceObject* source = self->m_pField0;
    if (source)
    {
        SourceObject* match = (source->m_ucField1A == 0x41) ? source : NULL;
        if (match)
        {
            ValueRecord* record = (ValueRecord*)match->m_pVtable->m_pGetValue(match);
            if (record)
                *aOut = (float)record->m_uiField18;
        }
    }
    return true;
}

// @f4 0x1404d0560  shared/tesforms/gameplay/TESConditionFunctions.cpp:6346
namespace ns_Script_GetPlantedExplosiveConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: GetPlantedExplosive, condition function)
bool Cmd_GetPlantedExplosive_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess)
            afReturnValue = (float)actor->m_currentProcess->GetPlantedExplosive();
    }
    return true;
}
}   // namespace ns_Script_GetPlantedExplosiveConditionFunction

// @f4 0x1404d05b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6363
namespace ns_Script_GetIsObjectTypeConditionFunction {
// Tag byte read from the object held at +0xe0 of the reference.
struct TESBoundObject {
    char reserved[0x1a];
    uint8_t cFormType;           // +0x1a
};

// The reference's +0xe0 field points at that extra data.
struct TESObjectREFR {
    void* vtbl;             // +0x00
    char pad08[0xd8];
    TESBoundObject* data_pObjectReference;       // +0xe0
};

struct ConditionCheckParams {
    TESObjectREFR* pActionRef;   // +0x00
};

// Object returned by the lookup; its sixth virtual slot yields a form type.
struct IFormFactory {
    virtual void slot0() = 0;
    virtual void Create() = 0;
    virtual void GetFormName() = 0;
    virtual void GetFormID() = 0;
    virtual void GetObjectName() = 0;
    virtual uint32_t formType() = 0;    // vtable + 0x28
};

extern "C" IFormFactory* IFormFactory_GetFormFactory(uint8_t code);
extern "C" void ConsoleLog_PrintLine(void* sink, const char* format, ...);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) char Script_m_bSystemOutput_global;

bool Script_GetIsObjectTypeConditionFunction(ConditionCheckParams& arData, uint64_t apParam1, void* apParam2, float* afReturnValue)
{
    *(uint32_t*)afReturnValue = 0;
    TESObjectREFR* reference = arData.pActionRef;
    if (reference) {
        IFormFactory* info = IFormFactory_GetFormFactory(reference->data_pObjectReference->cFormType);
        if (info && info->formType() == (uint32_t)apParam1) {
            *afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput_global) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetIsObjectType is  >> %0.2f", (double)*afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetIsObjectTypeConditionFunction

// @f4 0x1404d0650  shared/tesforms/gameplay/TESConditionFunctions.cpp:6429
namespace ns_Script_GetFactionRelationConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetFactionRelation, condition function)
bool Cmd_GetFactionRelation_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && arData.m_actionRef->AsActor()) {
        Actor* actor = arData.m_actionRef->AsActor();
        Actor* other = apParam1 ? ((TESObjectREFR*)apParam1)->AsActor() : 0;
        if (actor && other)
            afReturnValue = (float)actor->GetFactionFightReaction(other);
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Faction Relation  >> %u", (uint32_t)afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetFactionRelationConditionFunction

// @f4 0x1404d06f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6451
namespace ns_Script_IsLastPlayedIdleConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsLastIdlePlayed, condition function)
bool Cmd_IsLastIdlePlayed_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            if (actor->m_currentProcess->GetLastIdlePlayed() == apParam1)
                afReturnValue = 1.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("The last idle played was  >> %u", (uint32_t)afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_IsLastPlayedIdleConditionFunction

// @f4 0x1404d0780  shared/tesforms/gameplay/TESConditionFunctions.cpp:6407
namespace ns_Script_HasPerkConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};



// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasPerk, condition function)
bool Cmd_HasPerk_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            const uint32_t rank = actor->GetPerkRank((BGSPerk*)apParam1);
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Perk Rank >> %u", rank);
            if (rank)
                afReturnValue = 1.0f;
        }
    }
    return true;
}
}   // namespace ns_Script_HasPerkConditionFunction

// @f4 0x1404d0810  shared/tesforms/gameplay/TESConditionFunctions.cpp:6473
namespace ns_Script_GetPlayerTeammateConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    bool IsPlayerTeammate() const { return (m_flags2D0 >> 26) & 1; }

    uint8_t pad20[0x2d0 - 0x20];
    uint32_t m_flags2D0;                // 2d0 (bit 26: player teammate)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetPlayerTeammate, condition function)
bool Cmd_GetPlayerTeammate_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            if (actor->IsPlayerTeammate())
                afReturnValue = 1.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Player teammate  >> %d", (int)afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetPlayerTeammateConditionFunction

// @f4 0x1404d0890  shared/tesforms/gameplay/TESConditionFunctions.cpp:6494
namespace ns_Script_GetPlayerTeammateCountConditionFunction {



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// stand-in: the player character (only the teammate count is used here)
struct PlayerCharacter {
    uint8_t pad00[0xcb0];
    uint32_t m_teammateCount;           // cb0
};

extern PlayerCharacter* pPlayer_2;              // the player

// src: string in the executable (console command table: GetPlayerTeammateCount, condition function)
bool Cmd_GetPlayerTeammateCount_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    afReturnValue = (float)pPlayer_2->m_teammateCount;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Player teammate count  >> %d", (int)afReturnValue);
    return true;
}
}   // namespace ns_Script_GetPlayerTeammateCountConditionFunction

// @f4 0x1404d0b40  shared/tesforms/gameplay/TESConditionFunctions.cpp:6703
// Clears the result and returns true.
bool Script_GetConcussedConditionFunction(void* unk1, void* unk2, void* unk3, float* result)
{
    *result = 0.0f;
    return true;
}

// @f4 0x1404d0c90  shared/tesforms/gameplay/TESConditionFunctions.cpp:6018
namespace ns_Script_GetLastHitCriticalConditionFunction {
// stand-in: HitData (what the actor was last hit by)
struct HitData {
    bool IsCritical() const { return (m_flags >> 3) & 1; }

    uint8_t pad00[0xc4];
    uint32_t m_flags;                   // c4
    uint8_t pad0c8[0xd0 - 0xc8];
    int32_t m_location;                 // d0
};
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    HitData* GetLastHitData();           // the data of the last hit the actor took
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: GetLastHitCritical, condition function)
bool Cmd_GetLastHitCritical_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->GetLastHitData())
            afReturnValue = actor->GetLastHitData()->IsCritical() ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace ns_Script_GetLastHitCriticalConditionFunction

// @f4 0x1404d0d10  shared/tesforms/gameplay/TESConditionFunctions.cpp:6789
namespace ns_Script_IsCombatTargetConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsInCombatWithActor(void* target);   // whether a reference is the actor's combat target
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCombatTarget, condition function)
bool Cmd_IsCombatTarget_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && arData.m_actionRef->AsActor()) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->IsInCombatWithActor(apParam1))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsCombatTarget >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsCombatTargetConditionFunction

// @f4 0x1404d0db0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6811
namespace ns_Script_GetVATSRightAreaFreeConditionFunction {
class Actor;

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
public:
    float GetVATSAreaFree(TESObjectREFR* apTarget, float afAngle);
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_ConsoleLog;
}

// Whether condition checks print their results to the console (per thread).
extern __declspec(thread) bool Script_m_bSystemOutput;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool GetVATSRightAreaFreeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d0db0
bool Script::GetVATSRightAreaFreeConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.pActionRef && arData.pActionRef->AsActor()) {
        afReturnValue = static_cast<Actor*>(arData.pActionRef)->GetVATSAreaFree(static_cast<TESObjectREFR*>(apParam1), 1.5707964f);
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog::GetSingleton()->PrintLine("VATSRightAreaFree >> %.2f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetVATSRightAreaFreeConditionFunction

// @f4 0x1404d0e30  shared/tesforms/gameplay/TESConditionFunctions.cpp:6832
namespace ns_Script_GetVATSLeftAreaFreeConditionFunction {
// src: PDB 1.10.155
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
};

extern "C" const char str_VATSLeftAreaFree_2f[];  // "VATSLeftAreaFree >> %.2f"
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;         // ConsoleLog instance  // src: PDB 1.10.155
extern "C" __declspec(thread) char Script_m_bSystemOutput;  // console output enabled  // src: PDB 1.10.155

// Actor::GetVATSAreaFree  // src: PDB 1.10.155
extern "C" float Actor_GetVATSAreaFree(Actor* apActor, TESObjectREFR* apTarget, float aAngle);

// ConsoleLog::PrintLine  // src: PDB 1.10.155
extern "C" void ConsoleLog_PrintLine(void* apLog, const char* fmt, ...);

// Script::GetVATSLeftAreaFreeConditionFunction  // src: PDB 1.10.155
char Script_GetVATSLeftAreaFreeConditionFunction(ConditionCheckParams& arData, TESObjectREFR* apParam1, void* apParam2, float* afReturnValue)
{
    Actor* v4 = nullptr;
    *afReturnValue = 0.0f;

    if (arData.pActionRef != nullptr)
    {
        Actor* pActionRef = reinterpret_cast<Actor*>(arData.pActionRef);
        v4 = (pActionRef->cFormType == 65) ? pActionRef : nullptr;
        if (v4 != nullptr)
            *afReturnValue = Actor_GetVATSAreaFree(pActionRef, apParam1, 4.712389f);
    }

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_VATSLeftAreaFree_2f, (double)*afReturnValue);

    return 1;
}
}   // namespace ns_Script_GetVATSLeftAreaFreeConditionFunction

// @f4 0x1404d0eb0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6874
namespace ns_Script_GetVATSBackRightAreaFreeConditionFunction {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t type;

    bool IsActor() const { return type == 0x41; }
};

struct Actor : Form {};
struct VATSContext;
struct VATSLogger;

extern float DEG_180_TESConditionFunctions;
extern float DEG_45_TESConditionFunctions;
extern VATSLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

float Actor_GetVATSAreaFree(const Actor* actor, const VATSContext* context, float angle);
void ConsoleLog_PrintLine(VATSLogger* logger, const char* format, ...);

bool Script_GetVATSBackRightAreaFreeConditionFunction(const Form* const* arData, const VATSContext* apParam1, const void*, float* afReturnValue)
{
    memset(afReturnValue, 0, sizeof(*afReturnValue));
    const Form* form = *arData;
    if (form)
    {
        const Actor* actor = form->IsActor() ? static_cast<const Actor*>(form) : nullptr;
        if (actor)
        {
            *afReturnValue = Actor_GetVATSAreaFree(static_cast<const Actor*>(form), apParam1, DEG_180_TESConditionFunctions - DEG_45_TESConditionFunctions);
        }
    }

    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "VATSBackRightAreaFree >> %.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetVATSBackRightAreaFreeConditionFunction

// @f4 0x1404d0f40  shared/tesforms/gameplay/TESConditionFunctions.cpp:6894
namespace ns_Script_GetVATSBackLeftAreaFreeConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float Actor_GetVATSAreaFree(TESObjectREFR* target, float angle);    // how free the VATS area at an angle around the target is
};

extern float DEG_180_TESConditionFunctions;             // VATS camera angle offset
extern float DEG_45_TESConditionFunctions;             // VATS back-left camera angle

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSBackLeftAreaFree, condition function)
bool Cmd_GetVATSBackLeftAreaFree_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        if (arData.m_actionRef->AsActor())
            afReturnValue = ((Actor*)arData.m_actionRef)->Actor_GetVATSAreaFree((TESObjectREFR*)apParam1, DEG_180_TESConditionFunctions + DEG_45_TESConditionFunctions);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VATSBackLeftAreaFree >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSBackLeftAreaFreeConditionFunction

// @f4 0x1404d0fd0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6853
namespace ns_Script_GetVATSBackAreaFreeConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float Actor_GetVATSAreaFree(TESObjectREFR* target, float angle);    // how free the VATS area at an angle around the target is
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSBackAreaFree, condition function)
bool Cmd_GetVATSBackAreaFree_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        if (arData.m_actionRef->AsActor())
            afReturnValue = ((Actor*)arData.m_actionRef)->Actor_GetVATSAreaFree((TESObjectREFR*)apParam1, 3.14159265f);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VATSBackAreaFree >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSBackAreaFreeConditionFunction

// @f4 0x1404d1050  shared/tesforms/gameplay/TESConditionFunctions.cpp:6914
namespace ns_Script_GetVATSFrontAreaFreeConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float GetVATSAreaFree(TESObjectREFR* target, float angle);    // how free the VATS area at an angle around the target is
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSFrontAreaFree, condition function)
bool Cmd_GetVATSFrontAreaFree_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        if (arData.m_actionRef->AsActor())
            afReturnValue = ((Actor*)arData.m_actionRef)->GetVATSAreaFree((TESObjectREFR*)apParam1, 0.0f);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VATSFrontAreaFree >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSFrontAreaFreeConditionFunction

// @f4 0x1404d10d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6937
namespace ns_Script_GetVATSRightMinusLeftAreaFreeConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float GetVATSAreaFree(TESObjectREFR* target, float angle);   // the free area beside the target at an angle
};

extern float DEG_90_TESConditionFunctions;             // the VATS angle of the right side
extern float DEG_270_TESConditionFunctions;             // the VATS angle of the left side

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSRightMinusLeftAreaFree, condition function)
bool Cmd_GetVATSRightMinusLeftAreaFree_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    if (actor) {
        TESObjectREFR* target = (TESObjectREFR*)apParam1;
        afReturnValue = actor->GetVATSAreaFree(target, DEG_90_TESConditionFunctions) - actor->GetVATSAreaFree(target, DEG_270_TESConditionFunctions);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VATSRightMinusLeftAreaFree >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSRightMinusLeftAreaFreeConditionFunction

// @f4 0x1404d1190  shared/tesforms/gameplay/TESConditionFunctions.cpp:6956
namespace ns_Script_GetVATSRightTargetVisibleConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float Actor_GetVATSTargetVisible(TESObjectREFR* target, float angle);    // how visible the target is from an angle
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSRightTargetVisible, condition function)
bool Cmd_GetVATSRightTargetVisible_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        if (arData.m_actionRef->AsActor())
            afReturnValue = ((Actor*)arData.m_actionRef)->Actor_GetVATSTargetVisible((TESObjectREFR*)apParam1, 1.57079633f);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VATSRightTargetVisible >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSRightTargetVisibleConditionFunction

// @f4 0x1404d1210  shared/tesforms/gameplay/TESConditionFunctions.cpp:6977
namespace ns_Script_GetVATSLeftTargetVisibleConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float Actor_GetVATSTargetVisible(TESObjectREFR* target, float angle);    // how visible the target is from an angle
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSLeftTargetVisible, condition function)
bool Cmd_GetVATSLeftTargetVisible_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        if (arData.m_actionRef->AsActor())
            afReturnValue = ((Actor*)arData.m_actionRef)->Actor_GetVATSTargetVisible((TESObjectREFR*)apParam1, 4.71238898f);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VATSLeftTargetVisible >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSLeftTargetVisibleConditionFunction

// @f4 0x1404d1290  shared/tesforms/gameplay/TESConditionFunctions.cpp:6998
namespace ns_Script_GetVATSBackTargetVisibleConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float Actor_GetVATSTargetVisible(TESObjectREFR* target, float angle);    // how visible the target is from an angle
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSBackTargetVisible, condition function)
bool Cmd_GetVATSBackTargetVisible_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        if (arData.m_actionRef->AsActor())
            afReturnValue = ((Actor*)arData.m_actionRef)->Actor_GetVATSTargetVisible((TESObjectREFR*)apParam1, 3.14159265f);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VATSBackTargetVisible >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSBackTargetVisibleConditionFunction

// @f4 0x1404d1310  shared/tesforms/gameplay/TESConditionFunctions.cpp:7018
namespace ns_Script_GetVATSBackRightTargetVisibleConditionFunction {
// The degree-to-radian factor used by the cone check.  src: data in the executable
extern "C" float DEG_TO_RAD_TESConditionFunctions;
// The cone limit multiplier.  src: data in the executable
extern "C" float real_41a00000;
// The cone limit base.  src: data in the executable
extern "C" float DEG_180_TESConditionFunctions;
// The log object.  src: data in the executable
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// The log format.  src: string in the executable
extern "C" char str_VATSBackRightTargetVisible_2f[];  // "VATSBackRightTargetVisible >> %.2f"
// The per-thread debug flag at .tls offset 0x830.  src: reasoned name
extern "C" __declspec(thread) char Script_m_bSystemOutput;

// Runs the cone check.  src: reasoned name
extern "C" float Actor_GetVATSTargetVisible(void* aSource, void* aTarget, float aAngle);

// Logs a formatted message.  src: reasoned name
extern "C" void ConsoleLog_PrintLine(void* aLog, const char* aFormat, ...);


// The holder of the source pointer.
// src: reasoned name
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;  // +0x00
};

bool Script_GetVATSBackRightTargetVisibleConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *(int*)afReturnValue = 0;

    TESObjectREFR* source = arData.pActionRef;
    if (source)
    {
        TESObjectREFR* match = (source->cFormType == 0x41) ? source : NULL;
        if (match)
        {
            float limit = DEG_180_TESConditionFunctions - real_41a00000 * DEG_TO_RAD_TESConditionFunctions;
            *afReturnValue = Actor_GetVATSTargetVisible(source, apParam1, limit);
        }
    }

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_VATSBackRightTargetVisible_2f, (double)*afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSBackRightTargetVisibleConditionFunction

// @f4 0x1404d13b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7038
namespace ns_Script_GetVATSBackLeftTargetVisibleConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float Actor_GetVATSTargetVisible(TESObjectREFR* target, float angle);    // how visible the target is from an angle
};

extern float DEG_TO_RAD_TESConditionFunctions;             // degrees to radians
extern float DEG_180_TESConditionFunctions;             // VATS camera angle offset

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSBackLeftTargetVisible, condition function)
bool Cmd_GetVATSBackLeftTargetVisible_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        if (arData.m_actionRef->AsActor())
            afReturnValue = ((Actor*)arData.m_actionRef)->Actor_GetVATSTargetVisible((TESObjectREFR*)apParam1, DEG_TO_RAD_TESConditionFunctions * 20.0f + DEG_180_TESConditionFunctions);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VATSBackLeftTargetVisible >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSBackLeftTargetVisibleConditionFunction

// @f4 0x1404d1440  shared/tesforms/gameplay/TESConditionFunctions.cpp:7058
namespace ns_Script_GetVATSFrontTargetVisibleConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    float Actor_GetVATSTargetVisible(TESObjectREFR* target, float angle);    // how visible the target is from an angle
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSFrontTargetVisible, condition function)
bool Cmd_GetVATSFrontTargetVisible_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        if (arData.m_actionRef->AsActor())
            afReturnValue = ((Actor*)arData.m_actionRef)->Actor_GetVATSTargetVisible((TESObjectREFR*)apParam1, 0.0f);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VATSFrontTargetVisible >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSFrontTargetVisibleConditionFunction

// @f4 0x1404d14c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7078
namespace ns_Script_GetVATSTargetLimbVisibleConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool GetVATSTargetLimbVisible(TESObjectREFR* target);                  // whether a limb of the target is visible in VATS
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVATSTargetLimbVisible, condition function)
bool Cmd_GetVATSTargetLimbVisible_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        if (arData.m_actionRef->AsActor())
            afReturnValue = ((Actor*)arData.m_actionRef)->GetVATSTargetLimbVisible((TESObjectREFR*)apParam1) ? 1.0f : 0.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VATSTargetLimbVisible >> %.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVATSTargetLimbVisibleConditionFunction

// @f4 0x1404d1550  shared/tesforms/gameplay/TESConditionFunctions.cpp:7099
// Clears the result and returns true.
bool Script_GetXPForNextLevelConditionFunction(void* unk1, void* unk2, void* unk3, float* result)
{
    *result = 0.0f;
    return true;
}

// @f4 0x1404d1560  shared/tesforms/gameplay/TESConditionFunctions.cpp:7126
// Clears the result and returns true.
bool Script_GetIgnoreCrimeConditionFunction(void* unk1, void* unk2, void* unk3, float* result)
{
    *result = 0.0f;
    return true;
}

// @f4 0x1404d1570  shared/tesforms/gameplay/TESConditionFunctions.cpp:7157
namespace ns_Script_IsGoreDisabledConditionFunction {
// stand-in: what a condition function is evaluated on

extern bool bDisableAllGore_uValue_str;              // gore is disabled (low violence build)


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsGoreDisabled, condition function)
bool Cmd_IsGoreDisabled_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (bDisableAllGore_uValue_str == true)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsGoreDisabled >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsGoreDisabledConditionFunction

// @f4 0x1404d15e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7177
namespace ns_Script_GetActorsInHighConditionFunction {



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// stand-in: the process lists (only the high-process counts are used here)
struct ProcessLists {
    uint8_t pad00[0x20];
    int32_t m_actorsInHigh;             // 20
    int32_t m_fullyEnabledActorsInHigh; // 24
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;                 // the process lists singleton

// src: string in the executable (console command table: GetActorsInHigh, condition function)
bool Cmd_GetActorsInHigh_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    afReturnValue = (float)BSTSingletonSDMBase_pinstanceS_ProcessLists->m_actorsInHigh;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetActorsInHigh >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetActorsInHighConditionFunction

// @f4 0x1404d1650  shared/tesforms/gameplay/TESConditionFunctions.cpp:7198
namespace ns_Script_GetFullyEnabledActorsInHighConditionFunction {



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// stand-in: the process lists (only the high-process counts are used here)
struct ProcessLists {
    uint8_t pad00[0x20];
    int32_t m_actorsInHigh;             // 20
    int32_t m_fullyEnabledActorsInHigh; // 24
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;                 // the process lists singleton

// src: string in the executable (console command table: GetFullyEnabledActorsInHigh, condition function)
bool Cmd_GetFullyEnabledActorsInHigh_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    afReturnValue = (float)BSTSingletonSDMBase_pinstanceS_ProcessLists->m_fullyEnabledActorsInHigh;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetFullyEnabledActorsInHigh >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetFullyEnabledActorsInHighConditionFunction

// @f4 0x1404d16c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7219
namespace ns_Script_GetActorStaggerDirectionConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActorStaggerDirection, condition function)
bool Cmd_GetActorStaggerDirection_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess)
            afReturnValue = actor->m_currentProcess->GetStaggerDirection();
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetActorStaggerDirection >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetActorStaggerDirectionConditionFunction

// @f4 0x1404d1750  shared/tesforms/gameplay/TESConditionFunctions.cpp:7248
namespace ns_Script_GetActorStaggerMagnitudeConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActorStaggerMagnitude, condition function)
bool Cmd_GetActorStaggerMagnitude_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess)
            afReturnValue = actor->m_currentProcess->GetStaggerMagnitude();
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetActorStaggerMagnitude >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetActorStaggerMagnitudeConditionFunction

// @f4 0x1404d18a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7334
namespace ns_Script_GetInventoryValueConditionFunction {

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInventoryValue, condition function)
bool Cmd_GetInventoryValue_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        float value = (float)arData.m_actionRef->GetInventoryValue();
        afReturnValue = value;
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("GetInventoryValue '%s' >> %0.2f", arData.m_actionRef->GetFormEditorID(), value);
        }
    }
    return true;
}
}   // namespace ns_Script_GetInventoryValueConditionFunction

// @f4 0x1404d1940  shared/tesforms/gameplay/TESConditionFunctions.cpp:7358
namespace ns_Script_HasKeywordConditionFunction {
// Condition function: 1 when the subject reference has the keyword. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; the bases of TESObjectREFR before its keyword interface after
// CommonLibF4 TESObjectREFRs.h.



class BSActiveGraphIfInactiveEvent;
class BGSInventoryListEvent;



class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* data) const;   // slot 01
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase
{
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag

bool Script_HasKeywordConditionFunction(ConditionCheckParams& arData, BGSKeyword* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.actionRef && apParam1 && arData.actionRef->HasKeyword(apParam1, 0))
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("HasKeyword >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_HasKeywordConditionFunction

// @f4 0x1404d19c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7388
namespace ns_Script_HasMagicEffectKeywordConditionFunction {
struct ObjectReference;
struct Keyword;
struct ScriptLogger;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ScriptLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
bool TESObjectREFR_HasEffectKeyword(const ObjectReference* subject, const Keyword* keyword);
void ConsoleLog_PrintLine(ScriptLogger* logger, const char* format, ...);

bool Script_HasMagicEffectKeywordConditionFunction(const ObjectReference* const* arData, const Keyword* apParam1,
                   const void*, float* afReturnValue)
{
    const float defaultResult = 0.0f;
    memcpy(afReturnValue, &defaultResult, sizeof(defaultResult));
    const ObjectReference* reference = *arData;
    if (reference && apParam1 && TESObjectREFR_HasEffectKeyword(reference, apParam1))
        *afReturnValue = 1.0f;

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "HasMagicEffeKeyword >> %0.2f", *afReturnValue);
    return true;
}
}   // namespace ns_Script_HasMagicEffectKeywordConditionFunction

// @f4 0x1404d1a40  shared/tesforms/gameplay/TESConditionFunctions.cpp:11761
namespace ns_Script_IsCommandedActorConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    bool IsCommandedActor() const { return (m_flags43C & 0x10000) != 0; }

    uint8_t pad20[0x43c - 0x20];
    uint32_t m_flags43C;                // 43c (bit 16: commanded)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCommandedActor, condition function)
bool Cmd_IsCommandedActor_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->IsCommandedActor())
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsCommandedActor >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsCommandedActorConditionFunction

// @f4 0x1404d1ac0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7417
namespace ns_Script_WornHasKeywordConditionFunction {
struct ConditionCheckParams;

// stand-in: what the form list visitor captures (the condition and its result)
struct WornHasKeywordCheck {
    ConditionCheckParams* m_params;     // 00
    float* m_result;                    // 08
};

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

void BGSListForm_ForEachInList_lambda_9c3f4dc8(TESForm* list, WornHasKeywordCheck& check);  // checks the keywords of a form list

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    bool WornHasKeyword(TESForm* keyword);   // whether something the reference wears has a keyword
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: WornHasKeyword, condition function)
bool Cmd_WornHasKeyword_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESForm* form = (TESForm*)apParam1;
    if (arData.m_actionRef && form) {
        if (form->m_formType == 0x5e) {
            WornHasKeywordCheck check;
            check.m_params = &arData;
            check.m_result = &afReturnValue;
            BGSListForm_ForEachInList_lambda_9c3f4dc8(form, check);
        } else if (arData.m_actionRef->WornHasKeyword(form)) {
            afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("WornHasKeyword >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_WornHasKeywordConditionFunction

// @f4 0x1404d1b60  shared/tesforms/gameplay/TESConditionFunctions.cpp:7459
namespace ns_Script_HasRefTypeConditionFunction {
// Condition function: 1 when the subject reference has the location reference type. Logs with console output
// on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4, F4SE and the code.

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag
bool TESObjectREFR_HasLocationRefType(TESObjectREFR* reference, BGSLocationRefType* type);

bool Script_HasRefTypeConditionFunction(ConditionCheckParams& arData, BGSLocationRefType* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.actionRef && apParam1 && TESObjectREFR_HasLocationRefType(arData.actionRef, apParam1))
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("HasRefType >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_HasRefTypeConditionFunction

// @f4 0x1404d1be0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7490
namespace ns_Script_LocationHasKeywordConditionFunction {
// Condition function: 1 when the subject's current location has the keyword. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; layouts and bases after CommonLibF4 TESForms.h and
// FormComponents.h.
class TBO_InstanceData;


class TESFullName
{
public:
    virtual ~TESFullName();

    unsigned char unknown008[0x8];
};


class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, const TBO_InstanceData* data) const;   // slot 01
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
};

// src: RTTI (BGSLocation)
class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm
{
};


// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag
BGSLocation* TESObjectREFR_GetCurrentLocation(TESObjectREFR* reference);

bool Script_LocationHasKeywordConditionFunction(ConditionCheckParams& arData, BGSKeyword* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (arData.actionRef)
    {
        BGSLocation* location = TESObjectREFR_GetCurrentLocation(arData.actionRef);
        if (location && apParam1 && location->HasKeyword(apParam1, 0))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("LocationHasKeyword >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_LocationHasKeywordConditionFunction

// @f4 0x1404d1c80  shared/tesforms/gameplay/TESConditionFunctions.cpp:7523
namespace ns_Script_LocationHasRefTypeConditionFunction {
class TESObjectREFR;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
void* TESObjectREFR_GetCurrentLocation(void* form);
bool BGSLocation_HasRefType(void* a, void* b, int c);

bool HasRefType(TESObjectREFR** arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (*arData) {
        void* base = TESObjectREFR_GetCurrentLocation(*arData);
        if (base && apParam1) {
            if (BGSLocation_HasRefType(base, apParam1, 0)) {
                afReturnValue = 1.0f;
            }
        }
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "HasRefType >> %0.2f", (double)afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_LocationHasRefTypeConditionFunction

// @f4 0x1404d1d20  shared/tesforms/gameplay/TESConditionFunctions.cpp:7555
namespace ns_Script_GetCurrentLocationClearedConditionFunction {
// stand-in: BGSLocation
class BGSLocation {
public:
    uint8_t pad00[0x134];
    bool m_cleared;                     // 134
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    BGSLocation* TESObjectREFR_GetCurrentLocation();       // the reference's current location
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetCurrentLocationCleared, condition function)
bool Cmd_GetCurrentLocationCleared_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        BGSLocation* location = arData.m_actionRef->TESObjectREFR_GetCurrentLocation();
        if (location && location->m_cleared)
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetCurrentLocationCleared >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetCurrentLocationClearedConditionFunction

// @f4 0x1404d1da0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7583
namespace ns_Script_IsInSameSpaceConditionFunction {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool TESObjectREFR_Util_ExistInSameSpace(TESObjectREFR* other, bool checkPortals);    // whether two references share a space

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInSameSpace, condition function)
bool Cmd_IsInSameSpace_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1 && arData.m_actionRef && arData.m_actionRef->TESObjectREFR_Util_ExistInSameSpace((TESObjectREFR*)apParam1, true))
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsInSameSpace >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsInSameSpaceConditionFunction

// @f4 0x1404d1e20  shared/tesforms/gameplay/TESConditionFunctions.cpp:7614
namespace ns_Script_LocationAllowsResetConditionFunction {
// stand-in: the encounter zone of a location
struct BGSEncounterZone {
    uint8_t pad00[0x32];
    uint8_t m_flags;                    // 32: 1 never resets
};

// stand-in: BGSLocation
class BGSLocation {
public:
    BGSEncounterZone* GetEncounterZone(bool checkParents);   // the location's encounter zone
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    BGSLocation* TESObjectREFR_GetCurrentLocation();       // the reference's current location
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: LocationAllowsReset, condition function)
bool Cmd_LocationAllowsReset_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        BGSLocation* location = arData.m_actionRef->TESObjectREFR_GetCurrentLocation();
        BGSEncounterZone* zone;
        if (!location || !(zone = location->GetEncounterZone(true)) || !(zone->m_flags & 1))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("LocationAllowsReset >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_LocationAllowsResetConditionFunction

// @f4 0x1404d1eb0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7643
namespace ns_Script_GetInLocationConditionFunction {

// stand-in: BGSLocation
class BGSLocation {
public:
    bool BGSLocation_IsRefAtLocation(TESObjectREFR* ref, bool checkChildren);  // whether this is the reference's editor location
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsEditorLocation, condition function)
bool Cmd_GetIsEditorLocation_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1 && arData.m_actionRef && ((BGSLocation*)apParam1)->BGSLocation_IsRefAtLocation(arData.m_actionRef, true))
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetIsEditorLoc >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetInLocationConditionFunction

// @f4 0x1404d1f30  shared/tesforms/gameplay/TESConditionFunctions.cpp:7674
namespace ns_Script_GetInCurrentLocationConditionFunction {
struct Location;
struct Reference;
struct ConsoleLog;

struct ConditionSubject
{
    Reference* reference;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool BGSLocation_IsRefAtLocation(const Location* location, Reference* reference, uint32_t flags);
void ConsoleLog_PrintLine(ConsoleLog* console, const char* format, ...);

bool Script_GetInCurrentLocationConditionFunction(const ConditionSubject& arData, const Location* apParam1,
                    const void*, float* afReturnValue)
{
    const float outsideLocation = 0.0f;
    memcpy(afReturnValue, &outsideLocation, sizeof(outsideLocation));
    if (apParam1 && arData.reference && BGSLocation_IsRefAtLocation(apParam1, arData.reference, 0))
    {
        *afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetInCurrentLocation >> %0.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetInCurrentLocationConditionFunction

// @f4 0x1404d1fb0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7734
namespace ns_Script_GetInCurrentLocFormListConditionFunction {


// A position in a BSTArray.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(TESForm** item) : item(item) {}
    TESForm**& Get() { return item; }
    TESForm*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        TESForm** first = nullptr;
        if (size) {
            first = static_cast<TESForm**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 BGSListForm
class BGSListForm : public TESForm {
public:
    Unknown_Array ArrayOfForms;
};

// src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_ConsoleLog;
}

// Whether condition checks print their results to the console (per thread).
extern __declspec(thread) bool Script_m_bSystemOutput;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool GetInCurrentLocFormListConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d1fb0
bool Script::GetInCurrentLocFormListConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    BGSListForm* pList = static_cast<BGSListForm*>(apParam1);
    if (pList) {
        TESObjectREFR* pRef = arData.pActionRef;
        if (pRef) {
            float fResult = 0.0f;
            for (auto& pForm : pList->ArrayOfForms) {
                if (pForm->cFormType == 0x6b && static_cast<BGSLocation*>(pForm)->IsRefAtLocation(pRef, false)) {
                    fResult = 1.0f;
                    break;
                }
            }
            afReturnValue = fResult;
        }
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog::GetSingleton()->PrintLine("GetInCurrentLocFormList >> %0.2f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetInCurrentLocFormListConditionFunction

// @f4 0x1404d20a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7838
namespace ns_Script_GetInCurrentLocAliasConditionFunction {
struct ObjectReference;
struct Quest;
struct Location;
struct DebugLog;

struct ConditionCheckParams
{
    ObjectReference* pActionRef;
};

extern __declspec(thread) Quest* Script_pScopeQuest;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern DebugLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

Location* TESQuest_GetAliasedLoc(Quest* quest, uint32_t aliasId);
bool BGSLocation_IsRefAtLocation(Location* location, ObjectReference* reference, bool useEditorLocation);
void ConsoleLog_PrintLine(DebugLog* log, const char* format, ...);

bool Script_GetInCurrentLocAliasConditionFunction(ConditionCheckParams& arData, uint32_t apParam1,
                    const void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (Quest* quest = Script_pScopeQuest)
    {
        Location* location = TESQuest_GetAliasedLoc(quest, apParam1);
        ObjectReference* reference = arData.pActionRef;
        if (reference && location && BGSLocation_IsRefAtLocation(location, reference, false))
            *afReturnValue = 1.0f;
    }

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetInCurrentLocAliasConditionFunction >> %0.2f",
                      static_cast<double>(*afReturnValue));
    return true;
}
}   // namespace ns_Script_GetInCurrentLocAliasConditionFunction

// @f4 0x1404d2150  shared/tesforms/gameplay/TESConditionFunctions.cpp:7767
namespace ns_Script_GetIsAliasRefConditionFunction {
// Script_GetIsAliasRefConditionFunction: GetIsAlias condition. Sets a_result to 1.0 when the subject fills alias
// a_aliasID (passed as a condition parameter) of the quest currently running conditions on this thread, and prints the answer
// when condition results are being shown.

struct RefHandle
{
    RefHandle() : value(0) {}

    unsigned int value;
};

class TESObjectREFR
{
public:
    RefHandle GetHandle();
};

class TESQuest
{
public:
    bool IsAliasedRef(unsigned int a_aliasID, const RefHandle& a_handle);
};


extern __declspec(thread) TESQuest* Script_pScopeQuest;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(ConsoleLog* a_log, const char* a_format, ...);

bool Script_GetIsAliasRefConditionFunction(TESObjectREFR** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    unsigned int aliasID = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(apParam1));
    *afReturnValue = 0.0f;
    if (Script_pScopeQuest && *arData) {
        if (Script_pScopeQuest->IsAliasedRef(aliasID, (*arData)->GetHandle())) {
            *afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetIsAlias >> %0.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetIsAliasRefConditionFunction

// @f4 0x1404d2210  shared/tesforms/gameplay/TESConditionFunctions.cpp:7802
namespace ns_Script_GetInAliasLocConditionFunction {
struct Location;
struct ObjectReference;
struct LocationAliasTable;
struct ConditionLogger;

extern __declspec(thread) LocationAliasTable* Script_pScopeQuest;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConditionLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

Location* TESQuest_GetAliasedLoc(LocationAliasTable* aliases, uint32_t alias);
bool BGSLocation_IsRefAtLocation(Location* location, ObjectReference* reference, bool useEditorLocation);
void ConsoleLog_PrintLine(ConditionLogger* logger, const char* format, ...);

bool Script_GetInAliasLocConditionFunction(ObjectReference* const* arData, uint32_t apParam1, const void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (Script_pScopeQuest)
    {
        Location* location = TESQuest_GetAliasedLoc(Script_pScopeQuest, apParam1);
        if (*arData && location && BGSLocation_IsRefAtLocation(location, *arData, true))
        {
            *afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetIsEditorLocAlias >> %0.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetInAliasLocConditionFunction

// @f4 0x1404d22c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7973
namespace ns_Script_IsInSameLocAsRefConditionFunction {

bool CompareRefFilteredEditorLocations(TESObjectREFR* ref, TESObjectREFR* other);  // whether two references have the same editor location

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasSameEditorLocationAsRef, condition function)
bool Cmd_HasSameEditorLocationAsRef_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (CompareRefFilteredEditorLocations(arData.m_actionRef, (TESObjectREFR*)apParam1))
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("HasSameEditorLocAsRef >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsInSameLocAsRefConditionFunction

// @f4 0x1404d2330  shared/tesforms/gameplay/TESConditionFunctions.cpp:8000
namespace ns_Script_IsInSameLocAsRefAliasConditionFunction {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0();
    virtual unsigned char s1();
};

extern unsigned char str_HasSameEditorLocAsRefAlias_0_2f[];
extern unsigned char BSUntypedPointerHandle_21_5_hNull[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_ConsoleLog[];
extern __declspec(thread) unsigned char Script_m_bSystemOutput[];
extern __declspec(thread) unsigned char Script_pScopeQuest[];
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(__int64, __int64);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(__int64, __int64);
unsigned char CompareRefFilteredEditorLocations(__int64, __int64, __int64);
void TESQuest_GetAliasedRef(__int64, __int64, int);
bool ConsoleLog_PrintLine(__int64, __int64, ...) throw();
__forceinline void Help_1(__int64& v1064, __int64& v_lh3)
{
    v1064 = (__int64)(v_lh3);
}

static __forceinline void Help_2(__int64& t11, __int64& v1064, int& t13, __int64& v_lh3)
{
    t11 = (__int64)((__int64)&*(int*)((char*)(v1064) + 40));
    t13 = (int)_InterlockedIncrement((long*)(t11));
    v1064 = (__int64)(v_lh3);
}

unsigned char Script_IsInSameLocAsRefAliasConditionFunction(__int64 arData, __int64 apParam1, __int64 apParam2, __int64 afReturnValue)
{
    unsigned int v1007;
    __int64 v1008;

    __int64 v1010;
    __int64 v1011;
    int v_lh0;
    __int64 v1012;
    __int64 v1013;

    unsigned int v1029;
    unsigned int v1030;
    __int64 v1032;

    unsigned int v1034;
    __int64 v1048;

    __int64 v_lh3;
    __int64 v1063;
    __int64 v1064;
    __int64 v1066;
    __int64 v1065;

    unsigned int v1067;
    unsigned int interlockedDecrement;
    __int64 v1070;
    __int64 v1084;
    unsigned int v1085;
    unsigned int interlockedDecrement2;
    __int64 v1088;
    __int64 v1102;
    __int64 v1104;
    __int64 v1103;

    unsigned char v1109;
    unsigned int v1118;
    float v1119;
    __int64 v1120;
    __int64 v1121;
    double v1122;
    __int64 v1136;
    unsigned int interlockedDecrement3;
    __int64 v1139;
    unsigned char v1152;
    int hcompref;
    __int64 t11;

    __int64 t15;
    unsigned int t17;
    __int64 t21;

    __int64 t35;
    unsigned int t37;
    *(int*)((char*)((__int64)(afReturnValue))) = (int)((int)0);
    v1007 = (unsigned int)((int)(*(int*)BSUntypedPointerHandle_21_5_hNull));
    v1008 = (__int64)((__int64)(apParam1));
    __int64 v1009;
    v1009 = (__int64)((__int64)(arData));
    {
      __int64 spcompref;
    v1010 = (__int64)((__int64)&spcompref);
    v1011 = (__int64)((__int64)&v_lh0);
    v_lh0 = (int)(v1007);
    v1012 = (__int64)((__int64)(afReturnValue));
    v1013 = (__int64)((__int64)(apParam2));
    spcompref = (__int64)((__int64)0);
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2((__int64)(v1011), (__int64)(v1010));
    v1029 = (unsigned int)((int)2128);
    v1030 = (unsigned int)((int)(-1));
    v1032 = (__int64)((__int64)(*(__int64*)Script_pScopeQuest));
      __int64 v1033;
    if (v1032 != (__int64)0) {
          int t13;
          __int64 v1049;
          unsigned int t23;
        v1033 = (__int64)((__int64)&hcompref);
        v1034 = (unsigned int)((unsigned int)(v1008));
        TESQuest_GetAliasedRef((__int64)(v1032), (__int64)(v1033), (int)((int)(v1034)));
        v1048 = (__int64)((__int64)&v_lh3);
        v1049 = (__int64)((__int64)&hcompref);
        v_lh3 = (__int64)((__int64)0);
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive((__int64)(v1049), (__int64)(v1048));
        v1063 = (__int64)(spcompref);
        v1064 = (__int64)(v_lh3);
        if (v1063 != v1064) {
            v1065 = (__int64)(v1063);
            if (v1064 != (__int64)0) {
                t11 = (__int64)((__int64)&*(int*)((char*)(v1064) + 40));
                t13 = (int)_InterlockedIncrement((long*)(t11));
                v1064 = (__int64)(v_lh3);
            }
            v1063 = (__int64)(v1064);
            spcompref = (__int64)(v1064);
            if (v1065 != (__int64)0) {
                v1066 = (__int64)(v1065 + (__int64)32);
                v1067 = (unsigned int)(v1030);
                t15 = (__int64)((__int64)&*(int*)((char*)(v1066) + 8));
                interlockedDecrement = (int)_InterlockedDecrement((long*)(t15));
                t17 = (unsigned int)(interlockedDecrement & (unsigned int)1023);
                if (t17 == (unsigned int)0) {
                    v1070 = (__int64)(*(__int64*)((char*)(v1066)));
                    ((NiRefObject*)(v1066))->s1();
                }
                Help_1(v1064, v_lh3);
              }
                v1063 = (__int64)(spcompref);

        }
        if (v1064 == (__int64)0) goto LocalL;
        v1084 = (__int64)(v1064 + (__int64)32);
        v1085 = (unsigned int)(v1030);
        t21 = (__int64)((__int64)&*(int*)((char*)(v1084) + 8));
        interlockedDecrement2 = (int)_InterlockedDecrement((long*)(t21));
        t23 = (unsigned int)(interlockedDecrement2 & (unsigned int)1023);
        if (t23 == (unsigned int)0) {
            v1088 = (__int64)(*(__int64*)((char*)(v1084)));
            ((vc1*)(v1084))->s1();
        }
    }
    v1063 = (__int64)(spcompref);
    }
    LocalL:;
    v1102 = (__int64)(*(__int64*)((char*)(v1009)));
    v1103 = (__int64)(v1013);
    v1104 = (__int64)(v1063);
    v1109 = (unsigned char)CompareRefFilteredEditorLocations((__int64)(v1102), (__int64)(v1104), (__int64)(v1103));
    if (v1109 != (unsigned char)0) {
        *(int*)((char*)(v1012)) = (int)((int)1065353216);
    }
    v1118 = (unsigned int)((int)2096);
    if ((unsigned char)(*(unsigned char*)Script_m_bSystemOutput) != (unsigned char)0) {
        v1119 = (float)(*(float*)((char*)(v1012)));
        v1120 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_ConsoleLog));
        v1121 = (__int64)((__int64)str_HasSameEditorLocAsRefAlias_0_2f);
        v1122 = (double)(v1119);
        v1118 = (unsigned char)ConsoleLog_PrintLine((__int64)(v1120), (__int64)(v1121), (double)(v1122));
    }
    if (v1063 != (__int64)0) {
        v1136 = (__int64)(v1063 + (__int64)32);
        t35 = (__int64)((__int64)&*(int*)((char*)(v1136) + 8));
        interlockedDecrement3 = (int)_InterlockedDecrement((long*)(t35));
        t37 = (unsigned int)(interlockedDecrement3 & (unsigned int)1023);
        if (t37 == (unsigned int)0) {
            v1139 = (__int64)(*(__int64*)((char*)(v1136)));
            v1118 = (unsigned char)((vc2*)(v1136))->s1();
        }
    }
    v1152 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1152);
}
}   // namespace ns_Script_IsInSameLocAsRefAliasConditionFunction

// @f4 0x1404d24b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8037
namespace ns_Script_IsInSameCurrLocAsRefConditionFunction {
class TESObjectREFR;

bool CompareRefFilteredCurrentLocations(TESObjectREFR* subject, void* target);

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "IsInSameCurrentLocAsRef >> %0.2f"
bool IsInSameCurrentLocAsRef(TESObjectREFR** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (CompareRefFilteredCurrentLocations(*arData, apParam1))
        *afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsInSameCurrentLocAsRef >> %0.2f", *afReturnValue);
    return true;
}
}   // namespace ns_Script_IsInSameCurrLocAsRefConditionFunction

// @f4 0x1404d2520  shared/tesforms/gameplay/TESConditionFunctions.cpp:8064
namespace ns_Script_IsInSameCurrLocAsRefAliasConditionFunction {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0();
    virtual unsigned char s1();
};

extern unsigned char str_IsInSameCurrentLocAsRefAlias_0_2f[];
extern unsigned char BSUntypedPointerHandle_21_5_hNull[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_ConsoleLog[];
extern __declspec(thread) unsigned char Script_m_bSystemOutput[];
extern __declspec(thread) unsigned char Script_pScopeQuest[];
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(__int64, __int64);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(__int64, __int64);
unsigned char CompareRefFilteredCurrentLocations(__int64, __int64, __int64);
void TESQuest_GetAliasedRef(__int64, __int64, int);
bool ConsoleLog_PrintLine(__int64, __int64, ...) throw();
__forceinline void Help_1(__int64& v1064, __int64& v_lh3)
{
    v1064 = (__int64)(v_lh3);
}

static __forceinline void Help_2(__int64& t11, __int64& v1064, int& t13, __int64& v_lh3)
{
    t11 = (__int64)((__int64)&*(int*)((char*)(v1064) + 40));
    t13 = (int)_InterlockedIncrement((long*)(t11));
    v1064 = (__int64)(v_lh3);
}

unsigned char Script_IsInSameCurrLocAsRefAliasConditionFunction(__int64 arData, __int64 apParam1, __int64 apParam2, __int64 afReturnValue)
{
    unsigned int v1007;
    __int64 v1008;

    __int64 v1010;
    __int64 v1011;
    int v_lh0;
    __int64 v1012;
    __int64 v1013;

    unsigned int v1029;
    unsigned int v1030;
    __int64 v1032;

    unsigned int v1034;
    __int64 v1048;

    __int64 v_lh3;
    __int64 v1063;
    __int64 v1064;
    __int64 v1066;
    __int64 v1065;

    unsigned int v1067;
    unsigned int interlockedDecrement;
    __int64 v1070;
    __int64 v1084;
    unsigned int v1085;
    unsigned int interlockedDecrement2;
    __int64 v1088;
    __int64 v1102;
    __int64 v1104;
    __int64 v1103;

    unsigned char v1109;
    unsigned int v1118;
    float v1119;
    __int64 v1120;
    __int64 v1121;
    double v1122;
    __int64 v1136;
    unsigned int interlockedDecrement3;
    __int64 v1139;
    unsigned char v1152;
    int hcompref;
    __int64 t11;

    __int64 t15;
    unsigned int t17;
    __int64 t21;

    __int64 t35;
    unsigned int t37;
    *(int*)((char*)((__int64)(afReturnValue))) = (int)((int)0);
    v1007 = (unsigned int)((int)(*(int*)BSUntypedPointerHandle_21_5_hNull));
    v1008 = (__int64)((__int64)(apParam1));
    __int64 v1009;
    v1009 = (__int64)((__int64)(arData));
    {
      __int64 spcompref;
    v1010 = (__int64)((__int64)&spcompref);
    v1011 = (__int64)((__int64)&v_lh0);
    v_lh0 = (int)(v1007);
    v1012 = (__int64)((__int64)(afReturnValue));
    v1013 = (__int64)((__int64)(apParam2));
    spcompref = (__int64)((__int64)0);
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2((__int64)(v1011), (__int64)(v1010));
    v1029 = (unsigned int)((int)2128);
    v1030 = (unsigned int)((int)(-1));
    v1032 = (__int64)((__int64)(*(__int64*)Script_pScopeQuest));
      __int64 v1033;
    if (v1032 != (__int64)0) {
          int t13;
          __int64 v1049;
          unsigned int t23;
        v1033 = (__int64)((__int64)&hcompref);
        v1034 = (unsigned int)((unsigned int)(v1008));
        TESQuest_GetAliasedRef((__int64)(v1032), (__int64)(v1033), (int)((int)(v1034)));
        v1048 = (__int64)((__int64)&v_lh3);
        v1049 = (__int64)((__int64)&hcompref);
        v_lh3 = (__int64)((__int64)0);
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive((__int64)(v1049), (__int64)(v1048));
        v1063 = (__int64)(spcompref);
        v1064 = (__int64)(v_lh3);
        if (v1063 != v1064) {
            v1065 = (__int64)(v1063);
            if (v1064 != (__int64)0) {
                t11 = (__int64)((__int64)&*(int*)((char*)(v1064) + 40));
                t13 = (int)_InterlockedIncrement((long*)(t11));
                v1064 = (__int64)(v_lh3);
            }
            v1063 = (__int64)(v1064);
            spcompref = (__int64)(v1064);
            if (v1065 != (__int64)0) {
                v1066 = (__int64)(v1065 + (__int64)32);
                v1067 = (unsigned int)(v1030);
                t15 = (__int64)((__int64)&*(int*)((char*)(v1066) + 8));
                interlockedDecrement = (int)_InterlockedDecrement((long*)(t15));
                t17 = (unsigned int)(interlockedDecrement & (unsigned int)1023);
                if (t17 == (unsigned int)0) {
                    v1070 = (__int64)(*(__int64*)((char*)(v1066)));
                    ((NiRefObject*)(v1066))->s1();
                }
                Help_1(v1064, v_lh3);
              }
                v1063 = (__int64)(spcompref);

        }
        if (v1064 == (__int64)0) goto LocalL;
        v1084 = (__int64)(v1064 + (__int64)32);
        v1085 = (unsigned int)(v1030);
        t21 = (__int64)((__int64)&*(int*)((char*)(v1084) + 8));
        interlockedDecrement2 = (int)_InterlockedDecrement((long*)(t21));
        t23 = (unsigned int)(interlockedDecrement2 & (unsigned int)1023);
        if (t23 == (unsigned int)0) {
            v1088 = (__int64)(*(__int64*)((char*)(v1084)));
            ((vc1*)(v1084))->s1();
        }
    }
    v1063 = (__int64)(spcompref);
    }
    LocalL:;
    v1102 = (__int64)(*(__int64*)((char*)(v1009)));
    v1103 = (__int64)(v1013);
    v1104 = (__int64)(v1063);
    v1109 = (unsigned char)CompareRefFilteredCurrentLocations((__int64)(v1102), (__int64)(v1104), (__int64)(v1103));
    if (v1109 != (unsigned char)0) {
        *(int*)((char*)(v1012)) = (int)((int)1065353216);
    }
    v1118 = (unsigned int)((int)2096);
    if ((unsigned char)(*(unsigned char*)Script_m_bSystemOutput) != (unsigned char)0) {
        v1119 = (float)(*(float*)((char*)(v1012)));
        v1120 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_ConsoleLog));
        v1121 = (__int64)((__int64)str_IsInSameCurrentLocAsRefAlias_0_2f);
        v1122 = (double)(v1119);
        v1118 = (unsigned char)ConsoleLog_PrintLine((__int64)(v1120), (__int64)(v1121), (double)(v1122));
    }
    if (v1063 != (__int64)0) {
        v1136 = (__int64)(v1063 + (__int64)32);
        t35 = (__int64)((__int64)&*(int*)((char*)(v1136) + 8));
        interlockedDecrement3 = (int)_InterlockedDecrement((long*)(t35));
        t37 = (unsigned int)(interlockedDecrement3 & (unsigned int)1023);
        if (t37 == (unsigned int)0) {
            v1139 = (__int64)(*(__int64*)((char*)(v1136)));
            v1118 = (unsigned char)((vc2*)(v1136))->s1();
        }
    }
    v1152 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1152);
}
}   // namespace ns_Script_IsInSameCurrLocAsRefAliasConditionFunction

// @f4 0x1404d26a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8104
namespace ns_Script_LocAliasIsLocationConditionFunction {
struct TESQuest;
struct BGSLocation;

// Console logging enabled for the calling thread.  // src: PDB 1.10.155
extern "C" __declspec(thread) unsigned char Script_m_bSystemOutput;

// The quest whose alias is being resolved on this thread.  // src: PDB 1.10.155
extern "C" __declspec(thread) TESQuest* Script_pScopeQuest;

// The ConsoleLog singleton.  // src: PDB 1.10.155
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

extern const char str_LocAliasIsLocation_0_2f[];  // "LocAliasIsLocation >> %0.2f"

// TESQuest::GetAliasedLoc  // src: PDB 1.10.155
extern BGSLocation* TESQuest_GetAliasedLoc(TESQuest* quest, unsigned int alias);

// ConsoleLog::PrintLine  // src: PDB 1.10.155
extern void ConsoleLog_PrintLine(void* console, const char* format, ...);

// Script::LocAliasIsLocationConditionFunction  // src: PDB 1.10.155
bool LocAliasIsLocationConditionFunction(void* arData, void* apParam1, BGSLocation* apParam2, float* afReturnValue)
{
    BGSLocation* aliasedLoc = nullptr;
    *afReturnValue = 0.0f;
    TESQuest* quest = Script_pScopeQuest;
    if (quest != nullptr)
        aliasedLoc = TESQuest_GetAliasedLoc(quest, (unsigned int)apParam1);
    if (aliasedLoc == apParam2)
        *afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_LocAliasIsLocation_0_2f, static_cast<double>(*afReturnValue));
    return true;
}
}   // namespace ns_Script_LocAliasIsLocationConditionFunction

// @f4 0x1404d2740  shared/tesforms/gameplay/TESConditionFunctions.cpp:8389
namespace ns_Script_IsLinkedToConditionFunction {


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsLinkedTo, condition function)
bool Cmd_IsLinkedTo_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && arData.m_actionRef->GetLinkedRef((BGSKeyword*)apParam2) == apParam1)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsLinkedTo >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsLinkedToConditionFunction

// @f4 0x1404d27d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8420
namespace ns_Script_GetKeywordDataForCurrentLocationConditionFunction {
class BGSKeyword;

// stand-in: BGSLocation
class BGSLocation {
public:
    float BGSLocation_GetKeywordData(BGSKeyword* keyword);   // the value the location keeps for a keyword
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    BGSLocation* GetCurrentLocation();       // the reference's current location
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetKeywordDataForCurrentLocation, condition function)
bool Cmd_GetKeywordDataForCurrentLocation_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        BGSLocation* location = arData.m_actionRef->GetCurrentLocation();
        if (location)
            afReturnValue = location->BGSLocation_GetKeywordData((BGSKeyword*)apParam1);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetKeywordDataForCurrentLocation >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetKeywordDataForCurrentLocationConditionFunction

// @f4 0x1404d2860  shared/tesforms/gameplay/TESConditionFunctions.cpp:8451
namespace ns_Script_GetKeywordDataForLocationConditionFunction {
// Condition function: the location's data value for the keyword. Logs with console output on.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4, F4SE and the code.
class BGSLocation;
class BGSKeyword;


class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag
float BGSLocation_GetKeywordData(BGSLocation* location, BGSKeyword* keyword);

bool Script_GetKeywordDataForLocationConditionFunction(ConditionCheckParams& arData, BGSLocation* apParam1, BGSKeyword* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    if (apParam1)
        afReturnValue = BGSLocation_GetKeywordData(apParam1, apParam2);
    if (Script_m_bSystemOutput)
        ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("GetKeywordDataForLocation >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetKeywordDataForLocationConditionFunction

// @f4 0x1404d28e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8482
namespace ns_Script_GetKeywordDataForLocAliasConditionFunction {
class BGSKeyword;


// stand-in: BGSLocation
class BGSLocation {
public:
    float BGSLocation_GetKeywordData(BGSKeyword* keyword);       // the keyword data value of the location
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* TESQuest_GetAliasedLoc(uint32_t aliasID);   // the location a location alias of the quest holds
};

extern __declspec(thread) TESQuest* Script_pScopeQuest;  // the quest the condition runs for



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetKeywordDataForAlias, condition function)
bool Cmd_GetKeywordDataForAlias_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESQuest* quest = Script_pScopeQuest;
    if (quest) {
        BGSLocation* location = quest->TESQuest_GetAliasedLoc((uint32_t)(uintptr_t)apParam1);
        if (location)
            afReturnValue = location->BGSLocation_GetKeywordData((BGSKeyword*)apParam2);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetKeywordDataForLocAlias >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetKeywordDataForLocAliasConditionFunction

// @f4 0x1404d2980  shared/tesforms/gameplay/TESConditionFunctions.cpp:8145
namespace ns_Script_LocAliasHasKeywordConditionFunction {

// stand-in: BGSKeywordForm (the keyword list component of a form)
class BGSKeywordForm {
public:
    virtual void Unk_00();
    virtual bool HasKeyword(BGSKeyword* keyword, TBO_InstanceData* data) const;
};

// stand-in: BGSLocation
class BGSLocation {
public:
    uint8_t pad00[0x38];
    BGSKeywordForm m_keywordForm;       // 38
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* TESQuest_GetAliasedLoc(uint32_t aliasID);   // the location a location alias of the quest holds
};

extern __declspec(thread) TESQuest* Script_pScopeQuest;  // the quest the condition runs for



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: LocationAliasHasKeyword, condition function)
bool Cmd_LocationAliasHasKeyword_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESQuest* quest = Script_pScopeQuest;
    if (quest) {
        BGSLocation* location = quest->TESQuest_GetAliasedLoc((uint32_t)(uintptr_t)apParam1);
        BGSKeyword* keyword = (BGSKeyword*)apParam2;
        if (location && keyword) {
            if (location->m_keywordForm.HasKeyword(keyword, 0))
                afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("LocAliasHasKeyword >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_LocAliasHasKeywordConditionFunction

// @f4 0x1404d2d10  shared/tesforms/gameplay/TESConditionFunctions.cpp:8257
namespace ns_Script_GetHighestRelationshipRankConditionFunction {
class TESNPC;

// stand-in: BGSRelationship
class BGSRelationship {
public:
    int32_t BGSRelationship_GetRelationshipLevel();            // the relationship level
};

BGSRelationship* TESNPC_GetBestRelationship(TESNPC* npc);        // the highest relationship of an NPC

extern const int32_t BGSRelationship_iNumericValueForRelationShip[];   // relationship level -> script relationship rank

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* Actor_GetActorBase();            // the actor's base NPC
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetHighestRelationshipRank, condition function)
bool Cmd_GetHighestRelationshipRank_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            BGSRelationship* relationship = TESNPC_GetBestRelationship(actor->Actor_GetActorBase());
            if (relationship)
                afReturnValue = (float)BGSRelationship_iNumericValueForRelationShip[relationship->BGSRelationship_GetRelationshipLevel()];
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetHighestRelationshipRank >> %0.2f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetHighestRelationshipRankConditionFunction

// @f4 0x1404d2dc0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8291
namespace ns_Script_GetLowestRelationshipRankConditionFunction {
struct TESForm {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

struct Actor : TESForm {
};

struct ActorBase;
struct RelationshipHolder;

// The value a condition function reports: a float that is cleared through its bits.
union ConditionResult {
    float value;
    uint32_t bits;
};

// What a condition function is run on.
struct ConditionSubject {
    TESForm* reference;
};

ActorBase* Actor_GetActorBase(Actor* actor);
RelationshipHolder* TESNPC_GetWorstRelationship(ActorBase* base);
int32_t BGSRelationship_GetRelationshipLevel(RelationshipHolder* holder);
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

// The value reported for each relationship rank.
extern int32_t BGSRelationship_iNumericValueForRelationShip[];
// Whether the calling thread echoes condition results to the console.
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Condition function: the lowest relationship rank of the subject, when it is an actor (form type 0x41).
// src: STRING "GetLowestRelationshipRank >> %0.2f"
bool GetLowestRelationshipRank(ConditionSubject* arData, void* apParam1, void* apParam2, ConditionResult* afReturnValue)
{
    afReturnValue->bits = 0;
    TESForm* reference = arData->reference;
    if (reference) {
        Actor* actor = reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
        if (actor) {
            RelationshipHolder* holder = TESNPC_GetWorstRelationship(Actor_GetActorBase(actor));
            if (holder) {
                afReturnValue->value = static_cast<float>(BGSRelationship_iNumericValueForRelationShip[BGSRelationship_GetRelationshipLevel(holder)]);
            }
            if (Script_m_bSystemOutput) {
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetLowestRelationshipRank >> %0.2f", afReturnValue->value);
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetLowestRelationshipRankConditionFunction

// @f4 0x1404d2e70  shared/tesforms/gameplay/TESConditionFunctions.cpp:8325
namespace ns_Script_HasFamilyRelationshipAnyConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC (the actor base)
class TESNPC;

bool TESNPC_HasFamilyRelationship(TESNPC* npc);        // whether an actor base has any family relationship

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* Actor_GetActorBase();            // the actor base
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasFamilyRelationshipAny, condition function)
bool Cmd_HasFamilyRelationshipAny_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            if (TESNPC_HasFamilyRelationship(actor->Actor_GetActorBase()))
                afReturnValue = 1.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("HasFamilyRelationshipAny >> %0.2f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_HasFamilyRelationshipAnyConditionFunction

// @f4 0x1404d2f00  shared/tesforms/gameplay/TESConditionFunctions.cpp:8356
namespace ns_Script_HasAssociationTypeAnyConditionFunction {
class TESNPC;
class BGSAssociationType;
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* Actor_GetActorBase();            // the actor's base NPC
};

bool TESNPC_HasAssociationType(TESNPC* npc, BGSAssociationType* type);  // whether an NPC has any relationship of an association type

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasAssociationTypeAny, condition function)
bool Cmd_HasAssociationTypeAny_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        BGSAssociationType* type = (BGSAssociationType*)apParam1;
        if (actor && type) {
            if (TESNPC_HasAssociationType(actor->Actor_GetActorBase(), type))
                afReturnValue = 1.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("HasAssociationTypeAny >> %0.2f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_HasAssociationTypeAnyConditionFunction

// @f4 0x1404d2fa0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8781
namespace ns_Script_GetEventDataConditionFunction {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: the story manager event a condition runs for
class StoryEventData {
public:
    uint32_t BGSStoryEventScriptFunctions_GetEventData(uint32_t function, uint32_t member, void* data);  // the value of an event data member
};

extern __declspec(thread) StoryEventData* Script_pScopeEvent;   // the event the running condition belongs to

void TESParameters_SplitParameter(void* param, uint16_t& function, uint16_t& member);   // unpacks an event data parameter

// src: string in the executable (console command table: GetEventData, condition function)
bool Cmd_GetEventData_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& result)
{
    result = 0;
    uint16_t usparam1 = 0;
    uint16_t member = 0;
    TESParameters_SplitParameter(apParam1, usparam1, member);
    result = (float)Script_pScopeEvent->BGSStoryEventScriptFunctions_GetEventData(usparam1, member, apParam2);
    return true;
}
}   // namespace ns_Script_GetEventDataConditionFunction

// @f4 0x1404d3030  shared/tesforms/gameplay/TESConditionFunctions.cpp:9609
namespace ns_Script_GetEquippedItemTypeConditionFunction {
class Actor;


int16_t BGSEquipType_GetEquipTypeID(TESForm* item);              // the item type a condition reports for a form

// stand-in: TBO_InstanceData (reference counted)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;           // 08
};

// stand-in: BSTSmartPointer<TBO_InstanceData>
struct InstanceDataPointer {
    ~InstanceDataPointer()
    {
        TBO_InstanceData* ptr = m_ptr;
        if (ptr && _InterlockedDecrement(&ptr->m_refCount) == 0)
            delete ptr;
    }

    TBO_InstanceData* m_ptr;
};

// stand-in: BGSObjectInstance (an object and its instance data)
struct BGSObjectInstance {
    TESForm* m_object;                  // 00
    InstanceDataPointer m_instanceData; // 08
};

// stand-in: AIProcess (only the equipped item query is used here)
class AIProcess {
public:
    BGSObjectInstance GetEquippedItem(BGSEquipSlot* slot);  // the item equipped in a slot
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    BGSEquipSlot* GetMagicEquipSlot(uint32_t hand);     // the equip slot of a hand

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetEquippedItemType, condition function)
bool Cmd_GetEquippedItemType_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    const uint32_t hand = (uint32_t)(uintptr_t)apParam1;
    afReturnValue = 0;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    if (!actor || !actor->m_currentProcess)
        return true;
    TESForm* item = actor->m_currentProcess->GetEquippedItem(actor->GetMagicEquipSlot(hand)).m_object;
    afReturnValue = BGSEquipType_GetEquipTypeID(item);
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("%s hand item type >> %d", hand == 0 ? "Left" : "Right", (int)afReturnValue);
    return true;
}
}   // namespace ns_Script_GetEquippedItemTypeConditionFunction

// @f4 0x1404d3130  shared/tesforms/gameplay/TESConditionFunctions.cpp:8862
namespace ns_Script_GetRelationshipRankConditionFunction {
// Condition function: the relationship rank between the subject actor and another reference, read from the rank
// table by the index of their relationship. With console output on, it logs the rank and its name.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned char uint8_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESForm
{
public:
    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

class TESNPC;

class TESObjectREFR : public TESForm
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag
extern int BGSRelationship_iNumericValueForRelationShip[];                            // the rank of each relationship index
extern const char* BGSRelationship_pRelationshipText[];                    // and its name
TESNPC* Actor_GetActorBase(TESObjectREFR* reference);
int BGSRelationship_GetRelationshipLevel_TESNPC(TESNPC* npc, TESNPC* other);

// The reference as an actor, or null when it is none or not an actor (form type 0x41, ACHR).
static inline Actor* AsActor(TESObjectREFR* reference)
{
    if (!reference)
        return 0;
    return reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
}

bool Script_GetRelationshipRankConditionFunction(ConditionCheckParams& arData, TESObjectREFR* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = AsActor(arData.actionRef);
    if (actor)
    {
        TESNPC* npc = Actor_GetActorBase(actor);
        if (apParam1)
        {
            int index = BGSRelationship_GetRelationshipLevel_TESNPC(npc, Actor_GetActorBase(apParam1));
            afReturnValue = static_cast<float>(BGSRelationship_iNumericValueForRelationShip[index]);
            if (Script_m_bSystemOutput)
                ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("Relations Rank Is >> (%.0f) %s", afReturnValue, BGSRelationship_pRelationshipText[index]);
        }
    }
    return true;
}
}   // namespace ns_Script_GetRelationshipRankConditionFunction

// @f4 0x1404d33c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8948
namespace ns_Script_GetIsInSceneConditionFunction {
class Actor;

// stand-in: TESForm
class TESForm {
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
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};


// stand-in: TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    virtual void SetFormEditorID(); virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild();
    virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName();
    virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent();
    virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void vf260(); virtual void vf268(); virtual void IsTalking();
    virtual void ForceEditorLocation(); virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef();
    virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene();          // the scene the reference plays in

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
};

// stand-in: Actor
class Actor : public TESObjectREFR {
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInScene, condition function)
bool Cmd_IsInScene_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef->AsActor();
    if (actor && actor->GetCurrentScene()) {
        afReturnValue = 1.0f;
        if (Script_m_bSystemOutput) {
            BGSScene* scene = actor->GetCurrentScene();
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("Actor %s is in scene %s.", actor->GetFormEditorID(), scene->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_GetIsInSceneConditionFunction

// @f4 0x1404d3480  shared/tesforms/gameplay/TESConditionFunctions.cpp:9150
namespace ns_Script_GetRefTypeDeadCountConditionFunction {
// stand-in: what a condition function is evaluated on




extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetRefTypeDeadCount, condition function)
bool Cmd_GetRefTypeDeadCount_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1 && apParam2) {
        afReturnValue = (float)((BGSLocation*)apParam1)->GetRefTypeFlagValueCount((BGSLocationRefType*)apParam2, SpecialRefMetaData::DEAD, true, 0, true);
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Loc Dead Count >> %.0f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetRefTypeDeadCountConditionFunction

// @f4 0x1404d3510  shared/tesforms/gameplay/TESConditionFunctions.cpp:9213
namespace ns_Script_GetRefTypeAliveCountConditionFunction {
// stand-in: what a condition function is evaluated on




extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetRefTypeAliveCount, condition function)
bool Cmd_GetRefTypeAliveCount_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1 && apParam2) {
        afReturnValue = (float)((BGSLocation*)apParam1)->GetRefTypeFlagValueCount((BGSLocationRefType*)apParam2, SpecialRefMetaData::DEAD, false, 0, true);
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Loc Alive Count >> %.0f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetRefTypeAliveCountConditionFunction

// @f4 0x1404d35a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9276
namespace ns_Script_GetInContainerConditionFunction {
// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}
    bool operator==(const ObjectRefHandle& other) const { return m_handle == other.m_handle; }

    uint32_t m_handle;                  // 00
};

// stand-in: ExtraDataList
class ExtraDataList {
public:
    ObjectRefHandle GetContainerReferenceHandle();    // the handle of the container the reference is in
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    ObjectRefHandle TESObjectREFR_GetHandle();    // the handle of this reference

    uint8_t pad000[0x100];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInContainer, condition function)
bool Cmd_GetInContainer_Eval(ConditionCheckParams& arData, void* apParam1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    TESObjectREFR* container = (TESObjectREFR*)apParam1;
    if (arData.m_actionRef && container) {
        ExtraDataList* extraList = arData.m_actionRef->m_extraList;
        if (extraList->GetContainerReferenceHandle() == container->TESObjectREFR_GetHandle())
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("In Container >> %.0f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetInContainerConditionFunction

// @f4 0x1404d3650  shared/tesforms/gameplay/TESConditionFunctions.cpp:9304
namespace ns_Script_IsLocationLoadedConditionFunction {


// stand-in: BGSLocation (only the fields used here)
struct BGSLocation {
    uint8_t pad00[0x108];
    volatile int32_t m_loadedCount;    // 108 (changed with interlocked ops)
    uint8_t pad10C[0x134 - 0x10c];
    bool m_cleared;                     // 134
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsLocationLoaded, condition function)
bool Cmd_IsLocationLoaded_Eval(ConditionCheckParams& arData, BGSLocation* apParam1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1) {
        if (apParam1->m_loadedCount > 0)
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Location Loaded >> %.0f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsLocationLoadedConditionFunction

// @f4 0x1404d36c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9333
namespace ns_Script_IsLocAliasLoadedConditionFunction {
// stand-in: what a condition function is evaluated on

// stand-in: BGSLocation
class BGSLocation {
public:
    uint8_t pad00[0x108];
    volatile int32_t m_loadedCount;     // 108
};


// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* GetAliasedLoc(BGSBaseAlias* alias);   // the location a location alias of the quest is filled with
};

extern __declspec(thread) TESQuest* Script_pScopeQuest;  // the quest the running condition belongs to


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsLocationAliasLoaded, condition function)
bool Cmd_IsLocationAliasLoaded_Eval(ConditionCheckParams& arData, void* apParam1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    if (Script_pScopeQuest) {
        BGSLocation* location = Script_pScopeQuest->GetAliasedLoc((BGSBaseAlias*)apParam1);
        if (location) {
            if (location->m_loadedCount > 0)
                afReturnValue = 1.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Location Loaded >> %.0f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_IsLocAliasLoadedConditionFunction

// @f4 0x1404d3750  shared/tesforms/gameplay/TESConditionFunctions.cpp:9370
namespace ns_Script_GetLocationClearedConditionFunction {


// stand-in: BGSLocation (only the fields used here)
struct BGSLocation {
    uint8_t pad00[0x108];
    int32_t m_loadedCount;              // 108
    uint8_t pad10C[0x134 - 0x10c];
    bool m_cleared;                     // 134
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLocationCleared, condition function)
bool Cmd_GetLocationCleared_Eval(ConditionCheckParams& arData, BGSLocation* apParam1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1) {
        if (apParam1->m_cleared)
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Location Cleared >> %.0f", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetLocationClearedConditionFunction

// @f4 0x1404d37c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9399
namespace ns_Script_GetLocAliasClearedConditionFunction {
// stand-in: what a condition function is evaluated on

// stand-in: BGSLocation
class BGSLocation {
public:
    uint8_t pad00[0x134];
    bool m_cleared;                     // 134
};


// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* GetAliasedLoc(BGSBaseAlias* alias);   // the location a location alias of the quest is filled with
};

extern __declspec(thread) TESQuest* Script_pScopeQuest;  // the quest the running condition belongs to


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLocationAliasCleared, condition function)
bool Cmd_GetLocationAliasCleared_Eval(ConditionCheckParams& arData, void* apParam1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    if (Script_pScopeQuest) {
        BGSLocation* location = Script_pScopeQuest->GetAliasedLoc((BGSBaseAlias*)apParam1);
        if (location) {
            if (location->m_cleared)
                afReturnValue = 1.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Location Cleared >> %.0f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetLocAliasClearedConditionFunction

// @f4 0x1404d3850  shared/tesforms/gameplay/TESConditionFunctions.cpp:9176
namespace ns_Script_GetLocAliasRefTypeDeadCountConditionFunction {


// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* GetAliasedLoc(uint32_t aliasID);   // the location a location alias of the quest holds
};

extern __declspec(thread) TESQuest* Script_pScopeQuest;  // the quest the condition runs for



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLocationAliasRefTypeDeadCount, condition function)
bool Cmd_GetLocationAliasRefTypeDeadCount_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESQuest* quest = Script_pScopeQuest;
    if (quest) {
        BGSLocation* location = quest->GetAliasedLoc((uint32_t)(uintptr_t)apParam1);
        BGSLocationRefType* refType = (BGSLocationRefType*)apParam2;
        if (location && refType) {
            afReturnValue = (float)location->GetRefTypeFlagValueCount(refType, SpecialRefMetaData::DEAD, true, 0, true);
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Loc Dead Count >> %.0f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetLocAliasRefTypeDeadCountConditionFunction

// @f4 0x1404d3910  shared/tesforms/gameplay/TESConditionFunctions.cpp:9239
namespace ns_Script_GetLocAliasRefTypeAliveCountConditionFunction {


// stand-in: TESQuest
class TESQuest {
public:
    BGSLocation* GetAliasedLoc(uint32_t aliasID);   // the location a location alias of the quest holds
};

extern __declspec(thread) TESQuest* Script_pScopeQuest;  // the quest the condition runs for



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLocationAliasRefTypeAliveCount, condition function)
bool Cmd_GetLocationAliasRefTypeAliveCount_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESQuest* quest = Script_pScopeQuest;
    if (quest) {
        BGSLocation* location = quest->GetAliasedLoc((uint32_t)(uintptr_t)apParam1);
        BGSLocationRefType* refType = (BGSLocationRefType*)apParam2;
        if (location && refType) {
            afReturnValue = (float)location->GetRefTypeFlagValueCount(refType, SpecialRefMetaData::DEAD, false, 0, true);
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Loc Alive Count >> %.0f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetLocAliasRefTypeAliveCountConditionFunction

// @f4 0x1404d39d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9011
namespace ns_Script_InDialogueWithPlayerConditionFunction {
// Condition function: 1 when the subject is in dialogue with the player. An actor answers from its own state; a
// talking activator is in dialogue when it is the current speaker. With console output on, it logs the answer.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
class TESForm
{
public:
    // GetFormEditorID (src: CommonLibF4 TESForms.h, slot 3A); the slots before it are named by offset.
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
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
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;

    unsigned char unknown008[0x12];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
    unsigned char unknown01B[0x5];
};

class Actor;

class TESObjectREFR : public TESForm
{
public:
    unsigned char InitComponent[0xC0];
    Actor* AsActor();

    TESForm* objectReference;            // data.objectReference (src: CommonLibF4 TESObjectREFRs.h)
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
public:
    bool IsInDialogueWithPlayer() const { return ((flags >> 3) & 1) != 0; }

    unsigned char GetPlayable[0x358];
    uint32_t flags;
};

// The reference as an actor, or null when it is not one (form type 0x41, ACHR).
inline Actor* TESObjectREFR::AsActor() { return formType == 0x41 ? static_cast<Actor*>(this) : 0; }

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

// src: RTTI (MenuTopicManager); its singleton is BSTSingletonSDMBase_pinstanceS_MenuTopicManager (KillSDM of MenuTopicManagerSDM clears it).
class MenuTopicManager
{
public:
    unsigned char unknown000[0x14];
    uint32_t speakerHandle;
};

class ConsoleLog;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ConsoleLog; }   // src: CommonLibF4 Console.h
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern __declspec(thread) bool Script_m_bSystemOutput;          // the thread's console output flag
uint32_t* TESObjectREFR_GetHandle(TESObjectREFR* reference, uint32_t* handle);

bool Script_InDialogueWithPlayerConditionFunction(ConditionCheckParams& data, void* parameter2, void* parameter1, float& afReturnValue)
{
    afReturnValue = 0.0f;
    Actor* actor = data.actionRef->AsActor();
    if (actor)
    {
        if (actor->IsInDialogueWithPlayer())
        {
            afReturnValue = 1.0f;
            if (Script_m_bSystemOutput)
                ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("Actor %s is in dialogue state with player.", actor->GetFormEditorID());
        }
        else if (Script_m_bSystemOutput)
        {
            ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("Actor %s is not in dialogue state with player.",
                          actor->GetFormEditorID());
        }
    }
    else if (data.actionRef->objectReference->formType == 0x1C)
    {
        uint32_t speaker = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->speakerHandle;
        uint32_t handle;
        if (speaker == *TESObjectREFR_GetHandle(data.actionRef, &handle))
        {
            afReturnValue = 1.0f;
            if (Script_m_bSystemOutput)
            {
                ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("Reference %s is in dialogue state with player.",
                              data.actionRef->GetFormEditorID());
            }
        }
        else if (Script_m_bSystemOutput)
        {
            ConsoleLog::GetSingleton()->ConsoleLog_PrintLine("Reference %s is not in dialogue state with player.",
                          data.actionRef->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_InDialogueWithPlayerConditionFunction

// @f4 0x1404d3d20  shared/tesforms/gameplay/TESConditionFunctions.cpp:9083
namespace ns_Script_IsInDialogueCameraConditionFunction {
// stand-in: what a condition function is evaluated on


extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;     // the player camera singleton


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInDialogueCamera, condition function)
bool Cmd_IsInDialogueCamera_Eval(ConditionCheckParams& arData, void* param1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(0xc))
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsInDialogueCamera >> %.0f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsInDialogueCameraConditionFunction

// @f4 0x1404d3da0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9106
namespace ns_Script_UseLeftSideCameraConditionFunction {
// stand-in: what a condition function is evaluated on

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    bool UseLeftSideDialogueCameras();               // whether the player uses the left side camera
};

extern PlayerCharacter* pPlayer_2;  // the player
extern bool bTestLeftSideCameras_uValue_str;              // left side camera forced on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: UseLeftSideCamera, condition function)
bool Cmd_UseLeftSideCamera_Eval(ConditionCheckParams& arData, void* param1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    if (bTestLeftSideCameras_uValue_str || pPlayer_2->UseLeftSideDialogueCameras())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("UseLeftSideCamera >> %.0f", afReturnValue);
    return true;
}
}   // namespace ns_Script_UseLeftSideCameraConditionFunction

// @f4 0x1404d3e20  shared/tesforms/gameplay/TESConditionFunctions.cpp:9126
namespace ns_Script_IsTryingEventCameraConditionFunction {
// The debug-log flag in the module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) unsigned char Script_m_bSystemOutput;

// The log sink.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// The camera state object.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// Reports whether an event camera is being sought.  src: reasoned name
extern "C" bool PlayerCamera_GetDialogueCameraTryEventCam(void* aState);

// Logs a formatted message.  src: reasoned name
extern "C" void ConsoleLog_PrintLine(void* aLog, const char* aFormat, ...);

// Reports whether an event camera is being found or played.
// src: reasoned name
bool Script_IsTryingEventCameraConditionFunction(void* arData, void* a2, void* a3, float* afReturnValue)
{
    *afReturnValue = 0.0f;

    bool trying = PlayerCamera_GetDialogueCameraTryEventCam(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
    if (trying)
    {
        *afReturnValue = 1.0f;
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Trying to find/play an event camera");
    }
    else
    {
        if (Script_m_bSystemOutput)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "NOT trying to find/play an event camera");
    }

    return true;
}
}   // namespace ns_Script_IsTryingEventCameraConditionFunction

// @f4 0x1404d3ea0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8981
namespace ns_Script_GetMovementDirectionConditionFunction {

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};


extern float TWOPI_TESConditionFunctions;                         // two pi

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetMovementDirection, condition function)
bool Cmd_GetMovementDirection_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            if (!actor->GetMoving()) {
                afReturnValue = 0;
            } else {
                float angle = actor->GetDirection();
                const float twoPi = TWOPI_TESConditionFunctions;
                if (twoPi >= 0) {
                    if (angle > twoPi)
                        angle = fmodf(angle, twoPi);
                    else if (!(angle >= 0))
                        angle = fmodf(angle, twoPi) + twoPi;
                }
                const float quadrant = fmodf((angle / twoPi + 0.125f) * 4.0f, 4.0f);
                float whole = (float)(int)quadrant;
                if (!(quadrant - whole >= 0))
                    whole -= 1.0f;
                afReturnValue = whole + 1.0f;
            }
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Movement Direction >> %.2f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetMovementDirectionConditionFunction

// @f4 0x1404d4080  shared/tesforms/gameplay/TESConditionFunctions.cpp:9471
namespace ns_Script_GetFlyingStateConditionFunction {
class Actor;
class TESForm {
public:
  virtual ~TESForm();
  Actor *AsActor() throw();
  char pad08[0x12];
  unsigned char formType;
  char pad1b[5];
};



class Actor : public TESForm, public BSHandleRefObject {
public:
  bool IsOnFlyingMount() const throw();
  bool GetMount(NiPointer<Actor> &arspMount) const throw();

  char pad30[0x130 - 0x30];
  unsigned int nMoveMode : 14;
  unsigned int nFlyState : 3;
};

inline Actor *TESForm::AsActor() throw() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }

struct ConditionCheckParams {
  TESForm *pActionRef;
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

class Script {
public:
  static bool GetFlyingStateConditionFunction(ConditionCheckParams &arData, void *apParam1, void *apParam2, float &afReturnValue);
};

// src: PC_PDB_2019 0x1404d4080
bool Script::GetFlyingStateConditionFunction(ConditionCheckParams &arData, void *, void *, float &afReturnValue) {
  if (arData.pActionRef) {
    Actor *pActor = arData.pActionRef->AsActor();
    if (pActor) {
      NiPointer<Actor> spmount;
      if (pActor->IsOnFlyingMount() && pActor->GetMount(spmount))
        afReturnValue = static_cast<float>(static_cast<int>(spmount->nFlyState));
      else
        afReturnValue = static_cast<float>(static_cast<int>(pActor->nFlyState));
      if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetFlyingState >> %0.2f", afReturnValue);
    } else {
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetFlyingState: Reference is not an actor");
    }
  } else {
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetFlyingState: No reference passed in");
  }
  return true;
}
}   // namespace ns_Script_GetFlyingStateConditionFunction

// @f4 0x1404d46f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8662
namespace ns_Script_IsWardStateConditionFunction {

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsWardState, condition function)
bool Cmd_IsWardState_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    const uint32_t wardState = (uint32_t)(uintptr_t)apParam1;
    if (wardState > 2 || !actor)
        return false;
    afReturnValue = (float)(actor->GetWardState() == wardState);
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsWardState>> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsWardStateConditionFunction

// @f4 0x1404d47a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9757
namespace ns_Script_GetCrimeGoldConditionFunction {
class Actor;
class TESFaction;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESFaction* Actor_GetCrimeTrackingFaction();        // the crime faction of the actor
};

// stand-in: PlayerCharacter
class PlayerCharacter {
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
    virtual void Resurrect(); virtual void PutActorInChairBedQuick(); virtual void PutActorOnMountQuick(); virtual void Update();
    virtual void UpdateNoAI(); virtual void UpdateMotionDrivenState(); virtual void UpdateCharacterControllerSimulationSettings(); virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe(); virtual void ShouldHandleEquipNow(); virtual void SetCrimeGoldValue(); virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual uint32_t GetCrimeGoldValue(TESFaction* faction);  // the crime gold the player owes a faction
};

extern PlayerCharacter* pPlayer_2;  // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetCrimeGold, condition function)
bool Cmd_GetCrimeGold_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        TESFaction* faction = 0;
        if (apParam1)
            faction = (TESFaction*)apParam1;
        if (actor) {
            if (faction) {
                afReturnValue = (float)pPlayer_2->GetCrimeGoldValue(faction);
            } else {
                TESFaction* crimeFaction = actor->Actor_GetCrimeTrackingFaction();
                afReturnValue = (float)pPlayer_2->GetCrimeGoldValue(crimeFaction);
            }
        }
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Actor Crime Gold is %.02f ", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetCrimeGoldConditionFunction

// @f4 0x1404d4860  shared/tesforms/gameplay/TESConditionFunctions.cpp:9874
namespace ns_Script_CanPayCrimeGoldConditionFunction {
struct ConditionValue
{
    float value;
};

class TESFaction;

class Actor : public TESObjectREFR
{
public:
    TESFaction* Actor_GetCrimeTrackingFaction();
};

class PlayerCharacter
{
public:
    virtual void V000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V005();
    virtual void V006();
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
    virtual void V050();
    virtual void V051();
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
    virtual void V076();
    virtual void V077();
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
    virtual void V112();
    virtual void V113();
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
    virtual void V139();
    virtual void V140();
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
    virtual void V161();
    virtual void V162();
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
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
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
    virtual uint32_t GetCrimeGold(TESFaction* faction);

    uint32_t TESObjectREFR_GetGoldAmount();
};

extern PlayerCharacter* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "Can Pay Crime Gold >> %0.2f"
bool CanPayCrimeGold(TESObjectREFR** arData, void* apParam1, void* apParam2, ConditionValue* afReturnValue)
{
    ConditionValue cleared = {0.0f};
    *afReturnValue = cleared;
    TESObjectREFR* ref = *arData;
    if (!ref)
        return true;
    Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
    TESFaction* faction = 0;
    if (apParam1)
        faction = static_cast<TESFaction*>(apParam1);
    if (actor)
    {
        uint32_t gold = pPlayer_2->TESObjectREFR_GetGoldAmount();
        if (!faction)
            faction = actor->Actor_GetCrimeTrackingFaction();
        if (gold >= pPlayer_2->GetCrimeGold(faction))
            afReturnValue->value = 1.0f;
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Can Pay Crime Gold >> %0.2f", afReturnValue->value);
    return true;
}
}   // namespace ns_Script_CanPayCrimeGoldConditionFunction

// @f4 0x1404d4940  shared/tesforms/gameplay/TESConditionFunctions.cpp:9797
namespace ns_Script_GetCrimeGoldViolentConditionFunction {
struct TESForm {
    char header[0x1a];
    uint8_t formType;
};

struct ConditionTarget {
    TESForm* subject;
};

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern TESForm* Actor_GetCrimeTrackingFaction(TESForm* actor);
extern void ConsoleLog_PrintLine(void* console, const char* format, ...);

class PlayerCharacter {
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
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
    virtual void Slot050();
    virtual void Slot051();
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
    virtual void Slot076();
    virtual void Slot077();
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
    virtual void Slot112();
    virtual void Slot113();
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
    virtual void Slot139();
    virtual void Slot140();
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
    virtual void Slot161();
    virtual void Slot162();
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
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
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
    virtual void UseSkill();
    virtual void IsAtPoint();
    virtual void IsInFaction();
    virtual void HasPerkEntries();
    virtual void ForEachPerkEntry();
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual void IsPowerAttackCoolingDown();
    virtual void HandleHealthDamage();
    virtual void QSpeakingDone();
    virtual void SetSpeakingDone();
    virtual void CalculateLOSLocation();
    virtual void CreateMovementController();
    virtual void ShouldPivotToFaceCamera();
    virtual void GetSpeakingAnimArchType();
    virtual void KillImpl();
    virtual void DoReparentWeapon();
    virtual void DrinkPotion();
    virtual void CheckCast();
    virtual void CheckTempModifiers();
    virtual void SetLastRiddenMount();
    virtual void QLastRiddenMount();
    virtual void CalculateCachedOwnerIsUndead();
    virtual void CalculateCachedOwnerIsNPC();
    virtual void SetSneaking();
    virtual void ResetHavokPhysics();
    virtual void ShouldDoCharacterUpdate();
    virtual void GetAnimationCanBeInterpolated();
    virtual void GetResponseString();
    virtual void ModifyMovementData();
    virtual void UpdateCombatControllerSettings();
    virtual void UpdateFadeSettings();
    virtual void ComputeMotionFeedbackSpeedAndDirection();
    virtual void UpdateFeedbackGraphSpeedAndDirection();
    virtual void UpdateActor3DPosition();
    virtual void PrecacheData();
    virtual void WornArmorChanged();
    virtual void ProcessTracking();
    virtual void CreateActorMover();
    virtual void DestroyActorMover();
    virtual void ShouldRespondToActorCollision();
    virtual void CheckClampDamageModifier();
    virtual void ValidateNewPath();
    virtual void InitiateSpectator();
    virtual uint32_t GetViolentCrimeGold(TESForm* faction);
};
extern PlayerCharacter* pPlayer_2;

// src: STRING "Actor violent Crime Gold is %.02f "
bool GetCrimeGoldViolent(ConditionTarget* arData, TESForm* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0;
    if (arData->subject) {
        TESForm* form = arData->subject;
        TESForm* actor = form->formType == 0x41 ? form : 0;
        TESForm* faction = 0;
        if (apParam1) {
            faction = apParam1;
        }
        if (actor) {
            uint32_t gold;
            if (faction) {
                gold = pPlayer_2->GetViolentCrimeGold(faction);
            } else {
                TESForm* crimeFaction = Actor_GetCrimeTrackingFaction(actor);
                gold = pPlayer_2->GetViolentCrimeGold(crimeFaction);
            }
            *afReturnValue = static_cast<float>(gold);
        }
        if (Script_m_bSystemOutput) {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Actor violent Crime Gold is %.02f ", *afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetCrimeGoldViolentConditionFunction

// @f4 0x1404d4a00  shared/tesforms/gameplay/TESConditionFunctions.cpp:9836
namespace ns_Script_GetCrimeGoldNonViolentConditionFunction {
class Actor;
class TESFaction;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESFaction* Actor_GetCrimeTrackingFaction();        // the crime faction of the actor
};

// stand-in: PlayerCharacter
class PlayerCharacter {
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
    virtual void Resurrect(); virtual void PutActorInChairBedQuick(); virtual void PutActorOnMountQuick(); virtual void Update();
    virtual void UpdateNoAI(); virtual void UpdateMotionDrivenState(); virtual void UpdateCharacterControllerSimulationSettings(); virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe(); virtual void ShouldHandleEquipNow(); virtual void SetCrimeGoldValue(); virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue(); virtual void GetCrimeGoldValue(); virtual void GoToPrison(); virtual void ServePrisonTime();
    virtual void PayFine(); virtual void GetCurrentEyeLevel(); virtual void SetInDialoguewithPlayer(); virtual void GetCannibal();
    virtual void SetCannibal(); virtual void GetVampireFeed(); virtual void SetVampireFeed(); virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage(); virtual void GetEyeHeading(); virtual void GetEyeAngles(); virtual void GetEyeVector();
    virtual void SetRefraction(); virtual void GetAcrobatics(); virtual void Get3DUpdateFlag(); virtual void DropObject();
    virtual void PickUpObject(); virtual void AttachArrow(); virtual void DetachArrow(); virtual void ReloadWeapon();
    virtual void UseAmmo(); virtual void CalculateCachedOwnerIsInCombatantFaction(); virtual void GetCombatGroup(); virtual void SetCombatGroup();
    virtual void CheckValidTarget(); virtual void InitiateDialogue(); virtual void EndDialogue(); virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee(); virtual void InitiateGetUpPackage(); virtual void PutCreatedPackage(); virtual void UpdateAlpha();
    virtual void SetAlpha(); virtual void GetAlpha(); virtual void IsInCombat(); virtual void UpdateCombat();
    virtual void StopCombat(); virtual void GetUsesAttackPercents(); virtual void GetPowerAttackPercent(); virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition(); virtual void SetLifeState(); virtual void HasBeenAttacked(); virtual void SetBeenAttacked();
    virtual void UseSkill(); virtual void IsAtPoint(); virtual void IsInFaction(); virtual void HasPerkEntries();
    virtual void ForEachPerkEntry(); virtual void ApplyPerksFromBase(); virtual void StartPowerAttackCoolDown(); virtual void IsPowerAttackCoolingDown();
    virtual void HandleHealthDamage(); virtual void QSpeakingDone(); virtual void SetSpeakingDone(); virtual void CalculateLOSLocation();
    virtual void CreateMovementController(); virtual void ShouldPivotToFaceCamera(); virtual void GetSpeakingAnimArchType(); virtual void KillImpl();
    virtual void DoReparentWeapon(); virtual void DrinkPotion(); virtual void CheckCast(); virtual void CheckTempModifiers();
    virtual void SetLastRiddenMount(); virtual void QLastRiddenMount(); virtual void CalculateCachedOwnerIsUndead(); virtual void CalculateCachedOwnerIsNPC();
    virtual void SetSneaking(); virtual void ResetHavokPhysics(); virtual void ShouldDoCharacterUpdate(); virtual void GetAnimationCanBeInterpolated();
    virtual void GetResponseString(); virtual void ModifyMovementData(); virtual void UpdateCombatControllerSettings(); virtual void UpdateFadeSettings();
    virtual void ComputeMotionFeedbackSpeedAndDirection(); virtual void UpdateFeedbackGraphSpeedAndDirection(); virtual void UpdateActor3DPosition(); virtual void PrecacheData();
    virtual void WornArmorChanged(); virtual void ProcessTracking(); virtual void CreateActorMover(); virtual void DestroyActorMover();
    virtual void ShouldRespondToActorCollision(); virtual void CheckClampDamageModifier(); virtual void ValidateNewPath(); virtual void InitiateSpectator();
    virtual void GetViolentCrimeGoldValue();
    virtual uint32_t GetNonViolentCrimeGoldValue(TESFaction* faction);  // the crime gold the player owes a faction
};

extern PlayerCharacter* pPlayer_2;  // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetCrimeGoldNonviolent, condition function)
bool Cmd_GetCrimeGoldNonviolent_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        TESFaction* faction = 0;
        if (apParam1)
            faction = (TESFaction*)apParam1;
        if (actor) {
            if (faction) {
                afReturnValue = (float)pPlayer_2->GetNonViolentCrimeGoldValue(faction);
            } else {
                TESFaction* crimeFaction = actor->Actor_GetCrimeTrackingFaction();
                afReturnValue = (float)pPlayer_2->GetNonViolentCrimeGoldValue(crimeFaction);
            }
        }
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Actor non violent Crime Gold is %.02f ", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetCrimeGoldNonViolentConditionFunction

// @f4 0x1404d4ac0  shared/tesforms/gameplay/TESConditionFunctions.cpp:766
namespace ns_Script_GetIsOwnedByConditionFunction {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool IsAnOwner(Actor* actor, bool checkFaction, bool checkCrime);  // whether an actor owns the reference

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsOwnedBy, condition function)
bool Cmd_IsOwnedBy_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* owner = apParam1 ? ((TESObjectREFR*)apParam1)->AsActor() : 0;
    if (arData.m_actionRef && owner && arData.m_actionRef->IsAnOwner(owner, true, true))
        afReturnValue = 1.0f;
    else
        afReturnValue = 0;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsOwnedBy >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetIsOwnedByConditionFunction

// @f4 0x1404d4b60  shared/tesforms/gameplay/TESConditionFunctions.cpp:9912
namespace ns_Script_GetIsNullPackageDataConditionFunction {

struct ConditionSubject
{
    TESObjectREFR* subject;
};

struct PackageData;
struct PackageDataList;
struct PackageDataDispatch
{
    void (*destroy)(PackageData*);
    void (*clear)(PackageData*);
    void (*load)(PackageData*);
    void (*save)(PackageData*);
    void (*copy)(PackageData*);
    bool (*hasData)(PackageData*, const BGSPackageDataValidationContext*);
};

struct PackageData
{
    const PackageDataDispatch* dispatch;
};

class TESQuest;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern __declspec(thread) void* Script_pScopeQuest;
extern __declspec(thread) PackageDataList* Script_pScopePackageDataList;
extern __declspec(thread) TESObjectREFR* Script_pScopeActor;
extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

PackageData* BGSPackageDataList_GetByUID(PackageDataList* data, uint8_t index);
BGSPackageDataValidationContext* BGSPackageDataValidationContext_ctor(BGSPackageDataValidationContext* parameters, TESObjectREFR* subject, void* runtimeState);
void ConsoleLog_PrintLine(Console* console, const char* format, ...);

bool Script_GetIsNullPackageDataConditionFunction(const ConditionSubject* arData, uint8_t apParam1, void*, void* afReturnValue)
{
    const float noResult = 0.0f;
    memcpy(afReturnValue, &noResult, sizeof(noResult));
    TESObjectREFR* subject = Script_pScopeActor;
    if (!subject)
    {
        TESObjectREFR* candidate = arData->subject;
        if (candidate && candidate->cFormType == 0x41)
        {
            subject = candidate;
        }
    }
    if (subject && Script_pScopePackageDataList)
    {
        PackageData* data = BGSPackageDataList_GetByUID(Script_pScopePackageDataList, apParam1);
        if (data)
        {
            BGSPackageDataValidationContext context;
            BGSPackageDataValidationContext_ctor(&context, subject, Script_pScopeQuest);
            if (!data->dispatch->hasData(data, &context))
            {
                const float nullData = 1.0f;
                memcpy(afReturnValue, &nullData, sizeof(nullData));
            }
        }
    }
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsNullPackageData >> %0.2f", *static_cast<const float*>(afReturnValue));
    }
    return true;
}
}   // namespace ns_Script_GetIsNullPackageDataConditionFunction

// @f4 0x1404d4c50  shared/tesforms/gameplay/TESConditionFunctions.cpp:9955
namespace ns_Script_GetNumericPackageDataConditionFunction {

// stand-in: BSFixedString (an interned string, compared by its data pointer)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return m_data == other.m_data; }

    const char* m_data;                 // 00
};

// stand-in: IPackageData (one data slot of a package)
class IPackageData {
public:
    virtual void vf000(); virtual void InitItem(); virtual void Load(); virtual void Copy();
    virtual void Compare(); virtual void Validate(); virtual void RemapInterruptData(); virtual void SaveGame();
    virtual void LoadGame(); virtual void InitLoadGame(); virtual void GetDescription();
    virtual const BSFixedString& GetTypeName() const;
};

// stand-in: the int / float package data (the value follows the base)
class BGSPackageDataNumeric : public IPackageData {
public:
    bool GetBool() const { return (m_flags >> 1) & 1; }

    uint16_t m_flags;                   // 08
    uint8_t pad0a[0x10 - 0x0a];
    union {
        int32_t m_int;                  // 10
        float m_float;                  // 10
    };
};

// stand-in: TESPackage
class TESPackage {
public:
    IPackageData* BGSPackageDataList_GetByUID(uint32_t index);   // the package data in this slot
};

extern const BSFixedString kPackageDataIntTypeName;           // the type name of int package data
extern const BSFixedString kPackageDataFloatTypeName;           // the type name of float package data
extern const BSFixedString kPackageDataBoolTypeName;           // the type name of bool package data
extern __declspec(thread) TESPackage* Script_pScopePackageDataList;    // the package whose conditions are being evaluated



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetNumericPackageData, condition function)
bool Cmd_GetNumericPackageData_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (Script_pScopePackageDataList) {
        BGSPackageDataNumeric* data = (BGSPackageDataNumeric*)Script_pScopePackageDataList->BGSPackageDataList_GetByUID((uint32_t)(uintptr_t)apParam1);
        if (data) {
            const BSFixedString& type = data->GetTypeName();
            if (type == kPackageDataIntTypeName)
                afReturnValue = (float)data->m_int;
            else if (type == kPackageDataFloatTypeName)
                afReturnValue = data->m_float;
            else if (type == kPackageDataBoolTypeName)
                afReturnValue = data->GetBool() ? 1.0f : 0.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetNumericPackageData >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetNumericPackageDataConditionFunction

// @f4 0x1404d4d30  shared/tesforms/gameplay/TESConditionFunctions.cpp:10004
namespace ns_Script_GetWithinPackageLocationConditionFunction {
// src: PDB 1.10.155
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
};

struct TESQuest;            // src: PDB 1.10.155

// src: PDB 1.10.155
struct AIWorldLocationContext {
    TESObjectREFR* rUser;
    const BGSPackageDataList* rPackageData;
    const TESQuest* pQuest;
};

// src: PDB 1.10.155
struct IPackageData {
    virtual void Destroy() {}
    virtual void InitItem() {}
    virtual void Load() {}
    virtual bool Copy(AIWorldLocationContext* aContext, TESObjectREFR* aActionRef) { return false; }
};

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // ConsoleLog instance // src: PDB 1.10.155

extern const char str_GetNumericPackageData_0_2f[];  // "GetNumericPackageData >> %0.2f"

// Thread-local package/action data // src: PDB 1.10.155
extern __declspec(thread) TESObjectREFR* Script_pScopeActor;
extern __declspec(thread) BGSPackageDataList* Script_pScopePackageDataList;
extern __declspec(thread) TESQuest* Script_pScopeQuest;
extern __declspec(thread) char Script_m_bSystemOutput;

// BGSPackageDataList::GetByUID // src: PDB 1.10.155
extern IPackageData* BGSPackageDataList_GetByUID(BGSPackageDataList* aList, void* aUid);

// ConsoleLog::PrintLine // src: PDB 1.10.155
extern void ConsoleLog_PrintLine(void* apLog, const char* fmt, ...);

// Script::GetWithinPackageLocationConditionFunction // src: PDB 1.10.155
char Script_GetWithinPackageLocationConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    TESObjectREFR* actionRef = Script_pScopeActor;

    if (actionRef != nullptr ||
        ((actionRef = arData.pActionRef) != nullptr && actionRef->cFormType == 0x41))
    {
        BGSPackageDataList* packageList = Script_pScopePackageDataList;
        if (packageList != nullptr)
        {
            IPackageData* found = BGSPackageDataList_GetByUID(packageList, apParam1);
            if (found != nullptr)
            {
                TESObjectREFR* pActionRef = arData.pActionRef;
                IPackageData* package = found - 1;
                AIWorldLocationContext locContext;
                locContext.rPackageData = Script_pScopePackageDataList;
                TESQuest* quest = Script_pScopeQuest;
                locContext.rUser = actionRef;
                locContext.pQuest = quest;
                if (package->Copy(&locContext, pActionRef))
                    *afReturnValue = 1.0f;
            }
        }
    }

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetNumericPackageData >> %0.2f", (double)*afReturnValue);
    return 1;
}
}   // namespace ns_Script_GetWithinPackageLocationConditionFunction

// @f4 0x1404d4e30  shared/tesforms/gameplay/TESConditionFunctions.cpp:10054
namespace ns_Script_IsPlayerRadioOnConditionFunction {
// The float the radio flag answers with when it is on.  src: reasoned name
extern "C" float real_3f800000;

// The debug print context and its format text.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" char str_IsPlayerRadioOn_0_2f[];

// The per-thread debug-print switch, at TLS offset 0x830.  src: reasoned name
extern "C" __declspec(thread) uint8_t Script_m_bSystemOutput;

// Reads the radio state.  src: reasoned name
extern "C" bool RadioManager_QPlayerRadioEnabled(void* first, void* second, void* third);

// Writes a debug line.  src: reasoned name
extern "C" void ConsoleLog_PrintLine(void* context, const char* format, ...);

// Stores the player-radio value in the caller's slot.  src: reasoned name
bool Script_IsPlayerRadioOnConditionFunction(void* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    float result;
    if (RadioManager_QPlayerRadioEnabled(arData, apParam1, apParam2))
        result = real_3f800000;
    else
        result = 0.0F;

    *afReturnValue = result;

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_IsPlayerRadioOn_0_2f, result);

    return true;
}
}   // namespace ns_Script_IsPlayerRadioOnConditionFunction

// @f4 0x1404d4f20  shared/tesforms/gameplay/TESConditionFunctions.cpp:10095
namespace ns_Script_GetMovementSpeedConditionFunction {
// Console logging enabled for the calling thread.  // src: PDB 1.10.155
extern "C" __declspec(thread) unsigned char Script_m_bSystemOutput;

// The ConsoleLog singleton.  // src: PDB 1.10.155
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

extern const char str_GetMovementSpeed_0_2f[];  // "GetMovementSpeed >> %0.2f"
extern const char str_GetMovementSpeed_Reference_is_not_an_act[];  // "GetMovementSpeed: Reference is not an actor"
extern const char str_GetMovementSpeed_No_reference_passed_in[];  // "GetMovementSpeed: No reference passed in"

// ConsoleLog::PrintLine  // src: PDB 1.10.155
void ConsoleLog_PrintLine(void* console, const char* format, ...);

// Interface exposing the actor's current movement speed.  // src: PDB 1.10.155
struct MovementSpeedVTable
{
    void* reserved[5];
    float(__fastcall* getSpeed)(void* self, void* param1, void* param2);
};

// src: PDB 1.10.155
struct MovementSpeedSource
{
    MovementSpeedVTable* vtable;
};

// TESObjectREFR layout used here.  // src: PDB 1.10.155
struct ActionReference
{
    unsigned char reserved0[0x1a];
    unsigned char formType;  // cFormType; 0x41 marks an Actor
    unsigned char reserved1[0x10d];
    MovementSpeedSource speedSource;  // +0x128
};

// ConditionCheckParams layout used here.  // src: PDB 1.10.155
struct ConditionCheckParams
{
    ActionReference* actionRef;
};

// Script::GetMovementSpeedConditionFunction  // src: PDB 1.10.155
struct Script
{
    static bool GetMovementSpeedConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue);
};

bool Script::GetMovementSpeedConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    ActionReference* actionRef = arData.actionRef;
    if (actionRef)
    {
        ActionReference* actor = actionRef->formType == 0x41 ? actionRef : nullptr;
        if (actor)
        {
            float speed = actor->speedSource.vtable->getSpeed(&actor->speedSource, apParam1, apParam2);
            *afReturnValue = speed;

            if (Script_m_bSystemOutput)
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_GetMovementSpeed_0_2f, static_cast<double>(speed));

            return true;
        }
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_GetMovementSpeed_Reference_is_not_an_act, apParam2);
    }
    else
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_GetMovementSpeed_No_reference_passed_in, apParam2);
    }
    return true;
}
}   // namespace ns_Script_GetMovementSpeedConditionFunction

// @f4 0x1404d4fc0  shared/tesforms/gameplay/TESConditionFunctions.cpp:10134
namespace ns_Script_GetPathingTargetOffsetConditionFunction {
class Actor;


// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    int32_t GetProcessLevel();            // the process level (0: high)

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetPathingTargetOffset, condition function)
bool Cmd_GetPathingTargetOffset_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            AIProcess* process = actor->m_currentProcess;
            if (actor->GetProcessLevel() == 0) {
                const NiPoint3 offset = process->QPathingDesiredPosition();
                const int32_t axis = (int32_t)(intptr_t)apParam1;
                switch (axis) {
                case 'X':
                    afReturnValue = offset.x;
                    break;
                case 'Y':
                    afReturnValue = offset.y;
                    break;
                case 'Z':
                    afReturnValue = offset.z;
                    break;
                default:
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPathingOffset: Wrong axis value");
                    afReturnValue = 0;
                    break;
                }
                if (Script_m_bSystemOutput)
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPathingOffset: %c >> %0.2f", axis, afReturnValue);
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPathingOffset: actor is not in High Process");
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPathingOffset: Reference is not an actor");
        }
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPathingOffset: No reference passed in");
    }
    return true;
}
}   // namespace ns_Script_GetPathingTargetOffsetConditionFunction

// @f4 0x1404d5120  shared/tesforms/gameplay/TESConditionFunctions.cpp:10200
namespace ns_Script_GetPathingTargetAngleOffsetConditionFunction {
class Actor;


// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    int32_t GetProcessLevel();            // the process level (0: high)

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread
extern float RAD_TO_DEG_TESConditionFunctions;                         // degrees per radian

// src: string in the executable (console command table: GetPathingTargetAngleOffset, condition function)
bool Cmd_GetPathingTargetAngleOffset_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            AIProcess* process = actor->m_currentProcess;
            if (actor->GetProcessLevel() == 0) {
                const NiPoint3& offset = process->QPathingDesiredOrientation();
                const int32_t axis = (int32_t)(intptr_t)apParam1;
                float angle;
                switch (axis) {
                case 'X':
                    angle = RAD_TO_DEG_TESConditionFunctions * offset.x;
                    break;
                case 'Y':
                    angle = RAD_TO_DEG_TESConditionFunctions * offset.y;
                    break;
                case 'Z':
                    angle = RAD_TO_DEG_TESConditionFunctions * offset.z;
                    break;
                default:
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPathingTargetAngleOffset: Wrong axis value");
                    angle = 0.0f;
                    break;
                }
                if (angle > 360.0f)
                    angle = fmodf(angle, 360.0f);
                else if (!(angle >= 0.0f))
                    angle = fmodf(angle, 360.0f) + 360.0f;
                afReturnValue = angle;
                if (Script_m_bSystemOutput)
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPathingTargetAngleOffset: %c >> %0.2f", axis, angle);
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPathingTargetAngleOffset: actor is not in High Process");
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPathingTargetAngleOffset: Reference is not an actor");
        }
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPathingTargetAngleOffset: No reference passed in");
    }
    return true;
}
}   // namespace ns_Script_GetPathingTargetAngleOffsetConditionFunction

// @f4 0x1404d5950  shared/tesforms/gameplay/TESConditionFunctions.cpp:10523
// src: the function's own diagnostics name it "GetPlayerAction".
struct BGSProcess;

struct ActorRef {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    char unk018;
    char unk019;
    char formType;   // 0x1a: 0x41 marks an actor reference
    char unk01b;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    BGSProcess* process;   // 0x300
};

struct ActionArgs {
    ActorRef* reference;   // 0x00
};

extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
int  AIProcess_GetPlayerActionReactionType(BGSProcess* process);
void ConsoleLog_PrintLine(void* log, const char* message);
}

bool GetPlayerAction(ActionArgs* args, void* unusedA, void* unusedB, float* out)
{
    ActorRef* ref = args->reference;
    if (ref) {
        ActorRef* actor = ref->formType == 'A' ? ref : nullptr;
        if (actor) {
            BGSProcess* process = actor->process;
            if (process) {
                *out = (float)AIProcess_GetPlayerActionReactionType(process);
            } else {
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetPlayerAction: actor has no process");
            }
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetPlayerAction: Reference is not an actor");
        }
    } else {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetPlayerAction: No reference passed in");
    }
    return true;
}

// @f4 0x1404d59d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8695
namespace ns_Script_IsDualCastingConditionFunction {
extern "C" bool Actor_GetIsDualCasting(void *form);
extern "C" void ConsoleLog_PrintLine(void *sink, const char *format, ...);
extern "C" void *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" __declspec(thread) char Script_m_bSystemOutput;

// Reports whether the caster's held form is dual casting, and writes the magnitude it casts with. The magnitude is
// zero unless the form is the one kind the dual casting check accepts and that check passes.
bool Script_IsDualCastingConditionFunction(void **arData, void *apParam1, void *apParam2, float *arReturnValue)
{
    *arReturnValue = 0.0f;

    void *dualForm = 0;

    if (*arData != 0) {
        void *form = *arData;
        dualForm = (*(char *)((char *)form + 0x1a) == 'A') ? form : 0;
    }

    float value;
    if (dualForm != 0 && Actor_GetIsDualCasting(dualForm))
        value = 1.0f;
    else
        value = 0.0f;

    *arReturnValue = value;

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsDualCasting>> %0.2f", (double)value);

    return true;
}
}   // namespace ns_Script_IsDualCastingConditionFunction

// @f4 0x1404d5a60  shared/tesforms/gameplay/TESConditionFunctions.cpp:8724
namespace ns_Script_EffectWasDualCastConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool WasDualCast() const { return (m_flags >> 30) & 1; }

    uint8_t pad1b[0x43c - 0x1b];
    uint32_t m_flags;                   // 43c
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: EffectWasDualCast, condition function)
bool Cmd_EffectWasDualCast_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& arReturnValue)
{
    arReturnValue = 0;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    arReturnValue = actor && actor->WasDualCast() ? 1.0f : 0.0f;
    return true;
}
}   // namespace ns_Script_EffectWasDualCastConditionFunction

// @f4 0x1404d5ab0  shared/tesforms/gameplay/TESConditionFunctions.cpp:10564
namespace ns_Script_GetIsCrimeFactionConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

class TESFaction;

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESFaction* Actor_GetCrimeTrackingFaction();        // the actor's crime faction
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsCrimeFaction, condition function)
bool Cmd_GetIsCrimeFaction_Eval(ConditionCheckParams& arData, void* apFaction, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            if (actor->Actor_GetCrimeTrackingFaction() == apFaction)
                afReturnValue = 1.0f;
            if (Script_m_bSystemOutput)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetCrimeFaction results is >> %0.2f", afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetIsCrimeFactionConditionFunction

// @f4 0x1404d5b40  shared/tesforms/gameplay/TESConditionFunctions.cpp:10600
namespace ns_Script_GetDaysInJailConditionFunction {
// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// stand-in: the player character (only the jail sentence is used here)
struct PlayerCharacter {
    uint8_t pad00[0xa30];
    uint32_t m_daysInJail;              // a30
};

extern PlayerCharacter* pPlayer_2;              // the player

// src: string in the executable (console command table: GetDaysInJail, condition function)
bool Cmd_GetDaysInJail_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor)
            afReturnValue = (float)pPlayer_2->m_daysInJail;
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Player will serve %0.2f days in jail", afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetDaysInJailConditionFunction

// @f4 0x1404d5bd0  shared/tesforms/gameplay/TESConditionFunctions.cpp:10627
namespace ns_Script_IsCastingConditionFunction {

struct Actor : Form {};
struct ConditionCheckParams
{
    Form* pActionRef;
};

struct DebugLog;
extern DebugLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

bool Actor_IsCasting(const Actor* actor, const void* castingSource);
void ConsoleLog_PrintLine(DebugLog* log, const char* format, ...);

bool Script_IsCastingConditionFunction(ConditionCheckParams& arData, const void* apParam1, const void* apParam2, float* arReturnValue)
{
    const float defaultState = 0.0f;
    memcpy(arReturnValue, &defaultState, sizeof(defaultState));
    Form* form = arData.pActionRef;
    const uint8_t actorFormType = 0x41;
    Actor* actor = form ? (form->formType == actorFormType ? static_cast<Actor*>(form) : 0) : 0;
    const float castingState = actor && Actor_IsCasting(actor, 0) ? 1.0f : 0.0f;
    *arReturnValue = castingState;

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsCasting>> %0.2f", static_cast<double>(castingState));
    return true;
}
}   // namespace ns_Script_IsCastingConditionFunction

// @f4 0x1404d5c60  shared/tesforms/gameplay/TESConditionFunctions.cpp:10648
namespace ns_Script_IsInFavorStateConditionFunction {

struct Actor : Form {};
struct ConditionCheckParams
{
    Form* pActionRef;
};

struct DebugLog;
extern DebugLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

bool Actor_GetCommandState(const Actor* actor);
void ConsoleLog_PrintLine(DebugLog* log, const char* format, ...);

bool Script_IsInFavorStateConditionFunction(ConditionCheckParams& arData, const void* apParam1,
                    const void* apParam2, float* arReturnValue)
{
    const float defaultState = 0.0f;
    memcpy(arReturnValue, &defaultState, sizeof(defaultState));
    Form* form = arData.pActionRef;
    const uint8_t actorFormType = 0x41;
    Actor* actor = form ? (form->formType == actorFormType ? static_cast<Actor*>(form) : 0) : 0;
    const float favorState = actor && Actor_GetCommandState(actor) ? 1.0f : 0.0f;
    *arReturnValue = favorState;

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Favor State>> %0.2f", static_cast<double>(favorState));
    return true;
}
}   // namespace ns_Script_IsInFavorStateConditionFunction

// @f4 0x1404d5cf0  shared/tesforms/gameplay/TESConditionFunctions.cpp:10664
namespace ns_Script_HasTwoHandedWeaponEquippedConditionFunction {
// stand-in: what the equipped-item visitor closure captures (the result to set)
struct TwoHandedCheck {
    float* m_result;                    // 00
};

// stand-in: the functor handed to the equipped-item visitor
struct TwoHandedCheckFunctor {
    TwoHandedCheck* m_check;            // 00
};

// stand-in: AIProcess (the actor's current process)
class AIProcess {
public:
    void ForEachEquippedItem(uint8_t type, TwoHandedCheckFunctor& functor);  // visits the equipped items of a type
};

class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasTwoHandedWeaponEquipped, condition function)
bool Cmd_HasTwoHandedWeaponEquipped_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess) {
            TwoHandedCheck check;
            check.m_result = &result;
            TwoHandedCheckFunctor functor;
            functor.m_check = &check;
            actor->m_currentProcess->ForEachEquippedItem(0x2b, functor);
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Has Two-Handed Weapon Equipped >> %0.2f", result);
    return true;
}
}   // namespace ns_Script_HasTwoHandedWeaponEquippedConditionFunction

// @f4 0x1404d5ea0  shared/tesforms/gameplay/TESConditionFunctions.cpp:10743
namespace ns_Script_GetInfamyConditionFunction {
class TESFaction;
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESFaction* Actor_GetCrimeTrackingFaction();        // the crime faction of the actor
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
public:
    uint32_t GetTotalAccumulatedCrimeGold(TESFaction* faction);    // the infamy crime gold the player has with a faction
};

extern PlayerCharacter* pPlayer_2;              // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInfamy, condition function)
bool Cmd_GetInfamy_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& arReturnValue)
{
    TESFaction* faction = (TESFaction*)apParam1;
    arReturnValue = 0;
    if (!faction && arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor)
            faction = actor->Actor_GetCrimeTrackingFaction();
    }
    if (faction)
        arReturnValue = (float)pPlayer_2->GetTotalAccumulatedCrimeGold(faction);
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Total  Infamy Crime Gold of %.02f to the player", arReturnValue);
    return true;
}
}   // namespace ns_Script_GetInfamyConditionFunction

// @f4 0x1404d5f40  shared/tesforms/gameplay/TESConditionFunctions.cpp:10774
namespace ns_Script_GetViolentInfamyConditionFunction {
// The common head of every form.  src: modding community
class TESFileArray;
struct TESForm {
    void* vtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// The subject of a condition check.
struct ConditionCheckParams {
    TESForm* pActionRef;
};

extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
TESForm* Actor_GetCrimeTrackingFaction(TESForm* reference);
uint32_t PlayerCharacter_GetViolentAccumulatedCrimeGoldValue(void* manager, TESForm* form);
void ConsoleLog_PrintLine(void* console, const char* format, ...);

// Reports the violent crime gold of a faction (or of the subject's faction) and echoes it to the console when enabled.
bool Script_GetViolentInfamyConditionFunction(ConditionCheckParams& arData, TESForm* apParam1, void* apParam2, float* arReturnValue) {
    *arReturnValue = 0.0f;
    if (!apParam1) {
        TESForm* subject = arData.pActionRef;
        if (subject) {
            TESForm* reference = subject->formType == 0x41 ? subject : nullptr;
            if (reference) {
                apParam1 = Actor_GetCrimeTrackingFaction(reference);
            }
        }
    }
    if (apParam1) {
        *arReturnValue = static_cast<float>(PlayerCharacter_GetViolentAccumulatedCrimeGoldValue(pPlayer_2, apParam1));
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Total Violent Infamy Crime Gold of %.02f to the player", *arReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetViolentInfamyConditionFunction

// @f4 0x1404d5fe0  shared/tesforms/gameplay/TESConditionFunctions.cpp:10806
namespace ns_Script_GetNonViolentInfamyConditionFunction {

struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
};

struct Target;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern void* pPlayer_2;

Target* Actor_GetCrimeTrackingFaction(TESObjectREFR* object, ConditionCheckParams* subject);
uint32_t PlayerCharacter_GetNonViolentAccumulatedCrimeGoldValue(void* manager, Target* target);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// Condition function (src: STRING "Total Non Violent Infamy Crime Gold of %.02f to the player").
bool Script_GetNonViolentInfamyConditionFunction(ConditionCheckParams& arData, Target* apParam1, void* apParam2, float* arReturnValue)
{
    *arReturnValue = 0.0f;
    if (!apParam1)
    {
        TESObjectREFR* object = arData.pActionRef;
        TESObjectREFR* candidate = 0;
        if (object)
            candidate = object->cFormType == 0x41 ? object : 0;
        if (candidate)
            apParam1 = Actor_GetCrimeTrackingFaction(candidate, &arData);
    }
    if (apParam1)
        *arReturnValue = (float)PlayerCharacter_GetNonViolentAccumulatedCrimeGoldValue(pPlayer_2, apParam1);
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Total Non Violent Infamy Crime Gold of %.02f to the player", *arReturnValue);
    return true;
}
}   // namespace ns_Script_GetNonViolentInfamyConditionFunction

// @f4 0x1404d6080  shared/tesforms/gameplay/TESConditionFunctions.cpp:10842
namespace ns_Script_GetInSharedCrimeFactionConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    TESFaction* Actor_GetCrimeTrackingFaction();        // the crime faction of the reference

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

const char* TESFullName_GetFullName_TESForm(TESObjectREFR* ref);     // the name of a reference for console output

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool HasFactionThatCaresAboutCrime(TESFaction* faction);    // whether one of the actor's crime factions cares about a faction
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInSharedCrimeFaction, condition function)
bool Cmd_GetInSharedCrimeFaction_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& arReturnValue)
{
    arReturnValue = 0;
    TESObjectREFR* other = (TESObjectREFR*)apParam1;
    if (!arData.m_actionRef || !other)
        return true;
    Actor* actor = arData.m_actionRef->AsActor();
    if (!actor)
        return true;
    if (actor->HasFactionThatCaresAboutCrime(other->Actor_GetCrimeTrackingFaction())) {
        arReturnValue = 1.0f;
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s has a crime faction that cares about %s", TESFullName_GetFullName_TESForm(actor), TESFullName_GetFullName_TESForm(other));
        }
    } else if (Script_m_bSystemOutput) {
        ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        log->ConsoleLog_PrintLine("%s does not have a crime faction that cares about %s", TESFullName_GetFullName_TESForm(actor), TESFullName_GetFullName_TESForm(other));
    }
    return true;
}
}   // namespace ns_Script_GetInSharedCrimeFactionConditionFunction

// @f4 0x1404d6480  shared/tesforms/gameplay/TESConditionFunctions.cpp:10981
namespace ns_Script_IsSmallBumpConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: IsSmallBump, condition function)
bool Cmd_IsSmallBump_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess && actor->m_currentProcess->GetBumped() == 0)
            afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_IsSmallBumpConditionFunction

// @f4 0x1404d64e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11004
namespace ns_Script_IsRotatingConditionFunction {
// Condition function: sets the result to 1.0 when the subject is an actor that passes a test.

class TESFileArray;
struct TESForm
{
    void* vtable;
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

struct ConditionCheckParams
{
    TESForm* subject;
};

bool Actor_GetTurning(TESForm* actor);

bool Script_IsRotatingConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *(unsigned int*)afReturnValue = 0;
    TESForm* subject = arData.subject;
    if (subject)
    {
        TESForm* actor = subject->formType == 0x41 ? subject : 0;
        if (actor && Actor_GetTurning(actor))
            *afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_IsRotatingConditionFunction

// @f4 0x1404d6530  shared/tesforms/gameplay/TESConditionFunctions.cpp:11027
namespace ns_Script_GetCombatStateConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: GetCombatState, condition function)
bool Cmd_GetCombatState_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor)
            afReturnValue = (float)actor->GetCombatState();
    }
    return true;
}
}   // namespace ns_Script_GetCombatStateConditionFunction

// @f4 0x1404d6580  shared/tesforms/gameplay/TESConditionFunctions.cpp:11049
namespace ns_Script_IsAttackingConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsAttacking(uint32_t state);  // whether the actor is in an attack state
};

extern uint32_t BGSEquipIndex_INVALID;          // the attacking state

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: IsAttacking, condition function)
bool Cmd_IsAttacking_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor)
            afReturnValue = actor->IsAttacking(BGSEquipIndex_INVALID) ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace ns_Script_IsAttackingConditionFunction

// @f4 0x1404d65e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11068
namespace ns_Script_IsPowerAttackingConditionFunction {

// Only the form type byte is needed here.
class TESForm {
public:
    uint8_t pad[0x1a];
    uint8_t formType;
};

// The subject the query is run on.
struct ConditionCheckParams {
    TESForm* pActionRef;
};

bool Actor_IsPowerAttacking(Actor* actor);

// Writes 1.0 when the subject is an actor for which Actor_IsPowerAttacking holds, otherwise 0.0; always succeeds.
bool Script_IsPowerAttackingConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *(uint32_t*)afReturnValue = 0;
    TESForm* form = arData.pActionRef;
    if (form) {
        Actor* actor = form->formType == 0x41 ? (Actor*)form : 0;
        if (actor)
            *afReturnValue = Actor_IsPowerAttacking(actor) ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace ns_Script_IsPowerAttackingConditionFunction

// @f4 0x1404d6640  shared/tesforms/gameplay/TESConditionFunctions.cpp:11087
extern "C" bool Actor_IsMeleeAttacking(void* obj);
extern "C" { extern const float real_3f800000; }

// Node carrying a one-byte type tag at offset 0x1a.
struct TaggedNode {
    char reserved[0x1a];
    char typeTag;
};

// Container whose first member points at the node list head.
struct TaggedNodeList {
    TaggedNode* head;
};

bool Script_IsMeleeAttackingConditionFunction(TaggedNodeList* arData, void* apParam1, void* apParam2, float* out) {
    float value = 0.0f;
    *out = value;
    if (arData->head) {
        TaggedNode* node = arData->head;
        TaggedNode* tagged = (node->typeTag == 'A') ? node : nullptr;
        if (!tagged)
            return true;
        if (Actor_IsMeleeAttacking(tagged))
            value = real_3f800000;
        else
            value = 0.0f;
        *out = value;
    }
    return true;
}

// @f4 0x1404d6780  shared/tesforms/gameplay/TESConditionFunctions.cpp:11135
namespace ns_Script_ShouldAttackKillConditionFunction {
struct TESForm {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

struct Actor : TESForm {
};

// The form as an actor (form type 0x41), or null when it is something else or missing.
inline Actor* AsActor(TESForm* form) throw()
{
    if (form) {
        return form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
    }
    return 0;
}

// The value a condition function reports: a float that is cleared through its bits.
union ConditionResult {
    float value;
    uint32_t bits;
};

// What a condition function is run on.
struct ConditionCheckParams {
    TESForm* pActionRef;
};

bool Actor_ShouldAttackKillActor(Actor* actor, Actor* other) throw();

// Condition function: 1 when the subject and the target are both actors and Actor_ShouldAttackKillActor holds for them.
bool Script_ShouldAttackKillConditionFunction(ConditionCheckParams& arData, TESForm* apParam1, void* apParam2, ConditionResult* afReturnValue)
{
    afReturnValue->bits = 0;
    Actor* actor = AsActor(arData.pActionRef);
    Actor* other = AsActor(apParam1);
    if (actor && other && Actor_ShouldAttackKillActor(actor, other)) {
        afReturnValue->value = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_ShouldAttackKillConditionFunction

// @f4 0x1404d67e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11155
namespace ns_Script_GetGraphVariableIntConditionFunction {
// stand-in: IAnimationGraphManagerHolder (what owns animation graphs)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual bool GetGraphVariableInt(const BSFixedString& name, int32_t& value) const;   // a0
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x48];
    IAnimationGraphManagerHolder m_animGraphHolder;     // 48
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: GetGraphVariableInt, condition function)
bool Cmd_GetGraphVariableInt_Eval(ConditionCheckParams& params, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (params.m_actionRef && apParam1) {
        int32_t value = 0;
        if (params.m_actionRef->m_animGraphHolder.GetGraphVariableInt(*(const BSFixedString*)apParam1, value)) {
            afReturnValue = (float)value;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_Script_GetGraphVariableIntConditionFunction

// @f4 0x1404d6840  shared/tesforms/gameplay/TESConditionFunctions.cpp:11187
struct ContextType;

class ValueProvider
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual bool unknown098(ContextType* context, float* value);
};

struct ObjectStruct
{
    uint8_t unknown000[0x48];
    ValueProvider unknown048;
};

bool Script_GetGraphVariableFloatConditionFunction(ObjectStruct* const& object, ContextType* context, uint32_t flags, float& outValue)
{
    outValue = 0;
    if (object && context)
    {
        float value = 0.0f;
        if (object->unknown048.unknown098(context, &value))
        {
            outValue = value;
            return true;
        }
    }
    return false;
}

// @f4 0x1404d68a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7873
namespace ns_Script_HasLinkedRefConditionFunction {
// Thread-local switch that turns the verbose linked-ref tracing on.
extern __declspec(thread) bool Script_m_bSystemOutput;

void* ExtraDataList_GetLinkedRef(void* owner, void* keyword, bool recurse);
void ConsoleLog_PrintLine(void* log, const char* format, ...);
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// An object whose linked-ref list is owned by another object at +0x100.
struct LinkedRefCandidate {
    char reserved[0x100];
    void* listOwner;          // +0x100
};

// Answers whether the reference reaches the keyword through a linked reference.
// func: the flag result is written as 0.0f or 1.0f and the call always succeeds.
bool Script_HasLinkedRefConditionFunction(void** arData, void* apParam1, bool apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (*arData != 0) {
        LinkedRefCandidate* candidate = (LinkedRefCandidate*)*arData;
        if (ExtraDataList_GetLinkedRef(candidate->listOwner, apParam1, false) != 0) {
            *afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "HasLinkedRef >> %0.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_HasLinkedRefConditionFunction

// @f4 0x1404d6920  shared/tesforms/gameplay/TESConditionFunctions.cpp:11217
namespace ns_Script_GetActivationHeightConditionFunction {
struct TESFileArray;
struct TESBoundObject;
struct LoadedReferenceData;
struct BGSInventoryList;



struct SinkArrayStorage {
    void** data;
    uint32_t capacity;
};

struct SinkArray {
    SinkArrayStorage storage;
    uint32_t size;
};

struct EventSourceLayout {
    uint32_t lockOwner;
    uint32_t lockCount;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    int8_t notifying;
};



struct TESObjectREFR {
    TESForm form;
    HandleRefObject handle;
    const void* inactiveGraphSink;
    const void* animationGraphSink;
    const void* inventoryEventSink;
    const void* animationGraphManager;
    const void* keywordForm;
    const void* actorValueOwner;
    EventSourceLayout actorValueEvents;
    TESObjectCELL* parentCell;
    OBJ_REFR transform;
    LoadedReferenceData* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    uint16_t scale;
    int8_t modelState;
    bool predestroyed;
};

struct SpellDispelData;

struct MagicTargetState {
    const void* dispatch;
    SpellDispelData* postUpdateDispelList;
    int8_t flags;
};

struct MovementState {
    const void* dispatch;
    uint32_t movementFlags;
    uint32_t actionFlags;
};

struct Actor : TESObjectREFR {
    MagicTargetState magicTarget;
    MovementState actorState;
    const void* movementDataSink;
    const void* transformDeltaSink;
    const void* subGraphActivationSink;
    const void* moveFinishSink;
    const void* nonSupportContactSink;
    const void* characterStateSink;
    const void* postAnimationUpdate;
    EventSourceLayout movementMessageUpdates;
    EventSourceLayout perkValueChanges;
    EventSourceLayout perkEntryUpdates;
    EventSourceLayout actorCPMEvents;
    uint32_t actorFlags;
    float updateTargetTimer;
    float editorLocationPosition[3];
    float editorLocationRotation[3];
    TESForm* editorLocationForm;
    BGSLocation* editorLocation;
    AIProcess* currentProcess;
};

struct ConditionCheckParams {
    TESObjectREFR* actionRef;
};

float AIProcess_GetActivationHeight(AIProcess* process);

static Actor* AsActor(TESObjectREFR* reference)
{
    const uint8_t actorFormType = 0x41;
    return reference->form.cFormType == actorFormType ? static_cast<Actor*>(reference) : nullptr;
}

// Script registration: GetActivationHeight.
extern "C" bool Script_GetActivationHeightConditionFunction(ConditionCheckParams& arData, void*, void*, float& afReturnValue)
{
    afReturnValue = 0.0f;
    Actor* actor = arData.actionRef ? AsActor(arData.actionRef) : nullptr;
    if (actor) {
        AIProcess* process = actor->currentProcess;
        if (process)
            afReturnValue = AIProcess_GetActivationHeight(process);
    }
    return true;
}
}   // namespace ns_Script_GetActivationHeightConditionFunction

// @f4 0x1404d6970  shared/tesforms/gameplay/TESConditionFunctions.cpp:11240
namespace ns_Script_Magic_SpellHasCastingPerkConditionFunction {
// stand-in: TESObjectREFR (only the form fields used here)
class TESObjectREFR {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESObjectREFR* m_baseObject;        // e0
};

// stand-in: SpellItem (only the casting perk is used here)
struct SpellItem {
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x128 - 0x1b];
    const BGSPerk* m_castingPerk;          // 128
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: SpellHasCastingPerk, condition function)
bool Cmd_SpellHasCastingPerk_Eval(ConditionCheckParams& arData, const void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && apParam1) {
        const SpellItem* spell = (const SpellItem*)arData.m_actionRef->m_baseObject;
        if (spell->m_formType == 0x19)
            afReturnValue = spell->m_castingPerk == apParam1 ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace ns_Script_Magic_SpellHasCastingPerkConditionFunction

// @f4 0x1404d69c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11266
namespace ns_Script_EPMagic_SpellHasKeywordConditionFunction {

// stand-in: TESForm (virtuals up to 0x180)
class TESForm {
public:
    virtual ~TESForm();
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
    virtual bool IsMagicItem();               // 180: whether the form is a magic item

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BGSKeywordForm (the keywords of a form)
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(BGSKeyword* keyword, void* data);   // 08
};

// stand-in: MagicItem
class MagicItem : public TESForm {
public:
    uint8_t pad20[0x80 - 0x20];
    BGSKeywordForm m_keywordForm;       // 80
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: EPMagic_SpellHasKeyword, condition function)
bool Cmd_EPMagic_SpellHasKeyword_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && arData.m_actionRef->m_baseForm->IsMagicItem() && apParam1)
        afReturnValue = (float)((MagicItem*)arData.m_actionRef->m_baseForm)->m_keywordForm.HasKeyword((BGSKeyword*)apParam1, 0);
    return true;
}
}   // namespace ns_Script_EPMagic_SpellHasKeywordConditionFunction

// @f4 0x1404d6a40  shared/tesforms/gameplay/TESConditionFunctions.cpp:11293
namespace ns_Script_EPMagic_SpellHasSkillConditionFunction {
// stand-in: EffectSetting (a magic effect)
class ActorValueInfo;
struct EffectSetting {
    uint8_t pad00[0x80];
    ActorValueInfo* m_skill;                      // 80: the actor value of the effect's skill
};

// stand-in: EffectItem (an effect of a magic item)
struct EffectItem {
    uint8_t pad00[0x10];
    EffectSetting* m_effectSetting;     // 10
};


// stand-in: MagicItem
class MagicItem : public TESForm {
public:
    EffectItem* GetCostliestEffect(uint32_t type, bool checkConditions);   // the costliest effect of the item
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: EPMagic_SpellHasSkill, condition function)
bool Cmd_EPMagic_SpellHasSkill_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && arData.m_actionRef->m_baseForm->IsMagicItem() && apParam1)
    {
        MagicItem* item = (MagicItem*)arData.m_actionRef->m_baseForm;
        afReturnValue = item->GetCostliestEffect(MagicSystem::DELIVERY_COUNT, false)->m_effectSetting->m_skill == apParam1 ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace ns_Script_EPMagic_SpellHasSkillConditionFunction

// @f4 0x1404d6ad0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11320
namespace ns_Script_EPAlchemy_GetMakingPoisonConditionFunction {
extern uint64_t pPlayer_2;
extern float real_3f800000;

uint8_t Script_EPAlchemy_GetMakingPoisonConditionFunction(uint64_t arData, uint64_t apParam1, uint64_t apParam2, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    const uint64_t value2 = pPlayer_2;
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0xdff);
    if (!((value3 & 8) == 0)) {
        const float value4 = real_3f800000;
        *reinterpret_cast<float*>(afReturnValue) = value4;
        return 1;
    }
    *reinterpret_cast<float*>(afReturnValue) = _mm_cvtss_f32(_mm_setzero_ps());
    return 1;
}
}   // namespace ns_Script_EPAlchemy_GetMakingPoisonConditionFunction

// @f4 0x1404d6b10  shared/tesforms/gameplay/TESConditionFunctions.cpp:11340
namespace ns_Script_EPAlchemy_GetEffectHasKeywordConditionFunction {
struct ConditionContext;
struct Form;

class EffectSetting
{
public:
    virtual ~EffectSetting();
    virtual bool Contains(Form* form, bool includeInactive);
};

struct FormCollection
{
    uint8_t collectionHeader[0x48];
    EffectSetting matcher;
};

struct ConditionState
{
    uint8_t precedingState[0xd18];
    FormCollection* collection;
};

extern ConditionState* pPlayer_2;

bool Script_EPAlchemy_GetEffectHasKeywordConditionFunction(ConditionContext* arData, Form* apParam1, uint32_t apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (apParam1)
    {
        FormCollection* collection = pPlayer_2->collection;
        *afReturnValue = collection && collection->matcher.Contains(apParam1, false) ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace ns_Script_EPAlchemy_GetEffectHasKeywordConditionFunction

// @f4 0x1404d6bf0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11477
namespace ns_Script_IsFleeingConditionFunction {

extern "C" {
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
bool Actor_IsFleeing(Form* form);
void ConsoleLog_PrintLine(void* logger, const char* fmt, ...);
}

static inline Form* AsActor(Form* f) {
    return (f->formType == 0x41) ? f : 0;
}

// Evaluates condition Is_Fleeing on target actor and writes 0 or 1 float result.
// src: reasoned name
bool EvalCondition(Form** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (*arData != NULL) {
        Form* actor = AsActor(*arData);
        if (actor != NULL && Actor_IsFleeing(actor)) {
            *afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput != 0) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Is Fleeing >> %0.2f", (double)*afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsFleeingConditionFunction

// @f4 0x1404d6c70  shared/tesforms/gameplay/TESConditionFunctions.cpp:11502
namespace ns_Script_GetStolenItemValueNoCrimeConditionFunction {
// stand-in: TESFaction
class TESFaction;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    uint32_t GetStolenItemValueNoCrime(TESFaction* faction);    // value of the items stolen from a faction that no crime was reported for
};

extern PlayerCharacter* pPlayer_2;  // the player

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetStolenItemValueNoCrime, condition function)
bool Cmd_GetStolenItemValueNoCrime_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1)
        afReturnValue = (float)pPlayer_2->GetStolenItemValueNoCrime((TESFaction*)apParam1);
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Stolen Item Value no Crime is >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetStolenItemValueNoCrimeConditionFunction

// @f4 0x1404d6cf0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11524
namespace ns_Script_GetStolenItemValueCrimeConditionFunction {
// stand-in: TESFaction
class TESFaction;

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    uint32_t GetStolenItemValueCrime(TESFaction* faction);    // value of the items stolen from a faction with a crime reported
};

extern PlayerCharacter* pPlayer_2;  // the player

// stand-in: what a condition function is evaluated on


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetStolenItemValue, condition function)
bool Cmd_GetStolenItemValue_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1)
        afReturnValue = (float)pPlayer_2->GetStolenItemValueCrime((TESFaction*)apParam1);
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Stolen Item Value Crime is >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetStolenItemValueCrimeConditionFunction

// @f4 0x1404d6d70  shared/tesforms/gameplay/TESConditionFunctions.cpp:11546
namespace ns_Script_IsAttackTypeConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: BGSAttackData
struct BGSAttackData {
    uint8_t pad00[0x38];
    BGSKeyword* m_attackType;                 // 38: the attack type keyword
};

// stand-in: a smart pointer to attack data
struct BGSAttackDataPtr {
    BGSAttackData* m_ptr;               // 00
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    BGSAttackDataPtr& GetCurrentAttackData();  // the data of the attack the actor is doing
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: IsAttackType, condition function)
bool Cmd_IsAttackType_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            BGSAttackData* attack = actor->GetCurrentAttackData().m_ptr;
            afReturnValue = (float)(attack && attack->m_attackType == apParam1);
        }
    }
    return true;
}
}   // namespace ns_Script_IsAttackTypeConditionFunction

// @f4 0x1404d6de0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11568
namespace ns_Script_GetIsWarningAboutConditionFunction {

struct ConditionCheckParams
{
    Actor* pActionRef;
};

struct Result
{
    char pad00[0x10];
    uint8_t hit;                // 0x10
    char pad11[0xf];
};

extern float appTimer_fDelta;
extern float real_3f800000;

void BGSVisitProceduresCheckGuardWarnTarget_ctor(Result* self);
void* AIProcess_GetActorPackageThatIsRunning(void* process);
void AIProcess_VisitProcedureTree(void* process, Actor* object, void* target, Result* result, float f, bool a, bool b, bool c);

bool Script_GetIsWarningAboutConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    int zero = 0;
    *(int*)afReturnValue = zero;
    Actor* object = arData.pActionRef;
    Actor* actor = 0;
    if (object)
        actor = object->cFormType == 0x41 ? object : 0;
    if (actor && apParam1)
    {
        Result checkWarnTargetVisitor;
        BGSVisitProceduresCheckGuardWarnTarget_ctor(&checkWarnTargetVisitor);
        void* process = actor->pCurrentProcess;
        if (process)
        {
            void* found = AIProcess_GetActorPackageThatIsRunning(process);
            if (found)
            {
                AIProcess_VisitProcedureTree(process, actor, found, &checkWarnTargetVisitor, appTimer_fDelta, false, false, true);
                *afReturnValue = checkWarnTargetVisitor.hit ? real_3f800000 : 0.0f;
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetIsWarningAboutConditionFunction

// @f4 0x1404d7030  shared/tesforms/gameplay/TESConditionFunctions.cpp:11645
namespace ns_Script_HasSpellConditionFunction {
class Actor;
class TESNPC;



// stand-in: a TESNPC up to its TESFullName component
class TESNPCBase : public TESForm {
public:
    uint8_t pad20[0x120 - 0x20];
};

// stand-in: TESNPC
class TESNPC : public TESNPCBase, public TESFullName {};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool HasSpell(TESForm* spell); // whether the actor has the spell
    TESNPC* GetActorBase();            // the actor's base object
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasSpell, condition function)
bool Cmd_HasSpell_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESForm* spell = (TESForm*)apParam1;
    if (!spell || !arData.m_actionRef)
        return true;
    Actor* actor = arData.m_actionRef->AsActor();
    if (!actor)
        return true;
    afReturnValue = actor->HasSpell(spell) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput) {
        TESNPC* base = actor->GetActorBase();
        ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        log->ConsoleLog_PrintLine("%s HasSpell %s >> %0.2f", base->GetFullName(), spell->GetFormEditorID(), afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_HasSpellConditionFunction

// @f4 0x1404d7390  shared/tesforms/gameplay/TESConditionFunctions.cpp:11818
namespace ns_Script_LevelMinusPCLevelConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {};

extern PlayerCharacter* pPlayer_2;  // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: LevelMinusPCLevel, condition function)
bool Cmd_LevelMinusPCLevel_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& aReturnValue)
{
    aReturnValue = 0;
    int32_t level = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor)
            level = actor->GetLevel();
    }
    aReturnValue = (float)(level - pPlayer_2->GetLevel());
    return true;
}
}   // namespace ns_Script_LevelMinusPCLevelConditionFunction

// @f4 0x1404d73f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11842
namespace ns_Script_IsStaggeredConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    bool IsStaggered() const { return (m_flags134 >> 9) & 1; }

    uint8_t pad20[0x134 - 0x20];
    uint32_t m_flags134;                // 134 (bit 9: staggered)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsStaggered, condition function)
bool Cmd_IsStaggered_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->IsStaggered())
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsStaggered >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsStaggeredConditionFunction

// @f4 0x1404d7470  shared/tesforms/gameplay/TESConditionFunctions.cpp:11867
namespace ns_Script_IsRecoilingConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    bool IsRecoiling() const { return (m_flags134 & 0xc0) != 0; }

    uint8_t pad20[0x134 - 0x20];
    uint32_t m_flags134;                // 134 (bits 6-7: recoil state)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsRecoiling, condition function)
bool Cmd_IsRecoiling_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->IsRecoiling())
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsRecoiling >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsRecoilingConditionFunction

// @f4 0x1404d74f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11892
namespace ns_Script_IsPathingConditionFunction {
class TESFileArray;
struct TESForm
{
    void* vtable;
    TESFileArray* SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};


struct ConditionValue
{
    float value;
};

bool Actor_IsPathing(Actor* actor);
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

// Condition "IsPathing": 1.0 when the subject is an actor that is pathing, else 0.0.
// Prints the value when the thread's condition debug output is on.
bool Script_IsPathingConditionFunction(TESForm** arData, void* apParam1, void* apParam2, ConditionValue* afReturnValue)
{
    ConditionValue cleared = {0.0f};
    *afReturnValue = cleared;
    TESForm* form = *arData;
    if (form)
    {
        Actor* actor = form->formType == 0x41 ? reinterpret_cast<Actor*>(form) : 0;
        if (actor && Actor_IsPathing(actor))
            afReturnValue->value = 1.0f;
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsPathing >> %0.2f", afReturnValue->value);
    return true;
}
}   // namespace ns_Script_IsPathingConditionFunction

// @f4 0x1404d7570  shared/tesforms/gameplay/TESConditionFunctions.cpp:11917
namespace ns_Script_IsProtectedConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form fields used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESObjectREFR* m_baseObject;        // e0
};


// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsUnderWater() const { return (m_flags43C >> 31) & 1; }
    bool IsProtected() const { return (m_flags43C >> 19) & 1; }

    uint8_t padE8[0x300 - 0xe8];
    AIProcess* m_currentProcess;        // 300
    uint8_t pad308[0x43c - 0x308];
    uint32_t m_flags43C;                // 43c
};

// the reference as an actor, or null
inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref ? ref->AsActor() : 0;
}

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: IsProtected, condition function)
bool Cmd_IsProtected_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef->AsActor()) {
        if (arData.m_actionRef) {
            Actor* actor = arData.m_actionRef->AsActor();
            if (actor && actor->IsProtected())
                afReturnValue = 1.0f;
        }
    }
    return true;
}
}   // namespace ns_Script_IsProtectedConditionFunction

// @f4 0x1404d77b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11998
namespace ns_Script_GetAllowWorldInteractionsConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetAllowWorldInteractions, condition function)
bool Cmd_GetAllowWorldInteractions_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 1.0f;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor)
            afReturnValue = actor->ShouldSkipFallOutBehavior(FALLOUT_BEHAVIORS_WORLD_INTERACTIONS) ? 0.0f : 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("AllowWorldInteractions: >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetAllowWorldInteractionsConditionFunction

// @f4 0x1404d79d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12067
namespace ns_Script_GetCombatGroupMemberCountConditionFunction {
// stand-in: CombatGroup
struct CombatGroup {
    uint8_t pad00[0x30];
    uint32_t m_memberCount;             // 30
};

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
    virtual CombatGroup* GetCombatGroup();       // 790: the actor's combat group

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetCombatGroupMemberCount, condition function)
bool Cmd_GetCombatGroupMemberCount_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            CombatGroup* group = actor->GetCombatGroup();
            if (group)
                afReturnValue = (float)group->m_memberCount;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetCombatGroupMemberCount >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetCombatGroupMemberCountConditionFunction

// @f4 0x1404d7a60  shared/tesforms/gameplay/TESConditionFunctions.cpp:12095
namespace ns_Script_IsInFriendStateConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool Actor_GetBribedbyPlayer();               // whether the actor is a player teammate
    bool Actor_GetIntimidatedbyPlayer();               // whether the actor is a follower of the player
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
public:
    int32_t GetRelationshipValue(Actor* actor);    // the relationship rank of the player with an actor
};

extern PlayerCharacter* pPlayer_2;              // the player

int32_t BGSRelationship_GetRelationshipValue(int32_t level);   // the relationship rank value of a level (3: friend)

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInFriendStatewithPlayer, condition function)
bool Cmd_IsInFriendStatewithPlayer_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && (actor->Actor_GetBribedbyPlayer() || actor->Actor_GetIntimidatedbyPlayer()
                || pPlayer_2->GetRelationshipValue(actor) >= BGSRelationship_GetRelationshipValue(BGSRelationship::FRIEND)))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Is in Friend state >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsInFriendStateConditionFunction

// @f4 0x1404d7b20  shared/tesforms/gameplay/TESConditionFunctions.cpp:12121
namespace ns_Script_IsBribedConditionFunction {
struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

extern "C" {
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
bool Actor_GetBribedbyPlayer(Form* form);
void ConsoleLog_PrintLine(void* logger, const char* fmt, ...);
}

static inline Form* AsActor(Form* f) {
    return (f->formType == 0x41) ? f : 0;
}

// Evaluates condition IsBribed on target actor and writes 0 or 1 float result.
// src: reasoned name
bool EvalCondition(Form** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (*arData != NULL) {
        Form* actor = AsActor(*arData);
        if (actor != NULL && Actor_GetBribedbyPlayer(actor)) {
            *afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput != 0) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsBribed >> %0.2f", (double)*afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsBribedConditionFunction

// @f4 0x1404d7ba0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12148
namespace ns_Script_IsIntimidatedConditionFunction {
struct Form {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

extern "C" {
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
bool Actor_GetIntimidatedbyPlayer(Form* form);
void ConsoleLog_PrintLine(void* logger, const char* fmt, ...);
}

static inline Form* AsActor(Form* f) {
    return (f->formType == 0x41) ? f : 0;
}

// Evaluates condition Is_Intimidated on target actor and writes 0 or 1 float result.
// src: reasoned name
bool EvalCondition(Form** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (*arData != NULL) {
        Form* actor = AsActor(*arData);
        if (actor != NULL && Actor_GetIntimidatedbyPlayer(actor)) {
            *afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput != 0) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Is Intimidated >> %0.2f", (double)*afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsIntimidatedConditionFunction

// @f4 0x1404d7cf0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12205
namespace ns_Script_IsIgnoringCombatConditionFunction {
struct Actor {
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

extern "C" {
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
bool Actor_IsIgnoringCombat(Actor* form);
void ConsoleLog_PrintLine(void* logger, const char* fmt, ...);
}

static inline Actor* AsActor(Actor* f) {
    return (f->cFormType == 0x41) ? f : 0;
}

// Evaluates condition Is_Ignoring_Combat on target actor and writes 0 or 1 float result.
// src: reasoned name
bool EvalCondition(Actor** arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (*arData != NULL) {
        Actor* actor = AsActor(*arData);
        if (actor != NULL && Actor_IsIgnoringCombat(actor)) {
            *afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput != 0) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Is Ignoring Combat >> %0.2f", (double)*afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_IsIgnoringCombatConditionFunction

// @f4 0x1404d7d70  shared/tesforms/gameplay/TESConditionFunctions.cpp:12229
namespace ns_Script_GetLightLevelConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLightLevel, condition function)
bool Cmd_GetLightLevel_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor)
            afReturnValue = actor->CalculateNormalizedLightLevel();
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Get Light Level >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetLightLevelConditionFunction

// @f4 0x1404d7df0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12253
namespace ns_Script_IsUndeadConditionFunction {
struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t recordFlags;
    uint8_t type;
};

struct Actor : Form
{
};

struct ConditionSubject
{
    Form* form;
};

bool Actor_IsUndead(Actor* actor);

bool Script_IsUndeadConditionFunction(const ConditionSubject* arData, const void*, const void*, void* afReturnValue)
{
    const float zero = 0.0f;
    memcpy(afReturnValue, &zero, sizeof(zero));
    Form* form = arData->form;
    if (form)
    {
        Actor* actor = form->type == 0x41 ? static_cast<Actor*>(form) : 0;
        if (actor && Actor_IsUndead(actor))
        {
            const float one = 1.0f;
            memcpy(afReturnValue, &one, sizeof(one));
        }
    }
    return true;
}
}   // namespace ns_Script_IsUndeadConditionFunction

// @f4 0x1404d7e40  shared/tesforms/gameplay/TESConditionFunctions.cpp:12274
namespace ns_Script_GetRealHoursPassedConditionFunction {

extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

// stand-in: PlayerCharacter (only the play time clock is used here)
class PlayerCharacter {
public:
    bool IsPlayTimePaused() const { return (m_playerFlags & 0x20) != 0; }
    void ResetPlayTimeTick()
    {
        if (!IsPlayTimePaused())
            m_lastPlayTimeTick = GetTickCount64();
    }
    void UpdatePlayTime()
    {
        if (!IsPlayTimePaused()) {
            m_playTime += GetTickCount64() - m_lastPlayTimeTick;
            ResetPlayTimeTick();
        }
    }
    uint64_t GetPlayTime()
    {
        UpdatePlayTime();
        return m_playTime;
    }

    uint8_t pad000[0xc08];
    uint64_t m_lastPlayTimeTick;        // c08
    uint64_t m_playTime;                // c10 (milliseconds of real time played)
    uint8_t padc18[0xe02 - 0xc18];
    uint8_t m_playerFlags;              // e02
};

extern PlayerCharacter* pPlayer_2;  // the player



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetRealHoursPassed, condition function)
bool Cmd_GetRealHoursPassed_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    afReturnValue = (float)pPlayer_2->GetPlayTime() * 0.001f * (1.0f / 60.0f) * (1.0f / 60.0f);
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Get Real Hours Passed >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetRealHoursPassedConditionFunction

// @f4 0x1404d7f20  shared/tesforms/gameplay/TESConditionFunctions.cpp:12295
namespace ns_Script_IsUnlockedDoorConditionFunction {
// A form's type byte; +0x1a is the record type.  src: reasoned name (TESForm layout)
struct TESForm {
    uint8_t pad00[0x1a];
    uint8_t formType; // +0x1a
};

// A placed reference and the base form it instances.  src: reasoned name (TESObjectREFR layout)
struct TESObjectREFR {
    uint8_t pad00[0xe0];
    TESForm* baseForm; // +0xe0
};

// The lock state stored on a reference's extra data.  src: reasoned name
struct LockState {
    uint8_t pad00[0x10];
    uint8_t flags; // +0x10, bit 0 set while the door is locked
};

// The scripting log channel.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Debug output gate, a per-thread flag.  src: reasoned name
extern "C" __declspec(thread) uint8_t Script_m_bSystemOutput;

// "IsUnlockedDoor >> %0.f".  src: STRING
extern "C" char str_IsUnlockedDoor_0_f[];

// Returns the lock state attached to a reference, or NULL.  src: reasoned name
extern "C" void* TESObjectREFR_GetLock(void* reference);

// Formatted debug output.  src: reasoned name
extern "C" void ConsoleLog_PrintLine(void* channel, const char* format, ...);

// Reports through a float result whether the reference is a door that is
// currently unlocked.  src: STRING "IsUnlockedDoor >> %0.f"
bool IsUnlockedDoor(void* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    // +0.0f as a bit pattern, so the result is clear even for a non-door.
    *(uint32_t*)afReturnValue = 0;

    TESObjectREFR* reference = *(TESObjectREFR**)arData;
    if (reference != NULL && reference->baseForm->formType == 0x20) {
        LockState* lock = (LockState*)TESObjectREFR_GetLock(reference);
        *afReturnValue = (lock != NULL && (lock->flags & 1) != 0) ? 0.0f : 1.0f;
    }

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_IsUnlockedDoor_0_f, *afReturnValue);

    return true;
}
}   // namespace ns_Script_IsUnlockedDoorConditionFunction

// @f4 0x1404d7fc0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11365
namespace ns_Script_IsPoisonConditionFunction {
// src: PC_PDB_2019 TESForm (the virtual functions this function calls)
class TESFileArray;
class TESForm {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual bool IsMagicItem() const;
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual void GetDelivery();
    virtual void IsValidDelivery();
    virtual void GetFixedCastDuration();
    virtual void GetRange();
    virtual void IgnoreResistance();
    virtual void IgnoreLOS();
    virtual void IsFood();
    virtual void GetNoAbsorb();
    virtual void GetNoDualCastModifications();
    virtual void GetSkillUsageData();
    virtual bool IsPoison() const;

    TESFileArray* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {
};

class MagicItem : public TESBoundObject {
};

// The base object of a reference, at 0xe0.  src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool IsPoisonConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d7fc0
bool Script::IsPoisonConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    TESBoundObject* pObject = arData.pActionRef ? arData.pActionRef->GetObjectReference() : nullptr;
    if (pObject) {
        MagicItem* pItem = pObject->IsMagicItem() ? static_cast<MagicItem*>(pObject) : nullptr;
        afReturnValue = (pItem && pItem->IsPoison()) ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace ns_Script_IsPoisonConditionFunction

// @f4 0x1404d8040  shared/tesforms/gameplay/TESConditionFunctions.cpp:12411
namespace ns_Script_GetPlayerDialogueInPutConditionFunction {


// stand-in: the player character (only the dialogue input is used here)
struct PlayerCharacter {
    uint8_t pad00[0xd3c];
    int32_t m_dialogueInput;            // d3c
};

extern PlayerCharacter* pPlayer_2;              // the player


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetPlayerDialogueInput, condition function)
bool Cmd_GetPlayerDialogueInput_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    afReturnValue = (float)pPlayer_2->m_dialogueInput;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Input was  %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetPlayerDialogueInPutConditionFunction

// @f4 0x1404d80b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12431
namespace ns_Script_GetPlayerWalkawayConditionFunction {
struct ConditionSubject;
struct ConditionArgument;
struct ConditionLogger;

struct Scene
{
    static const size_t FlagsOffset = 0x28;

    bool PlayerWalkedAway() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        const uint32_t flags = *reinterpret_cast<const uint32_t*>(storage + FlagsOffset);
        return (static_cast<uint8_t>(flags >> 9) & 1) ? true : false;
    }
};

struct Player
{
    typedef Scene* (*GetScene)(Player*);
    static const size_t GetSceneSlot = 0x2e0 / sizeof(GetScene);
    const GetScene* vtable;

    Scene* GetCurrentScene()
    {
        return vtable[GetSceneSlot](this);
    }
};

extern Player* pPlayer_2;
extern ConditionLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

void ConsoleLog_PrintLine(ConditionLogger* logger, const char* format, ...);

bool Script_GetPlayerWalkawayConditionFunction(ConditionSubject*, const ConditionArgument*, const ConditionArgument*,
                   float* afReturnValue)
{
    Scene* scene = pPlayer_2->GetCurrentScene();
    if (scene && scene->PlayerWalkedAway())
        *afReturnValue = 1.0f;
    else
        *afReturnValue = 0.0f;

    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Player walkawayed away from scene  %0.f", *afReturnValue);
    return true;
}
}   // namespace ns_Script_GetPlayerWalkawayConditionFunction

// @f4 0x1404d8140  shared/tesforms/gameplay/TESConditionFunctions.cpp:12454
namespace ns_Script_GetActorStanceConditionFunction {
// Stand-in for the engine's base form class: only the two fields this function reads are modelled.
// src: reasoned name (TESForm is the engine's base form type; the byte at 0x1a is the form-type id the code tests).
struct TESForm {
    void* vtbl;             // 0x000
    uint64_t SourceFiles_pArray;         // 0x008
    uint64_t unk10;         // 0x010
    uint16_t sInGameFormFlags;         // 0x018
    uint8_t formType;       // 0x01a, form-type id
    uint8_t unk1B;          // 0x01b
    uint32_t unk1C;         // 0x01c
    uint64_t unk20;         // 0x020
    uint64_t unk28;         // 0x028
    uint64_t unk30;         // 0x030
    uint64_t unk38;         // 0x038
    uint64_t unk40;         // 0x040
    uint64_t unk48;         // 0x048
    uint64_t unk50;         // 0x050
    uint64_t unk58;         // 0x058
    uint64_t unk60;         // 0x060
    uint64_t unk68;         // 0x068
    uint64_t unk70;         // 0x070
    uint64_t unk78;         // 0x078
    uint64_t unk80;         // 0x080
    uint64_t unk88;         // 0x088
    uint64_t unk90;         // 0x090
    uint64_t unk98;         // 0x098
    uint64_t unkA0;         // 0x0a0
    uint64_t unkA8;         // 0x0a8
    uint64_t unkB0;         // 0x0b0
    uint64_t unkB8;         // 0x0b8
    uint64_t unkC0;         // 0x0c0
    uint64_t unkC8;         // 0x0c8
    uint64_t unkD0;         // 0x0d0
    uint64_t unkD8;         // 0x0d8
    uint64_t unkE0;         // 0x0e0
    uint64_t unkE8;         // 0x0e8
    uint64_t unkF0;         // 0x0f0
    uint64_t unkF8;         // 0x0f8
    uint64_t unk100;        // 0x100
    uint64_t unk108;        // 0x108
    uint64_t unk110;        // 0x110
    uint64_t unk118;        // 0x118
    uint64_t unk120;        // 0x120
    uint64_t unk128;        // 0x128
    uint32_t unk130;        // 0x130
    uint32_t stanceBits;    // 0x134, bits 11-13 hold the stance value
};

// The thread-local debug flag that gates the log message (the engine's thread-local log state).
extern __declspec(thread) uint8_t Script_m_bSystemOutput;
// The log stream the message is written to.
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern void ConsoleLog_PrintLine(void* log, const char* format, ...);

// Reads the stance of the form reached through formRef, writes it as a float, and logs it when the
// thread-local debug flag is set. Returns true.
bool Script_GetActorStanceConditionFunction(TESForm** arData, uint32_t apParam1, uint32_t apParam2, float* afReturnValue)
{
    int stance = 0;
    TESForm* form = *arData;
    if (form)
    {
        TESForm* target = form->formType == 0x41 ? form : nullptr;
        if (target)
            stance = (target->stanceBits >> 11) & 7;
        else
            stance = 0;
    }

    float value = (float)stance;
    *afReturnValue = value;
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Stance: %0.f", (double)value);
    return true;
}
}   // namespace ns_Script_GetActorStanceConditionFunction

// @f4 0x1404d81c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12474
namespace ns_Script_GetActorGunStateConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint32_t GetGunState() const { return (m_flags >> 14) & 0xf; }

    uint8_t pad1b[0x134 - 0x1b];
    uint32_t m_flags;                   // 134
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActorGunState, condition function)
bool Cmd_GetActorGunState_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    afReturnValue = (float)(int32_t)(actor ? actor->GetGunState() : 0);
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Gun State: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetActorGunStateConditionFunction

// @f4 0x1404d8240  shared/tesforms/gameplay/TESConditionFunctions.cpp:12494
namespace ns_Script_GetVoiceLineLengthConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the voice line length is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x38c - 0x20];
    float m_voiceLineLength;            // 38c
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetVoiceLineLength, condition function)
bool Cmd_GetVoiceLineLength_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = AsActor(arData.m_actionRef);
    afReturnValue = actor ? actor->m_voiceLineLength : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Voice Length: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetVoiceLineLengthConditionFunction

// @f4 0x1404d82c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12515
namespace ns_Script_GetActorActivatedConditionFunction {
class TESFileArray;
class TESForm {
public:
    const void* const* vtable;
    TESFileArray* SourceFiles_pArray;
    uint32_t flags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm {
};

class Actor : public TESObjectREFR {
public:
    bool GetPlayerActivated();
};

struct ConditionValue {
    float value;
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

// Condition function: 1 when the subject actor has been activated by the player.
bool GetPlayerActivated(TESObjectREFR** arData, void*, void*, ConditionValue* afReturnValue)  // src: STRING "GetPlayerActivated"
{
    ConditionValue cleared = {0.0f};
    *afReturnValue = cleared;
    TESObjectREFR* ref = *arData;
    if (ref) {
        Actor* actor = ref->formType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            afReturnValue->value = static_cast<float>(actor->GetPlayerActivated());
        }
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Ref Activated: %0.f", afReturnValue->value);
    }
    return true;
}
}   // namespace ns_Script_GetActorActivatedConditionFunction

// @f4 0x1404d8350  shared/tesforms/gameplay/TESConditionFunctions.cpp:12537
namespace ns_Script_ObjectTemplateItemHasKeywordConditionFunction {
uint64_t BGSMod_Template_Item_HasNameKeyword(uint64_t);

uint8_t Script_ObjectTemplateItemHasKeywordConditionFunction(uint64_t arData, uint64_t apParam1, uint64_t apParam2, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (!(apParam1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arData + 0x30);
        if (!(value2 == 0)) {
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x34);
            if (!(value3 == 0)) {
                const uint64_t callResult1 = BGSMod_Template_Item_HasNameKeyword(value2);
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
    return 1;
}
}   // namespace ns_Script_ObjectTemplateItemHasKeywordConditionFunction

// @f4 0x1404d83a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12559
namespace ns_Script_ObjectTemplateItemCheckNameConditionFunction {
extern "C" bool BGSMod_Template_Item_HasNameKeyword(void* self);

extern "C" bool Script_ObjectTemplateItemCheckNameConditionFunction(void* arData, void* apParam1, uint32_t apParam2, uint32_t* afReturnValue)
{
    *afReturnValue = 0;
    if (apParam1 != nullptr) {
        void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arData) + 0x30);
        if (p != nullptr) {
            if (BGSMod_Template_Item_HasNameKeyword(p)) {
                *afReturnValue = 0x3F800000;
                return true;
            }
            return true;
        }
    }
    return true;
}
}   // namespace ns_Script_ObjectTemplateItemCheckNameConditionFunction

// @f4 0x1404d83f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12582
struct Script_ObjectTemplateItemGetLevelConditionFunction_Data
{
    uint8_t unk00[0x32];
    uint8_t level; // 0x32
};

// Reasoned: condition-style getter: the data's level (0x32 of 0x30) as a float, 0 without data.
struct Script_ObjectTemplateItemGetLevelConditionFunction_Object
{
    bool Script_ObjectTemplateItemGetLevelConditionFunction(void* a, void* b, float* result) const;

    uint8_t             unk00[0x30];
    Script_ObjectTemplateItemGetLevelConditionFunction_Data* data; // 0x30
};

bool Script_ObjectTemplateItemGetLevelConditionFunction_Object::Script_ObjectTemplateItemGetLevelConditionFunction(void* a, void* b, float* result) const
{
    *result = 0.0f;
    if (data)
        *result = (float)data->level;
    return true;
}

// @f4 0x1404d8420  shared/tesforms/gameplay/TESConditionFunctions.cpp:12600
namespace ns_Script_GetMovementIdleMatchesConditionFunction {
class Actor;

class TESObjectREFR
{
public:
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }

    char pad00[0x1a];
    unsigned char cFormType;
};

namespace MovementLargeDelta
{
    // a from- or to-state pair of movement enums
    struct StateEnums
    {
        uint32_t uiState;
        uint32_t uiDirection;

        bool operator==(const StateEnums& rhs) const { return uiState == rhs.uiState && uiDirection == rhs.uiDirection; }
    };

    struct IdleSelectionData
    {
        IdleSelectionData() { kFrom.uiState = 0; kFrom.uiDirection = 0; kTo.uiState = 0; kTo.uiDirection = 0; }

        bool operator==(const IdleSelectionData& rhs) const { return kFrom == rhs.kFrom && kTo == rhs.kTo; }

        StateEnums kFrom;
        StateEnums kTo;
    };
}

// unpack a condition parameter into a from-state and a to-state
bool MovementLargeDelta_SetFromStateFromUInt32(uint32_t uiPacked, MovementLargeDelta::StateEnums& arFrom);
bool MovementLargeDelta_SetToStateFromUInt32(uint32_t uiPacked, MovementLargeDelta::StateEnums& arTo);

class AIProcess
{
public:
    bool QPathingIdleSelectionEnums(MovementLargeDelta::IdleSelectionData& arData) const;

    char pad00[0xdf];
    unsigned char ucProcessLevel;
};

class Actor : public TESObjectREFR
{
public:
    char pad1b[0x300 - 0x1b];
    AIProcess* pCurrentProcess;

    AIProcess* GetProcess() const { return pCurrentProcess; }
};

struct ConditionCheckParams
{
    TESObjectREFR* pSubject;
};

namespace Script
{
    bool GetMovementIdleMatchesConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult);
}

// src: PC_PDB_2019 0x1404d8420
bool Script::GetMovementIdleMatchesConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    // the result is cleared as a 32-bit integer zero (as in the game's other condition functions)
    *(uint32_t*)&afReturnValue = 0;
    TESObjectREFR* pRef = arData.pSubject;
    Actor* pActor = pRef ? pRef->AsActor() : 0;
    AIProcess* pProcess = pActor ? pActor->GetProcess() : 0;
    if (pProcess && pProcess->ucProcessLevel == 0)
    {
        MovementLargeDelta::IdleSelectionData idleEnums;
        MovementLargeDelta_SetFromStateFromUInt32((uint32_t)(uintptr_t)apParam1, idleEnums.kFrom);
        MovementLargeDelta_SetToStateFromUInt32((uint32_t)(uintptr_t)apParam2, idleEnums.kTo);
        MovementLargeDelta::IdleSelectionData currentEnums;
        if (pProcess->QPathingIdleSelectionEnums(currentEnums) && currentEnums == idleEnums)
            afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace ns_Script_GetMovementIdleMatchesConditionFunction

// @f4 0x1404d8500  shared/tesforms/gameplay/TESConditionFunctions.cpp:12628
namespace ns_Script_GetActionDataConditionFunction {


// stand-in: the action being evaluated (its 4-byte data word read as float, int, 2 shorts or 4 bytes)
struct ActionInput {
    uint8_t pad00[0x24];
    union {
        float m_float;
        int32_t m_int;
        int16_t m_short[2];
        int8_t m_byte[4];
    } m_data;                           // 24
};

extern __declspec(thread) ActionInput* TESIdleManager_pCurrentActionData;   // the action being evaluated on this thread

// src: string in the executable (console command table: GetActionData, condition function)
bool Cmd_GetActionData_Eval(ConditionCheckParams& arData, uint32_t apParam1, void* apParam2, float& afReturnValue)
{
    ActionInput* action = TESIdleManager_pCurrentActionData;
    afReturnValue = action ? action->m_data.m_float : 0.0f;
    return true;
}
}   // namespace ns_Script_GetActionDataConditionFunction

// @f4 0x1404d8540  shared/tesforms/gameplay/TESConditionFunctions.cpp:12645
namespace ns_Script_GetActionDataIntConditionFunction {


// stand-in: the action being evaluated (its 4-byte data word read as float, int, 2 shorts or 4 bytes)
struct ActionInput {
    uint8_t pad00[0x24];
    union {
        float m_float;
        int32_t m_int;
        int16_t m_short[2];
        int8_t m_byte[4];
    } m_data;                           // 24
};

extern __declspec(thread) ActionInput* TESIdleManager_pCurrentActionData;   // the action being evaluated on this thread

// src: string in the executable (console command table: GetActionDataInt, condition function)
bool Cmd_GetActionDataInt_Eval(ConditionCheckParams& arData, uint32_t apParam1, void* apParam2, float& afReturnValue)
{
    ActionInput* action = TESIdleManager_pCurrentActionData;
    afReturnValue = action ? (float)action->m_data.m_int : 0.0f;
    return true;
}
}   // namespace ns_Script_GetActionDataIntConditionFunction

// @f4 0x1404d8580  shared/tesforms/gameplay/TESConditionFunctions.cpp:12662
namespace ns_Script_GetActionDataShortConditionFunction {


// stand-in: the action being evaluated (its 4-byte data word read as float, int, 2 shorts or 4 bytes)
struct ActionInput {
    uint8_t pad00[0x24];
    union {
        float m_float;
        int32_t m_int;
        int16_t m_short[2];
        int8_t m_byte[4];
    } m_data;                           // 24
};

extern __declspec(thread) ActionInput* TESIdleManager_pCurrentActionData;   // the action being evaluated on this thread

// src: string in the executable (console command table: GetActionDataShort, condition function)
bool Cmd_GetActionDataShort_Eval(ConditionCheckParams& arData, uint32_t apParam1, void* apParam2, float& afReturnValue)
{
    ActionInput* action = TESIdleManager_pCurrentActionData;
    if (action && apParam1 <= 1)
        afReturnValue = (float)action->m_data.m_short[apParam1];
    return true;
}
}   // namespace ns_Script_GetActionDataShortConditionFunction

// @f4 0x1404d85d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12681
namespace ns_Script_GetActionDataByteConditionFunction {


// stand-in: the action being evaluated (its 4-byte data word read as float, int, 2 shorts or 4 bytes)
struct ActionInput {
    uint8_t pad00[0x24];
    union {
        float m_float;
        int32_t m_int;
        int16_t m_short[2];
        int8_t m_byte[4];
    } m_data;                           // 24
};

extern __declspec(thread) ActionInput* TESIdleManager_pCurrentActionData;   // the action being evaluated on this thread

// src: string in the executable (console command table: GetActionDataByte, condition function)
bool Cmd_GetActionDataByte_Eval(ConditionCheckParams& arData, uint32_t apParam1, void* apParam2, float& afReturnValue)
{
    ActionInput* action = TESIdleManager_pCurrentActionData;
    if (action && apParam1 <= 3)
        afReturnValue = (float)action->m_data.m_byte[apParam1];
    return true;
}
}   // namespace ns_Script_GetActionDataByteConditionFunction

// @f4 0x1404d8620  shared/tesforms/gameplay/TESConditionFunctions.cpp:12700
namespace ns_Script_GetActionDataFlagConditionFunction {
// Script_GetActionDataFlagConditionFunction: condition function. When conditions are running for a context on this thread
// and a_bit is a valid bit index, sets a_result to 1.0 if that bit of the context's flags is set
// (as a positive signed value) and 0.0 otherwise.

struct ConditionContext
{
    unsigned char pad00[0x24];
    int flags;
};

extern __declspec(thread) ConditionContext* TESIdleManager_pCurrentActionData;

bool Script_GetActionDataFlagConditionFunction(void* arData, unsigned int apParam1, void* apParam2, float* afReturnValue)
{
    ConditionContext* context = TESIdleManager_pCurrentActionData;
    if (context && apParam1 <= 31) {
        *afReturnValue = static_cast<float>((context->flags & (1 << apParam1)) > 0);
    }
    return true;
}
}   // namespace ns_Script_GetActionDataFlagConditionFunction

// @f4 0x1404d8680  shared/tesforms/gameplay/TESConditionFunctions.cpp:12719
uint64_t ExamineMenu_ModdedItemHasKeyword(uint64_t);

uint8_t Script_GetModdedItemHasKeywordConditionFunction(uint64_t arData, uint64_t apParam1, uint64_t apParam2, uint64_t afReturnValue)
{
    *reinterpret_cast<uint32_t*>(afReturnValue) = 0;
    if (!(apParam1 == 0)) {
        const uint64_t callResult1 = ExamineMenu_ModdedItemHasKeyword(apParam1);
        if (!(static_cast<uint8_t>(callResult1) == 0)) {
            *reinterpret_cast<uint32_t*>(afReturnValue) = 0x3f800000;
            return 1;
        }
        return 1;
    }
    return 1;
}

// @f4 0x1404d8780  shared/tesforms/gameplay/TESConditionFunctions.cpp:12771
namespace ns_Script_GetAngryWithPlayerConditionFunction {
extern float real_3f800000;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
void ConsoleLog_PrintLine(void* sink, const char* fmt, ...);

struct Subject {
    uint8_t header[0x1a];
    uint8_t kind;
    uint8_t reserved[0x43c - 0x1b];
    uint32_t flags;
};
struct Owner { Subject* subject; };
extern "C" __declspec(thread) uint8_t Script_m_bSystemOutput;

// src: string in the executable "GetAngryWithPlayer: %0.f"
bool GetAngryWithPlayer(Owner* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    Subject* subject = arData->subject;
    float value;
    if (subject) {
        Subject* matched = (subject->kind == 0x41) ? subject : nullptr;
        if (matched) {
            uint8_t angry = (uint8_t)((matched->flags >> 11) & 1);
            if (angry)
                value = real_3f800000;
            else
                value = 0.0f;
        } else {
            value = 0.0f;
        }
    } else {
        value = 0.0f;
    }
    *afReturnValue = value;
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetAngryWithPlayer: %0.f", value);
    return true;
}
}   // namespace ns_Script_GetAngryWithPlayerConditionFunction

// @f4 0x1404d8800  shared/tesforms/gameplay/TESConditionFunctions.cpp:12792
namespace ns_Script_GetCommandDistanceConditionFunction {
struct TESForm;
struct Actor;
struct ConsoleLog;

// The value a condition function reports: a float that is cleared through its bits.
union ConditionResult {
    float value;
    uint32_t bits;
};

// What a condition function is run on.
struct ConditionSubject {
    TESForm* reference;
};

Actor* PlayerCharacter_GetActorDoingPlayerCommand(Actor* commander);
float TESObjectREFR_GetDistanceFromReference(Actor* from, Actor* to, bool flag0, bool flag1);
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

// The player.
extern Actor* pPlayer_2;
// Whether the calling thread echoes condition results to the console.
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Condition function: how far the player's commanded actor is from the player; zero when nobody is commanded.
// src: STRING "CommandDistance: %0.f" (reasoned name)
bool GetCommandDistance(ConditionSubject* arData, void* apParam1, void* apParam2, ConditionResult* afReturnValue)
{
    afReturnValue->bits = 0;
    Actor* commanded = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2);
    if (commanded) {
        afReturnValue->value = TESObjectREFR_GetDistanceFromReference(commanded, pPlayer_2, false, false);
    }
    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "CommandDistance: %0.f", afReturnValue->value);
    }
    return true;
}
}   // namespace ns_Script_GetCommandDistanceConditionFunction

// @f4 0x1404d8970  shared/tesforms/gameplay/TESConditionFunctions.cpp:12840
namespace ns_Script_GetTypeofCommandPerformConditionFunction {
extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* PlayerCharacter_GetActorDoingPlayerCommand(void* manager);
extern void* AIProcess_GetCommandPackage(void* object);
extern int AIProcess_QCommandType(void* object);
extern void ConsoleLog_PrintLine(void* console, const char* format, ...);
extern const char str_TypeofCommand_0_f[];
inline void* AsCommandFormType65(void* form)
{
    if (form)
        return *(static_cast<unsigned char*>(form) + 0x1a) == 0x41 ? form : 0;
    return 0;
}
// src: executable string TypeofCommand: %0.f identifies the command result.
bool ExecuteTypeofCommand(void** arData, void* apParam1, void* apParam2, void* afReturnValue)
{
    *static_cast<unsigned int*>(afReturnValue) = 0;
    void* selected = AsCommandFormType65(*arData);
    if (!selected)
        selected = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2);
    if (selected) {
        void* object = *reinterpret_cast<void**>(static_cast<char*>(selected) + 0x300);
        if (object && (AIProcess_GetCommandPackage(object) || PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2)))
            *static_cast<float*>(afReturnValue) = static_cast<float>(AIProcess_QCommandType(object));
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_TypeofCommand_0_f, static_cast<double>(*static_cast<float*>(afReturnValue)));
    return true;
}
}   // namespace ns_Script_GetTypeofCommandPerformConditionFunction

// @f4 0x1404d8a40  shared/tesforms/gameplay/TESConditionFunctions.cpp:13069
namespace ns_Script_GetSpeechChallengeSuccessConditionFunction {
// stand-in: what a condition function is evaluated on

// stand-in: the speech challenge data of an info
class TESTopic {
public:
    int32_t TESTopic_GetTopicChallangeSuccess();            // the success level of the challenge
};

// stand-in: TESTopicInfo
class TESTopicInfo {
public:
    uint8_t pad00[0x20];
    TESTopic* m_challenge;       // 20
};

// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    TESTopicInfo* GetChallengeTestInfo();      // the info the player last said
};

extern PlayerCharacter* pPlayer_2;  // the player


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetSpeechChallengeSuccessLevel, condition function)
bool Cmd_GetSpeechChallengeSuccessLevel_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESTopicInfo* info = pPlayer_2->GetChallengeTestInfo();
    if (info)
        afReturnValue = (float)info->m_challenge->TESTopic_GetTopicChallangeSuccess();
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Success: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetSpeechChallengeSuccessConditionFunction

// @f4 0x1404d8ac0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13325
namespace ns_Script_GetInIronSightsConditionFunction {
// Debug-message sink and the thread-local verbosity switch used by the aim code.
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) char Script_m_bSystemOutput;

// src: the "GetInIronSights: %0.f" diagnostic string in the executable
extern "C" void ConsoleLog_PrintLine(void* sink, const char* format, ...);

struct AimState {
    uint64_t head00;
    uint64_t head08;
    uint64_t head10;
    uint16_t head18;
    char formKind;          // 0x1a
    char unused1b;
    uint8_t reserved1c[0x118];
    uint32_t aimState;      // 0x134
};

struct AimContext {
    AimState* state;        // 0x00
};

bool GetInIronSights(AimContext* arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    float result;
    AimState* state = arData->state;
    if (state != nullptr)
    {
        AimState* match = (state->formKind == 'A') ? state : nullptr;
        if (match != nullptr)
        {
            unsigned phase = ((match->aimState >> 14) & 0xf) - 6;
            result = (phase & ~2u) == 0 ? 1.0f : 0.0f;
        }
        else
            result = 0.0f;
    }
    else
        result = 0.0f;
    afReturnValue = result;

    if (Script_m_bSystemOutput != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetInIronSights: %0.f", (double)result);
    return true;
}
}   // namespace ns_Script_GetInIronSightsConditionFunction

// @f4 0x1404d8b50  shared/tesforms/gameplay/TESConditionFunctions.cpp:13095
namespace ns_Script_GetLoadedAmmoCountConditionFunction {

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

// stand-in: the attack data key returned by GetWeaponEquipIndex
struct AttackStateKey {
    AttackStateKey(const AttackStateKey& other);

    uint32_t m_value;                   // 00
};

// stand-in: TESObjectREFR (only the form type is used here)
class Actor;
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    AttackStateKey GetWeaponEquipIndex(const BGSObjectInstance& weapon);  // the attack key for a weapon
    uint32_t GetCurrentAmmoCount(uint32_t key);                           // the ammo loaded in the weapon for a key
    const char* TESObjectREFR_GetBaseFullName();                                    // the display name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLoadedAmmoCount, condition function)
bool Cmd_GetLoadedAmmoCount_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    if (actor) {
        BGSObjectInstance weapon;
        weapon.BGSObjectInstance_ctor_TESForm(0, 0);
        afReturnValue = (float)actor->GetCurrentAmmoCount(actor->GetWeaponEquipIndex(weapon).m_value);
        TBO_InstanceData* data = weapon.m_instanceData;
        if (data && _InterlockedDecrement(&data->m_refCount) == 0)
            delete data;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Loaded ammo count for %s: %0.f", actor ? actor->TESObjectREFR_GetBaseFullName() : "<null>", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetLoadedAmmoCountConditionFunction

// @f4 0x1404d8c40  shared/tesforms/gameplay/TESConditionFunctions.cpp:13118
namespace ns_Script_GetInfoChallengeSuccessConditionFunction {
// stand-in: what a condition function is evaluated on


// stand-in: PlayerCharacter
class PlayerCharacter {
public:
    TESTopicInfo* GetChallengeTestInfo();      // the info the player last said
};

extern PlayerCharacter* pPlayer_2;  // the player


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInfoChallangeSuccess, condition function)
bool Cmd_GetInfoChallangeSuccess_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESTopicInfo* info = pPlayer_2->GetChallengeTestInfo();
    if (info)
        afReturnValue = (float)info->GetSuccessLevel();
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Success: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetInfoChallengeSuccessConditionFunction

// @f4 0x1404d8cc0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13144
namespace ns_Script_HasValidRumorTopicConditionFunction {
class TESQuest;
class DialogueContext;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: the dialogue topic a rumor info belongs to
struct TESTopic {
    uint8_t pad00[0x40];
    TESQuest* m_ownerQuest;             // 40
};

// stand-in: a topic info found for a speaker
struct TESTopicInfo {
    uint8_t pad00[0x20];
    TESTopic* m_parentTopic;            // 20
};

// stand-in: the dialogue manager
class DialogueManager {
public:
    TESTopicInfo* BGSStoryTeller_GetRunningQuestTopicInfo(void* target, int32_t type, DialogueContext* context, TESObjectREFR* speaker,
        void* arg5, void* arg6, void* arg7);    // finds a topic info of a dialogue type for the speaker
};

extern DialogueManager* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;  // the dialogue manager singleton
extern DialogueContext* pPlayer_2;  // the rumor dialogue context

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasValidRumorTopic, condition function)
bool Cmd_HasValidRumorTopic_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    if (!actor || !actor->HasNoRumors()) {
        TESTopicInfo* info = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->BGSStoryTeller_GetRunningQuestTopicInfo(0, 2, pPlayer_2, arData.m_actionRef, 0, 0, 0);
        if (info) {
            TESQuest* quest = (TESQuest*)apParam1;
            if (!quest || (info->m_parentTopic && info->m_parentTopic->m_ownerQuest == quest))
                afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Has Rumor Topic: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_HasValidRumorTopicConditionFunction

// @f4 0x1404d8db0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13173
namespace ns_Script_GetWeaponEquipIndexConditionFunction {
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// A reference-counted pointer: the object is deleted when its count drops to zero.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        Release(pObject);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};


class Actor : public TESObjectREFR
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across this call, which under /EHsc means the call could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
};

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// Only the first member is used here.
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                // the console (ConsoleLog's pinstanceS)
extern __declspec(thread) bool Script_m_bSystemOutput;  // condition results are printed to the console

class Script
{
public:
    static bool GetWeaponEquipIndexConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d8db0
bool Script::GetWeaponEquipIndexConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* pActor = arData.pActionRef ? AsActor(arData.pActionRef) : 0;
    afReturnValue = pActor ? static_cast<float>(pActor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0)).uiIndex) : -1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("GetWeaponEquipIndex: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetWeaponEquipIndexConditionFunction

// @f4 0x1404d8ea0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6186
namespace ns_Script_IsOverEncumberedConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: IsOverEncumbered, condition function)
bool Cmd_IsOverEncumbered_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && arData.m_actionRef->AsActor()) {
        Actor* actor = arData.m_actionRef->AsActor();
        afReturnValue = actor && actor->IsOverEncumbered() ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace ns_Script_IsOverEncumberedConditionFunction

// @f4 0x1404d9070  shared/tesforms/gameplay/TESConditionFunctions.cpp:13301
namespace ns_Script_IsPackageRequestingBlockedIdlesConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form fields used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESObjectREFR* m_baseObject;        // e0
};

// stand-in: the actor's AI process (only the flags used here)
struct AIProcess {
    uint8_t pad00[0x3c];
    bool IsRequestingBlockedIdles() const { return (m_flags3C >> 8) & 1; }

    uint32_t m_flags3C;                 // 3c (bit 8: requesting blocked idles)
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsUnderWater() const { return (m_flags43C >> 31) & 1; }
    bool IsProtected() const { return (m_flags43C >> 19) & 1; }

    uint8_t padE8[0x300 - 0xe8];
    AIProcess* m_currentProcess;        // 300
    uint8_t pad308[0x43c - 0x308];
    uint32_t m_flags43C;                // 43c
};

// the reference as an actor, or null
inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref ? ref->AsActor() : 0;
}

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: IsPackageRequestingBlockedIdles, condition function)
bool Cmd_IsPackageRequestingBlockedIdles_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = AsActor(arData.m_actionRef);
    if (actor && actor->m_currentProcess && actor->m_currentProcess->IsRequestingBlockedIdles())
        afReturnValue = 1.0f;
    return true;
}
}   // namespace ns_Script_IsPackageRequestingBlockedIdlesConditionFunction

// @f4 0x1404d90c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13345
namespace ns_Script_IsMyDialogueTargetPlayerConditionFunction {
// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}
    bool operator==(const ObjectRefHandle& other) const { return m_handle == other.m_handle; }

    uint32_t m_handle;                  // 00
};

// stand-in: the dialogue state of a reference
class DialogueTarget {
public:
    ObjectRefHandle BGSScene_GetLastTarget();    // the handle of the reference spoken to
};

// stand-in: TESObjectREFR (virtuals up to 0x2e0)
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
    virtual DialogueTarget* GetCurrentScene();    // 2e0: the reference's dialogue state
};

extern ObjectRefHandle hPlayer_2;   // the player's handle

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsMyDialogueTargetPlayer, condition function)
bool Cmd_IsMyDialogueTargetPlayer_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    DialogueTarget* dialogue = arData.m_actionRef->GetCurrentScene();
    if (dialogue && dialogue->BGSScene_GetLastTarget() == hPlayer_2)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Is Current Target player: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsMyDialogueTargetPlayerConditionFunction

// @f4 0x1404d9150  shared/tesforms/gameplay/TESConditionFunctions.cpp:13370
namespace ns_Script_IsMyDialogueTargetActorConditionFunction {
struct TESObjectREFR {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual __int64 s92();
};
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};

extern unsigned char str_Is_Current_Target_actor_0_f[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_ConsoleLog[];
extern __declspec(thread) unsigned char Script_m_bSystemOutput[];
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(__int64, __int64);
__int64 BGSScene_GetLastTarget(__int64, __int64);
unsigned char ConsoleLog_PrintLine(__int64, __int64, ...);

unsigned char Script_IsMyDialogueTargetActorConditionFunction(__int64 arData, __int64 apParam1, __int64 apParam2, __int64 afReturnValue)
{
    struct { __int64 q[1]; } sptar;
    __int64 v1003;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    __int64 lastTarget;
    __int64 v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned int interlockedDecrement;
    float v1075;
    __int64 v1076;
    __int64 v1077;
    double v1078;
    unsigned char v1092;
    char v_lh0;
    __int64 t10;
    unsigned int t12;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(arData))));
    (*(__int64*)((char*)(v1003)));
    v1010 = (__int64)((TESObjectREFR*)(v1003))->s92();
    if (v1010 != (__int64)0) {
        v1019 = (__int64)((__int64)&v_lh0);
        v1020 = (__int64)(v1010);
        lastTarget = (__int64)BGSScene_GetLastTarget((__int64)(v1020), (__int64)(v1019));
        v1034 = (__int64)((__int64)&sptar);
        v1035 = (unsigned int)((unsigned int)0);
        v1036 = (__int64)(lastTarget);
        *(__int64*)((char*)((__int64)&sptar)) = (__int64)(v1035);
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2((__int64)(v1036), (__int64)(v1034));
        v1050 = (__int64)(*(__int64*)((char*)((__int64)&sptar)));
        if (v1050 != (__int64)0) {
            v1051 = (__int64)(((unsigned char)*(unsigned char*)((char*)(v1050) + 26) == (unsigned char)65) ? v1050 : v1035);
            if (v1051 != (__int64)0) {
                *(int*)((char*)(afReturnValue)) = (int)((int)1065353216);
            }
            v1052 = (__int64)(v1050 + (__int64)32);
            t10 = (__int64)((__int64)&*(int*)((char*)(v1052) + 8));
            interlockedDecrement = (int)_InterlockedDecrement((long*)(t10));
            t12 = (unsigned int)(interlockedDecrement & (unsigned int)1023);
            if (t12 == (unsigned int)0) {
                (*(__int64*)((char*)(v1052)));
                ((NiRefObject*)(v1052))->s1();
            }
        }
    }
    if ((unsigned char)(*(unsigned char*)Script_m_bSystemOutput) != (unsigned char)0) {
        v1075 = (float)(*(float*)((char*)(afReturnValue)));
        v1076 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_ConsoleLog));
        v1077 = (__int64)((__int64)str_Is_Current_Target_actor_0_f);
        v1078 = (double)(v1075);
        ConsoleLog_PrintLine((__int64)(v1076), (__int64)(v1077), (double)(v1078));
    }
    v1092 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1092);
}
}   // namespace ns_Script_IsMyDialogueTargetActorConditionFunction

// @f4 0x1404d9220  shared/tesforms/gameplay/TESConditionFunctions.cpp:13396
namespace ns_Script_GetDialogueTargetDistanceConditionFunction {
class ConsoleLog;
bool ResolveHandle(unsigned int const *, SmartPtr &);
bool Script_GetDialogueTargetDistanceConditionFunction(uint8_t *a1,uint8_t *a2,uint8_t *a3,float *a4);
class ConsoleLog {
public:
    void PrintLine(char const *, ...);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) char Script_m_bSystemOutput;

uint8_t * BGSScene_GetLastTarget(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

bool Script_GetDialogueTargetDistanceConditionFunction(uint8_t *arData,uint8_t *apParam1,uint8_t *apParam2,float *afReturnValue)
{
    uint8_t *v2;
    uint8_t *self;
    uint8_t *lastTarget;
    float v5;
    uint64_t home_8;
    uint8_t *sptar [2];

    self = (uint8_t *)(*(uint64_t (**)(int64_t *))(**(int64_t **)arData + 0x2e0))(*(int64_t **)arData);
    if (self != (uint8_t *)0x0) {
        lastTarget = BGSScene_GetLastTarget(self,(uint8_t *)(&home_8));
        sptar[0] = (uint8_t *)0x0;
        ResolveHandle((unsigned int const *)(lastTarget), *(SmartPtr *)(sptar));
        v2 = sptar[0];
        if (sptar[0] != (uint8_t *)0x0) {
            v5 = ((TESObjectREFR *)(*(uint8_t **)arData))->GetDistanceFromReference((TESObjectREFR const *)(sptar[0]), false, false);
            *afReturnValue = v5;
            DecRefCount(v2 + 0x20);
        }
    }
    if (Script_m_bSystemOutput != '\0') {
        ((ConsoleLog *)(BSTSingletonSDMBase_pinstanceS_ConsoleLog))->PrintLine((char const *)("Distance to current target: %0.f"), (double)*afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetDialogueTargetDistanceConditionFunction

// @f4 0x1404d9300  shared/tesforms/gameplay/TESConditionFunctions.cpp:13422
namespace ns_Script_IsSeatOccupiedConditionFunction {

struct ConditionCheckParams
{
    Form* pActionRef;
};

struct Furniture;
struct Seat;
struct ConditionLog;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConditionLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
bool Actor_IsSeatOccupied(Furniture* furniture, Seat* seat);
void ConsoleLog_PrintLine(ConditionLog* log, const char* format, ...);

bool Script_IsSeatOccupiedConditionFunction(ConditionCheckParams& arData, Seat* apParam1, const void* apParam2, void* afReturnValue)
{
    const float unoccupied = 0.0f;
    memcpy(afReturnValue, &unoccupied, sizeof(unoccupied));
    Furniture* furniture = 0;
    Form* form = arData.pActionRef;
    if (form)
    {
        furniture = form->formType == 0x41 ? reinterpret_cast<Furniture*>(form) : 0;
    }
    if (furniture && apParam1 && Actor_IsSeatOccupied(furniture, apParam1))
    {
        const float occupied = 1.0f;
        memcpy(afReturnValue, &occupied, sizeof(occupied));
    }
    if (Script_m_bSystemOutput)
    {
        const float value = *static_cast<const float*>(afReturnValue);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "IsSeatOccupied>> %0.2f", value);
    }
    return true;
}
}   // namespace ns_Script_IsSeatOccupiedConditionFunction

// @f4 0x1404d9390  shared/tesforms/gameplay/TESConditionFunctions.cpp:13449
namespace ns_Script_IsPlayerRidingConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {};

extern PlayerCharacter* pPlayer_2;  // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPlayerRiding, condition function)
bool Cmd_IsPlayerRiding_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    afReturnValue = actor && actor->IsBeingRiddenBy(pPlayer_2) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsPlayerRiding>> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsPlayerRidingConditionFunction

// @f4 0x1404d9420  shared/tesforms/gameplay/TESConditionFunctions.cpp:13471
namespace ns_Script_GetPlayerVisualDetectionConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: the detection data an actor keeps about another
struct DetectionData {
    uint8_t pad00[0x4c];
    int16_t m_visualDetection;          // 4c
    int16_t m_audioDetection;           // 4e
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    DetectionData* Actor_GetDetectionState(Actor* target);    // the detection data about another actor
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {};

extern PlayerCharacter* pPlayer_2;  // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: PlayerVisualDetection, condition function)
bool Cmd_PlayerVisualDetection_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef->AsActor()) {
        Actor* actor = arData.m_actionRef->AsActor();
        DetectionData* detection = actor->Actor_GetDetectionState(pPlayer_2);
        if (detection)
            afReturnValue = (float)detection->m_visualDetection;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Visual Detection value: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetPlayerVisualDetectionConditionFunction

// @f4 0x1404d94b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13494
namespace ns_Script_GetPlayerAudioDetectionConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: the detection data an actor keeps about another
struct DetectionData {
    uint8_t pad00[0x4c];
    int16_t m_visualDetection;          // 4c
    int16_t m_audioDetection;           // 4e
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    DetectionData* Actor_GetDetectionState(Actor* target);    // the detection data about another actor
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {};

extern PlayerCharacter* pPlayer_2;  // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: PlayerAudioDetection, condition function)
bool Cmd_PlayerAudioDetection_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef->AsActor()) {
        Actor* actor = arData.m_actionRef->AsActor();
        DetectionData* detection = actor->Actor_GetDetectionState(pPlayer_2);
        if (detection)
            afReturnValue = (float)detection->m_audioDetection;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Audio Detection value: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetPlayerAudioDetectionConditionFunction

// @f4 0x1404d9540  shared/tesforms/gameplay/TESConditionFunctions.cpp:13547
namespace ns_Script_GetCombatVisualDetectionConditionFunction {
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

// stand-in: the detection data an actor keeps about another actor
struct DetectionData {
    uint8_t pad00[0x4c];
    int16_t m_visualDetection;          // 4c
};

class Actor;

// stand-in: TESObjectREFR (only the form type and the handle refcount are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x20 - 0x1b];
    BSHandleRefObject m_handleRefObject;    // 20
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    DetectionData* Actor_GetDetectionState(Actor* target);    // the detection data about another actor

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

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetCombatVisualDetection, condition function)
bool Cmd_GetCombatVisualDetection_Eval(ConditionCheckParams& params, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (params.m_actionRef->AsActor()) {
        Actor* actor = params.m_actionRef->AsActor();
        ActorHandle handle = actor->m_combatTarget;
        Actor* combatTarget = LookupActor(handle);
        if (combatTarget) {
            DetectionData* detection = actor->Actor_GetDetectionState(combatTarget);
            if (detection)
                afReturnValue = (float)detection->m_visualDetection;
            combatTarget->m_handleRefObject.DecRefHandle();
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Visual Detection value: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetCombatVisualDetectionConditionFunction

// @f4 0x1404d9630  shared/tesforms/gameplay/TESConditionFunctions.cpp:13518
namespace ns_Script_GetCombatAudioDetectionConditionFunction {
enum { kFormType_ACHR = 0x41 };


struct ConditionTarget
{
    TESObjectREFR* subject;
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

struct RefPointer
{
    RefPointer() : object(0) {}
    TESObjectREFR* object;
};

struct ObjectRefHandle
{
    uint32_t handle;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ObjectRefHandle& handle, RefPointer& out);
void* Actor_GetDetectionState(TESObjectREFR* actor, TESObjectREFR* target);
void ConsoleLog_PrintLine(ConsoleLog* log, const char* fmt, ...);

static inline TESObjectREFR* GetCombatTarget(TESObjectREFR* actor)
{
    RefPointer out;
    ObjectRefHandle handle = *(ObjectRefHandle*)((char*)actor + 0x380);
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, out);
    return out.object;
}

static inline TESObjectREFR* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == kFormType_ACHR ? ref : 0;
}

// src: reasoned name from the "Audio Detection value: %0.f" string the function prints
bool GetAudioDetectionValue(ConditionTarget* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    if (AsActor(arData->subject))
    {
        TESObjectREFR* actor = AsActor(arData->subject);
        TESObjectREFR* ref = GetCombatTarget(actor);
        if (ref)
        {
            char* data = (char*)Actor_GetDetectionState(actor, ref);
            if (data)
                *afReturnValue = (float)*(int16_t*)(data + 0x4e);
            ref->DecRefCount();
        }
    }
    if (Script_m_bSystemOutput)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Audio Detection value: %0.f", (double)*afReturnValue);
    return true;
}
}   // namespace ns_Script_GetCombatAudioDetectionConditionFunction

// @f4 0x1404d9720  shared/tesforms/gameplay/TESConditionFunctions.cpp:13575
namespace ns_Script_WouldBeStealingConditionFunction {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool IsAnOwner(Actor* actor, bool arg2, bool arg3);  // whether the actor may take the reference

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: WouldBeStealing, condition function)
bool Cmd_WouldBeStealing_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    TESObjectREFR* item = (TESObjectREFR*)apParam1;
    if (arData.m_actionRef->AsActor()) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && item && !item->IsAnOwner(actor, true, false))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Is it stealing: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_WouldBeStealingConditionFunction

// @f4 0x1404d97c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13602
namespace ns_Script_WouldRefuseCommandConditionFunction {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: the command type a condition asks about
class CommandType {
public:
    int32_t TESObjectREFR_CalculateWouldDoFavor(Actor* actor);    // whether the actor would do the command
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: WouldRefuseCommand, condition function)
bool Cmd_WouldRefuseCommand_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef->AsActor()) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && apParam1)
            afReturnValue = (float)((CommandType*)apParam1)->TESObjectREFR_CalculateWouldDoFavor(actor);
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Would do Command: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_WouldRefuseCommandConditionFunction

// @f4 0x1404d9860  shared/tesforms/gameplay/TESConditionFunctions.cpp:13628
namespace ns_Script_GetNoteTypeConditionFunction {

struct Note
{
    Form form;
    uint8_t noteComponents[0x100 - sizeof(Form)];
    int8_t noteType;
};

struct TESObjectREFR
{
    uint8_t referenceFields[0xe0];
    const Form* data_pObjectReference;
};

struct ConditionCheckParams
{
    const TESObjectREFR* pActionRef;
};

struct ConditionLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConditionLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
void ConsoleLog_PrintLine(ConditionLog* log, const char* format, ...);

bool Script_GetNoteTypeConditionFunction(ConditionCheckParams& arData, const void* apParam1,
    const void* apParam2, void* afReturnValue)
{
    const float missingType = -1.0f;
    memcpy(afReturnValue, &missingType, sizeof(missingType));
    const TESObjectREFR* reference = arData.pActionRef;
    if (reference)
    {
        const Form* form = reference->data_pObjectReference;
        if (form && form->formType == 0x32)
        {
            const Note* note = reinterpret_cast<const Note*>(form);
            const float noteType = static_cast<float>(note->noteType);
            memcpy(afReturnValue, &noteType, sizeof(noteType));
        }
    }
    if (Script_m_bSystemOutput)
    {
        const float value = *static_cast<const float*>(afReturnValue);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Note type: %0.f", value);
    }
    return true;
}
}   // namespace ns_Script_GetNoteTypeConditionFunction

// @f4 0x1404d9a80  shared/tesforms/gameplay/TESConditionFunctions.cpp:13657
namespace ns_Script_IsStartingActionConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsStartingAction, condition function)
bool Cmd_IsStartingAction_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    afReturnValue = actor && actor->IsStartingAction() ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsStartingAction: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsStartingActionConditionFunction

// @f4 0x1404d9b10  shared/tesforms/gameplay/TESConditionFunctions.cpp:13677
namespace ns_Script_IsMidActionConditionFunction {

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsMidAction, condition function)
bool Cmd_IsMidAction_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    afReturnValue = actor && actor->IsMidAction() ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsMidAction: %0.f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsMidActionConditionFunction

// @f4 0x1404d9ba0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13698
namespace ns_Script_GetWorkshopResourceDamageConditionFunction {
class ActorValueInfo;

// stand-in: TESForm (virtuals up to the editor ID getter)
class TESForm {
public:
    virtual ~TESForm();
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
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();  // 1d0

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
};

class ActorValueInfo : public TESForm {};

// stand-in: TESObjectREFR
class TESObjectREFR : public TESForm {};

bool Workshop_IsWorkshopActi(TESObjectREFR* ref);                         // whether the reference is a workshop activator
float Workshop_GetWorkshopResourceDamage(TESObjectREFR* ref, ActorValueInfo* resource);  // the damage to one of its resources

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetWorkshopResourceDamage, condition function)
bool Cmd_GetWorkshopResourceDamage_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef && Workshop_IsWorkshopActi(arData.m_actionRef)) {
        ActorValueInfo* resource = (ActorValueInfo*)apParam1;
        const float damage = resource ? Workshop_GetWorkshopResourceDamage(arData.m_actionRef, resource) : 0.0f;
        afReturnValue = damage;
        if (Script_m_bSystemOutput && resource) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("GetWorkshopResourceDamage: %s >> %0.2f", resource->GetFormEditorID(), damage);
        }
    } else if (Script_m_bSystemOutput && arData.m_actionRef) {
        TESObjectREFR* ref = arData.m_actionRef;
        const uint32_t formID = ref->m_formID;
        ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        log->ConsoleLog_PrintLine("GetWorkshopResourceDamage: %s(%08x) is not a Workshop activator.", ref->GetFormEditorID(), formID);
    }
    return true;
}
}   // namespace ns_Script_GetWorkshopResourceDamageConditionFunction

// @f4 0x1404d9cd0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13722
namespace ns_Script_IsWeaponChargeAttackConditionFunction {
// stand-in: TESObjectWEAP::InstanceData (the weapon data an instance can override)
class WeaponInstanceData {
public:
    virtual ~WeaponInstanceData();

    bool IsChargeAttack() const { return (m_flags >> 9) & 1; }

    volatile long m_refCount;           // 08
    uint8_t pad0c[0x110 - 0x0c];
    uint32_t m_flags;                   // 110
};

// stand-in: TESObjectWEAP
class TESObjectWEAP {
public:
    uint8_t pad00[0x198];
    WeaponInstanceData m_weaponData;    // 198
};

// stand-in: BGSObjectInstance (an object with its instance data)
struct BGSObjectInstance {
    TESObjectWEAP* m_object;            // 00
    WeaponInstanceData* m_instanceData; // 08
};

extern uint32_t BGSEquipIndex_DEFAULT;          // the equip slot of the right hand weapon

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    BGSObjectInstance Actor_GetCurrentWeapon(uint32_t slot);     // the weapon equipped in a slot
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: IsWeaponChargeAttack, condition function)
bool Cmd_IsWeaponChargeAttack_Eval(ConditionCheckParams& arData, void* param1, void* param2, float& afReturnValue)
{
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            BGSObjectInstance weapon = actor->Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
            afReturnValue = weapon.m_object && (weapon.m_instanceData ? weapon.m_instanceData->IsChargeAttack()
                : weapon.m_object->m_weaponData.IsChargeAttack()) ? 1.0f : 0.0f;
            WeaponInstanceData* instanceData = weapon.m_instanceData;
            if (instanceData && _InterlockedDecrement(&instanceData->m_refCount) == 0)
                delete instanceData;
        }
    }
    return true;
}
}   // namespace ns_Script_IsWeaponChargeAttackConditionFunction

// @f4 0x1404d9d70  shared/tesforms/gameplay/TESConditionFunctions.cpp:13742
namespace ns_Script_IsInWorkshopModeConditionFunction {
// stand-in: what a condition function is evaluated on

// stand-in: the workshop mode state
class WorkshopModeState {
public:
    bool UI_GetMenuOpen_BSFixedString(void* menu);     // whether the workshop menu is open in this state
};

extern WorkshopModeState* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;    // the workshop mode state singleton
void* InterfaceStrings_QWorkshopMenu();                  // the workshop menu


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInWorkshopMode, condition function)
bool Cmd_IsInWorkshopMode_Eval(ConditionCheckParams& arData, void* param1, void* param2, float& afReturnValue)
{
    WorkshopModeState* state = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    afReturnValue = state->UI_GetMenuOpen_BSFixedString(InterfaceStrings_QWorkshopMenu()) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsInWorkshopMode: >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsInWorkshopModeConditionFunction

// @f4 0x1404d9e00  shared/tesforms/gameplay/TESConditionFunctions.cpp:13758
namespace ns_Script_IsWeaponChargingHoldAttackConditionFunction {
class Counted
{
public:
    virtual ~Counted();

    volatile long refCount;     // 0x008
    char pad00C[0x110 - 0xc];
    uint32_t flags;             // 0x110
};

struct Primary
{
    char pad000[0x2a8];
    uint32_t flags;             // 0x2A8
};

struct LookupResult
{
    ~LookupResult()
    {
        Counted* held = second;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    Primary* first;   // 0x00
    Counted* second;  // 0x08
};

class Form_Script_IsWeaponChargingHoldAttackConditionFunction
{
public:
    LookupResult Actor_GetCurrentWeapon(uint32_t key);

    char pad00[0x1a];
    uint8_t formType;           // 0x1A
};

extern uint32_t BGSEquipIndex_DEFAULT;

static inline bool FlagBit11(uint32_t flags) { return (flags >> 11) & 1; }
// Condition function: 1 when the subject (form type 0x41) has bit 11 set on its looked-up data, else 0.
bool Script_IsWeaponChargingHoldAttackConditionFunction(Form_Script_IsWeaponChargingHoldAttackConditionFunction** arData, void* parameter1, void* parameter2, float* afReturnValue)
{
    Form_Script_IsWeaponChargingHoldAttackConditionFunction* form = *arData;
    if (form)
    {
        Form_Script_IsWeaponChargingHoldAttackConditionFunction* actor = form->formType == 0x41 ? form : 0;
        if (actor)
        {
            LookupResult weapon = actor->Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
            bool set = weapon.first && (weapon.second ? FlagBit11(weapon.second->flags) : FlagBit11(weapon.first->flags));
            *afReturnValue = set ? 1.0f : 0.0f;
        }
    }
    return true;
}
}   // namespace ns_Script_IsWeaponChargingHoldAttackConditionFunction

// @f4 0x1404d9ea0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13778
namespace ns_Script_IsEncounterAbovePlayerLevelFunction {
extern const float real_3f800000;  // 1.0

struct ActorBase
{
	uint16_t BGSEncounterZone_GetCalcedZoneLevel();  // calculated level

	uint16_t GetLevel()
	{
		uint16_t result = level;
		if (!result)
			result = BGSEncounterZone_GetCalcedZoneLevel();
		return result;
	}

	uint8_t  unk00[0x44];
	uint16_t level;  // 44
};

struct TESObjectREFR
{
	ActorBase* TESObjectREFR_GetEncounterZone();  // actor base
};

struct PlayerLevelSource
{
	uint16_t Actor_GetLevel();  // player level
};

extern PlayerLevelSource* pPlayer_2;

struct ConditionCheckParams
{
	TESObjectREFR* pActionRef;  // 00
};

bool Script_IsEncounterAbovePlayerLevelFunction(ConditionCheckParams& arData, void* a_param1, void* a_param2, float* afReturnValue)
{
	if (arData.pActionRef) {
		ActorBase* base = arData.pActionRef->TESObjectREFR_GetEncounterZone();
		*afReturnValue = (base && base->GetLevel() > pPlayer_2->Actor_GetLevel()) ? real_3f800000 : 0.0f;
	}
	return true;
}
}   // namespace ns_Script_IsEncounterAbovePlayerLevelFunction

// @f4 0x1404d9f20  shared/tesforms/gameplay/TESConditionFunctions.cpp:13800
namespace ns_Script_IsPoweredConditionFunction {

bool Workshop_IsPowered(TESObjectREFR* ref);             // whether a workshop object has power

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPowered, condition function)
bool Cmd_IsPowered_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef) {
        afReturnValue = Workshop_IsPowered(arData.m_actionRef) ? 1.0f : 0.0f;
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("IsPowered: %s >> %0.2f", arData.m_actionRef->GetFormEditorID(), afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_IsPoweredConditionFunction

// @f4 0x1404d9fc0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13825
namespace ns_Script_GetTransmitterDistanceConditionFunction {

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

extern __declspec(thread) bool Script_m_bSystemOutput; // set while console functions should echo their results

struct Reference;
struct Transmitter;

Transmitter* TESObjectREFR_GetHandle(Reference* reference, void* scratch); // the reference's transmitter
float                  RadioManager_GetPlayerDistanceToTransmitter(Transmitter* transmitter);              // its distance

struct ConditionCheckParams
{
    Reference* pActionRef; // 0x00
};

// Console function GetTransmitterDistance.  src: STRING "GetTransmitterDistance >> %0.2f"
bool Script_GetTransmitterDistanceConditionFunction(ConditionCheckParams& arguments, void* apParam1, void* apParam2, float* afReturnValue)
{
    *afReturnValue = 3.402823466e+38f;
    if (arguments.pActionRef)
    {
        uint8_t scratch[8];
        *afReturnValue = RadioManager_GetPlayerDistanceToTransmitter(TESObjectREFR_GetHandle(arguments.pActionRef, scratch));
    }
    if (Script_m_bSystemOutput)
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetTransmitterDistance >> %0.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetTransmitterDistanceConditionFunction

// @f4 0x1404da0f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13878
namespace ns_Script_IsInWaterConditionFunction {
struct TESObjectREFR {
    uint8_t unknown0[0xd8];
    float data_Location_z;
};

struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
};

extern float real_3f800000;
float TESObjectREFR_GetRelevantWaterHeight(TESObjectREFR* obj);

// Reports whether the object's metric exceeds its threshold, writing 1.0 or 0.0 to the out slot.
bool Script_IsInWaterConditionFunction(ConditionCheckParams& arData, void* unused1, void* unused2, float* afReturnValue)
{
    TESObjectREFR* obj = arData.pActionRef;
    float v;
    if (obj && TESObjectREFR_GetRelevantWaterHeight(obj) > obj->data_Location_z)
        v = real_3f800000;
    else
        v = 0.0f;
    *afReturnValue = v;
    return true;
}
}   // namespace ns_Script_IsInWaterConditionFunction

// @f4 0x1404da150  shared/tesforms/gameplay/TESConditionFunctions.cpp:13893
namespace ns_Script_IsUnderWaterConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form fields used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESObjectREFR* m_baseObject;        // e0
};


// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsUnderWater() const { return (m_flags43C >> 31) & 1; }
    bool IsProtected() const { return (m_flags43C >> 19) & 1; }

    uint8_t padE8[0x300 - 0xe8];
    AIProcess* m_currentProcess;        // 300
    uint8_t pad308[0x43c - 0x308];
    uint32_t m_flags43C;                // 43c
};

// the reference as an actor, or null
inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref ? ref->AsActor() : 0;
}

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: IsUnderWater, condition function)
bool Cmd_IsUnderWater_Eval(ConditionCheckParams& arData, void* param1, void* param2, float& afReturnValue)
{
    Actor* actor = AsActor(arData.m_actionRef);
    if (actor)
        afReturnValue = actor->IsUnderWater() ? 1.0f : 0.0f;
    return true;
}
}   // namespace ns_Script_IsUnderWaterConditionFunction

// @f4 0x1404da360  shared/tesforms/gameplay/TESConditionFunctions.cpp:13976
namespace ns_Script_PathingRequestedFastTurnFunction {
struct TESForm {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

// The part of an actor that runs its behavior.
struct AIProcess {
    bool AIProcess_GetPathingRequestedQuickTurn();
};

struct Actor : TESForm {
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t pSinksA_pBuffer;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    AIProcess* process;
};


// What a condition function is run on.
struct ConditionSubject {
    TESForm* reference;
};

void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

// Whether the calling thread echoes condition results to the console.
extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Condition function: 1 when the subject is an actor (form type 0x41) whose process answers yes to
// AIProcess_GetPathingRequestedQuickTurn, else 0.  A subject that is missing or not an actor is reported on the console.
// src: STRING "UseFastTurnInPlaceFunction >> %0.2f"
bool UseFastTurnInPlaceFunction(ConditionSubject* arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    TESForm* reference = arData->reference;
    if (reference) {
        Actor* actor = reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
        if (actor) {
            *afReturnValue = actor->process && actor->process->AIProcess_GetPathingRequestedQuickTurn() ? 1.0f : 0.0f;
            if (Script_m_bSystemOutput) {
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "UseFastTurnInPlaceFunction >> %0.2f", *afReturnValue);
            }
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "UseFastTurnInPlaceFunction: Reference is not an actor");
        }
    } else {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "UseFastTurnInPlaceFunction: No reference passed in");
    }
    return true;
}
}   // namespace ns_Script_PathingRequestedFastTurnFunction

// @f4 0x1404da420  shared/tesforms/gameplay/TESConditionFunctions.cpp:14012

extern __declspec(thread) bool HitData_bPredictingBaseDamage;     // set while an entry point computes base damage


// src: string in the executable (console command table: EPIsCalculatingBaseDamage, condition function)
bool Cmd_EPIsCalculatingBaseDamage_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = HitData_bPredictingBaseDamage ? 1.0f : 0.0f;
    return true;
}

// @f4 0x1404da460  shared/tesforms/gameplay/TESConditionFunctions.cpp:14026
namespace ns_Script_GetReanimatingConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    bool IsReanimating() const { return (m_flags134 & 1) != 0; }

    uint8_t pad20[0x134 - 0x20];
    uint32_t m_flags134;                // 134 (bit 0: reanimating)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetReanimating, condition function)
bool Cmd_GetReanimating_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = AsActor(arData.m_actionRef);
    afReturnValue = actor && actor->IsReanimating() ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetReanimating >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetReanimatingConditionFunction

// @f4 0x1404da4e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:14047
namespace ns_Script_IsInRobotWorkbenchConditionFunction {
class Actor;

// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}
    bool operator==(const ObjectRefHandle& other) const { return m_handle == other.m_handle; }

    uint32_t m_handle;                  // 00
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();    // the handle of this reference
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
};

bool BuildABot_QEnabled();                                       // whether the robot workbench menu is open
ObjectRefHandle BuildABot_QBuildRobot();       // the handle of the robot the workbench edits

extern Actor* TESObjectREFR_pPlayerRefr;                        // the player actor

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInRobotWorkbench, condition function)
bool Cmd_IsInRobotWorkbench_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    afReturnValue = (BuildABot_QEnabled() && actor && (actor == TESObjectREFR_pPlayerRefr
        || actor->GetHandle() == BuildABot_QBuildRobot())) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("IsInRobotWorkbench >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsInRobotWorkbenchConditionFunction

// @f4 0x1404da5c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5846
namespace ns_Script_ClearCachedValues {
extern int fInFaction;
extern int fIsPlayableRace;
extern void* pFaction;
extern void* pInFactionRef;
extern void* pOPTidobj;
extern void* pOPTidref;
extern void* pOPTvoice;
extern void* pOPTvoiceref;
extern void* pIsPlayableRaceRef;

int Script_ClearCachedValues()
{
    pFaction = 0;
    pInFactionRef = 0;
    fInFaction = 0;
    pOPTidobj = 0;
    pOPTidref = 0;
    pOPTvoice = 0;
    pOPTvoiceref = 0;
    pIsPlayableRaceRef = 0;
    fIsPlayableRace = 0;
    return 0;
}
}   // namespace ns_Script_ClearCachedValues

// @f4 0x1404da610  shared/tesforms/character/BGSEquipSlot.h:67
void* TESConditionFunctions_lambda_c8ef73ce_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1404da620  shared/tesforms/character/BGSEquipSlot.h:67
// Compares a doubly-dereferenced pointer with a field of another object. // src: reasoned name

int TESConditionFunctions_lambda_c8ef73ce_operator_call(void* self, void* other)
{
    void* p = *(void**)self;
    p = *(void**)p;
    return *(void* *)&((fields::BGSEquipSlot *)other)->pConditionActorValue != p;
}

// @f4 0x1404da640  game/ai/AIProcess.h:1380
void* TESConditionFunctions_lambda_82386431_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1404da650  game/ai/AIProcess.h:1380
namespace ns_TESConditionFunctions_lambda_82386431_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESConditionFunctions_lambda_82386431_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionFunctions_lambda_82386431_operator_call
