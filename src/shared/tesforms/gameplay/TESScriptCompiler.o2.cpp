// Functions of shared/tesforms/gameplay/TESScriptCompiler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <string.h>
#include <ctype.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include "shared/DynamicMemoryManagementPol.h"
#include "types/Script.h"
#include "types/SCRIPT_LINE.h"
#include "types/SCRIPT_HEADER.h"

// @f4 0x1404e72f0  shared/tesforms/gameplay/TESScriptCompiler.cpp:100
namespace ns_ScriptCompileData_ctor {
class ScriptVariable;
struct SCRIPT_REFERENCED_OBJECT;

template <class T, int N, class Policy>
class BSStringT
{
public:
    bool Set(const T* apString, size_t aLength);

    T* pString;
    unsigned int uiLength;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const char str_empty[];

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};


class ScriptCompileData
{
public:
    ScriptCompileData();

    const char* input;
    unsigned int uiInputOffset;
    unsigned int eCompilerIndex;
    BSStringT<char, -1, DynamicMemoryManagementPol> cScriptName;
    unsigned int eLastError;
    bool bIsPartialScript;
    unsigned int uiLastLineNumber;
    char* pOutput;
    unsigned int uiOutputOffset;
    SCRIPT_HEADER header;
    BSSimpleList<ScriptVariable*> listVariables;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;
    Script* pCurrentScript;
    BSSimpleList<SCRIPT_LINE*> listLines;
};

// src: PC_PDB_2019 0x1404e72f0
ScriptCompileData::ScriptCompileData()
{
    cScriptName.pString = 0;
    cScriptName.uiLength = 0;
    listVariables.m_item = 0;
    listVariables.m_pkNext = 0;
    listRefObjects.m_item = 0;
    listRefObjects.m_pkNext = 0;
    listLines.m_item = 0;
    listLines.m_pkNext = 0;
    uiLastLineNumber = 0;
    uiInputOffset = 0;
    uiOutputOffset = 0;
    char* pBuffer = static_cast<char*>(MemoryManager::GetSingleton().Allocate(0x4000, 0, false));
    memset(pBuffer, 0, 0x4000);
    pOutput = pBuffer;
    memset(pBuffer, 0, 8);
    memset(&header, 0, sizeof(header));
    memset(pOutput, 0, 8);
    bIsPartialScript = false;
    eCompilerIndex = 0;
    pCurrentScript = 0;
    cScriptName.Set(str_empty, 0);
    eLastError = 0;
}
}   // namespace ns_ScriptCompileData_ctor
