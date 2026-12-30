#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "types/SCRIPT_HEADER.h"
#include "types/SCRIPT_LOCAL.h"
#include "types/Script.h"

template<class T0, int V1> class DynamicMemoryManagementPol;
template<class T0, int V1, template<class, int> class T2> class BSStringT;
struct SCRIPT_LINE;
struct SCRIPT_REFERENCED_OBJECT;
class ScriptCompileData;
struct ScriptVariable;
enum COMPILER_NAME {};   // enumerators are not in the PDB facts
enum SCRIPT_ERROR {};   // enumerators are not in the PDB facts
enum SCRIPT_OUTPUT {};   // enumerators are not in the PDB facts
template<> class DynamicMemoryManagementPol<char,-1>
{
public:
};
template<> class BSStringT<char,-1, ::DynamicMemoryManagementPol> : public DynamicMemoryManagementPol<char,-1>
{
public:
    char* pString;   // 0x0
    unsigned short sLen;   // 0x8
    unsigned short sMaxLen;   // 0xa
};
class ScriptCompileData
{
public:
    SCRIPT_REFERENCED_OBJECT * GetReferencedObject(unsigned int aiIndex);   // the target
    const char* input;   // 0x0
    unsigned int uiInputOffset;   // 0x8
    COMPILER_NAME eCompilerIndex;   // 0xc
    BSStringT<char,-1, ::DynamicMemoryManagementPol> cScriptName;   // 0x10
    SCRIPT_ERROR eLastError;   // 0x20
    bool bIsPartialScript;   // 0x24
    unsigned int uiLastLineNumber;   // 0x28
    char* pOutput;   // 0x30
    unsigned int uiOutputOffset;   // 0x38
    SCRIPT_HEADER header;   // 0x3c
    BSSimpleList<ScriptVariable *> listVariables;   // 0x50
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> listRefObjects;   // 0x60
    Script* pCurrentScript;   // 0x70
    BSSimpleList<SCRIPT_LINE *> listLines;   // 0x78
};
struct ScriptVariable
{
    SCRIPT_LOCAL data;   // 0x0
    BSStringT<char,-1, ::DynamicMemoryManagementPol> cName;   // 0x10
};
struct SCRIPT_REFERENCED_OBJECT
{
    BSStringT<char,-1, ::DynamicMemoryManagementPol> cEditorID;   // 0x0
    TESForm* pForm;   // 0x10
    unsigned int uiVariableID;   // 0x18
};
struct SCRIPT_LINE
{
    unsigned int uiLineNumber;   // 0x0
    char pLine[512];   // 0x4
    unsigned int uiSize;   // 0x204
    unsigned int uiOffset;   // 0x208
    char pOutput[512];   // 0x20c
    unsigned int uiOutputSize;   // 0x40c
    SCRIPT_OUTPUT sExpression;   // 0x410
    unsigned int uiRefObjectIndex;   // 0x414
    SCRIPT_ERROR eScriptError;   // 0x418
};

static inline bool IsEmpty(const BSSimpleList<SCRIPT_REFERENCED_OBJECT *> * apList)
{
    return apList->m_pkNext == NULL && apList->m_item == NULL;
}

// src: PC_PDB_2019 0x1404e78a0
SCRIPT_REFERENCED_OBJECT * ScriptCompileData::GetReferencedObject(unsigned int aiIndex)
{
    if(!aiIndex)
        return NULL;

    if(aiIndex > header.refObjectCount)
        return NULL;

    unsigned int iPos = 1;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> * lpIterator = &listRefObjects;
    while(lpIterator && !IsEmpty(lpIterator) && iPos < aiIndex)
    {
        iPos++;
        lpIterator = lpIterator->m_pkNext;
    }

    return lpIterator ? lpIterator->m_item : NULL;
}
