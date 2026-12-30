// Functions of shared/tesforms/gameplay/TESScriptRunManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include <cstdarg>
#include <cstdio>
#include "MemoryManager.h"
#include <algorithm>
#include <intrin.h>
#include <cstdint>
#include <cstring>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "types/TESObject.h"
#include "types/ExpressionOperand.h"
#include "types/SCRIPT_FUNCTION.h"
#include "types/ScriptRunner.h"

// @f4 0x140556530  shared/tesforms/gameplay/TESScriptRunManager.cpp:227
namespace ns_ScriptRunner_InitActionList {
class TESGlobal;

// src: PC_PDB_2019 callee signature and reasoned layout of a script reference.
struct SCRIPT_REFERENCED_OBJECT
{
    char editorID[16];
    TESForm* form;
    unsigned int variableIndex;
};

// src: Reasoned name for the script header and its bytecode length.
struct SCRIPT_HEADER
{
    unsigned int variableCount;
    unsigned int referenceCount;
    unsigned int dataLength;
    unsigned int lastID;
    bool isQuestScript;
    bool isMagicEffectScript;
    bool isCompiled;
};

// src: PC_PDB_2019 base and callee signature. The bytecode fields follow the script header.
class Script : public TESForm
{
public:
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int index, ScriptLocals* locals);

    SCRIPT_HEADER header;
    char* text;
    const char* data;
};

// src: PDB 1.10.155 expression parser types and working buffers.
enum EXPRESSION_ERROR : int;
enum EXPRESSION_OPERATORS : int;


template <class T, int Capacity>
struct Stack
{
    T items[Capacity];
    int top;
};

class CExpression;
void CExpression_dtor(CExpression* expression);

class CExpression
{
public:
    CExpression();

private:
    EXPRESSION_ERROR m_ExpressionError;
    char m_Infix[512];
    char m_Postfix[512];
    Stack<EXPRESSION_OPERATORS, 64> m_charStack;
    Stack<ExpressionOperand, 32> m_operandStack;
};

// src: PC_PDB_2019 callee signature. The opcodes identify begin blocks and explicit references.
enum SCRIPT_OUTPUT
{
    kBeginBlock = 0x10,
    kReference = 0x1c
};

// src: Reasoned names for the command descriptor and its block execution callback.
struct SCRIPT_FUNCTION
{
    typedef bool (*Execute)(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                            Script*, ScriptLocals*, float&, unsigned int&);

    const char* name;
    const char* shortName;
    unsigned int opcode;
    const char* helpText;
    bool needsParent;
    unsigned short parameterCount;
    const SCRIPT_PARAMETER* parameters;
    Execute execute;
    void (*parse)();
    void (*evaluate)();
    unsigned int flags;
};

extern SCRIPT_FUNCTION scriptBlocks[];
extern const char str_Unknown_reference_object_for_function_s[];
extern const char str_Unknown_reference_object_Execution_of_sc[];

// src: PC_PDB_2019 GetFunctionDef declaration.
class ScriptCompiler
{
public:
    static SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT opcode);
};

enum SCRIPT_ERROR : int;

// src: PC_PDB_2019 ScriptRunner layout.
class ScriptRunner
{
public:
    bool InitActionList(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars);

protected:
    void ScriptError(Script* script, const char* format, ...);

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

// src: PC_PDB_2019 0x140556530
bool ScriptRunner::InitActionList(Script* apScript, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerVars)
{
    if (!apScript)
        return false;

    // src: Reasoned name for the form flag that gates execution of compiled scripts.
    const unsigned char initializedFlag = static_cast<unsigned char>(apScript->iFormFlags >> 3);
    if (!(initializedFlag & 1) || m_scriptRunning)
        return false;

    m_scriptRunning = apScript;
    CExpression ce;

    // src: Reasoned names for the bytecode cursor, line metadata and command context.
    unsigned int offset = 0;
    if (apOwnerObject)
        m_currentObject = reinterpret_cast<TESObject*>(apOwnerObject->data.pObjectReference);
    else
        m_currentObject = nullptr;
    m_currentVars = apOwnerVars;
    TESObjectREFR* target = nullptr;
    int linesToSkip = 0;

    while (offset < apScript->header.dataLength)
    {
        m_global = nullptr;
        const char* data = apScript->data;
        const bool skipping = linesToSkip != 0;
        SCRIPT_OUTPUT opcode = static_cast<SCRIPT_OUTPUT>(*reinterpret_cast<const short*>(data + offset));
        offset += sizeof(short);

        if (opcode == kReference)
        {
            const int referenceIndex = *reinterpret_cast<const short*>(data + offset);
            bool localReference = false;
            offset += sizeof(short);
            if (!skipping)
            {
                SCRIPT_REFERENCED_OBJECT* reference = apScript->GetReferencedObject(referenceIndex, m_currentVars);
                if (reference)
                {
                    localReference = reference->variableIndex > 0;
                    TESForm* form = reference->form;
                    if (form)
                        target = dynamic_cast<TESObjectREFR*>(form);
                }
            }

            data = apScript->data;
            opcode = static_cast<SCRIPT_OUTPUT>(*reinterpret_cast<const short*>(data + offset));
            offset += sizeof(short);
            if (!skipping && !target && !localReference)
            {
                SCRIPT_FUNCTION* function = ScriptCompiler::GetFunctionDef(opcode);
                if (function)
                    ScriptError(apScript, str_Unknown_reference_object_for_function_s, function->name, apScript->GetFormEditorID());
                else
                    ScriptError(apScript, str_Unknown_reference_object_Execution_of_sc, apScript->GetFormEditorID());
                apScript->header.dataLength = 0;
                break;
            }
        }
        else
        {
            target = nullptr;
        }

        int lineLength = *reinterpret_cast<const short*>(data + offset);
        offset += sizeof(short);
        if (linesToSkip)
        {
            --linesToSkip;
        }
        else
        {
            unsigned int argumentOffset = offset;
            TESObjectREFR* executionTarget = target;
            if (!executionTarget)
                executionTarget = apOwnerObject;
            target = executionTarget;

            if (opcode == kBeginBlock)
            {
                const int block = *reinterpret_cast<const short*>(data + argumentOffset);
                argumentOffset += sizeof(short);
                if (static_cast<unsigned int>(block) > 35)
                    break;

                const int bodyLength = *reinterpret_cast<const int*>(data + argumentOffset);
                argumentOffset += sizeof(int);
                SCRIPT_FUNCTION::Execute execute = scriptBlocks[block].execute;
                if (scriptBlocks[block].needsParent && !target)
                    break;
                if (!execute)
                    break;

                float result;
                if (execute(scriptBlocks[block].parameters, data, executionTarget, m_currentContainer, apScript,
                            m_currentVars, result, argumentOffset))
                {
                    lineLength += bodyLength;
                    for (int i = 0; i < 0; ++i) {} // Q14: never-run loop, kept for the alignment of the next block
                }
                else
                    break;
            }
        }
        offset += lineLength;
    }

    m_scriptRunning = nullptr;
    CExpression_dtor(&ce);
    return true;
}
}   // namespace ns_ScriptRunner_InitActionList

// @f4 0x1405571c0  shared/tesforms/gameplay/TESScriptRunManager.cpp:318
#pragma push_macro("V")
namespace ns_ScriptRunner_GetNextLine {
// src: PC_PDB_2019 0x1405571c0
// Reads the next script opcode, optional reference, and line size from the
// compiled data stream; resolves a reference object when not skipping.

enum SCRIPT_OUTPUT
{
	SCRIPT_OUTPUT_FLOW_REFERENCE_FUNCTION = 28
};

enum SCRIPT_ERROR
{
	SCRIPT_ERROR_NONE = 0
};

enum EXPRESSION_ERROR
{
	EXPRESSION_ERROR_NONE = 0
};

class TESGlobal;
class TESForm;

struct SCRIPT_REFERENCED_OBJECT
{
	unsigned char _pad00[0x10];
	TESForm* pForm;
	unsigned int m_uiFormID;
};


class ScriptCompiler
{
public:
	static SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT aeExpression);
};

class TESForm
{
public:
#define V(n) virtual void* _pad##n()
	V(0); V(1); V(2); V(3); V(4); V(5); V(6); V(7); V(8); V(9);
	V(10); V(11); V(12); V(13); V(14); V(15); V(16); V(17); V(18); V(19);
	V(20); V(21); V(22); V(23); V(24); V(25); V(26); V(27); V(28); V(29);
	V(30); V(31); V(32); V(33); V(34); V(35); V(36); V(37); V(38); V(39);
	V(40); V(41); V(42); V(43); V(44); V(45); V(46); V(47); V(48); V(49);
	V(50); V(51); V(52); V(53); V(54); V(55); V(56); V(57);
#undef V
	virtual const char* GetName();

	unsigned char _pad08[8];
	unsigned int uiFormFlags;
};

class Script : public TESForm
{
public:
	SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int aiIndex, ScriptLocals* apScriptLocals);

	unsigned char _pad18[0x10];
	unsigned int dataSize;
	unsigned char _pad2c[0x14];
	char* m_data;
};

extern const char str_Unknown_reference_object_for_function_s_global[];
extern const char str_Unknown_reference_object_Execution_of_sc_global[];

class ScriptRunner
{
public:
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

protected:
	bool GetNextLine(
		Script* apScript,
		SCRIPT_OUTPUT& aeNextExp,
		unsigned int& auiDataOffset,
		int& aiLineSize,
		TESObjectREFR** appRefObject,
		bool abSkip);
	void ScriptError(Script* apScript, const char* text, ...);
};

bool ScriptRunner::GetNextLine(
	Script* apScript,
	SCRIPT_OUTPUT& aeNextExp,
	unsigned int& auiDataOffset,
	int& aiLineSize,
	TESObjectREFR** appRefObject,
	bool abSkip)
{
	aiLineSize = 0;
	aeNextExp = static_cast<SCRIPT_OUTPUT>(
		*reinterpret_cast<short*>(apScript->m_data + auiDataOffset));
	auiDataOffset += 2;

	if (aeNextExp == SCRIPT_OUTPUT_FLOW_REFERENCE_FUNCTION)
	{
		bool bIsRefVar = false;
		int iRefIndex = *reinterpret_cast<short*>(apScript->m_data + auiDataOffset);
		auiDataOffset += 2;

		if (!abSkip)
		{
			SCRIPT_REFERENCED_OBJECT* pScriptRefObj =
				apScript->GetReferencedObject(static_cast<unsigned int>(iRefIndex), m_currentVars);
			if (pScriptRefObj)
			{
				unsigned int uiFormID = pScriptRefObj->m_uiFormID;
				TESForm* pForm = pScriptRefObj->pForm;
				bIsRefVar = uiFormID > 0;
				if (pForm)
					*appRefObject = dynamic_cast<TESObjectREFR*>(pForm);
			}
		}

		aeNextExp = static_cast<SCRIPT_OUTPUT>(
			*reinterpret_cast<short*>(apScript->m_data + auiDataOffset));
		auiDataOffset += 2;

		if (!abSkip && !*appRefObject && !bIsRefVar)
		{
			SCRIPT_FUNCTION* pFunctionDef = ScriptCompiler::GetFunctionDef(aeNextExp);
			if (pFunctionDef)
			{
				ScriptError(
					apScript,
					str_Unknown_reference_object_for_function_s_global,
					pFunctionDef->pFunctionName,
					apScript->GetName());
			}
			else
			{
				ScriptError(apScript, str_Unknown_reference_object_Execution_of_sc_global, apScript->GetName());
			}
			return false;
		}
	}
	else
	{
		*appRefObject = 0;
	}

	aiLineSize = *reinterpret_cast<short*>(apScript->m_data + auiDataOffset);
	auiDataOffset += 2;
	return true;
}
}   // namespace ns_ScriptRunner_GetNextLine
#pragma pop_macro("V")

// @f4 0x140557340  shared/tesforms/gameplay/TESScriptRunManager.cpp:904
namespace ns_ScriptRunner_EndianNextLine {
// src: PC_PDB_2019 0x140557340

enum SCRIPT_OUTPUT {
    SCRIPT_OUTPUT_REF = 0x1c
};

class TESForm {
public:
    virtual void unk00();
};


class Script : public TESForm {
public:
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void fn20();
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual void fn90();
    virtual void fn98();
    virtual void fna0();
    virtual void fna8();
    virtual void fnb0();
    virtual void fnb8();
    virtual void fnc0();
    virtual void fnc8();
    virtual void fnd0();
    virtual void fnd8();
    virtual void fne0();
    virtual void fne8();
    virtual void fnf0();
    virtual void fnf8();
    virtual void fn100();
    virtual void fn108();
    virtual void fn110();
    virtual void fn118();
    virtual void fn120();
    virtual void fn128();
    virtual void fn130();
    virtual void fn138();
    virtual void fn140();
    virtual void fn148();
    virtual void fn150();
    virtual void fn158();
    virtual void fn160();
    virtual void fn168();
    virtual void fn170();
    virtual void fn178();
    virtual void fn180();
    virtual void fn188();
    virtual void fn190();
    virtual void fn198();
    virtual void fn1a0();
    virtual void fn1a8();
    virtual void fn1b0();
    virtual void fn1b8();
    virtual void fn1c0();
    virtual void fn1c8();
    virtual void* GetFormEditorID();
    uint8_t unk08[0x38];
    uint8_t* pData;
};

struct SCRIPT_REFERENCED_OBJECT {
    void* vtbl;
    uint8_t unk08[0x8];
    TESForm* pForm;
    int32_t uiVariableID;
};


class ScriptRunner {
public:
    uint8_t unk00[0x10];
    ScriptLocals* m_currentVars;

protected:
    bool EndianNextLine(Script* apScript, SCRIPT_OUTPUT& aeNextExp, unsigned int& auiDataOffset, int& aiLineSize, TESObjectREFR** appRefObject);
};

extern const char str_Unknown_reference_object_for_function_s[];
extern const char str_Unknown_reference_object_Execution_of_sc[];

SCRIPT_REFERENCED_OBJECT* Script_GetReferencedObject(Script*, int32_t, void*);
SCRIPT_FUNCTION* ScriptCompiler_GetFunctionDef(int32_t);
void ScriptRunner_ScriptError_Script_char(ScriptRunner*, Script*, const char*, void*);
void ScriptRunner_ScriptError_Script_char(ScriptRunner*, Script*, const char*, const char*, void*);

bool ScriptRunner::EndianNextLine(Script* apScript, SCRIPT_OUTPUT& aeNextExp, unsigned int& auiDataOffset, int& aiLineSize, TESObjectREFR** appRefObject)
{
    aiLineSize = 0;
    aeNextExp = (SCRIPT_OUTPUT)*(const int16_t*)(apScript->pData + auiDataOffset);
    auiDataOffset += 2;

    if (aeNextExp == SCRIPT_OUTPUT_REF) {
        int32_t id = *(const int16_t*)(apScript->pData + auiDataOffset);
        auiDataOffset += 2;
        SCRIPT_REFERENCED_OBJECT* found;
        found = Script_GetReferencedObject(apScript, id, m_currentVars);
        if (found != 0)
            if (found->pForm != 0)
                *appRefObject = dynamic_cast<TESObjectREFR*>(found->pForm);
        aeNextExp = (SCRIPT_OUTPUT)*(const int16_t*)(apScript->pData + auiDataOffset);
        auiDataOffset += 2;

        if (*appRefObject == 0 && (found == 0 || found->uiVariableID == 0)) {
            SCRIPT_FUNCTION* func = ScriptCompiler_GetFunctionDef(aeNextExp);
            if (func != 0)
                ScriptRunner_ScriptError_Script_char(this, apScript, str_Unknown_reference_object_for_function_s, func->pFunctionName, apScript->GetFormEditorID());
            else
                ScriptRunner_ScriptError_Script_char(this, apScript, str_Unknown_reference_object_Execution_of_sc, apScript->GetFormEditorID());
            return false;
        }
    } else {
        *appRefObject = 0;
    }

    aiLineSize = *(const int16_t*)(apScript->pData + auiDataOffset);
    auiDataOffset += 2;
    return true;
}
}   // namespace ns_ScriptRunner_EndianNextLine

// @f4 0x1405574c0  shared/tesforms/gameplay/TESScriptRunManager.cpp:804
#pragma push_macro("_CRT_SECURE_NO_WARNINGS")

#define _CRT_SECURE_NO_WARNINGS

// src: PDB 1.10.155
struct ScriptHeader {
    int dataSize; // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct Script {
    char pad_0[0x28]; // 40 bytes padding before m_header
    ScriptHeader m_header;
};


// Function matches ScriptRunner_ScriptError_Script_char, 71 bytes
// src: PDB 1.10.155
void ScriptRunner::ScriptError(Script* apScript, const char* text, ...)
{
    char buffer[0x108]; // 264 bytes, placed at rsp+0x20
    va_list ArgList;
    va_start(ArgList, text);
    vsprintf(buffer, text, ArgList);
    apScript->m_header.dataSize = 0;
    m_bScriptErrorFound = true;
}

#pragma pop_macro("_CRT_SECURE_NO_WARNINGS")

// @f4 0x140557510  shared/tesforms/gameplay/TESScriptRunManager.cpp:986
namespace ns_ScriptRunManager_dtor {
struct ScriptRunManager;

struct ScriptRunManager
{
	unsigned __int64 m_pScriptRunner;
	unsigned __int64 pCurrentRunner;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void ScriptRunManager_dtor(ScriptRunManager* apThis)
{
	unsigned __int64 v0 = apThis->m_pScriptRunner;
	if (v0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	apThis->m_pScriptRunner = 0;
	apThis->pCurrentRunner = 0;
	return;
	}
	apThis->pCurrentRunner = 0;
}
}   // namespace ns_ScriptRunManager_dtor

// @f4 0x140557580  shared/tesforms/gameplay/TESScriptRunManager.cpp:966
namespace ns_ScriptRunManager_Instance {
extern int S20_TESScriptRunManager;
extern void* instance_TESScriptRunManager;
extern void* instance_pCurrentRunner;
void atexit_atonexit(void (*)());
void atexit_ScriptRunManager_Instance_instance();

void* ScriptRunManager_Instance()
{
    if ((S20_TESScriptRunManager & 1) == 0)
    {
        S20_TESScriptRunManager = S20_TESScriptRunManager | 1;
        instance_TESScriptRunManager = 0;
        instance_pCurrentRunner = 0;
        atexit_atonexit(atexit_ScriptRunManager_Instance_instance);
    }
    return &instance_TESScriptRunManager;
}
}   // namespace ns_ScriptRunManager_Instance

// @f4 0x1405575d0  shared/tesforms/gameplay/TESScriptRunManager.cpp:1036
namespace ns_ScriptRunManager_Run {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern long irunningscripts;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
struct Script;
struct ScriptLocals;
struct TESObject;
struct TESTopicInfo;
struct TESObjectREFR;
struct ScriptRunner {
  TESObjectREFR *currentContainer;
  TESObject *currentObject;
  ScriptLocals *currentVars;
  TESTopicInfo *currentInfo;
  Script *runningScript;
  int scriptError, expressionError, depth;
  int ifFlags[10];
  bool failed, stopped;
  ScriptRunner() {
    depth = 0;
    scriptError = 0;
    expressionError = 0;
    std::fill_n(reinterpret_cast<char *>(ifFlags), sizeof(ifFlags), char());
    currentContainer = 0;
    currentObject = 0;
    currentVars = 0;
    currentInfo = 0;
    runningScript = 0;
    failed = false;
  }
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
  }
  bool Run(Script *, TESObjectREFR *, ScriptLocals *, TESObjectREFR *,
                     bool, bool, bool, float);
};
// src: New Vegas ScriptRunManager::Run and Fallout 4 script execution callers.
struct ScriptRunManager {
  ScriptRunner *cached, *current;
  bool Run(Script *script, TESObjectREFR *owner, ScriptLocals *locals,
           TESObjectREFR *container, bool partial, bool effectStart,
           bool effectFinish, float secondsElapsed);
};
bool ScriptRunManager::Run(Script *apScript, TESObjectREFR *apOwnerObject,
                           ScriptLocals *apOwnerVars, TESObjectREFR *apOwnerContainer,
                           bool abIsPartialScript, bool abScriptEffectStart, bool abScriptEffectFinish,
                           float afSecondsElapsed) {
  bool result;
  if (_InterlockedIncrement(&irunningscripts) == 1) {
    if (!cached)
      cached = new ScriptRunner;
    current = cached;
    result = current->Run(apScript, apOwnerObject, apOwnerVars, apOwnerContainer, abIsPartialScript,
                                    abScriptEffectStart, abScriptEffectFinish, afSecondsElapsed);
    current = 0;
  } else {
    ScriptRunner *next = new ScriptRunner;
    ScriptRunner *previous = current;
    current = next;
    result = next->Run(apScript, apOwnerObject, apOwnerVars, apOwnerContainer, abIsPartialScript,
                                 abScriptEffectStart, abScriptEffectFinish, afSecondsElapsed);
    current = previous;
    delete next;
  }
  _InterlockedDecrement(&irunningscripts);
  return result;
}
}   // namespace ns_ScriptRunManager_Run

// @f4 0x140557820  shared/tesforms/gameplay/TESScriptRunManager.cpp:1078
namespace ns_ScriptRunManager_InitActionList {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
class Script;
class ScriptLocals;
struct TESObject;
struct TESTopicInfo;
class TESObjectREFR;
struct ScriptRunner {
  TESObjectREFR *currentContainer;
  TESObject *currentObject;
  ScriptLocals *currentVars;
  TESTopicInfo *currentInfo;
  Script *runningScript;
  int scriptError, expressionError, depth;
  int ifFlags[10];
  bool failed, stopped;
  ScriptRunner() {
    depth = 0;
    scriptError = 0;
    expressionError = 0;
    std::fill_n(reinterpret_cast<char *>(ifFlags), sizeof(ifFlags), char());
    currentContainer = 0;
    currentObject = 0;
    currentVars = 0;
    currentInfo = 0;
    runningScript = 0;
    failed = false;
  }
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
  }
  bool InitActionList(Script *apScript, TESObjectREFR *apOwnerObject,
                      ScriptLocals *apOwnerVars);
};

struct ScriptRunManager {
  ScriptRunner *m_pScriptRunner, *pCurrentRunner;
  bool InitActionList(Script *apScript, TESObjectREFR *apOwnerObject,
                      ScriptLocals *apOwnerVars);
};

// src: PC_PDB_2019 0x140557820
bool ScriptRunManager::InitActionList(Script *apScript,
                                      TESObjectREFR *apOwnerObject,
                                      ScriptLocals *apOwnerVars) {
  if (!m_pScriptRunner)
    m_pScriptRunner = new ScriptRunner;
  if (m_pScriptRunner->runningScript) {
    ScriptRunner *runner = new ScriptRunner;
    runner->InitActionList(apScript, apOwnerObject, apOwnerVars);
    delete runner;
  } else {
    m_pScriptRunner->InitActionList(apScript, apOwnerObject, apOwnerVars);
  }
  return true;
}
}   // namespace ns_ScriptRunManager_InitActionList

// @f4 0x1405579c0  shared/tesforms/gameplay/TESScriptRunManager.cpp:1111
namespace ns_ScriptRunManager_Endian {
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void* Allocate(uint64_t size, uint32_t align, bool aligned);
    void Deallocate(void* ptr, bool aligned);
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

class Script;

class ScriptRunner {
public:
    uint64_t m_currentContainer;
    uint64_t m_currentObject;
    uint64_t m_currentVars;
    uint64_t m_global;
    Script* active;
    uint32_t m_error;
    uint32_t m_expError;
    uint32_t m_ifNested;
    uint8_t unk34[40];
    uint8_t m_bScriptErrorFound;
    uint8_t pad5D[3];

    ScriptRunner() {
        m_expError = 0;
        m_ifNested = 0;
        m_error = 0;
        memset(unk34, 0, sizeof(unk34));
        m_currentContainer = 0;
        m_currentObject = 0;
        m_currentVars = 0;
        m_global = 0;
        active = nullptr;
        m_bScriptErrorFound = 0;
    }

    void Endian(Script* script);

    static void* operator new(size_t sz) {
        return MemoryManager::GetSingleton()->Allocate(sz, 0, false);
    }
    static void operator delete(void* p) {
        MemoryManager::GetSingleton()->Deallocate(p, false);
    }
};

void ScriptRunManager_Endian(ScriptRunner** runnerPtr, Script* apScript) {
    if (!*runnerPtr) {
        *runnerPtr = new ScriptRunner();
    }
    ScriptRunner* runner = *runnerPtr;
    if (runner->active) {
        ScriptRunner* tmp = new ScriptRunner();
        tmp->Endian(apScript);
        delete tmp;
    } else {
        runner->Endian(apScript);
    }
}
}   // namespace ns_ScriptRunManager_Endian

// @f4 0x140557b60  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESScriptRunManager_lambda_5d2862b5_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x140557b90  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESScriptRunManager_lambda_5d2862b5_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140557bd0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScriptRunManager_lambda_a2723ad3_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140557c50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptRunManager_lambda_ee1c6f23_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptRunManager_lambda_ee1c6f23_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESScriptRunManager_lambda_ee1c6f23_operator_call

// @f4 0x140557ce0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESScriptRunManager_lambda_e6c696ed_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140557d00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptRunManager_lambda_e6c696ed_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESScriptRunManager_lambda_e6c696ed_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESScriptRunManager_lambda_e6c696ed_helper_func_cdecl

// @f4 0x140557d50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptRunManager_lambda_c4b33950_operator_call {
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

bool TESScriptRunManager_lambda_c4b33950_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptRunManager_lambda_c4b33950_operator_call

// @f4 0x140557da0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptRunManager_lambda_c4b33950_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140557e40
namespace ns_ScriptLocals_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ScriptLocals_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ScriptLocals_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ScriptLocals_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ScriptLocals_scalar_deleting_dtor

// @f4 0x1429d2380  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x1429d23d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptRunManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptRunManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptRunManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptRunManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptRunManager

// @f4 0x1429d23e0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptRunManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptRunManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptRunManager);
}

// @f4 0x1429d23f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptRunManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptRunManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptRunManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptRunManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptRunManager

// @f4 0x1429d2400  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptRunManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptRunManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptRunManager);
}

// @f4 0x1429d2410  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESScriptRunManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptRunManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESScriptRunManager, 0);
}

// @f4 0x142b6cb70
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptRunManager()
{
}

// @f4 0x142b6cb80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptRunManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptRunManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptRunManager

// @f4 0x142b6cb90
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptRunManager()
{
}

// @f4 0x142b6cba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptRunManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptRunManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptRunManager

// @f4 0x142b6cbb0
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* instance_TESScriptRunManager;
extern void* instance_pCurrentRunner;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_ScriptRunManager_Instance_instance()
{
    void* value = instance_TESScriptRunManager;
    if (value != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        instance_TESScriptRunManager = 0;
    }
    instance_pCurrentRunner = 0;
}
