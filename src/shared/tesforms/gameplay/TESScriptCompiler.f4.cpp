// Functions of shared/tesforms/gameplay/TESScriptCompiler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "SCRIPT_PARAMETER.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <ctype.h>
#include <new>
#include "shared/DynamicMemoryManagementPol.h"
#include "types/Script.h"

// @f4 0x1404eaed0  shared/tesforms/gameplay/TESScriptCompiler.cpp:3682
namespace ns_ScriptCompiler_MessageBoxCompile_bool {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

struct BSString {
    char *text;
    unsigned short length, capacity;

    BSString() : text(0), length(0), capacity(0) {}
    ~BSString() {
        char *p = text;
        if (p) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
    }
};

class TESForm {
public:
    virtual ~TESForm();
};

struct TESDescription {
    void GetDescription(BSString &, const TESForm *) const;
};

class BGSMessage : public TESForm {
public:
    unsigned char formData[0x28];
    TESDescription description;
};

class ScriptCompileData;
struct SCRIPT_PARAMETER {
    const char *name;
};

struct SCRIPT_LINE {
    unsigned lineNumber;
    char line[512];
    unsigned size, offset;
    char output[512];
    unsigned outputSize;
};

struct ScriptToken {
    char text[512];
    unsigned reference;
    char kind;
    int opcode;
    unsigned variable;
    void *form;

    ScriptToken() {
        reference = 0;
        variable = 0;
        opcode = 0;
        kind = 0;
        form = 0;
        memset(text, 0, sizeof(text));
    }
};

extern int ScriptCompiler_GetNextWord(ScriptCompileData *, ScriptToken *, const char *, unsigned &, bool, bool);
extern void ScriptCompiler_ScriptError(ScriptCompileData *, const char *, ...);
extern bool ScriptCompileData_GetReferencedObject_SCRIPT_WORD(ScriptCompileData *, ScriptToken *, bool, bool);
extern bool TESScript_IsAnInteger(char *);

struct DiagnosticName {
    char text[512];

    explicit DiagnosticName(const char *name) {
        char *dst = text;
        const char *src = name;
        while (*src && static_cast<unsigned>(src - name) < sizeof(text) - 1) {
            *dst++ = *src == '%' ? '0' : *src;
            ++src;
        }
        *dst = 0;
    }
};

struct ScriptCompiler {
    static bool MessageBoxCompile(unsigned short, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine,
                                  ScriptCompileData *apCompileData, bool abIsMessageBox, bool abStringOnly);
};

// src: PC_PDB_2019 0x1404eaed0
bool ScriptCompiler::MessageBoxCompile(unsigned short, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine,
                                       ScriptCompileData *apCompileData, bool abIsMessageBox, bool abStringOnly) {
    apScriptLine->offset = 0;
    *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = 1;
    apScriptLine->outputSize += 2;
    ScriptToken messageText;
    BGSMessage *form = 0;
    int size = 0;
    if (abStringOnly) {
        size = ScriptCompiler_GetNextWord(apCompileData, &messageText, apScriptLine->line, apScriptLine->offset, false, false);
        if (!size) {
            ScriptCompiler_ScriptError(apCompileData, "No message text.");
            return false;
        }
        *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(size);
        apScriptLine->outputSize += 2;
        memcpy(&apScriptLine->output[apScriptLine->outputSize], &messageText, size);
        apScriptLine->outputSize += size;
    } else {
        ScriptToken word;
        size = ScriptCompiler_GetNextWord(apCompileData, &word, apScriptLine->line, apScriptLine->offset, false, false);
        if (!size) {
            ScriptCompiler_ScriptError(apCompileData, "Missing parameter %s.\r\nCompiled script not saved!", apParameters->name);
            return false;
        }
        if (word.reference > 0 || word.kind) {
            ScriptCompiler_ScriptError(apCompileData, "Parameter %s may not be a variable.\r\nCompiled script not saved!", apParameters->name);
            return false;
        }
        if (!ScriptCompileData_GetReferencedObject_SCRIPT_WORD(apCompileData, &word, false, false) || word.reference == 0) {
            ScriptCompiler_ScriptError(apCompileData, "Item '%s' not found for parameter %s.\r\nCompiled script not saved!",
                          DiagnosticName(word.text).text, apParameters->name);
            return false;
        }
        form = dynamic_cast<BGSMessage *>(static_cast<TESForm *>(word.form));
        if (word.variable == 0 && form == 0) {
            ScriptCompiler_ScriptError(apCompileData, "Invalid message '%s' for parameter %s.\r\nCompiled script not saved!",
                          DiagnosticName(word.text).text, apParameters->name);
            return false;
        }
        apScriptLine->output[apScriptLine->outputSize] = 'r';
        apScriptLine->outputSize++;
        *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(word.reference);
        apScriptLine->outputSize += 2;
    }

    BSString messtext;
    const char *text;
    if (abStringOnly) {
        text = messageText.text;
    } else if (form) {
        form->description.GetDescription(messtext, 0);
        text = messtext.text ? messtext.text : "";
    } else {
        text = 0;
    }
    int count = 0;
    while (text && *text) {
        if (*text == '%') {
            if (text[1] == '%')
                text++;
            else
                count++;
        }
        text++;
    }
    if (count >= 10) {
        ScriptCompiler_ScriptError(apCompileData, "Max variables of %d exceeded.", 10);
        return false;
    }
    *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(count);
    apScriptLine->outputSize += 2;
    for (int i = 0; i < count; i++) {
        ScriptToken word;
        size = ScriptCompiler_GetNextWord(apCompileData, &word, apScriptLine->line, apScriptLine->offset, true, false);
        if (!size) {
            ScriptCompiler_ScriptError(apCompileData, "Too few variables in MessageBox parameters; expected %d, found %d.", count, i);
            return false;
        }
        if (!word.kind) {
            ScriptCompiler_ScriptError(apCompileData, "Unknown variable '%s' in MessageBox parameters.", DiagnosticName(word.text).text);
            return false;
        }
        if (word.reference > 0) {
            if (word.kind == 'G') {
                apScriptLine->output[apScriptLine->outputSize] = word.kind;
                apScriptLine->outputSize++;
            } else {
                apScriptLine->output[apScriptLine->outputSize] = 'r';
                apScriptLine->outputSize++;
            }
            *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(word.reference);
            apScriptLine->outputSize += 2;
        }
        if (word.kind != 'G') {
            if (word.variable > 0) {
                apScriptLine->output[apScriptLine->outputSize] = word.kind;
                apScriptLine->outputSize++;
                *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(word.variable);
                apScriptLine->outputSize += 2;
            } else {
                ScriptCompiler_ScriptError(apCompileData, "Unknown compiler error in MessageBoxCompile.  Failed to parse variable '%s'.",
                              DiagnosticName(word.text).text);
                return false;
            }
        }
    }
    if (!abStringOnly) {
        if (abIsMessageBox) {
            ScriptToken buttonWords[10];
            int buttons = 0;
            do {
                size = ScriptCompiler_GetNextWord(apCompileData, &buttonWords[buttons], apScriptLine->line, apScriptLine->offset, false, false);
                if (size > 0)
                    buttons++;
            } while (size > 0 && buttons < 10);
            *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(buttons);
            apScriptLine->outputSize += 2;
            for (int j = 0; j < buttons; j++) {
                *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = 1;
                apScriptLine->outputSize += 2;
                size = static_cast<int>(strlen(buttonWords[j].text));
                *reinterpret_cast<unsigned short *>(&apScriptLine->output[apScriptLine->outputSize]) = static_cast<unsigned short>(size);
                apScriptLine->outputSize += 2;
                memcpy(&apScriptLine->output[apScriptLine->outputSize], &buttonWords[j], size);
                apScriptLine->outputSize += size;
            }
        } else {
            int duration = 0;
            ScriptToken word;
            size = ScriptCompiler_GetNextWord(apCompileData, &word, apScriptLine->line, apScriptLine->offset, false, false);
            if (size > 0) {
                if (!TESScript_IsAnInteger(word.text)) {
                    ScriptCompiler_ScriptError(apCompileData, "Message time must be an integer.\r\nCompiled script not saved!");
                    return false;
                }
                duration = atol(word.text);
            }
            *reinterpret_cast<int *>(&apScriptLine->output[apScriptLine->outputSize]) = duration;
            apScriptLine->outputSize += 4;
        }
    }
    return true;
}
}   // namespace ns_ScriptCompiler_MessageBoxCompile_bool

// @f4 0x1404eb9d0  shared/tesforms/gameplay/TESScriptCompiler.cpp:1281
namespace ns_ScriptCompiler_CompileLine {
class ScriptCompileData;
struct SCRIPT_LINE;
typedef bool (*SCRIPT_COMPILE_FUNCTION)(unsigned short ausParamCount, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine, ScriptCompileData *apCompileData);
struct SCRIPT_FUNCTION {
  const char *pFunctionName;                // 0x00
  const char *pShortName;                   // 0x08
  unsigned short usOutput;                  // 0x10
  const char *pHelpString;                  // 0x18
  bool bReferenceFunction;                  // 0x20
  unsigned short usParamCount;              // 0x22
  SCRIPT_PARAMETER *pParameters;            // 0x28
  void *pExecuteFunction;                   // 0x30
  SCRIPT_COMPILE_FUNCTION pCompileFunction; // 0x38
  void *pConditionFunction;                 // 0x40
  bool bEditorFilter;                       // 0x48
};
struct SCRIPT_LINE {
  unsigned int uiLineNumber;       // 0x000
  char pLine[512];                 // 0x004
  unsigned int uiSize;             // 0x204
  unsigned int uiOffset;           // 0x208
  char pOutput[512];               // 0x20c
  unsigned int uiOutputSize;       // 0x40c
  int iExpression;                 // 0x410
  unsigned int uiRefObjectIndex;   // 0x414
  int iScriptError;                // 0x418
  SCRIPT_LINE() {
    uiLineNumber = 0;
    uiSize = 0;
    uiOffset = 0;
    uiOutputSize = 0;
    iScriptError = 0;
    memset(pLine, 0, sizeof(pLine));
    memset(pOutput, 0, sizeof(pOutput));
  }
};
struct SCRIPT_WORD {
  char pWord[512];           // 0x000
  unsigned int uiReference;  // 0x200
  char cVariableType;        // 0x204
  int iFunction;             // 0x208
  unsigned int uiVariable;   // 0x20c
  TESForm *pForm;            // 0x210
  SCRIPT_WORD() {
    uiReference = 0;
    uiVariable = 0;
    iFunction = 0;
    cVariableType = 0;
    pForm = 0;
    memset(pWord, 0, sizeof(pWord));
  }
};
template <class CharT, int MaxLength, class Policy> class BSStringT {
public:
  CharT *pString;
  unsigned short usLen, usMaxLen;
  const CharT *c_str() const { return pString ? pString : ""; }
  bool Set(const CharT *apString, unsigned __int64 auiMaxLen);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
struct ScriptVariable {
  unsigned int uiID;   // 0x00
  float fValue;        // 0x04
  bool bIsInteger;     // 0x08
  BSString Name;   // 0x10
  ScriptVariable();
};
struct SCRIPT_REFERENCED_OBJECT {
  BSString Name;          // 0x00
  TESForm *pForm;             // 0x10
  unsigned int uiVariableID;  // 0x18
};
struct VariableNode : public BSSimpleList<ScriptVariable *> {
  VariableNode(ScriptVariable *apItem) {
    m_item = apItem;
    m_pkNext = 0;
  }
  // The list node uses the memory manager directly at the allocation site.
  static __forceinline void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
};
class ScriptCompileData {
public:
  const char *pInput;                                       // 0x00
  unsigned int uiInputOffset;                               // 0x08
  unsigned char pad_000c[0x24];
  char *pOutput;                                            // 0x30
  unsigned int uiOutputOffset;                              // 0x38
  unsigned char pad_003c[0xc];
  unsigned int uiVariableCount;                             // 0x48
  bool bIsQuestScript;                                      // 0x4c
  BSSimpleList<ScriptVariable *> listVariables;             // 0x50
  BSSimpleList<SCRIPT_REFERENCED_OBJECT *> listRefObjects;  // 0x60
  bool GetReferencedObject(SCRIPT_WORD *apCurrentWord, bool abAddRefVariable, bool abAllowUnknownRef);
  SCRIPT_REFERENCED_OBJECT *GetReferencedObject(unsigned int aiIndex);
};
class CExpression {
public:
  int iError;
  unsigned char pad_0004[0x604];
  CExpression();
  void CExpression_dtor();
  // All exits call the same cleanup routine with the expression as its sole argument.
  ~CExpression() { CExpression_dtor(); }
  char *InfixToPostfix(char *apInfix, unsigned int &auiSize);
};
static inline char *CleanLine(const char *apSource, char *apDest) {
  char *dst = apDest;
  const char *src = apSource;
  while (*src && static_cast<unsigned>(src - apSource) < 511) {
    *dst++ = *src == '%' ? '0' : *src;
    ++src;
  }
  *dst = 0;
  return apDest;
}
extern SCRIPT_FUNCTION scriptBlocks[36];
extern SCRIPT_FUNCTION scriptConsole[0x209];
extern SCRIPT_FUNCTION scriptFunctions_2[0x332];
extern const char *expressionErrors[];
// Output offset of the open block, or zero outside a block.
static unsigned int ibeginEndJumpOffset;
static inline SCRIPT_FUNCTION *GetFunction(int aiCode) {
  if (aiCode >= 0x100 && aiCode <= 0x308)
    return &scriptConsole[aiCode - 0x100];
  if (aiCode >= 0x1000 && aiCode <= 0x1331)
    return &scriptFunctions_2[aiCode - 0x1000];
  return 0;
}

class ScriptCompiler {
public:
  static void ScriptError(ScriptCompileData *apCompileData, const char *apFormat, ...);
  static bool IsValidVariableName(const char *apVarName);
protected:
  static void SkipWhiteSpace(const char *apExpLine, unsigned int &auiLineOffset);
  static bool CheckParentheses(const char *apExpLine, unsigned int auiLineOffset);
  static int GetNextWord(ScriptCompileData *apCompileData, SCRIPT_WORD *apNextWord, const char *apExpLine, unsigned int &auiLineOffset, bool abAllowVariable, bool abAllowUnknownRef);
  int CountBlockLines(ScriptCompileData *apCompileData, SCRIPT_LINE *apStartingLine);
  int CountIfLines(ScriptCompileData *apCompileData, SCRIPT_LINE *apStartingLine);
  unsigned int ReplaceVariablesAndFunctions(ScriptCompileData *apCompileData, const SCRIPT_LINE *apScriptLine, char *apPostfix, char *apExpLine);
  bool CompileLine(Script *apScript, ScriptCompileData *apCompileData, SCRIPT_LINE *apScriptLine);
};

// src: PC_PDB_2019 0x1404eb9d0
bool ScriptCompiler::CompileLine(Script *apScript, ScriptCompileData *apCompileData, SCRIPT_LINE *apScriptLine) {
  SCRIPT_WORD scriptWord;
  CExpression ce;
  char expLine[512];
  char cleanedLine[512];
  unsigned int uiSize;
  apScriptLine->uiOutputSize = 0;
  apScriptLine->uiOffset = 0;
  switch (apScriptLine->iExpression) {
  case 0x10:
    if (GetNextWord(apCompileData, &scriptWord, apScriptLine->pLine, apScriptLine->uiOffset, false, false)) {
      int i;
      bool bFound = false;
      for (i = 0; i < 36; ++i) {
        if (!_stricmp(scriptBlocks[i].pFunctionName, scriptWord.pWord) || !_stricmp(scriptBlocks[i].pShortName, scriptWord.pWord)) {
          bFound = true;
          break;
        }
      }
      if (!bFound) {
        ScriptError(apCompileData, "Syntax Error.  Invalid block type in 'begin' command.");
        return false;
      }
      *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = scriptBlocks[i].usOutput;
      apScriptLine->uiOutputSize += 2;
      if (CountBlockLines(apCompileData, apScriptLine) == -1) {
        ScriptError(apCompileData, "Mismatched begin/end block.");
        return false;
      }
      *reinterpret_cast<unsigned int *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = 0x55555555;
      ibeginEndJumpOffset = apScriptLine->uiOutputSize + apCompileData->uiOutputOffset;
      apScriptLine->uiOutputSize += 4;
      SCRIPT_FUNCTION *pBlock = &scriptBlocks[i];
      if (pBlock) {
        if (pBlock->bReferenceFunction && apCompileData->bIsQuestScript) {
          ScriptError(apCompileData, "Invalid block type for quest script.");
          return false;
        }
        SCRIPT_PARAMETER *pParameters = pBlock->pParameters;
        if (pParameters) {
          SCRIPT_COMPILE_FUNCTION pCompileFunction = pBlock->pCompileFunction;
          unsigned short usParamCount = pBlock->usParamCount;
          SCRIPT_LINE tempLine;
          strcpy_s(tempLine.pLine, 512, apScriptLine->pLine + apScriptLine->uiOffset);
          tempLine.uiLineNumber = apScriptLine->uiLineNumber;
          tempLine.uiOutputSize = 0;
          if (!pCompileFunction(usParamCount, pParameters, &tempLine, apCompileData))
            return false;
          memcpy(&apScriptLine->pOutput[apScriptLine->uiOutputSize], tempLine.pOutput, tempLine.uiOutputSize);
          apScriptLine->uiOutputSize += tempLine.uiOutputSize;
        }
      }
      if (ibeginEndJumpOffset)
        *reinterpret_cast<unsigned int *>(&apScriptLine->pOutput[ibeginEndJumpOffset - apCompileData->uiOutputOffset]) = apScriptLine->uiOutputSize + apCompileData->uiOutputOffset;
    } else {
      ScriptError(apCompileData, "Syntax Error.  Missing block type in 'begin' command.");
      return false;
    }
    break;
  case 0x11:
    if (ibeginEndJumpOffset) {
      unsigned int uiBlockStart;
      memcpy(&uiBlockStart, &apCompileData->pOutput[ibeginEndJumpOffset + 4], sizeof(uiBlockStart));
      unsigned int uiBlockLength = apCompileData->uiOutputOffset - uiBlockStart;
      memcpy(&apCompileData->pOutput[ibeginEndJumpOffset + 4], &uiBlockLength, sizeof(uiBlockLength));
      ibeginEndJumpOffset = 0;
    } else {
      ScriptError(apCompileData, "Syntax Error.  Failed to store the 'begin' 'end' jump block.");
      return false;
    }
    break;
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x1f:
    if (GetNextWord(apCompileData, &scriptWord, apScriptLine->pLine, apScriptLine->uiOffset, false, false)) {
      const char *pName = scriptWord.pWord;
      if (!IsValidVariableName(pName)) {
        ScriptError(apCompileData, "Invalid variable name '%s'.\r\nCompiled script not saved!", CleanLine(pName, expLine));
        return false;
      }
      ScriptVariable *pVariable = new ScriptVariable;
      pVariable->bIsInteger = apScriptLine->iExpression != 0x14 && apScriptLine->iExpression != 0x1f;
      pVariable->Name.Set(scriptWord.pWord, 0);
      if (!apScript->FindVariable(pVariable->Name.c_str(), &pVariable->uiID)) {
        apCompileData->uiVariableCount++;
        pVariable->uiID = apCompileData->uiVariableCount;
      }
      BSSimpleList<ScriptVariable *> *pNode = &apCompileData->listVariables;
      while (pNode->m_pkNext)
        pNode = pNode->m_pkNext;
      if (pNode->m_item)
        pNode->m_pkNext = new VariableNode(pVariable);
      else
        pNode->m_item = pVariable;
      if (apScriptLine->iExpression == 0x1f) {
        scriptWord.uiVariable = pVariable->uiID;
        apCompileData->GetReferencedObject(&scriptWord, true, false);
      }
    } else {
      ScriptError(apCompileData, "Missing variable name in variable declaration.");
      return false;
    }
    break;
  case 0x15:
    if (!GetNextWord(apCompileData, &scriptWord, apScriptLine->pLine, apScriptLine->uiOffset, true, true)) {
      ScriptError(apCompileData, "Missing variable name in set command.");
      return false;
    }
    if (scriptWord.cVariableType != 0 && scriptWord.cVariableType != 'X') {
      SCRIPT_WORD scriptWord2;
      GetNextWord(apCompileData, &scriptWord2, apScriptLine->pLine, apScriptLine->uiOffset, false, false);
      if (tolower(scriptWord2.pWord[0]) == 't' && tolower(scriptWord2.pWord[1]) == 'o') {
        if (scriptWord.uiReference > 0) {
          if (scriptWord.cVariableType == 'G')
            apScriptLine->pOutput[apScriptLine->uiOutputSize++] = 'G';
          else
            apScriptLine->pOutput[apScriptLine->uiOutputSize++] = 'r';
          *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(scriptWord.uiReference);
          apScriptLine->uiOutputSize += 2;
        }
        if (scriptWord.uiVariable > 0) {
          apScriptLine->pOutput[apScriptLine->uiOutputSize] = scriptWord.cVariableType;
          apScriptLine->uiOutputSize++;
          *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(scriptWord.uiVariable);
          apScriptLine->uiOutputSize += 2;
        }
        if (!CheckParentheses(apScriptLine->pLine, apScriptLine->uiOffset)) {
          ScriptError(apCompileData, "Syntax Error.  Mismatched parentheses in set command.");
          return false;
        }
        SkipWhiteSpace(apScriptLine->pLine, apScriptLine->uiOffset);
        memset(expLine, 0, sizeof(expLine));
        uiSize = 0;
        uiSize = ReplaceVariablesAndFunctions(apCompileData, apScriptLine, apScriptLine->pLine + apScriptLine->uiOffset, expLine);
        if (!uiSize) {
          ScriptError(apCompileData, "Syntax Error.  Missing expression in set command.");
          return false;
        }
        char *pPostfix = ce.InfixToPostfix(expLine, uiSize);
        if (ce.iError != 0) {
          ScriptError(apCompileData, "InfixToPostfix Error.");
          return false;
        }
        *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(uiSize);
        apScriptLine->uiOutputSize += 2;
        memcpy(&apScriptLine->pOutput[apScriptLine->uiOutputSize], pPostfix, uiSize);
        apScriptLine->uiOutputSize += uiSize;
      } else {
        ScriptError(apCompileData, "Syntax Error.  Missing \"to\" in set command.");
        return false;
      }
    } else {
      char *dst = cleanedLine;
      if (*scriptWord.pWord) {
        const char *src = scriptWord.pWord;
        do {
          if (static_cast<unsigned>(src - scriptWord.pWord) >= 511)
            break;
          *dst++ = *src == '%' ? '0' : *src;
          ++src;
        } while (*src);
      }
      *dst = 0;
      ScriptError(apCompileData, "Unknown variable '%s'.", cleanedLine);
      return false;
    }
    break;
  case 0x16:
  case 0x18: {
    unsigned int uiOffset = 0;
    if (!CheckParentheses(apScriptLine->pLine, 0)) {
      ScriptError(apCompileData, "Mismatched parentheses.");
      return false;
    }
    while (apScriptLine->pLine[uiOffset] == ' ' || apScriptLine->pLine[uiOffset] == '\t' || apScriptLine->pLine[uiOffset] == ',')
      ++uiOffset;
    memset(expLine, 0, sizeof(expLine));
    uiSize = 0;
    uiSize = ReplaceVariablesAndFunctions(apCompileData, apScriptLine, apScriptLine->pLine + uiOffset, expLine);
    if (!uiSize)
      return false;
    char *pPostfix = ce.InfixToPostfix(expLine, uiSize);
    if (ce.iError != 0) {
      ScriptError(apCompileData, expressionErrors[ce.iError]);
      return false;
    }
    int iLines = CountIfLines(apCompileData, apScriptLine);
    if (iLines == -1) {
      ScriptError(apCompileData, "Mismatched if/then/else block.");
      return false;
    }
    *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(iLines);
    apScriptLine->uiOutputSize += 2;
    *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(uiSize);
    apScriptLine->uiOutputSize += 2;
    memcpy(&apScriptLine->pOutput[apScriptLine->uiOutputSize], pPostfix, uiSize);
    apScriptLine->uiOutputSize += uiSize;
    break;
  }
  case 0x17: {
    int iLines = CountIfLines(apCompileData, apScriptLine);
    if (iLines == -1) {
      ScriptError(apCompileData, "Mismatched if/then/else block.");
      return false;
    }
    *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(iLines);
    apScriptLine->uiOutputSize += 2;
    break;
  }
  case 0x19:
  case 0x1c:
  case 0x1d:
  case 0x1e:
    break;
  default: {
    SCRIPT_FUNCTION *pFunction = GetFunction(apScriptLine->iExpression);
    if (!pFunction) {
      ScriptError(apCompileData, "Unknown function code %d.", apScriptLine->iExpression);
      return false;
    }
    if (pFunction->bReferenceFunction && apCompileData->bIsQuestScript && apScriptLine->uiRefObjectIndex == 0) {
      ScriptError(apCompileData, "Reference function requires explicit reference in quest script.");
      return false;
    }
    if (pFunction->bReferenceFunction && apScriptLine->uiRefObjectIndex != 0) {
      SCRIPT_REFERENCED_OBJECT *pRefObject = apCompileData->GetReferencedObject(apScriptLine->uiRefObjectIndex);
      if (!dynamic_cast<TESObjectREFR *>(pRefObject->pForm) && pRefObject->uiVariableID == 0) {
        ScriptError(apCompileData, "Syntax error.  Invalid reference '%s' (only object references and reference variables are allowed in this context).", pRefObject->Name.c_str());
        return false;
      }
    }
    if (pFunction->pParameters) {
      SCRIPT_COMPILE_FUNCTION pCompileFunction = pFunction->pCompileFunction;
      if (!pCompileFunction(pFunction->usParamCount, pFunction->pParameters, apScriptLine, apCompileData))
        return false;
    }
    break;
  }
  }
  if (apScriptLine->iExpression != 0x12 && apScriptLine->iExpression != 0x13 && apScriptLine->iExpression != 0x14 && apScriptLine->iExpression != 0x1f) {
    if (apScriptLine->uiOutputSize + 10 + apCompileData->uiOutputOffset >= 0x4000) {
      ScriptError(apCompileData, "MAX_SCRIPT_SIZE exceeded.\r\nCompiled script not saved!");
      return false;
    }
    if (apScriptLine->uiRefObjectIndex > 0) {
      *reinterpret_cast<unsigned short *>(apCompileData->pOutput + apCompileData->uiOutputOffset) = 0x1c;
      apCompileData->uiOutputOffset += 2;
      *reinterpret_cast<unsigned short *>(apCompileData->pOutput + apCompileData->uiOutputOffset) = static_cast<unsigned short>(apScriptLine->uiRefObjectIndex);
      apCompileData->uiOutputOffset += 2;
    }
    *reinterpret_cast<unsigned short *>(apCompileData->pOutput + apCompileData->uiOutputOffset) = static_cast<unsigned short>(apScriptLine->iExpression);
    apCompileData->uiOutputOffset += 2;
    *reinterpret_cast<unsigned short *>(apCompileData->pOutput + apCompileData->uiOutputOffset) = static_cast<unsigned short>(apScriptLine->uiOutputSize);
    apCompileData->uiOutputOffset += 2;
    memcpy(apCompileData->pOutput + apCompileData->uiOutputOffset, apScriptLine->pOutput, apScriptLine->uiOutputSize);
    apCompileData->uiOutputOffset += apScriptLine->uiOutputSize;
  }
  return true;
}
}   // namespace ns_ScriptCompiler_CompileLine
