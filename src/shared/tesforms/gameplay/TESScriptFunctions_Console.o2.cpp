// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "TESObjectREFR.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include <functional>
#include <stdlib.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <type_traits>
#include <memory>
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <atomic>
#include <xutility>
#include "shared/BSBitReader.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/CallbackCapture.h"
#include "shared/CallbackImpl.h"
#include "shared/CallbackOwner.h"
#include "shared/ConsoleLog.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/FixedString.h"
#include "shared/ForEachReferenceFunc.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/Group.h"
#include "shared/ManagedObject.h"
#include "shared/NiBinaryStream.h"
#include "shared/OwnerStandIn.h"
#include "shared/ReferenceHandle.h"
#include "shared/Scratch.h"
#include "shared/ScriptArrayCallbackFunction.h"
#include "shared/SortedRange.h"
#include "shared/Sorter.h"
#include "shared/ThreadScrapAllocatorCopy.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/VirtualObject.h"
#include "shared/VtableObject.h"
#include "BSReadWriteLock.h"
#include "shared/RefCounted.h"
#include "shared/RefObject.h"
#include "shared/NiColor.h"
#include "Actor.h"
#include "BSTEventSink.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/NiColorA.h"
#include "ENUM_FORM_ID.h"
#include "BaseFormComponent.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "shared/RefCountedObject.h"
#include "types/Script.h"
#include "types/BGSBaseAlias.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/TESObjectCELL.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"
#include "types/TESFullName.h"
#include "types/PositionPlayerEvent.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSEquipSlot.h"
#include "types/INSTANCE_FILTER.h"
#include "types/NiStream.h"
#include "types/NiCamera.h"
#include "types/GridCellArray.h"
#include "shared/ReadWriteLock.h"
#include "enums/BSContainer.h"
#include "enums/BSResource.h"
#include "enums/BSVisit.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "enums/QUEST_OBJECTIVE_STATE.h"
#include "enums/Workshop.h"
#include "types/BSShaderManager.h"
#include "types/ConsoleData.h"

// @f4 0x14052d6b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12472
// Always true (a trivial override).
bool Script_DumpNiUpdatesFunction()
{
    return true;
}

// @f4 0x14052d6c0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:13916
namespace ns_Script_PrecomputedLOSGenerationFunction {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

extern void* BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator;  // the precomputed line-of-sight debug target (set to the default below when empty)
extern void* BSTSingletonSDMOpStaticBuffer_BGSLOSGenerator_QBuffer_cBuffer;  // the default precomputed line-of-sight debug object

// src: STRING "PrecomputedLOSGeneration" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), makes
// sure the debug target is set, and reports "Invalid command".
bool Cmd_PrecomputedLOSGeneration_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                          ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char pinput[3][512] = { "", "", "" };
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                       pinput[0], pinput[1], pinput[2])) {
        return false;
    }
    char pfullInput[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (pinput[i][0]) {
            if (pfullInput[0]) {
                strcat_s(pfullInput, sizeof(pfullInput), " ");
            }
            strcat_s(pfullInput, sizeof(pfullInput), pinput[i]);
        }
    }
    void* target = &BSTSingletonSDMOpStaticBuffer_BGSLOSGenerator_QBuffer_cBuffer;
    if (BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator) {
        target = BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator;
    }
    BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator = target;
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Invalid command");
    return true;
}
}   // namespace ns_Script_PrecomputedLOSGenerationFunction

// @f4 0x14052d870  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:13952
namespace ns_Script_PrecomputedLOSDebugFunction {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

extern void* BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator;  // the precomputed line-of-sight debug target

// src: STRING "PrecomputedLOSDebug" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), and
// reports "Invalid command" when the precomputed line-of-sight debug target is set.
bool Cmd_PrecomputedLOSDebug_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                          ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char pinput[3][512] = { "", "", "" };
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                       pinput[0], pinput[1], pinput[2])) {
        return false;
    }
    char pfullInput[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (pinput[i][0]) {
            if (pfullInput[0]) {
                strcat_s(pfullInput, sizeof(pfullInput), " ");
            }
            strcat_s(pfullInput, sizeof(pfullInput), pinput[i]);
        }
    }
    if (BSTSingletonSDMBase_pinstanceS_BGSLOSGenerator) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Invalid command");
    }
    return true;
}
}   // namespace ns_Script_PrecomputedLOSDebugFunction

// @f4 0x14052da00  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:13994
namespace ns_Script_GenerateCoverEdgesFunction {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

extern void* BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator;  // the cover edge debug target (set to the default below when empty)
extern void* BSTSingletonSDMOpStaticBuffer_NavMeshCoverGenerator_QBuffer_cBuffer;  // the default cover edge debug object

// src: STRING "GenerateCoverEdges" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), makes
// sure the debug target is set, and reports "Invalid command".
bool Cmd_GenerateCoverEdges_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                          ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char pinput[3][512] = { "", "", "" };
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                       pinput[0], pinput[1], pinput[2])) {
        return false;
    }
    char pfullInput[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (pinput[i][0]) {
            if (pfullInput[0]) {
                strcat_s(pfullInput, sizeof(pfullInput), " ");
            }
            strcat_s(pfullInput, sizeof(pfullInput), pinput[i]);
        }
    }
    void* target = &BSTSingletonSDMOpStaticBuffer_NavMeshCoverGenerator_QBuffer_cBuffer;
    if (BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator) {
        target = BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator;
    }
    BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator = target;
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Invalid command");
    return true;
}
}   // namespace ns_Script_GenerateCoverEdgesFunction

// @f4 0x14052dbb0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:14031
namespace ns_Script_GenerateCoverDebugFunction {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

extern void* BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator;  // the cover edge debug target

// src: STRING "GenerateCoverDebug" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), and
// reports "Invalid command" when the cover edge debug target is set.
bool Cmd_GenerateCoverDebug_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                          ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char pinput[3][512] = { "", "", "" };
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                       pinput[0], pinput[1], pinput[2])) {
        return false;
    }
    char pfullInput[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (pinput[i][0]) {
            if (pfullInput[0]) {
                strcat_s(pfullInput, sizeof(pfullInput), " ");
            }
            strcat_s(pfullInput, sizeof(pfullInput), pinput[i]);
        }
    }
    if (BSTSingletonSDMBase_pinstanceS_NavMeshCoverGenerator) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Invalid command");
    }
    return true;
}
}   // namespace ns_Script_GenerateCoverDebugFunction

// @f4 0x14052dd40  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:13431
namespace ns_Script_SetPathSprinting {

// The engine log.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Writes one line to the log.  src: reasoned name
extern "C" void ConsoleLog_PrintLine(void* aLog, const char* aMessage);

// Parses the parameters of the call.  src: reasoned name
extern "C" bool Script_ParseParameters(void* aFirst, unsigned int aStackId, void* aThird,
                              void* aActor, void* aArg0, void* aArg1, void* aArg2,
                              int* aOut);

// Returns the address of the actor's movement field.  src: reasoned name
extern "C" void** Actor_QMovementControllerNPC(void* aActor);

// Sets the sprinting flag on the movement controller.  src: reasoned name
extern "C" void MovementControllerNPC_SetSprinting(void* aMovement, bool aSprinting);

// Sets whether the actor's path is a sprint.
// src: reasoned name
bool Script_SetPathSprinting(void* apParameters, unsigned int apCompiledParams, TESObjectREFR* aResult,
                   void* apContainer, void* apScript, void* apScriptLocals, void* afReturnValue,
                   void* auiOffset)
{
    int sprinting = 0;
    TESObjectREFR* actor = (aResult->cFormType == 0x41) ? aResult : NULL;
    const char* message;

    if (actor != NULL)
    {
        if (Script_ParseParameters(apParameters, apCompiledParams, auiOffset, aResult, apContainer, apScript, apScriptLocals, &sprinting))
        {
            if (*Actor_QMovementControllerNPC(aResult) != NULL)
            {
                MovementControllerNPC_SetSprinting(*Actor_QMovementControllerNPC(aResult), sprinting != 0);
                return true;
            }
            message = "SetPathSprinting - Actor has no movement controller";
        }
        else
        {
            message = "SetPathSprinting - Could not parse parameters";
        }
    }
    else
    {
        message = "SetPathSprinting - Must be called on an actor";
    }

    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, message);
    return true;
}
}   // namespace ns_Script_SetPathSprinting

// @f4 0x14052de00  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:13473
namespace ns_Script_ToggleMotionDriven {
// src: PC_PDB_2019 0x14052de00


class Script;

class IMovementMotionDrivenControl {
public:
    virtual void unk00();
    virtual void SetAnimationDriven();
    virtual void SetMotionDriven();
    virtual void SetAnimationDrivenAllowRotation();
    virtual bool GetMotionDriven();
};

class MovementControllerNPC {
public:
    virtual void DeleteThis(int auiFlags);
    virtual void RegisterInterface();
    virtual void unk10();
    virtual IMovementMotionDrivenControl* unk18(void* apArg);
    virtual bool UnregisterInterface();

    long refCount;
};

struct ControllerHolder {
    MovementControllerNPC* m_pObject;
};

class Script {
public:
    static bool ToggleMotionDriven(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                   Script* apScript, ScriptLocals* apScriptLocals,
                                   float& arfReturnValue, unsigned int& aruiOffset);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern uint8_t IMovementMotionDrivenControl_TypeString;
extern const char str_ToggleMotionDriven_actor_movement_is_now[];
extern const char str_ToggleMotionDriven_actor_movement_is_now_2[];
extern const char str_ToggleMotionDriven_invalid_parameters[];
extern const char str_ToggleMotionDriven_Could_not_parse_param[];
extern const char str_ToggleMotionDriven_Must_be_called_on_an[];

extern "C" bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              unsigned int& aruiOffset, TESObjectREFR* apRefObject,
                              TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, unsigned int* apuiMotionType);
extern "C" ControllerHolder* Actor_QMovementControllerNPC(TESObjectREFR* apRefObject);
extern "C" void ConsoleLog_PrintLine(ConsoleLog* apConsole, const char* apMessage);

bool Script::ToggleMotionDriven(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals,
                                float& arfReturnValue, unsigned int& aruiOffset)
{
    unsigned int imotionType = 2;
    TESObjectREFR* pActor = (apRefObject->cFormType == 0x41) ? apRefObject : 0;

    if (pActor) {
        if (Script_ParseParameters(apParameters, apCompiledParams, aruiOffset, apRefObject, apContainer,
                          apScript, apScriptLocals, &imotionType)) {
            ControllerHolder* pHolder = Actor_QMovementControllerNPC(apRefObject);
            MovementControllerNPC* pController = pHolder->m_pObject;
            if (pHolder->m_pObject)
                _InterlockedIncrement(&pHolder->m_pObject->refCount);

            IMovementMotionDrivenControl* pMotion = 0;
            if (pController)
                pMotion = pController->unk18(&IMovementMotionDrivenControl_TypeString);

            if (pMotion && imotionType <= 2) {
                if (imotionType == 1)
                    pMotion->SetMotionDriven();
                else if (imotionType == 0)
                    pMotion->SetAnimationDriven();
                else if (imotionType == 2) {
                    if (pMotion->GetMotionDriven())
                        pMotion->SetAnimationDriven();
                    else
                        pMotion->SetMotionDriven();
                }

                if (pMotion->GetMotionDriven())
                    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_ToggleMotionDriven_actor_movement_is_now);
                else
                    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_ToggleMotionDriven_actor_movement_is_now_2);
            } else {
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_ToggleMotionDriven_invalid_parameters);
            }

            if (pController && _InterlockedDecrement(&pController->refCount) == 0)
                pController->DeleteThis(1);
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_ToggleMotionDriven_Could_not_parse_param);
        }
    } else {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_ToggleMotionDriven_Must_be_called_on_an);
    }
    return true;
}
}   // namespace ns_Script_ToggleMotionDriven

// @f4 0x14052df90  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:13539
namespace ns_Script_ToggleControlsDriven {
class Unknown_Script;
class Unknown_Locals;

// The reference the command runs on; formType at 0x1a (0x41 for an actor).
class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// The movement controller; the class is not identified yet.
class LocalUnknown {
public:
    void MovementControllerNPC_SetAIDriven();
    void MovementControllerNPC_SetControlsDriven();
    bool MovementControllerNPC_GetControlsDriven();
};

// A pointer to the movement controller; the class is not identified yet.
struct Unknown {
    LocalUnknown* unk00;
};

Unknown* Actor_QMovementControllerNPC(TESObjectREFR* actor);

bool Script_ParseParameters(const void* parameters, const char* data, uint32_t* offset, TESObjectREFR* object,
                   TESObjectREFR* container, Unknown_Script* script, Unknown_Locals* locals, ...);

// The console; the class is not identified yet.
class UnknownType {
public:
    void ConsoleLog_PrintLine(const char* format, ...);
};

extern UnknownType* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

class UnknownCopy {
public:
    void PlayerCamera_SetCameraTarget(TESObjectREFR* actor);
};

extern UnknownCopy* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern TESObjectREFR* pPlayer_2;

// Console command ToggleControlsDriven: 0 or 1 sets the actor's movement controls-driven or AI-driven, 2 toggles it.
// src: strings
bool Script_ToggleControlsDriven(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* object, TESObjectREFR* apContainer,
                   Unknown_Script* apScript, Unknown_Locals* apScriptLocals, double* arfReturnValue, unsigned int& aruiOffset)
{
    uint32_t mode = 2;
    TESObjectREFR* actor = object->cFormType == 0x41 ? object : nullptr;
    if (actor) {
        if (Script_ParseParameters(apParameters, apCompiledParams, &aruiOffset, object, apContainer, apScript, apScriptLocals, &mode)) {
            if (Actor_QMovementControllerNPC(actor)->unk00) {
                if (mode <= 2) {
                    if (mode == 1) {
                        Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_SetControlsDriven();
                        BSTSingletonSDMBase_pinstanceS_PlayerCamera->PlayerCamera_SetCameraTarget(actor);
                    } else if (mode == 0) {
                        Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_SetAIDriven();
                        BSTSingletonSDMBase_pinstanceS_PlayerCamera->PlayerCamera_SetCameraTarget(pPlayer_2);
                    } else if (mode == 2) {
                        if (Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_GetControlsDriven()) {
                            Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_SetAIDriven();
                            BSTSingletonSDMBase_pinstanceS_PlayerCamera->PlayerCamera_SetCameraTarget(pPlayer_2);
                        } else {
                            Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_SetControlsDriven();
                            BSTSingletonSDMBase_pinstanceS_PlayerCamera->PlayerCamera_SetCameraTarget(actor);
                        }
                    }
                    if (Actor_QMovementControllerNPC(actor)->unk00->MovementControllerNPC_GetControlsDriven()) {
                        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("ToggleControlsDriven - actor movement is now controls-driven");
                    } else {
                        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("ToggleControlsDriven - actor movement is now AI-driven");
                    }
                } else {
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("ToggleControlsDriven - invalid parameters");
                }
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("ToggleControlsDriven - Actor has no movement controller");
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("ToggleControlsDriven - Could not parse parameters");
        }
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("ToggleControlsDriven - Must be called on an actor");
    }
    return true;
}
}   // namespace ns_Script_ToggleControlsDriven

// @f4 0x14052e0f0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17508
namespace ns_Script_IsolateRenderingFunction {
struct SceneNode;
struct SceneReference;
struct SceneObject;

struct SceneReferenceDispatch {
    void (*otherMethods[140])();
    SceneObject* (*getObject)(SceneReference*);
};

struct SceneReference {
    const SceneReferenceDispatch* dispatch;
};

struct SceneObjectDispatch {
    void (*otherMethods[6])();
    SceneNode* (*getNode)(SceneObject*);
};

struct SceneObject {
    const SceneObjectDispatch* dispatch;
    uint8_t objectState[0x100];
    uint64_t flags : 32;

    bool IsPreviewable() const
    {
        return (static_cast<uint8_t>(flags >> 14) & 1) ? true : false;
    }
};

extern SceneNode* BSShaderProperty_pIsolateFadeNode;

bool Script_IsolateRenderingFunction(void*, void*, SceneReference* apRefObject)
{
    if (apRefObject) {
        SceneObject* object = apRefObject->dispatch->getObject(apRefObject);
        if (object && object->IsPreviewable()) {
            BSShaderProperty_pIsolateFadeNode = object->dispatch->getNode(object);
            if (BSShaderProperty_pIsolateFadeNode) {
                return true;
            }
        }
    }
    BSShaderProperty_pIsolateFadeNode = nullptr;
    return true;
}
}   // namespace ns_Script_IsolateRenderingFunction

// @f4 0x14052e150  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17539
// Always true (a trivial override).
bool Script_ToggleWaterCurrentGeometryFunction()
{
    return true;
}

// @f4 0x14052e160  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17376
// Always true (a trivial override).
bool Script_ExportInventoryItemInfoFunction()
{
    return true;
}

// @f4 0x14052e260  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17061
namespace ns_Script_StopPapyrusScriptProfile {
void* memset_2(void* dest, int value, unsigned __int64 count) throw();


class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    const char* data;
};

namespace GameScript
{
class Profiler
{
public:
    void UnregisterScriptForProfile(const BSFixedString& arScriptName) throw();
};
}

class GameVM
{
public:
    GameScript::Profiler* GetProfiler();
};

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...) throw();
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Papyrus_profiling_is_disabled_profile_re[];

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* params, const char* compiled, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* locals, ...) throw();

    // src: PC_PDB_2019 0x14052e260
    static bool StopPapyrusScriptProfile(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                         TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                         ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

bool Script::StopPapyrusScriptProfile(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                      ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char pscriptName[512];
    memset_2(pscriptName, 0, sizeof(pscriptName));
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, pscriptName))
        return false;
    GameScript::Profiler* profiler = BSTSingletonSDMBase_pinstanceS_GameVM->GetProfiler();
    if (profiler)
    {
        profiler->UnregisterScriptForProfile(BSFixedString(pscriptName));
    }
    else
    {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Papyrus_profiling_is_disabled_profile_re);
    }
    return true;
}
}   // namespace ns_Script_StopPapyrusScriptProfile

// @f4 0x14052e350  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17091
namespace ns_Script_StartPapyrusFormProfile {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PapyrusProfiler;

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

// Turns objects into Papyrus handles; slots 6 (vtable offset 0x30) and 7 (0x38) are the ones used.
class IObjectHandlePolicy {
public:
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual uint64_t EmptyHandle();                                                // 6
    virtual uint64_t GetHandleForObject(uint32_t formType, const TESForm* form);  // 7
};

// The Papyrus virtual machine as used here: reference-counted (count at +8), object handle policy at slot 51
// (vtable offset 0x198).
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Unk22();
    virtual void Unk23();
    virtual void CreateStruct();
    virtual void Unk25();
    virtual void Unk26();
    virtual void BindNativeMethod();
    virtual void Unk28();
    virtual void Unk29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk37();
    virtual void Unk38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk45();
    virtual void Unk46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();  // 51

    volatile long refCount;  // 08
};

PapyrusProfiler* GameVM_GetProfiler(void* gameVM);                    // the profiler, or NULL when profiling is off
void GameScript_Profiler_RegisterObjectForProfile(PapyrusProfiler* profiler, uint64_t handle);    // starts profiling an object

// src: STRING "StartPapyrusFormProfile" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Starts Papyrus profiling for the given form, holding a reference on the virtual machine while it gets the handle.
bool Cmd_StartPapyrusFormProfile_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                         TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                         ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* pform = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pform)) {
        return false;
    }
    if (pform) {
        PapyrusProfiler* profiler = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
        if (profiler) {
            IVirtualMachine* vm = NULL;
            IVirtualMachine* shared = *reinterpret_cast<IVirtualMachine**>(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_GameVM) + 0xB0);
            if (shared) {
                vm = shared;
                _InterlockedIncrement(&vm->refCount);
            }
            GameScript_Profiler_RegisterObjectForProfile(profiler, vm->GetObjectHandlePolicy()->GetHandleForObject(reinterpret_cast<const uint8_t*>(pform)[0x1A], pform));
            if (_InterlockedExchangeAdd(&vm->refCount, -1) - 1 == 0) {
                delete vm;
            }
            return true;
        }
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Papyrus profiling is disabled - profile request ignored");
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Can't profile a nullptr object");
    }
    return true;
}
}   // namespace ns_Script_StartPapyrusFormProfile

// @f4 0x14052e460  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17131
namespace ns_Script_StopPapyrusFormProfile {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PapyrusProfiler;

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

// Turns objects into Papyrus handles; slots 6 (vtable offset 0x30) and 7 (0x38) are the ones used.
class IObjectHandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();                                                // 6
    virtual uint64_t GetHandleForObject(uint32_t formType, const TESForm* form);  // 7
};

// The Papyrus virtual machine as used here: reference-counted (count at +8), object handle policy at slot 51
// (vtable offset 0x198).
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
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
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();  // 51

    volatile long refCount;  // 08
};

PapyrusProfiler* GameVM_GetProfiler(void* gameVM);                    // the profiler, or NULL when profiling is off
void GameScript_Profiler_UnregisterObjectForProfile(PapyrusProfiler* profiler, uint64_t handle);    // stops profiling an object

// src: STRING "StopPapyrusFormProfile" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Stops Papyrus profiling for the given form, holding a reference on the virtual machine while it gets the handle.
bool Cmd_StopPapyrusFormProfile_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                         TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                         ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESForm* pform = NULL;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pform)) {
        return false;
    }
    if (pform) {
        PapyrusProfiler* profiler = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
        if (profiler) {
            IVirtualMachine* vm = NULL;
            IVirtualMachine* shared = *reinterpret_cast<IVirtualMachine**>(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_GameVM) + 0xB0);
            if (shared) {
                vm = shared;
                _InterlockedIncrement(&vm->refCount);
            }
            GameScript_Profiler_UnregisterObjectForProfile(profiler, vm->GetObjectHandlePolicy()->GetHandleForObject(reinterpret_cast<const uint8_t*>(pform)[0x1A], pform));
            if (_InterlockedExchangeAdd(&vm->refCount, -1) - 1 == 0) {
                delete vm;
            }
            return true;
        }
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Papyrus profiling is disabled - profile request ignored");
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Can't profile a nullptr object");
    }
    return true;
}
}   // namespace ns_Script_StopPapyrusFormProfile

// @f4 0x14052e8b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17272
namespace ns_Script_TogglePapyrusGlobalProfiler {
struct ScriptProfiler;
struct ConsoleLog;

struct IVirtualMachine
{
    virtual void Destroy(unsigned flags) throw();
    long referenceCount;
};

struct ScriptRuntime
{
    uint8_t state[0xb0];
    IVirtualMachine* interface;
};

extern ScriptRuntime* BSTSingletonSDMBase_pinstanceS_GameVM;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Papyrus_profiling_is_disabled_profile_re[];

ScriptProfiler* GameVM_GetProfiler(ScriptRuntime* runtime);
bool GameScript_Profiler_IsGlobalProfiling(ScriptProfiler* profiler) throw();
void GameScript_Profiler_GlobalProfiling(ScriptProfiler* profiler, bool enabled) throw();
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...) throw();

struct ScriptInterfaceReference
{
    IVirtualMachine* retained;

    explicit ScriptInterfaceReference(IVirtualMachine* target) throw() : retained(0)
    {
        if (target)
        {
            retained = target;
            _InterlockedIncrement(&target->referenceCount);
        }
    }
    void Release() throw()
    {
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0)
            retained->Destroy(1);
    }
};

bool Script_TogglePapyrusGlobalProfiler()
{
    ScriptProfiler* profiler = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
    if (profiler)
    {
        ScriptInterfaceReference reference(BSTSingletonSDMBase_pinstanceS_GameVM->interface);

        const bool enabled = !GameScript_Profiler_IsGlobalProfiling(profiler);
        GameScript_Profiler_GlobalProfiling(profiler, enabled);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Papyrus global profiling >> %s",
            enabled ? "Started" : "Stopped");
        reference.Release();

    }
    else
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Papyrus_profiling_is_disabled_profile_re);
    }
    return true;
}
}   // namespace ns_Script_TogglePapyrusGlobalProfiler

// @f4 0x14052e990  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17305
namespace ns_Script_ReloadPapyrusScript {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
struct ScriptReloadEntry {
    void* owner;
    void* value;
};

struct ScriptReloadState {
    uint32_t flags;
    uint32_t entryCount;
    uint32_t previousCount;
    uint32_t currentCount;
    void* descriptor;
    void* owner;
    ScriptReloadEntry* entries;
};

struct ScriptReloadContext {
    void* result;
    ScriptReloadState state;
};

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern unsigned char BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy;
extern const char str_u_scripts_successfully_reloaded_u_failed[];

bool Script_ParseParameters(void* manager, const char* name, void* setting, void* listener, void* context, void* options,
                   void* output, char* path);
void ConsoleLog_PrintLine(void* console, const char* format, ...);
void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool useAlignedAlloc);
void* BSFixedString_ctor_char(void* value, char* path);
void BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(ScriptReloadState* state, void* begin, void* end);
void BSFixedString_dtor(void* value);
void GameVM_ReloadScripts(void* manager, void* result, bool reload, uint32_t* succeeded, uint32_t* failed);
void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(ScriptReloadState* state);

// Console command: reloads the named script and the scripts related to it, then prints how many reloaded.
bool Script_ReloadPapyrusScript(void* apParameters, const char* apCompiledParams, void* apRefObject, void* apContainer, void* apScript, void* apScriptLocals,
                   void* afReturnValue, void* auiOffset)
{
    char pscriptName[512];
    memset(pscriptName, 0, sizeof(pscriptName));
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pscriptName))
        return false;

    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Reloading %s and related scripts...", pscriptName);

    uint32_t uisuccessCount = 0;
    uint32_t uifailCount = 0;
    ScriptReloadContext kscriptList;
    kscriptList.state.entryCount = 1;
    kscriptList.state.previousCount = 1;
    kscriptList.state.currentCount = 1;
    kscriptList.state.descriptor = &BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    kscriptList.state.entries = static_cast<ScriptReloadEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 16, 0, false));
    if (kscriptList.state.entries) {
        uint32_t remaining = kscriptList.state.entryCount;
        if (remaining != 0) {
            void** value = &kscriptList.state.entries->value;
            do {
                *value = 0;
                value += 2;
                --remaining;
            } while (remaining != 0);
        }
    }

    void* pathValue;
    void* value = BSFixedString_ctor_char(&pathValue, pscriptName);
    BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(&kscriptList.state, value, value);
    BSFixedString_dtor(&pathValue);

    GameVM_ReloadScripts(BSTSingletonSDMBase_pinstanceS_GameVM, &kscriptList.result, true, &uisuccessCount, &uifailCount);
    if (uifailCount != 0)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_u_scripts_successfully_reloaded_u_failed, uisuccessCount, uifailCount);
    else
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "%u scripts successfully reloaded", uisuccessCount);

    BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(&kscriptList.state);
    return true;
}
}   // namespace ns_Script_ReloadPapyrusScript

// @f4 0x14052eb60  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17454
// Always true (a trivial override).
bool Script_ToggleCollisionMesh()
{
    return true;
}

// @f4 0x14052eb70  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17469
// Always true (a trivial override).
bool Script_ToggleHavokStepOverlay()
{
    return true;
}

// @f4 0x14052eb80  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:14965
// Always true (a trivial override).
bool Script_ClearAchievement()
{
    return true;
}

// @f4 0x14052eb90  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17719
struct Script_ForceGameReset_State
{
    uint8_t unk00[0x25];
    bool    first;  // 0x25
    bool    second; // 0x26
};

extern Script_ForceGameReset_State* appMain;

// Reasoned: a console/script command that sets two flags of the global state.
bool Script_ForceGameReset()
{
    Script_ForceGameReset_State* state = appMain;
    state->first = true;
    state->second = true;
    return true;
}

// @f4 0x14052ebb0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17743
namespace ns_Script_ForceCloseFiles {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void TESDataHandler_CloseAllTES(void*, bool);

bool Script_ForceCloseFiles()
{
    TESDataHandler_CloseAllTES(BSTSingletonSDMBase_pinstanceS_TESDataHandler, true);
    return true;
}
}   // namespace ns_Script_ForceCloseFiles

// @f4 0x14052ebd0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17769
namespace ns_Script_HotLoadPlugin {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;
struct ReferenceList;
struct TESDataHandler;

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

bool Script_ParseParameters(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ReferenceList* references, char* pluginName);
void TESDataHandler_HotLoadPlugin(TESDataHandler* handler, const char* pluginName);
void TESDataHandler_CloseAllTES(TESDataHandler* handler, bool refresh);

bool Script_HotLoadPlugin(const ConditionParameters* apParameters, const uint8_t* apCompiledParams,
    ObjectReference* apRefObject, ConditionSource* apContainer, ConditionState* apScript,
    ReferenceList* apScriptLocals, float*, unsigned int& auiOffset)
{
    char pluginName[512];
    if (Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript, apScriptLocals, pluginName))
    {
        TESDataHandler_HotLoadPlugin(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pluginName);
        TESDataHandler_CloseAllTES(BSTSingletonSDMBase_pinstanceS_TESDataHandler, true);
        return true;
    }
    return false;
}
}   // namespace ns_Script_HotLoadPlugin

// @f4 0x14052ec50  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17807
namespace ns_Script_GenerateBendableSpline {
// NiPoint3::ZERO, the engine's shared origin  // src: PDB 1.10.155
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class BSTextureSet;
class Script;



NiNode* NiNode_ctor(NiNode* apObject, unsigned int auiFlags);   // NiNode::NiNode

namespace BSProceduralGeometry
{
    namespace BendableSpline
    {
        struct GenerationParams
        {
            NiPoint3 StartPos;               // 0x00
            NiPoint3 EndPos;                 // 0x0c
            float fThickness;                // 0x18
            float fSegmentLength;            // 0x1c
            float fSegmentLengthMult;        // 0x20
            float fSlack;                    // 0x24
            float fFlexibility;              // 0x28
            float fWindSensibility;          // 0x2c
            bool bEndDetached;               // 0x30
            float fNumTiles;                 // 0x34
            NiColor Color;                   // 0x38
            unsigned __int16 usNumSlices;    // 0x44
            unsigned __int8 ucBendAxis;      // 0x46
            bool bScaleTextureCoords;        // 0x47
        };

        void CreateInstance(NiNode* apNode, GenerationParams const& aParams, BSTextureSet* apTextureSet, bool abUnused1, bool abUnused2);   // 0x141cd9200
    }
}

class Script
{
public:
    static bool ParseParameters(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);   // 0x1404e37d0
    static bool GenerateBendableSpline(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);   // src: PC_PDB_2019 0x14052ec50
};

bool Script::GenerateBendableSpline(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fthickness = 0.0f;
    float fslack = 0.0f;
    NiPoint3 startPos;
    startPos.x = NiPoint3_ZERO;
    startPos.y = NiPoint3_ZERO_y;
    startPos.z = NiPoint3_ZERO_z;
    NiPoint3 endPos;
    endPos.x = NiPoint3_ZERO;
    endPos.y = NiPoint3_ZERO_y;
    endPos.z = NiPoint3_ZERO_z;

    if (!Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                                 apScriptLocals, &startPos.x, &startPos.y, &startPos.z, &endPos.x, &endPos.y, &endPos.z,
                                 &fthickness, &fslack))
        return false;

    BSProceduralGeometry::BendableSpline::GenerationParams Params;
    Params.fSegmentLength = 0.0f;
    Params.fSegmentLengthMult = 1.0f;
    Params.fFlexibility = 0.0f;
    Params.fWindSensibility = 0.0f;
    Params.bEndDetached = false;
    Params.fNumTiles = 1.0f;
    Params.Color.r = 0.1f;
    Params.Color.g = 0.1f;
    Params.Color.b = 0.1f;
    Params.StartPos.x = startPos.x;
    Params.StartPos.y = startPos.y;
    Params.StartPos.z = startPos.z;
    Params.EndPos.x = endPos.x;
    Params.EndPos.y = endPos.y;
    Params.EndPos.z = endPos.z;
    Params.usNumSlices = 4;
    Params.ucBendAxis = 0xFF;
    Params.bScaleTextureCoords = true;
    Params.fThickness = fthickness;
    Params.fSlack = fslack;

    NiNode* pNode;
    NiNode* pMemory = (NiNode*)MemoryManager::Instance().Allocate(sizeof(NiNode), 0x10, true);
    if (pMemory)
    {
        pNode = NiNode_ctor(pMemory, 0);
        if (pNode)
            pNode->IncRefCount();
    }
    else
        pNode = nullptr;

    BSProceduralGeometry::BendableSpline::CreateInstance(pNode, Params, nullptr, false, false);

    if (pNode)
        pNode->DecRefCount();

    return true;
}
}   // namespace ns_Script_GenerateBendableSpline

// @f4 0x14052f060  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17904
// Always true (a trivial override).
bool Script_PushCameraFunction()
{
    return true;
}

// @f4 0x14052f070  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17949
// Always true (a trivial override).
bool Script_MoveToEditorCameraFunction()
{
    return true;
}

// @f4 0x14052f080  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:17973
// Always true (a trivial override).
bool Script_MoveToEditorSelectionFunction()
{
    return true;
}

// @f4 0x14052f090  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18120
// Always true (a trivial override).
bool Script_DumpConditionFunctions()
{
    return true;
}

// @f4 0x14052f590  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18291
namespace ns_Script_ForceDetectFunction {
class Script;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);


// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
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
    virtual const char* GetFormEditorID();  // 58
};

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

void Actor_ForceDetect(Actor* actor, Actor* target, bool withLineOfSight, float strength);  // forces the actor to detect the target

// src: STRING "ForceDetect" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Forces the calling actor to detect the given actor (with line of sight when the second argument is positive) and,
// when console echo is on, reports it.
bool Cmd_ForceDetect_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                             TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                             ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    TESObjectREFR* pref = NULL;
    int32_t iforceLOS = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pref,
                       &iforceLOS)) {
        return false;
    }
    Actor* actor = AsActor(apRefObject);
    Actor* targetActor = pref ? AsActor(pref) : NULL;
    if (actor && targetActor) {
        Actor_ForceDetect(actor, targetActor, iforceLOS > 0, -1.0f);
        if (Script_m_bSystemOutput) {
            const uint32_t actorID = FormIDOf(actor);
            const uint32_t targetID = FormIDOf(targetActor);
            ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            console->PrintLine("%s (%08X) forced to detect %s (%08X) %s",
                                   actor->GetFormEditorID(), actorID,
                                   targetActor->GetFormEditorID(), targetID,
                                   iforceLOS > 0 ? "with LOS" : "");
        }
    }
    return true;
}
}   // namespace ns_Script_ForceDetectFunction

// @f4 0x14052f710  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:7261
namespace ns_Script_RefreshGlobalTextureFunction {
class Script;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;  // the renderer's global texture state

void BSDFPrePassShader_FreeChargenBoneTintTextures();                              // begins a render-state change
void BSDFPrePassShader_InitChargenBoneTintTextures();                              // ends a render-state change
void BSResource_EntryBucketQueue_Process_lambda_f0b46634(void* queue, void** texture);   // queues a refresh of one texture slot

// src: STRING "RefreshGlobalTexture" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Refreshes the named global texture; only "CGSel" is supported, anything else lists the options.
bool Cmd_RefreshGlobalTexture_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                      ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char texName[512] = "";
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, texName)) {
        return false;
    }
    if (_stricmp(texName, "CGSel") == 0) {
        BSDFPrePassShader_FreeChargenBoneTintTextures();
        void* texture = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTextureDB) + 0x100;
        void* queue = static_cast<char*>(texture) + 0x22600;
        for (int i = 0; i < 64; ++i) {
            BSResource_EntryBucketQueue_Process_lambda_f0b46634(queue, &texture);
        }
        BSDFPrePassShader_InitChargenBoneTintTextures();
    } else if (Script_m_bSystemOutput) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Options: CGSel");
    }
    return true;
}
}   // namespace ns_Script_RefreshGlobalTextureFunction

// @f4 0x14052f840  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:21995
// Always true (a trivial override).
bool Script_ToggleRainOcclusion()
{
    return true;
}

// @f4 0x14052f850  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22022
// Always true (a trivial override).
bool Script_SetGpuMemoryPriority()
{
    return true;
}

// @f4 0x14052f860  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22054
// Always true (a trivial override).
bool Script_ToggleRainSplashes()
{
    return true;
}

// @f4 0x14052f870  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22079
// Always true (a trivial override).
bool Script_CaptureMessage()
{
    return true;
}

// @f4 0x14052f880  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22125
namespace ns_Script_ToggleTrijuice {
class Script;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

extern int BSGraphics_gState_TrijuiceState;  // nonzero while trijuicing is enabled

// src: STRING "ToggleTrijuice" (short name "TJ"), opcode 0x2d9; this is the command's execute function.
// Turns trijuicing on or off and reports the new state on the console.
bool Script_ToggleTrijuice(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& aReturnValue,
                   uint32_t& aOffset)
{
    BSGraphics_gState_TrijuiceState = !BSGraphics_gState_TrijuiceState;
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Trijuicing is %s", BSGraphics_gState_TrijuiceState ? "Enabled" : "Disabled");
    return true;
}
}   // namespace ns_Script_ToggleTrijuice

// @f4 0x14052f8d0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22221
namespace ns_Script_SetPresentThreshold {
class Script;

// The in-game console's message log.
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

extern uint32_t BSGraphics_gState_PresentImmediateThreshold;  // percentage of scanlines covered before the swap threshold is hit

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetPresentThreshold" (short name "spt", help "Set percentage (0 - 100) of scanlines covered before swap threshold is hit: default 0 (always swap)"), opcode 0x2da; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Sets the present threshold percentage and reports it on the console.
bool Cmd_SetPresentThreshold_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, float& aReturnValue, uint32_t& aOffset)
{
    uint32_t threshold = 0;
    if (Script_ParseParameters(apParameters, apCompiledParams, aOffset, apRefObject, apContainer, apScript, apScriptLocals, &threshold)) {
        BSGraphics_gState_PresentImmediateThreshold = threshold;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Present threshold set to %u%%.", threshold);
        return true;
    }
    return false;
}
}   // namespace ns_Script_SetPresentThreshold

// @f4 0x14052f950  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22253
// Always false (a trivial override).
bool Script_SetPresentInterval()
{
    return false;
}

// @f4 0x14052f960  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22377
// Script_BNetLoginFunction: clears the 32-bit result given as the seventh argument and reports success.  src: reasoned name (placeholder kept)
bool Script_BNetLoginFunction(void* a, void* b, void* c, void* d, void* e, void* f, uint32_t* result)
{
    *result = 0;
    return true;
}

// @f4 0x14052f980  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22446
// Reasoned: a script condition that is always 0 (its other arguments are not used).
bool Script_BNetLoginSSOFunction(void*, void*, void*, void*, void*, void*, float* result)
{
    *result = 0.0f;
    return true;
}

// @f4 0x14052f9a0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22530
// Always true (a trivial override).
bool Script_BNetLogoutFunction()
{
    return true;
}

// @f4 0x14052f9b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22571
// Reasoned: a script condition that is always 0 (its other arguments are not used).
bool Script_IsLoggedInFunction(void*, void*, void*, void*, void*, void*, float* result)
{
    *result = 0.0f;
    return true;
}

// @f4 0x14052f9d0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22619
// Always true (a trivial override).
bool Script_BNetCreateAccountFunction()
{
    return true;
}

// @f4 0x14052f9e0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22702
// Always true (a trivial override).
bool Script_BNetLinkAccountFunction()
{
    return true;
}

// @f4 0x14052f9f0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22773
// Always true (a trivial override).
bool Script_BNetUnlinkAccountFunction()
{
    return true;
}

// @f4 0x14052fa00  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22847
// Always true (a trivial override).
bool Script_RequestOTPFunction()
{
    return true;
}

// @f4 0x14052fa10  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22896
// Always true (a trivial override).
bool Script_VerifyOTPFunction()
{
    return true;
}

// @f4 0x14052fa20  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22952
// Always true (a trivial override).
bool Script_GetLegalDocsFunction()
{
    return true;
}

// @f4 0x14052fa30  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23032
// Always true (a trivial override).
bool Script_AcceptLegalDocFunction()
{
    return true;
}

// @f4 0x14052fa40  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23095
// Always true (a trivial override).
bool Script_SubscribeUGCFunction()
{
    return true;
}

// @f4 0x14052fa50  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23149
// Always true (a trivial override).
bool Script_UnsubscribeUGCFunction()
{
    return true;
}

// @f4 0x14052fa60  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23203
// Always true (a trivial override).
bool Script_GetSubscribedListFunction()
{
    return true;
}

// @f4 0x14052fa70  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23261
// Always true (a trivial override).
bool Script_FollowUGCFunction()
{
    return true;
}

// @f4 0x14052fa80  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23315
// Always true (a trivial override).
bool Script_UnfollowUGCFunction()
{
    return true;
}

// @f4 0x14052fa90  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23369
// Always true (a trivial override).
bool Script_GetFollowedListFunction()
{
    return true;
}

// @f4 0x14052faa0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23427
// Always true (a trivial override).
bool Script_GetUGCDetailsFunction()
{
    return true;
}

// @f4 0x14052fab0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23489
// Always true (a trivial override).
bool Script_DownloadUGCFunction()
{
    return true;
}

// @f4 0x140530b70  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:24302
namespace ns_Script_UpdateFlexSettings {
class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;
template <class T>
struct FlexSetting {
    void* vtable;
    T value;
    const char* name;
};

extern bool Script_ParseParameters(void*, void*, unsigned int*, void*, void*, void*, void*, ...);
extern void NVFlex_Reset();
extern void NVFlex_ToggleRecording(bool snapshot);
extern bool NVFlex_IsEnabled();
extern void SettingHandlerMap_SettingUpdated(void* setting);
extern void ConsoleLog_PrintLine(void* console, const char* format, ...);
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern bool NVFlex_disabled;
extern bool NVFlex_drawParticles;
extern bool NVFlex_drawBounds;
extern bool NVFlex_drawCollision;
extern bool NVFlex_drawMeshes;
extern float NVFlex_adhesion;
extern float NVFlex_collisionDistance;
extern float NVFlex_damping;
extern float NVFlex_dissipation;
extern float NVFlex_frictionDynamic;
extern float NVFlex_frictionStatic;
extern float NVFlex_frictionParticle;
extern FlexSetting<int> NVFlex_iQuality;
extern FlexSetting<float> NVFlex_fKillRadius0;
extern FlexSetting<int> NVFlex_iMaxNeighbors0;
extern FlexSetting<int> NVFlex_iMaxParticles0;
extern FlexSetting<float> NVFlex_fKillRadius1;
extern FlexSetting<int> NVFlex_iMaxNeighbors1;
extern FlexSetting<int> NVFlex_iMaxParticles1;
extern FlexSetting<float> NVFlex_fKillRadius2;
extern FlexSetting<int> NVFlex_iMaxNeighbors2;
extern FlexSetting<int> NVFlex_iMaxParticles2;
extern float NVFlex_maxSpeed;
extern float NVFlex_radius;
extern float NVFlex_restitution;
extern float NVFlex_sleepThreshold;
extern float NVFlex_solidRestDistance;
extern bool NVFlex_screenShot;

bool Script_UpdateFlexSettings(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer,
                   void* apScript, void* apScriptLocals, double* afReturnValue, unsigned int* auiOffset)
{
    char sSettingName[512] = "";
    float param1 = -1.0f;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, sSettingName, &param1))
        return false;

    if (_stricmp(sSettingName, "off") == 0) {
        NVFlex_disabled = true;
        NVFlex_Reset();
        return true;
    }

    if (_stricmp(sSettingName, "on") == 0) {
        NVFlex_disabled = false;
        NVFlex_Reset();
        return true;
    }

    if (_stricmp(sSettingName, "reset") == 0) {
        NVFlex_Reset();
        return true;
    }

    if (_stricmp(sSettingName, "record") == 0) {
        NVFlex_ToggleRecording(false);
        return true;
    }

    if (_stricmp(sSettingName, "snapshot") == 0) {
        NVFlex_ToggleRecording(true);
        return true;
    }

    if (_stricmp(sSettingName, "drawParticles") == 0) {
        NVFlex_drawParticles = !NVFlex_drawParticles;
        return true;
    }

    if (_stricmp(sSettingName, "drawBounds") == 0) {
        NVFlex_drawBounds = !NVFlex_drawBounds;
        return true;
    }

    if (_stricmp(sSettingName, "drawCollision") == 0) {
        NVFlex_drawCollision = !NVFlex_drawCollision;
        return true;
    }

    if (_stricmp(sSettingName, "drawMeshes") == 0) {
        NVFlex_drawMeshes = !NVFlex_drawMeshes;
        return true;
    }

    if (_stricmp(sSettingName, "adhesion") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_adhesion = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf adhesion %f", NVFlex_adhesion);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    sets how strongly particles stick to shapes");
        }
        return true;
    }

    if (_stricmp(sSettingName, "collDist") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_collisionDistance = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf collDist %f", NVFlex_collisionDistance);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    sets the distance particles maintain against shapes");
        }
        return true;
    }

    if (_stricmp(sSettingName, "damping") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_damping = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf damping %f", NVFlex_damping);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    sets a drag force applied opposite to the particle velocity");
        }
        return true;
    }

    if (_stricmp(sSettingName, "dissipation") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_damping = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf dissipation %f", NVFlex_dissipation);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    damps particle velocity based on how many particle contacts it has");
        }
        return true;
    }

    if (_stricmp(sSettingName, "dynFric") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_frictionDynamic = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf dynFric %f", NVFlex_frictionDynamic);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    Coefficient of friction used when colliding against shapes");
        }
        return true;
    }

    if (_stricmp(sSettingName, "statFric") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_frictionStatic = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf statFric %f", NVFlex_frictionStatic);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    Coefficient of static friction used when colliding against shapes");
        }
        return true;
    }

    if (_stricmp(sSettingName, "partFric") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_frictionParticle = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf partFric %f", NVFlex_frictionParticle);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    Coefficient of friction used when colliding particles");
        }
        return true;
    }

    if (_stricmp(sSettingName, "quality") == 0) {
        if (param1 >= 0.0f) {
            int level = static_cast<int>(param1);
            if (level < 0)
                level = 0;
            else if (level > 2)
                level = 2;
            NVFlex_iQuality.value = level;
            SettingHandlerMap_SettingUpdated(&NVFlex_iQuality);
            NVFlex_Reset();
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf quality %i", NVFlex_iQuality.value);
        }
        if (NVFlex_iQuality.value < 1)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf killRadius/maxNeighbors/maxParticles %f %i %i", NVFlex_fKillRadius0.value, NVFlex_iMaxNeighbors0.value, NVFlex_iMaxParticles0.value);
        else if (NVFlex_iQuality.value == 1)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf killRadius/maxNeighbors/maxParticles %f %i %i", NVFlex_fKillRadius1.value, NVFlex_iMaxNeighbors1.value, NVFlex_iMaxParticles1.value);
        else
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf killRadius/maxNeighbors/maxParticles %f %i %i", NVFlex_fKillRadius2.value, NVFlex_iMaxNeighbors2.value, NVFlex_iMaxParticles2.value);
        return true;
    }

    if (_stricmp(sSettingName, "killRadius0") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_fKillRadius0.value = param1;
            SettingHandlerMap_SettingUpdated(&NVFlex_fKillRadius0);
            if (NVFlex_iQuality.value == 0)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(sSettingName, "killRadius1") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_fKillRadius1.value = param1;
            SettingHandlerMap_SettingUpdated(&NVFlex_fKillRadius1);
            if (NVFlex_iQuality.value == 1)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(sSettingName, "killRadius2") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_fKillRadius2.value = param1;
            SettingHandlerMap_SettingUpdated(&NVFlex_fKillRadius2);
            if (NVFlex_iQuality.value == 2)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(sSettingName, "maxNeighbors0") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_iMaxNeighbors0.value = static_cast<int>(param1);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxNeighbors0);
            if (NVFlex_iQuality.value == 0)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(sSettingName, "maxNeighbors1") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_iMaxNeighbors1.value = static_cast<int>(param1);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxNeighbors1);
            if (NVFlex_iQuality.value == 1)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(sSettingName, "maxNeighbors2") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_iMaxNeighbors2.value = static_cast<int>(param1);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxNeighbors2);
            if (NVFlex_iQuality.value == 2)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(sSettingName, "maxParticles0") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_iMaxParticles0.value = static_cast<int>(param1);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxParticles0);
            if (NVFlex_iQuality.value == 0)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(sSettingName, "maxParticles1") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_iMaxParticles1.value = static_cast<int>(param1);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxParticles1);
            if (NVFlex_iQuality.value == 1)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(sSettingName, "maxParticles2") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_iMaxParticles2.value = static_cast<int>(param1);
            SettingHandlerMap_SettingUpdated(&NVFlex_iMaxParticles2);
            if (NVFlex_iQuality.value == 2)
                NVFlex_Reset();
        }
        return true;
    }

    if (_stricmp(sSettingName, "maxSpeed") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_maxSpeed = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf maxSpeed %f", NVFlex_maxSpeed);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    Particle velocity will be clamped to this magnitude at the end of each step");
        }
        return true;
    }

    if (_stricmp(sSettingName, "radius") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_radius = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf radius %f", NVFlex_radius);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    The maximum interaction radius for particles");
        }
        return true;
    }

    if (_stricmp(sSettingName, "restitution") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_restitution = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf restitution %f", NVFlex_restitution);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    bounce used when colliding against shapes, particle collisions are always inelastic");
        }
        return true;
    }

    if (_stricmp(sSettingName, "sleep") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_sleepThreshold = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf sleep %f", NVFlex_sleepThreshold);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    Particles with a velocity magnitude < this threshold will be considered fixed");
        }
        return true;
    }

    if (_stricmp(sSettingName, "restDist") == 0) {
        if (param1 >= 0.0f) {
            NVFlex_solidRestDistance = param1;
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf restDist %f", NVFlex_solidRestDistance);
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "    the distance particles attempt to maintain from each other; clamped to (0... radius]");
        }
        return true;
    }

    if (_stricmp(sSettingName, "screenShot") == 0) {
        NVFlex_screenShot = !NVFlex_screenShot;
        if (NVFlex_screenShot)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Screen Capture for shooting stuff is ON!");
        else
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Screen Capture for shooting stuff is OFF :(");
        return true;
    }

    if (_stricmp(sSettingName, "info") == 0) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Flex Settings");
        if (!NVFlex_IsEnabled())
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  [DISABLED]");
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  screenShot %s", NVFlex_screenShot ? "on" : "off");
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  adhesion = %.2f", NVFlex_adhesion);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  collDist = %.2f", NVFlex_collisionDistance);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  damping = %.2f", NVFlex_damping);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  dissipation = %.2f", NVFlex_dissipation);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  dynFric = %.2f", NVFlex_frictionDynamic);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  statFric = %.2f", NVFlex_frictionStatic);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  partFric = %.2f", NVFlex_frictionParticle);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  maxSpeed = %.2f", NVFlex_maxSpeed);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  radius = %.2f", NVFlex_radius);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  restitution = %.2f", NVFlex_restitution);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  sleep = %.2f", NVFlex_sleepThreshold);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  restDist = %.2f", NVFlex_solidRestDistance);
        return true;
    }

    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  nvf <off|on>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  screenShot toggle");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  record toggle");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  reset");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  adhesion <J/m^2>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  collDist <m>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  damping <scale>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  dissipation <scale>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  dynFric <ratio>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  statFric <ratio>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  partFric <ratio>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  maxSpeed <m/s>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  radius <m>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  restitution <scale>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  sleep <m/s>");
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "  restDist <m>");
    return false;
}
}   // namespace ns_Script_UpdateFlexSettings

// @f4 0x140532570  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:24685
// Always false (a trivial override).
bool Script_ExportWorkshopPowerGrid()
{
    return false;
}

// @f4 0x140532580  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:24734
namespace ns_Script_EnterWorkshopMode {
struct TESObjectREFR {
    void** vtable;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
};

extern "C" const char str_The_nearest_Workshop_s_08x_is_currently[];
extern "C" const char str_You_are_already_in_Workshop_mode[];
extern "C" const char str_Started_Workshop_mode_on_Workshop_s_08x[];
extern "C" const char str_The_player_is_currently_not_within_the_b[];
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
TESObjectREFR* Workshop_StartNearbyWorkshop(int8_t* state);
void ConsoleLog_PrintLine(void* console, const char* format, ...);

static inline const char* GetName(TESObjectREFR* ref)
{
    return ((const char* (*)(TESObjectREFR*))ref->vtable[0x1d0 / 8])(ref);
}

bool Script_EnterWorkshopMode(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer)
{
    int8_t result = Workshop::NO_NEARBY_WORKSHOP;
    TESObjectREFR* ref = Workshop_StartNearbyWorkshop(&result);
    switch (result) {
    case Workshop::OK:
        {
        uint32_t id = ref->iFormID;
        void* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        const char* name = GetName(ref);
        ConsoleLog_PrintLine(console, str_Started_Workshop_mode_on_Workshop_s_08x, name, id);
    }
        break;
    case Workshop::NO_NEARBY_WORKSHOP:
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_The_player_is_currently_not_within_the_b);
        break;
    case Workshop::ALREADY_IN_WORKSHOP_MODE:
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_You_are_already_in_Workshop_mode);
        break;
    case Workshop::ACTIVATION_BLOCKED:
        {
        uint32_t id = ref->iFormID;
        void* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        const char* name = GetName(ref);
        ConsoleLog_PrintLine(console, str_The_nearest_Workshop_s_08x_is_currently, name, id);
    }
        break;
    }
    return true;
}
}   // namespace ns_Script_EnterWorkshopMode

// @f4 0x140532660  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22152
namespace ns_Script_ToggleVBlankOptim {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

extern uint32_t BSGraphics_gState_PresentFlag;  // presentation flags; 8 enables the vertical-blank optimisation

// src: STRING "ToggleVBlankOptim" (short name "tvbo", help "Toggles VBlank optim"), opcode 0x2f4; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Flips the vertical-blank optimisation flag and reports the new state on the console.
bool Cmd_ToggleVBlankOptim_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                   ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    if (BSGraphics_gState_PresentFlag & 8) {
        BSGraphics_gState_PresentFlag &= ~8u;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VBlank optimization is now disabled");
    } else {
        BSGraphics_gState_PresentFlag |= 8;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("VBlank optimization is now enabled");
    }
    return true;
}
}   // namespace ns_Script_ToggleVBlankOptim

// @f4 0x1405326c0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:24852
extern void BSDismember_CalculateValidDismembermentLocations_bool(void *actor, bool enabled);
// src: reasoned — enables a state on an optional actor and acknowledges the
// request.
bool EnableOptionalActorState(void *context, void *argument, void *reference) {
  (void)context;
  (void)argument;
  if (reference) {
    void *actor =
        *(static_cast<const uint8_t *>(reference) + 0x1A) == 65 ? reference : 0;
    if (actor)
      BSDismember_CalculateValidDismembermentLocations_bool(reference, true);
  }
  return true;
}

// @f4 0x1405326f0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:24871
namespace ns_Script_ToggleSegmentVisibility {
struct ScriptParameter;
struct Script;
struct ScriptEventList;
struct SceneNode;
struct TESObjectREFR;

struct ReferenceDispatch
{
    void* priorMethods[139];
    SceneNode* (*getSceneNode)(TESObjectREFR* reference, bool firstPerson);
};

class TESFileArray;
struct TESObjectREFR
{
    const ReferenceDispatch* dispatch;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;

    TESObjectREFR* AsActor()
    {
        return cFormType == 0x41 ? this : 0;
    }
};

struct TintUpdate
{
    uint32_t* color;
    uint32_t* intensity;
};

bool Script_ParseParameters(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* opcodeOffset, TESObjectREFR* subject, TESObjectREFR* owner,
    Script* script, ScriptEventList* events, ...);
void BSVisit_TraverseScenegraphGeometries_lambda_81119e01(SceneNode* node, const TintUpdate* update);

bool Script_ToggleSegmentVisibility(const ScriptParameter* apParameters, const uint8_t* apCompiledParams,
    TESObjectREFR* subject, TESObjectREFR* apContainer, Script* apScript,
    ScriptEventList* apScriptLocals, double* afReturnValue, unsigned int& auiOffset)
{
    uint32_t color = 0x00ffff00;
    uint32_t subsegment = 0xff;
    if (subject && subject->AsActor() &&
        Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, subject, apContainer,
            apScript, apScriptLocals, &color, &subsegment))
    {
        const TintUpdate update = { &color, &subsegment };
        SceneNode* node = subject->dispatch->getSceneNode(subject, false);
        BSVisit_TraverseScenegraphGeometries_lambda_81119e01(node, &update);
    }
    return true;
}
}   // namespace ns_Script_ToggleSegmentVisibility

// @f4 0x1405327b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22191
namespace ns_Script_SetAmbientParticlesEnabled {
class Script;


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

extern bool Sky_EffectsEnabled;  // whether ambient particles are drawn

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetAmbientParticlesEnabled" (short name "sape"), opcode 0x2f8; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Turns ambient particles on (nonzero) or off (zero) and reports the new state on the console.
bool Cmd_SetAmbientParticlesEnabled_Execute(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                            TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                            ScriptLocals* apScriptLocals, float& aReturnValue, uint32_t& aOffset)
{
    int32_t enabled = 0;
    if (Script_ParseParameters(apParameters, apCompiledParams, aOffset, apRefObject, apContainer, apScript, apScriptLocals, &enabled)) {
        Sky_EffectsEnabled = enabled != 0;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("Ambient Particles %s", enabled ? "Enabled" : "Disabled");
    }
    return true;
}
}   // namespace ns_Script_SetAmbientParticlesEnabled

// @f4 0x140532840  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:25061
namespace ns_Script_SetESRAMSetup {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_This_command_is_only_available_when_ESRA[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_SetESRAMSetup()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_This_command_is_only_available_when_ESRA);
    return true;
}
}   // namespace ns_Script_SetESRAMSetup

// @f4 0x140532870  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:25108
namespace ns_Script_ToggleESRAM {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_This_command_is_only_available_when_ESRA[];
void ConsoleLog_PrintLine(void*, const char*);

bool Script_ToggleESRAM()
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_This_command_is_only_available_when_ESRA);
    return true;
}
}   // namespace ns_Script_ToggleESRAM

// @f4 0x1405328a0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22316
namespace ns_Script_CallStackTraceDepth {
// Script_CallStackTraceDepth: console command: parses one optional numeric parameter; with no value it
// prints the current stack trace depth, otherwise it sets the depth.

struct ConsoleLog;

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern unsigned int BSCoreUtils_StackTrace_uiFramesS;

bool Script_ParseParameters(void* a_paramInfo, void* a_scriptData, void* a_offset, void* a_thisObj, void* a_containingObj,
                   void* a_script, void* a_locals, unsigned int* a_value);
void ConsoleLog_PrintLine(ConsoleLog* a_log, const char* a_format, ...);
void BSCoreUtils_StackTrace_SetCaptureDepth(unsigned int a_depth);

bool Script_CallStackTraceDepth(void* apParameters, void* apCompiledParams, void* apRefObject, void* apContainer, void* apScript,
                   void* apScriptLocals, double* afReturnValue, void* auiOffset)
{
    unsigned int size = 0;
    if (!Script_ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                       &size)) {
        return false;
    }
    if (size == 0) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Stack trace depth: %u", BSCoreUtils_StackTrace_uiFramesS);
    } else {
        BSCoreUtils_StackTrace_SetCaptureDepth(size);
    }
    return true;
}
}   // namespace ns_Script_CallStackTraceDepth

// @f4 0x140532930  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:22351
// Always true (a trivial override).
bool Script_MatlockCapture()
{
    return true;
}

// @f4 0x140532940  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESScriptFunctions_Console_lambda_b12aabf0_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x140532970  shared/tesforms/character/BGSBaseAlias.h:166
// An object with an update hook at slot 6.
class Updatable
{
public:
    virtual ~Updatable();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Update();
};

// Updates the object when there is one; always reports success.
int TESScriptFunctions_Console_lambda_b12aabf0_helper_func_cdecl(Updatable* object)
{
    if (object)
        object->Update();
    return 1;
}

// @f4 0x1405329e0  game/ai/AIProcess.h:1380
namespace ns_TESScriptFunctions_Console_lambda_9c234c63_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESScriptFunctions_Console_lambda_9c234c63_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_9c234c63_operator_call

// @f4 0x140532a10  game/ai/AIProcess.h:1395
namespace ns_TESScriptFunctions_Console_lambda_67ca835a_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESScriptFunctions_Console_lambda_67ca835a_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_67ca835a_operator_call

// @f4 0x140532a60  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:555
namespace ns_PrintStringArray {
extern "C" int memset_2(void* dst, int value, size_t count);
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void BSTObjectArena_ForEach_lambda_1eb910b8(void* self, void* args);
extern "C" void ConsoleLog_PrintLine(void* self, const char* text);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" void* imp_strcat_s;

struct Cls {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct Arg {
    uint8_t flag;
};

extern "C" void PrintStringArray(const char* asHeader, const char* asEmptyText, void* asSeperator, Cls* arkStringArray)
{
    char sbuffer[0x100];
    Arg bfirstItem;
    sbuffer[0] = 0;
    memset_2(sbuffer + 1, 0, 0xff);
    BSsprintf_char_uint64(sbuffer, 0x100, asHeader);
    if (arkStringArray->unk38 > 0) {
        void* args[3];
        args[0] = &bfirstItem;
        args[1] = sbuffer;
        args[2] = &asSeperator;
        bfirstItem.flag = 1;
        BSTObjectArena_ForEach_lambda_1eb910b8(arkStringArray, args);
    } else {
        reinterpret_cast<int(__cdecl*)(char*, size_t, const char*)>(imp_strcat_s)(sbuffer, 0x100, asEmptyText);
    }
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, sbuffer);
}
}   // namespace ns_PrintStringArray

// @f4 0x140532b50  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:563
namespace ns_TESScriptFunctions_Console_lambda_1eb910b8_operator_call {
const char* BSFixedString_QString(void* str);

struct Appender
{
    char* first;            // 0x00
    char* buffer;           // 0x08
    const char** separator; // 0x10

    int TESScriptFunctions_Console_lambda_1eb910b8_operator_call(void* name);
};

int Appender::TESScriptFunctions_Console_lambda_1eb910b8_operator_call(void* asString)
{
    if (*first == 0)
        strcat_s(buffer, 0x100, *separator);
    strcat_s(buffer, 0x100, BSFixedString_QString(asString));
    *first = 0;
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_1eb910b8_operator_call

// @f4 0x140532bc0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:604
namespace ns_CaseInsensitiveCompare {
const char* BSFixedString_QString(void*);

int CaseInsensitiveCompare(void* asArg1, void* asArg2)
{
    return _stricmp(BSFixedString_QString(asArg1), BSFixedString_QString(asArg2));
}
}   // namespace ns_CaseInsensitiveCompare

// @f4 0x140532c00  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:615
namespace ns_SplitString {

struct AutoScrapBuffer
{
    char* pPtr;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());
void BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_shl(FixedString* string, const char* text);
void BSFixedString_operator_assign(FixedString* string, const FixedString* source);
void MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, size_t bytes, size_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);

inline const FixedString* EmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return &BSFixedString_QEmptyString_empty;
}

void SplitString(const char* asStringToSplit, char asSplitChar, FixedString* arsLeft, FixedString* arsRight, bool abUnsplitToLeft)
{
    if (abUnsplitToLeft)
    {
        BSFixedString_operator_shl(arsLeft, asStringToSplit);
        BSFixedString_operator_assign(arsRight, EmptyString());
    }
    else
    {
        BSFixedString_operator_assign(arsLeft, EmptyString());
        BSFixedString_operator_shl(arsRight, asStringToSplit);
    }

    const char* separator = strchr(asStringToSplit, asSplitChar);
    if (separator)
    {
        const uint32_t bytes = static_cast<uint32_t>(strlen(asStringToSplit)) + 1;
        AutoScrapBuffer kbuffer;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&kbuffer, bytes, 8);
        char* copy = kbuffer.pPtr;
        strcpy_s(copy, bytes, asStringToSplit);
        copy[separator - asStringToSplit] = '\0';
        BSFixedString_operator_shl(arsLeft, copy);
        BSFixedString_operator_shl(arsRight, separator + 1);
        MemoryManager_AutoScrapBuffer_dtor(&kbuffer);
    }
}
}   // namespace ns_SplitString

// @f4 0x140532d60  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:645
namespace ns_MakeSubstringMatch {
// src: PC_PDB_2019 0x140532d60

extern const char str_s_4[];
extern const char str_empty_4[];
extern const char str_empty[];

class BSFixedString
{
public:
    uint32_t QLength() const;
    const char* QString() const;
    BSFixedString& operator=(const char* apString);

private:
    void* pData;                            // 0x00
};


template <class T, unsigned int Size, class Policy>
class BSStringT : public Policy
{
public:
    BSStringT() : m_pData(0), m_uiLength(0) {}

    int SPrintF(const char* apFormat, ...);
    bool Set(const char* apString, unsigned __int64 auiLength);
    BSStringT& operator+=(const char* apString);

    const T* c_str() const { return m_pData ? m_pData : str_empty; }

private:
    T m_data[Size];                         // 0x000
    T* m_pData;                             // 0x400
    uint32_t m_uiLength;                    // 0x408
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> FixedLengthString;

void MakeSubstringMatch(BSFixedString& arsMatchString)
{
    if (arsMatchString.QLength() == 0)
        return;

    const char cFirst = arsMatchString.QString()[0];
    const char* pLast = arsMatchString.QString();
    const char cLast = pLast[arsMatchString.QLength() - 1];

    FixedLengthString sbuffer;

    if (cFirst == '*' || cFirst == '?')
        sbuffer.Set(arsMatchString.QString(), 0);
    else
        sbuffer.SPrintF(str_s_4, arsMatchString.QString());

    if (cLast != '*' && cLast != '?')
        sbuffer += str_empty_4;

    arsMatchString = sbuffer.c_str();
}
}   // namespace ns_MakeSubstringMatch

// @f4 0x140532e60  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:673
namespace ns_PrintPapyrusVariableToConsole {
struct ObjectSmartPtr
{
    void* pPtr;
};

struct ObjectTypeInfoSmartPtr
{
    void* pPtr;
};

struct IVirtualMachine
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual bool GetVariableValue(const ObjectSmartPtr& apObj, unsigned int auiVarIndex, void* akVar);
};

struct IVirtualMachineSmartPtr
{
    IVirtualMachine* pPtr;
};

struct TypeInfo
{
    uint64_t uData;
    TypeInfo() : uData(0) {}
    bool IsArray() const
    {
        uint32_t t = (uint32_t)uData;
        return (t >= 11 && t <= 17) || (t >= 18 && (uData & 1) != 0);
    }
};

struct Variable
{
    TypeInfo VarType;
    uint64_t uiValue;
    Variable() : uiValue(0) { *(uint32_t*)&VarType.uData = 0; }
};

extern unsigned char str_empty[];
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool BSScript_ObjectTypeInfo_GetVariableIsConst(void*, unsigned int, bool);
void BSScript_Variable_CastToString(const Variable*, char*, uint32_t, bool, bool);
void* BSFixedString_QString(void*);
void ConsoleLog_PrintLine(void*, const char*, ...);
void BSScript_Variable_Cleanup(void*);

bool PrintPapyrusVariableToConsole(const ObjectSmartPtr& apObj, const ObjectTypeInfoSmartPtr& apType, unsigned int auiVarIndex, void* asName, const IVirtualMachineSmartPtr& apVM)
{
    int bIsArray = 0;
    bool bSuccess = false;
    Variable kvar;
    char sbuffer[256];

    if (auiVarIndex != -1)
    {
        if (apVM.pPtr->GetVariableValue(apObj, auiVarIndex, &kvar))
        {
            bool bIsConst = BSScript_ObjectTypeInfo_GetVariableIsConst(apType.pPtr, auiVarIndex, true);
            TypeInfo varType = kvar.VarType;
            BSScript_Variable_CastToString(&kvar, sbuffer, 256, true, true);
            if (varType.IsArray())
            {
                bIsArray = 1;
            }
            void* pName = BSFixedString_QString(asName);
            const char* pEmpty = (const char*)str_empty;
            const char* pConst = bIsConst ? " const" : pEmpty;
            const char* pArray = (uint8_t)bIsArray ? "[]" : pEmpty;
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "\t\t%s%s%s = %s", pName, pArray, pConst, sbuffer);
            bSuccess = true;
        }
    }
    BSScript_Variable_Cleanup(&kvar);
    return bSuccess;
}
}   // namespace ns_PrintPapyrusVariableToConsole

// @f4 0x140532fa0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:992
namespace ns_PrintPapyrusObjectsOnAliasToConsole_operator_call {
extern const char str_Null_quest[];

struct Object
{
    const char* text;
};

struct Holder;

struct TESQuest
{
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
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
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID();
    uint8_t unk08Data[8];
    uint8_t unk10Data[4];
    int value;
};

struct Holder
{
    uint8_t unk00[0x10];
    TESQuest* quest;
};

struct NextResult;

struct IObjectHandlePolicy
{
    virtual void unk00();
    virtual void unk08();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual NextResult* GetHandleForObject(int code, Holder* holder);
};

struct NextResult
{
    uint8_t unk00;
};

struct IVirtualMachine
{
    virtual void unk00();
    virtual void unk08();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void unkb0();
    virtual void unkb8();
    virtual void CreateStruct();
    virtual void unkc8();
    virtual void unkd0();
    virtual void BindNativeMethod();
    virtual void unke0();
    virtual void unke8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void unk128();
    virtual void unk130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void unk168();
    virtual void unk170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* unk198();
};

struct Context
{
    uint8_t unk00[0x28];
    IVirtualMachine* inner;
    void* unk30;
};

struct CallArgs
{
    bool* flag;
    Context* context;
    Holder* holder;
    Object* name;
    int* value;
};

extern "C" Object* BSFixedString_ctor_char(Object* self, const char* text);
extern "C" void BSFixedString_dtor(Object* self);
extern "C" void BSFixedString_operator_assign_2(Object* destination, Object* source);
extern "C" void PrintPapyrusValues_lambda_e4ea931f(NextResult* result, IVirtualMachine** inner, void* unk30, CallArgs* args);

int PrintPapyrusObjectsOnAliasToConsole_operator_call(Context* context, Holder* holder)
{
    TESQuest* quest = holder->quest;
    Object questName;
    BSFixedString_ctor_char(&questName, str_Null_quest);
    int value = 0;

    if (quest != 0)
    {
        Object temp;
        Object* constructed = BSFixedString_ctor_char(&temp, quest->GetFormEditorID());
        BSFixedString_operator_assign_2(&questName, constructed);
        BSFixedString_dtor(&temp);
        value = quest->value;
    }

    IVirtualMachine* inner = context->inner;
    bool flag = false;
    CallArgs printHeader;
    printHeader.flag = &flag;
    printHeader.context = context;
    printHeader.name = &questName;
    printHeader.holder = holder;
    printHeader.value = &value;

    IObjectHandlePolicy* result = inner->unk198();
    NextResult* next = result->GetHandleForObject(0xa1, holder);
    PrintPapyrusValues_lambda_e4ea931f(next, &context->inner, context->unk30, &printHeader);

    BSFixedString_dtor(&questName);
    return BSContainer::Continue;
}
}   // namespace ns_PrintPapyrusObjectsOnAliasToConsole_operator_call

// @f4 0x1405330d0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1005
namespace ns_TESScriptFunctions_Console_lambda_e4ea931f_operator_call {
struct NameHandle;
struct LogSink;

struct FormattedText
{
    char inlineBuffer[0x200];
    char* heapBuffer;
    uint32_t length;
};

struct AliasInfo
{
    uint64_t unk00;
    NameHandle* name;
};

struct StageOwner
{
    uint64_t unk00;
    std::function<void()> onFirstUse;
};

extern LogSink* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_empty[];

const char* BSFixedString_QString(NameHandle* const* handle);
void BSStringT_char_512_FixedLengthMemoryManagementPol_SPrintF(FormattedText* text, const char* format, ...);
void ConsoleLog_PrintLine(LogSink* sink, const char* message);

// Captured state of the alias-logging closure.
struct AliasLogClosure
{
    bool* done;
    StageOwner* owner;
    AliasInfo* alias;
    NameHandle** questName;
    uint32_t* formId;

    void TESScriptFunctions_Console_lambda_e4ea931f_operator_call();
};

void AliasLogClosure::TESScriptFunctions_Console_lambda_e4ea931f_operator_call()
{
    if (!*done)
    {
        *done = true;
        if (owner->onFirstUse)
        {
            owner->onFirstUse();
        }
    }
    FormattedText headerText;
    headerText.heapBuffer = 0;
    headerText.length = 0;
    const char* questText = BSFixedString_QString(questName);
    const char* aliasText = BSFixedString_QString(&alias->name);
    BSStringT_char_512_FixedLengthMemoryManagementPol_SPrintF(&headerText, "--- Papyrus - Alias %s on Quest %s (%08X)", aliasText, questText, *formId);
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, headerText.heapBuffer ? headerText.heapBuffer : str_empty);
}
}   // namespace ns_TESScriptFunctions_Console_lambda_e4ea931f_operator_call

// @f4 0x1405331a0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1052
namespace ns_PrintPapyrusObjectsOnMagicEffectToConsole_operator_call {
struct Object;
struct Object2;
struct Object3;
struct IVirtualMachine;
struct IObjectHandlePolicy;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8c];
    unsigned short m8c; // +0x8c
};

struct Object3
{
    IVirtualMachine* m0; // +0x0
    void* m8; // +0x8
};

struct IVirtualMachine
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual IObjectHandlePolicy* unk198(Object*);
};

struct IObjectHandlePolicy
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38(int, void*);
};

void* PrintPapyrusValues_lambda_28a33824(void*, void*, void*, void*);

int PrintPapyrusObjectsOnMagicEffectToConsole_operator_call(Object3* apArg1, Object* apArg2)
{
    void* tmp;
    if (apArg2->m0 != 0 && apArg2->m0->m8c != 0)
    {
        IVirtualMachine* value2 = apArg1->m0;
        tmp = apArg2;
        IObjectHandlePolicy* result = value2->unk198(apArg2);
        void* result2 = result->unk38(0xa3, apArg2->m0);
        PrintPapyrusValues_lambda_28a33824(result2, apArg1, apArg1->m8, &tmp);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PrintPapyrusObjectsOnMagicEffectToConsole_operator_call

// @f4 0x140533220  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1056
namespace ns_TESScriptFunctions_Console_lambda_28a33824_operator_call {
struct Effect
{
    char pad00[0x8c];
    uint16_t id;            // 0x8c
};

struct Holder
{
    Effect* effect;
};

struct TextBuffer
{
    char buffer[0x200];
    char* text;             // 0x200
    uint32_t length;        // 0x208
    char pad[4];
};

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_empty[];

void BSStringT_char_512_FixedLengthMemoryManagementPol_SPrintF(TextBuffer* out, const char* format, ...);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

void TESScriptFunctions_Console_lambda_28a33824_operator_call(Holder** self)
{
    TextBuffer sheaderText;
    sheaderText.text = 0;
    sheaderText.length = 0;
    BSStringT_char_512_FixedLengthMemoryManagementPol_SPrintF(&sheaderText, "--- Papyrus - Active magic effect %hu", (*self)->effect->id);
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, sheaderText.text ? sheaderText.text : str_empty);
}
}   // namespace ns_TESScriptFunctions_Console_lambda_28a33824_operator_call

// @f4 0x140533290  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1078
namespace ns_GetFunctionFromPapyrusObject {
struct SmartPtr
{
    void** vtable;
    long refCount;
};

struct SmartPtrHolder
{
    SmartPtr* value;
};

struct TypeInfo
{
    uint8_t pad0[0x18];
    SmartPtr* __restrict parent;
};

struct String
{
    uint8_t data[8];
};

extern uint8_t sEmptyStateNameC_TESScriptFunctions_Console[];
uint8_t BSScript_ObjectTypeInfo_GetStateFunction(void*, const String&, const String&, SmartPtrHolder&, bool);

static inline void ReleaseSmartPointer(SmartPtr* ptr)
{
    if (ptr)
    {
        if ((_InterlockedDecrement(&ptr->refCount)) == 0)
        {
            ((void(*)(SmartPtr*, int))ptr->vtable[0])(ptr, 1);
        }
    }
}

uint8_t GetFunctionFromPapyrusObject(SmartPtrHolder* apObjType, const String& asFunction, SmartPtrHolder& arpFunction)
{
    int decrement = -1;
    SmartPtr* __restrict function;
    function = arpFunction.value;

    if (function != 0)
    {
        arpFunction.value = 0;
        if ((_InterlockedExchangeAdd(&function->refCount, decrement)) - 1 == 0)
        {
            ((void(*)(SmartPtr*, uint32_t))function->vtable[0])(function, 1);
        }
    }

    SmartPtr* __restrict objType;
    objType = (&apObjType->value)[0];
    if (objType)
    {
        _InterlockedIncrement(&objType->refCount);
    }

    SmartPtr* __restrict current;
    current = objType;
    while (current != 0)
    {
        if ((&arpFunction.value)[0] != 0)
            break;

        BSScript_ObjectTypeInfo_GetStateFunction(current, *(const String*)&sEmptyStateNameC_TESScriptFunctions_Console, asFunction, arpFunction, true);

        SmartPtr* parent;
        auto t1 = (TypeInfo*)current;
        parent = ((t1))->parent;
        if (parent != current)
        {
            SmartPtr* previous = current;
            current = parent;

            if (0 != parent)
            {
                _InterlockedIncrement(&parent->refCount);
            }

            if (0 != previous)
            {
                if ((_InterlockedExchangeAdd(&previous->refCount, decrement)) - 1 == 0)
                {
                    ((void(*)(SmartPtr*, uint32_t))previous->vtable[0])(previous, 1);
                }
            }
        }
    }

    char result = (&arpFunction.value)[0] != 0;
    ReleaseSmartPointer(current);
    return result;
}
}   // namespace ns_GetFunctionFromPapyrusObject

// @f4 0x140533380  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1097
// addr: 0x140533380
// src: public symbol PC_PDB_2019 0x140533380
// GetOldVariableValue(asName, abWantRef, apScript, apScriptLocals, arValue)

struct LocalScript;
struct LocalScriptLocals;

// Script::FindVariable(asName, apIndex)
extern "C" char Script_FindVariable(const LocalScript* apScript, const char* asName, unsigned int* apIndex);
// ScriptLocals::IsReferenceVariable(auiIndex)
extern "C" bool ScriptLocals_IsReferenceVariable(const LocalScriptLocals* apLocals, unsigned int auiIndex);
// ScriptLocals::GetVariable(auiIndex, apScript)
extern "C" float ScriptLocals_GetVariable(const LocalScriptLocals* apLocals, unsigned int auiIndex, const LocalScript* apScript);

bool GetOldVariableValue(const char* asName, bool abWantRef, LocalScript* apScript, LocalScriptLocals* apScriptLocals, float& arValue)
{
    bool bResult = false;
    if (apScript && apScriptLocals)
    {
        unsigned int uivarIndex = 0;
        if (Script_FindVariable(apScript, asName, &uivarIndex))
        {
            if (ScriptLocals_IsReferenceVariable(apScriptLocals, uivarIndex) == abWantRef)
            {
                bResult = true;
                arValue = ScriptLocals_GetVariable(apScriptLocals, uivarIndex, apScript);
            }
        }
    }
    return bResult;
}

// @f4 0x140533420  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1118
namespace ns_CalculateFormFromString {
// src: PC_PDB_2019 0x140533420
// `anonymous namespace'::CalculateFormFromString: resolves a form named by a console
// script string, falling back through the editor id, a hexadecimal numeric id and a
// reference variable of the script.

extern "C" TESForm* TESForm_GetFormByEditorID_char(const char* name);




extern "C" void Script_GetNumericIDFromFloat(unsigned int* formID, float* value);

extern TESForm* pPlayer_2;
extern __declspec(thread) TESForm* Script_pScopeRef;

bool CalculateFormFromString(const char* const apString, Script const* const apScript,
                             ScriptLocals const* const apScriptLocals, TESForm*& arpOutForm)
{
    bool found = false;
    arpOutForm = 0;
    if (apString && apString[0] && _stricmp(apString, "none")) {
        if (_stricmp(apString, "Player") == 0) {
            arpOutForm = pPlayer_2;
            found = true;
        } else if (_stricmp(apString, "selected") == 0) {
            arpOutForm = Script_pScopeRef;
            found = true;
        } else {
            arpOutForm = TESForm_GetFormByEditorID_char(apString);
            if (arpOutForm) {
                found = true;
            } else {
                char* end = 0;
                unsigned int formID = strtoul(apString, &end, 16);
                arpOutForm = TESForm::GetFormByNumericID(formID);
                if (arpOutForm) {
                    found = true;
                } else {
                    float oldScriptValue = 0.0f;
                    if (apScript && apScriptLocals) {
                        unsigned int pendPos = 0;
                        if (apScript->FindVariable(apString, &pendPos) &&
                            apScriptLocals->IsReferenceVariable(pendPos) == 1) {
                            oldScriptValue = apScriptLocals->GetVariable(pendPos, apScript);
                            Script_GetNumericIDFromFloat(&formID, &oldScriptValue);
                            arpOutForm = TESForm::GetFormByNumericID(formID);
                            found = (arpOutForm != 0);
                        }
                    }
                }
            }
        }
    } else {
        found = true;
    }
    return found;
}
}   // namespace ns_CalculateFormFromString

// @f4 0x140533bb0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1526
namespace ns_TESScriptFunctions_Console_lambda_de5fa4cf_operator_call {
// src: PC_PDB_2019
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    static void Release(T* object)
    {
        if (object && object->DecRef() == 0)
            delete object;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* incoming = other.pPtr;
        T* outgoing = pPtr;
        if (incoming != outgoing)
        {
            if (incoming)
                incoming->IncRef();
            pPtr = incoming;
            if (outgoing && outgoing->DecRef() == 0)
                delete outgoing;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript
{
    // src: PC_PDB_2019 for the types and out-of-line members. The reference count is inferred.
    class IFunction
    {
    public:
        virtual ~IFunction();

        void IncRef() { _InterlockedIncrement(&refCount); }
        long DecRef() { return _InterlockedDecrement(&refCount); }

        long refCount;
    };

    class ObjectTypeInfo
    {
    public:
        void IncRef() { _InterlockedIncrement(&refCount); }
        long DecRef() { return _InterlockedDecrement(&refCount); }

        void DestroyAndFree()
        {
            ScalarDeletingDestructor(FreeStorage);
        }

    private:
        enum DeleteFlags
        {
            FreeStorage = 1
        };

        // src: reasoned names for the deleting destructor entry and its storage flag.
        // Q14: This partial type exposes the virtual deleting destructor as an ABI entry.
        virtual void* ScalarDeletingDestructor(unsigned int flags);

        long refCount;
    };

    class Object
    {
    public:
        ~Object();
        void IncRef();
        unsigned int DecRef();

        static void operator delete(void* memory)
        {
            MemoryManager::Instance().Deallocate(memory, false);
        }

        unsigned int flags;
        BSTSmartPointer<ObjectTypeInfo> type;
    };
}

// src: PC_PDB_2019 0x140533290 (GetFunctionFromPapyrusObject)
bool GetFunctionFromPapyrusObject(const BSTSmartPointer<BSScript::ObjectTypeInfo>& type, const BSFixedString& name,
    BSTSmartPointer<BSScript::IFunction>& function);

// src: PC_PDB_2019 0x140533bb0. Capture names describe their roles in the lookup.
struct FindPapyrusFunction
{
    const BSFixedString& name;
    BSTSmartPointer<BSScript::IFunction>& function;
    bool& ambiguous;
    BSTSmartPointer<BSScript::Object>& owner;

    int TESScriptFunctions_Console_lambda_de5fa4cf_operator_call(BSScript::Object* apObj) const;
};

int FindPapyrusFunction::TESScriptFunctions_Console_lambda_de5fa4cf_operator_call(BSScript::Object* apObj) const
{
    if (apObj)
    {
        BSTSmartPointer<BSScript::ObjectTypeInfo> sptype;
        BSTSmartPointer<BSScript::IFunction> spfoundFunction;
        sptype = apObj->type;
        const bool found = GetFunctionFromPapyrusObject(sptype, name, spfoundFunction);
        BSScript::IFunction* foundFunction = spfoundFunction.pPtr;
        // Q14: Keep the initial pointer for a failed lookup and reread it after updating the captures.
        if (!found)
            spfoundFunction.Release(foundFunction);
        else if (foundFunction)
        {
            if (function.pPtr)
                ambiguous = true;
            else
            {
                apObj->IncRef();
                BSScript::Object* previousOwner = owner.pPtr;
                if (previousOwner != apObj)
                {
                    owner.pPtr = apObj;
                    apObj = previousOwner;
                }
                if (apObj && apObj->DecRef() == 0)
                    delete apObj;
                function = spfoundFunction;
            }
            spfoundFunction.Release(spfoundFunction.pPtr);
        }

        if (sptype.pPtr && sptype.pPtr->DecRef() == 0)
            sptype.pPtr->DestroyAndFree();
    }
    return !ambiguous;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_de5fa4cf_operator_call

// @f4 0x140534180  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1620
namespace ns_TESScriptFunctions_Console_lambda_cd91c756_operator_call {
class IFunction {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSFixedString_QString(uint64_t);
uint64_t ConsoleLog_PrintLine(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

extern unsigned char str_Function_s_parameter_u_failed_conversion[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_ConsoleLog;

uint64_t TESScriptFunctions_Console_lambda_cd91c756_operator_call(uint64_t self, uint64_t aMessage)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = reinterpret_cast<IFunction*>(value2)->Invoke();
    const uint64_t callResult2 = BSFixedString_QString(callResult1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6);
    const uint64_t value8 = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    const uint64_t callResult3 = ConsoleLog_PrintLine(value8, reinterpret_cast<uintptr_t>(str_Function_s_parameter_u_failed_conversion), callResult2, (value7 + 1), aMessage);
    return callResult3;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_cd91c756_operator_call

// @f4 0x1405341f0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1632
namespace ns_TESScriptFunctions_Console_lambda_3265f8f8_operator_call {
// The object whose first pointer is handed to the helper.  src: reasoned name
struct Owner {
    void* target;  // +0x00
};

// The per-thread flag at TLS offset 0x9C0.  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS;

// Runs the owner's target.  src: reasoned name
extern "C" void BSTArray_CopyTo_TESScriptFunctions_Console(void* target, void* context);

// Raises the thread flag and runs the target.  src: reasoned name
bool TESScriptFunctions_Console_lambda_3265f8f8_operator_call(Owner* self, void* arArgs)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x12;

    BSTArray_CopyTo_TESScriptFunctions_Console(self->target, arArgs);

    etMemContextS = saved;
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_3265f8f8_operator_call

// @f4 0x1405342b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1875
namespace ns_TESScriptFunctions_Console_lambda_309542c3_operator_call {
class Element;

// src: reasoned name. The context the inner walk receives: a pointer to the element and the outer visitor's
// three values.
struct ElementRefContext {
    Element** element;  // 00
    void* first;        // 08
    void* second;       // 10
    void* third;        // 18
};

void BGSInventoryItem_ForEachStack_lambda_700a3085(Element*& element, ElementRefContext& context);  // walks the element with the context

// src: reasoned name. A visitor carrying three values that it hands, with each non-null element, to the inner
// walk.
class ElementRefVisitor {
public:
    uint32_t TESScriptFunctions_Console_lambda_309542c3_operator_call(Element*& element);

    void* first;   // 00
    void* second;  // 08
    void* third;   // 10
};

// Walks the element when there is one; always asks for the next element.
uint32_t ElementRefVisitor::TESScriptFunctions_Console_lambda_309542c3_operator_call(Element*& element)
{
    Element* item = element;
    if (item) {
        ElementRefContext context = {&item, first, second, third};
        BGSInventoryItem_ForEachStack_lambda_700a3085(element, context);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_309542c3_operator_call

// @f4 0x140534550  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1884
namespace ns_TESScriptFunctions_Console_lambda_8698aa50_operator_call {
// Closure body: the first time it runs, prints "<index> - <name> (<form id>)" for the captured form to the console,
// using the form's full name when it has one and its editor name otherwise.

class TESForm  // src: RTTI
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
	virtual uint32_t GetFullNameLength();   // slot 57
	virtual const char* GetFullName();      // slot 58

	uint64_t SourceFiles_pArray;   // 08
	uint32_t iFormFlags;   // 10
	uint32_t formID;  // 14
};

const char* TESFullName_GetFullName_TESForm(TESForm* a_form);  // editor name


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct IndexSource
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint32_t index;  // 20
};

struct PrintFormOnce
{
	void TESScriptFunctions_Console_lambda_8698aa50_operator_call();

	bool* printed;         // 00
	IndexSource* source;   // 08
	TESForm** form;        // 10
};

void PrintFormOnce::TESScriptFunctions_Console_lambda_8698aa50_operator_call()
{
	if (*printed)
		return;
	*printed = true;
	const char* name;
	if ((*form)->GetFullNameLength())
		name = (*form)->GetFullName();
	else
		name = TESFullName_GetFullName_TESForm(*form);
	BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("%u - %s (%08X)", source->index, name, (*form)->formID);
}
}   // namespace ns_TESScriptFunctions_Console_lambda_8698aa50_operator_call

// @f4 0x1405345e0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1900
namespace ns_TESScriptFunctions_Console_lambda_81934d21_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Papyrus[];
void TESScriptFunctions_Console_lambda_8698aa50_operator_call(unsigned __int64);
void ConsoleLog_PrintLine(unsigned __int64, void*);

void TESScriptFunctions_Console_lambda_81934d21_operator_call(Object* apThis)
{
	TESScriptFunctions_Console_lambda_8698aa50_operator_call(apThis->u0);
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Papyrus);
}
}   // namespace ns_TESScriptFunctions_Console_lambda_81934d21_operator_call

// @f4 0x140534610  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:2055
namespace ns_ShowGlobalVarsFunctor {
void ConsoleLog_PrintLine(void*, const char*, ...);

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct TESGlobal
{
    virtual void unknown000();
    virtual void GetFormComponentType();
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
    virtual const char* GetFormEditorID();
};

struct Object : TESGlobal
{
    uint8_t GetFormComponentType[0x28];
    float value;
};

int ShowGlobalVarsFunctor(Object* apForm)
{
    if (apForm != nullptr)
    {
        void* logger = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        ConsoleLog_PrintLine(logger, "%s = %0.4f", apForm->GetFormEditorID(), (double)apForm->value);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ShowGlobalVarsFunctor

// @f4 0x1405346c0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:2148
namespace ns_ShowQuestsFunctor {
extern const char str_On[];
extern const char str_Off[];

class ConsoleLog { public: void PrintLine(const char* a_fmt, ...); };
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

class TESForm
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
	virtual const char* GetFullName() const;  // 1D0
};

class QueuedPromoteQuestTask;
class TESQuest : public TESForm
{
public:
	uint32_t GetCurrentStage();
	uint8_t unk08[0xf4 - 0x08];
	uint16_t flags;  // F4
	uint8_t unkF6[0x2d0 - 0xf6];
	QueuedPromoteQuestTask* spPromoteTask_m_pObject;
	bool IsStarted() const { return (flags & 1) != 0; }
	bool IsStopping() const { return ((flags >> 7) & 1) != 0; }
	bool IsRunning() const { return IsStarted() && !IsStopping() && !spPromoteTask_m_pObject; }
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

BSContainer::ForEachResult ShowQuestsFunctor(TESForm* apForm)
{
	TESQuest* quest = static_cast<TESQuest*>(apForm);
	if (quest)
	{
		uint32_t running = quest->IsRunning();
		ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
		log->PrintLine("%s (%s) -- Stage %u", quest->GetFullName(), running ? str_On : str_Off, quest->GetCurrentStage());
	}
	return BSContainer::kContinue;
}
}   // namespace ns_ShowQuestsFunctor

// @f4 0x140534780  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:3468
namespace ns_SetEnv {
struct BSShaderMaterial;
struct BSShaderProperty;
struct NiAVObject;
struct NiObjectNET;

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern BSShaderMaterial BSEffectShaderProperty_ms_RTTI;
extern const char str_Subobject_s[];

bool operator_eq_BSFixedString_char(const BSFixedString& name, const char* text);
const char* BSFixedString_QString(const BSFixedString& name);
void ConsoleLog_PrintLine(ConsoleLog* console, const char* format, const char* name);
void BSShaderProperty_SetMaterial(BSShaderProperty* property, BSShaderMaterial* material, bool update);
void BSShaderProperty_SetFlag(BSShaderProperty* property, uint32_t flag, bool enable);
void BSShaderProperty_ClearRenderPasses(BSShaderProperty* property);


struct NiRefObject {
    virtual void LocalUnk00();
    virtual void Release();

    long m_uiRefCount;
};

struct BSShaderMaterial {
    void* unk00;
    BSShaderMaterial* next;
    uint8_t unk10[0x58];
    NiRefObject* map;
    uint8_t unk70[0x08];
    NiRefObject* normals;
    uint8_t unk80[0x30];
    float scale;
};

struct BSShaderProperty {
    virtual void LocalUnk00();
    virtual void DeleteThis();
    virtual BSShaderMaterial* GetMaterial();

    uint8_t unk08data[0x50];
    BSShaderMaterial* material;
};

struct SubObjectList {
    uint8_t unk00[0x128];
    BSShaderProperty** entries;
    uint8_t unk130[0x02];
    uint16_t count;
};

struct TESForm {
    uint8_t unk00[0x10];
    BSFixedString name;
    uint8_t unk18[0x120];
    BSShaderProperty* shader;
};

struct NiObjectNET {
    virtual void LocalUnk00();
    virtual void DeleteThis();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual SubObjectList* GetSubObjectList();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual TESForm* GetForm();

    uint64_t unk08data;
    BSFixedString name;
};

struct NiAVObject : NiObjectNET {
};

// src: PC_PDB_2019 0x140534780
void SetEnv(NiAVObject* apObj, const char* apSubObjectName,
                   NiRefObject* apMap, NiRefObject* apNormals, float afScale)
{
    if (!apObj->GetForm())
        goto fallback;

    if (apSubObjectName && !operator_eq_BSFixedString_char(apObj->name, apSubObjectName))
        goto fallback;

    TESForm* form;
    form = apObj->GetForm();

    BSShaderProperty* shader;
    shader = form->shader;

    if (shader)
    {
        bool found;
        BSShaderMaterial* node;
        found = false;
        node = shader->GetMaterial();
        while (node)
        {
            if (node == &BSEffectShaderProperty_ms_RTTI)
            {
                found = true;
                break;
            }
            node = node->next;
        }

        BSShaderProperty* property;
        property = found ? shader : 0;

        if (!property)
            return;

        const char* formName;
        formName = BSFixedString_QString(form->name);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Subobject_s, formName);
        BSShaderProperty_SetMaterial(property, property->material, true);
        BSShaderProperty_SetFlag(property, 7, true);

        BSShaderMaterial* material;
        material = property->material;
        NiRefObject* previousMap;
        previousMap = material->map;
        if (previousMap != apMap)
        {
            if (apMap)
                _InterlockedIncrement(&apMap->m_uiRefCount);
            material->map = apMap;
            if (previousMap)
            {
                long remaining;
                remaining = _InterlockedDecrement(&previousMap->m_uiRefCount);
                if (remaining == 0)
                    previousMap->Release();
            }
        }

        material = property->material;
        NiRefObject* previousNormals;
        previousNormals = material->normals;
        if (previousNormals != apNormals)
        {
            if (apNormals)
                _InterlockedIncrement(&apNormals->m_uiRefCount);
            material->normals = apNormals;
            if (previousNormals)
            {
                long remaining;
                remaining = _InterlockedDecrement(&previousNormals->m_uiRefCount);
                if (remaining == 0)
                    previousNormals->Release();
            }
        }

        property->material->scale = afScale;
        return BSShaderProperty_ClearRenderPasses(property);
    }

    return;

fallback:
    SubObjectList* list;
    list = apObj->GetSubObjectList();
    if (!list)
        return;

    list = apObj->GetSubObjectList();
    for (uint32_t index = 0; index < list->count; ++index)
        SetEnv((NiAVObject *)(list->entries[index]), apSubObjectName, apMap, apNormals, afScale);
}
}   // namespace ns_SetEnv

// @f4 0x140534980  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:3931
namespace ns_TESScriptFunctions_Console_lambda_8a26fdde_operator_call {
extern uint64_t objname;
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct Pad8 {
    uint64_t pad;
};

struct ArrayFull : public Pad8, public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Owner {
    ArrayFull* array;
};

struct Item {
    uint8_t pad0[0x10];
    uint64_t key;
};

struct RawFunctor {
    void* vtable;
    void* allocator;
};

uint64_t* TESScriptFunctions_Console_lambda_8a26fdde_operator_call(Owner* owner, Item* apObj)
{
    uint64_t* result = 0;
    if (apObj->key == objname) {
        ArrayFull* arr = owner->array;
        uint32_t cap = arr->capacity;
        RawFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = arr;
        uint32_t index = arr->AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&functor, cap, 8);
        if (index != 0xFFFFFFFF) {
            uint64_t* slot = (uint64_t*)((uint8_t*)arr->data + (uint64_t)index * 8);
            if (slot) {
                *slot = (uint64_t)apObj;
            }
        }
    }
    return result;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_8a26fdde_operator_call

// @f4 0x140534a10  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:3959
namespace ns_TESScriptFunctions_Console_lambda_3b1c5883_operator_call {
extern "C" {
extern const float real_3f800000;
extern unsigned char NiAVObject_RTTI_Type_Descriptor[];
extern unsigned char NiPointLight_RTTI_Type_Descriptor[];
extern unsigned char NiMatrix3_IDENTITY[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned char objname[];
extern unsigned char NiPoint3_ZERO[];

__int64 RTDynamicCast(__int64, int, __int64, __int64, int);
void MemoryManager_UpdateInitState(unsigned char*, unsigned*);
void* MemoryManager_Allocate(unsigned char*, unsigned __int64, unsigned int, bool);
void* NiNode_ctor(void*, unsigned int);
void NiObjectNET_SetName(void*, void*);
void BSGeometryConstructor_ctor(void*, void*);
void BSGeometryConstructor_AddWireSphere(void*, float, const void*, const void*, const void*, unsigned int);
void BSGeometryConstructor_Flush(void*);
void BSGeometryConstructor_dtor(void*);
void NiAVObject_Update(void*, void*);
void* BSFadeNode_FindParentFadeNode(void*);
bool BSFadeNode_UpdateGeomArray(void*, unsigned int);
}

struct VisitorState
{
	void** vtbl;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	void* object;
};

struct PointLightData
{
	__int64 unk00;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	void* component;
	__int64 unk30;
	__int64 unk38;
	__int64 unk40;
	__int64 unk48;
	__int64 unk50;
	__int64 unk58;
	float translateX;
	float translateY;
	float translateZ;
	unsigned int unk6c;
	unsigned int unk70;
	unsigned int unk74;
	unsigned int unk78;
	unsigned int unk7c;
	unsigned int unk80;
	unsigned int unk84;
	unsigned int unk88;
	unsigned int unk8c;
	unsigned int unk90;
	unsigned int unk94;
	unsigned int unk98;
	unsigned int unk9c;
	unsigned int unka0;
	unsigned int unka4;
	unsigned int unka8;
	float brightness;
	unsigned int unkb0;
	unsigned int unkb4;
	unsigned int unkb8;
	unsigned int unkbc;
	unsigned int unkc0;
	unsigned int unkc4;
	unsigned int unkc8;
	unsigned int unkcc;
	unsigned int unkd0;
	unsigned int unkd4;
	unsigned int unkd8;
	unsigned int unkdc;
	unsigned int unke0;
	unsigned int unke4;
	unsigned int unke8;
	unsigned int unkec;
	unsigned int unkf0;
	unsigned int unkf4;
	unsigned int unkf8;
	unsigned int unkfc;
	unsigned int unk100;
	unsigned int unk104;
	unsigned int unk108;
	unsigned int unk10c;
	unsigned int unk110;
	unsigned int unk114;
	unsigned int unk118;
	unsigned int unk11c;
	unsigned int unk120;
	unsigned int unk124;
	unsigned int unk128;
	float colorRed;
	float colorGreen;
	float colorBlue;
	float intensity;
};


struct NiUpdateData
{
	float fTime;
	unsigned int pad04;
	void* pCamera;
	__int64 unk10;
	unsigned int FadeNodeDepth;
};

struct GeometryConstructor
{
	__int64 unk00;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	__int64 unk28;
	__int64 unk30;
	__int64 unk38;
	__int64 unk40;
	__int64 unk48;
	__int64 unk50;
	__int64 unk58;
};

struct NodeData
{
	__int64 unk00;
	__int64 unk08;
	__int64 unk10;
	__int64 unk18;
	__int64 unk20;
	__int64 unk28;
	__int64 unk30;
	__int64 unk38;
	__int64 unk40;
	__int64 unk48;
	__int64 unk50;
	__int64 unk58;
	float translateX;
	float translateY;
	float translateZ;
};

__int64 TESScriptFunctions_Console_lambda_3b1c5883_operator_call(void* apObj, VisitorState* state)
{
	if (reinterpret_cast<NiNode*>(state)->IsLight() != 0)
	{
		__int64 zero = 0;
		PointLightData* light = (PointLightData*)RTDynamicCast((__int64)state, 0, (__int64)NiAVObject_RTTI_Type_Descriptor, (__int64)NiPointLight_RTTI_Type_Descriptor, (int)zero);
		if (light != nullptr)
		{
			NiColorA c;
			NiUpdateData upd;
			GeometryConstructor bsg;

			c.r = light->colorRed;
			c.g = light->colorGreen;
			c.b = light->colorBlue;
			c.a = real_3f800000;
			float radius = light->intensity * light->brightness;

			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

			void* raw = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140u, 0x10u, true);
			NodeData* node;
			if (raw != nullptr)
				node = (NodeData*)NiNode_ctor(raw, 0);
			else
				node = (NodeData*)zero;

			NiObjectNET_SetName(node, objname);
			node->translateX = light->translateX;
			node->translateY = light->translateY;
			node->translateZ = light->translateZ;

			void* component = light->component;
			void** componentVtbl = *(void***)component;
			((void (__fastcall *)(void*, NodeData*, bool))componentVtbl[0x3a])(component, node, true);

			BSGeometryConstructor_ctor(&bsg, node);
			BSGeometryConstructor_AddWireSphere(&bsg, radius, NiPoint3_ZERO, &c, NiMatrix3_IDENTITY, (unsigned int)zero);
			BSGeometryConstructor_Flush(&bsg);
			upd.pCamera = (void*)zero;
			upd.unk10 = zero;
			upd.FadeNodeDepth = (unsigned int)zero;
			upd.fTime = 0.0f;
			NiAVObject_Update(node, &upd);
			BSGeometryConstructor_dtor(&bsg);
		}
	}

	void* object = state->object;
	if (object != nullptr)
	{
		for (;;)
		{
			void* fadeNode;
			do
			{
				fadeNode = BSFadeNode_FindParentFadeNode(object);
			} while (fadeNode == nullptr);
			BSFadeNode_UpdateGeomArray(fadeNode, 0xFFFFFFFFu);
		}
	}
	return BSVisit::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_3b1c5883_operator_call

// @f4 0x140534c30  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:4166
namespace ns_TESScriptFunctions_Console_lambda_541a261e_operator_call {
struct Console;
struct InternedString;

struct DebugEntry
{
    std::aligned_storage<0x4c, 4>::type entryHeader;
    bool enabled;
    std::aligned_storage<0x1b8, 8>::type entryDetails;
    const InternedString* name;
};

extern Console* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

const char* BSFixedString_QString(const InternedString* const* string);
void ConsoleLog_PrintLine(Console* console, const char* format, ...);

void TESScriptFunctions_Console_lambda_541a261e_operator_call(void* context, const DebugEntry* apR)
{
    const bool enabled = apR->enabled;
    const char* name = BSFixedString_QString(&apR->name);
    return ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "   %s %s", name, enabled ? ": ENABLED" : "");
}
}   // namespace ns_TESScriptFunctions_Console_lambda_541a261e_operator_call

// @f4 0x140534c80  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:4168
namespace ns_TESScriptFunctions_Console_lambda_541a261e_helper_func_cdecl {

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

// src: modding community (BSFixedString: a pointer to a pooled string entry)
class BSFixedString {
public:
    const char* BSFixedString_QString() const;  // c_str: the entry's text, or null when empty

    void* data;
};

// src: reasoned name. An entry with an enabled flag at +0x4c and a name at +0x208, listed on the console.
class Renderer {
public:
    void TESScriptFunctions_Console_lambda_541a261e_helper_func_cdecl() const;

    char unk00[0x4c];
    bool bEnabled;  // 4c
    char unk4d[0x208 - 0x4d];
    BSFixedString name;  // 208
};

// Prints the entry's name, marked when it is enabled.
void Renderer::TESScriptFunctions_Console_lambda_541a261e_helper_func_cdecl() const
{
    bool isEnabled = bEnabled;
    const char* text = name.BSFixedString_QString();
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("   %s %s", text, isEnabled ? ": ENABLED" : "");
}
}   // namespace ns_TESScriptFunctions_Console_lambda_541a261e_helper_func_cdecl

// @f4 0x140534d00  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:6417
namespace ns_TESScriptFunctions_Console_lambda_bddc1f6b_operator_call {
extern "C" void* BSstristr_BGSModelMaterialSwap(void* self, void* a);
extern "C" void ConsoleLog_PrintLine(void* self, const char* fmt, ...);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct Cls {
    void* unk00;
    uint8_t* unk08;
};

extern "C" void TESScriptFunctions_Console_lambda_bddc1f6b_operator_call(Cls* self, void* apCell, void* apFile)
{
    if (apCell == nullptr) {
        return;
    }
    void* rbx = apCell;
    void* rsi = apFile;
    void* r = BSstristr_BGSModelMaterialSwap(rbx, self->unk00);
    if (r != nullptr) {
        if (*self->unk08 == 0) {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "----EXTERIOR CELLS--------------------");
            *self->unk08 = 1;
        }
        if (rsi != nullptr) {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "%s CELL: %s'", rsi, rbx);
            return;
        }
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "CELL: %s'", rbx);
    }
}
}   // namespace ns_TESScriptFunctions_Console_lambda_bddc1f6b_operator_call

// @f4 0x140534dd0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:6685
namespace ns_TESScriptFunctions_Console_lambda_4b0f2976_operator_call {
struct NamedObject {
    void* vtable;
    uint64_t unk08;
    BSFixedString name;
};

struct NameSearchFunctor {
    const char* text;
    NamedObject** result;

    // Returns true while no match has been recorded so iteration continues.
    bool operator()(NamedObject*& candidate);
};

const char* BSFixedString_QString(const BSFixedString* str);
const char* BSstristr_BGSModelMaterialSwap(const char* text, const char* substring);

bool NameSearchFunctor::operator()(NamedObject*& candidate) // src: reasoned
{
    if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(&candidate->name), this->text)) {
        *this->result = candidate;
    }
    return *this->result == nullptr;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_4b0f2976_operator_call

// @f4 0x140534ee0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:7233
namespace ns_SetDebugData {
extern uint8_t ImageSpaceManager_bEOFEnabled;
extern uint8_t bdebugSetS;
extern void* BSShaderManager_St;
extern void* tes_2;
extern void* BGSTerrainManager_spLODLandRoot;
extern int BSShaderManager_St_usDebugMode;

void* TES_GetWorldSpace(void* object);
void* TESWorldSpace_GetTerrainManager(void* object, int index);

struct Object {
    uint8_t unk00[0x226];
    uint8_t flag;
};

struct Vtbl {
    uint8_t unk00[0x168];
    void (*unk168)(void* self, uint8_t flag);
};

void SetDebugData(int aeMode)
{
    uint8_t enabled = aeMode != BSShaderManager::BSSM_RENDER_NORMAL;
    bdebugSetS = enabled;

    if (ImageSpaceManager_bEOFEnabled != 0)
        ImageSpaceManager_bEOFEnabled = !enabled;

    if (BSShaderManager_St != 0)
        ((Object*)BSShaderManager_St)->flag = enabled;

    if (TES_GetWorldSpace(tes_2) != 0)
    {
        void* found = TESWorldSpace_GetTerrainManager(TES_GetWorldSpace(tes_2), 0);
        if (found != 0 && BGSTerrainManager_spLODLandRoot != 0)
        {
            Vtbl* vtbl = *(Vtbl**)BGSTerrainManager_spLODLandRoot;
            vtbl->unk168(BGSTerrainManager_spLODLandRoot, bdebugSetS);
        }
    }

    BSShaderManager_St_usDebugMode = aeMode;
}
}   // namespace ns_SetDebugData

// @f4 0x140534f90  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:8503
#pragma push_macro("VPAD1")
#pragma push_macro("VPAD20")
#pragma push_macro("VPAD5")
#define VPAD1(n) virtual void vp##n()
#define VPAD5(n) VPAD1(n##_0); VPAD1(n##_1); VPAD1(n##_2); VPAD1(n##_3); VPAD1(n##_4)
#define VPAD20(n) VPAD5(n##a); VPAD5(n##b); VPAD5(n##c); VPAD5(n##d)

struct InnerV168 {
    VPAD20(0); VPAD20(1); VPAD5(2);
    virtual void v168(bool b); // 45 = 0x168 / 8
};

struct FormV460 {
    VPAD20(0); VPAD20(1); VPAD20(2); VPAD20(3); VPAD20(4); VPAD20(5); VPAD20(6);
    virtual InnerV168* v460(); // 140 = 0x460 / 8
    uint8_t unk08[0x1a - 0x08];
    uint8_t type1a;
};

struct FlagObj {
    uint8_t flag00;
};

uint32_t call_v460_v168(FlagObj* self, FormV460* apRef) {
    if (apRef) {
        FormV460* casted = (apRef->type1a == 0x41) ? apRef : nullptr;
        if (casted && apRef->v460()) {
            apRef->v460()->v168(self->flag00 == 0);
        }
    }
    return 1;
}
#pragma pop_macro("VPAD1")
#pragma pop_macro("VPAD20")
#pragma pop_macro("VPAD5")

// @f4 0x140535000  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:8603
namespace ns_ConsoleShaderError {
// Same code as 0x1400e33f0 (matched). Original name unknown.

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
void ConsoleLog_PrintLine(void*, void*);

void ConsoleShaderError(void* apErrorString)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, apErrorString);
}
}   // namespace ns_ConsoleShaderError

// @f4 0x140535050  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:9265
namespace ns_TESScriptFunctions_Console_lambda_093af637_operator_call {
struct SceneObject;
struct SceneDispatch {
    void (*otherMethods[45])();
    void (*setVisible)(SceneObject*, bool);
};

struct SceneObject {
    SceneDispatch* dispatch;
    uint64_t state;
    const char* name;
};

struct MarkerSettings {
    uint32_t mode;
};

extern const char* BSFixedString_QString(const char* const*);
extern const void* BSstristr_BGSModelMaterialSwap(const char*, const char*);
extern void BSShaderUtil_TintGeometry(SceneObject*, void*, bool);
extern void BSShaderUtil_UndoTintGeometry(SceneObject*);

struct MarkerVisitor {
    const MarkerSettings* settings;
    void* hiddenMaterial;
    void* alternateMaterial;

    void TESScriptFunctions_Console_lambda_093af637_operator_call(SceneObject* object);
};

void MarkerVisitor::TESScriptFunctions_Console_lambda_093af637_operator_call(SceneObject* apGeom)
{
    const char* name = BSFixedString_QString(&apGeom->name);
    if (name && BSstristr_BGSModelMaterialSwap(name, "EditorMarker")) {
        return;
    }

    apGeom->dispatch->setVisible(apGeom, false);
    switch (settings->mode) {
    case 2:
        return BSShaderUtil_TintGeometry(apGeom, alternateMaterial, true);
    case 1:
        BSShaderUtil_TintGeometry(apGeom, hiddenMaterial, false);
        return apGeom->dispatch->setVisible(apGeom, true);
    case 0:
        BSShaderUtil_UndoTintGeometry(apGeom);
        break;
    }
}
}   // namespace ns_TESScriptFunctions_Console_lambda_093af637_operator_call

// @f4 0x140535330  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:9408
namespace ns_TESScriptFunctions_Console_lambda_bd2d5454_operator_call {
void BSVisit_TraverseScenegraphAVObjects_lambda_509520d7(void*, void*);

int TESScriptFunctions_Console_lambda_bd2d5454_operator_call(void* apArg1, void* ap3D)
{
    BSVisit_TraverseScenegraphAVObjects_lambda_509520d7(ap3D, *(void**)apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_bd2d5454_operator_call

// @f4 0x140535370  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:9388
namespace ns_TESScriptFunctions_Console_lambda_f6eafd25_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void TESScriptFunctions_Console_lambda_093af637_operator_call(unsigned __int64);

unsigned int TESScriptFunctions_Console_lambda_f6eafd25_operator_call(Object* apThis)
{
	TESScriptFunctions_Console_lambda_093af637_operator_call(apThis->u0);
	return BSVisit::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_f6eafd25_operator_call

// @f4 0x140535660  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12014
uint64_t BGSStoryTeller_BeginStartUpQuest(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

uint32_t StartQuestsFunctor(uint64_t apForm)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apForm + 0xf4);
    if ((value1 & 1) != 0) {
        return 1;
    }
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
    BGSStoryTeller_BeginStartUpQuest(value2, apForm);
    return 1;
}

// @f4 0x140535690  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12048
namespace ns_CompleteAllQuestStagesFunctor {
// src: modding community (BSTArray over the shared allocator and base, with its iterator)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESQuest;

// src: PC_PDB_2019 (TESQuestStage)
class TESQuestStage
{
public:
    bool SetDone(TESQuest* apQuest, bool abDone);
};

enum QUEST_OBJECTIVE_STATE
{
    QUEST_OBJECTIVE_STATE_DORMANT = 0,
    QUEST_OBJECTIVE_STATE_DISPLAYED = 1,
    QUEST_OBJECTIVE_STATE_COMPLETED = 2,
    QUEST_OBJECTIVE_STATE_COMPLETED_DISPLAYED = 3,
};

// src: PC_PDB_2019 (BGSQuestObjective)
class BGSQuestObjective
{
public:
    void SetState(QUEST_OBJECTIVE_STATE aeState);
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PC_PDB_2019 (TESQuest: its stages at 0x100, its objectives at 0x118)
class TESQuest : public TESForm
{
public:
    char cData008[0x100 - 0x08];
    BSTArray<TESQuestStage*> StagesA;          // 0x100
    BSTArray<BGSQuestObjective*> ObjectivesA;  // 0x118
};

namespace
{
    // Marks every stage of a quest done and shows every objective completed.
    // src: PC_PDB_2019 0x140535690
    BSContainer::ForEachResult CompleteAllQuestStagesFunctor(TESForm* apForm)
    {
        TESQuest* pQuest = static_cast<TESQuest*>(apForm);
        for (BSTArray<TESQuestStage*>::iterator it = pQuest->StagesA.begin(), itEnd = pQuest->StagesA.end(); it != itEnd; ++it)
            (*it)->SetDone(pQuest, true);
        for (BSTArray<BGSQuestObjective*>::iterator it = pQuest->ObjectivesA.begin(), itEnd = pQuest->ObjectivesA.end(); it != itEnd; ++it)
        {
            BGSQuestObjective* pObjective = *it;
            pObjective->SetState(QUEST_OBJECTIVE_STATE_DISPLAYED);
            pObjective->SetState(QUEST_OBJECTIVE_STATE_COMPLETED_DISPLAYED);
        }
        return BSContainer::Continue;
    }
}
}   // namespace ns_CompleteAllQuestStagesFunctor

// @f4 0x140535770  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12052
extern "C" {
    void TESQuestStage_SetDone(void* param_rcx, void* param_rdx, uint8_t param_r8);
}

int32_t TESScriptFunctions_Console_lambda_d9673309_operator_call(void* self, void* apStage)
{
    void* param_rcx_deref = *(void**)self;
    void* param_rdx_val = apStage;

    TESQuestStage_SetDone(param_rdx_val, param_rcx_deref, 1);

    return 1;
}

// @f4 0x1405357b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12056
namespace ns_TESScriptFunctions_Console_lambda_6a8ffa4d_operator_call {
void BGSQuestObjective_SetState(void*, int);

int TESScriptFunctions_Console_lambda_6a8ffa4d_operator_call(void* apArg1, void* apObj)
{
    BGSQuestObjective_SetState(apObj, QOS_DISPLAYED);
    BGSQuestObjective_SetState(apObj, QOS_COMPLETED_DISPLAYED);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_6a8ffa4d_operator_call

// @f4 0x1405357f0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12287
namespace ns_TopicClearSayOncesFunctor {
void TESTopicInfo_ResetSaidOnceFlags(void*);

int TopicClearSayOncesFunctor(void* apInfo)
{
    if (apInfo != 0)
    {
        TESTopicInfo_ResetSaidOnceFlags(apInfo);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TopicClearSayOncesFunctor

// @f4 0x140535810  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12294
// src: reasoned name. A node with a BSTArray of child nodes at +0x50.
class TreeNode {
public:
    static uint32_t TopicClearSayOncesFunctor(TreeNode* node);  // visits one child (null-safe), returns 1 to go on
    static uint32_t ClearSayOnceFlagFunctor(TreeNode* node);

    char unk00[0x50];
    TreeNode** children;     // 50
    uint32_t childCapacity;  // 58
    uint32_t pad5c;          // 5c
    uint32_t childCount;     // 60
};

// Visits the node's children until one asks to stop; a null node is skipped.
uint32_t TreeNode::ClearSayOnceFlagFunctor(TreeNode* node)
{
    if (node) {
        uint32_t i = 0;
        uint32_t result;
        do {
            if (i >= node->childCount) {
                break;
            }
            result = TopicClearSayOncesFunctor(node->children[i]);
            ++i;
        } while (result == 1);
    }
    return 1;
}

// @f4 0x140535860  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12320
namespace ns_Script_ResetDialogueFlags_MobDialogueFlagResetter_Operate {
struct Notifier;
struct FlagSet;

// Shared record guarded by its lock.
struct ExtraDataList
{
    void* vtable;
    uint8_t flags[0x18];  // 0x08
    uint64_t ExtraRWLock;        // 0x20
};

// Reference whose record and notifier this function touches.
struct Actor
{
    uint8_t headerData[0x100];
    ExtraDataList* spExtraList;  // 0x100
    uint8_t ownerData[0x1f8];
    Notifier* pCurrentProcess;     // 0x300
};

void AIProcess_SetGreetingFlag(Notifier* notifier, bool value);
void BSReadWriteLock_LockForWrite(ReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(ReadWriteLock* lock);
void BaseExtraList_RemoveExtra_uchar(FlagSet* flags, uint8_t flag) throw();

// Holds the write lock for the scope.
struct AutoWriteLock
{
    ReadWriteLock* lock;

    explicit AutoWriteLock(ReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    ~AutoWriteLock()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

// Resets the owner's notifier and sets flag 0x6f on its record under the record's write lock.
void Script_ResetDialogueFlags_MobDialogueFlagResetter_Operate(void* context, Actor* apActor)
{
    if (apActor->pCurrentProcess)
        AIProcess_SetGreetingFlag(apActor->pCurrentProcess, false);

    ExtraDataList* record = apActor->spExtraList;
    AutoWriteLock guard(reinterpret_cast<ReadWriteLock*>(&record->ExtraRWLock));
    BaseExtraList_RemoveExtra_uchar(reinterpret_cast<FlagSet*>(record->flags), 0x6f);
}
}   // namespace ns_Script_ResetDialogueFlags_MobDialogueFlagResetter_Operate

// @f4 0x1405358c0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12596
uint64_t BSFaceGenPendingHeadData_ctor(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t, uint8_t, uint32_t, uint64_t);

extern unsigned char Script_ModifyFaceGen_ReplaceHeadTask_vftable[];

uint64_t Script_ModifyFaceGen_ReplaceHeadTask_ctor(uint64_t self, uint64_t apNPC, uint64_t ahActor, uint64_t abChargen)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(ahActor);
    outputValue1 = value1;
    BSFaceGenPendingHeadData_ctor(self, apNPC, reinterpret_cast<uintptr_t>(&outputValue1), abChargen, 1, static_cast<uint8_t>(0), IO_TASK_PRIORITY_CRITICAL, static_cast<uint64_t>(0));
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Script_ModifyFaceGen_ReplaceHeadTask_vftable);
    return self;
}

// @f4 0x140535910  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12599
namespace ns_Script_ModifyFaceGen_ReplaceHeadTask_PostProcess {
struct Actor;
struct ActorProcess;
struct ReplaceHeadTask;
struct SceneObject;
struct SceneOwner;

struct NiRefObject
{
    virtual void Retain();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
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
    uint8_t cFormType;
    uint8_t formState;
    uint32_t changeFlags;
    NiRefObject lifetime;

    Actor* AsActor()
    {
        return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }
};

struct ActorOperations
{
    void* referenceOperations[130];
    SceneObject* (*GetAttachment)(Actor* actor);
    void* actorOperations[9];
    SceneObject* (*GetSceneRoot)(Actor* actor);
};

struct Actor
{
    ActorOperations* operations;
    uint64_t actorState[95];
    ActorProcess* process;
};

struct SceneObjectOperations
{
    void* objectOperations[4];
    void* (*GetSceneNode)(SceneObject* object);
};

struct SceneOwnerOperations
{
    void* ownerOperations[61];
    void (*RemoveAttachment)(SceneOwner* owner, SceneObject* object);
};

struct SceneOwner
{
    SceneOwnerOperations* operations;
};

struct SceneObject
{
    SceneObjectOperations* operations;
    uint64_t objectState[4];
    SceneOwner* owner;
};

struct SceneUpdate
{
    float time;
    void* camera;
    void* context;
    uint32_t flags;
};

struct ReplaceHeadTask
{
    uint64_t updateState[13];
    ReferenceHandle actorHandle;
    void PostProcess();
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle* handle, TESObjectREFR** result);
void RecurseAndRemoveObjectsFromPalette(SceneObject* attachment, SceneObject* replacement);
void AIProcess_SetFaceSkinnedNode(ActorProcess* process, SceneObject* replacement);
void BSFaceGenPendingHeadData_Attach_TESObjectREFR(ReplaceHeadTask* update, TESObjectREFR* reference);
void NiAVObject_Update(SceneObject* root, SceneUpdate* update);

void ReplaceHeadTask::PostProcess()
{
    ReferenceHandle handle = actorHandle;
    TESObjectREFR* spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &spref);
    TESObjectREFR* reference = spref;
    if (reference)
    {
        Actor* typed = spref->AsActor();
        if (typed)
        {
            Actor* actor = reference->AsActor();
            ActorProcess* process = actor->process;
            SceneObject* root = actor->operations->GetSceneRoot(actor);
            if (root && root->operations->GetSceneNode(root))
            {
                SceneObject* attachment = actor->operations->GetAttachment(actor);
                if (attachment && attachment->owner)
                {
                    RecurseAndRemoveObjectsFromPalette(attachment, 0);
                    AIProcess_SetFaceSkinnedNode(process, 0);
                    attachment->owner->operations->RemoveAttachment(attachment->owner, attachment);
                }
            }

            BSFaceGenPendingHeadData_Attach_TESObjectREFR(this, reference);
            if (root)
            {
                SceneUpdate UpdateData;
                UpdateData.time = 0.0f;
                UpdateData.camera = 0;
                UpdateData.context = 0;
                UpdateData.flags = 0;
                NiAVObject_Update(root, &UpdateData);
            }
        }
        reference->lifetime.Release();
    }
}
}   // namespace ns_Script_ModifyFaceGen_ReplaceHeadTask_PostProcess

// @f4 0x140535a60  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:12986
namespace ns_BinaryStreamWithRescan {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct BSResourceNiBinaryStream
{
    typedef void (*DeleteFn)(BSResourceNiBinaryStream*, uint32_t);

    DeleteFn* dispatch;
    size_t m_uiAbsoluteCurrentPos;
    void* spStream;
    void* pBuffer;
    size_t uiStreamPos;
    uint32_t eLastError;
};

BSResourceNiBinaryStream* BSResourceNiBinaryStream_ctor_char(BSResourceNiBinaryStream* stream, const char* path, bool writable,
                              const char* root, bool useBufferedReads);
uint32_t BSResource_RescanFor(const char* path, void* location, bool writable);

inline BSResourceNiBinaryStream* AllocateResourceStream()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<BSResourceNiBinaryStream*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSResourceNiBinaryStream), 0, false));
}

BSResourceNiBinaryStream* BinaryStreamWithRescan(const char* apFilename)
{
    BSResourceNiBinaryStream* memory = AllocateResourceStream();
    BSResourceNiBinaryStream* stream = memory ? BSResourceNiBinaryStream_ctor_char(memory, apFilename, false, 0, false) : 0;
    if (stream->eLastError == BSResource::EC_NOT_EXIST && BSResource_RescanFor(apFilename, 0, false) == 0)
    {
        stream->dispatch[0](stream, 1);
        BSResourceNiBinaryStream* replacement = AllocateResourceStream();
        if (replacement)
            return BSResourceNiBinaryStream_ctor_char(replacement, apFilename, false, 0, false);
        return 0;
    }
    return stream;
}
}   // namespace ns_BinaryStreamWithRescan

// @f4 0x140535b60  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:13002
namespace ns_RunBatch {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern class UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_ZERO = 0 };

void* BinaryStreamWithRescan(char const* fileName) throw();
void Console_CreateConsoleMenu() throw();
void MemoryManager_UpdateInitState(char* manager, unsigned int* state) throw();
void* MemoryManager_Allocate(void* manager, unsigned long long size, unsigned int alignment, bool aligned) throw();
BSFixedString const& InterfaceStrings_QConsole() throw();

class UIMessage
{
protected:
    UIMessage() throw();
public:
    virtual ~UIMessage();

    char pad08[0x10];       // 0x08
};

// src: RTTI
class ConsoleData : public UIMessage
{
public:
    ConsoleData() throw() : type(5), pString(0), hPickRef_iBits(0), pData(0) {}
    virtual ~ConsoleData();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }

    unsigned int type;      // 0x18
    unsigned int pad1c;
    void* pString;          // 0x20
    unsigned int hPickRef_iBits;   // 0x28
    unsigned int pad2c;
    void* pData;            // 0x30
};

class UIMessageQueue
{
public:
    template <class T>
    void AddMessage(BSFixedString const& name, UI_MESSAGE_TYPE type, std::unique_ptr<T>& message) throw();
};

// src: PC_PDB_2019 0x140535b60
void RunBatch(char const* apFileName)
{
    void* pdata = BinaryStreamWithRescan(apFileName);
    Console_CreateConsoleMenu();
    ConsoleData* p = new ConsoleData;
    p->pData = pdata;
    p->type = 2;
    std::unique_ptr<ConsoleData> message(p);
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->AddMessage<ConsoleData>(InterfaceStrings_QConsole(), UI_MESSAGE_TYPE_ZERO, message);
}
}   // namespace ns_RunBatch

// @f4 0x140535c40  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18191
namespace ns_TESScriptFunctions_Console_lambda_cb2327f1_operator_call {
struct Target;
void AddUnique_Actor(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESScriptFunctions_Console_lambda_cb2327f1_operator_call(Target** slot)
{
    AddUnique_Actor(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_cb2327f1_operator_call

// @f4 0x140535c70  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18200
namespace ns_TESScriptFunctions_Console_lambda_c929359e_operator_call {
struct Target;
void AddUnique_Actor(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESScriptFunctions_Console_lambda_c929359e_operator_call(Target** slot)
{
    AddUnique_Actor(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_c929359e_operator_call

// @f4 0x140535f90  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18590
namespace ns_TESScriptFunctions_Console_lambda_b95d244f_operator_call {
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern "C" void ConsoleLog_PrintLine(void* logger, const char* format, ...);

// The form object's virtual table: the display-name accessor sits at +0xd0.
// src: reasoned name
struct FormVtbl {
    void* unused[0x1a];
    void (*getDisplayName)(void* self, char* buffer, uint32_t size);
};

// Emits one debug line describing a form.  src: reasoned name
int TESScriptFunctions_Console_lambda_b95d244f_operator_call(void* unused, uint32_t auiID, void* apForm)
{
    char ptemp[0x104];
    memset(ptemp, 0, 0x104);

    if (apForm != NULL) {
        FormVtbl* vtbl = *(FormVtbl**)apForm;
        vtbl->getDisplayName(apForm, ptemp, 0x104);
    } else {
        FormatTextBuffer(ptemp, 0x104, "<UNKNOWN TEMP FORM>");
    }

    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "-(%08X) : %s", auiID, ptemp);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_b95d244f_operator_call

// @f4 0x140536060  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18848
namespace ns_TESScriptFunctions_Console_lambda_20265e55_operator_call {
class BSFixedString
{
public:
    ~BSFixedString();

    uint32_t QLength() const;
    const char* QString() const;

    const char* pData;
};


template <class T, class Allocator, uint32_t PAGE_SIZE>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char cElements[sizeof(T) * PAGE_SIZE];
        Page* pNext;
    };

    uint32_t GetSize() const { return uiSize; }

    void ForEach(struct AppendStringFunctor& arFunctor);

    static T* GetPageEnd(Page* apPage) { return reinterpret_cast<T*>(apPage) + PAGE_SIZE; }
    static Page*& GetNextPage(Page* apPage) { return *reinterpret_cast<Page**>(GetPageEnd(apPage)); }

    void RemoveHeadPage()
    {
        Page* pNextPage = GetNextPage(pHead);
        if (pHead == pTailPage) {
            pBack = 0;
            pFront = 0;
            ppTail = &pHead;
            pTailPage = 0;
        } else {
            pFront = reinterpret_cast<T*>(pNextPage);
        }
        this->Deallocate(pHead);
        pHead = pNextPage;
    }

    void PopFront()
    {
        pFront->~T();
        if (++pFront >= GetPageEnd(pHead)) {
            RemoveHeadPage();
        }
        --uiSize;
    }

    __forceinline void Clear()
    {
        while (uiSize) {
            PopFront();
        }
        while (pHead) {
            RemoveHeadPage();
        }
        pTailPage = 0;
        pBack = 0;
        pFront = 0;
        ppTail = &pHead;
        while (pFreePages) {
            Page* pNextPage = GetNextPage(pFreePages);
            this->Deallocate(pFreePages);
            pFreePages = pNextPage;
        }
    }

    Page* pHead;       // 08
    Page** ppTail;     // 10
    Page* pTailPage;   // 18
    Page* pFreePages;  // 20
    T* pBack;          // 28
    T* pFront;         // 30
    uint32_t uiSize;   // 38
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StringArena;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

class BSInputEnableManager
{
public:
    static void UserEventFlagsToStrings(uint32_t auiFlags, bool abEnabled, StringArena& arStrings);
    static void OtherEventFlagsToStrings(uint32_t auiFlags, bool abEnabled, StringArena& arStrings);
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct InputEnableLayerInfo
{
    uint32_t uiLayerID;        // 00
    BSFixedString strName;     // 08
    uint32_t uiUserEventFlags; // 10
    uint32_t uiOtherEventFlags;// 14
};

// Appends each string to the line, with the separator between them.
struct AppendStringFunctor
{
    bool operator()(const BSFixedString& arString) const;

    bool& bFirst;
    char (&cBuffer)[256];
    const char*& pSeparator;
};

struct LayerPrinter
{
    StringArena& kStrings;
};

int TESScriptFunctions_Console_lambda_20265e55_operator_call(LayerPrinter* apPrinter, const InputEnableLayerInfo& arLayer)
{
    if (arLayer.strName.QLength() == 0) {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("\tLayer %u: ", arLayer.uiLayerID);
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("\tLayer %u - %s: ", arLayer.uiLayerID, arLayer.strName.QString());
    }
    apPrinter->kStrings.Clear();
    BSInputEnableManager::UserEventFlagsToStrings(arLayer.uiUserEventFlags, false, apPrinter->kStrings);
    BSInputEnableManager::OtherEventFlagsToStrings(arLayer.uiOtherEventFlags, false, apPrinter->kStrings);

    StringArena& kStrings = apPrinter->kStrings;
    const char* pSeparator = ", ";
    char cBuffer[256] = {0};
    FormatTextBuffer(cBuffer, sizeof(cBuffer), "\t\t");
    if (kStrings.GetSize() > 0) {
        bool bFirst = true;
        AppendStringFunctor kAppend = {bFirst, cBuffer, pSeparator};
        kStrings.ForEach(kAppend);
    } else {
        strcat_s(cBuffer, "NONE");
    }
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(cBuffer);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_20265e55_operator_call

// @f4 0x1405362b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:19345
namespace ns_TESScriptFunctions_Console_lambda_f6ff6b13_operator_call {

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

// src: modding community (TESForm: virtual GetFormEditorID at slot 0x3a, formID at +0x14)
class TESFileArray;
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
    virtual const char* GetFormEditorID() const;  // slot 0x3a

    TESFileArray* sourceFiles;   // 08
    uint32_t formFlags;  // 10
    uint32_t formID;     // 14
};

// src: reasoned name. A form visitor that lists each form it is given on the console.
class PrintFormVisitor {
public:
    uint32_t TESScriptFunctions_Console_lambda_f6ff6b13_operator_call(TESForm* form);
};

// Prints "-<editor id> (<form id>)" and asks for the next form.
uint32_t PrintFormVisitor::TESScriptFunctions_Console_lambda_f6ff6b13_operator_call(TESForm* apLoc)
{
    uint32_t formID = apLoc->formID;
    ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    console->ConsoleLog_PrintLine("-%s (%08X)", apLoc->GetFormEditorID(), formID);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_f6ff6b13_operator_call

// @f4 0x140536300  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:19348
namespace ns_TESScriptFunctions_Console_lambda_f6ff6b13_helper_func_cdecl {

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton

// src: modding community (TESForm: virtual GetFormEditorID at slot 0x3a, formID at +0x14)
class TESFileArray;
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
    virtual const char* GetFormEditorID() const;  // slot 0x3a

    TESFileArray* sourceFiles;   // 08
    uint32_t formFlags;  // 10
    uint32_t formID;     // 14
};

// src: reasoned name. Lists one form on the console, as the visitor at 0x1405362b0 does.
uint32_t TESScriptFunctions_Console_lambda_f6ff6b13_helper_func_cdecl(TESForm* apLoc)
{
    uint32_t formID = apLoc->formID;
    ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
    console->ConsoleLog_PrintLine("-%s (%08X)", apLoc->GetFormEditorID(), formID);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_f6ff6b13_helper_func_cdecl

// @f4 0x140536360  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:19422
namespace ns_TESScriptFunctions_Console_lambda_573b1479_operator_call {
class TESObjectREFR;

class TESObjectREFR
{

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
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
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
	virtual void V76();
	virtual void V77();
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
	virtual void ResetInventory(unsigned int);
	char pad08[0x12];
	unsigned char cFormType;
	char pad1b[0x9d];
	unsigned __int64 pParentCell;
};

extern unsigned __int64 tes_2;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ModelLoader;
unsigned char TES_IsCellLoaded(unsigned __int64, unsigned __int64, unsigned int);
void ModelLoader_QueueReference(unsigned __int64, TESObjectREFR*, unsigned int, unsigned int);

unsigned int TESScriptFunctions_Console_lambda_573b1479_operator_call(void*, TESObjectREFR* apRef)
{
	if (apRef)
	{
	apRef->ResetInventory(0);
	if ((apRef->cFormType == 0x41 ? apRef : 0))
	{
	unsigned char cellLoaded = TES_IsCellLoaded(tes_2, apRef->pParentCell, 0);
	if ((unsigned char)cellLoaded)
	{
	ModelLoader_QueueReference(BSTSingletonSDMBase_pinstanceS_ModelLoader, apRef, IO_TASK_PRIORITY_HIGH, 0);
	}
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_573b1479_operator_call

// @f4 0x1405363d0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:19431
namespace ns_TESScriptFunctions_Console_lambda_573b1479_helper_func_cdecl {
class TESObjectREFR;

class TESObjectREFR
{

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
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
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
	virtual void V76();
	virtual void V77();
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
	virtual void ResetInventory(unsigned int);
	char pad08[0x12];
	unsigned char cFormType;
	char pad1b[0x9d];
	unsigned __int64 pParentCell;
};

extern unsigned __int64 tes_2;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ModelLoader;
unsigned char TES_IsCellLoaded(unsigned __int64, unsigned __int64, unsigned int);
void ModelLoader_QueueReference(unsigned __int64, TESObjectREFR*, unsigned int, unsigned int);

unsigned int TESScriptFunctions_Console_lambda_573b1479_helper_func_cdecl(TESObjectREFR* apRef)
{
	if (apRef)
	{
	apRef->ResetInventory(0);
	if ((apRef->cFormType == 0x41 ? apRef : 0))
	{
	unsigned char cellLoaded = TES_IsCellLoaded(tes_2, apRef->pParentCell, 0);
	if ((unsigned char)cellLoaded)
	{
	ModelLoader_QueueReference(BSTSingletonSDMBase_pinstanceS_ModelLoader, apRef, IO_TASK_PRIORITY_HIGH, 0);
	}
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_573b1479_helper_func_cdecl

// @f4 0x140536450  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:19479
// Reasoned: parses a float.
float ConvertFloat(const char* text)
{
    return (float)atof(text);
}

// @f4 0x140536490  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:20898
namespace ns_TESScriptFunctions_Console_lambda_bef55f28_operator_call {
class Element;

// src: reasoned name. The context the inner walk receives: the outer visitor's two values, the element and a
// counter it may update.
struct ElementWalkContext {
    void* first;       // 00
    Element* element;  // 08
    void* second;      // 10
    uint32_t* count;   // 18
};

void BGSInventoryItem_ForEachStack_lambda_37053430(Element* element, ElementWalkContext& context);  // walks the element with the context

// src: reasoned name. A visitor carrying two values that it hands, with each element, to the inner walk.
class ElementWalkVisitor {
public:
    uint32_t TESScriptFunctions_Console_lambda_bef55f28_operator_call(Element* element);

    void* first;   // 00
    void* second;  // 08
};

// Walks one element with a fresh counter; always asks for the next element.
uint32_t ElementWalkVisitor::TESScriptFunctions_Console_lambda_bef55f28_operator_call(Element* arItem)
{
    uint32_t uistack = 0;
    ElementWalkContext context = {first, arItem, second, &uistack};
    BGSInventoryItem_ForEachStack_lambda_37053430(arItem, context);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_bef55f28_operator_call

// @f4 0x140536680  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:21296
namespace ns_TESScriptFunctions_Console_lambda_0b13e2fc_operator_call {
struct TESBoundObject
{
    char pad00[0x1a];
    uint8_t cFormType;
};

class TESObjectREFR
{
public:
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
    virtual void* Vfunc140();
    char pad[0xe0 - 8];
    TESBoundObject* data_pObjectReference;
};

extern void* pPlayer_2;
float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* ref, void* target, int a, int b, bool flag);
bool TESObjectREFR_IsMarker(TESObjectREFR* ref);
void Script_AddPendingDisabledReference(TESObjectREFR* ref, int arg);

struct Context
{
    void** target;   // 0x00
    float* radius;   // 0x08
    int TESScriptFunctions_Console_lambda_0b13e2fc_operator_call(TESObjectREFR* ref);
};

int Context::TESScriptFunctions_Console_lambda_0b13e2fc_operator_call(TESObjectREFR* apRef)
{
    float r = *radius;
    float d = TESObjectREFR_GetDistanceSqFromReference(apRef, *target, 0, 0, true);
    if (d > r * r)
    {
        float r2 = *radius;
        float d2 = TESObjectREFR_GetDistanceSqFromReference(apRef, pPlayer_2, 0, 0, true);
        if (d2 > r2 * r2)
        {
            if (apRef->Vfunc140() && apRef->data_pObjectReference->cFormType != 0x22 && !TESObjectREFR_IsMarker(apRef))
                Script_AddPendingDisabledReference(apRef, 0);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_0b13e2fc_operator_call

// @f4 0x140536740  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:23618
namespace ns_printNVHBAOSettingsToLog {
class ConsoleManager {
public:
    void ConsoleLog_PrintLine(const char* format, ...);
};

struct AmbientOcclusionSettings {
    float radius;
    float bias;
    float detailAO;
    float coarseAO;
    float powerExponent;
    int backgroundAOEnabled;
    float backgroundViewDepth;
};

struct AmbientOcclusionDepthSettings {
    int depthClamp;
    int depthThresholdEnabled;
    float depthMax;
    float depthSharpness;
};

struct AmbientOcclusionBlurSettings {
    int blurEnabled;
    int blurRadius;
    float blurSharpness;
    int blurProfileEnabled;
    float blurProfileScale;
    float foregroundBlurViewDepth;
    float backgroundBlurViewDepth;
};

extern AmbientOcclusionSettings NVHBAO_Params;
extern AmbientOcclusionDepthSettings NVHBAO_Params_DepthClampMode;
extern AmbientOcclusionBlurSettings NVHBAO_Params_Blur_Enable;
extern ConsoleManager* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void printNVHBAOSettingsToLog()
{
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" radius = %f ", NVHBAO_Params.radius);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" bias = %f ", NVHBAO_Params.bias);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" powerexponent = %f ", NVHBAO_Params.powerExponent);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" DetailAO = %f ", NVHBAO_Params.detailAO);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" CoarseAO = %f ", NVHBAO_Params.coarseAO);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" ---------------- ");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" blurenable = %d ", NVHBAO_Params_Blur_Enable.blurEnabled != 0);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" blurradius = %d ", NVHBAO_Params_Blur_Enable.blurRadius);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" blursharpness = %f ", NVHBAO_Params_Blur_Enable.blurSharpness);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" blurp = %d ", NVHBAO_Params_Blur_Enable.blurProfileEnabled != 0);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" blurpscale = %f ", NVHBAO_Params_Blur_Enable.blurProfileScale);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" blurpfvd = %f ", NVHBAO_Params_Blur_Enable.foregroundBlurViewDepth);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" blurpbvd = %f ", NVHBAO_Params_Blur_Enable.backgroundBlurViewDepth);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" ---------------- ");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" depthclamp = %d ", NVHBAO_Params_DepthClampMode.depthClamp);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" depththresh = %d ", NVHBAO_Params_DepthClampMode.depthThresholdEnabled != 0);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" depthmax = %f ", NVHBAO_Params_DepthClampMode.depthMax);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" depthsharp = %f ", NVHBAO_Params_DepthClampMode.depthSharpness);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" ---------------- ");
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" backao = %d ", NVHBAO_Params.backgroundAOEnabled != 0);
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine(" backviewdepth = %f ", NVHBAO_Params.backgroundViewDepth);
}
}   // namespace ns_printNVHBAOSettingsToLog

// @f4 0x140536a10  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:24884
namespace ns_TESScriptFunctions_Console_lambda_81119e01_operator_call {
struct BehaviorGraph;
struct BehaviorProvider;

struct BehaviorProviderOperations
{
    void (*formOperations[59])();
    BehaviorGraph* (*getGraph)(BehaviorProvider* provider);
};

struct BehaviorProvider
{
    const BehaviorProviderOperations* operations;
};

struct BehaviorSelection
{
    const uint32_t* state;
    const uint32_t* child;
};

bool BSGeometrySegmentData_GetSegmentEnabled(BehaviorGraph* graph, uint32_t state, uint32_t child);
void BSGeometrySegmentData_DisableSegment(BehaviorGraph* graph, uint32_t state, uint32_t child, bool propagate);
void BSGeometrySegmentData_EnableSegment(BehaviorGraph* graph, uint32_t state, uint32_t child, bool propagate);

uint32_t TESScriptFunctions_Console_lambda_81119e01_operator_call(const BehaviorSelection* selection, BehaviorProvider* apGeometry)
{
    BehaviorGraph* graph = apGeometry->operations->getGraph(apGeometry);
    if (graph)
    {
        if (BSGeometrySegmentData_GetSegmentEnabled(graph, *selection->state, *selection->child))
        {
            BSGeometrySegmentData_DisableSegment(graph, *selection->state, *selection->child, false);
        }
        else
        {
            BSGeometrySegmentData_EnableSegment(graph, *selection->state, *selection->child, false);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_81119e01_operator_call

// @f4 0x140536a90  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:24929
namespace ns_TESScriptFunctions_Console_lambda_1dc2a7e0_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_08X_08X_s[];
unsigned __int64 BSFixedString_QString(unsigned __int64);
void ConsoleLog_PrintLine(unsigned __int64, void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned int TESScriptFunctions_Console_lambda_1dc2a7e0_operator_call(void*, unsigned __int64 aID, unsigned __int64 arName)
{
	unsigned __int64 string = BSFixedString_QString(arName);
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_08X_08X_s, aID >> 0x20, (unsigned int)aID, string);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_1dc2a7e0_operator_call

// @f4 0x140536ae0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:24932
namespace ns_TESScriptFunctions_Console_lambda_1dc2a7e0_helper_func_cdecl {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_08X_08X_s[];
unsigned __int64 BSFixedString_QString(unsigned __int64);
void ConsoleLog_PrintLine(unsigned __int64, void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned int TESScriptFunctions_Console_lambda_1dc2a7e0_helper_func_cdecl(unsigned __int64 aID, unsigned __int64 arName)
{
	unsigned __int64 string = BSFixedString_QString(arName);
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_08X_08X_s, aID >> 0x20, (unsigned int)aID, string);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_1dc2a7e0_helper_func_cdecl

// @f4 0x140536b50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptFunctions_Console_lambda_c0b1684f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScriptFunctions_Console_lambda_c0b1684f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_c0b1684f_operator_call

// @f4 0x140536bd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptFunctions_Console_lambda_02dfc106_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_Console_lambda_02dfc106_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_02dfc106_operator_call

// @f4 0x140536c50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptFunctions_Console_lambda_39b1be26_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_Console_lambda_39b1be26_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(&BSTSingletonSDMBase_pinstanceS_TRI->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_39b1be26_operator_call

// @f4 0x140536cd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptFunctions_Console_lambda_7c0a8a3c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_Console_lambda_7c0a8a3c_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_7c0a8a3c_operator_call

// @f4 0x140536d50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptFunctions_Console_lambda_a38fad72_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_ModelDB;
void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_Console_lambda_a38fad72_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(&BSTSingletonSDMBase_pinstanceS_ModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_a38fad72_operator_call

// @f4 0x140536dd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptFunctions_Console_lambda_e01c0a5c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_Console_lambda_e01c0a5c_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_e01c0a5c_operator_call

// @f4 0x140536e50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptFunctions_Console_lambda_afd320fa_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptFunctions_Console_lambda_afd320fa_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_afd320fa_operator_call

// @f4 0x140536ee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_648a37a2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESScriptFunctions_Console_lambda_648a37a2_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_648a37a2_operator_call

// @f4 0x140536f00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_648a37a2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESScriptFunctions_Console_lambda_648a37a2_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_648a37a2_helper_func_cdecl

// @f4 0x140536f50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_0db57a48_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESScriptFunctions_Console_lambda_0db57a48_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_0db57a48_operator_call

// @f4 0x140536fa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_0db57a48_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptFunctions_Console_lambda_0db57a48_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESScriptFunctions_Console_lambda_0db57a48_helper_func_cdecl

// @f4 0x1405370a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_62df53e7_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(DispatchSink* sink, Record* record);

bool TESScriptFunctions_Console_lambda_62df53e7_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_TRI;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_62df53e7_operator_call

// @f4 0x1405370f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_62df53e7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptFunctions_Console_lambda_62df53e7_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_62df53e7_helper_func_cdecl

// @f4 0x140537170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_67fe2ef5_operator_call {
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

bool TESScriptFunctions_Console_lambda_67fe2ef5_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_67fe2ef5_operator_call

// @f4 0x1405371c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_67fe2ef5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptFunctions_Console_lambda_67fe2ef5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESScriptFunctions_Console_lambda_67fe2ef5_helper_func_cdecl

// @f4 0x140537280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_a428b3aa_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(DispatchSink* sink, Record* record);

bool TESScriptFunctions_Console_lambda_a428b3aa_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_ModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_a428b3aa_operator_call

// @f4 0x1405372d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_a428b3aa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptFunctions_Console_lambda_a428b3aa_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_a428b3aa_helper_func_cdecl

// @f4 0x140537350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_125f712a_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool TESScriptFunctions_Console_lambda_125f712a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_125f712a_operator_call

// @f4 0x140537370  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_125f712a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESScriptFunctions_Console_lambda_125f712a_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_125f712a_helper_func_cdecl

// @f4 0x1405373a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_4cfabd10_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool TESScriptFunctions_Console_lambda_4cfabd10_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_4cfabd10_operator_call

// @f4 0x1405373c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptFunctions_Console_lambda_4cfabd10_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TESScriptFunctions_Console_lambda_4cfabd10_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_4cfabd10_helper_func_cdecl

// @f4 0x140537460  game/ai/AIProcess.h:1441
namespace ns_TESScriptFunctions_Console_lambda_b0d40ba8_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_b0d40ba8_operator_call

// @f4 0x1405374a0  game/ai/AIProcess.h:1453
namespace ns_TESScriptFunctions_Console_lambda_a29877f0_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESScriptFunctions_Console_lambda_a29877f0_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_a29877f0_operator_call

// @f4 0x140537530  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:927
namespace ns_TESScriptFunctions_Console_lambda_2d6b8ee0_operator_call {
void* BSFixedString_QString(void* string);
bool WildCard_Match(void* a, void* b, uint32_t flags);

// Shared control block of a reference-counted handle: vtable, use count, name at 0x10.
struct SharedBlock {
    void (**vtable)(SharedBlock*, uint32_t);   // 0x00
    volatile long useCount;   // 0x08
    uint32_t unk0c;           // 0x0c
    uint8_t name[8];          // 0x10
};

struct Handle {
    void* unk00;                    // 0x00
    SharedBlock* block;   // 0x08
};

struct Matcher {
    uint8_t* enabled;    // 0x00
    void* name;          // 0x08
    bool* result;     // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
};

bool PrintPapyrusObject_lambda_a804b9fa(Handle* handle, void* a, void* b, void* c);

int TESScriptFunctions_Console_lambda_2d6b8ee0_operator_call(Matcher* matcher, Handle* apObj)
{
    bool matches = (*matcher->enabled == 0);
    if (*matcher->enabled != 0 && apObj != 0)
    {
        SharedBlock* block = apObj->block;
        if (block != 0)
        {
            _InterlockedIncrement(&block->useCount);
            void* lhs = BSFixedString_QString(matcher->name);
            void* rhs = BSFixedString_QString(&block->name);
            matches = WildCard_Match(rhs, lhs, 0);
            if (_InterlockedDecrement(&block->useCount) == 0)
                block->vtable[0](block, 1);
        }
    }
    if (matches)
    {
        bool found = PrintPapyrusObject_lambda_a804b9fa(apObj, matcher->unk18, matcher->unk20, matcher->unk28);
        *matcher->result = found || *matcher->result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_2d6b8ee0_operator_call

// @f4 0x140537670  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:927
namespace ns_TESScriptFunctions_Console_lambda_ba9be308_operator_call {
void* BSFixedString_QString(void* string);
bool WildCard_Match(void* a, void* b, uint32_t flags);

// Shared control block of a reference-counted handle: vtable, use count, name at 0x10.
struct SharedBlock {
    void (**vtable)(SharedBlock*, uint32_t);   // 0x00
    volatile long useCount;   // 0x08
    uint32_t unk0c;           // 0x0c
    uint8_t name[8];          // 0x10
};

struct Handle {
    void* unk00;                    // 0x00
    SharedBlock* block;   // 0x08
};

struct Matcher {
    uint8_t* enabled;    // 0x00
    void* name;          // 0x08
    bool* result;     // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
};

bool PrintPapyrusObject_lambda_7510b413(Handle* handle, void* a, void* b, void* c);

int TESScriptFunctions_Console_lambda_ba9be308_operator_call(Matcher* matcher, Handle* apObj)
{
    bool matches = (*matcher->enabled == 0);
    if (*matcher->enabled != 0 && apObj != 0)
    {
        SharedBlock* block = apObj->block;
        if (block != 0)
        {
            _InterlockedIncrement(&block->useCount);
            void* lhs = BSFixedString_QString(matcher->name);
            void* rhs = BSFixedString_QString(&block->name);
            matches = WildCard_Match(rhs, lhs, 0);
            if (_InterlockedDecrement(&block->useCount) == 0)
                block->vtable[0](block, 1);
        }
    }
    if (matches)
    {
        bool found = PrintPapyrusObject_lambda_7510b413(apObj, matcher->unk18, matcher->unk20, matcher->unk28);
        *matcher->result = found || *matcher->result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_ba9be308_operator_call

// @f4 0x1405377c0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:927
namespace ns_TESScriptFunctions_Console_lambda_d628282d_operator_call {
struct ObjectTypeInfo { virtual void Delete(unsigned int); long refs; };
struct Holder { char pad[8]; ObjectTypeInfo* obj; };
void* BSFixedString_QString(void*);
unsigned char WildCard_Match(void*, void*, int);
bool PrintPapyrusObject_lambda_9903dd4a(void*, void*, void*, void*);
struct Caps {
    unsigned char* enabled; void* a; unsigned char* out; void* p3; void* p4; void* p5;
    int TESScriptFunctions_Console_lambda_d628282d_operator_call(Holder* h);
};
int Caps::TESScriptFunctions_Console_lambda_d628282d_operator_call(Holder* apObj) {
    unsigned char r = (*enabled == 0);
    if (*enabled && apObj) {
        ObjectTypeInfo* o = apObj->obj;
        if (o) {
            _InterlockedIncrement(&o->refs);
            void* x = BSFixedString_QString(a);
            void* y = BSFixedString_QString(&o[1]);
            r = WildCard_Match(y, x, 0);
            if (_InterlockedDecrement(&o->refs) == 0) o->Delete(1);
        }
    }
    if (r) {
        *out = (PrintPapyrusObject_lambda_9903dd4a(apObj, p3, p4, p5) || *out) ? 1 : 0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_d628282d_operator_call

// @f4 0x1405378b0  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_TESScriptFunctions_Console_lambda_4015a807_operator_call {
void BGSInventoryItem_ForEachStack_lambda_700a3085(void* owner, void* callArgs);

struct AliasBookkeeping {
    char pad[0x20];
    uint32_t minAliases;
};

struct ReferenceHolder {
    void* reference;
    AliasBookkeeping* bookkeeping;
};

struct ReferenceState {
    void* word0;
    void* word1;
    void* word2;
};

struct ConsoleCommandState {
    ReferenceHolder* holder;
    ReferenceState* state;
};

struct CommandArguments {
    uint32_t count;
    void* reference;
};

struct FunctorArguments {
    void** reference;
    void* word0;
    void* word1;
    void* word2;
};

int TESScriptFunctions_Console_lambda_4015a807_operator_call(ConsoleCommandState* state, CommandArguments* args)
{
    if (args) {
        ReferenceHolder* holder = state->holder;
        void* ref = args->reference;
        uint32_t count = args->count;
        holder->reference = ref;
        AliasBookkeeping* book = holder->bookkeeping;
        if (book) {
            if (count < 1)
                count = 1;
            book->minAliases = count;
        }

        ReferenceHolder* h2 = state->holder;
        ReferenceState* rs = state->state;
        void* front = h2->reference;
        if (front) {
            FunctorArguments fa;
            fa.reference = &front;
            fa.word0 = rs->word0;
            fa.word1 = rs->word1;
            fa.word2 = rs->word2;
            BGSInventoryItem_ForEachStack_lambda_700a3085(h2, &fa);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_4015a807_operator_call

// @f4 0x140537960  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:918
namespace ns_TESScriptFunctions_Console_lambda_c2309dff_operator_call {
extern "C" void TESScriptFunctions_Console_lambda_8698aa50_operator_call(void* self);
extern "C" void ConsoleLog_PrintLine(void* self, const char* text);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct TESScriptFunctions_Console_lambda_c2309dff_operator_call_Struct {
    uint8_t* flag;
    uint64_t unk08;
};

extern "C" void TESScriptFunctions_Console_lambda_c2309dff_operator_call(TESScriptFunctions_Console_lambda_c2309dff_operator_call_Struct* self)
{
    uint8_t* flag = self->flag;
    if (*flag != 0) {
        return;
    }
    *flag = 1;
    void* inner = *reinterpret_cast<void**>(self->unk08);
    TESScriptFunctions_Console_lambda_8698aa50_operator_call(inner);
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "--- Papyrus ---------------------------------");
}
}   // namespace ns_TESScriptFunctions_Console_lambda_c2309dff_operator_call

// @f4 0x1405379d0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:927
namespace ns_TESScriptFunctions_Console_lambda_e6a7dd07_operator_call {
void* BSFixedString_QString(void* string);
bool WildCard_Match(void* a, void* b, uint32_t flags);

// Shared control block of a reference-counted handle: vtable, use count, name at 0x10.
struct SharedBlock {
    void (**vtable)(SharedBlock*, uint32_t);   // 0x00
    volatile long useCount;   // 0x08
    uint32_t unk0c;           // 0x0c
    uint8_t name[8];          // 0x10
};

struct Handle {
    void* unk00;                    // 0x00
    SharedBlock* block;   // 0x08
};

struct Matcher {
    uint8_t* enabled;    // 0x00
    void* name;          // 0x08
    bool* result;     // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
};

bool PrintPapyrusObject_lambda_c2309dff(Handle* handle, void* a, void* b, void* c);

int TESScriptFunctions_Console_lambda_e6a7dd07_operator_call(Matcher* matcher, Handle* apObj)
{
    bool matches = (*matcher->enabled == 0);
    if (*matcher->enabled != 0 && apObj != 0)
    {
        SharedBlock* block = apObj->block;
        if (block != 0)
        {
            _InterlockedIncrement(&block->useCount);
            void* lhs = BSFixedString_QString(matcher->name);
            void* rhs = BSFixedString_QString(&block->name);
            matches = WildCard_Match(rhs, lhs, 0);
            if (_InterlockedDecrement(&block->useCount) == 0)
                block->vtable[0](block, 1);
        }
    }
    if (matches)
    {
        bool found = PrintPapyrusObject_lambda_c2309dff(apObj, matcher->unk18, matcher->unk20, matcher->unk28);
        *matcher->result = found || *matcher->result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_e6a7dd07_operator_call

// @f4 0x140537b20  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:927
namespace ns_TESScriptFunctions_Console_lambda_4ebcbf81_operator_call {
void* BSFixedString_QString(void* string);
bool WildCard_Match(void* a, void* b, uint32_t flags);

// Shared control block of a reference-counted handle: vtable, use count, name at 0x10.
struct SharedBlock {
    void (**vtable)(SharedBlock*, uint32_t);   // 0x00
    volatile long useCount;   // 0x08
    uint32_t unk0c;           // 0x0c
    uint8_t name[8];          // 0x10
};

struct Handle {
    void* unk00;                    // 0x00
    SharedBlock* block;   // 0x08
};

struct Matcher {
    uint8_t* enabled;    // 0x00
    void* name;          // 0x08
    bool* result;     // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
};

bool PrintPapyrusObject_lambda_6b079597(Handle* handle, void* a, void* b, void* c);

int TESScriptFunctions_Console_lambda_4ebcbf81_operator_call(Matcher* matcher, Handle* apObj)
{
    bool matches = (*matcher->enabled == 0);
    if (*matcher->enabled != 0 && apObj != 0)
    {
        SharedBlock* block = apObj->block;
        if (block != 0)
        {
            _InterlockedIncrement(&block->useCount);
            void* lhs = BSFixedString_QString(matcher->name);
            void* rhs = BSFixedString_QString(&block->name);
            matches = WildCard_Match(rhs, lhs, 0);
            if (_InterlockedDecrement(&block->useCount) == 0)
                block->vtable[0](block, 1);
        }
    }
    if (matches)
    {
        bool found = PrintPapyrusObject_lambda_6b079597(apObj, matcher->unk18, matcher->unk20, matcher->unk28);
        *matcher->result = found || *matcher->result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_4ebcbf81_operator_call

// @f4 0x140537c00  game/ai/AIProcess.h:1724
namespace ns_TESScriptFunctions_Console_lambda_9b8cb102_operator_call {
struct Arg1;

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void ActorKnowledge_ClearDetectionState(unsigned __int64);

unsigned int TESScriptFunctions_Console_lambda_9b8cb102_operator_call(void*, Arg1* arData)
{
	ActorKnowledge_ClearDetectionState(arData->u8);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_9b8cb102_operator_call

// @f4 0x140537c40  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_TESScriptFunctions_Console_lambda_bbe79b56_operator_call {
// addr: 0x140537c40
// src: reasoned; PC_PDB_2019 0x140537c40 (lambda operator() in TESScriptFunctions_Console, param apContObj)
struct ContObj { unsigned int count; void* obj; };
struct Extra { char pad[0x20]; unsigned int count; };
struct Item { void* obj; Extra* extra; };
struct Visit { void* a; Item* item; void* b; unsigned int* out; };
extern "C" void BGSInventoryItem_ForEachStack_lambda_37053430(Item* self, Visit* v);
struct Pair { void* a; void* b; };
struct Closure { Item* item; Pair* pair; };
int TESScriptFunctions_Console_lambda_bbe79b56_operator_call(Closure* self, ContObj* apContObj) {
    if (apContObj) {
        unsigned int c = apContObj->count;
        Item* it = self->item;
        it->obj = apContObj->obj;
        if (it->extra) it->extra->count = c < 1 ? 1 : c;
        Item* target = self->item;
        unsigned int out;
        Visit v;
        v.a = self->pair->a; out = 0; v.item = target; v.b = self->pair->b; v.out = &out;
        BGSInventoryItem_ForEachStack_lambda_37053430(target, &v);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_bbe79b56_operator_call

// @f4 0x140537d30  game/ai/AIProcess.h:1441
namespace ns_TESScriptFunctions_Console_lambda_5692c766_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESScriptFunctions_Console_lambda_5692c766_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_5692c766_operator_call

// @f4 0x140537d90  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:782
namespace ns_TESScriptFunctions_Console_lambda_1813e35f_operator_call {
extern "C" void TESScriptFunctions_Console_lambda_e4ea931f_operator_call(void* self);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void ConsoleLog_PrintLine(void* a, const char* fmt, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" const char str_s_2[];

struct Cls {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
};

extern "C" void TESScriptFunctions_Console_lambda_1813e35f_operator_call(Cls* self)
{
    uint8_t* p = self->unk00;
    if (*p != 0) {
        return;
    }
    *p = 1;
    uint8_t* q = self->unk08;
    uint8_t* r = *reinterpret_cast<uint8_t**>(q);
    if (*r == 0) {
        *r = 1;
        TESScriptFunctions_Console_lambda_e4ea931f_operator_call(*reinterpret_cast<uint8_t**>(q + 8));
    }
    void* s = *reinterpret_cast<void**>(self->unk10);
    void* t = BSFixedString_QString(static_cast<uint8_t*>(s) + 0x10);
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_s_2, t);
}
}   // namespace ns_TESScriptFunctions_Console_lambda_1813e35f_operator_call

// @f4 0x140537e00  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:795
namespace ns_TESScriptFunctions_Console_lambda_b0b33eca_operator_call {
void ConsoleLog_PrintLine(void*, void*, int, ...);
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern unsigned char str_Real_time_timer_u_expires_in_2f_seconds[];

int TESScriptFunctions_Console_lambda_b0b33eca_operator_call(void* context, int auiTimerID, float afTimeLeft)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, auiTimerID, (double)afTimeLeft);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_b0b33eca_operator_call

// @f4 0x140537e40  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:795
namespace ns_TESScriptFunctions_Console_lambda_b0b33eca_helper_func_cdecl {
void ConsoleLog_PrintLine(void*, void*, int, ...);
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern unsigned char str_Real_time_timer_u_expires_in_2f_seconds[];

int TESScriptFunctions_Console_lambda_b0b33eca_helper_func_cdecl(int auiTimerID, float afTimeLeft)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, auiTimerID, (double)afTimeLeft);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_b0b33eca_helper_func_cdecl

// @f4 0x140537e90  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:803
namespace ns_TESScriptFunctions_Console_lambda_eea0087e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Game_time_timer_u_expires_in_2f_hours[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_eea0087e_operator_call(void* apThis, int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_eea0087e_operator_call

// @f4 0x140537ed0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:803
namespace ns_TESScriptFunctions_Console_lambda_eea0087e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Game_time_timer_u_expires_in_2f_hours[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_eea0087e_helper_func_cdecl(int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_eea0087e_helper_func_cdecl

// @f4 0x140537f30  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:817
namespace ns_TESScriptFunctions_Console_lambda_388d309d_operator_call {
struct Target;
void BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESScriptFunctions_Console_lambda_388d309d_operator_call(Target** slot)
{
    BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_388d309d_operator_call

// @f4 0x140537fa0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:837
namespace ns_TESScriptFunctions_Console_lambda_b74e43da_operator_call {
struct TypeInfo;

struct Node
{
    void* vtable;
    TypeInfo* type;
};

struct Visitor
{
    void* target;
    bool* found;
    void* context0;
    void* context1;
    void* context2;
    void* context3;
    void* context4;
    void* context5;

    uint32_t TESScriptFunctions_Console_lambda_b74e43da_operator_call(Node** nodeSlot);
};

extern TypeInfo* sUngroupedPropertyGroupNameC_TESScriptFunctions_Console;

void BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(void* target);
bool PrintPapyrusPropertyGroupToConsole_lambda_1813e35f(void* context0, void* context1, Node** nodeSlot, void* context2, void* context3, void* context4,
                   void* context5);

uint32_t Visitor::TESScriptFunctions_Console_lambda_b74e43da_operator_call(Node** apCurGroup)
{
    Node* node = *apCurGroup;
    if (node)
    {
        if (node->type == sUngroupedPropertyGroupNameC_TESScriptFunctions_Console)
        {
            BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(target);
            return BSContainer::Continue;
        }
        bool result = PrintPapyrusPropertyGroupToConsole_lambda_1813e35f(context0, context1, apCurGroup, context2, context3, context4, context5);
        *found = (result || *found) ? 1 : 0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_b74e43da_operator_call

// @f4 0x1405380d0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:877
namespace ns_TESScriptFunctions_Console_lambda_a979ecb3_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;

struct Object
{
    Object2* m0;
    void* m8;
    Object3* m10;
    Object9* m18;
    Object12* m20;
    void* m28;
    Object11* m30;
    void* m38;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
    Object7* m10;
};

struct Object4
{
    unsigned char m0;
};

struct Object5
{
    Object6* m0;
    void* m8;
};

struct Object6
{
    unsigned char m0;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object9
{
    Object10* m0;
};

struct Object10
{
    unsigned char m0;
};

struct Object11
{
    void* m0;
};

struct Object12
{
    unsigned char m0;
};

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_s_2[];
extern const char str_Variables[];
uint8_t PrintPapyrusVariableToConsole(void*, void*, unsigned int, void*, void*);
void* TESScriptFunctions_Console_lambda_e4ea931f_operator_call(void*);
void ConsoleLog_PrintLine(void*, const char*, ...);
void* BSFixedString_QString(void*);
unsigned char WildCard_Match(void*, void*, int32_t);
int BSScript_ObjectTypeInfo_GetVariableIndex(void*, void*);

int TESScriptFunctions_Console_lambda_a979ecb3_operator_call(Object* apArg1, void* __restrict asVarName)
{
    if (apArg1->m0->m0 != 0)
    {
        void* result = BSFixedString_QString(apArg1->m8);
        void* result2;
        result2 = BSFixedString_QString(asVarName);
        unsigned char result3 = WildCard_Match(result2, result, 0);
        if (0 == result3)
        {
            return BSContainer::Continue;
        }
    }
    void* value11 = apArg1->m10;
    if (apArg1->m10->m0->m0 == 0)
    {
        Object3* value4 = apArg1->m10;
        apArg1->m10->m0->m0 = 1;
        if (value4->m8->m0->m0 == 0)
        {
            Object5* value7;
            value7 = value4->m8;
            value4->m8->m0->m0 = 1;
            TESScriptFunctions_Console_lambda_e4ea931f_operator_call(value7->m8);
        }
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_s_2, (BSFixedString_QString(&value4->m10->m0->m10)));
        value11 = value4;
    }
    if (apArg1->m18->m0->m0 == 0)
    {
        apArg1->m18->m0->m0 = 1;
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Variables);
    }
    auto t2 = apArg1->m30->m0;
    unsigned char result9 = PrintPapyrusVariableToConsole(apArg1->m28, apArg1->m30, (BSScript_ObjectTypeInfo_GetVariableIndex(t2, asVarName)), asVarName, (apArg1->m38));
    int32_t value17;
    auto t1 = result9 == 0 && apArg1->m20->m0 == 0 ? 0 : 1;
    value17 = t1;
    apArg1->m20->m0 = value17;
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_a979ecb3_operator_call

// @f4 0x140538210  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:782
namespace ns_TESScriptFunctions_Console_lambda_f87049fc_operator_call {
extern "C" void TESScriptFunctions_Console_lambda_28a33824_operator_call(void* self);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void ConsoleLog_PrintLine(void* a, const char* fmt, void* b);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" const char str_s_2[];

struct Cls {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
};

extern "C" void TESScriptFunctions_Console_lambda_f87049fc_operator_call(Cls* self)
{
    uint8_t* p = self->unk00;
    if (*p != 0) {
        return;
    }
    *p = 1;
    uint8_t* q = self->unk08;
    uint8_t* r = *reinterpret_cast<uint8_t**>(q);
    if (*r == 0) {
        *r = 1;
        TESScriptFunctions_Console_lambda_28a33824_operator_call(*reinterpret_cast<uint8_t**>(q + 8));
    }
    void* s = *reinterpret_cast<void**>(self->unk10);
    void* t = BSFixedString_QString(static_cast<uint8_t*>(s) + 0x10);
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_s_2, t);
}
}   // namespace ns_TESScriptFunctions_Console_lambda_f87049fc_operator_call

// @f4 0x140538280  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:795
namespace ns_TESScriptFunctions_Console_lambda_8011a55e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Real_time_timer_u_expires_in_2f_seconds[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_8011a55e_operator_call(void* apThis, int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_8011a55e_operator_call

// @f4 0x1405382c0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:795
namespace ns_TESScriptFunctions_Console_lambda_8011a55e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Real_time_timer_u_expires_in_2f_seconds[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_8011a55e_helper_func_cdecl(int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_8011a55e_helper_func_cdecl

// @f4 0x140538310  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:803
namespace ns_TESScriptFunctions_Console_lambda_37beb9fc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Game_time_timer_u_expires_in_2f_hours[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_37beb9fc_operator_call(void* apThis, int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_37beb9fc_operator_call

// @f4 0x140538350  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:803
namespace ns_TESScriptFunctions_Console_lambda_37beb9fc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Game_time_timer_u_expires_in_2f_hours[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_37beb9fc_helper_func_cdecl(int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_37beb9fc_helper_func_cdecl

// @f4 0x1405383b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:817
namespace ns_TESScriptFunctions_Console_lambda_2fa34c86_operator_call {
struct Target;
void BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESScriptFunctions_Console_lambda_2fa34c86_operator_call(Target** slot)
{
    BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_2fa34c86_operator_call

// @f4 0x140538420  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:837
namespace ns_TESScriptFunctions_Console_lambda_a02cfc8e_operator_call {
// TESScriptFunctions_Console_lambda_a02cfc8e_operator_call: a visitor's step for one item. An item of the kind in sUngroupedPropertyGroupNameC_TESScriptFunctions_Console goes to BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console with the
// visitor's owner; any other is handed, with the six values the visitor carries, to PrintPapyrusPropertyGroupToConsole_lambda_f87049fc, whose answer is
// or-ed into the visitor's found flag. A null item is passed over. Always returns 1. The visitor and the item are
// private stand-ins in own words.

class ItemKind;
class Owner;

struct Item
{
    uint8_t unknown000[0x8];
    ItemKind* kind;
};

extern ItemKind* sUngroupedPropertyGroupNameC_TESScriptFunctions_Console;

void BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(Owner* owner);
bool PrintPapyrusPropertyGroupToConsole_lambda_f87049fc(void* first, void* second, Item* const& item, void* third, void* fourth, void* fifth, void* sixth);

struct ItemVisitor
{
    int TESScriptFunctions_Console_lambda_a02cfc8e_operator_call(Item* const& item);

    Owner* owner;
    bool* found;
    void* forwarded[6];   // handed on to PrintPapyrusPropertyGroupToConsole_lambda_f87049fc
};

int ItemVisitor::TESScriptFunctions_Console_lambda_a02cfc8e_operator_call(Item* const& apCurGroup)
{
    if (apCurGroup)
    {
        if (apCurGroup->kind == sUngroupedPropertyGroupNameC_TESScriptFunctions_Console)
        {
            BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(owner);
            return BSContainer::Continue;
        }
        *found = PrintPapyrusPropertyGroupToConsole_lambda_f87049fc(forwarded[0], forwarded[1], apCurGroup, forwarded[2], forwarded[3], forwarded[4], forwarded[5]) || *found;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_a02cfc8e_operator_call

// @f4 0x140538550  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:877
namespace ns_TESScriptFunctions_Console_lambda_b549ae88_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;

struct Object
{
    Object2* m0;
    void* m8;
    Object3* m10;
    Object9* m18;
    Object12* m20;
    void* m28;
    Object11* m30;
    void* m38;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
    Object7* m10;
};

struct Object4
{
    unsigned char m0;
};

struct Object5
{
    Object6* m0;
    void* m8;
};

struct Object6
{
    unsigned char m0;
};

struct Object7
{
    Object8* m0;
};

struct Object8
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object9
{
    Object10* m0;
};

struct Object10
{
    unsigned char m0;
};

struct Object11
{
    void* m0;
};

struct Object12
{
    unsigned char m0;
};

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_s_2[];
extern const char str_Variables[];
uint8_t PrintPapyrusVariableToConsole(void*, void*, unsigned int, void*, void*);
void* TESScriptFunctions_Console_lambda_28a33824_operator_call(void*);
void ConsoleLog_PrintLine(void*, const char*, ...);
void* BSFixedString_QString(void*);
unsigned char WildCard_Match(void*, void*, int32_t);
int BSScript_ObjectTypeInfo_GetVariableIndex(void*, void*);

int TESScriptFunctions_Console_lambda_b549ae88_operator_call(Object* apArg1, void* __restrict asVarName)
{
    if (apArg1->m0->m0 != 0)
    {
        void* result = BSFixedString_QString(apArg1->m8);
        void* result2;
        result2 = BSFixedString_QString(asVarName);
        unsigned char result3 = WildCard_Match(result2, result, 0);
        if (0 == result3)
        {
            return BSContainer::Continue;
        }
    }
    void* value11 = apArg1->m10;
    if (apArg1->m10->m0->m0 == 0)
    {
        Object3* value4 = apArg1->m10;
        apArg1->m10->m0->m0 = 1;
        if (value4->m8->m0->m0 == 0)
        {
            Object5* value7;
            value7 = value4->m8;
            value4->m8->m0->m0 = 1;
            TESScriptFunctions_Console_lambda_28a33824_operator_call(value7->m8);
        }
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_s_2, (BSFixedString_QString(&value4->m10->m0->m10)));
        value11 = value4;
    }
    if (apArg1->m18->m0->m0 == 0)
    {
        apArg1->m18->m0->m0 = 1;
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Variables);
    }
    auto t2 = apArg1->m30->m0;
    unsigned char result9 = PrintPapyrusVariableToConsole(apArg1->m28, apArg1->m30, (BSScript_ObjectTypeInfo_GetVariableIndex(t2, asVarName)), asVarName, (apArg1->m38));
    int32_t value17;
    auto t1 = result9 == 0 && apArg1->m20->m0 == 0 ? 0 : 1;
    value17 = t1;
    apArg1->m20->m0 = value17;
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_b549ae88_operator_call

// @f4 0x140538690  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:782
namespace ns_TESScriptFunctions_Console_lambda_c2ee69f3_operator_call {
struct Record
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Object
{
    uint8_t* unknown000;
    uint8_t** unknown008;
    Record** unknown010;
};

void ConsoleLog_PrintLine(void* logger, const char* format, ...);
void* BSFixedString_QString(uint8_t* field);

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_s_2[];

void TESScriptFunctions_Console_lambda_c2ee69f3_operator_call(Object* object)
{
    if (*object->unknown000 == 0)
    {
        *object->unknown000 = 1;
        if (**object->unknown008 == 0)
        {
            **object->unknown008 = 1;
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "--- Papyrus ---------------------------------");
        }
        Record* record = *object->unknown010;
        void* result = BSFixedString_QString(&record->unknown010);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_s_2, result);
    }
}
}   // namespace ns_TESScriptFunctions_Console_lambda_c2ee69f3_operator_call

// @f4 0x140538700  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:795
namespace ns_TESScriptFunctions_Console_lambda_48efb91e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Real_time_timer_u_expires_in_2f_seconds[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_48efb91e_operator_call(void* apThis, int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_48efb91e_operator_call

// @f4 0x140538740  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:795
namespace ns_TESScriptFunctions_Console_lambda_48efb91e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Real_time_timer_u_expires_in_2f_seconds[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_48efb91e_helper_func_cdecl(int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_48efb91e_helper_func_cdecl

// @f4 0x140538790  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:803
namespace ns_TESScriptFunctions_Console_lambda_80b87164_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Game_time_timer_u_expires_in_2f_hours[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_80b87164_operator_call(void* apThis, int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_80b87164_operator_call

// @f4 0x1405387d0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:803
namespace ns_TESScriptFunctions_Console_lambda_80b87164_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Game_time_timer_u_expires_in_2f_hours[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_80b87164_helper_func_cdecl(int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_80b87164_helper_func_cdecl

// @f4 0x140538830  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:817
namespace ns_TESScriptFunctions_Console_lambda_a65754cf_operator_call {
struct Target;
void BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESScriptFunctions_Console_lambda_a65754cf_operator_call(Target** slot)
{
    BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_a65754cf_operator_call

// @f4 0x1405388a0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:837
namespace ns_TESScriptFunctions_Console_lambda_b83a8356_operator_call {
// TESScriptFunctions_Console_lambda_b83a8356_operator_call: a visitor's step for one item. An item of the kind in sUngroupedPropertyGroupNameC_TESScriptFunctions_Console goes to BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console with the
// visitor's owner; any other is handed, with the six values the visitor carries, to PrintPapyrusPropertyGroupToConsole_lambda_c2ee69f3, whose answer is
// or-ed into the visitor's found flag. A null item is passed over. Always returns 1. The visitor and the item are
// private stand-ins in own words.

class ItemKind;
class Owner;

struct Item
{
    uint8_t unknown000[0x8];
    ItemKind* kind;
};

extern ItemKind* sUngroupedPropertyGroupNameC_TESScriptFunctions_Console;

void BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(Owner* owner);
bool PrintPapyrusPropertyGroupToConsole_lambda_c2ee69f3(void* first, void* second, Item* const& item, void* third, void* fourth, void* fifth, void* sixth);

struct ItemVisitor
{
    int TESScriptFunctions_Console_lambda_b83a8356_operator_call(Item* const& item);

    Owner* owner;
    bool* found;
    void* forwarded[6];   // handed on to PrintPapyrusPropertyGroupToConsole_lambda_c2ee69f3
};

int ItemVisitor::TESScriptFunctions_Console_lambda_b83a8356_operator_call(Item* const& apCurGroup)
{
    if (apCurGroup)
    {
        if (apCurGroup->kind == sUngroupedPropertyGroupNameC_TESScriptFunctions_Console)
        {
            BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(owner);
            return BSContainer::Continue;
        }
        *found = PrintPapyrusPropertyGroupToConsole_lambda_c2ee69f3(forwarded[0], forwarded[1], apCurGroup, forwarded[2], forwarded[3], forwarded[4], forwarded[5]) || *found;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_b83a8356_operator_call

// @f4 0x1405389d0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:877
namespace ns_TESScriptFunctions_Console_lambda_5274a95d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Variables;

// Object with a flag pointer at +0x00 and several handle and pointer fields.
struct Owner {
    uint8_t* flag00;
    void* value08;
    void* value10;
    uint8_t** flagPointer18;
    uint8_t* flag20;
    void* value28;
    void** value30;
    void* value38;
};

void* BSFixedString_QString(void* value);
bool WildCard_Match(void* first, void* second, bool flag);
bool PrintPapyrusVariableToConsole(void* first, void** second, int code, void* third, void* fourth);
void TESScriptFunctions_Console_lambda_c2ee69f3_operator_call(void* value);
void ConsoleLog_PrintLine(void* singleton, const char* message);
int BSScript_ObjectTypeInfo_GetVariableIndex(void* first, void* second);

// Generic step: validates the argument pair, then records the outcome in the flag at +0x20.
int TESScriptFunctions_Console_lambda_5274a95d_operator_call(Owner* owner, void* asVarName)
{
    bool proceed = true;
    if (*owner->flag00 != 0) {
        void* first = BSFixedString_QString(owner->value08);
        void* second = BSFixedString_QString(asVarName);
        proceed = WildCard_Match(second, first, false);
    }

    if (proceed) {
        TESScriptFunctions_Console_lambda_c2ee69f3_operator_call(owner->value10);

        uint8_t* loggedFlag = *owner->flagPointer18;
        if (*loggedFlag == 0) {
            *loggedFlag = 1;
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, &str_Variables);
        }

        void* head = *owner->value30;
        int matched;
        if (PrintPapyrusVariableToConsole(owner->value28, owner->value30, BSScript_ObjectTypeInfo_GetVariableIndex(head, asVarName), asVarName, owner->value38) || *owner->flag20 != 0) {
            matched = true;
        } else {
            matched = false;
        }
        *owner->flag20 = matched;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_5274a95d_operator_call

// @f4 0x140538ac0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:782
namespace ns_TESScriptFunctions_Console_lambda_f4080d76_operator_call {
extern "C" void TESScriptFunctions_Console_lambda_8698aa50_operator_call(void* self);
extern "C" void ConsoleLog_PrintLine(void* a, const char* fmt, ...);
extern "C" void* BSFixedString_QString(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern "C" const char str_s_2[];

struct Cls {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t* unk10;
};

extern "C" void TESScriptFunctions_Console_lambda_f4080d76_operator_call(Cls* self)
{
    uint8_t* rax = self->unk00;
    if (*rax != 0) {
        return;
    }
    *rax = 1;
    uint8_t* rcx = self->unk08;
    uint8_t* rax2 = *reinterpret_cast<uint8_t**>(rcx);
    if (*rax2 == 0) {
        *rax2 = 1;
        uint8_t* rcx2 = *reinterpret_cast<uint8_t**>(rcx + 8);
        void* rcx3 = *reinterpret_cast<void**>(rcx2);
        TESScriptFunctions_Console_lambda_8698aa50_operator_call(rcx3);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "--- Papyrus ---------------------------------");
    }
    uint8_t* rax3 = self->unk10;
    void* rcx4 = *reinterpret_cast<void**>(rax3);
    void* rax4 = BSFixedString_QString(reinterpret_cast<uint8_t*>(rcx4) + 0x10);
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_s_2, rax4);
}
}   // namespace ns_TESScriptFunctions_Console_lambda_f4080d76_operator_call

// @f4 0x140538b40  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:795
namespace ns_TESScriptFunctions_Console_lambda_beab7441_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Real_time_timer_u_expires_in_2f_seconds[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_beab7441_operator_call(void* apThis, int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_beab7441_operator_call

// @f4 0x140538b80  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:795
namespace ns_TESScriptFunctions_Console_lambda_beab7441_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Real_time_timer_u_expires_in_2f_seconds[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_beab7441_helper_func_cdecl(int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_beab7441_helper_func_cdecl

// @f4 0x140538bd0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:803
namespace ns_TESScriptFunctions_Console_lambda_13e98d26_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Game_time_timer_u_expires_in_2f_hours[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_13e98d26_operator_call(void* apThis, int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_13e98d26_operator_call

// @f4 0x140538c10  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:803
namespace ns_TESScriptFunctions_Console_lambda_13e98d26_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Game_time_timer_u_expires_in_2f_hours[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_13e98d26_helper_func_cdecl(int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_13e98d26_helper_func_cdecl

// @f4 0x140538c70  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:817
namespace ns_TESScriptFunctions_Console_lambda_e89ee0c7_operator_call {
struct Target;
void BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESScriptFunctions_Console_lambda_e89ee0c7_operator_call(Target** slot)
{
    BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_e89ee0c7_operator_call

// @f4 0x140538ce0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:837
namespace ns_TESScriptFunctions_Console_lambda_40027e09_operator_call {
struct ResourceData
{
    uint32_t referenceCount;
    const char* typeName;
};

struct ResourcePointer
{
    ResourceData* resource;
};

struct ResourceQuery;
struct ResourceFilter;
struct ResourceResults;
struct ResourcePolicy;
struct ResourceDictionary;
struct ResourceOptions;

struct ResourceVisitor
{
    ResourcePointer* preferred;
    bool* found;
    ResourceQuery* query;
    ResourceFilter* filter;
    ResourceResults* results;
    ResourcePolicy* policy;
    ResourceDictionary* dictionary;
    ResourceOptions* options;
};

extern const char* sUngroupedPropertyGroupNameC_TESScriptFunctions_Console;

ResourcePointer* BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(ResourcePointer* destination, const ResourcePointer& source);
bool PrintPapyrusPropertyGroupToConsole_lambda_f4080d76(ResourceQuery* query, ResourceFilter* filter, const ResourcePointer& candidate,
                   ResourceResults* results, ResourcePolicy* policy, ResourceDictionary* dictionary,
                   ResourceOptions* options);

enum VisitResult
{
    ContinueVisit = 1
};

VisitResult TESScriptFunctions_Console_lambda_40027e09_operator_call(ResourceVisitor* visitor, const ResourcePointer& apCurGroup)
{
    if (apCurGroup.resource)
    {
        if (apCurGroup.resource->typeName == sUngroupedPropertyGroupNameC_TESScriptFunctions_Console)
        {
            BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(visitor->preferred, apCurGroup);
            return ContinueVisit;
        }

        *visitor->found = PrintPapyrusPropertyGroupToConsole_lambda_f4080d76(visitor->query, visitor->filter, apCurGroup,
                                       visitor->results, visitor->policy, visitor->dictionary,
                                       visitor->options) || *visitor->found;
    }
    return ContinueVisit;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_40027e09_operator_call

// @f4 0x140538e10  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:877
namespace ns_TESScriptFunctions_Console_lambda_7d1377f0_operator_call {
class BSFixedString;
class ScriptObject;

struct ObjectRef
{
    ScriptObject* object;

    ScriptObject* Get() const { return object; }
};
class TypeInfo;
class VariableDumper;
class DumpContext;

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

const char* BSFixedString_QString(const BSFixedString* name);
bool WildCard_Match(const char* text, const char* pattern, bool caseSensitive);
void TESScriptFunctions_Console_lambda_f4080d76_operator_call(VariableDumper* dumper);
uint32_t BSScript_ObjectTypeInfo_GetVariableIndex(ScriptObject* object, const BSFixedString* name);
bool PrintPapyrusVariableToConsole(DumpContext* context, ObjectRef* object, uint32_t index, const BSFixedString* name, TypeInfo* type);

struct VariableVisitor
{
    bool* filtered;
    const BSFixedString* filter;
    VariableDumper* dumper;
    bool** headerPrinted;
    bool* anyChanged;
    DumpContext* context;
    ObjectRef* object;
    TypeInfo* type;

    int TESScriptFunctions_Console_lambda_7d1377f0_operator_call(const BSFixedString* name);
};

int VariableVisitor::TESScriptFunctions_Console_lambda_7d1377f0_operator_call(const BSFixedString* asVarName)
{
    if (!*filtered || WildCard_Match(BSFixedString_QString(asVarName), BSFixedString_QString(filter), false))
    {
        TESScriptFunctions_Console_lambda_f4080d76_operator_call(dumper);
        bool* printed = *headerPrinted;
        if (!*printed)
        {
            *printed = true;
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("\tVariables:");
        }
        *anyChanged = PrintPapyrusVariableToConsole(context, object, BSScript_ObjectTypeInfo_GetVariableIndex(object->Get(), asVarName), asVarName, type) || *anyChanged;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_7d1377f0_operator_call

// @f4 0x140538f00  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:782
namespace ns_TESScriptFunctions_Console_lambda_1c07a106_operator_call {
struct Record
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Object
{
    uint8_t* unknown000;
    uint8_t** unknown008;
    Record** unknown010;
};

void ConsoleLog_PrintLine(void* logger, const char* format, ...);
void* BSFixedString_QString(uint8_t* field);

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_s_2[];

void TESScriptFunctions_Console_lambda_1c07a106_operator_call(Object* object)
{
    if (*object->unknown000 == 0)
    {
        *object->unknown000 = 1;
        if (**object->unknown008 == 0)
        {
            **object->unknown008 = 1;
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "--- Papyrus ---------------------------------");
        }
        Record* record = *object->unknown010;
        void* result = BSFixedString_QString(&record->unknown010);
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_s_2, result);
    }
}
}   // namespace ns_TESScriptFunctions_Console_lambda_1c07a106_operator_call

// @f4 0x140538f70  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:795
namespace ns_TESScriptFunctions_Console_lambda_a268fc89_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Real_time_timer_u_expires_in_2f_seconds[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_a268fc89_operator_call(void* apThis, int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_a268fc89_operator_call

// @f4 0x140538fb0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:795
namespace ns_TESScriptFunctions_Console_lambda_a268fc89_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Real_time_timer_u_expires_in_2f_seconds[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_a268fc89_helper_func_cdecl(int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_a268fc89_helper_func_cdecl

// @f4 0x140539000  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:803
namespace ns_TESScriptFunctions_Console_lambda_9ef11ac1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Game_time_timer_u_expires_in_2f_hours[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_9ef11ac1_operator_call(void* apThis, int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_9ef11ac1_operator_call

// @f4 0x140539040  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:803
namespace ns_TESScriptFunctions_Console_lambda_9ef11ac1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Game_time_timer_u_expires_in_2f_hours[];
void ConsoleLog_PrintLine(void* apThis, const char* apFormat, ...);

int TESScriptFunctions_Console_lambda_9ef11ac1_helper_func_cdecl(int auiTimerID, float afTimeLeft)
{
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, auiTimerID, afTimeLeft);
	return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_9ef11ac1_helper_func_cdecl

// @f4 0x1405390a0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:817
namespace ns_TESScriptFunctions_Console_lambda_cf608e62_operator_call {
struct Target;
void BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESScriptFunctions_Console_lambda_cf608e62_operator_call(Target** slot)
{
    BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_cf608e62_operator_call

// @f4 0x140539110  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:837
namespace ns_TESScriptFunctions_Console_lambda_dcf1965f_operator_call {
// TESScriptFunctions_Console_lambda_dcf1965f_operator_call: a visitor's step for one item. An item of the kind in sUngroupedPropertyGroupNameC_TESScriptFunctions_Console goes to BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console with the
// visitor's owner; any other is handed, with the six values the visitor carries, to PrintPapyrusPropertyGroupToConsole_lambda_1c07a106, whose answer is
// or-ed into the visitor's found flag. A null item is passed over. Always returns 1. The visitor and the item are
// private stand-ins in own words.

class ItemKind;
class Owner;

struct Item
{
    uint8_t unknown000[0x8];
    ItemKind* kind;
};

extern ItemKind* sUngroupedPropertyGroupNameC_TESScriptFunctions_Console;

void BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(Owner* owner);
bool PrintPapyrusPropertyGroupToConsole_lambda_1c07a106(void* first, void* second, Item* const& item, void* third, void* fourth, void* fifth, void* sixth);

struct ItemVisitor
{
    int TESScriptFunctions_Console_lambda_dcf1965f_operator_call(Item* const& item);

    Owner* owner;
    bool* found;
    void* forwarded[6];   // handed on to PrintPapyrusPropertyGroupToConsole_lambda_1c07a106
};

int ItemVisitor::TESScriptFunctions_Console_lambda_dcf1965f_operator_call(Item* const& apCurGroup)
{
    if (apCurGroup)
    {
        if (apCurGroup->kind == sUngroupedPropertyGroupNameC_TESScriptFunctions_Console)
        {
            BSTSmartPointer_operator_assign_BSScript_PropertyGroupInfo_TESScriptFunctions_Console(owner);
            return BSContainer::Continue;
        }
        *found = PrintPapyrusPropertyGroupToConsole_lambda_1c07a106(forwarded[0], forwarded[1], apCurGroup, forwarded[2], forwarded[3], forwarded[4], forwarded[5]) || *found;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESScriptFunctions_Console_lambda_dcf1965f_operator_call

// @f4 0x140539240  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:877
namespace ns_TESScriptFunctions_Console_lambda_636aa026_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char str_Variables;

// Object with a flag pointer at +0x00 and several handle and pointer fields.
struct Owner {
    uint8_t* flag00;
    void* value08;
    void* value10;
    uint8_t** flagPointer18;
    uint8_t* flag20;
    void* value28;
    void** value30;
    void* value38;
};

void* BSFixedString_QString(void* value);
bool WildCard_Match(void* first, void* second, bool flag);
bool PrintPapyrusVariableToConsole(void* first, void** second, int code, void* third, void* fourth);
void TESScriptFunctions_Console_lambda_1c07a106_operator_call(void* value);
void ConsoleLog_PrintLine(void* singleton, const char* message);
int BSScript_ObjectTypeInfo_GetVariableIndex(void* first, void* second);

// Generic step: validates the argument pair, then records the outcome in the flag at +0x20.
int TESScriptFunctions_Console_lambda_636aa026_operator_call(Owner* owner, void* asVarName)
{
    bool proceed = true;
    if (*owner->flag00 != 0) {
        void* first = BSFixedString_QString(owner->value08);
        void* second = BSFixedString_QString(asVarName);
        proceed = WildCard_Match(second, first, false);
    }

    if (proceed) {
        TESScriptFunctions_Console_lambda_1c07a106_operator_call(owner->value10);

        uint8_t* loggedFlag = *owner->flagPointer18;
        if (*loggedFlag == 0) {
            *loggedFlag = 1;
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, &str_Variables);
        }

        void* head = *owner->value30;
        int matched;
        if (PrintPapyrusVariableToConsole(owner->value28, owner->value30, BSScript_ObjectTypeInfo_GetVariableIndex(head, asVarName), asVarName, owner->value38) || *owner->flag20 != 0) {
            matched = true;
        } else {
            matched = false;
        }
        *owner->flag20 = matched;
    }
    return BSContainer::Continue;
}

}   // namespace ns_TESScriptFunctions_Console_lambda_636aa026_operator_call

// @f4 0x140539330  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:711
namespace ns_TESScriptFunctions_Console_lambda_21844c15_operator_call {
struct TextLog;
struct PropertyDumper;


// Property group whose name heads the listing.
struct PropertyGroup
{
    void* vtable;
    FixedString name;
};

extern TextLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void TESScriptFunctions_Console_lambda_1813e35f_operator_call(PropertyDumper* dumper);
int32_t BSFixedString_QLength(const FixedString* text);
const char* BSFixedString_QString(const FixedString* text);
void ConsoleLog_PrintLine(TextLog* log, const char* format, ...);

// Writes the group heading once, before the first property of the group is listed.
struct GroupHeading
{
    bool* written;
    PropertyDumper* dumper;
    PropertyGroup** group;

    void TESScriptFunctions_Console_lambda_21844c15_operator_call();
};

void GroupHeading::TESScriptFunctions_Console_lambda_21844c15_operator_call()
{
    if (!*written)
    {
        *written = true;
        TESScriptFunctions_Console_lambda_1813e35f_operator_call(dumper);
        if (BSFixedString_QLength(&(*group)->name) == 0)
        {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "\tUngrouped Auto Properties:");
        }
        else
        {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "\t%s:", BSFixedString_QString(&(*group)->name));
        }
    }
}
}   // namespace ns_TESScriptFunctions_Console_lambda_21844c15_operator_call

// @f4 0x140539770  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:711
namespace ns_TESScriptFunctions_Console_lambda_f1c41846_operator_call {
// TESScriptFunctions_Console_lambda_f1c41846_operator_call: a one-time step (a closure over a done flag, an object and a named entry): the first time, it marks
// itself done, hands the object to TESScriptFunctions_Console_lambda_f87049fc_operator_call and writes a message to the log in BSTSingletonSDMBase_pinstanceS_ConsoleLog, the text in
// str_s_5 with the entry's name, or the text in str_Ungrouped_Auto_Properties when the name is empty. The closure, the entry, its
// name and the log are private stand-ins in own words; the message texts are placeholder globals.

struct EntryName
{
    uint32_t BSFixedString_QLength() const;      // the name's length
    const char* BSFixedString_QString() const;   // the name's text

    uint8_t unknown000[0x8];
};

struct NamedEntry
{
    uint8_t unknown000[0x8];
    EntryName name;
};

struct MessageLog;
struct StepTarget;

extern MessageLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;   // the log
extern const char str_Ungrouped_Auto_Properties[];  // the message for an unnamed entry
extern const char str_s_5[];  // the message with the entry's name

void ConsoleLog_PrintLine(MessageLog* log, const char* format, ...);
void TESScriptFunctions_Console_lambda_f87049fc_operator_call(StepTarget* target);

struct OneTimeStep
{
    void TESScriptFunctions_Console_lambda_f1c41846_operator_call();

    bool* done;
    StepTarget* target;
    NamedEntry** entry;
};

void OneTimeStep::TESScriptFunctions_Console_lambda_f1c41846_operator_call()
{
    if (!*done)
    {
        *done = true;
        TESScriptFunctions_Console_lambda_f87049fc_operator_call(target);
        if ((*entry)->name.BSFixedString_QLength() == 0)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Ungrouped_Auto_Properties);
        else
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_s_5, (*entry)->name.BSFixedString_QString());
    }
}
}   // namespace ns_TESScriptFunctions_Console_lambda_f1c41846_operator_call

// @f4 0x140539bb0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:711
namespace ns_TESScriptFunctions_Console_lambda_92e73cb2_operator_call {
struct ScriptLogHeader;
struct DebugLogger;


struct PropertyGroup
{
    const void* vtable;
    FixedString name;
};

struct PropertyGroupLog
{
    bool* headerWritten;
    ScriptLogHeader* scriptHeader;
    const PropertyGroup* const* group;
};

extern DebugLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void TESScriptFunctions_Console_lambda_c2ee69f3_operator_call(ScriptLogHeader* header);
void ConsoleLog_PrintLine(DebugLogger* logger, const char* format, ...);
const char* BSFixedString_QString(const FixedString* string);
uint32_t BSFixedString_QLength(const FixedString* string);

void TESScriptFunctions_Console_lambda_92e73cb2_operator_call(PropertyGroupLog* log)
{
    if (!*log->headerWritten)
    {
        *log->headerWritten = true;
        TESScriptFunctions_Console_lambda_c2ee69f3_operator_call(log->scriptHeader);

        if (BSFixedString_QLength(&(*log->group)->name) == 0)
        {
            return ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "\tUngrouped Auto Properties:");
        }
        return ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "\t%s:", BSFixedString_QString(&(*log->group)->name));
    }
}
}   // namespace ns_TESScriptFunctions_Console_lambda_92e73cb2_operator_call

// @f4 0x140539ff0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:711
namespace ns_TESScriptFunctions_Console_lambda_74861679_operator_call {
struct PropertyGroup
{
    void* owner;        // 0x00
    FixedString name;   // 0x08
};

struct ScriptLog;
struct ScriptInfo;

extern ScriptLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(ScriptLog* log, const char* format, ...);
void TESScriptFunctions_Console_lambda_f4080d76_operator_call(ScriptInfo* info);
int BSFixedString_QLength(FixedString* string);
const char* BSFixedString_QString(FixedString* string);

// Writes the group header the first time a property of the group is printed.
struct GroupHeaderPrinter
{
    bool* printed;            // 0x00
    ScriptInfo* info;         // 0x08
    PropertyGroup** group;    // 0x10

    void TESScriptFunctions_Console_lambda_74861679_operator_call();
};

void GroupHeaderPrinter::TESScriptFunctions_Console_lambda_74861679_operator_call()
{
    if (!*printed)
    {
        *printed = true;
        TESScriptFunctions_Console_lambda_f4080d76_operator_call(info);
        if (BSFixedString_QLength(&(*group)->name) == 0)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "\tUngrouped Auto Properties:");
        else
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "\t%s:", BSFixedString_QString(&(*group)->name));
    }
}
}   // namespace ns_TESScriptFunctions_Console_lambda_74861679_operator_call

// @f4 0x14053a430  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:711
namespace ns_TESScriptFunctions_Console_lambda_1ff37b2e_operator_call {
// TESScriptFunctions_Console_lambda_1ff37b2e_operator_call: a one-time step (a closure over a done flag, an object and a named entry): the first time, it marks
// itself done, hands the object to TESScriptFunctions_Console_lambda_1c07a106_operator_call and writes a message to the log in BSTSingletonSDMBase_pinstanceS_ConsoleLog, the text in
// str_s_5 with the entry's name, or the text in str_Ungrouped_Auto_Properties when the name is empty. The closure, the entry, its
// name and the log are private stand-ins in own words; the message texts are placeholder globals.

struct EntryName
{
    uint32_t BSFixedString_QLength() const;      // the name's length
    const char* BSFixedString_QString() const;   // the name's text

    uint8_t unknown000[0x8];
};

struct NamedEntry
{
    uint8_t unknown000[0x8];
    EntryName name;
};

struct MessageLog;
struct StepTarget;

extern MessageLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;   // the log
extern const char str_Ungrouped_Auto_Properties[];  // the message for an unnamed entry
extern const char str_s_5[];  // the message with the entry's name

void ConsoleLog_PrintLine(MessageLog* log, const char* format, ...);
void TESScriptFunctions_Console_lambda_1c07a106_operator_call(StepTarget* target);

struct OneTimeStep
{
    void TESScriptFunctions_Console_lambda_1ff37b2e_operator_call();

    bool* done;
    StepTarget* target;
    NamedEntry** entry;
};

void OneTimeStep::TESScriptFunctions_Console_lambda_1ff37b2e_operator_call()
{
    if (!*done)
    {
        *done = true;
        TESScriptFunctions_Console_lambda_1c07a106_operator_call(target);
        if ((*entry)->name.BSFixedString_QLength() == 0)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Ungrouped_Auto_Properties);
        else
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_s_5, (*entry)->name.BSFixedString_QString());
    }
}
}   // namespace ns_TESScriptFunctions_Console_lambda_1ff37b2e_operator_call

// @f4 0x14053a840  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:975
namespace ns_PrintPapyrusObjectsOnAliasToConsole_ctor {
extern const void* PrintPapyrusObjectsOnAliasToConsole_vftable[];

struct IVirtualMachine
{
    const void* dispatch;
    volatile long references;
};

struct ObjectReference
{
    IVirtualMachine* object;

    void CopyFrom(const ObjectReference& source)
    {
        object = source.object;
        if (source.object)
            _InterlockedIncrement(&source.object->references);
    }
};

struct AliasCallback;
struct ConsoleCallback
{
    uintptr_t callableStorage[3];
    void* callable;
};

struct PrintPapyrusObjectsOnAliasToConsole
{
    const void* dispatch;
    ConsoleCallback CallerHeader;
    ObjectReference spVM;
    const char* PapyrusVarAndScriptName;
};

void BSTThreadScrapFunction_void_cdecl_void_ctor(ConsoleCallback* callback, const AliasCallback* action);

PrintPapyrusObjectsOnAliasToConsole* PrintPapyrusObjectsOnAliasToConsole_ctor(PrintPapyrusObjectsOnAliasToConsole* printer, const ObjectReference& aspVM,
                            const char* aPapyrusVarAndScriptName, const AliasCallback* aCallerHeader)
{
    printer->dispatch = PrintPapyrusObjectsOnAliasToConsole_vftable;
    BSTThreadScrapFunction_void_cdecl_void_ctor(&printer->CallerHeader, aCallerHeader);
    printer->spVM.CopyFrom(aspVM);
    printer->PapyrusVarAndScriptName = aPapyrusVarAndScriptName;
    return printer;
}
}   // namespace ns_PrintPapyrusObjectsOnAliasToConsole_ctor

// @f4 0x14053ab90  VC/functional:239
namespace ns_std_Func_impl_ctor_TESScriptFunctions_Console {
// A reference-counted object; the count lives at +8, after the vtable pointer.
class RefObject
{
public:
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long m_uiRefCount;   // 0x08
};

// A reference-counted pointer to a RefObject.
struct RefPtr
{
    RefObject* m_pObject;
};

// The callable the Papyrus variable pass stores in its std::function.
struct SetPapyrusVarFunctor
{
    RefPtr m_object;         // 0x00
    BSFixedString m_name;    // 0x08
    void* m_extra;           // 0x10
};

extern "C" void* std_Func_impl_vftable_SetPapyrusVarFunctor[];
extern "C" void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* other);

// The std::function callable wrapper for the functor above.
struct SetPapyrusVarFuncImpl
{
    void* m_vtbl;                     // 0x00
    SetPapyrusVarFunctor m_callable;  // 0x08
};

// Wraps the functor in its callable implementation.
SetPapyrusVarFuncImpl* std_Func_impl_ctor_TESScriptFunctions_Console(SetPapyrusVarFuncImpl* self,
                                     const SetPapyrusVarFunctor* _Val)
{
    self->m_vtbl = std_Func_impl_vftable_SetPapyrusVarFunctor;
    self->m_callable.m_object.m_pObject = _Val->m_object.m_pObject;
    if (_Val->m_object.m_pObject)
        _InterlockedIncrement(&_Val->m_object.m_pObject->m_uiRefCount);
    BSFixedString_ctor_2(&self->m_callable.m_name, &_Val->m_name);
    self->m_callable.m_extra = _Val->m_extra;
    return self;
}
}   // namespace ns_std_Func_impl_ctor_TESScriptFunctions_Console

// @f4 0x14053b340  bscore/bstscrapfunction.h:74
void BSCore_CreateThreadScrapFunction_SetPapyrusVarFunctor(void* apThis);

void* BSTThreadScrapFunction_ctor_SetPapyrusVarFunctor(void* apThis)
{
	BSCore_CreateThreadScrapFunction_SetPapyrusVarFunctor(apThis);
	return apThis;
}

// @f4 0x14053b360  VC/xrefwrap:317
namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_ctor_TESScriptFunctions_Console {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);



struct Target {
    RefCounted* ptr;
    BSFixedString str;
    uint64_t unk10;
};

extern "C" Target* std_Callable_base_SetPapyrusVarFunctor_0_ctor_TESScriptFunctions_Console(Target* self, const Target* _Val)
{
    self->ptr = _Val->ptr;
    RefCounted* p = _Val->ptr;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    BSFixedString_ctor_2(&self->str, &_Val->str);
    self->unk10 = _Val->unk10;
    return self;
}
}   // namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_ctor_TESScriptFunctions_Console

// @f4 0x14053b3b0  VC/xrefwrap:415
namespace ns_std_Callable_obj_SetPapyrusVarFunctor_0_ctor_TESScriptFunctions_Console {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);



struct Target {
    RefCounted* ptr;
    BSFixedString str;
    uint64_t unk10;
};

extern "C" Target* std_Callable_obj_SetPapyrusVarFunctor_0_ctor_TESScriptFunctions_Console(Target* self, const Target* _Val)
{
    self->ptr = _Val->ptr;
    RefCounted* p = _Val->ptr;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    BSFixedString_ctor_2(&self->str, &_Val->str);
    self->unk10 = _Val->unk10;
    return self;
}
}   // namespace ns_std_Callable_obj_SetPapyrusVarFunctor_0_ctor_TESScriptFunctions_Console

// @f4 0x14053b400  VC/functional:239
namespace ns_std_Func_impl_ctor_TESScriptFunctions_Console_2 {
extern uint8_t std_Func_impl_vftable_SetPapyrusVarFunctor[];
void BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t * std_Func_impl_ctor_TESScriptFunctions_Console_2(uint64_t *self,int64_t *_Val)

{
  int *value1;

  *self = (uint64_t)std_Func_impl_vftable_SetPapyrusVarFunctor;
  self[1] = *_Val;
  if (*_Val != 0) {
    value1 = (int *)(*_Val + 8);
    _InterlockedIncrement((long *)(value1));
  }
  BSFixedString_ctor_2((uint64_t)(self + 2),(uint64_t)(_Val + 1));
  self[3] = _Val[2];
  return self;
}
}   // namespace ns_std_Func_impl_ctor_TESScriptFunctions_Console_2

// @f4 0x14053b840  VC/functional:239
namespace ns_std_Func_impl_ctor_TESScriptFunctions_Console_3 {
// The vtable shared by these function wrappers.  // src: PDB 1.10.155
extern const void *std_Func_impl_vftable_SetPapyrusVarFunctor[];

// BSFixedString's copy constructor (one pointer field).  // src: PDB 1.10.155
void BSFixedString_ctor_2(void *destination, const void *source);


struct SetPapyrusVarFunctor
{
    RefCountedObject *pObject;
    const char *strVar;
    void *pValue;
};

struct FuncImpl
{
    const void **vftable;
    SetPapyrusVarFunctor callee;
};

// std::_Func_impl<...>::_Func_impl(...)  // src: PDB 1.10.155
FuncImpl *std_Func_impl_ctor_TESScriptFunctions_Console_3(FuncImpl *self, const SetPapyrusVarFunctor *_Val, void *_Ax)
{
    self->vftable = std_Func_impl_vftable_SetPapyrusVarFunctor;
    self->callee.pObject = _Val->pObject;
    if (_Val->pObject != nullptr)
        _InterlockedIncrement(&_Val->pObject->refCount);
    BSFixedString_ctor_2(&self->callee.strVar, &_Val->strVar);
    self->callee.pValue = _Val->pValue;
    return self;
}
}   // namespace ns_std_Func_impl_ctor_TESScriptFunctions_Console_3

// @f4 0x14053b900  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_ctor_lambda_2d6b8ee0 {
void BSCore_CreateThreadScrapFunction_lambda_2d6b8ee0(void* apThis);

void* BSTThreadScrapFunction_ctor_lambda_2d6b8ee0(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_2d6b8ee0(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_ctor_lambda_2d6b8ee0

// @f4 0x14053b960  VC/functional:618
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_2d6b8ee0 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_2d6b8ee0(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_lambda_2d6b8ee0(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_2d6b8ee0(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_lambda_2d6b8ee0(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_2d6b8ee0

// @f4 0x14053baa0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_ctor_lambda_d628282d {
void BSCore_CreateThreadScrapFunction_lambda_d628282d(void* apThis);

void* BSTThreadScrapFunction_ctor_lambda_d628282d(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_d628282d(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_ctor_lambda_d628282d

// @f4 0x14053bb00  VC/functional:618
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_4ebcbf81 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_4ebcbf81(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_lambda_4ebcbf81(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_4ebcbf81(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_lambda_4ebcbf81(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_4ebcbf81

// @f4 0x14053be20  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_ctor_lambda_ba9be308 {
void BSCore_CreateThreadScrapFunction_lambda_ba9be308(void* apThis);

void* BSTThreadScrapFunction_ctor_lambda_ba9be308(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_ba9be308(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_ctor_lambda_ba9be308

// @f4 0x14053be80  VC/functional:618
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_ba9be308 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_ba9be308(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_lambda_ba9be308(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_ba9be308(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_lambda_ba9be308(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_ba9be308

// @f4 0x14053bee0  VC/functional:673
namespace ns_std_function_void_cdecl_char_char_ctor {
extern "C" {
    extern uint64_t MemoryManager_Instance_cbuffer;
    extern int MemoryManager_Instance_uiinitFence;
    extern const void* const std_Func_impl_vftable_lambda_bddc1f6b[];
    __declspec(dllimport, noreturn) void imp_Xbad_alloc_std_YAXXZ();
    void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
    void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
}

struct SourcePair
{
    uint64_t first;
    uint64_t second;
};

struct FuncImpl
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

struct CallableHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* callable;
};

CallableHolder* std_function_void_cdecl_char_char_ctor(CallableHolder* holder, const SourcePair* _Func)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (!impl)
        imp_Xbad_alloc_std_YAXXZ();

    impl->vtable = std_Func_impl_vftable_lambda_bddc1f6b;
    impl->unk08 = _Func->first;
    impl->unk10 = _Func->second;
    holder->callable = impl;

    return holder;
}
}   // namespace ns_std_function_void_cdecl_char_char_ctor

// @f4 0x14053bfd0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_ctor_lambda_e6a7dd07 {
void BSCore_CreateThreadScrapFunction_lambda_e6a7dd07(void* apThis);

void* BSTThreadScrapFunction_ctor_lambda_e6a7dd07(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_e6a7dd07(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_ctor_lambda_e6a7dd07

// @f4 0x14053c030  VC/functional:618
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_e6a7dd07 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_e6a7dd07(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_lambda_e6a7dd07(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_e6a7dd07(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_lambda_e6a7dd07(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_e6a7dd07

// @f4 0x14053c1d0  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_ctor_lambda_4ebcbf81 {
void BSCore_CreateThreadScrapFunction_lambda_4ebcbf81(void* apThis);

void* BSTThreadScrapFunction_ctor_lambda_4ebcbf81(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_4ebcbf81(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_ctor_lambda_4ebcbf81

// @f4 0x14053c230  VC/functional:618
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_d628282d {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_d628282d(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_lambda_d628282d(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_d628282d(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_lambda_d628282d(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_lambda_d628282d

// @f4 0x14053c340  VC/xrefwrap:317
namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_ctor_TESScriptFunctions_Console_2 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);



struct Target {
    RefCounted* ptr;
    BSFixedString str;
    uint64_t unk10;
};

extern "C" Target* std_Callable_base_SetPapyrusVarFunctor_0_ctor_TESScriptFunctions_Console_2(Target* self, const Target* _Val)
{
    self->ptr = _Val->ptr;
    RefCounted* p = _Val->ptr;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    BSFixedString_ctor_2(&self->str, &_Val->str);
    self->unk10 = _Val->unk10;
    return self;
}
}   // namespace ns_std_Callable_base_SetPapyrusVarFunctor_0_ctor_TESScriptFunctions_Console_2

// @f4 0x14053c390  VC/functional:618
namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_SetPapyrusVarFunctor {
struct VariableVisitor;
struct VariableValue;

struct IVirtualMachine
{
    virtual ~IVirtualMachine();
    volatile long references;
};


struct SetPapyrusVarFunctor
{
    IVirtualMachine* object;
    FixedString name;
    const VariableValue* value;
};

void std_Func_class_Do_alloc_SetPapyrusVarFunctor(VariableVisitor* visitor, const SetPapyrusVarFunctor* functor, uint32_t* storageTag);
void BSFixedString_dtor(FixedString* name);

VariableVisitor* std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_SetPapyrusVarFunctor(VariableVisitor* visitor, const void*, const void*,
                    SetPapyrusVarFunctor* _Func)
{
    uint32_t storageTag;
    std_Func_class_Do_alloc_SetPapyrusVarFunctor(visitor, _Func, &storageTag);
    BSFixedString_dtor(&_Func->name);
    IVirtualMachine* object = _Func->object;
    if (object && !_InterlockedDecrement(&object->references))
        delete object;
    return visitor;
}
}   // namespace ns_std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_SetPapyrusVarFunctor

// @f4 0x14053c520  VC/IStream:1030
namespace ns_std_operator_shr {
// The standard stream interfaces this unit calls into the C++ runtime DLL.
// src: CRT (istream), basic_istream<char>::get(char&)
namespace std {

template<class _Elem>
struct char_traits;

class ios_base {
public:
    enum iostate {
        goodbit = 0x0,
        eofbit  = 0x1,
        failbit = 0x2,
        badbit  = 0x4
    };
};

template<class _Elem, class _Traits>
class basic_streambuf {
public:
    virtual void Unknown00();  // 0x00
    virtual void Lock();       // 0x08
    virtual void Unlock();     // 0x10

    __declspec(dllimport) int sbumpc();
};

template<class _Elem, class _Traits>
class basic_ios : public ios_base {
public:
    __declspec(dllimport) basic_streambuf<_Elem, _Traits>* rdbuf() const;
    __declspec(dllimport) void setstate(int state, bool rethrow = false);
};

template<class _Elem, class _Traits>
class basic_istream : public basic_ios<_Elem, _Traits> {
public:
    __declspec(dllimport) bool _Ipfx(bool noskip);

    basic_istream& get(_Elem& ch);
};

// The stream's basic_ios subobject; istream holds it as a virtual base, so its
// offset comes from the stream's vbtable.  src: CRT (istream)
inline basic_ios<char, char_traits<char> >* Ios(basic_istream<char, char_traits<char> >* stream)
{
    char* vbtable = *reinterpret_cast<char**>(stream);
    return reinterpret_cast<basic_ios<char, char_traits<char> >*>(
        stream + *reinterpret_cast<int*>(vbtable + 4));
}

// Reads one character, leaving the stream's state word describing the result.
// src: CRT (istream)
template<class _Elem, class _Traits>
basic_istream<_Elem, _Traits>& basic_istream<_Elem, _Traits>::get(_Elem& _Ch)
{
    int state = goodbit;

    if (Ios(this)->rdbuf() != 0)
        Ios(this)->rdbuf()->Lock();

    if (_Ipfx(false))
    {
        int meta = Ios(this)->rdbuf()->sbumpc();
        if (meta == -1)
            state |= eofbit | failbit;
        else
            _Ch = static_cast<_Elem>(meta);
    }

    Ios(this)->setstate(state);

    if (Ios(this)->rdbuf() != 0)
        Ios(this)->rdbuf()->Unlock();

    return *this;
}

// The one instantiation the game uses.  src: CRT (istream)
template basic_istream<char, char_traits<char> >&
    basic_istream<char, char_traits<char> >::get(char& ch);

}
}   // namespace ns_std_operator_shr

// @f4 0x14053c630  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_float_BSPointerHandle_TESObjectREFR {
// src: PC_PDB_2019 0x14053c630

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& aRhs) : Handle(aRhs) {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

template <class T1, class T2>
struct BSTTuple {
public:
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    BSTTuple<float, BSPointerHandle<TESObjectREFR> >* pBuffer;
    uint32_t uiBufferSize;
};

template <class T, class Allocator>
class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase base;

    unsigned int Add(float aP0, BSPointerHandle<Actor> aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> allocatorFunctor(&allocator);
        uint32_t capacity = allocator.uiBufferSize;
        unsigned int uiIndex = base.AddUninitialized(allocatorFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            BSPointerHandle<TESObjectREFR> kHandle(aP1);
            T* pElement = &allocator.pBuffer[uiIndex];
            if (pElement != nullptr) {
                pElement->first = aP0;
                pElement->second = kHandle;
            }
        }
        return uiIndex;
    }
};

template class BSTArray<BSTTuple<float, BSPointerHandle<TESObjectREFR> >, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_Add_BSTTuple_float_BSPointerHandle_TESObjectREFR

// @f4 0x14053c7b0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    uint32_t* data;             // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t AddUnique_Actor(ScrapArray* arArray, const uint32_t* arValue)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < arArray->base.size && found == 0xffffffff; ++i)
    {
        if (arArray->data[i] == *arValue)
            found = i;
    }
    uint32_t result = found;
    if (found == 0xffffffff)
    {
        uint32_t capacity = arArray->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arArray);
        result = arArray->base.AddUninitialized(functor, capacity, sizeof(uint32_t));
        if (result != 0xffffffff)
        {
            uint32_t* slot = arArray->data + result;
            if (slot)
                *slot = *arValue;
        }
    }
    return result;
}
}   // namespace ns_AddUnique_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x14053c860  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_FormSortFunc {
class TESForm {
public:
    struct FormSortFunc {};
};

extern int TESForm_FormSortFunc_operator_call(const void* self, const TESForm* ap1, const TESForm* ap2);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESForm* ItemPtr;
typedef TESForm::FormSortFunc ItemOrder;

template <>
// src: PC_PDB_2019 0x14053c860
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && TESForm_FormSortFunc_operator_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && TESForm_FormSortFunc_operator_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_FormSortFunc

// @f4 0x14053ca60  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BSFixedString_int {
struct SortItem;

typedef int (*ItemCompare)(SortItem* const* a, SortItem* const* b);

struct SortArray
{
    void* allocator;            // 0x00
    SortItem** data;  // 0x08
};

static inline void SwapItems(SortItem** a, SortItem** b)
{
    SortItem* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t ArrayPartitionRecursive_BSFixedString_int(SortArray* arArray, ItemCompare arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    SortItem** pivot = &arArray->data[aiLowIndex];
    uint32_t i = aiLowIndex;
    uint32_t j = aiHighIndex;
    while (i < j)
    {
        while (i < j)
        {
            SortItem** items = arArray->data;
            if (arFunctor(&items[j], pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem** items = arArray->data;
            if (arFunctor(&items[i], pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems(&arArray->data[j], &arArray->data[i]);
    }
    SwapItems(&arArray->data[j], &arArray->data[aiLowIndex]);
    return j;
}
}   // namespace ns_ArrayPartitionRecursive_BSFixedString_int

// @f4 0x14053cb30  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_FormSortFunc {
unsigned int ArrayPartitionRecursive_FormSortFunc(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_FormSortFunc(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_FormSortFunc(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_FormSortFunc(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_FormSortFunc

// @f4 0x14053cbc0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BSPointerHandle_TESObjectREFR {
struct SortContext;

// Array sorted in place by index range.
struct SortArray
{
    uint8_t pad00[0x18];
    uint32_t size;  // 0x18
};

uint32_t ArrayPartitionRecursive_BSPointerHandle_TESObjectREFR(SortArray* array, SortContext* context, uint32_t low, uint32_t high);

// Quick sort of the items from low to high inclusive.
void ArrayQuickSortRecursive_BSPointerHandle_TESObjectREFR(SortArray* arArray, SortContext* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex)
    {
        uint32_t pivot = ArrayPartitionRecursive_BSPointerHandle_TESObjectREFR(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (pivot)
            ArrayQuickSortRecursive_BSPointerHandle_TESObjectREFR(arArray, arFunctor, aiLowIndex, pivot - 1);
        if (pivot < arArray->size - 1)
            ArrayQuickSortRecursive_BSPointerHandle_TESObjectREFR(arArray, arFunctor, pivot + 1, aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSPointerHandle_TESObjectREFR

// @f4 0x14053cc50  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BSFixedString_int {
uint32_t ArrayPartitionRecursive_BSFixedString_int(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_BSFixedString_int(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_BSFixedString_int(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivot != 0)
                ArrayQuickSortRecursive_BSFixedString_int(arArray, arFunctor, aiLowIndex, pivot - 1);
            if (pivot >= arArray->count - 1)
                break;
            aiLowIndex = pivot + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSFixedString_int

// @f4 0x14053cdc0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSScript_Variable_BSScrapArrayAllocator {
inline void* operator new(size_t, void* memory) { return memory; }
inline void operator delete(void*, void*) {}

namespace BSScript {

enum Type {
    kType_None,
    kType_Object
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(Type code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(kType_None) { data = 0; }
};

}  // namespace BSScript

struct VariableArray {
    uint64_t field_00;
    BSScript::Variable* variables;
};

void BSScript_Variable_Assign(BSScript::Variable* variable, void* context);

// Constructs variables in place and sets each from context.
void BSTArray_ConstructItems_Variable(VariableArray* array, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    BSScript::Variable* slot = &array->variables[aiStartIndex];
    if (aiCount != 0) {
        uint64_t remaining = aiCount;
        do {
            if (slot) {
                new (slot) BSScript::Variable();
                BSScript_Variable_Assign(slot, aP0);
            }
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSScript_Variable_BSScrapArrayAllocator

// @f4 0x14053ce30  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_BSPointerHandle_TESObjectREFR_Actor {
struct Elem
{
    Elem(float a_, int b_) : a(a_), b(b_) {}
    float a;
    int b;
};

struct Array
{
    void* pad00;
    Elem* data;       // 0x08

    void BSTArray_ConstructItems_TESObjectREFR_Actor(uint32_t index, int count, float value, const int* src);
};

void Array::BSTArray_ConstructItems_TESObjectREFR_Actor(uint32_t aiStartIndex, int aiCount, float aP0, const int* aP1)
{
    Elem* p = data + aiStartIndex;
    for (uint32_t i = 0; i < (uint32_t)aiCount; ++i, ++p)
        new (p) Elem(aP0, *aP1);
}
}   // namespace ns_BSTArray_ConstructItems_BSPointerHandle_TESObjectREFR_Actor

// @f4 0x14053cef0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_TESScriptFunctions_Console {
namespace BSScript {
class Variable
{
public:
    Variable& operator=(const Variable& arSource)
    {
        Assign(arSource);
        return *this;
    }

private:
    void Assign(const Variable& arSource);

    void* pType;
    void* pValue;
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14053cef0
template <>
template <>
bool BSTArray<BSScript::Variable, BSScrapArrayAllocator>::CopyTo<BSScript::Variable, BSScrapArrayAllocator>(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(BSScript::Variable)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_TESScriptFunctions_Console

// @f4 0x14053d010  bsmenu/IUIMessageData.h:32
namespace ns_UIMessageDataFactory_CreateT_ConsoleData {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
};

struct Object
{
	Result1* p0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* ConsoleData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void UIMessage_ctor(Result1*);

Object* UIMessageDataFactory_CreateT_ConsoleData(Object* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	if (r1)
	{
	UIMessage_ctor(r1);
	r1->u18 = 5;
	r1->pVtable = ConsoleData_vftable;
	apThis->p0 = r1;
	r1->u20 = 0;
	r1->u28 = 0;
	r1->u30 = 0;
	return apThis;
	}
	apThis->p0 = r1;
	return apThis;
}
}   // namespace ns_UIMessageDataFactory_CreateT_ConsoleData

// @f4 0x14053d3c0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_lambda_2d6b8ee0 {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_2d6b8ee0[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(uint64_t* manager);
void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t alignment);

struct Callable {
    uint8_t data[0x30];
};

struct __declspec(align(16)) AlignedBuffer {
    uint8_t bytes[0x30];
};

struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(uint32_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct FuncImpl;

struct FuncObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* impl;
};

struct FuncImpl {
    const void* vtable;
    uint8_t callable[0x30];
};

// Builds a thread-scrap function from the captured callable.
FuncObject* BSCore_CreateThreadScrapFunction_lambda_2d6b8ee0(FuncObject* self, const Callable* arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    AlignedBuffer local;
    memcpy(local.bytes, arFunctor, 0x30);

    FuncImpl* impl = (FuncImpl*)allocator.allocate(0x40);

    if (impl != 0) {
        impl->vtable = std_Func_impl_vftable_lambda_2d6b8ee0;
        memcpy(impl->callable, local.bytes, 0x30);
        self->impl = impl;
    } else {
        self->impl = 0;
    }
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_lambda_2d6b8ee0

// @f4 0x14053d470  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_lambda_d628282d {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_4ebcbf81[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(uint64_t* manager);
void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t alignment);

struct Callable {
    uint8_t data[0x30];
};

struct __declspec(align(16)) AlignedBuffer {
    uint8_t bytes[0x30];
};

struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(uint32_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct FuncImpl;

struct FuncObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* impl;
};

struct FuncImpl {
    const void* vtable;
    uint8_t callable[0x30];
};

// src: PC_PDB_2019 0x14053d470
FuncObject* BSCore_CreateThreadScrapFunction_lambda_d628282d(FuncObject* self, const Callable* arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    AlignedBuffer local;
    memcpy(local.bytes, arFunctor, 0x30);

    FuncImpl* impl = (FuncImpl*)allocator.allocate(0x40);

    if (impl != 0) {
        impl->vtable = std_Func_impl_vftable_lambda_4ebcbf81;
        memcpy(impl->callable, local.bytes, 0x30);
        self->impl = impl;
    } else {
        self->impl = 0;
    }
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_lambda_d628282d

// @f4 0x14053d520  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_lambda_ba9be308 {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_ba9be308[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(uint64_t* manager);
void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t alignment);

struct Callable {
    uint8_t data[0x30];
};

struct __declspec(align(16)) AlignedBuffer {
    uint8_t bytes[0x30];
};

struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(uint32_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct FuncImpl;

struct FuncObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* impl;
};

struct FuncImpl {
    const void* vtable;
    uint8_t callable[0x30];
};

// Builds a thread-scrap function from the captured callable.
FuncObject* BSCore_CreateThreadScrapFunction_lambda_ba9be308(FuncObject* self, const Callable* arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    AlignedBuffer local;
    memcpy(local.bytes, arFunctor, 0x30);

    FuncImpl* impl = (FuncImpl*)allocator.allocate(0x40);

    if (impl != 0) {
        impl->vtable = std_Func_impl_vftable_lambda_ba9be308;
        memcpy(impl->callable, local.bytes, 0x30);
        self->impl = impl;
    } else {
        self->impl = 0;
    }
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_lambda_ba9be308

// @f4 0x14053d5d0  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_lambda_e6a7dd07 {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_d628282d[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(uint64_t* manager);
void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t alignment);

struct Callable {
    uint8_t data[0x30];
};

struct __declspec(align(16)) AlignedBuffer {
    uint8_t bytes[0x30];
};

struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(uint32_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct FuncImpl;

struct FuncObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* impl;
};

struct FuncImpl {
    const void* vtable;
    uint8_t callable[0x30];
};

// Builds a thread-scrap function from the captured callable.
FuncObject* BSCore_CreateThreadScrapFunction_lambda_e6a7dd07(FuncObject* self, const Callable* arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    AlignedBuffer local;
    memcpy(local.bytes, arFunctor, 0x30);

    FuncImpl* impl = (FuncImpl*)allocator.allocate(0x40);

    if (impl != 0) {
        impl->vtable = std_Func_impl_vftable_lambda_d628282d;
        memcpy(impl->callable, local.bytes, 0x30);
        self->impl = impl;
    } else {
        self->impl = 0;
    }
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_lambda_e6a7dd07

// @f4 0x14053d720  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_lambda_4ebcbf81 {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_e6a7dd07[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(uint64_t* manager);
void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t alignment);

struct Callable {
    uint8_t data[0x30];
};

struct __declspec(align(16)) AlignedBuffer {
    uint8_t bytes[0x30];
};

struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(uint32_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct FuncImpl;

struct FuncObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* impl;
};

struct FuncImpl {
    const void* vtable;
    uint8_t callable[0x30];
};

// Builds a thread-scrap function from the captured callable.
FuncObject* BSCore_CreateThreadScrapFunction_lambda_4ebcbf81(FuncObject* self, const Callable* arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    AlignedBuffer local;
    memcpy(local.bytes, arFunctor, 0x30);

    FuncImpl* impl = (FuncImpl*)allocator.allocate(0x40);

    if (impl != 0) {
        impl->vtable = std_Func_impl_vftable_lambda_e6a7dd07;
        memcpy(impl->callable, local.bytes, 0x30);
        self->impl = impl;
    } else {
        self->impl = 0;
    }
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_lambda_4ebcbf81

// @f4 0x14053d930  bscore/bstarrayalg.h:197
namespace ns_Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSScrapArrayAllocator {
// src: reasoned name. A BSTArray of 32-bit values whose allocator keeps a heap pointer in front of the block
// (block at +8, capacity at +0x10, count at +0x18).
class IndexArray {
public:
    int32_t Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSScrapArrayAllocator(const uint32_t& item, uint32_t start) const;
    int32_t Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(const uint32_t& item) const;

    void* heap;         // 00
    uint32_t* data;     // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Returns the index of the first element at or after start equal to item, or -1.
int32_t IndexArray::Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSScrapArrayAllocator(const uint32_t& arValue, uint32_t aiStartIndex) const
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < size && index == -1; ++i) {
        if (data[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSScrapArrayAllocator

// @f4 0x14053d980  bscore/bstarrayalg.h:220
namespace ns_Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
// src: reasoned name. A BSTArray of 32-bit values whose allocator keeps a heap pointer in front of the block
// (block at +8, capacity at +0x10, count at +0x18).
class IndexArray {
public:
    int32_t Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSScrapArrayAllocator(const uint32_t& item, uint32_t start) const;
    int32_t Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(const uint32_t& item) const;

    void* heap;         // 00
    uint32_t* data;     // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Returns the index of the first element equal to item, or -1.
int32_t IndexArray::Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(const uint32_t& arValue) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (data[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x14053da70  game/ai/ProcessLists.h:562
namespace ns_ProcessLists_ForAllActorsInProcessLevel_lambda_c929359e {
extern "C" void AddUnique_Actor(void* target, uint32_t* item);

struct ValueArray
{
    uint32_t* values;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct ProcessLists
{
    uint8_t unknown000[0xa0];
    ValueArray* arrays[1];
    uint32_t ForAllActorsInProcessLevel(void* const& target, int32_t index);
};

uint32_t ProcessLists::ForAllActorsInProcessLevel(void* const& aVisitor, int32_t aeLevel)
{
    ValueArray* data = arrays[aeLevel];
    uint32_t* current = data->count == 0 ? 0 : data->values;
    uint32_t* end = data->count == 0 ? 0 : data->values + data->count;
    for (; current != end; ++current)
        AddUnique_Actor(aVisitor, current);
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_ForAllActorsInProcessLevel_lambda_c929359e

// @f4 0x14053dae0  game/ai/ProcessLists.h:562
namespace ns_ProcessLists_ForAllActorsInProcessLevel_lambda_cb2327f1 {
extern "C" void AddUnique_Actor(void* target, uint32_t* item);

struct ValueArray
{
    uint32_t* values;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct ProcessLists
{
    uint8_t unknown000[0xa0];
    ValueArray* arrays[1];
    uint32_t ForAllActorsInProcessLevel(void* const& target, int32_t index);
};

uint32_t ProcessLists::ForAllActorsInProcessLevel(void* const& aVisitor, int32_t aeLevel)
{
    ValueArray* data = arrays[aeLevel];
    uint32_t* current = data->count == 0 ? 0 : data->values;
    uint32_t* end = data->count == 0 ? 0 : data->values + data->count;
    for (; current != end; ++current)
        AddUnique_Actor(aVisitor, current);
    return BSContainer::Continue;
}
}   // namespace ns_ProcessLists_ForAllActorsInProcessLevel_lambda_cb2327f1

// @f4 0x14053dca0  bscore/BSTArray.h:712
namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_ForEach_lambda_d9673309 {
struct TESQuestStage;
struct TESQuest;

// TESQuestStage::SetDone  // src: PDB 1.10.155
void TESQuestStage_SetDone(TESQuestStage* stage, TESQuest* quest, bool done);

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class QuestStageArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

// CompleteAllQuestStagesFunctor's lambda: captures the quest being finished.  // src: PDB 1.10.155
struct QuestStageFunctor {
    TESQuest* pquest;
};

// BSTArray<TESQuestStage*, BSTArrayHeapAllocator>::ForEach<CompleteAllQuestStages lambda>  // src: PDB 1.10.155
__int64 BSTArray_TESQuestStage_BSTArrayHeapAllocator_ForEach_lambda_d9673309(QuestStageArray<TESQuestStage*, BSTArrayHeapAllocator>* array, QuestStageFunctor* functor)
{
    TESQuestStage** it = array->begin();
    TESQuestStage** itEnd = array->end();
    for (; it != itEnd; ++it)
        TESQuestStage_SetDone(*it, functor->pquest, true);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_ForEach_lambda_d9673309

// @f4 0x14053dd00  bscore/BSTArray.h:712
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_1b052bf3 {
// BSTArray<BSFixedString, BSTArrayHeapAllocator>  // src: PDB 1.10.155
template <class T, class Allocator>
class FixedStringArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }
    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

// <lambda>::operator()  // src: PDB 1.10.155
int TESScriptFunctions_Console_lambda_796055a1_operator_call(void* functor, BSFixedString* element);

// BSTArray<BSFixedString,BSTArrayHeapAllocator>::ForEach<lambda>  // src: PDB 1.10.155
int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_1b052bf3(FixedStringArray<BSFixedString, BSTArrayHeapAllocator>* array, void* functor)
{
    int result = 1;
    for (BSFixedString* it = array->begin(), *itEnd = array->end(); it != itEnd; ++it) {
        result = TESScriptFunctions_Console_lambda_796055a1_operator_call(functor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_1b052bf3

// @f4 0x14053dd80  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_BSInputEnableManager {
// src: PC_PDB_2019 callee symbols
class BSFixedString
{
public:
    ~BSFixedString();
    const char* QString() const;
    unsigned int QLength() const;

private:
    const char* data;  // src: reasoned name for the interned string pointer
};

// src: PC_PDB_2019 callee symbols

// src: PC_PDB_2019 return type
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 arena layout and callee symbols
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T elements[PageSize];  // src: reasoned name for the page's element storage
        Page* pNext;          // src: reasoned name for the next page
    };

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 arena and callee symbols
class BSInputEnableManager
{
public:
    struct ActiveDisableLayerInfo
    {
        unsigned int index;           // src: reasoned name for the printed layer index
        BSFixedString name;           // src: reasoned name for the printed layer name
        unsigned int userEventFlags;  // src: reasoned name from UserEventFlagsToStrings
        unsigned int otherEventFlags; // src: reasoned name from OtherEventFlagsToStrings
    };

    static void UserEventFlagsToStrings(unsigned int flags, bool enabled,
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& strings);
    static void OtherEventFlagsToStrings(unsigned int flags, bool enabled,
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& strings);
};

// src: PC_PDB_2019 callee symbol
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // src: PC_PDB_2019 pinstanceS
extern const char str_Layer_u[];  // Format for a layer without a name.
extern const char str_Layer_u_s[];  // Format for a named layer.
extern const char str_empty_26[];  // Prefix for the disabled flags.
extern const char str_empty_24[];  // Separator between flag names.

// src: PC_PDB_2019 callee symbol
int BSsprintf(char* buffer, size_t size, const char* format, ...);

// src: reasoned names for the layer and string arenas and the captured arena
typedef BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32> LayerArena;
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StringArena;
struct PrintDisableLayer
{
    StringArena& strings;
};

// src: PC_PDB_2019 0x14053dd80
template <>
template <>
BSContainer::ForEachResult LayerArena::ForEach<PrintDisableLayer>(const PrintDisableLayer& aFunctor) const
{
    const LayerArena::Page* page = this->pHead;
    unsigned int remaining = this->Size;
    const BSInputEnableManager::ActiveDisableLayerInfo* layer =
        reinterpret_cast<const BSInputEnableManager::ActiveDisableLayerInfo*>(this->pCurrHeadPos);
    const BSInputEnableManager::ActiveDisableLayerInfo* pageEnd = page->elements + 32;

    while (remaining != 0)
    {
        --remaining;
        if (layer->name.QLength() == 0)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Layer_u, layer->index);
        else
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Layer_u_s, layer->index, layer->name.QString());

        StringArena& strings = aFunctor.strings;
        while (strings.Size != 0)
        {
            reinterpret_cast<BSFixedString*>(strings.pCurrHeadPos)->~BSFixedString();
            StringArena::Page* head = strings.pHead;
            strings.pCurrHeadPos += sizeof(BSFixedString);
            if (strings.pCurrHeadPos >= reinterpret_cast<char*>(head->elements + 32))
            {
                StringArena::Page* next = head->pNext;
                if (head == strings.pCurr)
                {
                    strings.ppTail = &strings.pHead;
                    strings.pCurrAddPos = 0;
                    strings.pCurrHeadPos = 0;
                    strings.pCurr = 0;
                }
                else
                    strings.pCurrHeadPos = reinterpret_cast<char*>(next);
                strings.Deallocate(head);
                strings.pHead = next;
            }
            --strings.Size;
        }

        while (strings.pHead != 0)
        {
            StringArena::Page* next = strings.pHead->pNext;
            StringArena::Page* head = strings.pHead;
            if (head == strings.pCurr)
            {
                strings.ppTail = &strings.pHead;
                strings.pCurrAddPos = 0;
                strings.pCurrHeadPos = 0;
                strings.pCurr = 0;
            }
            else
                strings.pCurrHeadPos = reinterpret_cast<char*>(next);
            strings.Deallocate(head);
            strings.pHead = next;
        }

        strings.ppTail = &strings.pHead;
        strings.pCurr = 0;
        strings.pCurrAddPos = 0;
        strings.pCurrHeadPos = 0;

        while (strings.pAvail != 0)
        {
            StringArena::Page* available = strings.pAvail;
            StringArena::Page* next = available->pNext;
            strings.Deallocate(strings.pAvail);
            strings.pAvail = next;
        }

        BSInputEnableManager::UserEventFlagsToStrings(layer->userEventFlags, false, aFunctor.strings);
        BSInputEnableManager::OtherEventFlagsToStrings(layer->otherEventFlags, false, aFunctor.strings);

        const StringArena& flagNames = aFunctor.strings;
        char line[256] = "";
        BSsprintf(line, sizeof(line), str_empty_26);
        unsigned int namesRemaining = flagNames.Size;
        if (0u < namesRemaining)
        {
            const StringArena::Page* namePage = flagNames.pHead;
            const BSFixedString* name = reinterpret_cast<const BSFixedString*>(flagNames.pCurrHeadPos);
            const BSFixedString* namePageEnd = namePage->elements + 32;
            bool first = true;
            while (namesRemaining != 0)
            {
                --namesRemaining;
                if (!first)
                    strcat_s(line, sizeof(line), str_empty_24);
                strcat_s(line, sizeof(line), name->QString());
                first = false;

                ++name;
                if (name >= namePageEnd)
                {
                    namePage = namePage->pNext;
                    if (namePage != 0)
                    {
                        name = namePage->elements;
                        namePageEnd = namePage->elements + 32;
                    }
                }
            }
        }
        else
            strcat_s(line, sizeof(line), "NONE");
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(line);

        ++layer;
        if (layer >= pageEnd)
        {
            page = page->pNext;
            if (page != 0)
            {
                layer = page->elements;
                pageEnd = page->elements + 32;
            }
        }
    }

    return BSContainer::kContinue;
}
}   // namespace ns_BSTObjectArena_ForEach_BSInputEnableManager

// @f4 0x14053e060  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_209a4227 {
class Visitor
{
public:
    uint32_t TESScriptFunctions_Console_lambda_209a4227_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_lambda_209a4227(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_lambda_209a4227(Visitor* functor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = functor->TESScriptFunctions_Console_lambda_209a4227_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_209a4227

// @f4 0x14053e0e0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_309542c3 {
struct ReferenceForm;
struct AliasData;
struct AliasVisitor;
struct AliasFilter;
struct AliasResult;

struct AliasEntry
{
    ReferenceForm* reference;
    AliasData* aliases;
};

struct AliasVisitOptions
{
    AliasVisitor* visitor;
    AliasFilter* filter;
    AliasResult* result;
};

struct AliasVisit
{
    ReferenceForm** reference;
    AliasVisitor* visitor;
    AliasFilter* filter;
    AliasResult* result;
};

void BGSInventoryItem_ForEachStack_lambda_700a3085(AliasEntry* entry, const AliasVisit& visit);

struct AliasEntries
{
    AliasEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    AliasEntry* Iterator(uint32_t index, uint32_t entryCount)
    {
        AliasEntry* position = 0;
        if (entryCount)
        {
            position = entries + index;
        }
        return position;
    }
};

uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_309542c3(AliasEntries* aliases, const AliasVisitOptions& functor)
{
    const uint32_t count = aliases->count;
    AliasEntry* first = aliases->Iterator(0, count);
    AliasEntry* last = aliases->Iterator(count, count);
    for (; first != last; ++first)
    {
        ReferenceForm* reference = first->reference;
        if (reference)
        {
            AliasVisit visit = { &reference, functor.visitor, functor.filter, functor.result };
            BGSInventoryItem_ForEachStack_lambda_700a3085(first, visit);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_309542c3

// @f4 0x14053e170  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_309542c3 {

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;
class TableKeyVisitor;  // is given the key it looks for

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_309542c3(TableVisitor& visitor) throw();
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bef55f28(TableKeyVisitor& visitor) throw();  // the same walk with a visitor that holds a key
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x58 behind a reader/writer lock
// at +0x78 (the same layout as the locked entry list of the 0x140510000 block).
class BGSInventoryList {
public:
    void BGSInventoryList_ForEach_lambda_309542c3(TableVisitor& visitor);
    void BGSInventoryList_ForEach_lambda_bef55f28(TableKeyVisitor& visitor);

    char unk00[0x58];
    TableEntryArray entries;  // 58
    char unk70[0x8];
    BSReadWriteLock lock;     // 78
};

// Visits every entry while holding the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_309542c3(TableVisitor& arFunctor)
{
    BSAutoReadLock locker(&lock);
    entries.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_309542c3(arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_309542c3

// @f4 0x14053e1c0  bscore/BSTArray.h:712
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_796055a1 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int TESScriptFunctions_Console_lambda_bb6ebe36_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_796055a1(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = TESScriptFunctions_Console_lambda_bb6ebe36_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_796055a1

// @f4 0x14053e230  bscore/BSTArray.h:700
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_4b0f2976 {
// addr: 0x14053e230
// src: public PC_PDB_2019 0x14053e230

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BSFixedString
{
public:
    const char* BSFixedString_QString() const;   // QString
    void* pData;
};

const char* BSstristr_BGSModelMaterialSwap(const char* apString, const char* apSubString);   // BSstristr

struct NiNode
{
    char pad00[0x10];
    BSFixedString name;
};

struct FindNodeLambda
{
    const char* pName;
    NiNode*& rpFound;

    BSContainer::ForEachResult operator()(NiNode* const& arpNode) const
    {
        if (BSstristr_BGSModelMaterialSwap(arpNode->name.BSFixedString_QString(), pName))
            rpFound = arpNode;
        return rpFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

class NodeArray
{
public:
    NiNode** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0c;
    uint32_t uiSize;

    NiNode** begin() const { return uiSize == 0 ? 0 : pData; }
    NiNode** end() const { return uiSize == 0 ? 0 : pData + uiSize; }

    BSContainer::ForEachResult BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_4b0f2976(const FindNodeLambda& arFunctor) const;
};

BSContainer::ForEachResult NodeArray::BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_4b0f2976(const FindNodeLambda& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    NiNode** pIter = begin();
    NiNode** pEnd = end();
    for (; pIter != pEnd; ++pIter)
    {
        eResult = functor(*pIter);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_4b0f2976

// @f4 0x14053e2e0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_ForEach_lambda_6a8ffa4d {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

enum QUEST_OBJECTIVE_STATE {
    QOS_DISPLAYED = 1,
    QOS_COMPLETED_DISPLAYED = 3,
};

// src: PDB 1.10.155
struct BGSQuestObjective {
    void SetState(QUEST_OBJECTIVE_STATE state);
};

// The lambda passed to ForEach has no captures.
struct QuestObjectiveFunctor {
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        if (size == 0)
            return nullptr;
        return (T*)data;
    }

    T* end() const
    {
        if (size == 0)
            return nullptr;
        return (T*)data + size;
    }
};

struct ObjectiveCursor {
    BGSQuestObjective** p;
};

// BSTArray<BGSQuestObjective *,BSTArrayHeapAllocator>::ForEach<<lambda_6a8ffa4d74489b61d42f742f3337dc81> >
// src: PC_PDB_2019 0x14053e2e0
BSContainer::ForEachResult BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_ForEach_lambda_6a8ffa4d(const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>* pArray,
                                         const QuestObjectiveFunctor* /*functor*/)
{
    ObjectiveCursor first = { pArray->begin() };
    BGSQuestObjective** last = pArray->end();
    for (; first.p != last; ++first.p) {
        BGSQuestObjective* objective = *first.p;
        objective->SetState(QOS_DISPLAYED);
        objective->SetState(QOS_COMPLETED_DISPLAYED);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_ForEach_lambda_6a8ffa4d

// @f4 0x14053e350  bscore/BSTArray.h:712
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_821bd9e7 {
struct VisitEntry;

struct EntryVisitor;
extern "C" int TESScriptFunctions_Console_lambda_821bd9e7_operator_call(EntryVisitor*, VisitEntry* const*);

struct VisitArray {
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_821bd9e7(const VisitArray* array, EntryVisitor* functor)
{
    VisitEntry** end = 0;
    VisitEntry** entry = end;
    if (array->count)
        entry = array->entries;
    if (array->count)
        end = array->entries + array->count;

    int result = 1;
    for (; entry != end; ++entry) {
        const int status = TESScriptFunctions_Console_lambda_821bd9e7_operator_call(functor, entry);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_821bd9e7

// @f4 0x14053e500  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_1eb910b8 {
struct NameString;
const char* BSFixedString_QString(NameString* name);

struct NameBlock {
    NameString* names[32];
    NameBlock* next;
};

struct JoinContext {
    bool* first;
    char* buffer;
    const char** separator;
};

struct NameList {
    uint32_t BSTObjectArena_ForEach_lambda_1eb910b8(JoinContext* context);

    uint64_t unk00;
    NameBlock* head;
    uint8_t unk10[0x20];
    NameString** firstName;
    uint32_t count;
};

// Joins every name into the context buffer, separated.
uint32_t NameList::BSTObjectArena_ForEach_lambda_1eb910b8(JoinContext* aFunctor) {
    NameBlock* block = head;
    uint32_t remaining = count;
    NameString** item = firstName;
    NameString** blockEnd = reinterpret_cast<NameString**>(&block->next);
    while (remaining) {
        --remaining;
        if (!*aFunctor->first) {
            strcat_s(aFunctor->buffer, 0x100, *aFunctor->separator);
        }
        strcat_s(aFunctor->buffer, 0x100, BSFixedString_QString(reinterpret_cast<NameString*>(item)));
        *aFunctor->first = false;
        ++item;
        if (item >= blockEnd) {
            block = block->next;
            if (block) {
                item = block->names;
                blockEnd = reinterpret_cast<NameString**>(&block->next);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_1eb910b8

// @f4 0x14053e5c0  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_5274a95d {
struct VisitedItem3e5c0;

// The visitor call for one element; it returns 1 to go on.
int TESScriptFunctions_Console_lambda_5274a95d_operator_call(void* a_visitor, VisitedItem3e5c0** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray3e5c0
{
	void*               unk00;       // 00
	VisitedItem3e5c0**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem3e5c0** begin() { return empty() ? 0 : m_data; }
	VisitedItem3e5c0** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_5274a95d(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray3e5c0::BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_5274a95d(void* functor)
{
	int result = 1;
	for (VisitedItem3e5c0*& item : *this) {
		result = TESScriptFunctions_Console_lambda_5274a95d_operator_call(functor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_5274a95d

// @f4 0x14053e630  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_7d1377f0 {
struct VisitedItem3e630;

// The visitor call for one element; it returns 1 to go on.
int TESScriptFunctions_Console_lambda_7d1377f0_operator_call(void* a_visitor, VisitedItem3e630** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray3e630
{
	void*               unk00;       // 00
	VisitedItem3e630**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem3e630** begin() { return empty() ? 0 : m_data; }
	VisitedItem3e630** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_7d1377f0(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray3e630::BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_7d1377f0(void* functor)
{
	int result = 1;
	for (VisitedItem3e630*& item : *this) {
		result = TESScriptFunctions_Console_lambda_7d1377f0_operator_call(functor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_7d1377f0

// @f4 0x14053e920  bscore/BSTArray.h:712
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_bb6ebe36 {
struct Entry;
struct Visitor;

struct EntryArray
{
    Entry** entries;
    uint64_t capacity;
    uint32_t count;
};

uint32_t TESScriptFunctions_Console_lambda_1b052bf3_operator_call(Visitor* visitor, Entry* const& entry);

uint32_t BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_bb6ebe36(const EntryArray* array, Visitor* functor)
{
    Entry** end = 0;
    Entry** current = end;
    if (array->count)
        current = array->entries;
    if (array->count)
        end = array->entries + array->count;

    uint32_t result = 1;
    for (; current != end; ++current)
    {
        const uint32_t status = TESScriptFunctions_Console_lambda_1b052bf3_operator_call(functor, *current);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_bb6ebe36

// @f4 0x14053ead0  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_a979ecb3 {
struct VisitedItem3ead0;

// The visitor call for one element; it returns 1 to go on.
int TESScriptFunctions_Console_lambda_a979ecb3_operator_call(void* a_visitor, VisitedItem3ead0** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray3ead0
{
	void*               unk00;       // 00
	VisitedItem3ead0**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem3ead0** begin() { return empty() ? 0 : m_data; }
	VisitedItem3ead0** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_a979ecb3(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray3ead0::BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_a979ecb3(void* functor)
{
	int result = 1;
	for (VisitedItem3ead0*& item : *this) {
		result = TESScriptFunctions_Console_lambda_a979ecb3_operator_call(functor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_a979ecb3

// @f4 0x14053eb40  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_b549ae88 {
struct VisitedItem3eb40;

// The visitor call for one element; it returns 1 to go on.
int TESScriptFunctions_Console_lambda_b549ae88_operator_call(void* a_visitor, VisitedItem3eb40** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray3eb40
{
	void*               unk00;       // 00
	VisitedItem3eb40**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem3eb40** begin() { return empty() ? 0 : m_data; }
	VisitedItem3eb40** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_b549ae88(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray3eb40::BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_b549ae88(void* functor)
{
	int result = 1;
	for (VisitedItem3eb40*& item : *this) {
		result = TESScriptFunctions_Console_lambda_b549ae88_operator_call(functor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_b549ae88

// @f4 0x14053ebb0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_9b8cb102 {
// src: reasoned name. An object that holds a reference-counted pointer at +0x28; 0x140f5d870 clears it.
class HandleHolder {
public:
    void ActorKnowledge_ClearDetectionState();  // drops the reference at +0x28
};

// One entry of the array: a key and the object it maps to.
struct HolderEntry {
    void* key;             // 00
    HandleHolder* holder;  // 08
};

// src: reasoned name. A BSTArray of key/holder entries.
class HolderArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_ForEach_lambda_9b8cb102();

    HolderEntry* Entries() const { return static_cast<HolderEntry*>(data); }
};

// Drops the reference of every entry's holder; always reports that the walk may go on.
uint32_t HolderArray::BSTArray_ForEach_lambda_9b8cb102()
{
    HolderEntry* end = 0;
    HolderEntry* begin = 0;
    if (size) {
        begin = Entries();
        end = begin + size;
    }
    for (HolderEntry* entry = begin; entry != end; ++entry) {
        entry->holder->ActorKnowledge_ClearDetectionState();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_9b8cb102

// @f4 0x14053ec00  bscore/BSTArray.h:700
int TESScriptFunctions_Console_lambda_b72aea2c_operator_call( void* target, uint32_t* item );

struct UInt32ArrayOwner // src: reasoned
{
    uint64_t unk00;
    uint32_t* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t size;

    bool empty() const
    {
        return size == 0;
    }

    uint32_t* begin() const
    {
        return empty() ? nullptr : data;
    }

    uint32_t* end() const
    {
        return empty() ? nullptr : ( data + size );
    }

    int BSTArray_ForEach_lambda_b72aea2c( void* target ) const;
};

int UInt32ArrayOwner::BSTArray_ForEach_lambda_b72aea2c( void* target ) const
{
    int status = 1;
    uint32_t* it = begin();
    uint32_t* last = end();
    while ( it != last )
    {
        status = TESScriptFunctions_Console_lambda_b72aea2c_operator_call( target, it );
        if ( status != 1 )
        {
            break;
        }
        ++it;
    }
    return status;
}

// @f4 0x14053ec70  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_bc844540 {
class ArrayElement;

uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_bd9d31f8_lambda_b35bc4cc(ArrayElement* element, void* first, void* second);  // visits one element with both values

// src: reasoned name. What the walk hands to each element: two values the caller set up.
struct ElementPairVisitor {
    void* first;   // 00
    void* second;  // 08
};

// src: reasoned name. A BSTArray of element pointers.
class ElementPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_bc844540(ElementPairVisitor& visitor);

    ArrayElement** Items() const { return static_cast<ArrayElement**>(data); }
};

// Visits each element with the visitor's values until one asks to stop, and returns that answer (1 when the
// walk reached the end).
uint32_t ElementPointerArray::BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_bc844540(ElementPairVisitor& functor)
{
    ArrayElement** it = size == 0 ? 0 : Items();
    ArrayElement** end = size == 0 ? 0 : Items() + size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_bd9d31f8_lambda_b35bc4cc(*it, functor.first, functor.second);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_bc844540

// @f4 0x14053ecf0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_bd2d5454 {
// Applies BSVisit_TraverseScenegraphAVObjects_lambda_509520d7 to every pointer in an array, passing the same context each time; always returns 1
// (continue). Reached only through a pointer table, so its real name is unknown.

struct Element;
struct Context;
void BSVisit_TraverseScenegraphAVObjects_lambda_509520d7(Element* element, Context* context);

template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T** begin() { T** p = 0; if (size) p = (T**)data; return p; }
    T** end() { T** p = 0; if (size) p = (T**)data + size; return p; }
};

int BSTArray_ForEach_lambda_bd2d5454(PointerArray<Element>& elements, Context* const& functor)
{
    for (Element** it = elements.begin(), **last = elements.end(); it != last; ++it)
        BSVisit_TraverseScenegraphAVObjects_lambda_509520d7(*it, functor);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_bd2d5454

// @f4 0x14053ed50  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bef55f28 {
struct Element
{
    char pad00[0x10];
};

struct Context
{
    void* value0;
    void* value8;
};

struct FunctorLocal
{
    void* value0;
    Element* current;
    void* value8;
    int* zero;
};

struct Array
{
    Element* data;   // +0x00
    char pad08[0x08];
    uint32_t size;             // +0x10

    bool empty() const { return size == 0; }
    Element* begin() const { return empty() ? 0 : data; }
    Element* end() const { return empty() ? 0 : data + size; }
};

void BGSInventoryItem_ForEachStack_lambda_37053430(Element* element, FunctorLocal* local);

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bef55f28(Array* self, Context* functor)
{
    Element* current = self->begin();
    Element* limit = self->end();

    while (current != limit)
    {
        int zero = 0;
        FunctorLocal local;
        local.value0 = functor->value0;
        local.current = current;
        local.value8 = functor->value8;
        local.zero = &zero;

        BGSInventoryItem_ForEachStack_lambda_37053430(current, &local);
        ++current;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bef55f28

// @f4 0x14053edf0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_bef55f28 {

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;
class TableKeyVisitor;  // is given the key it looks for

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_309542c3(TableVisitor& visitor) throw();
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bef55f28(TableKeyVisitor& visitor) throw();  // the same walk with a visitor that holds a key
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x58 behind a reader/writer lock
// at +0x78 (the same layout as the locked entry list of the 0x140510000 block).
class BGSInventoryList {
public:
    void BGSInventoryList_ForEach_lambda_309542c3(TableVisitor& visitor);
    void BGSInventoryList_ForEach_lambda_bef55f28(TableKeyVisitor& visitor);

    char unk00[0x58];
    TableEntryArray entries;  // 58
    char unk70[0x8];
    BSReadWriteLock lock;     // 78
};

// Visits the entries with a keyed visitor while holding the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_bef55f28(TableKeyVisitor& arFunctor)
{
    BSAutoReadLock locker(&lock);
    entries.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bef55f28(arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_bef55f28

// @f4 0x14053ee40  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_c929359e {
class Visitor;

extern "C" void AddUnique_Actor(Visitor* visitor, uint32_t* item);

class ItemArray
{
public:
    uint32_t BSTArray_ForEach_lambda_c929359e(Visitor* const& visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_c929359e(Visitor* const& functor)
{
    uint32_t* current = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (; current != end; ++current)
        AddUnique_Actor(functor, current);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_c929359e

// @f4 0x14053eea0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_cb2327f1 {
struct FormIdSet;

struct FormIdCollector
{
    FormIdSet* set;
};

struct FormIdArray
{
    const uint32_t* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    const uint32_t* GetIterator(uint32_t index, uint32_t size) const
    {
        const uint32_t* iterator = 0;
        if (size)
            iterator = entries + index;
        return iterator;
    }

    uint32_t BSTArray_ForEach_lambda_cb2327f1(FormIdCollector& collector) const;
};

void AddUnique_Actor(FormIdSet* set, const uint32_t& formId);

uint32_t FormIdArray::BSTArray_ForEach_lambda_cb2327f1(FormIdCollector& functor) const
{
    const uint32_t size = count;
    const uint32_t* current = GetIterator(0, size);
    const uint32_t* end = GetIterator(size, size);
    for (; current != end; ++current)
        AddUnique_Actor(functor.set, *current);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_cb2327f1

// @f4 0x14053ef00  bscore/BSTArray.h:712
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_e531ef80 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int TESScriptFunctions_Console_lambda_e531ef80_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_e531ef80(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = TESScriptFunctions_Console_lambda_e531ef80_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_e531ef80

// @f4 0x14053ef70  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_ForEach_lambda_f6ff6b13 {
// src: PC_PDB_2019 0x14053ef70

class ConsoleLog
{
public:
	void PrintLine(const char* a_format, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// Form with the name accessor at vtable slot 58 (+0x1d0).
class BGSLocation
{
public:
	virtual void vf00();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void vf05();
	virtual void vf06();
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
	virtual void vf50();
	virtual void vf51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual const char* GetName();

	uint64_t SourceFiles_pArray;
	uint32_t iFormFlags;
	uint32_t m_formID;
};

struct LocationArray
{
	void*                   unk00;       // 00
	BGSLocation**  m_data;      // 08
	uint32_t                m_capacity;  // 10
	uint32_t                unk14;       // 14
	uint32_t                m_size;      // 18

	bool empty() const { return m_size == 0; }

	BGSLocation** begin() { return empty() ? 0 : m_data; }
	BGSLocation** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_BGSLocation_BSScrapArrayAllocator_ForEach_lambda_f6ff6b13();
};

struct LocationIterator
{
	BGSLocation** pCurr;
};

int LocationArray::BSTArray_BGSLocation_BSScrapArrayAllocator_ForEach_lambda_f6ff6b13()
{
	LocationIterator it = { begin() };
	BGSLocation** last = end();
	for (; it.pCurr != last; ++it.pCurr) {
		ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
		uint32_t id = (*it.pCurr)->m_formID;
		const char* name = (*it.pCurr)->GetName();
		log->PrintLine("-%s (%08X)", name, id);
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_ForEach_lambda_f6ff6b13

// @f4 0x14053f000  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_636aa026 {
struct VisitedItem3f000;

// The visitor call for one element; it returns 1 to go on.
int TESScriptFunctions_Console_lambda_636aa026_operator_call(void* a_visitor, VisitedItem3f000** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArray3f000
{
	void*               unk00;       // 00
	VisitedItem3f000**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItem3f000** begin() { return empty() ? 0 : m_data; }
	VisitedItem3f000** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_636aa026(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArray3f000::BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_636aa026(void* functor)
{
	int result = 1;
	for (VisitedItem3f000*& item : *this) {
		result = TESScriptFunctions_Console_lambda_636aa026_operator_call(functor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ForEach_lambda_636aa026

// @f4 0x14053f070  bscore/BSTArray.h:712
int TESScriptFunctions_Console_lambda_f10b8861_operator_call(void* visitor, void* item);

struct ItemList
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_lambda_f10b8861(ItemList* list, void* visitor)
{
    void** it = list->begin();
    void** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = TESScriptFunctions_Console_lambda_f10b8861_operator_call(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x14053f0e0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_PrintPapyrusObjectsOnMagicEffectToConsole {
struct Item {
    unsigned char pad00[0x8c];
    uint16_t usCount;
};

class Target;

class IObjectHandlePolicy {
public:
    virtual void V00(); virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20();
    virtual void V28(); virtual void V30();
    virtual Target* Get(uint32_t auiType, Item* apItem);
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void V008();
    virtual void V010();
    virtual void V018();
    virtual void V020();
    virtual void V028();
    virtual void V030();
    virtual void V038();
    virtual void V040();
    virtual void V048();
    virtual void V050();
    virtual void V058();
    virtual void V060();
    virtual void V068();
    virtual void V070();
    virtual void V078();
    virtual void V080();
    virtual void V088();
    virtual void V090();
    virtual void V098();
    virtual void V0a0();
    virtual void V0a8();
    virtual void V0b0();
    virtual void V0b8();
    virtual void V0c0();
    virtual void V0c8();
    virtual void V0d0();
    virtual void V0d8();
    virtual void V0e0();
    virtual void V0e8();
    virtual void V0f0();
    virtual void V0f8();
    virtual void V100();
    virtual void V108();
    virtual void V110();
    virtual void V118();
    virtual void V120();
    virtual void V128();
    virtual void V130();
    virtual void V138();
    virtual void V140();
    virtual void V148();
    virtual void V150();
    virtual void V158();
    virtual void V160();
    virtual void V168();
    virtual void V170();
    virtual void V178();
    virtual void V180();
    virtual void V188();
    virtual void V190();
    virtual IObjectHandlePolicy* GetResolver();
};

struct PrintPapyrusObjectsOnMagicEffectToConsole {
    IVirtualMachine* pvm;
    void* sPapyrusVarAndScriptName;
};

struct ItemArray {
    Item** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0c;
    uint32_t uiSize;

    Item** begin() const
    {
        Item** pFirst = 0;
        if (uiSize)
            pFirst = pData;
        return pFirst;
    }
    Item** end() const
    {
        Item** pLast = 0;
        if (uiSize)
            pLast = pData + uiSize;
        return pLast;
    }
};

void PrintPapyrusValues_lambda_28a33824(Target* apTarget, PrintPapyrusObjectsOnMagicEffectToConsole* apContext, void* apData, Item*** apppItem);

// src: PC_PDB_2019 0x14053f0e0
int BSTArray_ForEach_PrintPapyrusObjectsOnMagicEffectToConsole(ItemArray* apArray, PrintPapyrusObjectsOnMagicEffectToConsole* functor)
{
    Item** pIter = apArray->begin();
    Item** pEnd = apArray->end();
    for (; pIter != pEnd; ++pIter) {
        Item* pItem = *pIter;
        if (pItem && pItem->usCount) {
            Item** pCurrent = pIter;
            Target* pTarget = functor->pvm->GetResolver()->Get(0xa3, *pIter);
            PrintPapyrusValues_lambda_28a33824(pTarget, functor, functor->sPapyrusVarAndScriptName, &pCurrent);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_PrintPapyrusObjectsOnMagicEffectToConsole

// @f4 0x14053f180  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_PrintPapyrusObjectsOnMagicEffectToConsole {
struct ActiveEffectList
{
    uint8_t unknown000[0x18];
    uint8_t ucIterating;
    void ForEach();
};

void BSTArray_ForEach_PrintPapyrusObjectsOnMagicEffectToConsole(ActiveEffectList* object);

void ActiveEffectList::ForEach()
{
    ++ucIterating;
    BSTArray_ForEach_PrintPapyrusObjectsOnMagicEffectToConsole(this);
    --ucIterating;
}
}   // namespace ns_ActiveEffectList_ForEach_PrintPapyrusObjectsOnMagicEffectToConsole

// @f4 0x14053f1b0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_PrintPapyrusObjectsOnMagicEffectToConsole {
struct Target
{
    uint8_t unknown000[0x18];
    uint8_t counter;
};

struct MagicTarget
{
    virtual void* unknown000() = 0;
    virtual void* AddTarget() = 0;
    virtual void* GetTargetStatsObject() = 0;
    virtual void* MagicTargetIsActor() = 0;
    virtual void* IsInvulnerable() = 0;
    virtual void* InvalidateCommandedActorEffect() = 0;
    virtual void* CanAddActiveEffect() = 0;
    virtual Target* GetActiveEffectList() = 0;
    void ForEachActiveEffect(void* context);
};

void BSTArray_ForEach_PrintPapyrusObjectsOnMagicEffectToConsole(Target* target, void* context);

void MagicTarget::ForEachActiveEffect(void* arFunc)
{
    Target* target = GetActiveEffectList();
    if (target != NULL)
    {
        ++target->counter;
        BSTArray_ForEach_PrintPapyrusObjectsOnMagicEffectToConsole(target, arFunc);
        --target->counter;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_PrintPapyrusObjectsOnMagicEffectToConsole

// @f4 0x14053f270  bsmain/BSPortalGraph.h:249
namespace ns_BSPortalGraph_ForEachAlwaysRenderChild_lambda_bd2d5454 {
class Element;

extern "C" void BSVisit_TraverseScenegraphAVObjects_lambda_509520d7(Element* element, void* object);

class BSPortalGraph
{
public:
    uint32_t BSPortalGraph_ForEachAlwaysRenderChild_lambda_bd2d5454(void* const& object);

    uint8_t unknown000[0x58];
    Element** m_kAlwaysRenderChildren_pBuffer;
    uint8_t unknown060[0x8];
    uint32_t m_kAlwaysRenderChildren_iSize;
};

uint32_t BSPortalGraph::BSPortalGraph_ForEachAlwaysRenderChild_lambda_bd2d5454(void* const& functor)
{
    Element** begin = m_kAlwaysRenderChildren_iSize == 0 ? 0 : m_kAlwaysRenderChildren_pBuffer;
    Element** end = m_kAlwaysRenderChildren_iSize == 0 ? 0 : m_kAlwaysRenderChildren_pBuffer + m_kAlwaysRenderChildren_iSize;
    for (Element** element = begin; element != end; ++element)
        BSVisit_TraverseScenegraphAVObjects_lambda_509520d7(*element, functor);
    return BSContainer::Continue;
}
}   // namespace ns_BSPortalGraph_ForEachAlwaysRenderChild_lambda_bd2d5454

// @f4 0x14053f2d0  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0b13e2fc {
class TESFileArray;

struct GridCellArray
{
    void* field_00;
    void* field_08;
    unsigned int iDimension;
};

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_lambda_0b13e2fc(TESObjectCELL* entry, void* target);

int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0b13e2fc(GridCellArray* grid, void** arFunctor, TESObjectCELL* apStartCell)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->iDimension && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->iDimension && ok == 1; ++y)
        {
            TESObjectCELL* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != entry)
                        continue;
                    apStartCell = 0;
                }
                ok = TESObjectCELL_ForEachReference_lambda_0b13e2fc(entry, *arFunctor);
            }
        }
    }
    return ok;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0b13e2fc

// @f4 0x14053f380  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_573b1479 {
class TESFileArray;

struct GridCellArray
{
    void* field_00;
    void* field_08;
    unsigned int iDimension;
};

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_lambda_573b1479(TESObjectCELL* entry, void* target);

int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_573b1479(GridCellArray* grid, void** arFunctor, TESObjectCELL* apStartCell)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->iDimension && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->iDimension && ok == 1; ++y)
        {
            TESObjectCELL* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != entry)
                        continue;
                    apStartCell = 0;
                }
                ok = TESObjectCELL_ForEachReference_lambda_573b1479(entry, *arFunctor);
            }
        }
    }
    return ok;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_573b1479

// @f4 0x14053f430  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_a5f6bec2 {
// GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_a5f6bec2: visits every attached cell of a square grid, row by row, until the visitor
// asks to stop. When a_start is given, cells before it are skipped. Returns the visitor's
// last answer, 1 meaning continue.

struct GridCell
{
    unsigned char pad00[0x44];
    unsigned char state;
};

struct GridCellArray
{
    unsigned char pad00[0x10];
    unsigned int iDimension;
};

GridCell** GridCellArray_Get(GridCellArray* a_grid, unsigned int a_x, unsigned int a_y);
int TESObjectCELL_ForEachReference_lambda_a5f6bec2(GridCell* a_cell, void* a_visitor);

int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_a5f6bec2(GridCellArray* a_grid, void** arFunctor, GridCell* apStartCell)
{
    int result = 1;
    for (unsigned int x = 0; x < a_grid->iDimension && result == 1; ++x) {
        for (unsigned int y = 0; y < a_grid->iDimension && result == 1; ++y) {
            GridCell* cell = *GridCellArray_Get(a_grid, x, y);
            if (cell && cell->state == 8) {
                if (apStartCell) {
                    if (apStartCell != cell) {
                        continue;
                    }
                    apStartCell = 0;
                }
                result = TESObjectCELL_ForEachReference_lambda_a5f6bec2(cell, *arFunctor);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_a5f6bec2

// @f4 0x14053f4e0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_bd9d31f8_lambda_b35bc4cc {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_bd9d31f8_lambda_b35bc4cc(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_bd9d31f8_lambda_b35bc4cc(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_bd9d31f8_lambda_b35bc4cc

// @f4 0x14053f5d0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_4015a807 {
struct Triple
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Request
{
    Request(void** ref, const Triple* t) throw()
        : firstRef(ref), a(t->a), b(t->b), c(t->c) {}
    void** firstRef;
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct Stack
{
    char pad00[0x20];
    uint32_t uiCount;             // 0x20
};

class TESBoundObject;
struct BGSInventoryItem
{
    TESBoundObject* first;                // 0x00
    Stack* spStackData;       // 0x08
};

struct ContainerObject
{
    uint32_t i_count;             // 0x00
    uint32_t pad04;
    TESBoundObject* first;                // 0x08
};

struct Visitor
{
    BGSInventoryItem* target;   // 0x00
    Triple* triple;   // 0x08
};

void BGSInventoryItem_ForEachStack_lambda_700a3085(BGSInventoryItem* target, const Request& request) throw();

struct TESContainer
{
    uint32_t TESContainer_ForEachContainerObject_lambda_4015a807(Visitor* visitor);

    void* pad00;
    ContainerObject** pContainerObjectsA;     // 0x08
    uint32_t uiNumContainerObjects;              // 0x10
};

uint32_t TESContainer::TESContainer_ForEachContainerObject_lambda_4015a807(Visitor* arFunc)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* entry = pContainerObjectsA[i];
        if (!entry)
            continue;
        uint32_t count = entry->i_count;
        BGSInventoryItem* target = arFunc->target;
        target->first = entry->first;
        Stack* node = target->spStackData;
        if (node)
            node->uiCount = count < 1 ? 1 : count;
        target = arFunc->target;
        Triple* triple = arFunc->triple;
        void* first = target->first;
        if (!first)
            continue;
        BGSInventoryItem_ForEachStack_lambda_700a3085(target, Request(&first, triple));
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_4015a807

// @f4 0x14053f6a0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_bbe79b56 {
void BGSInventoryItem_ForEachStack_lambda_37053430(__int64, __int64, int);

int TESContainer_ForEachContainerObject_lambda_bbe79b56(__int64 self, __int64 arFunc)
{
    struct { __int64 q[4]; } lframe;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    unsigned int v1019;
    __int64 v1020;
    __int64 v1021;
    int v_lh0;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    unsigned int v1039;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)(arFunc));
    v1009 = (__int64)((__int64)(self));
    v1010 = (unsigned int)(v1007);
    if ((unsigned int)*(int*)((char*)((__int64)(self)) + 16) > v1010) {
        v1011 = (unsigned int)(v1007 + (unsigned int)1);
        do {
            v1012 = (__int64)(*(__int64*)((char*)(v1009) + 8));
            v1013 = (unsigned int)(v1010);
            v1014 = (__int64)(*(__int64*)((char*)(v1012) + (v1013)*8));
            if (v1014 != (__int64)0) {
                v1015 = (unsigned int)(*(int*)((char*)(v1014)));
                v1016 = (__int64)(*(__int64*)((char*)(v1008)));
                v1017 = (__int64)(*(__int64*)((char*)(v1014) + 8));
                *(__int64*)((char*)(v1016)) = (__int64)(v1017);
                v1018 = (__int64)(*(__int64*)((char*)(v1016) + 8));
                if (v1018 != (__int64)0) {
                    v1019 = (unsigned int)((v1015 < v1011) ? v1011 : v1015);
                    *(int*)((char*)(v1018) + 32) = (int)(v1019);
                }
                v1020 = (__int64)(*(__int64*)((char*)(v1008) + 8));
                v1021 = (__int64)(*(__int64*)((char*)(v1008)));
                v_lh0 = (int)(v1007);
                v1022 = (__int64)(*(__int64*)((char*)(v1020)));
                v1023 = (__int64)(*(__int64*)((char*)(v1020) + 8));
                *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1021);
                *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1022);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1023);
                v1024 = (__int64)((__int64)&v_lh0);
                v1025 = (__int64)((__int64)&lframe);
                *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1024);
                BGSInventoryItem_ForEachStack_lambda_37053430((__int64)(v1021), (__int64)(v1025), (int)((int)(v1013)));
            }
            v1010 = (unsigned int)(v1010 + (unsigned int)1);
        } while (v1010 < (unsigned int)*(int*)((char*)(v1009) + 16));
        v1039 = (unsigned int)(v1011);
    } else {
        v1039 = (unsigned int)((int)1);
    }
    return (int)((int)(v1039));
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_bbe79b56

// @f4 0x14053f760  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_AddSpellFunctor {
struct SpellItem
{
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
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
    virtual void v050();
    virtual void v051();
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
    virtual void v078();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void v082();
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
    virtual void v094();
    virtual void v095();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual uint32_t GetType();
};

struct Bucket
{
    SpellItem** data;   // 0x00
    uint32_t capacity;         // 0x08
    uint32_t pad0C;
    uint32_t size;             // 0x10
    uint32_t pad14;

    SpellItem** begin() { return size == 0 ? 0 : data; }
    SpellItem** end() { return size == 0 ? 0 : data + size; }
};

struct TESDataHandler
{
    char pad[0x68];
    Bucket buckets[1];

    void TESDataHandler_ForEachFormOfType_AddSpellFunctor(int index, uint32_t* count);
};

struct Manager
{
    bool Actor_AddSpell(SpellItem* obj);
};
extern Manager* pPlayer_2;

void TESDataHandler::TESDataHandler_ForEachFormOfType_AddSpellFunctor(int aeType, uint32_t* arFunc)
{
    Bucket& bucket = buckets[aeType];
    SpellItem** it = bucket.begin();
    SpellItem** last = bucket.end();
    for (; it != last; ++it)
    {
        SpellItem* obj = *it;
        if (obj)
        {
            uint32_t type = obj->GetType();
            if ((type & 0xfffffffc) == 0 && type != 1)
            {
                if (pPlayer_2->Actor_AddSpell(obj))
                    ++*arFunc;
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_AddSpellFunctor

// @f4 0x14053f800  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_ShowGlobalHelp {
// src: PC_PDB_2019 declaration of ForEachFormOfType.

class TESFile;
class TESObjectList;
struct BGSHotloadCompletedEvent;


// src: reasoned names for the global's editor ID storage and numeric value.
class TESGlobal : public TESForm
{
public:
    struct EditorID
    {
        const char* text;
        uint16_t length;
        uint16_t capacity;
    };

    EditorID editorID;
    float value;
};

// src: PC_PDB_2019 callee and singleton.
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
const char* BSstristr(const char* text, const char* search); // src: PC_PDB_2019 callee.

// src: modding community (array layout).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase
{
public:
    // src: reasoned name for traversal over the contiguous array.
    class const_iterator
    {
    public:
        explicit const_iterator(const T* current = nullptr) : current(current) {}

        const T& operator*() const { return *current; }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const_iterator& operator++()
        {
            ++current;
            return *this;
        }

    private:
        const T* current;
    };

    const_iterator begin() const
    {
        const T* first = nullptr;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last = nullptr;
        if (size)
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }
};

// src: modding community (event source layout).




template <class Traits>
struct BSTSingletonSDMBase : Traits
{
};


// src: PC_PDB_2019 class layout.
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>
{
public:
    template <class Function>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Function& arFunc);

private:
    // The singleton base has a distinct address after the event source.
    BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> singleton;
    TESObjectList* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

namespace
{
    // src: PC_PDB_2019 (functor name), reasoned name for the search filter.
    struct ShowGlobalHelp
    {
        const char* filter;

        void operator()(TESForm* form) const
        {
            TESGlobal* global = static_cast<TESGlobal*>(form);
            if (global && filter && BSstristr(global->GetFormEditorID(), filter))
            {
                ConsoleLog* console = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                console->PrintLine("%s = %0.2f", global->GetFormEditorID(), global->value);
            }
        }
    };
}

// src: PC_PDB_2019 0x14053f800
template <>
void TESDataHandler::ForEachFormOfType<ShowGlobalHelp>(ENUM_FORM_ID aeType, ShowGlobalHelp& arFunc)
{
    for (TESForm* form : pFormArrayA[aeType])
        arFunc(form);
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_ShowGlobalHelp

// @f4 0x14053f8e0  shared/tesforms/gameplay/BGSListForm.h:130
namespace ns_BGSListForm_ForEachIDAndItemInList_lambda_b95d244f {
// src: PC_PDB_2019 0x14053f8e0
class TESForm;
struct ConsoleLog;

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

class TESForm {
public:
    void** vtable;
    unsigned char reserved[0xc];
    unsigned int formID;
    static TESForm* GetFormByNumericID(unsigned int id);
};

struct ConsoleLog {
    void PrintLine(const char* format, ...);
};

int FormatTextBuffer(char* buffer, size_t size, const char* text, ...);

int TESScriptFunctions_Console_lambda_b95d244f_operator_call(void* functor, unsigned int id, TESForm* form);

struct FormList {
    TESForm** data;
    unsigned __int64 reserved;
    unsigned int count;
};

struct TempFormList {
    unsigned int* data;
    unsigned __int64 reserved;
    unsigned int count;
};

struct lambda_b95d244fdf0a456e475bd4fd742e1768 {};

struct BGSListForm {
    unsigned char reserved[0x20];
    FormList ArrayOfForms;
    TempFormList* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;

    template <class Func>
    void ForEachIDAndItemInList(const Func& arFunc) const;
};

// src: PC_PDB_2019 0x14053f8e0
template <class Func>
void BGSListForm::ForEachIDAndItemInList(const Func& arFunc) const {
    int keepGoing = 1;
    for (unsigned int i = 0; i < ArrayOfForms.count && keepGoing == 1; ++i) {
        TESForm* form = ArrayOfForms.data[i];
        keepGoing = TESScriptFunctions_Console_lambda_b95d244f_operator_call(const_cast<void*>(static_cast<const void*>(&arFunc)), form ? form->formID : 0, form);
    }
    if (pScriptAddedTempFormA && keepGoing == 1) {
        for (unsigned int j = 0; j < pScriptAddedTempFormA->count; ++j) {
            const unsigned int id = pScriptAddedTempFormA->data[j];
            TESForm* form = TESForm::GetFormByNumericID(id);
            char name[260];
            memset(name, 0, sizeof(name));
            if (form) {
                typedef void (__fastcall* GetNameFn)(TESForm*, char*, size_t);
                ((GetNameFn)form->vtable[0x1a])(form, name, sizeof(name));
            } else {
                FormatTextBuffer(name, sizeof(name), "<UNKNOWN TEMP FORM>");
            }
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("-(%08X) : %s", id, name);
        }
    }
}

template void BGSListForm::ForEachIDAndItemInList<lambda_b95d244fdf0a456e475bd4fd742e1768>(
    const lambda_b95d244fdf0a456e475bd4fd742e1768&) const;
}   // namespace ns_BGSListForm_ForEachIDAndItemInList_lambda_b95d244f

// @f4 0x14053fa00  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BSFaceGenModelMap {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}


int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);   // 0x1400431d0


// The face model an entry holds (only the index the dump prints is named).
struct FaceGenModelData
{
    void* pVTable;           // 0x00
    unsigned int uiIndex;    // 0x08
};

// src: PC_PDB_2019 (BSFaceGenModelMap::Entry); only the field this function reads is named
class BSFaceGenModelMap
{
public:
    class Entry
    {
    public:
        void* pVTable;                  // 0x00
        unsigned int uiRefCount;        // 0x08
        FaceGenModelData* pModelData;   // 0x10
    };
};

extern const char str_3u_s[];   // the dump's line format (index, model name)

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 0x00
    Value value;                    // 0x08
    BSTScatterTableEntry* pNext;    // 0x10 (null for an empty slot)
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }

    Iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pEntries)
        {
            pEntry = pEntries;
            pEnd = pEntries + uiCapacity;
            pEntry = GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end() const
    {
        Entry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

protected:
    // Calls the functor on every key and value until it says stop.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            eResult = aFunctor(curr->key, curr->value);
            ++curr;
        }
    }

public:
    unsigned int uiPad00;     // 0x00
    unsigned int uiCapacity;  // 0x04
    unsigned int uiFree;      // 0x08
    unsigned int uiGood;      // 0x0c
    Entry* pSentinel;         // 0x10
    void* pAllocatorPad;      // 0x18
    Entry* pEntries;          // 0x20
};

typedef NiPointer<BSFaceGenModelMap::Entry> FaceGenEntryPtr;
typedef BSTScatterTableTraits<BSFixedString, FaceGenEntryPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, FaceGenEntryPtr, BSTScatterTableDefaultKVStorage> >, 8>
    FaceGenModelTraits;

namespace
{
// Writes one line per cached face model (its index and name) to the dump stream.
// src: PC_PDB_2019 (`anonymous namespace'::OutputFaceGenModelsToFile: a 0x208-byte line buffer, then the stream)
struct OutputFaceGenModelsToFile
{
    BSContainer::ForEachResult operator()(const BSFixedString& akName, const FaceGenEntryPtr& aspEntry)
    {
        BSContainer::ForEachResult eResult = BSContainer::kStop;
        if (pStream)
        {
            if (aspEntry)
            {
                const char* pName = akName.QString();
                FormatTextBuffer(cBuffer, sizeof(cBuffer), str_3u_s, aspEntry->pModelData->uiIndex - 1, pName);
                pStream->PutS(cBuffer);
            }
            eResult = BSContainer::kContinue;
        }
        return eResult;
    }

    char cBuffer[0x208];        // 0x000
    NiBinaryStream* pStream;    // 0x208
};
}

// src: PC_PDB_2019 0x14053fa00
template void BSTScatterTableBase<FaceGenModelTraits>::ForEachImpl<OutputFaceGenModelsToFile>(OutputFaceGenModelsToFile& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSFaceGenModelMap

// @f4 0x14053faf0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1dc2a7e0 {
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



// The console's log.  src: modding community (Buffout 4 PDB, name)
class ConsoleLog {
public:
    // ConsoleLog::PrintLine  // src: modding community (Buffout 4 PDB)
    void PrintLine(const char* format, ...);
};

// The ConsoleLog singleton.  src: reasoned
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

// A hash table: ids to names.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class NameTable {
public:
    struct Entry {
        uint64_t key;
        BSFixedString value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_1dc2a7e0a2806cf93e72566535ff9082_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_1dc2a7e0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1dc2a7e0a2806cf93e72566535ff9082_: prints each id with its name to the console (its type has no name in C++).
struct PrintNames {
    BSContainer::ForEachResult operator()(uint64_t& key, BSFixedString& name)
    {
        uint64_t id = key;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("%08X%08X - '%s'", uint32_t(id >> 32), uint32_t(id), name.QString());
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void NameTable::BSTScatterTableBase_ForEachImpl_lambda_1dc2a7e0<PrintNames>(PrintNames& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1dc2a7e0

// @f4 0x14053fbb0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_ShowQuestTargetsFunctor {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int ShowQuestTargetsFunctor_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_ShowQuestTargetsFunctor(Table* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = ShowQuestTargetsFunctor_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ShowQuestTargetsFunctor

// @f4 0x14053fce0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_bef55f28 {
struct Actor;
struct ItemVisitor;
struct InventoryList;
struct InventoryObject;
struct VisitContext;


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bef55f28(InventoryList* list, ItemVisitor* visitor);

struct ReadAccess
{
    BSReadWriteLock* lock;

    explicit ReadAccess(BSReadWriteLock* source) : lock(source)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    void Release()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct BGSInventoryList
{
    std::aligned_storage<0x58, 8>::type ownerState;
    std::aligned_storage<0x20, 8>::type list;
    BSReadWriteLock RWLock;
};

struct Actor
{
    std::aligned_storage<0xf8, 8>::type referenceState;
    BGSInventoryList* inventory;

    void TESObjectREFR_ForEachInventoryItem_lambda_bef55f28(ItemVisitor* visitor, bool loadedOnly);
};

struct DeferredVisitor
{
    VisitContext* context;
    ItemVisitor* visitor;
};

InventoryObject* TESObjectREFR_HasContainer(Actor* actor);
VisitContext* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_bbe79b56(InventoryObject* inventory, const DeferredVisitor& visitor);

void Actor::TESObjectREFR_ForEachInventoryItem_lambda_bef55f28(ItemVisitor* arFunctor, bool abSkipIfOriginalContainer)
{
    BGSInventoryList* current = inventory;
    if (current)
    {
        ReadAccess access(&current->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bef55f28(reinterpret_cast<InventoryList*>(&current->list), arFunctor);
        return access.Release();
    }

    if (!abSkipIfOriginalContainer)
    {
        InventoryObject* deferred = TESObjectREFR_HasContainer(this);
        if (deferred)
        {
            DeferredVisitor visit = { BGSInventoryItem_GetScratchItem(), arFunctor };
            TESContainer_ForEachContainerObject_lambda_bbe79b56(deferred, visit);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_bef55f28

// @f4 0x14053fd70  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_0b13e2fc {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell


struct ForEachReferenceFunc {
    void* pLambda;
};

struct TES {
    char pad[0x18];
    GridCellArray* pGridCellA;
    int ForEachLoadedCell(ForEachReferenceFunc& arFunc);
};

extern "C" void* tes_2;
extern "C" int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0b13e2fc(void* apGrid, ForEachReferenceFunc& arFunc);
extern "C" TESObjectCELL* TES_GetSkyCell(const TES* apTES);
extern "C" int TESObjectCELL_ForEachReference_lambda_0b13e2fc(TESObjectCELL* apCell, ForEachReferenceFunc aFunc);

int TES::ForEachLoadedCell(ForEachReferenceFunc& arFunc) {
    int iResult;
    TESObjectCELL* pInterior = *(TESObjectCELL**)((char*)tes_2 + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_lambda_0b13e2fc(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0b13e2fc(pGridCellA, arFunc);
        if (iResult == 1) {
            TESObjectCELL* pSky = TES_GetSkyCell(this);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_lambda_0b13e2fc(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_0b13e2fc

// @f4 0x14053fe00  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_573b1479 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell


struct ForEachReferenceFunc {
    void* pLambda;
};

struct TES {
    char pad[0x18];
    GridCellArray* pGridCellA;
    int ForEachLoadedCell(ForEachReferenceFunc& arFunc);
};

extern "C" void* tes_2;
extern "C" int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_573b1479(void* apGrid, ForEachReferenceFunc& arFunc);
extern "C" TESObjectCELL* TES_GetSkyCell(const TES* apTES);
extern "C" int TESObjectCELL_ForEachReference_lambda_573b1479(TESObjectCELL* apCell, ForEachReferenceFunc aFunc);

int TES::ForEachLoadedCell(ForEachReferenceFunc& arFunc) {
    int iResult;
    TESObjectCELL* pInterior = *(TESObjectCELL**)((char*)tes_2 + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_lambda_573b1479(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_573b1479(pGridCellA, arFunc);
        if (iResult == 1) {
            TESObjectCELL* pSky = TES_GetSkyCell(this);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_lambda_573b1479(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_573b1479

// @f4 0x14053fe90  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_a5f6bec2 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell


struct ForEachReferenceFunc {
    void* pLambda;
};

struct TES {
    char pad[0x18];
    GridCellArray* pGridCellA;
    int ForEachLoadedCell(ForEachReferenceFunc& arFunc);
};

extern "C" void* tes_2;
extern "C" int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_a5f6bec2(void* apGrid, ForEachReferenceFunc& arFunc);
extern "C" TESObjectCELL* TES_GetSkyCell(const TES* apTES);
extern "C" int TESObjectCELL_ForEachReference_lambda_a5f6bec2(TESObjectCELL* apCell, ForEachReferenceFunc aFunc);

int TES::ForEachLoadedCell(ForEachReferenceFunc& arFunc) {
    int iResult;
    TESObjectCELL* pInterior = *(TESObjectCELL**)((char*)tes_2 + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_lambda_a5f6bec2(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_a5f6bec2(pGridCellA, arFunc);
        if (iResult == 1) {
            TESObjectCELL* pSky = TES_GetSkyCell(this);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_lambda_a5f6bec2(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_a5f6bec2

// @f4 0x14053ff20  shared/fileio/TES.h:728
namespace ns_TES_ForEachLoadedReference_lambda_0b13e2fc {
struct GridDistantArray;
struct NiDirectionalLight;
class lambda_0b13e2fc870e20977d913b718b1b5503;
typedef lambda_0b13e2fc870e20977d913b718b1b5503 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0b13e2fc(const ForEachReferenceFunc<LoadedRefFunc>& func);
};


class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_lambda_0b13e2fc(const lambda_0b13e2fc870e20977d913b718b1b5503& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x14053ff20
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0b13e2fc(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_lambda_0b13e2fc(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_lambda_0b13e2fc(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_lambda_0b13e2fc

// @f4 0x14053ffb0  shared/fileio/TES.h:728
namespace ns_TES_ForEachLoadedReference_lambda_573b1479 {
struct GridDistantArray;
struct NiDirectionalLight;
class lambda_573b147980e6b4fe02499c59704fb00a;
typedef lambda_573b147980e6b4fe02499c59704fb00a LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_573b1479(const ForEachReferenceFunc<LoadedRefFunc>& func);
};


class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_lambda_573b1479(const lambda_573b147980e6b4fe02499c59704fb00a& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x14053ffb0
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_573b1479(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_lambda_573b1479(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_lambda_573b1479(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_lambda_573b1479

// @f4 0x140540040  shared/fileio/TES.h:728
namespace ns_TES_ForEachLoadedReference_lambda_a5f6bec2 {
struct GridDistantArray;
struct NiDirectionalLight;
class lambda_a5f6bec27ce70096ed4d6e4ff5d588cb;
typedef lambda_a5f6bec27ce70096ed4d6e4ff5d588cb LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult ForEachAttachedCell(const ForEachReferenceFunc<LoadedRefFunc>& func);
};


class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult ForEachReference(const lambda_a5f6bec27ce70096ed4d6e4ff5d588cb& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x140540040
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->ForEachAttachedCell(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->ForEachReference(arFunc);
    }
    goto done;

visitInterior:
    result = interior->ForEachReference(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_lambda_a5f6bec2

// @f4 0x1405400d0  shared/tesforms/character/TESQuest.h:1129
namespace ns_TESQuest_ForEachObjective_lambda_6a8ffa4d {
struct BGSQuestObjective;

enum QUEST_OBJECTIVE_STATE : int;

struct BGSQuestObjectiveArray {
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator {
        BGSQuestObjective** current;
        Iterator(BGSQuestObjective** at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        BGSQuestObjective* operator*() const { return *current; }
    };

    Iterator begin() const
    {
        return Iterator(itemCount.size == 0 ? 0 : static_cast<BGSQuestObjective**>(items.data));
    }
    Iterator end() const
    {
        return Iterator(itemCount.size == 0 ? 0 : static_cast<BGSQuestObjective**>(items.data) + itemCount.size);
    }
};

struct TESQuest {
    uint8_t pad00[0x118];
    BGSQuestObjectiveArray m_listObjectives;
};

struct lambda_6a8ffa4d74489b61d42f742f3337dc81 {
};

extern "C" void BGSQuestObjective_SetState(BGSQuestObjective* objective, QUEST_OBJECTIVE_STATE state);

// src: PC_PDB_2019 0x1405400d0
void TESQuest_ForEachObjective_lambda_6a8ffa4d(const TESQuest* quest, const lambda_6a8ffa4d74489b61d42f742f3337dc81& arFunctor)
{
    for (BGSQuestObjectiveArray::Iterator it = quest->m_listObjectives.begin(), end = quest->m_listObjectives.end(); it != end; ++it) {
        BGSQuestObjective* objective = *it;
        BGSQuestObjective_SetState(objective, static_cast<QUEST_OBJECTIVE_STATE>(1));
        BGSQuestObjective_SetState(objective, static_cast<QUEST_OBJECTIVE_STATE>(3));
    }
}
}   // namespace ns_TESQuest_ForEachObjective_lambda_6a8ffa4d

// @f4 0x1405401b0  game/ai/PlayerCharacter.h:772
namespace ns_PlayerCharacter_ForEachQuestTarget_ShowQuestTargetsFunctor {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class TableVisitor;

// src: reasoned name. A table walked under the manager's spin lock.
class GuardedTable {
public:
    // Visits each entry. The game keeps no unwind state across this call, so it is declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_ShowQuestTargetsFunctor(TableVisitor& visitor) throw();
};

// src: reasoned name. A manager with a spin lock at +0x630 that guards the table at +0x7f8.
class PlayerCharacter {
public:
    void PlayerCharacter_ForEachQuestTarget_ShowQuestTargetsFunctor(TableVisitor& visitor);

    char unk000[0x630];
    BSSpinLock lock;  // 630
    char unk638[0x7f8 - 0x638];
    GuardedTable table;  // 7f8
};

// Visits the table while holding the spin lock.
void PlayerCharacter::PlayerCharacter_ForEachQuestTarget_ShowQuestTargetsFunctor(TableVisitor& arFunc)
{
    BSAutoSpinLock locker(&lock);
    table.BSTScatterTableBase_ForEachImpl_ShowQuestTargetsFunctor(arFunc);
}
}   // namespace ns_PlayerCharacter_ForEachQuestTarget_ShowQuestTargetsFunctor

// @f4 0x140540230  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_lambda_0b13e2fc {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

class ReverseItem;

// src: reasoned name. A visitor called with each item, newest first; it returns 1 to go on. The game keeps no
// unwind state across the call, so it is declared as not throwing.
class ReverseVisitor {
public:
    uint32_t TESScriptFunctions_Console_lambda_0b13e2fc_operator_call(ReverseItem* item) throw();
};

// src: reasoned name. An owner with an item array at +0x70 (count at +0x80) guarded by the spin lock at +0xc0.
class TESObjectCELL {
public:
    uint32_t TESObjectCELL_ForEachReference_lambda_0b13e2fc(ReverseVisitor& visitor);

    char unk00[0x70];
    ReverseItem** ReferencesA_pBuffer;  // 70
    uint32_t ReferencesA_iAllocSize;    // 78
    uint32_t pad7c;       // 7c
    uint32_t ReferencesA_iSize;       // 80
    char unk84[0xc0 - 0x84];
    BSSpinLock lock;  // c0
};

// Visits the items from the last to the first while holding the spin lock, until the visitor asks to stop;
// returns the visitor's last answer (1 when every item was visited).
uint32_t TESObjectCELL::TESObjectCELL_ForEachReference_lambda_0b13e2fc(ReverseVisitor& aFunc)
{
    BSAutoSpinLock locker(&lock);
    uint32_t result = 1;
    for (int64_t i = static_cast<int32_t>(ReferencesA_iSize - 1); i >= 0 && result == 1; --i) {
        ReverseItem* item = ReferencesA_pBuffer[i];
        result = aFunc.TESScriptFunctions_Console_lambda_0b13e2fc_operator_call(item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_0b13e2fc

// @f4 0x1405404a0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_37053430 {
namespace BSContainer {
    enum ForEachResult : uint32_t { kContinue = 1 };
}

struct TESBoundObject;

struct ExtraDataList {
    uint32_t refCount;
};

struct SmartPtr {
    ExtraDataList* ptr;
};

struct Stack {
    void* pad00;
    void* pad08;
    Stack* next;
    ExtraDataList* extra;
    uint32_t count;
    uint8_t flags;
};

struct Item {
    void* pObject;
    Stack* spStackData;
};

struct Lambda {
    TESObjectREFR** refr;
    TESBoundObject** object;
    Actor** actor;
    uint32_t* count;
};

struct TBO_InstanceData {
    virtual void Release(uint32_t flags) = 0;
    volatile long refCount;
};

struct Instance {
    void* form;
    TBO_InstanceData* extra;
};

extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;

    void TESObjectREFR_AddInventoryItem(TESObjectREFR*, TESBoundObject*, SmartPtr*, uint32_t, TESBoundObject*, const INSTANCE_FILTER*, const TESBoundObject*);
    void BGSObjectInstance_ctor_TESForm(Instance*, TESForm*, TBO_InstanceData*);
    bool ActorEquipManager_EquipObject(void*, Actor*, const Instance&, uint32_t, uint32_t, const BGSEquipSlot*, bool, bool, bool, bool, bool);
    void ExtraDataList_dtor(ExtraDataList*);
    void MemoryManager_UpdateInitState(char*, int*);
    void MemoryManager_Deallocate(char*, void*, bool);
}

struct lambda_370534308edc92bbeaeaa17d993f7d04 {
    TESObjectREFR** refr;
    TESBoundObject** object;
    Actor** actor;
    uint32_t* count;
};

struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;

    // src: PC_PDB_2019 0x1405404a0
    BSContainer::ForEachResult ForEachStack(const lambda_370534308edc92bbeaeaa17d993f7d04& arFunctor) const;
};

static inline bool HasStack(const Stack* p) { if (p) return true; return false; }

BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const lambda_370534308edc92bbeaeaa17d993f7d04& arFunctor) const
{
    Stack* stack = spStackData;
    ExtraDataList* held = 0;
    while (HasStack(stack)) {
        ExtraDataList* extra = stack->extra;
        held = 0;
        if (extra != 0) {
            _InterlockedIncrement(reinterpret_cast<long*>(&extra->refCount));
            held = extra;
        }
        uint32_t count = stack->count;
        SmartPtr sp;
        sp.ptr = held;
        if (held != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
        TESObjectREFR_AddInventoryItem(*arFunctor.refr, *arFunctor.object, &sp, count, 0, 0, 0);
        if ((stack->flags & 7) != 0 && *arFunctor.actor != 0) {
            Instance inst;
            BGSObjectInstance_ctor_TESForm(&inst, (TESForm*)*arFunctor.object, 0);
            ActorEquipManager_EquipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, *arFunctor.actor, inst, *arFunctor.count, 1, 0, false, false, true, false, false);
            TBO_InstanceData* pExtra = inst.extra;
            if (pExtra != 0 && _InterlockedDecrement(&pExtra->refCount) == 0)
                pExtra->Release(1);
        }
        ++*arFunctor.count;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            ExtraDataList_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
        stack = stack->next;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_37053430

// @f4 0x140540840  shared/tesforms/character/TESQuest.h:1125
namespace ns_TESQuest_ForEachStage_lambda_d9673309 {
class ListedObject;
class ObjectTarget;

// src: reasoned name. An object kept in the list; 0x1405f90b0 applies the target to it.
class ListedObject {
public:
    void TESQuestStage_SetDone(ObjectTarget* target, bool flag);
};

// A BSTArray of object pointers.
class ListedObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ListedObject** Items() const { return static_cast<ListedObject**>(data); }
};

// src: reasoned name. An owner with an object list at +0x100.
class TESQuest {
public:
    void TESQuest_ForEachStage_lambda_d9673309(ObjectTarget* const& target);

    char unk000[0x100];
    ListedObjectArray objects;  // 100
};

// Applies the target to every listed object, with the flag set.
void TESQuest::TESQuest_ForEachStage_lambda_d9673309(ObjectTarget* const& arFunctor)
{
    ListedObject** it = objects.size == 0 ? 0 : objects.Items();
    ListedObject** end = objects.size == 0 ? 0 : objects.Items() + objects.size;
    for (; it != end; ++it) {
        (*it)->TESQuestStage_SetDone(arFunctor, true);
    }
}
}   // namespace ns_TESQuest_ForEachStage_lambda_d9673309

// @f4 0x1405408c0  bsscript/BSScriptObjectTypeInfo.h:546
namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_lambda_388d309d {
// src: PC_PDB_2019 0x1405408c0 (script variable name collector and array types)

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue }; // src: reasoned traversal results
}

namespace BSScript {

// src: RTTI and reasoned reference-counted base layout
class IComplexType {
public:
    virtual ~IComplexType();

private:
    uint32_t refCount;
};

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentFirst, kNoParents, kParentLast }; // src: reasoned traversal orders

    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct VariableNameCollector {
        BSTArray<BSFixedString, BSScrapArrayAllocator>* names;

        BSContainer::ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            names->Add(variable.name);
            return BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult ForEachVariable(VariableNameCollector& arFunctor,
                                               ParentTraversalOrder aeTraverseParents) const;

private:
    size_t ReadVariableUserFlags(BSBitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    // src: PC_PDB_2019 0x1405408c0
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1405408c0
BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(VariableNameCollector& arFunctor,
                                                          ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentFirst && pParentTypeInfo) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentFirst);
        }

        const uint32_t variableCount = uiVariableCount;
        const BSFixedString* userFlags = static_cast<const BSFixedString*>(pData);
        const VariableInfo* variable = reinterpret_cast<const VariableInfo*>(userFlags + uiUserFlagCount);
        const VariableInfo* end = variable + variableCount;
        BSBitReader flagReader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        for (; variable != end && result == BSContainer::kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0) {
                flags = ReadVariableUserFlags(flagReader, flagCount);
            }
            result = arFunctor(*variable, flags);
        }

        if (aeTraverseParents == kParentLast && pParentTypeInfo && result == BSContainer::kContinue) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentLast);
        }
    }
    return result;
}

}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_lambda_388d309d

// @f4 0x1405409e0  bsscript/BSScriptObjectTypeInfo.h:546
namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_lambda_cf608e62 {
// src: PC_PDB_2019 0x1405408c0 (script variable name collector and array types)

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue }; // src: reasoned traversal results
}

namespace BSScript {

// src: RTTI and reasoned reference-counted base layout
class IComplexType {
public:
    virtual ~IComplexType();

private:
    uint32_t refCount;
};

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentFirst, kNoParents, kParentLast }; // src: reasoned traversal orders

    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct VariableNameCollector {
        BSTArray<BSFixedString, BSScrapArrayAllocator>* names;

        BSContainer::ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            names->Add(variable.name);
            return BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult ForEachVariable(VariableNameCollector& arFunctor,
                                               ParentTraversalOrder aeTraverseParents) const;

private:
    size_t ReadVariableUserFlags(BSBitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    // src: PC_PDB_2019 0x1405408c0
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1405408c0
BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(VariableNameCollector& arFunctor,
                                                          ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentFirst && pParentTypeInfo) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentFirst);
        }

        const uint32_t variableCount = uiVariableCount;
        const BSFixedString* userFlags = static_cast<const BSFixedString*>(pData);
        const VariableInfo* variable = reinterpret_cast<const VariableInfo*>(userFlags + uiUserFlagCount);
        const VariableInfo* end = variable + variableCount;
        BSBitReader flagReader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        for (; variable != end && result == BSContainer::kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0) {
                flags = ReadVariableUserFlags(flagReader, flagCount);
            }
            result = arFunctor(*variable, flags);
        }

        if (aeTraverseParents == kParentLast && pParentTypeInfo && result == BSContainer::kContinue) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentLast);
        }
    }
    return result;
}

}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_lambda_cf608e62

// @f4 0x140540b00  bsscript/BSScriptObjectTypeInfo.h:546
namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_lambda_e89ee0c7 {
// src: PC_PDB_2019 0x1405408c0 (script variable name collector and array types)

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue }; // src: reasoned traversal results
}

namespace BSScript {

// src: RTTI and reasoned reference-counted base layout
class IComplexType {
public:
    virtual ~IComplexType();

private:
    uint32_t refCount;
};

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentFirst, kNoParents, kParentLast }; // src: reasoned traversal orders

    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct VariableNameCollector {
        BSTArray<BSFixedString, BSScrapArrayAllocator>* names;

        BSContainer::ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            names->Add(variable.name);
            return BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult ForEachVariable(VariableNameCollector& arFunctor,
                                               ParentTraversalOrder aeTraverseParents) const;

private:
    size_t ReadVariableUserFlags(BSBitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    // src: PC_PDB_2019 0x1405408c0
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1405408c0
BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(VariableNameCollector& arFunctor,
                                                          ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentFirst && pParentTypeInfo) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentFirst);
        }

        const uint32_t variableCount = uiVariableCount;
        const BSFixedString* userFlags = static_cast<const BSFixedString*>(pData);
        const VariableInfo* variable = reinterpret_cast<const VariableInfo*>(userFlags + uiUserFlagCount);
        const VariableInfo* end = variable + variableCount;
        BSBitReader flagReader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        for (; variable != end && result == BSContainer::kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0) {
                flags = ReadVariableUserFlags(flagReader, flagCount);
            }
            result = arFunctor(*variable, flags);
        }

        if (aeTraverseParents == kParentLast && pParentTypeInfo && result == BSContainer::kContinue) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentLast);
        }
    }
    return result;
}

}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_lambda_e89ee0c7

// @f4 0x140540c20  bsscript/BSScriptObjectTypeInfo.h:546
namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_lambda_a65754cf {
// src: PC_PDB_2019 0x1405408c0 (script variable name collector and array types)

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue }; // src: reasoned traversal results
}

namespace BSScript {

// src: RTTI and reasoned reference-counted base layout
class IComplexType {
public:
    virtual ~IComplexType();

private:
    uint32_t refCount;
};

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentFirst, kNoParents, kParentLast }; // src: reasoned traversal orders

    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct VariableNameCollector {
        BSTArray<BSFixedString, BSScrapArrayAllocator>* names;

        BSContainer::ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            names->Add(variable.name);
            return BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult ForEachVariable(VariableNameCollector& arFunctor,
                                               ParentTraversalOrder aeTraverseParents) const;

private:
    size_t ReadVariableUserFlags(BSBitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    // src: PC_PDB_2019 0x1405408c0
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1405408c0
BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(VariableNameCollector& arFunctor,
                                                          ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentFirst && pParentTypeInfo) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentFirst);
        }

        const uint32_t variableCount = uiVariableCount;
        const BSFixedString* userFlags = static_cast<const BSFixedString*>(pData);
        const VariableInfo* variable = reinterpret_cast<const VariableInfo*>(userFlags + uiUserFlagCount);
        const VariableInfo* end = variable + variableCount;
        BSBitReader flagReader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        for (; variable != end && result == BSContainer::kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0) {
                flags = ReadVariableUserFlags(flagReader, flagCount);
            }
            result = arFunctor(*variable, flags);
        }

        if (aeTraverseParents == kParentLast && pParentTypeInfo && result == BSContainer::kContinue) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentLast);
        }
    }
    return result;
}

}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_lambda_a65754cf

// @f4 0x140540d40  bsscript/BSScriptObjectTypeInfo.h:546
namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_lambda_2fa34c86 {
// src: PC_PDB_2019 0x1405408c0 (script variable name collector and array types)

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& value);
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue }; // src: reasoned traversal results
}

namespace BSScript {

// src: RTTI and reasoned reference-counted base layout
class IComplexType {
public:
    virtual ~IComplexType();

private:
    uint32_t refCount;
};

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentFirst, kNoParents, kParentLast }; // src: reasoned traversal orders

    struct VariableInfo {
        BSFixedString name;
        uint64_t type;
        uint32_t index;
    };

    struct VariableNameCollector {
        BSTArray<BSFixedString, BSScrapArrayAllocator>* names;

        BSContainer::ForEachResult operator()(const VariableInfo& variable, size_t) const
        {
            names->Add(variable.name);
            return BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult ForEachVariable(VariableNameCollector& arFunctor,
                                               ParentTraversalOrder aeTraverseParents) const;

private:
    size_t ReadVariableUserFlags(BSBitReader& reader, unsigned int requestedWidth) const
    {
        const size_t wordIndex = reader.consumed / 64;
        const size_t oldOffset = reader.bitOffset;
        uint64_t bits = reader.words[wordIndex] >> oldOffset;
        size_t nextOffset = oldOffset;
        if (requestedWidth < 32) {
            const size_t count = uiVariableUserFlagCount;
            nextOffset += count;
            reader.consumed += count;
        } else {
            nextOffset += 32;
            reader.consumed += 32;
        }
        if (nextOffset > 64) {
            bits |= reader.words[wordIndex + 1] << (64 - oldOffset);
        }
        reader.bitOffset = nextOffset % 64;
        return requestedWidth < 32 ? static_cast<uint32_t>(bits) & ((1u << requestedWidth) - 1) : static_cast<uint32_t>(bits);
    }

    // src: PC_PDB_2019 0x1405408c0
    BSFixedString sName;
    const ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    struct {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase array;
    } kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1405408c0
BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(VariableNameCollector& arFunctor,
                                                          ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentFirst && pParentTypeInfo) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentFirst);
        }

        const uint32_t variableCount = uiVariableCount;
        const BSFixedString* userFlags = static_cast<const BSFixedString*>(pData);
        const VariableInfo* variable = reinterpret_cast<const VariableInfo*>(userFlags + uiUserFlagCount);
        const VariableInfo* end = variable + variableCount;
        BSBitReader flagReader = {reinterpret_cast<const uint64_t*>(end), 0, 0};
        for (; variable != end && result == BSContainer::kContinue; ++variable) {
            const unsigned int flagCount = uiVariableUserFlagCount;
            size_t flags = 0;
            if (flagCount > 0) {
                flags = ReadVariableUserFlags(flagReader, flagCount);
            }
            result = arFunctor(*variable, flags);
        }

        if (aeTraverseParents == kParentLast && pParentTypeInfo && result == BSContainer::kContinue) {
            result = pParentTypeInfo->ForEachVariable(arFunctor, kParentLast);
        }
    }
    return result;
}

}
}   // namespace ns_BSScript_ObjectTypeInfo_ForEachVariable_lambda_2fa34c86

// @f4 0x140540fc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiObjectNET {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Key
{
    Key(const Key& o) : value(o.value) {}
    void* value;
};

struct Value
{
    Value(const Value& o) : value(o.value) {}
    void* value;
};

struct Entry
{
    Key key;          // 0x00
    Value value;      // 0x08
    Entry* next;      // 0x10
};

typedef void (*Callback)(Key key, Value value);

struct Table
{
    uint32_t pad00;
    uint32_t count;             // 0x04
    uint32_t size;              // 0x08
    uint32_t freeCount;         // 0x0c
    char pad10[0x10];
    Entry* entries;   // 0x20

    void BSTScatterTableBase_KillTable_NiObjectNET(Callback callback, bool freeMemory);
};

void Table::BSTScatterTableBase_KillTable_NiObjectNET(Callback aFunctor, bool abFreeMemory)
{
    Entry* entry = entries;
    if (entry)
    {
        uint32_t remaining = count;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            Entry* memory = entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
            count = 0;
            entries = 0;
        }
    }
    else
    {
        count = 0;
    }
    size = count;
    freeCount = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiObjectNET

// @f4 0x140541080  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BSTSetKeyValuePolicy {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct Entry
{
    BSFixedString key;          // 0x00
    void* value;                // 0x08
};

typedef void (*Callback)(Entry* a, Entry* b);

struct Table
{
    uint32_t pad00;
    uint32_t count;             // 0x04
    uint32_t size;              // 0x08
    uint32_t freeCount;         // 0x0c
    char pad10[0x10];
    Entry* entries;   // 0x20

    void BSTScatterTableBase_KillTable_BSFixedString_BSTSetKeyValuePolicy(Callback callback, bool freeMemory);
};

void Table::BSTScatterTableBase_KillTable_BSFixedString_BSTSetKeyValuePolicy(Callback aFunctor, bool abFreeMemory)
{
    Entry* entry = entries;
    if (entry)
    {
        uint32_t remaining = count;
        while (remaining)
        {
            --remaining;
            if (entry->value)
            {
                aFunctor(entry, entry);
                entry->value = 0;
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            Entry* memory = entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(memory, false);
            count = 0;
            entries = 0;
        }
    }
    else
    {
        count = 0;
    }
    size = count;
    freeCount = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x140541140  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<uint32_t>(NiBinaryStream& stream, uint32_t* values, uint32_t count)
{
    uint32_t elementSize = sizeof(uint32_t);
    stream.Write(values, count * elementSize);
}

// @f4 0x140541170  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_unsigned_int_TESScriptFunctions_Console {
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiStreamSaveBinary_unsigned_int(NiStream* kStream, void* context)
{
    VirtualObject* vo = kStream->m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace ns_NiStreamSaveBinary_unsigned_int_TESScriptFunctions_Console

// @f4 0x1405411a0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1250
namespace ns_PapyrusAliasStringToVar_lambda_cd91c756 {


namespace BSScript
{
class ObjectTypeInfo;
class Variable;

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t auiType, uint64_t auiHandle) const;
    virtual bool GetHandleType(uint64_t auiHandle, uint32_t& auiType) const;
    virtual bool IsHandleObjectAvailable(uint64_t auiHandle) const;
    virtual bool IsHandleLoaded(uint64_t auiHandle) const;
    virtual uint64_t EmptyHandle() const;
    virtual uint64_t GetInvalidHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject) const;
};

class IFunction
{
public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    IObjectHandlePolicy& GetObjectHandlePolicy()
    {
        return GetObjectHandlePolicyImpl();
    }

private:
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual IObjectHandlePolicy& GetObjectHandlePolicyImpl();
};
}

template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
// CreateVarFromValue
bool GameScript_CreateVarFromValue(uint64_t auiHandle, const BSTSmartPointer<BSScript::ObjectTypeInfo>& aspType,
                        BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar);
}

bool CalculateAliasFromString(const char* apString, const Script* apScript, const ScriptLocals* apScriptLocals,
                   BGSBaseAlias*& arpAlias);   // CalculateAliasFromString

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

class FixedLengthMemoryManagementPol
{
public:
    char cBuffer[256];
};

class BSStringFixed256 : public FixedLengthMemoryManagementPol
{
public:
    BSStringFixed256() : pString(0), usLen(0), usMax(0) {}
    int BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF(const char* apFormat, ...);   // SPrintF
    const char* c_str() const { return pString ? pString : ""; }

    char* pString;
    uint16_t usLen;
    uint16_t usMax;
};

// The error lambda of the Papyrus parameter conversion.
struct ParameterConversionError
{
    void operator()(const char* apError) const
    {
        const char* pFunctionName = (*pspFunction)->GetName().QString();
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Function %s parameter %u failed conversion - %s", pFunctionName, *puiParameter + 1,
                                 apError);
    }

    const BSTSmartPointer<BSScript::IFunction>* pspFunction;
    const uint32_t* puiParameter;
};

// src: PC_PDB_2019 0x1405411a0
bool PapyrusAliasStringToVar_lambda_cd91c756(const char* const apString, const Script* const apScript, const ScriptLocals* const apScriptLocals,
                   const BSTSmartPointer<BSScript::ObjectTypeInfo>& aspTargetType, BSScript::IVirtualMachine& arVM,
                   BSScript::Variable& arVar, const ParameterConversionError& aErrorFunctor)
{
    BGSBaseAlias* palias = 0;
    if (CalculateAliasFromString(apString, apScript, apScriptLocals, palias))
    {
        bool bResult = GameScript::GameScript_CreateVarFromValue(arVM.GetObjectHandlePolicy().GetHandleForObject(0xa0, palias),
                                                      aspTargetType, arVM, arVar);
        if (!bResult)
        {
            BSStringFixed256 errorBuffer;
            errorBuffer.BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF("%s is not the right type", apString);
            aErrorFunctor(errorBuffer.c_str());
        }
        return bResult;
    }
    else
    {
        BSStringFixed256 errorBuffer;
        errorBuffer.BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF("%s is not a known alias", apString);
        aErrorFunctor(errorBuffer.c_str());
        return false;
    }
}
}   // namespace ns_PapyrusAliasStringToVar_lambda_cd91c756

// @f4 0x140541520  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1215
namespace ns_PapyrusFormStringToVar_lambda_cd91c756 {
struct Script;
struct ScriptLocals;
struct TESForm;
struct Variable;
struct BSFixedString;

// Smart pointer to the target object type; only its address is forwarded.
struct ObjectTypeInfoPtr
{
    void* pPtr;
};

// Fixed-size formatting buffer: the resulting short string descriptor sits
// just past the inline character storage.
struct FixedStringBuffer256
{
    char text[256];
    const char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// Object handle policy returned by the script virtual machine.
class IObjectHandlePolicy // src: reasoned
{
public:
    virtual void Unk00() = 0;
    virtual void HandleIsType() = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual unsigned __int64 GetHandleForObject(int, TESForm*) = 0;
};

// Script virtual machine; the handle policy accessor is a late virtual slot.
class IVirtualMachine // src: reasoned
{
public:
    virtual void Unk00() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void GetTypeIDForScriptObject() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void TasksToJobs() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructType() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void CreateStruct() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void ForEachBoundObject() = 0;
    virtual void FindBoundObject() = 0;
    virtual void MoveBoundObjects() = 0;
    virtual void ResetAllBoundObjects() = 0;
    virtual void CastObject() = 0;
    virtual void SetPropertyValue() = 0;
    virtual void GetPropertyValue() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void HandleImplementsEvent() = 0;
    virtual void AddEventRelay() = 0;
    virtual void RemoveEventRelay() = 0;
    virtual void RemoveAllEventRelays() = 0;
    virtual void SendEvent() = 0;
    virtual void DispatchStaticCall() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void DispatchUnboundMethodCall() = 0;
    virtual void IsWaitingOnLatent() = 0;
    virtual void ReturnFromLatent() = 0;
    virtual void GetErrorLogger() = 0;
    virtual IObjectHandlePolicy* GetObjectHandlePolicy() = 0;
};

// Function info object reached through the error functor's smart pointer.
class IFunction // src: reasoned
{
public:
    virtual void Unk00() = 0;
    virtual const BSFixedString* GetName() const = 0;
};

// Error functor: a function object plus the index of the failing parameter.
struct ErrorFunctor
{
    IFunction** function;
    unsigned int* curParam;
};

extern "C" bool CalculateFormFromString(const char*, const Script*, const ScriptLocals*, TESForm**);
extern "C" bool GameScript_CreateVarFromValue(unsigned __int64, const ObjectTypeInfoPtr&, IVirtualMachine&, Variable&);
extern "C" int BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF(FixedStringBuffer256*, const char*, ...);
extern "C" const char* BSFixedString_QString(const BSFixedString*);
extern "C" void ConsoleLog_PrintLine(void*, const char*, ...);

extern const char str_empty[];
extern const char str_Function_s_parameter_u_failed_conversion[];
extern const char str_s_is_not_the_right_type[];
extern const char str_s_is_not_a_known_form[];
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

bool PapyrusFormStringToVar_lambda_cd91c756(const char* apString, const Script* apScript, const ScriptLocals* apScriptLocals,
                   const ObjectTypeInfoPtr& aspTargetType, IVirtualMachine& arVM, Variable& arVar,
                   const ErrorFunctor& aErrorFunctor) // src: PC_PDB_2019 0x140541520
{
    TESForm* pform = nullptr;
    FixedStringBuffer256 errorBuffer;
    if (CalculateFormFromString(apString, apScript, apScriptLocals, &pform))
    {
        IObjectHandlePolicy* policy = arVM.GetObjectHandlePolicy();
        unsigned __int64 handle = policy->GetHandleForObject(0, pform);
        bool converted = GameScript_CreateVarFromValue(handle, aspTargetType, arVM, arVar);
        if (!converted)
        {
            errorBuffer.pString = nullptr;
            errorBuffer.sLen = 0;
            errorBuffer.sMaxLen = 0;
            BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF(&errorBuffer, str_s_is_not_the_right_type, apString);

            const char* message = str_empty;
            if (errorBuffer.pString != nullptr)
                message = errorBuffer.pString;

            const char* functionName = BSFixedString_QString((*aErrorFunctor.function)->GetName());
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Function_s_parameter_u_failed_conversion, functionName,
                          *aErrorFunctor.curParam + 1, message);
        }
        return converted;
    }

    errorBuffer.pString = nullptr;
    errorBuffer.sLen = 0;
    errorBuffer.sMaxLen = 0;
    BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF(&errorBuffer, str_s_is_not_a_known_form, apString);

    const char* message = str_empty;
    if (errorBuffer.pString != nullptr)
        message = errorBuffer.pString;

    const char* functionName = BSFixedString_QString((*aErrorFunctor.function)->GetName());
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Function_s_parameter_u_failed_conversion, functionName,
                  *aErrorFunctor.curParam + 1, message);
    return false;
}
}   // namespace ns_PapyrusFormStringToVar_lambda_cd91c756

// @f4 0x140544480  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:703
namespace ns_PrintPapyrusPropertyGroupToConsole_lambda_1c07a106 {
struct MatchPattern {
    uint64_t unk00;
    uint64_t unk08;
};

struct PropertyEntry {
    uint64_t unk00;
};

struct HeaderPrinter {
    bool* headerPrinted;
    uint64_t printHeader;
    struct PropertyGroup** group;

    HeaderPrinter(bool* hp, uint64_t ph, struct PropertyGroup** g)
        : headerPrinted(hp), printHeader(ph), group(g) {}
};

struct PrintContext {
    bool* volatile filtering;
    const MatchPattern* pattern;
    void* type;
    HeaderPrinter* printer;
    void* object;
    void* vm;
    void* varNames;
    bool* printed;

    PrintContext(bool* f, const MatchPattern* p, void* t,
                           HeaderPrinter* pr, void* o, void* v, void* vn, bool* pd)
        : filtering(f), pattern(p), type(t), printer(pr), object(o), vm(v), varNames(vn), printed(pd) {}
};

extern "C" uint32_t BSFixedString_QLength(const MatchPattern* pattern) throw();
extern "C" uint32_t TESScriptFunctions_Console_lambda_796055a1_operator_call(const PrintContext* context, PropertyEntry* entry);

struct PropertyGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PropertyEntry* entries;
    uint64_t unk28;
    uint32_t count;
    uint32_t unk34;

    bool empty() const { return count == 0; }
    PropertyEntry* begin() const { return empty() ? 0 : entries; }
    PropertyEntry* end() const { return empty() ? 0 : entries + count; }

    void ForEach(const PrintContext& func) const
    {
        PropertyEntry* entry = begin();
        PropertyEntry* endIt = end();
        while (entry != endIt)
        {
            if (TESScriptFunctions_Console_lambda_796055a1_operator_call(&func, entry) != 1u)
                break;
            entry++;
        }
    }
};

bool PrintPapyrusPropertyGroupToConsole_lambda_1c07a106(void* apObj, void* apType, PropertyGroup** groupPtr,
                   void* arVarNamesA, void* apVM, const MatchPattern* asVarMatchPattern, uint64_t aPrintHeader)
{
    bool printedProperties = false;
    int32_t length = BSFixedString_QLength(asVarMatchPattern);
    PropertyGroup* group = *groupPtr;
    bool bfilteringForVariables = length != 0;

    if (group->count > 0u)
    {
        bool blocalHeaderPrinted = false;
        HeaderPrinter printLocalHeader(&blocalHeaderPrinted, aPrintHeader, groupPtr);
        group->ForEach(PrintContext(&bfilteringForVariables, asVarMatchPattern, apType, &printLocalHeader,
                                             apObj, apVM, arVarNamesA, &printedProperties));
    }
    return printedProperties;
}
}   // namespace ns_PrintPapyrusPropertyGroupToConsole_lambda_1c07a106

// @f4 0x140544590  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:703
namespace ns_PrintPapyrusPropertyGroupToConsole_lambda_c2ee69f3 {
struct MatchPattern {
    uint64_t unk00;
    uint64_t unk08;
};

struct PropertyEntry {
    uint64_t unk00;
};

struct HeaderPrinter {
    bool* headerPrinted;
    uint64_t printHeader;
    struct PropertyGroup** group;

    HeaderPrinter(bool* hp, uint64_t ph, struct PropertyGroup** g)
        : headerPrinted(hp), printHeader(ph), group(g) {}
};

struct PrintContext {
    bool* volatile filtering;
    const MatchPattern* pattern;
    void* type;
    HeaderPrinter* printer;
    void* object;
    void* vm;
    void* varNames;
    bool* printed;

    PrintContext(bool* f, const MatchPattern* p, void* t,
                           HeaderPrinter* pr, void* o, void* v, void* vn, bool* pd)
        : filtering(f), pattern(p), type(t), printer(pr), object(o), vm(v), varNames(vn), printed(pd) {}
};

extern "C" uint32_t BSFixedString_QLength(const MatchPattern* pattern) throw();
extern "C" uint32_t TESScriptFunctions_Console_lambda_e531ef80_operator_call(const PrintContext* context, PropertyEntry* entry);

struct PropertyGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PropertyEntry* entries;
    uint64_t unk28;
    uint32_t count;
    uint32_t unk34;

    bool empty() const { return count == 0; }
    PropertyEntry* begin() const { return empty() ? 0 : entries; }
    PropertyEntry* end() const { return empty() ? 0 : entries + count; }

    void ForEach(const PrintContext& func) const
    {
        PropertyEntry* entry = begin();
        PropertyEntry* endIt = end();
        while (entry != endIt)
        {
            if (TESScriptFunctions_Console_lambda_e531ef80_operator_call(&func, entry) != 1u)
                break;
            entry++;
        }
    }
};

bool PrintPapyrusPropertyGroupToConsole_lambda_c2ee69f3(void* apObj, void* apType, PropertyGroup** groupPtr,
                   void* arVarNamesA, void* apVM, const MatchPattern* asVarMatchPattern, uint64_t aPrintHeader)
{
    bool printedProperties = false;
    int32_t length = BSFixedString_QLength(asVarMatchPattern);
    PropertyGroup* group = *groupPtr;
    bool bfilteringForVariables = length != 0;

    if (group->count > 0u)
    {
        bool blocalHeaderPrinted = false;
        HeaderPrinter printLocalHeader(&blocalHeaderPrinted, aPrintHeader, groupPtr);
        group->ForEach(PrintContext(&bfilteringForVariables, asVarMatchPattern, apType, &printLocalHeader,
                                             apObj, apVM, arVarNamesA, &printedProperties));
    }
    return printedProperties;
}
}   // namespace ns_PrintPapyrusPropertyGroupToConsole_lambda_c2ee69f3

// @f4 0x1405446a0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:703
namespace ns_PrintPapyrusPropertyGroupToConsole_lambda_f87049fc {
struct MatchPattern {
    uint64_t unk00;
    uint64_t unk08;
};

struct PropertyEntry {
    uint64_t unk00;
};

struct HeaderPrinter {
    bool* headerPrinted;
    uint64_t printHeader;
    struct PropertyGroup** group;

    HeaderPrinter(bool* hp, uint64_t ph, struct PropertyGroup** g)
        : headerPrinted(hp), printHeader(ph), group(g) {}
};

struct PrintContext {
    bool* volatile filtering;
    const MatchPattern* pattern;
    void* type;
    HeaderPrinter* printer;
    void* object;
    void* vm;
    void* varNames;
    bool* printed;

    PrintContext(bool* f, const MatchPattern* p, void* t,
                           HeaderPrinter* pr, void* o, void* v, void* vn, bool* pd)
        : filtering(f), pattern(p), type(t), printer(pr), object(o), vm(v), varNames(vn), printed(pd) {}
};

extern "C" uint32_t BSFixedString_QLength(const MatchPattern* pattern) throw();
extern "C" uint32_t TESScriptFunctions_Console_lambda_bb6ebe36_operator_call(const PrintContext* context, PropertyEntry* entry);

struct PropertyGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PropertyEntry* entries;
    uint64_t unk28;
    uint32_t count;
    uint32_t unk34;

    bool empty() const { return count == 0; }
    PropertyEntry* begin() const { return empty() ? 0 : entries; }
    PropertyEntry* end() const { return empty() ? 0 : entries + count; }

    void ForEach(const PrintContext& func) const
    {
        PropertyEntry* entry = begin();
        PropertyEntry* endIt = end();
        while (entry != endIt)
        {
            if (TESScriptFunctions_Console_lambda_bb6ebe36_operator_call(&func, entry) != 1u)
                break;
            entry++;
        }
    }
};

bool PrintPapyrusPropertyGroupToConsole_lambda_f87049fc(void* apObj, void* apType, PropertyGroup** groupPtr,
                   void* arVarNamesA, void* apVM, const MatchPattern* asVarMatchPattern, uint64_t aPrintHeader)
{
    bool printedProperties = false;
    int32_t length = BSFixedString_QLength(asVarMatchPattern);
    PropertyGroup* group = *groupPtr;
    bool bfilteringForVariables = length != 0;

    if (group->count > 0u)
    {
        bool blocalHeaderPrinted = false;
        HeaderPrinter printLocalHeader(&blocalHeaderPrinted, aPrintHeader, groupPtr);
        group->ForEach(PrintContext(&bfilteringForVariables, asVarMatchPattern, apType, &printLocalHeader,
                                             apObj, apVM, arVarNamesA, &printedProperties));
    }
    return printedProperties;
}
}   // namespace ns_PrintPapyrusPropertyGroupToConsole_lambda_f87049fc

// @f4 0x1405447b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:703
namespace ns_PrintPapyrusPropertyGroupToConsole_lambda_f4080d76 {
struct MatchPattern {
    uint64_t unk00;
    uint64_t unk08;
};

struct PropertyEntry {
    uint64_t unk00;
};

struct HeaderPrinter {
    bool* headerPrinted;
    uint64_t printHeader;
    struct PropertyGroup** group;

    HeaderPrinter(bool* hp, uint64_t ph, struct PropertyGroup** g)
        : headerPrinted(hp), printHeader(ph), group(g) {}
};

struct PrintContext {
    bool* volatile filtering;
    const MatchPattern* pattern;
    void* type;
    HeaderPrinter* printer;
    void* object;
    void* vm;
    void* varNames;
    bool* printed;

    PrintContext(bool* f, const MatchPattern* p, void* t,
                           HeaderPrinter* pr, void* o, void* v, void* vn, bool* pd)
        : filtering(f), pattern(p), type(t), printer(pr), object(o), vm(v), varNames(vn), printed(pd) {}
};

extern "C" uint32_t BSFixedString_QLength(const MatchPattern* pattern) throw();
extern "C" uint32_t TESScriptFunctions_Console_lambda_1b052bf3_operator_call(const PrintContext* context, PropertyEntry* entry);

struct PropertyGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PropertyEntry* entries;
    uint64_t unk28;
    uint32_t count;
    uint32_t unk34;

    bool empty() const { return count == 0; }
    PropertyEntry* begin() const { return empty() ? 0 : entries; }
    PropertyEntry* end() const { return empty() ? 0 : entries + count; }

    void ForEach(const PrintContext& func) const
    {
        PropertyEntry* entry = begin();
        PropertyEntry* endIt = end();
        while (entry != endIt)
        {
            if (TESScriptFunctions_Console_lambda_1b052bf3_operator_call(&func, entry) != 1u)
                break;
            entry++;
        }
    }
};

bool PrintPapyrusPropertyGroupToConsole_lambda_f4080d76(void* apObj, void* apType, PropertyGroup** groupPtr,
                   void* arVarNamesA, void* apVM, const MatchPattern* asVarMatchPattern, uint64_t aPrintHeader)
{
    bool printedProperties = false;
    int32_t length = BSFixedString_QLength(asVarMatchPattern);
    PropertyGroup* group = *groupPtr;
    bool bfilteringForVariables = length != 0;

    if (group->count > 0u)
    {
        bool blocalHeaderPrinted = false;
        HeaderPrinter printLocalHeader(&blocalHeaderPrinted, aPrintHeader, groupPtr);
        group->ForEach(PrintContext(&bfilteringForVariables, asVarMatchPattern, apType, &printLocalHeader,
                                             apObj, apVM, arVarNamesA, &printedProperties));
    }
    return printedProperties;
}
}   // namespace ns_PrintPapyrusPropertyGroupToConsole_lambda_f4080d76

// @f4 0x1405448c0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:703
namespace ns_PrintPapyrusPropertyGroupToConsole_lambda_1813e35f {
struct MatchPattern {
    uint64_t unk00;
    uint64_t unk08;
};

struct PropertyEntry {
    uint64_t unk00;
};

struct HeaderPrinter {
    bool* headerPrinted;
    uint64_t printHeader;
    struct PropertyGroup** group;

    HeaderPrinter(bool* hp, uint64_t ph, struct PropertyGroup** g)
        : headerPrinted(hp), printHeader(ph), group(g) {}
};

struct PrintContext {
    bool* volatile filtering;
    const MatchPattern* pattern;
    void* type;
    HeaderPrinter* printer;
    void* object;
    void* vm;
    void* varNames;
    bool* printed;

    PrintContext(bool* f, const MatchPattern* p, void* t,
                           HeaderPrinter* pr, void* o, void* v, void* vn, bool* pd)
        : filtering(f), pattern(p), type(t), printer(pr), object(o), vm(v), varNames(vn), printed(pd) {}
};

extern "C" uint32_t BSFixedString_QLength(const MatchPattern* pattern) throw();
extern "C" uint32_t TESScriptFunctions_Console_lambda_821bd9e7_operator_call(const PrintContext* context, PropertyEntry* entry);

struct PropertyGroup {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PropertyEntry* entries;
    uint64_t unk28;
    uint32_t count;
    uint32_t unk34;

    bool empty() const { return count == 0; }
    PropertyEntry* begin() const { return empty() ? 0 : entries; }
    PropertyEntry* end() const { return empty() ? 0 : entries + count; }

    void ForEach(const PrintContext& func) const
    {
        PropertyEntry* entry = begin();
        PropertyEntry* endIt = end();
        while (entry != endIt)
        {
            if (TESScriptFunctions_Console_lambda_821bd9e7_operator_call(&func, entry) != 1u)
                break;
            entry++;
        }
    }
};

bool PrintPapyrusPropertyGroupToConsole_lambda_1813e35f(void* apObj, void* apType, PropertyGroup** groupPtr,
                   void* arVarNamesA, void* apVM, const MatchPattern* asVarMatchPattern, uint64_t aPrintHeader)
{
    bool printedProperties = false;
    int32_t length = BSFixedString_QLength(asVarMatchPattern);
    PropertyGroup* group = *groupPtr;
    bool bfilteringForVariables = length != 0;

    if (group->count > 0u)
    {
        bool blocalHeaderPrinted = false;
        HeaderPrinter printLocalHeader(&blocalHeaderPrinted, aPrintHeader, groupPtr);
        group->ForEach(PrintContext(&bfilteringForVariables, asVarMatchPattern, apType, &printLocalHeader,
                                             apObj, apVM, arVarNamesA, &printedProperties));
    }
    return printedProperties;
}
}   // namespace ns_PrintPapyrusPropertyGroupToConsole_lambda_1813e35f

// @f4 0x140545610  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_cd91042c {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_BShkbHkxDB(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_cd91042c(SlotRing* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_BShkbHkxDB(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_cd91042c

// @f4 0x140545700  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_f0b46634 {
struct PoolNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    PoolNode* next;
};

struct PoolBucket {
    uint32_t lock;
    uint32_t field_04;
    PoolNode* head;
    PoolNode** tail;

    bool PopHead(PoolNode*& node) {
        PoolNode* first = head;
        if (first == 0) {
            return false;
        }
        node = first;
        head = first->next;
        first->next = 0;
        return true;
    }
};

struct BucketPool {
    PoolBucket buckets[64];
    uint32_t cursor;
};

struct PoolOwner {
    void* target;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);
void BSResource_EntryDBBase_ReleaseEntry_BSTextureDB(void* target, PoolNode* node, uint32_t index);

// Takes the next bucket in round-robin order, then drains its list one node at a time.
void BSResource_EntryBucketQueue_Process_lambda_f0b46634(BucketPool* pool, PoolOwner* aFunctor) {
    uint32_t index;
    do {
        index = pool->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&pool->cursor), (index + 1) & 0x3f, index) != index);

    PoolBucket* bucket = &pool->buckets[index];
    PoolNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&bucket->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();

        bool popped = bucket->PopHead(node);
        if (popped && bucket->head == 0) {
            bucket->tail = &bucket->head;
        }

        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&bucket->lock), 0);

        if (!popped) {
            break;
        }
        BSResource_EntryDBBase_ReleaseEntry_BSTextureDB(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_f0b46634

// @f4 0x1405457f0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_02dfc106 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_02dfc106(Group* self, uint32_t* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, item2, *aFunctor);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_02dfc106

// @f4 0x140545910  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_0db57a48 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_lambda_0db57a48(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_0db57a48

// @f4 0x140545ad0  bscore/bstarrayalg.inl:99
class SortCompare;

// src: reasoned name. An array sorted in place with a quicksort over index ranges.
class SortedArray {
public:
    uint32_t ArrayPartitionRecursive_FormSortFunc(SortCompare& compare, uint32_t low, uint32_t high);  // partitions [low, high], returns the pivot
    void ArrayQuickSortRecursive_FormSortFunc(SortCompare& compare, uint32_t low, uint32_t high);        // sorts [low, high] recursively
    void QuickSort_TESForm_TESForm_FormSortFunc_BSTArrayHeapAllocator(SortCompare& compare);

    void* data;         // 00
    uint32_t capacity;  // 08
    uint32_t pad0c;     // 0c
    uint32_t size;      // 10
};

// Sorts the whole array: the first quicksort step is done here, the halves recursively.
void SortedArray::QuickSort_TESForm_TESForm_FormSortFunc_BSTArrayHeapAllocator(SortCompare& compare)
{
    if (size > 1) {
        uint32_t last = size - 1;
        if (0 < last) {
            uint32_t pivot = ArrayPartitionRecursive_FormSortFunc(compare, 0, last);
            if (0 < pivot) {
                ArrayQuickSortRecursive_FormSortFunc(compare, 0, pivot - 1);
            }
            if (pivot < size - 1) {
                ArrayQuickSortRecursive_FormSortFunc(compare, pivot + 1, last);
            }
        }
    }
}

// @f4 0x140545b50  bscore/bstarrayalg.inl:99
class ScrapSortCompare;

// src: reasoned name. An array sorted in place with a quicksort over index ranges.
class SortedScrapArray {
public:
    uint32_t ArrayPartitionRecursive_BSPointerHandle_TESObjectREFR(ScrapSortCompare& compare, uint32_t low, uint32_t high);  // partitions [low, high], returns the pivot
    void ArrayQuickSortRecursive_BSPointerHandle_TESObjectREFR(ScrapSortCompare& compare, uint32_t low, uint32_t high);        // sorts [low, high] recursively
    void QuickSort_BSPointerHandle_TESObjectREFR(ScrapSortCompare& compare);

    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Sorts the whole array: the first quicksort step is done here, the halves recursively.
void SortedScrapArray::QuickSort_BSPointerHandle_TESObjectREFR(ScrapSortCompare& compare)
{
    if (size > 1) {
        uint32_t last = size - 1;
        if (0 < last) {
            uint32_t pivot = ArrayPartitionRecursive_BSPointerHandle_TESObjectREFR(compare, 0, last);
            if (0 < pivot) {
                ArrayQuickSortRecursive_BSPointerHandle_TESObjectREFR(compare, 0, pivot - 1);
            }
            if (pivot < size - 1) {
                ArrayQuickSortRecursive_BSPointerHandle_TESObjectREFR(compare, pivot + 1, last);
            }
        }
    }
}

// @f4 0x140545bd0  bscore/bstarrayalg.inl:99
class ScrapListCompare;

// src: reasoned name. An array sorted in place with a quicksort over index ranges.
class SortedScrapList {
public:
    uint32_t ArrayPartitionRecursive_BSFixedString_int(ScrapListCompare& compare, uint32_t low, uint32_t high);  // partitions [low, high], returns the pivot
    void ArrayQuickSortRecursive_BSFixedString_int(ScrapListCompare& compare, uint32_t low, uint32_t high);        // sorts [low, high] recursively
    void QuickSort_BSFixedString_int(ScrapListCompare& compare);

    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Sorts the whole array: the first quicksort step is done here, the halves recursively.
void SortedScrapList::QuickSort_BSFixedString_int(ScrapListCompare& compare)
{
    if (size > 1) {
        uint32_t last = size - 1;
        if (0 < last) {
            uint32_t pivot = ArrayPartitionRecursive_BSFixedString_int(compare, 0, last);
            if (0 < pivot) {
                ArrayQuickSortRecursive_BSFixedString_int(compare, 0, pivot - 1);
            }
            if (pivot < size - 1) {
                ArrayQuickSortRecursive_BSFixedString_int(compare, pivot + 1, last);
            }
        }
    }
}

// @f4 0x140545c50  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};


// A set's entry holds the key only (16 bytes: key, next).
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    BSTScatterTableEntry(const Key& akKey, const Value&, BSTScatterTableEntry* apNext) : key(akKey), pNext(apNext) {}
    const Value& GetValue() const { return key; }
    void SetValue(const Value&) {}

    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->GetValue());
                        pCurrent->SetValue(aValue);
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BSFixedString, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >, 8>
    StringSetTraits_t;
typedef BSTScatterTableKernel<StringSetTraits_t> StringSetKernel_t;

// src: PC_PDB_2019 0x140545c50
template bool StringSetKernel_t::SetAt<StringSetKernel_t::NoOpPreviousValueFunctor>(
    StringSetKernel_t::Entry* apTable, unsigned int auiHashValue, const StringSetKernel_t::Key& aKey, const StringSetKernel_t::Value& aValue, StringSetKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x140545da0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableKernel {
struct KeyObject;
struct TableValue;
struct Entry;

struct ObjectTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const KeyObject* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ObjectTable* table, Entry* entries, uint32_t hash, const KeyObject* const& key,
                   const TableValue& value, void* insertionResult);
void BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy(ObjectTable* table);

inline uint32_t HashObjectKey(const KeyObject* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableKernel(ObjectTable* table, const KeyObject* const& aKey,
                   const TableValue& aValue, void* arPreviousValue)
{
    const uint32_t hash = HashObjectKey(aKey);
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSFixedString_BSTSetKeyValuePolicy(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140545ee0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_3b1c5883 {
struct TraversalVisitor;

int TESScriptFunctions_Console_lambda_3b1c5883_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_3b1c5883(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = TESScriptFunctions_Console_lambda_3b1c5883_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_3b1c5883(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_3b1c5883

// @f4 0x140545fb0  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_509520d7 {
struct TraversalVisitor;

int TESScriptFunctions_Console_lambda_509520d7_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_509520d7(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = TESScriptFunctions_Console_lambda_509520d7_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_509520d7(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_509520d7

// @f4 0x140546080  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_8a26fdde {
struct TraversalVisitor;

int TESScriptFunctions_Console_lambda_8a26fdde_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_8a26fdde(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = TESScriptFunctions_Console_lambda_8a26fdde_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_8a26fdde(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_8a26fdde

// @f4 0x140546150  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_81119e01 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int TESScriptFunctions_Console_lambda_81119e01_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_81119e01(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = TESScriptFunctions_Console_lambda_81119e01_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_81119e01(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_81119e01

// @f4 0x140546210  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_f6eafd25 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void TESScriptFunctions_Console_lambda_093af637_operator_call(void* a, void* g);

struct NiNode;
struct BSGeom {

};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void* target;
    uint32_t operator()(BSGeom* g) const {
        TESScriptFunctions_Console_lambda_093af637_operator_call(target, g);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x140546210
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        BSGeom* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_f6eafd25

// @f4 0x1405463e0  shared/facegen/BSFaceGenManager.h:267
namespace ns_BSFaceGenManager_VisitCache_OutputFaceGenModelsToFile {

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class MapVisitor;

// A hash map of 0x18-byte entries (key, value, next); the entry block is at +0x20 and the capacity at +4.
class EntryHashMap {
public:
    // Calls the visitor on each occupied entry until it asks to stop. The game keeps no unwind state across
    // this call, so it is declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_BSFaceGenModelMap(MapVisitor& visitor) throw();

    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint32_t free;      // 08
    uint32_t good;      // 0c
    void* sentinel;     // 10
    void* allocator;    // 18
    void* entries;      // 20
};

// src: reasoned name. A large manager object that keeps a hash map at +0x34b8 behind a reader/writer lock
// at +0x34e0.
class BSFaceGenManager {
public:
    void BSFaceGenManager_VisitCache_OutputFaceGenModelsToFile(MapVisitor& visitor);

    char unk0000[0x34b8];
    EntryHashMap map;      // 34b8
    BSReadWriteLock lock;  // 34e0
};

// Visits every map entry while holding the read lock.
void BSFaceGenManager::BSFaceGenManager_VisitCache_OutputFaceGenModelsToFile(MapVisitor& arFunctor)
{
    BSAutoReadLock locker(&lock);
    map.BSTScatterTableBase_ForEachImpl_BSFaceGenModelMap(arFunctor);
}
}   // namespace ns_BSFaceGenManager_VisitCache_OutputFaceGenModelsToFile

// @f4 0x140546430  shared/facegen/BSFaceGenManager.h:111
namespace ns_BSFaceGenModelMap_VisitMap_OutputFaceGenModelsToFile {

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class MapVisitor;

// A hash map of 0x18-byte entries (key, value, next); the entry block is at +0x20 and the capacity at +4.
class EntryHashMap {
public:
    // Calls the visitor on each occupied entry until it asks to stop. The game keeps no unwind state across
    // this call, so it is declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_BSFaceGenModelMap(MapVisitor& visitor) throw();

    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint32_t free;      // 08
    uint32_t good;      // 0c
    void* sentinel;     // 10
    void* allocator;    // 18
    void* entries;      // 20
};

// src: reasoned name. An object that keeps a hash map at +8 behind a reader/writer lock at +0x30.
class BSFaceGenModelMap {
public:
    void BSFaceGenModelMap_VisitMap_OutputFaceGenModelsToFile(MapVisitor& visitor);

    void* unk00;
    EntryHashMap map;      // 08
    BSReadWriteLock lock;  // 30
};

// Visits every map entry while holding the read lock.
void BSFaceGenModelMap::BSFaceGenModelMap_VisitMap_OutputFaceGenModelsToFile(MapVisitor& arFunctor)
{
    BSAutoReadLock locker(&lock);
    map.BSTScatterTableBase_ForEachImpl_BSFaceGenModelMap(arFunctor);
}
}   // namespace ns_BSFaceGenModelMap_VisitMap_OutputFaceGenModelsToFile

// @f4 0x140546480  shared/tesforms/character/TESTopic.h:254
// src: reasoned name. A node with a BSTArray of child pointers at +0x50.
class ChildList {
public:
    typedef uint32_t (*ChildFunction)(void* child);

    uint32_t TESTopic_VisitTopicInfos_BSContainer_ForEachResult_cdecl_TESTopicInfo(ChildFunction function);

    char unk00[0x50];
    void** children;         // 50
    uint32_t childCapacity;  // 58
    uint32_t pad5c;          // 5c
    uint32_t childCount;     // 60
};

// Calls the function on each child until it returns something other than 1, and returns the last result
// (1 when every child was visited).
uint32_t ChildList::TESTopic_VisitTopicInfos_BSContainer_ForEachResult_cdecl_TESTopicInfo(ChildFunction function)
{
    uint32_t result = 1;
    uint32_t i = 0;
    do {
        if (i >= childCount) {
            break;
        }
        result = function(children[i]);
        ++i;
    } while (result == 1);
    return result;
}

// @f4 0x1405464d0  VC/xmemory0:22
namespace ns_std_Allocate_Interface3D {
class ScrapHeap;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// Takes a block from the engine heap, constructing the heap manager first if needed.
inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

// src: reasoned name. A 16-byte element of a standard container that allocates from the engine heap.
struct Element16 {
    char bytes[16];
};

// src: reasoned name. The STL allocator the game uses for these containers: the standard _Allocate logic with the
// engine heap in place of operator new.
struct HeapAllocator16 {
    static Element16* std_Allocate_Interface3D(size_t count);
};

// Returns room for count elements (null for none); throws bad_alloc when the size overflows or the heap is out of
// memory.
Element16* HeapAllocator16::std_Allocate_Interface3D(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Element16) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Element16))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element16*>(block);
}
}   // namespace ns_std_Allocate_Interface3D

// @f4 0x140546540  VC/xmemory0:22
namespace ns_std_Allocate_lambda_bddc1f6b {
class ScrapHeap;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// Takes a block from the engine heap, constructing the heap manager first if needed.
inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

// src: reasoned name. A 32-byte element of a standard container that allocates from the engine heap.
struct Element32 {
    char bytes[32];
};

// src: reasoned name. The STL allocator the game uses for these containers: the standard _Allocate logic with the
// engine heap in place of operator new.
struct HeapAllocator32 {
    static Element32* std_Allocate_lambda_bddc1f6b(size_t count);
};

// Returns room for count elements (null for none); throws bad_alloc when the size overflows or the heap is out of
// memory.
Element32* HeapAllocator32::std_Allocate_lambda_bddc1f6b(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Element32) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Element32))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Element32*>(block);
}
}   // namespace ns_std_Allocate_lambda_bddc1f6b

// @f4 0x1405465b0  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_13e98d26 {
void ConsoleLog_PrintLine(void*, void*, int, ...);

extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern unsigned char str_Game_time_timer_u_expires_in_2f_hours[];

int std_Callable_obj_ApplyX_uint(void* object, int* _V0, float* _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, *_V0, (double)*_V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_13e98d26

// @f4 0x1405465f0  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_48efb91e {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char str_Real_time_timer_u_expires_in_2f_seconds[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_48efb91e

// @f4 0x140546630  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_37beb9fc {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tGame-time timer %u expires in %.2f hours"
extern const char str_Game_time_timer_u_expires_in_2f_hours[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_37beb9fc

// @f4 0x140546670  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_b0b33eca {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char str_Real_time_timer_u_expires_in_2f_seconds[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_b0b33eca

// @f4 0x1405466b0  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_8011a55e {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char str_Real_time_timer_u_expires_in_2f_seconds[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_8011a55e

// @f4 0x1405466f0  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_80b87164 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tGame-time timer %u expires in %.2f hours"
extern const char str_Game_time_timer_u_expires_in_2f_hours[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_80b87164

// @f4 0x140546730  VC/xrefwrap:431
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char str_Real_time_timer_u_expires_in_2f_seconds[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& timerID, const float& remaining)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, timerID, remaining);
    return 1;
}

// @f4 0x140546770  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_beab7441 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tReal-time timer %u expires in %.2f seconds"
extern const char str_Real_time_timer_u_expires_in_2f_seconds[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tReal-time timer %u expires in %.2f seconds": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintRealTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Real_time_timer_u_expires_in_2f_seconds, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_beab7441

// @f4 0x1405467b0  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_9ef11ac1 {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tGame-time timer %u expires in %.2f hours"
extern const char str_Game_time_timer_u_expires_in_2f_hours[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_9ef11ac1

// @f4 0x1405467f0  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_eea0087e {
// console log the timer dump prints to
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
// "\tGame-time timer %u expires in %.2f hours"
extern const char str_Game_time_timer_u_expires_in_2f_hours[];
// formatted print to the console log
void ConsoleLog_PrintLine(void* log, const char* format, ...);

// src: STRING "\tGame-time timer %u expires in %.2f hours": per-timer callback of a timer dump (prints one line,
// keeps iterating)
uint32_t PrintGameTimeTimer(const void* context, const uint32_t& _V0, const float& _V1)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_Game_time_timer_u_expires_in_2f_hours, _V0, _V1);
    return BSContainer::Continue;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_eea0087e

// @f4 0x1405468b0  VC/xrefwrap:431
namespace ns_std_Callable_obj_lambda_541a261e_0_ApplyX_void_Interface3D_Renderer {

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;  // the console log singleton


// src: reasoned name. An entry with an enabled flag at +0x4c and a name at +0x208, listed on the console.
class Renderer {
public:
    char unk00[0x4c];
    bool bEnabled;  // 4c
    char unk4d[0x208 - 0x4d];
    BSFixedString name;  // 208
};

// src: reasoned name. A visitor that lists each entry it is given, as 0x140534c80 lists one entry.
class PrintToggleEntryVisitor {
public:
    void std_Callable_obj_lambda_541a261e_0_ApplyX_void_Interface3D_Renderer(Renderer* const& entry);
};

// Prints the entry's name, marked when it is enabled.
void PrintToggleEntryVisitor::std_Callable_obj_lambda_541a261e_0_ApplyX_void_Interface3D_Renderer(Renderer* const& _V0)
{
    Renderer* item = _V0;
    bool isEnabled = item->bEnabled;
    const char* text = item->name.QString();
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("   %s %s", text, isEnabled ? ": ENABLED" : "");
}
}   // namespace ns_std_Callable_obj_lambda_541a261e_0_ApplyX_void_Interface3D_Renderer

// @f4 0x140546920  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_3265f8f8 {
extern unsigned tls_index;                    // _tls_index  // src: PDB 1.10.155
extern "C" __declspec(thread) int etMemContextS;  // thread-local tag  // src: PDB 1.10.155

extern "C" void BSTArray_CopyTo_TESScriptFunctions_Console(void* source, void* dest);  // BSTArray<BSScript::Variable,BSScrapArrayAllocator>::CopyTo  // src: PDB 1.10.155

struct ScriptVariableArray;  // BSScrapArray<BSScript::Variable>  // src: PDB 1.10.155

// Applies the console callback: copies the captured variables into the result array.
bool ScriptVariableCopyCallback(void** self, ScriptVariableArray* _V0)  // src: PDB 1.10.155
{
    int savedTag = etMemContextS;
    etMemContextS = 18;
    BSTArray_CopyTo_TESScriptFunctions_Console(*self, _V0);
    etMemContextS = savedTag;
    return true;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_3265f8f8

// @f4 0x140546af0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_4ebcbf81 {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const std_Func_impl_vftable_lambda_4ebcbf81[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* heap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_546af0 {
    ThreadScrapSTLAllocator_546af0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct ThreadScrapAllocatorCopy_546af0 {
};

struct ConsoleLambda {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;
    void* capture28;
    ConsoleLambda(const ConsoleLambda& other)
        : capture00(other.capture00), capture08(other.capture08), capture10(other.capture10),
          capture18(other.capture18), capture20(other.capture20), capture28(other.capture28) {}
};

struct ConsoleFunctionImpl {
    explicit ConsoleFunctionImpl(const ConsoleLambda& source)
        : vtable(std_Func_impl_vftable_lambda_4ebcbf81), callable(source) {}
    const void* vtable;
    ConsoleLambda callable;
    ThreadScrapAllocatorCopy_546af0 allocator;
};

struct ConsoleFunction {
    void* storage[3];
    void* impl;
};

// src: PC_PDB_2019 0x140546af0
void std_Func_class_Do_alloc_lambda_4ebcbf81(ConsoleFunction* function, const ConsoleLambda& _Val)
{
    ThreadScrapSTLAllocator_546af0 allocator;
    void* block = allocator.allocate(sizeof(ConsoleFunctionImpl));
    function->impl = block ? new (block) ConsoleFunctionImpl(_Val) : 0;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_4ebcbf81

// @f4 0x140546c10  VC/functional:514
namespace ns_std_Func_class_Do_alloc_lambda_8698aa50 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_8698aa50;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_8698aa50 {
    explicit ScriptArrayCallbackImpl_8698aa50(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_8698aa50), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_8698aa507c43b9faeedde86dfe883944>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_8698aa50_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_8698aa50));
    function->impl = new (block) ScriptArrayCallbackImpl_8698aa50(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_8698aa50

// @f4 0x140546dd0  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_bddc1f6b {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_bddc1f6b;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_bddc1f6b(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_bddc1f6b;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_bddc1f6b

// @f4 0x140546e70  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_e6a7dd07 {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const std_Func_impl_vftable_lambda_d628282d[];

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_546e70 {
    ThreadScrapSTLAllocator_546e70() : unused(0) {}
    ThreadScrapSTLAllocator_546e70(const ThreadScrapSTLAllocator_546e70&) : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct ThreadScrapAllocatorCopy_546e70 {
};

struct ForEachLambda {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;
    void* capture28;
};

struct ForEachImpl {
    explicit ForEachImpl(const ForEachLambda& lambda)
        : vtable(std_Func_impl_vftable_lambda_d628282d), callable(lambda) {}
    const void* vtable;
    ForEachLambda callable;
    ThreadScrapAllocatorCopy_546e70 allocator;
};

struct ForEachFunc {
    void* reserved00;
    void* reserved08;
    void* reserved10;
    void* impl;
};

// src: PC_PDB_2019 0x140546e70
void std_Func_class_Do_alloc_lambda_e6a7dd07(ForEachFunc* function, ForEachLambda& _Val, ThreadScrapSTLAllocator_546e70 _Ax)
{
    ThreadScrapSTLAllocator_546e70 rebound(_Ax);
    void* block = rebound.allocate(sizeof(ForEachImpl));
    function->impl = block ? new (block) ForEachImpl(_Val) : 0;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_e6a7dd07

// @f4 0x1405470c0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_SetPapyrusVarFunctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const std_Func_impl_vftable_SetPapyrusVarFunctor[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);
void BSFixedString_ctor_2(void* dst, const void* src);

struct ThreadScrapSTLAllocator_5470c0 {
    ThreadScrapSTLAllocator_5470c0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct ThreadScrapAllocatorCopy_5470c0 {
};

namespace BSScript {
struct Object {
    void* vtbl;
    volatile long refCount;
};
}

struct ObjectRef {
    BSScript::Object* ptr;
    ObjectRef(const ObjectRef& other) throw() : ptr(other.ptr) {
        if (other.ptr)
            _InterlockedIncrement(&other.ptr->refCount);
    }
};

struct BSFixedString {
    void* data;
    BSFixedString(const BSFixedString& other) throw() { BSFixedString_ctor_2(this, &other); }
};

namespace {
struct SetPapyrusVarFunctor {
    ObjectRef object;
    BSFixedString name;
    void* value;
    SetPapyrusVarFunctor(const SetPapyrusVarFunctor& other) throw()
        : object(other.object), name(other.name), value(other.value) {}
};
}

namespace std {
template <class T> struct _Callable_obj {
    T callee;
    _Callable_obj(const T& value) throw() : callee(value) {}
};
}

struct SetPapyrusVarImpl {
    const void* vtable;
    std::_Callable_obj<SetPapyrusVarFunctor> callable;
    ThreadScrapAllocatorCopy_5470c0 allocator;
    SetPapyrusVarImpl(const SetPapyrusVarFunctor& value, ThreadScrapAllocatorCopy_5470c0) throw()
        : vtable(std_Func_impl_vftable_SetPapyrusVarFunctor), callable(value) {}
    void* operator new(size_t, void* block) throw() { return block; }
};

struct FuncClass {
    void* storage[3];
    SetPapyrusVarImpl* impl;
};

// src: PC_PDB_2019 0x1405470c0
void std_Func_class_Do_alloc_SetPapyrusVarFunctor(FuncClass* self, SetPapyrusVarFunctor& _Val)
{
    ThreadScrapSTLAllocator_5470c0 allocator;
    void* block = allocator.allocate(sizeof(SetPapyrusVarImpl));
    SetPapyrusVarImpl* impl = 0;
    if (block)
        impl = new (block) SetPapyrusVarImpl(_Val, ThreadScrapAllocatorCopy_5470c0());
    self->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_SetPapyrusVarFunctor

// @f4 0x1405471a0  VC/functional:516
namespace ns_std_Func_class_Reset_lambda_bddc1f6b {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_bddc1f6b;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_bddc1f6b(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_bddc1f6b;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_bddc1f6b

// @f4 0x140547330  VC/functional:514
namespace ns_std_Func_class_Reset_alloc_lambda_8698aa50 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_8698aa50;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_8698aa50 {
    explicit ScriptArrayCallbackImpl_8698aa50(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_8698aa50), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_8698aa507c43b9faeedde86dfe883944>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_8698aa50_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_8698aa50));
    function->impl = new (block) ScriptArrayCallbackImpl_8698aa50(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_8698aa50

// @f4 0x140547560  VC/functional:516
namespace ns_std_Func_class_Reset_alloc_lambda_bddc1f6b {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_bddc1f6b;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_bddc1f6b(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_bddc1f6b;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_bddc1f6b

// @f4 0x140547e40  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BSTriShape_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BSTriShape_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_BSTriShape_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140547eb0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_ForceReloadLoadingTask_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ForceReloadLoadingTask_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_ForceReloadLoadingTask_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140547f20  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_ctor_float_BSPointerHandle {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>>: a BSTArray<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>, BSScrapArrayAllocator>.
class BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ScrapArray* BSScrapArray_ctor_float_BSPointerHandle(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ScrapArray* BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ScrapArray::BSScrapArray_ctor_float_BSPointerHandle(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 8  /* sizeof(BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>) */);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_float_BSPointerHandle

// @f4 0x140547f90  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 4);
    return storage;
}
}   // namespace ns_BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140548000  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_ctor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_ctor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140548070  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_BSFixedString_ctor_TESScriptFunctions_Console {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_BSFixedString_BSScrapArrayAllocator_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_BSFixedString_ctor_TESScriptFunctions_Console(Object* object, uint32_t auiReserveSize, uint32_t auiInitialSize)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_BSFixedString_BSScrapArrayAllocator_InitialSetup(object, auiReserveSize, auiInitialSize);
    return object;
}
}   // namespace ns_BSScrapArray_BSFixedString_ctor_TESScriptFunctions_Console

// @f4 0x1405480c0  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_BSScript_Variable_ctor_TESScriptFunctions_Console {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_BSScript_Variable_BSScrapArrayAllocator_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_BSScript_Variable_ctor_uint(Object* object, uint32_t auiReserveSize, uint32_t auiInitialSize)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_InitialSetup(object, auiReserveSize, auiInitialSize);
    return object;
}
}   // namespace ns_BSScrapArray_BSScript_Variable_ctor_TESScriptFunctions_Console

// @f4 0x1405481a0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_BSTriShape_BSScrapArrayAllocator_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140548210  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_ForceReloadLoadingTask_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140548280  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ctor_float_TESObjectREFR {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_float_TESObjectREFR(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_ctor_float_TESObjectREFR
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1405482f0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ctor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 4);
    return storage;
}
}   // namespace ns_BSTArray_ctor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140548360  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ctor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_ctor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Actor_HandleManager
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1405483d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESScriptFunctions_Console {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESScriptFunctions_Console(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESScriptFunctions_Console

// @f4 0x1405483f0  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ctor_TESScriptFunctions_Console {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_BSFixedString_BSScrapArrayAllocator_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_BSFixedString_BSScrapArrayAllocator_ctor_TESScriptFunctions_Console(Object* object, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_BSFixedString_BSScrapArrayAllocator_InitialSetup(object, aiReserveSize, aiInitialSize);
    return object;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_ctor_TESScriptFunctions_Console

// @f4 0x140548440  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_ctor_TESScriptFunctions_Console {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_BSScript_Variable_BSScrapArrayAllocator_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_BSScript_Variable_BSScrapArrayAllocator_ctor_uint(Object* object, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_InitialSetup(object, aiReserveSize, aiInitialSize);
    return object;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_ctor_TESScriptFunctions_Console

// @f4 0x140548550  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSInputEnableManager {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSInputEnableManager(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSInputEnableManager

// @f4 0x140548590  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_BSFixedString_BSTSetKeyValuePolicy {
void BSTScatterTableBase_ctor_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* apThis);

void* BSTScatterTable_ctor_BSFixedString_BSTSetKeyValuePolicy(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x1405485b0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashTable* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < auiSize) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy);
    HashEntry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x140548690  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSFixedString_BSTSetKeyValuePolicy {
class BSFixedString {
public:
  BSFixedString(const BSFixedString &source);
  const char *data;
};
// src: reasoned — constructs a copied fixed-string name and associated pointer.
struct NamedPointerRecord {
  BSFixedString name;
  void *pointer;
  NamedPointerRecord(void *initialPointer, const BSFixedString &source);
};
NamedPointerRecord::NamedPointerRecord(void *apNext,
                                       const BSFixedString &aKey)
    : name(aKey), pointer(apNext) {}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFixedString_BSTSetKeyValuePolicy

// @f4 0x140548720  bscore/bstset.h:192
namespace ns_BSTSet_BSFixedString_BSTScatterTableDefaultHashPolicy_ctor {
void BSTScatterTableBase_ctor_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void*);

void* BSTSet_BSFixedString_BSTScatterTableDefaultHashPolicy_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTSet_BSFixedString_BSTScatterTableDefaultHashPolicy_ctor

// @f4 0x140548740  bscore/bstset.h:60
namespace ns_BSTSetBase_ctor_BSFixedString {
void BSTScatterTableBase_ctor_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void*);

void* BSTSetBase_ctor_BSFixedString(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTSetBase_ctor_BSFixedString

// @f4 0x140548760  bscore/bstset.h:29
namespace ns_BSTSetKeyValuePolicy_BSFixedString_BSFixedString_ctor {
void BSFixedString_ctor_2(void* apThis);

void* BSTSetKeyValuePolicy_BSFixedString_BSFixedString_ctor(void* apThis)
{
	BSFixedString_ctor_2(apThis);
	return apThis;
}
}   // namespace ns_BSTSetKeyValuePolicy_BSFixedString_BSFixedString_ctor

// @f4 0x140548870  bssystem/BSTSmartPointer.h:116
struct LockedRefObject;

void BSScript_Object_IncRef(LockedRefObject* object);  // takes a reference (spin-locked count at +0x28)

// reasoned name: a smart pointer whose constructor takes a reference on the pointee
struct LockedRefObjectPtr
{
    LockedRefObjectPtr(LockedRefObject* object);

    LockedRefObject* ptr;  // 00
};

LockedRefObjectPtr::LockedRefObjectPtr(LockedRefObject* object)
{
    ptr = object;
    if (object)
        BSScript_Object_IncRef(object);
}

// @f4 0x140549120  VC/xrefwrap:409
namespace ns_std_Callable_obj_SetPapyrusVarFunctor_0_ctor_Callable_obj_TESScriptFunctions_Console {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);



struct Target {
    RefCounted* ptr;
    BSFixedString str;
    uint64_t unk10;
};

extern "C" Target* std_Callable_obj_SetPapyrusVarFunctor_0_ctor_Callable_obj_TESScriptFunctions_Console(Target* self, const Target* _Right)
{
    self->ptr = _Right->ptr;
    RefCounted* p = _Right->ptr;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    BSFixedString_ctor_2(&self->str, &_Right->str);
    self->unk10 = _Right->unk10;
    return self;
}
}   // namespace ns_std_Callable_obj_SetPapyrusVarFunctor_0_ctor_Callable_obj_TESScriptFunctions_Console

// @f4 0x140549170  VC/xrefwrap:404
namespace ns_std_Callable_obj_SetPapyrusVarFunctor_0_ctor_Callable_obj_TESScriptFunctions_Console_2 {
void* BSFixedString_ctor_2( void* dst, const void* src );


struct RefStringPair // src: reasoned
{
    RefObject* object;
    void* text;
    uint64_t value;

    RefStringPair* std_Callable_obj_SetPapyrusVarFunctor_0_ctor_Callable_obj_TESScriptFunctions_Console_2( const RefStringPair& other );
};

RefStringPair* RefStringPair::std_Callable_obj_SetPapyrusVarFunctor_0_ctor_Callable_obj_TESScriptFunctions_Console_2( const RefStringPair& _Right )
{
    object = _Right.object;
    if ( _Right.object != nullptr )
    {
        _InterlockedIncrement( &_Right.object->refCount );
    }
    BSFixedString_ctor_2( &text, &_Right.text );
    value = _Right.value;
    return this;
}
}   // namespace ns_std_Callable_obj_SetPapyrusVarFunctor_0_ctor_Callable_obj_TESScriptFunctions_Console_2

// @f4 0x140549440  VC/functional:661
void std_Func_class_Resetm_BSContainer(void* apThis);

void* std_function_BSContainer_ForEachResult_cdecl_BSScript_Object_ctor_TESScriptFunctions_Console(void* apThis)
{
	std_Func_class_Resetm_BSContainer(apThis);
	return apThis;
}

// @f4 0x140549550  bsmain/BSStream.h:131
extern const void* const BSStream_vftable[];
extern uint8_t* NiStream_ctor(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeBSStream(uint8_t* fields) {
    NiStream_ctor(fields);
    *reinterpret_cast<const void* const**>(fields) = BSStream_vftable;
    *reinterpret_cast<uint64_t*>(fields + 0x700) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0x6f8) = 0;
    return fields;
}

// @f4 0x1405495a0  game/interface/UIMessageData.h:127
namespace ns_ConsoleData_ctor {
struct ConsoleData
{
	void** pVtable;
	char pad08[0x10];
	unsigned int Type;
	char pad1c[0x4];
	unsigned __int64 pString;
	unsigned int hPickRef;
	char pad2c[0x4];
	unsigned __int64 pFile;
};
extern void* ConsoleData_vftable[];
void UIMessage_ctor(ConsoleData* apThis);

ConsoleData* ConsoleData_ctor(ConsoleData* apThis)
{
	UIMessage_ctor(apThis);
	apThis->pVtable = ConsoleData_vftable;
	apThis->Type = ::ConsoleData::None;
	apThis->pString = 0;
	apThis->hPickRef = 0;
	apThis->pFile = 0;
	return apThis;
}
}   // namespace ns_ConsoleData_ctor

// @f4 0x1405496b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:18142
extern "C" void IAnimationGraphManagerLoadingTask_ctor_BSScrapArray(void* self, void* a, uint32_t b);
extern "C" void IAnimationGraphManagerHolder_ClearAnimationGraphManager(void* self);
extern "C" void* ForceReloadLoadingTask_vftable_QueuedFile;
extern "C" void* ForceReloadLoadingTask_vftable_BSResource;

struct ForceReloadLoadingTask {
    void* vtable;
    uint8_t unk08[0x58];
    void* vtable60;
    uint8_t unk68[0x2b0];
    void* unk318;
};

extern "C" ForceReloadLoadingTask* ForceReloadLoadingTask_ctor(ForceReloadLoadingTask* self, void* a, void* b)
{
    IAnimationGraphManagerLoadingTask_ctor_BSScrapArray(self, a, IO_TASK_PRIORITY_MID);
    self->unk318 = b;
    self->vtable = &ForceReloadLoadingTask_vftable_QueuedFile;
    self->vtable60 = &ForceReloadLoadingTask_vftable_BSResource;
    if (b != nullptr) {
        IAnimationGraphManagerHolder_ClearAnimationGraphManager(reinterpret_cast<uint8_t*>(b) + 0x48);
    } else {
        IAnimationGraphManagerHolder_ClearAnimationGraphManager(nullptr);
    }
    return self;
}

// @f4 0x140549720  bsmenu/IUIMessageData.h:21
namespace ns_IUIMessageData_ctor {
extern char IUIMessageData_vftable;

void UIMessage_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* IUIMessageData_ctor(VtableObject* object)
{
    UIMessage_ctor(object);
    object->vtable = &IUIMessageData_vftable;
    return object;
}
}   // namespace ns_IUIMessageData_ctor

// @f4 0x1405497b0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:9063
namespace ns_OutputFaceGenModelsToFile_ctor {
struct OutputFaceGenModelsToFile;

struct OutputFaceGenModelsToFile
{
	char pad00[0x208];
	unsigned __int64 pFile;
};

extern char str_BSFaceGenModelMap_contents[];
void NiBinaryStream_PutS(unsigned __int64, void*);

OutputFaceGenModelsToFile* OutputFaceGenModelsToFile_ctor(OutputFaceGenModelsToFile* apThis, unsigned __int64 apFile)
{
	apThis->pFile = apFile;
	NiBinaryStream_PutS(apFile, str_BSFaceGenModelMap_contents);
	return apThis;
}
}   // namespace ns_OutputFaceGenModelsToFile_ctor

// @f4 0x1405497e0  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:1705
// Constructs the NiBinaryStream base.  src: reasoned name
extern "C" void* NiBinaryStream_ctor(void* stream);

// Constructs the member stream at 0x210.  src: reasoned name
extern "C" void BSSystemFile_ctor_char(void* stream, void* path, uint32_t mode, uint32_t flags,
                              uint8_t a, uint64_t b, uint8_t c);

// The OutputInfoStream vtable installed by the constructor.  src: RTTI (class key)
extern "C" uint8_t OutputInfoStream_vftable[];

// The stream being built: the NiBinaryStream base, the member stream at 0x210 and a dword at 0x220.
// src: reasoned name
struct OutputInfoStream {
    void* vtable;         // 0x00
    char pad08[0x208];    // 0x08
    char member[0x10];    // 0x210
    uint32_t field220;    // 0x220
};

// Builds the output-info stream around the given path.  src: reasoned name
void* OutputInfoStream_Init(OutputInfoStream* self, void* path)
{
    NiBinaryStream_ctor(self);
    *(void**)self = OutputInfoStream_vftable;

    BSSystemFile_ctor_char(self->member, path, 1, 2, 0, 0, 0);

    self->field220 = 0;
    return self;
}

// @f4 0x1405498a0  bsscript/BSScriptPropertyTypeInfo.h:46
namespace ns_BSScript_PropertyTypeInfo_ctor_TESScriptFunctions_Console {
struct PropertyTypeInfo;

struct PropertyTypeInfo
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* kType; // +0x10
    int ePermissions; // +0x18
    uint8_t pad1c[0x4];
    void* kGetFunction; // +0x20
    void* kSetFunction; // +0x28
    unsigned int uiAutoVarIndex; // +0x30
    int uiUserFlags; // +0x34
    unsigned char m38; // +0x38
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor(void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_ctor_2(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BSScript_PropertyTypeInfo_ctor_TESScriptFunctions_Console(PropertyTypeInfo* apArg1)
{
    BSFixedString_ctor(apArg1);
    BSFixedString_ctor(&apArg1->m8);
    apArg1->kType = 0;
    (*(int*)&apArg1->kType) = 0;
    apArg1->ePermissions = 0;
    apArg1->kGetFunction = 0;
    apArg1->kSetFunction = 0;
    (&apArg1->uiAutoVarIndex)[0] = 0xffffffff;
    apArg1->uiUserFlags = 0;
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_ctor_2(&apArg1->m38, BSFixedString_QEmptyString_empty);
    return apArg1;
}
}   // namespace ns_BSScript_PropertyTypeInfo_ctor_TESScriptFunctions_Console

// @f4 0x140549920
namespace ns_SetPapyrusVarFunctor_ctor_TESScriptFunctions_Console {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);



struct SetPapyrusVarFunctor {
    RefCounted* pvm;
    BSFixedString str;
    uint64_t pValue;
};

extern "C" SetPapyrusVarFunctor* SetPapyrusVarFunctor_ctor(SetPapyrusVarFunctor* self, const SetPapyrusVarFunctor* other)
{
    self->pvm = other->pvm;
    RefCounted* p = other->pvm;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    BSFixedString_ctor_2(&self->str, &other->str);
    self->pValue = other->pValue;
    return self;
}
}   // namespace ns_SetPapyrusVarFunctor_ctor_TESScriptFunctions_Console

// @f4 0x140549a60  bsscript/BSScriptVariable.h:59
namespace ns_BSScript_Variable_ctor {
void BSScript_Variable_Assign(void*);

void* BSScript_Variable_ctor(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_Variable_Assign(apArg1);
    return apArg1;
}
}   // namespace ns_BSScript_Variable_ctor

// @f4 0x140549ab0  VC/IStream:88
namespace ns_std_basic_istream_Sentry_base_ctor {
extern "C" __declspec(dllimport) void* __stdcall imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(void* self);

struct std_basic_istream_Sentry_base_ctor_Struct {
    void* stream;
};

extern "C" std_basic_istream_Sentry_base_ctor_Struct* std_basic_istream_Sentry_base_ctor(std_basic_istream_Sentry_base_ctor_Struct* self, void* _Istr)
{
    self->stream = _Istr;
    void* vtable = *reinterpret_cast<void**>(_Istr);
    void* base = reinterpret_cast<uint8_t*>(_Istr) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtable) + 4);
    void* buf = imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(base);
    if (buf != nullptr) {
        void* s = self->stream;
        void* vt = *reinterpret_cast<void**>(s);
        void* b = reinterpret_cast<uint8_t*>(s) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vt) + 4);
        void* r = imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ(b);
        void* rvt = *reinterpret_cast<void**>(r);
        reinterpret_cast<void(*)(void*)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rvt) + 8))(r);
    }
    return self;
}
}   // namespace ns_std_basic_istream_Sentry_base_ctor

// @f4 0x140549b00  VC/IStream:111
namespace ns_std_basic_istream_sentry_ctor {
extern "C" void* imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ;
extern "C" void* imp_Ipfx_basic_istream_DU_char_traits_D_std_std_QEAA_N_N_Z;

struct Cls {
    void* stream;
    uint8_t unk08;
};

extern "C" Cls* std_basic_istream_sentry_ctor(Cls* self, void* _Istr, uint8_t _Noskip)
{
    self->stream = _Istr;
    void** vtbl = *reinterpret_cast<void***>(_Istr);
    void* ios = reinterpret_cast<uint8_t*>(_Istr) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtbl) + 4);
    typedef void* (__fastcall *RdbufFn)(void*);
    void* sb = reinterpret_cast<RdbufFn>(imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ)(ios);
    if (sb != nullptr) {
        void* s2 = self->stream;
        void** vtbl2 = *reinterpret_cast<void***>(s2);
        void* ios2 = reinterpret_cast<uint8_t*>(s2) + *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(vtbl2) + 4);
        void* sb2 = reinterpret_cast<RdbufFn>(imp_rdbuf_basic_ios_DU_char_traits_D_std_std_QEBAPEAV_basic_streambuf_DU_char_traits_D_std_2_XZ)(ios2);
        void** sbvtbl = *reinterpret_cast<void***>(sb2);
        reinterpret_cast<void(__fastcall*)(void*)>(sbvtbl[1])(sb2);
    }
    typedef bool (__fastcall *IpfxFn)(void*, uint8_t);
    bool result = reinterpret_cast<IpfxFn>(imp_Ipfx_basic_istream_DU_char_traits_D_std_std_QEAA_N_N_Z)(self->stream, _Noskip);
    self->unk08 = result;
    return self;
}
}   // namespace ns_std_basic_istream_sentry_ctor

// @f4 0x140549b70
namespace ns_BSScrapArray_BSTriShape_dtor {
struct BSTriShape;  // BSTriShape
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTriShape*, BSScrapArrayAllocator>
struct BSTriShapePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTriShape_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTriShapePtrArrayScrap::BSScrapArray_BSTriShape_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTriShape_dtor

// @f4 0x140549ba0
namespace ns_BSScrapArray_ForceReloadLoadingTask_dtor {
struct Anonymous_namespace_ForceReloadLoadingTask;  // `anonymous_namespace'::ForceReloadLoadingTask
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::ForceReloadLoadingTask*, BSScrapArrayAllocator>
struct Anonymous_namespace_ForceReloadLoadingTaskPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_ForceReloadLoadingTask_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_ForceReloadLoadingTaskPtrArrayScrap::BSScrapArray_ForceReloadLoadingTask_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_ForceReloadLoadingTask_dtor

// @f4 0x140549bd0
namespace ns_BSScrapArray_dtor_float_TESObjectREFR {
struct BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>, BSScrapArrayAllocator>
struct BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_float_TESObjectREFR();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatBSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSScrapArray_dtor_float_TESObjectREFR()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_dtor_float_TESObjectREFR
