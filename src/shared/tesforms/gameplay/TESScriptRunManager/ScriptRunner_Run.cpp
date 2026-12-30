#include "f4_common.h"
#include "MemoryManager.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include "types/TESObject.h"
#include "types/SCRIPT_HEADER.h"
#include "types/SCRIPT_EFFECT_DATA.h"
#include "types/SCRIPT_FUNCTION.h"

class CExpression;
class TESGlobal;

extern "C" {
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const char str_Unknown_reference_object_for_function_s[];
extern const char str_Unknown_reference_object_Execution_of_sc[];

void CExpression_dtor(CExpression* expression);
void ScriptLocals_dtor(ScriptLocals* locals);
void ScriptLocals_ClearActionFlags(ScriptLocals* locals);
void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);
void* __RTDynamicCast(void* object, long offset, void* fromType, void* toType, int isReference);
}

extern __declspec(thread) TESObjectREFR* Script_pScopeRef;

// src: reasoned names for the embedded reference and end of execution
enum SCRIPT_OUTPUT
{
    FLOW_REFERENCE_FUNCTION = 0x1C,
    FLOW_RETURN = 0x1E
};

enum SCRIPT_ERROR : int;
enum EXPRESSION_ERROR : int;



// src: modding community (legacy script reference list)
struct SCRIPT_REFERENCED_OBJECT
{
    struct
    {
        char* text;
        unsigned short length;
        unsigned short capacity;
    } editorID;
    TESForm* pForm;
    unsigned int uiVariableID;
};


// src: PC_PDB_2019 0x1404e2350 (compiled script fields named for their use)
class Script : public TESForm
{
public:
    SCRIPT_HEADER m_header;
    char* m_text;
    char* m_data;

    ScriptLocals* CloneLocals();
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int auiRefObjectIndex, ScriptLocals* apLocals);
};

// src: PC_PDB_2019 0x1404eb800
class ScriptCompiler
{
public:
    static SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT aeOutput);
};

// src: PC_PDB_2019 0x1404c49f0 (parser members named for their roles)
class CExpression
{
public:
    CExpression();

private:
    EXPRESSION_ERROR m_expressionError;
    char m_infix[512];
    char m_postfix[512];
    struct
    {
        int items[64];
        int top;
    } m_charStack;
    struct
    {
        struct
        {
            char type;
            union
            {
                int integer;
                float real;
            } value;
        } items[32];
        int top;
    } m_operandStack;
};

// src: PC_PDB_2019 0x140556190
class ScriptRunner
{
public:
    bool Run(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars,
             TESObjectREFR* apOwnerContainer, bool abIsPartialScript, bool abScriptEffectStart,
             bool abScriptEffectFinish, float afSecondsElapsed);

protected:
    bool EvaluateLine(Script* apScript, SCRIPT_OUTPUT aeOutput, TESObjectREFR* apReferencedRef,
                      int& aiLineSize, unsigned int auiDataOffset, unsigned int& auiSkipLines,
                      unsigned int auiCurrentLine, bool abBuildingActionList, bool abCheckingActionFlags);
    void ScriptError(Script* apScript, const char* apFormat, ...);

private:

    TESObjectREFR* m_currentContainer;
    TESObject* m_currentObject;
    ScriptLocals* m_currentVars;
    TESGlobal* m_global;
    Script* m_scriptRunning;
    SCRIPT_ERROR m_error;
    EXPRESSION_ERROR m_expError;
    int m_ifNested;
    int m_ifFlags[10];
    bool m_bScriptErrorFound;
    bool m_bStopObjectScriptExecution;
};


// src: PC_PDB_2019 0x140556190
bool ScriptRunner::Run(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars,
                       TESObjectREFR* apOwnerContainer, bool abIsPartialScript, bool abScriptEffectStart,
                       bool abScriptEffectFinish, float afSecondsElapsed)
{
    m_bStopObjectScriptExecution = false;

    if (apScript == nullptr)
        return false;

    // Q14: The compiled-form test uses the shifted low byte.
    unsigned char ucFormFlags = static_cast<unsigned char>(apScript->iFormFlags >> 3);
    if ((ucFormFlags & 1) == 0 || m_scriptRunning != nullptr)
        return false;

    m_scriptRunning = apScript;

    CExpression ce;

    m_currentContainer = apOwnerContainer;

    ScriptLocals* pNewLocals = nullptr;

    m_ifNested = 0;
    m_ifFlags[0] = 0;

    unsigned int uiOffset = 0;

    if (apOwnerObject != nullptr)
        m_currentObject = reinterpret_cast<TESObject*>(apOwnerObject->data.pObjectReference);
    else
        m_currentObject = nullptr;

    if (apOwnerVars != nullptr)
    {
        m_currentVars = apOwnerVars;
    }
    else
    {
        pNewLocals = apScript->CloneLocals();
        m_currentVars = pNewLocals;
    }

    if (apScript->m_header.bIsMagicEffectScript)
    {
        if (m_currentVars->m_pScriptEffectData == nullptr)
            m_currentVars->m_pScriptEffectData = new SCRIPT_EFFECT_DATA;

        m_currentVars->m_pScriptEffectData->m_bScriptEffectStart = abScriptEffectStart;
        m_currentVars->m_pScriptEffectData->m_bScriptEffectFinish = abScriptEffectFinish;
        m_currentVars->m_pScriptEffectData->m_fSecondsElapsed = afSecondsElapsed;
    }

    // Q14: Keep the loop counter and the state passed by reference to EvaluateLine.
    unsigned int iSkipLines;
    memset(&iSkipLines, 0, sizeof(iSkipLines));
    unsigned int uiSkipLines = iSkipLines;
    TESObjectREFR* pReferencedRef = nullptr;
    bool bScriptStopped = false;
    unsigned int auiCurrentLine = 0;
    int iLineSize;

    while (uiOffset < apScript->m_header.dataSize)
    {
        m_global = nullptr;

        ++auiCurrentLine;

        SCRIPT_OUTPUT eOutput = static_cast<SCRIPT_OUTPUT>(*reinterpret_cast<const short*>(apScript->m_data + uiOffset));

        bool bSkipLine = uiSkipLines != 0;

        uiOffset += 2;

        if (eOutput == FLOW_REFERENCE_FUNCTION)
        {
            unsigned int uiRefObjectIndex = static_cast<unsigned int>(*reinterpret_cast<const short*>(apScript->m_data + uiOffset));
            bool bIsVariable = false;
            uiOffset += 2;

            if (!bSkipLine)
            {
                SCRIPT_REFERENCED_OBJECT* pRefObject = apScript->GetReferencedObject(uiRefObjectIndex, m_currentVars);
                if (pRefObject != nullptr)
                {
                    bIsVariable = pRefObject->uiVariableID > 0;
                    if (pRefObject->pForm != nullptr)
                        pReferencedRef = static_cast<TESObjectREFR*>(__RTDynamicCast(pRefObject->pForm, 0, TESForm_RTTI_Type_Descriptor,
                                                                        TESObjectREFR_RTTI_Type_Descriptor, 0));
                }
            }

            eOutput = static_cast<SCRIPT_OUTPUT>(*reinterpret_cast<const short*>(apScript->m_data + uiOffset));
            uiOffset += 2;

            if (!bSkipLine && pReferencedRef == nullptr && !bIsVariable)
            {
                SCRIPT_FUNCTION* pFunctionDef = ScriptCompiler::GetFunctionDef(eOutput);
                if (pFunctionDef != nullptr)
                    ScriptError(apScript, str_Unknown_reference_object_for_function_s, pFunctionDef->pFunctionName,
                                             apScript->GetFormEditorID());
                else
                    ScriptError(apScript, str_Unknown_reference_object_Execution_of_sc, apScript->GetFormEditorID());

                apScript->m_header.dataSize = 0;
                break;
            }
        }
        else
        {
            pReferencedRef = nullptr;
        }

        int lineSize = *reinterpret_cast<const short*>(apScript->m_data + uiOffset);
        iLineSize = lineSize;
        uiOffset += 2;

        if (uiSkipLines != 0)
        {
            iSkipLines = --uiSkipLines;
        }
        else
        {
            if (eOutput == FLOW_RETURN)
                break;

            if (pReferencedRef == nullptr)
                pReferencedRef = Script_pScopeRef;

            if (!EvaluateLine(apScript, eOutput, pReferencedRef, iLineSize, uiOffset, iSkipLines,
                              auiCurrentLine, false, false))
            {
                bScriptStopped = true;
                break;
            }

            lineSize = iLineSize;
            uiSkipLines = iSkipLines;
        }

        uiOffset += lineSize;
    }

    if (!abIsPartialScript && !bScriptStopped)
        ScriptLocals_ClearActionFlags(m_currentVars);

    if (pNewLocals != nullptr)
    {
        ScriptLocals_dtor(pNewLocals);

        // Q14: Expand the singleton access before deallocating the cloned locals.
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(pNewLocals, false);
    }

    bool bStopObjectScriptExecution = m_bStopObjectScriptExecution;

    m_scriptRunning = nullptr;

    CExpression_dtor(&ce);

    return bStopObjectScriptExecution;
}

