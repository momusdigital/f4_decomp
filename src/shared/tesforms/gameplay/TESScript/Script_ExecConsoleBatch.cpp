#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <string.h>
#include "shared/HandleManager.h"
#include "ScriptLocals.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "types/IStringForwarder.h"
#include "shared/NiBinaryStream.h"
#include "types/SCRIPT_HEADER.h"

// src: PC_PDB_2019 0x140042ee0 (operator new[])
inline void* __cdecl operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140021bd0 (operator delete[])
inline void __cdecl operator delete[](void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class Script;
class TESObjectREFR;
class ScriptCompiler;
class TESFile;
class TESQuest;
struct SCRIPT_REFERENCED_OBJECT;
struct ScriptVariable;

enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12,
    MC_UI_SYSTEM = 0x42
};

// The thread's memory context is set for the scope and the old one put back at its end.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

extern __declspec(thread) bool Script_m_bSystemOutput;  // Script::m_bSystemOutput


template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};


struct BSHandleEntry
{
    unsigned int uiFlags;
    unsigned int uiPad;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        unsigned int handle = aHandle.iBits;
        if (handle != 0)
        {
            unsigned int index = handle & 0x1fffff;
            unsigned int age = handle & 0x3e00000;
            BSHandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            spSmartPointerOut = static_cast<T*>(entry->pObject);
            unsigned int flags = entry->uiFlags;
            if ((flags & 0x04000000) == 0 || (flags & 0x3e00000) != age ||
                (spSmartPointerOut->m_uiRefCount >> 11) != index)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

class TESForm : public BaseFormComponent
{
public:
    TESForm();
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();

    void SetTemporary();

    TESFileContainer SourceFiles;      // 08
    unsigned int iFormFlags;           // 10
    unsigned int iFormID;              // 14
    unsigned short sInGameFormFlags;   // 18
    unsigned char cFormType;           // 1a
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();
};

template <>
class BSSimpleList<ScriptVariable*>
{
public:
    BSSimpleList() : m_item(0), m_pkNext(0) {}
    ~BSSimpleList();

    ScriptVariable* m_item;
    BSSimpleList<ScriptVariable*>* m_pkNext;
};

template <>
class BSSimpleList<SCRIPT_REFERENCED_OBJECT*>
{
public:
    BSSimpleList() : m_item(0), m_pkNext(0) {}
    ~BSSimpleList();

    SCRIPT_REFERENCED_OBJECT* m_item;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* m_pkNext;
};


enum COMPILER_NAME
{
    SYSTEM_WINDOW_COMPILER = 1
};

class ScriptCompiler
{
public:
    bool CompilePartialScript(Script* apScript, TESObjectREFR* apOwnerObject, COMPILER_NAME index, bool abOnLoad);
};

class Script : public TESForm
{
public:
    Script()
    {
        InitializeData();
    }

    virtual ~Script() { ReleaseReferences(); }

    virtual void InitializeData()
    {
        memset(&m_header, 0, sizeof(m_header));
        m_data = 0;
        m_text = 0;
        Script_m_bSystemOutput = false;
        pParentQuest = 0;
        fProfilerTimer = 0.0f;
        fQuestScriptDelay = 0.0f;
        fQuestScriptGetSecondsBuffer = 0.0f;
        cFormType = 0x16;
    }

    virtual bool Load(TESFile* apFile);

    virtual void ClearData()
    {
        ReleaseReferences();
    }

    void ReleaseReferences()
    {
        delete[] m_data;
        delete[] m_text;
        ClearVariableList();
        ClearAllReferenceObjects();
    }

    void SetText(const char* newText)
    {
        if (m_text)
            delete[] m_text;
        if (newText)
        {
            size_t length = strlen(newText);
            size_t allocSize = length + 1;
            char* pNewText = new char[allocSize];
            memset(pNewText, 0, allocSize);
            m_text = pNewText;
            memcpy(m_text, newText, length);
        }
        else
            m_text = 0;
    }

    bool CompilePartialScript(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject)
    {
        AutoMemContext memContext(MC_VM_SYSTEM, false, 0, 0);
        return apCompiler->CompilePartialScript(this, apOwnerObject, aeCompilerIndex, false) && m_header.dataSize != 0;
    }

    bool RunPartialScript(COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject, ScriptLocals* apOwnerLocals)
    {
        if (aeCompilerIndex == SYSTEM_WINDOW_COMPILER)
            Script_m_bSystemOutput = true;
        Run(apOwnerObject, apOwnerLocals, 0, true);
        Script_m_bSystemOutput = false;
        return true;
    }

    bool CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject)
    {
        AutoMemContext memContext(MC_VM_SYSTEM, false, 0, 0);
        if (!CompilePartialScript(apCompiler, aeCompilerIndex, apOwnerObject))
            return false;
        return RunPartialScript(aeCompilerIndex, apOwnerObject, 0);
    }

    bool Run(TESObjectREFR* ownerObject, ScriptLocals* ownerVars, TESObjectREFR* ownerContainer, bool abIsPartialScript);

    static void ExecConsoleBatch(NiBinaryStream& arFile, ScriptCompiler& arCompiler,
                                 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
                                 IStringForwarder* apStringForwarder);

    SCRIPT_HEADER m_header;                              // 20
    char* m_text;                                        // 38
    char* m_data;                                        // 40
    float fProfilerTimer;                                // 48
    float fQuestScriptDelay;                             // 4c
    float fQuestScriptGetSecondsBuffer;                  // 50
    TESQuest* pParentQuest;                              // 58
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;  // 60
    BSSimpleList<ScriptVariable*> listVariables;         // 70

protected:
    void ClearVariableList();
    void ClearAllReferenceObjects();
};



// src: PC_PDB_2019 0x1404e2b60
void Script::ExecConsoleBatch(NiBinaryStream& arFile, ScriptCompiler& arCompiler,
                              BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
                              IStringForwarder* apStringForwarder)
{
    char pstring[260] = { 0 };
    while (arFile.GetLine(pstring, sizeof(pstring)))
    {
        size_t i;
        int c;
        for (i = 0; (c = pstring[i]) != 0; ++i)
        {
            if (c == '\r')
                pstring[i] = ' ';
        }

        if (i > 1)
        {
            AutoMemContext memContext(MC_UI_SYSTEM, false, 0, 0);
            if (apStringForwarder)
                apStringForwarder->Forward(pstring);

            Script script;
            script.SetTemporary();
            script.SetText(pstring);
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargetREF(ahRef);
            script.CompileAndRun(&arCompiler, SYSTEM_WINDOW_COMPILER, sptargetREF);
        }
    }
}