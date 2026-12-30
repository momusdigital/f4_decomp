// Functions of shared/tesforms/gameplay/TESScript in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "Setting.h"
#include "BSSimpleList.h"
#include <windows.h>
#include "shared/FormFactoryBase.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "types/SCRIPT_HEADER.h"

// @f4 0x1404e29b0  shared/tesforms/gameplay/TESScript.cpp:1812
namespace ns_Script_CompileAndRun {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern __declspec(thread) uint8_t Script_m_bSystemOutput;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
    uint32_t saved;
};

enum COMPILER_NAME { COMPILER_A = 0, COMPILER_B = 1 };
class ScriptCompiler;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    bool Run(TESObjectREFR* apThisObject, ScriptLocals* apLocals, TESObjectREFR* apEventObject, bool abAdd);
    bool CompilePartialScript(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject);
    bool CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject);
};

// src: PC_PDB_2019 0x1404e29b0
bool Script::CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject)
{
    ScopedMemoryContext scope(0x12);
    if (!CompilePartialScript(apCompiler, aeCompilerIndex, apOwnerObject))
        return false;
    if (aeCompilerIndex == COMPILER_B)
        Script_m_bSystemOutput = (uint8_t)aeCompilerIndex;
    Run(apOwnerObject, 0, 0, true);
    Script_m_bSystemOutput = 0;
    return true;
}
}   // namespace ns_Script_CompileAndRun

// @f4 0x1404e2a60  shared/tesforms/gameplay/TESScript.cpp:1825
namespace ns_Script_CompilePartialScript {

class TESFileArray;


class Script;
enum COMPILER_NAME : int;
class ScriptCompiler {
public:
    bool CompilePartialScript(Script*, TESObjectREFR*, COMPILER_NAME, bool);
};

class Script : public TESForm {
public:
    bool CompilePartialScript(ScriptCompiler* compiler, COMPILER_NAME name, TESObjectREFR* ref);

private:
    SCRIPT_HEADER header;
};

enum MEM_CONTEXT { kScriptContext = 18 };
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(etMemContextS) {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x1404e2a60
bool Script::CompilePartialScript(ScriptCompiler* apCompiler, COMPILER_NAME aeCompilerIndex, TESObjectREFR* apOwnerObject) {
    AutoMemContext context(kScriptContext, false, __FILE__, __LINE__);
    return apCompiler->CompilePartialScript(this, apOwnerObject, aeCompilerIndex, false) && header.dataSize != 0;
}
}   // namespace ns_Script_CompilePartialScript

// @f4 0x1404e4420  shared/tesforms/gameplay/TESScript.cpp:799
namespace ns_Script_AddPendingDisabledReference {
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}


void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR*>* apList, void (*apDeleter)(TESObjectREFR*, void*), void* apData);

template <class T>
__forceinline void DeleteListNode(BSSimpleList<T>* apNode)
{
    BSSimpleList_TESObjectREFR_RemoveAll(apNode, 0, 0);
    MemoryManager::GetSingleton().Deallocate(apNode, false);
}

template <class T>
__forceinline void ListRemove(BSSimpleList<T>& arList, const T& arItem)
{
    BSSimpleList<T>* pnext = arList.m_pkNext;
    if (!pnext && !arList.m_item)
        return;

    BSSimpleList<T>* pcurrent = &arList;
    BSSimpleList<T>* pprev = &arList;
    while (pcurrent && pcurrent->m_item != arItem) {
        pprev = pcurrent;
        pcurrent = pcurrent->m_pkNext;
    }
    if (!pcurrent)
        return;

    if (pcurrent == &arList) {
        if (pnext) {
            arList.m_pkNext = pnext->m_pkNext;
            arList.m_item = pnext->m_item;
            pnext->m_pkNext = 0;
            DeleteListNode(pnext);
        } else {
            arList.m_item = 0;
        }
    } else {
        pprev->m_pkNext = pcurrent->m_pkNext;
        pcurrent->m_pkNext = 0;
        DeleteListNode(pcurrent);
    }
}

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>& arList, const T& arItem)
{
    if (arList.m_item) {
        BSSimpleList<T>* pnode = (BSSimpleList<T>*)MemoryManager::GetSingleton().Allocate(sizeof(BSSimpleList<T>), 0, false);
        if (pnode) {
            pnode->m_item = arList.m_item;
            pnode->m_pkNext = 0;
        } else {
            pnode = 0;
        }
        pnode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pnode;
    }
    arList.m_item = arItem;
}

class BSCriticalSectionLock {
public:
    BSCriticalSectionLock(CRITICAL_SECTION* apSection) : pSection(apSection) { EnterCriticalSection(pSection); }
    ~BSCriticalSectionLock() { LeaveCriticalSection(pSection); }

    CRITICAL_SECTION* pSection;
};

extern CRITICAL_SECTION Script_ScriptRefListCrit;
extern BSSimpleList<TESObjectREFR*> Script_ReferencesToDisable;
extern BSSimpleList<TESObjectREFR*> Script_ReferencesToEnable;
extern BSSimpleList<TESObjectREFR*> Script_ReferencesToFadeDisable;

class Script {
public:
    static void AddPendingDisabledReference(TESObjectREFR* apRef, bool abFade);
    static bool IsPendingDisabledReference(TESObjectREFR* apRef);
    static bool IsPendingFadeDisabledReference(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1404e4420
void Script::AddPendingDisabledReference(TESObjectREFR* apRef, bool abFade)
{
    BSCriticalSectionLock lock(&Script_ScriptRefListCrit);
    if (apRef) {
        ListRemove(Script_ReferencesToEnable, apRef);
        if (!abFade) {
            if (!IsPendingDisabledReference(apRef))
                ListAddHead(Script_ReferencesToDisable, apRef);
        } else {
            if (!IsPendingFadeDisabledReference(apRef))
                ListAddHead(Script_ReferencesToFadeDisable, apRef);
        }
    }
}
}   // namespace ns_Script_AddPendingDisabledReference

// @f4 0x1404e5ae0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_Script_22_66_9_ctor {
// The constructor of ConcreteObjectFormFactory<Script, 22, 66, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 22 (0x16); then it sets its own vtable.  src: RTTI (the vtables it stores)

class Script;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<Script, 22, 66, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_Script_22_66_9_ctor

// @f4 0x1404e5e60
namespace ns_ConcreteObjectFormFactory_Script_22_66_9_dtor {
// The destructor of ConcreteFormFactory<Script, 22>: clears the factory slot of form type 22 (0x16), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class Script;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_Script_22_66_9_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_Script_22_66_9_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<Script, 22>::ConcreteObjectFormFactory_Script_22_66_9_dtor();
}   // namespace ns_ConcreteObjectFormFactory_Script_22_66_9_dtor

// @f4 0x1429d16a0  shared/tesforms/gameplay/TESScript.cpp:112
namespace ns_init_fQuestScriptDelayTime {
// src: PC_PDB_2019 0x1429d16a0: fQuestScriptDelayTime. One definition, two functions: its dynamic initializer 0x1429d16a0 and its atexit
// destructor 0x142b6c580.
SettingT<INISettingCollection> fQuestScriptDelayTime("fQuestScriptDelayTime:MAIN", 5.0f);
}   // namespace ns_init_fQuestScriptDelayTime

// @f4 0x142b6c580
// src: PC_PDB_2019 0x1429d16a0: fQuestScriptDelayTime. One definition, two functions: its dynamic initializer 0x1429d16a0 and its atexit
// destructor 0x142b6c580.
SettingT<INISettingCollection> fQuestScriptDelayTime("fQuestScriptDelayTime:MAIN", 5.0f);

// @f4 0x142b6c5c0
namespace ns_atexit_sScriptFactory {
// Destroys the global ConcreteFormFactory<Script, 22>: clears the factory slot of form type 22 (0x16), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class Script;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for Script (form type 22).
extern ConcreteFormFactory<Script, 22> sScriptFactory;

// Destroys the global factory at shutdown.
void atexit_sScriptFactory()
{
    sScriptFactory.ConcreteFormFactory<Script, 22>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sScriptFactory
