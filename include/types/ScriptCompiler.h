// ScriptCompiler: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct SCRIPT_FUNCTION;
struct SCRIPT_LINE;
struct SCRIPT_PARAMETER;
struct SCRIPT_WORD;
class Script;
class ScriptCompileData;
class TESObjectREFR;

class ScriptCompiler
{
public:
    bool CompilePartialScript(Script *, TESObjectREFR *, int, bool);
    static bool MessageBoxCompile(const unsigned short, const SCRIPT_PARAMETER *, SCRIPT_LINE *, ScriptCompileData *, bool, bool);
    static bool MessageBoxCompile(const unsigned short, const SCRIPT_PARAMETER *, SCRIPT_LINE *, ScriptCompileData *);
    static bool IsValidVariableName(const char *);
    static void ScriptError(ScriptCompileData *, const char *, ...);
    static SCRIPT_FUNCTION *GetFunctionDef(int);
    bool CompileLine(Script *, ScriptCompileData *, SCRIPT_LINE *);
    int GetNextExpression(ScriptCompileData *);
    static int GetNextLine(ScriptCompileData *, SCRIPT_LINE *);
    bool VerifyBlocks(ScriptCompileData *);
    int CountBlockLines(ScriptCompileData *, SCRIPT_LINE *);
    int CountIfLines(ScriptCompileData *, SCRIPT_LINE *);
    unsigned int ReplaceVariablesAndFunctions(ScriptCompileData *, const SCRIPT_LINE *, char *, char *);
    static int GetNextWord(ScriptCompileData *, SCRIPT_WORD *, const char *, unsigned int &, bool, bool);
    static void SkipWhiteSpace(const char *, unsigned int &);
    static bool CheckParentheses(const char *, const unsigned int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CompileFullScript(Script *, int);
    static bool MessageCompile(const unsigned short, const SCRIPT_PARAMETER *, SCRIPT_LINE *, ScriptCompileData *);
    static bool OldMessageCompile(const unsigned short, const SCRIPT_PARAMETER *, SCRIPT_LINE *, ScriptCompileData *);
    bool Compile(Script *, ScriptCompileData *);
    static bool GetFunction(SCRIPT_WORD *);
    static bool CheckQuotes(const char *, const unsigned int);
};   // 0x1
