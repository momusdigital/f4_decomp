// Functions of shared/tesforms/gameplay/TESScriptRunManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "types/TESObject.h"

// @f4 0x1405567e0  shared/tesforms/gameplay/TESScriptRunManager.cpp:831
class ScriptLocals {
public:
    ~ScriptLocals();
    void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
class TESGlobal;
struct SCRIPT_REFERENCED_OBJECT {
    char referenceName[16];
    TESForm* form;
    unsigned variableID;
};
struct SCRIPT_FUNCTION { const char* name; };
enum SCRIPT_OUTPUT { Reference = 0x1c };
class Script : public TESForm {
public:
    char scriptHeader[8];
    unsigned dataSize;
    char scriptInfo[0x40 - 0x2c];
    const char* data;
    ScriptLocals* CloneLocals();
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned, ScriptLocals*);
    bool IsCompiled() const { return (iFormFlags >> 3) & 1; }
};
class ScriptCompiler {
public:
    static SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT);
};
extern void CExpression_dtor(void*);
class CExpression {
public:
    CExpression();
    ~CExpression() { CExpression_dtor(this); }
    int m_ExpressionError;
    char m_Infix[512], m_Postfix[512];
    int m_charStack[65], m_operandStack[65];
};
class ScriptRunner {
    TESObjectREFR* m_currentContainer;
    TESObject* m_currentObject;
    ScriptLocals* m_currentVars;
    TESGlobal* m_global;
    Script* m_scriptRunning;
    int m_error, m_expError, m_ifNested, m_ifFlags[10];
protected:
    void ScriptError(Script*, const char*, ...);
    bool EvaluateLine(Script*, SCRIPT_OUTPUT, TESObjectREFR*, int&, unsigned, unsigned&, unsigned, bool, bool);
public:
    void Endian(Script* apScript);
};
extern unsigned iCurrentLine;

// src: PC_PDB_2019 0x1405567e0
void ScriptRunner::Endian(Script* apScript)
{
    if (!apScript || apScript->IsCompiled() || m_scriptRunning)
        return;
    m_scriptRunning = apScript;
    CExpression ce;
    m_ifNested = m_ifFlags[0] = 0;
    unsigned offset = 0;
    m_currentContainer = 0;
    m_currentObject = 0;
    ScriptLocals* cloned = apScript->CloneLocals();
    m_currentVars = cloned;
    iCurrentLine = 0;
    TESObjectREFR* owner = 0;
    unsigned iSkipLines = 0;
    for (; offset < apScript->dataSize; ) {
        ++iCurrentLine;
        m_global = 0;
        SCRIPT_OUTPUT expression = static_cast<SCRIPT_OUTPUT>(*reinterpret_cast<const short*>(apScript->data + offset));
        offset += 2;
        if (expression == Reference) {
            unsigned index = *reinterpret_cast<const short*>(apScript->data + offset);
            offset += 2;
            SCRIPT_REFERENCED_OBJECT* ref = apScript->GetReferencedObject(index, m_currentVars);
            if (ref && ref->form)
                owner = dynamic_cast<TESObjectREFR*>(ref->form);
            expression = static_cast<SCRIPT_OUTPUT>(*reinterpret_cast<const short*>(apScript->data + offset));
            offset += 2;
            if (!owner && (!ref || !ref->variableID)) {
                SCRIPT_FUNCTION* fn = ScriptCompiler::GetFunctionDef(expression);
                if (fn)
                    ScriptError(apScript, "Unknown reference object for function '%s'.  Execution of script '%s' stopped.", fn->name, apScript->GetFormEditorID());
                else
                    ScriptError(apScript, "Unknown reference object.  Execution of script '%s' stopped.", apScript->GetFormEditorID());
                apScript->dataSize = 0;
                break;
            }
        } else {
            owner = 0;
        }
        int iLineSize = *reinterpret_cast<const short*>(apScript->data + offset);
        offset += 2;
        if (!EvaluateLine(apScript, expression, owner, iLineSize, offset, iSkipLines, iCurrentLine, true, false)) {
            apScript->dataSize = 0;
            break;
        }
        offset += iLineSize;
    }
    delete cloned;
    m_scriptRunning = 0;
}
