// Functions of shared/tesforms/gameplay/TESScriptRunManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "ScriptLocals.h"
#include "SCRIPT_PARAMETER.h"
#include "types/TESFullName.h"
#include "types/SCRIPT_HEADER.h"
#include "types/TESObject.h"

// @f4 0x140556a50  shared/tesforms/gameplay/TESScriptRunManager.cpp:394
namespace ns_ScriptRunner_EvaluateLine {
struct HeapManager;

extern int MemoryManager_Instance_uiinitFence;
extern HeapManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(HeapManager* heap, int* initState);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, int alignment);

// Returns a block to the engine's heap.
inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// The engine's small heap string: the text pointer and its 16-bit length and capacity.
class BSString {
public:
    char* data;
    uint16_t size;
    uint16_t capacity;

    BSString() : data(0), size(0), capacity(0) {}
    ~BSString()
    {
        if (data)
            HeapFree(data);
    }
};

int FormatBSString(BSString* text, const char* format, ...);

class TESObjectREFR;

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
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
    virtual bool AddChange(uint32_t changeFlags);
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
    virtual TESObjectREFR* IsReference();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;

    bool IsTemporary() const { return ((formFlags >> 14) & 1) != 0; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESGlobal : public TESForm {
public:
    BSString formEditorID;
    float value;
};


class TESObjectCELL : public TESForm {
public:
    TESFullName fullName;
    BSSpinLock grassCreateLock;
    BSSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
};

class TESObjectREFR : public TESForm {
public:
    uint8_t m_scriptRunning[0x98];
    TESObjectCELL* parentCell;
};


class Script : public TESForm {
public:
    SCRIPT_HEADER header;
    char* text;
    char* data;
};



struct SCRIPT_REFERENCED_OBJECT {
    BSString editorID;
    TESForm* form;
    uint32_t variableID;
};

typedef bool ExecuteFunction_t(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                               TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& returnValue,
                               uint32_t& offset);

struct SCRIPT_FUNCTION {
    const char* functionName;
    const char* shortName;
    int32_t output;
    const char* helpString;
    bool referenceFunction;
    uint16_t paramCount;
    SCRIPT_PARAMETER* parameters;
    ExecuteFunction_t* executeFunction;
    void* compileFunction;
    void* conditionFunction;
    bool editorFilter;
    bool invalidatesCellList;
};

struct CExpression;
CExpression* CExpression_ctor(CExpression* expression);
void CExpression_dtor(CExpression* expression);

// The script expression evaluator: the error code, the expression text and the two evaluation stacks.
struct CExpression {
    CExpression() { CExpression_ctor(this); }
    ~CExpression() { CExpression_dtor(this); }

    int m_eExpressionError;
    char m_sExpression[0x200];
    char m_sExpressionBuffer[0x200];
    uint32_t m_kOperators[64];
    int m_iOperatorTop;
    uint64_t m_kOperands[32];
    int m_iOperandTop;
};

struct ScriptRunner {
    TESObjectREFR* m_currentContainer;
    TESObject* m_currentObject;
    ScriptLocals* m_currentVars;
    TESGlobal* m_currentInfo;
    Script* m_scriptRunning;
    int m_error;
    int m_expError;
    int m_ifNested;
    int m_ifFlags[10];
    bool m_bScriptErrorFound;
    bool m_bStopObjectScriptExecution;
};

enum SCRIPT_OUTPUT {
    SCRIPT_OUTPUT_FLOW_BEGIN = 16,
    SCRIPT_OUTPUT_FLOW_END = 17,
    SCRIPT_OUTPUT_FLOW_SET = 21,
    SCRIPT_OUTPUT_FLOW_IF = 22,
    SCRIPT_OUTPUT_FLOW_ELSE = 23,
    SCRIPT_OUTPUT_FLOW_ELSEIF = 24,
    SCRIPT_OUTPUT_FLOW_ENDIF = 25,
    SCRIPT_OUTPUT_FLOW_REFERENCE_FUNCTION = 28,
    SCRIPT_OUTPUT_FLOW_SCRIPTNAME = 29,
    SCRIPT_OUTPUT_FLOW_RETURN = 30,
    SCRIPT_OUTPUT_FUNCTION_MESSAGE = 0x1059
};

enum {
    kScriptIfActiveFlag = 1,
    kScriptIfConditionPassedFlag = 2,
    kScriptErrorExpression = 6,
    kScriptBlockCount = 36,
    kCellStateAttached = 8
};

const uint32_t kChangeScriptVariables = 0x80000000;

extern SCRIPT_FUNCTION scriptBlocks[];

bool Script_ParseParameters(const SCRIPT_PARAMETER* parameters, const char* data, uint32_t* offset, TESObjectREFR* reference,
                   TESObjectREFR* container, Script* script, ScriptLocals* locals, ...);
SCRIPT_REFERENCED_OBJECT* Script_GetReferencedObject(Script* script, int referenceID, ScriptLocals* locals);
float CExpression_Eval(CExpression* expression, const char* data, TESObjectREFR* owner, TESObjectREFR* container,
                    Script* script, ScriptLocals* locals, int size, bool endian);
void ScriptLocals_SetVariable(ScriptLocals* locals, int variableID, float value);
bool Script_GetValue(float& value, const char* data, uint32_t* offset, TESObjectREFR* owner, TESObjectREFR* container,
                   Script* script, ScriptLocals* locals, bool endian);
SCRIPT_FUNCTION* ScriptCompiler_GetFunctionDef(int opcode);

// Runs one compiled script line: a BEGIN block, SET, the IF/ELSEIF/ELSE/ENDIF flow, or a script function call.
bool ScriptRunner_EvaluateLine(ScriptRunner* runner, Script* apScript, SCRIPT_OUTPUT aeExp, TESObjectREFR* apFunctionOwner,
                   int& aiLineSize, uint32_t auiDataOffset, uint32_t& aiSkipLines, uint32_t auiCurrentLine, bool abEndian,
                   bool abActionInit)
{
    uint32_t uiCurrentOffset = auiDataOffset;
    const char* data = apScript->data;
    if (aeExp == SCRIPT_OUTPUT_FLOW_BEGIN) {
        int blockID = *reinterpret_cast<const short*>(data + uiCurrentOffset);
        uiCurrentOffset += 2;
        if (blockID < 0 || blockID >= kScriptBlockCount)
            return false;
        int skipSize = *reinterpret_cast<const int*>(data + uiCurrentOffset);
        uiCurrentOffset += 4;
        const SCRIPT_PARAMETER* blockParams = scriptBlocks[blockID].parameters;
        ExecuteFunction_t* blockExecute = scriptBlocks[blockID].executeFunction;
        if (abEndian) {
            if (blockParams && aiLineSize)
                Script_ParseParameters(blockParams, data, &uiCurrentOffset, apFunctionOwner, runner->m_currentContainer, apScript,
                              runner->m_currentVars);
        } else {
            if (scriptBlocks[blockID].referenceFunction && !apFunctionOwner)
                return false;
            float result;
            if (!blockExecute || !blockExecute(blockParams, data, apFunctionOwner, runner->m_currentContainer, apScript,
                                               runner->m_currentVars, result, uiCurrentOffset))
                return false;
            if (!result || abActionInit)
                aiLineSize += skipSize;
        }
    } else if (!abActionInit) {
        switch (aeExp) {
        case SCRIPT_OUTPUT_FLOW_BEGIN:
        case SCRIPT_OUTPUT_FLOW_END:
            break;
        case SCRIPT_OUTPUT_FLOW_SET: {
            char varType = data[uiCurrentOffset];
            uiCurrentOffset++;
            short variableID = 0;
            ScriptLocals* currentVars = runner->m_currentVars;
            SCRIPT_REFERENCED_OBJECT* referencedObject = 0;
            switch (varType) {
            case 'G':
            case 'r': {
                short referenceID = *reinterpret_cast<const short*>(data + uiCurrentOffset);
                uiCurrentOffset += 2;
                if (varType == 'r') {
                    varType = data[uiCurrentOffset];
                    uiCurrentOffset++;
                }
                referencedObject = Script_GetReferencedObject(apScript, referenceID, runner->m_currentVars);
                if (!abEndian) {
                    if (varType != 'r' && referencedObject && referencedObject->form) {
                        if (!currentVars)
                            return false;
                    } else
                        return false;
                }
            } break;
            }
            switch (varType) {
            case 'G':
                break;
            default:
                variableID = *reinterpret_cast<const short*>(data + uiCurrentOffset);
                uiCurrentOffset += 2;
                break;
            }
            short expressionSize = *reinterpret_cast<const short*>(data + uiCurrentOffset);
            uiCurrentOffset += 2;
            CExpression expression;
            float value = CExpression_Eval(&expression, data + uiCurrentOffset, apFunctionOwner, runner->m_currentContainer,
                                        apScript, runner->m_currentVars, expressionSize, abEndian);
            uiCurrentOffset += expressionSize;
            if (expression.m_eExpressionError) {
                apScript->header.dataSize = 0;
                return false;
            }
            if (!abEndian) {
                if (varType == 'G') {
                    if (referencedObject && referencedObject->form)
                        static_cast<TESGlobal*>(referencedObject->form)->value = value;
                    else {
                        return false;
                    }
                } else {
                    if (currentVars) {
                        switch (varType) {
                        case 'f':
                        case 'l':
                        case 's':
                            ScriptLocals_SetVariable(currentVars, variableID, value);
                            break;
                        }
                        if ((referencedObject && referencedObject->form) || apFunctionOwner) {
                            TESObjectREFR* changedReference = 0;
                            if (referencedObject) {
                                if (referencedObject->form)
                                    changedReference = referencedObject->form->IsReference();
                            } else
                                changedReference = apFunctionOwner;
                            if (changedReference && !changedReference->IsTemporary()) {
                                TESObjectCELL* cell = changedReference->parentCell;
                                if (!cell || cell->cellState != kCellStateAttached)
                                    changedReference->AddChange(kChangeScriptVariables);
                            }
                        }
                    } else {
                        return false;
                    }
                }
            }
            break;
        }
        case SCRIPT_OUTPUT_FLOW_IF:
            if (runner->m_ifFlags[runner->m_ifNested])
                runner->m_ifNested++;
            runner->m_ifFlags[runner->m_ifNested] = kScriptIfActiveFlag;
        case SCRIPT_OUTPUT_FLOW_ELSEIF: {
            short skipCount = *reinterpret_cast<const short*>(data + uiCurrentOffset);
            uiCurrentOffset += 2;
            short conditionSize = *reinterpret_cast<const short*>(data + uiCurrentOffset);
            uiCurrentOffset += 2;
            CExpression condition;
            if (abEndian) {
                CExpression_Eval(&condition, data + uiCurrentOffset, apFunctionOwner, runner->m_currentContainer, apScript,
                              runner->m_currentVars, conditionSize, abEndian);
                runner->m_ifFlags[runner->m_ifNested] |= kScriptIfConditionPassedFlag;
            } else {
                if (!(runner->m_ifFlags[runner->m_ifNested] & kScriptIfConditionPassedFlag) &&
                    CExpression_Eval(&condition, data + uiCurrentOffset, apFunctionOwner, runner->m_currentContainer, apScript,
                                  runner->m_currentVars, conditionSize, abEndian))
                    runner->m_ifFlags[runner->m_ifNested] |= kScriptIfConditionPassedFlag;
                else
                    aiSkipLines += skipCount;
            }
            if (condition.m_eExpressionError) {
                runner->m_error = kScriptErrorExpression;
                apScript->header.dataSize = 0;
                runner->m_expError = condition.m_eExpressionError;
                return false;
            }
            uiCurrentOffset += conditionSize;
            break;
        }
        case SCRIPT_OUTPUT_FLOW_ELSE: {
            short skipCount = *reinterpret_cast<const short*>(data + uiCurrentOffset);
            uiCurrentOffset += 2;
            if (!(runner->m_ifFlags[runner->m_ifNested] & kScriptIfConditionPassedFlag))
                runner->m_ifFlags[runner->m_ifNested] |= kScriptIfConditionPassedFlag;
            else if (!abEndian)
                aiSkipLines += skipCount;
            break;
        }
        case SCRIPT_OUTPUT_FLOW_ENDIF:
            runner->m_ifFlags[runner->m_ifNested] = 0;
            if (runner->m_ifNested)
                runner->m_ifNested--;
            break;
        case SCRIPT_OUTPUT_FLOW_REFERENCE_FUNCTION:
        case SCRIPT_OUTPUT_FLOW_SCRIPTNAME:
            break;
        case SCRIPT_OUTPUT_FLOW_RETURN:
            if (abEndian)
                break;
        default: {
            const SCRIPT_FUNCTION* function = ScriptCompiler_GetFunctionDef(aeExp);
            if (!function) {
                BSString message;
                FormatBSString(&message, "Unable to find function definition for command %d in script '%s'.", aeExp,
                               apScript->GetFormEditorID());
                return false;
            }
            const SCRIPT_PARAMETER* blockParams = function->parameters;
            if (function->referenceFunction && !apFunctionOwner && !abEndian) {
                BSString message;
                FormatBSString(&message, "Script '%s', line %u: Function '%s' requires a reference.",
                               apScript->GetFormEditorID(), auiCurrentLine, function->functionName);
                return false;
            }
            if (abEndian) {
                if (blockParams && aiLineSize) {
                    Script_ParseParameters(blockParams, data, &uiCurrentOffset, apFunctionOwner, runner->m_currentContainer, apScript,
                                  runner->m_currentVars);
                    if (aeExp == SCRIPT_OUTPUT_FUNCTION_MESSAGE) {
                        short valueCount = *reinterpret_cast<const short*>(data + uiCurrentOffset);
                        uiCurrentOffset += 2;
                        for (short valueIndex = 0; valueIndex < valueCount; valueIndex++) {
                            float expressionValue;
                            Script_GetValue(expressionValue, data, &uiCurrentOffset, apFunctionOwner, runner->m_currentContainer,
                                          apScript, runner->m_currentVars, true);
                        }
                    }
                }
            } else {
                ExecuteFunction_t* blockExecute = function->executeFunction;
                if (function->invalidatesCellList)
                    runner->m_bStopObjectScriptExecution = true;
                float result;
                if (!blockExecute || !blockExecute(blockParams, data, apFunctionOwner, runner->m_currentContainer,
                                                   apScript, runner->m_currentVars, result, uiCurrentOffset))
                    return false;
            }
        }
        }
    }
    return true;
}
}   // namespace ns_ScriptRunner_EvaluateLine
