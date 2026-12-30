// Functions of shared/tesforms/gameplay/TESScriptCompiler in the original source (src: PDB 1.10.155).
#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSSimpleList.h"
#include <string.h>
#include <ctype.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <new>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <limits.h>
#include <intrin.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerList.h"
#include "shared/EffectSetting.h"
#include "TESForm.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "ENUM_FORM_ID.h"
#include "CHUNK_ID.h"
#include "types/SCRIPT_LINE.h"
#include "types/TESFileCollection.h"
#include "types/SCRIPT_LOCAL.h"
#include "types/SCRIPT_HEADER.h"
#include "types/SCRIPT_WORD.h"
#include "types/Script.h"
#include "types/TESObject.h"
#include "types/TESPackage.h"
#include "types/TESCombatStyle.h"
#include "types/BGSListForm.h"
#include "types/BGSMenuIcon.h"
#include "types/BGSPerk.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "SCRIPT_PARAMETER.h"
#include "types/SCRIPT_FUNCTION.h"
#include "types/ScriptCompiler.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "enums/COMPILER_NAME.h"
#include "enums/SCRIPT_ERROR.h"
#include "enums/SCRIPT_OUTPUT.h"

// @f4 0x1404e7250  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptCompiler_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScriptCompiler_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_3917b636_operator_call

// @f4 0x1404e72a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESScriptCompiler_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_4b841932_operator_call

// @f4 0x1404e73e0  shared/tesforms/gameplay/TESScriptCompiler.cpp:126
namespace ns_ScriptCompileData_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void ScriptCompileData_ClearAllScriptLines(void* object);
void ScriptCompileData_ClearAllReferenceObjects(void* object);
void ScriptCompileData_ClearAllVariables(void* object);
void BSSimpleList_SCRIPT_LINE_dtor(void* member);
void BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor(void* member);
void BSSimpleList_ScriptVariable_dtor(void* member);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

struct ScriptCompileData {
    char field_00[0x10];
    void* cScriptName_pString;
    char field_18[0x18];
    void* pOutput;
    char field_38[0x18];
    char member_50[0x10];
    char member_60[0x18];
    char member_78[8];
};

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases the object's storage, tears down its members and frees its buffer.
void ScriptCompileData_dtor(ScriptCompileData* object)
{
    ScriptCompileData_ClearAllScriptLines(object);
    ScriptCompileData_ClearAllReferenceObjects(object);
    ScriptCompileData_ClearAllVariables(object);
    FreeMemory(object->pOutput);
    BSSimpleList_SCRIPT_LINE_dtor(object->member_78);
    BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor(object->member_60);
    BSSimpleList_ScriptVariable_dtor(object->member_50);
    if (object->cScriptName_pString) {
        FreeMemory(object->cScriptName_pString);
        object->cScriptName_pString = 0;
    }
}
}   // namespace ns_ScriptCompileData_dtor

// @f4 0x1404e74a0  shared/tesforms/gameplay/TESScriptCompiler.cpp:191
namespace ns_ScriptCompileData_GetVariable {
enum COMPILER_NAME : int;
enum SCRIPT_ERROR : int;
enum SCRIPT_OUTPUT : int;
struct SCRIPT_REFERENCED_OBJECT;

// src: PDB 1.10.155
struct BSStringT
{
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};


// src: PDB 1.10.155
struct ScriptVariable
{
    SCRIPT_LOCAL data;
    BSStringT cName;
};


// src: PDB 1.10.155
class TESForm
{
public:
    enum FormType : uint8_t
    {
        kGlobal = 11 // src: reasoned name for the global-variable form type
    };

    void* pVtbl;
    TESFileCollection* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    uint16_t sInGameFormFlags;
    FormType cFormType;
};


// src: PC_PDB_2019 0x1404e74a0
class ScriptCompileData
{
public:
    bool GetVariable(SCRIPT_WORD* apCurrentWord);
    bool GetReferencedObject(SCRIPT_WORD* apCurrentWord, bool abSearchVariables, bool abAllowPlayer); // src: PC_PDB_2019 0x1404e7620

    const char* input;
    unsigned int uiInputOffset;
    COMPILER_NAME eCompilerIndex;
    BSStringT cScriptName;
    SCRIPT_ERROR eLastError;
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

TESForm* TESForm_GetFormByEditorID_char(const char* apEditorID);

// src: PC_PDB_2019 0x1404e74a0
bool ScriptCompileData::GetVariable(SCRIPT_WORD* apCurrentWord)
{
    const size_t wordLength = strlen(apCurrentWord->pText);
    if (apCurrentWord->pForm)
    {
        apCurrentWord->uiVariableID = 0;
        return false;
    }
    if (apCurrentWord->uiRefObjectIndex)
    {
        apCurrentWord->uiVariableID = 0;
        apCurrentWord->cVariableType = 0;
        return false;
    }
    apCurrentWord->uiVariableID = 0;

    for (const BSSimpleList<ScriptVariable*>* node = &listVariables; node; node = node->m_pkNext)
    {
        const ScriptVariable* variable = node->m_item;
        if (!variable)
            break;

        if (_strnicmp(variable->cName.pString ? variable->cName.pString : "", apCurrentWord->pText, wordLength) == 0)
        {
            const char* name = variable->cName.pString ? variable->cName.pString : "";
            const unsigned char next = static_cast<unsigned char>(name[wordLength]);
            if (!isalnum(next) && next != '-' && next != '_')
            {
                apCurrentWord->cVariableType = variable->data.bIsInteger ? 's' : 'f';
                apCurrentWord->uiVariableID = variable->data.uiID;
                return true;
            }
        }
    }

    if (pCurrentScript)
    {
        apCurrentWord->cVariableType = pCurrentScript->FindVariable(apCurrentWord->pText, &apCurrentWord->uiVariableID);
        if (apCurrentWord->cVariableType)
            return true;
    }

    const TESForm* form = TESForm_GetFormByEditorID_char(apCurrentWord->pText);
    bool foundGlobal;
    if (form && form->cFormType == TESForm::kGlobal && GetReferencedObject(apCurrentWord, false, false))
    {
        apCurrentWord->cVariableType = 'G';
        foundGlobal = true;
    }
    else
    {
        apCurrentWord->cVariableType = 0;
        foundGlobal = false;
    }
    apCurrentWord->uiVariableID = 0;
    return foundGlobal;
}
}   // namespace ns_ScriptCompileData_GetVariable

// @f4 0x1404e78f0  shared/tesforms/gameplay/TESScriptCompiler.cpp:1024
namespace ns_ScriptCompileData_VerifyReferencedObjectList {
extern uint8_t str_empty[];
extern uint64_t ScriptCompiler_ScriptError(uint64_t, uint64_t, uint64_t);

uint8_t ScriptCompileData_VerifyReferencedObjectList(int64_t self)
{
  uint64_t *value1;
  uint64_t *value2;
  uint64_t scriptError;
  uint8_t *value4;

  value2 = (uint64_t *)(self + 0x60);
  do {
    if ((value2 == (uint64_t *)0x0) ||
       (value1 = (uint64_t *)*value2, value1 == (uint64_t *)0x0)) {
      return (1);
    }
    value2 = (uint64_t *)value2[1];
  } while ((value1[2] != 0) || (*(int *)(value1 + 3) != 0));
  value4 = str_empty;
  if ((uint8_t *)*value1 != (uint8_t *)0x0) {
    value4 = (uint8_t *)*value1;
  }
  scriptError = ScriptCompiler_ScriptError((uint64_t)(self), (uint64_t)("Unknown referenced object \'%s\'."), (uint64_t)(value4));
  return (uint8_t)(scriptError & 0xffffffffffffff00);
}
}   // namespace ns_ScriptCompileData_VerifyReferencedObjectList

// @f4 0x1404e7950  shared/tesforms/gameplay/TESScriptCompiler.cpp:136
namespace ns_ScriptCompileData_ClearAllScriptLines {
struct SCRIPT_LINE;

bool BSSimpleList_SCRIPT_LINE_IsEmpty(const BSSimpleList<SCRIPT_LINE*>* apList);                                                    // BSSimpleList<SCRIPT_LINE*>::IsEmpty
void BSSimpleList_SCRIPT_LINE_RemoveAll(BSSimpleList<SCRIPT_LINE*>* apList, void (*apCallback)(BSSimpleList<SCRIPT_LINE*>*, void*), void* apData);   // ::RemoveAll

// Removes the list's first item (its node is moved up, the second node freed).
inline void RemoveHead(BSSimpleList<SCRIPT_LINE*>* apList)
{
    BSSimpleList<SCRIPT_LINE*>* pNext = apList->m_pkNext;
    if (pNext) {
        apList->m_pkNext = pNext->m_pkNext;
        apList->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        BSSimpleList_SCRIPT_LINE_RemoveAll(pNext, 0, 0);
        MemoryManager::Instance().Deallocate(pNext, false);
    } else {
        apList->m_item = 0;
    }
}

// src: PC_PDB_2019 (layout of the fields this function uses)
class ScriptCompileData {
public:
    void ClearAllScriptLines();

    char acUnknown00[0x78];                       // 0x00 (input, output, header, variables, references, script)
    BSSimpleList<SCRIPT_LINE*> listLines;         // 0x78
};

// src: PC_PDB_2019 0x1404e7950
void ScriptCompileData::ClearAllScriptLines()
{
    BSSimpleList<SCRIPT_LINE*>* pList = &listLines;
    {
        while (pList && !BSSimpleList_SCRIPT_LINE_IsEmpty(pList)) {
            SCRIPT_LINE* pLine = pList->m_item;
            MemoryManager::Instance().Deallocate(pLine, false);
            RemoveHead(pList);
        }
    }
}
}   // namespace ns_ScriptCompileData_ClearAllScriptLines

// @f4 0x1404e7a30  shared/tesforms/gameplay/TESScriptCompiler.cpp:148
namespace ns_ScriptCompileData_ClearAllReferenceObjects {
extern int32_t MemoryManager_Instance_uiinitFence;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct SCRIPT_REFERENCED_OBJECT {
    char* pName;
};

typedef BSSimpleList<SCRIPT_REFERENCED_OBJECT*> RefObjectList;

bool BSSimpleList_SCRIPT_REFERENCED_OBJECT_IsEmpty(RefObjectList* list);
void BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(RefObjectList* list, void (*destroy)(RefObjectList*, void*), void* arg);

class Script;
struct ScriptCompileData {
    const char* input;
    uint32_t uiInputOffset;
    int32_t eCompilerIndex;
    char cScriptName[16];
    int32_t eLastError;
    bool bIsPartialScript;
    uint32_t uiLastLineNumber;
    char* pOutput;
    uint32_t uiOutputOffset;
    char header[20];
    char listVariables[16];
    RefObjectList listRefObjects;
    Script* pCurrentScript;
    char listLines[16];

    void ClearAllReferenceObjects();
};

inline void FreeBlock(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

inline void DestroyFront(RefObjectList* list) {
    SCRIPT_REFERENCED_OBJECT* object = list->m_item;
    if (object) {
        if (object->pName) {
            FreeBlock(object->pName);
            object->pName = 0;
        }
        FreeBlock(object);
    }
    RefObjectList* next = list->m_pkNext;
    if (next) {
        list->m_pkNext = next->m_pkNext;
        list->m_item = next->m_item;
        next->m_pkNext = 0;
        BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(next, 0, 0);
        FreeBlock(next);
    } else {
        list->m_item = 0;
    }
}

// src: PC_PDB_2019 0x1404e7a30
void ScriptCompileData::ClearAllReferenceObjects() {
    RefObjectList* list = &listRefObjects;
    while (list && !BSSimpleList_SCRIPT_REFERENCED_OBJECT_IsEmpty(list))
        DestroyFront(list);
}
}   // namespace ns_ScriptCompileData_ClearAllReferenceObjects

// @f4 0x1404e7b60  shared/tesforms/gameplay/TESScriptCompiler.cpp:160
namespace ns_ScriptCompileData_ClearAllVariables {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct ScriptVariable {
    uint64_t unk00;
    uint64_t unk08;
    void* cName_pString;
};

struct Node {
    ScriptVariable* current;
    Node* link;
};

struct NodeList {
    ScriptVariable* current;
    Node* top;
};

struct ScriptCompileData {
    uint64_t input;
    uint64_t unk08;
    uint64_t cScriptName_pString;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pOutput;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    NodeList listVariables;
    void ClearAllVariables();
};

bool BSSimpleList_ScriptVariable_IsEmpty(NodeList* list);
void BSSimpleList_ScriptVariable_RemoveAll(Node* node, int a, int b);

void ScriptCompileData::ClearAllVariables()
{
    NodeList* list = &listVariables;
    {
        while (list && !BSSimpleList_ScriptVariable_IsEmpty(list)) {
            ScriptVariable* cur = list->current;
            if (cur) {
                void* buf = cur->cName_pString;
                if (buf) {
                    HeapFree(buf);
                    cur->cName_pString = 0;
                }
                HeapFree(cur);
            }
            Node* node = list->top;
            if (node) {
                list->top = node->link;
                list->current = node->current;
                node->link = 0;
                BSSimpleList_ScriptVariable_RemoveAll(node, 0, 0);
                HeapFree(node);
            } else {
                list->current = 0;
            }
        }
    }
}
}   // namespace ns_ScriptCompileData_ClearAllVariables

// @f4 0x1404e7c90  shared/tesforms/gameplay/TESScriptCompiler.cpp:295
// Returns the object itself.
void* ScriptCompiler_ctor(void* self) { return self; }

// @f4 0x1404e7ca0  shared/tesforms/gameplay/TESScriptCompiler.cpp:313
// Does nothing (an empty override or callback).
void ScriptCompiler_dtor()
{
}

// @f4 0x1404e7cb0  shared/tesforms/gameplay/TESScriptCompiler.cpp:485
namespace ns_ScriptCompiler_CompilePartialScript {
class Script;
struct ScriptCompileData
{
    void* input;
    char pad8[0x4];
    int eCompilerIndex;
    bool m10[20];
    uint8_t bIsPartialScript;
    uint8_t pad25[0x4b];
    void* pCurrentScript;
    unsigned char permtail[16];
};

extern uint64_t compilerNames[];
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int);
extern "C" void ScriptCompileData_ctor(ScriptCompileData*);
void ScriptCompileData_dtor(ScriptCompileData*);
uint8_t ScriptCompiler_Compile(void*, void*, ScriptCompileData*);

uint8_t ScriptCompiler_CompilePartialScript(void* self, void* apScript, uint64_t apOwnerObject, int index)
{
    __declspec(align(8)) ScriptCompileData compileData;
    void* saved = apScript;

    ScriptCompileData_ctor(&compileData);
    compileData.eCompilerIndex = index;
    compileData.bIsPartialScript = 1;
    compileData.pCurrentScript = saved;
    if (index != SYSTEM_WINDOW_COMPILER)
    {
        uint64_t vtable = *(uint64_t*)saved;
        if ((((int(*)(void*))((void**)vtable)[0x1c8 / 8])(saved)) != 0)
        {
            void** t1 = *(void***)compileData.pCurrentScript;
            void* str = ((void*(*)(void*))t1[0x1d0 / 8])(compileData.pCurrentScript);
            BSStringT_char_1_DynamicMemoryManagementPol_Set((&compileData.m10)[0], str, 0);
            goto done;
        }
    }
    int idx = compileData.eCompilerIndex;
    void* str = (void*)compilerNames[idx];
    BSStringT_char_1_DynamicMemoryManagementPol_Set(compileData.m10, str, 0);
done:
    compileData.input = (void *)(*(uint64_t*)((uint8_t*)saved + 0x38));
    uint8_t result = ScriptCompiler_Compile(self, saved, &compileData);
    ScriptCompileData_dtor(&compileData);
    return result;
}
}   // namespace ns_ScriptCompiler_CompilePartialScript

// @f4 0x1404e7d80  shared/tesforms/gameplay/TESScriptCompiler.cpp:460
namespace ns_ScriptCompiler_CompileFullScript {

struct Context {
    void* object;
    uint32_t unk08;
    uint32_t argument;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    bool flag;
    uint8_t unk25[0x4b];
    Script* source;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

void ScriptCompileData_ctor(Context* context);
bool ScriptCompiler_Compile(void* owner, Script* source, Context* context);
void ScriptCompileData_dtor(Context* context);

bool ScriptCompiler_CompileFullScript(ScriptCompiler* owner, Script* apScript, uint32_t index)
{
    Context compileData;
    ScriptCompileData_ctor(&compileData);
    compileData.object = apScript->m_text;
    compileData.argument = index;
    compileData.source = apScript;
    compileData.flag = false;
    bool result = ScriptCompiler_Compile(owner, apScript, &compileData);
    ScriptCompileData_dtor(&compileData);
    return result;
}
}   // namespace ns_ScriptCompiler_CompileFullScript

// @f4 0x1404e7e00  shared/tesforms/gameplay/TESScriptCompiler.cpp:2313
namespace ns_ScriptCompiler_StandardCompile {
class TESForm;
class TESObjectREFR;
class TESFile;


class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual bool LoadPartial(TESFile* file);
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, void* copyMap);
    virtual bool AddChange(uint32_t changeFlags);
    virtual void RemoveChange(uint32_t changeFlags);
    virtual bool FindInFileFast(TESFile* file);
    virtual bool CheckSaveGame(void* saveGameBuffer) const;
    virtual void SaveGame(void* saveGameBuffer);
    virtual void LoadGame(void* loadGameBuffer);
    virtual void InitLoadGame(void* loadGameBuffer);
    virtual void FinishLoadGame(void* loadGameBuffer);
    virtual void Revert(void* loadGameBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual uint8_t GetSavedFormType() const;
    virtual void GetFormDetailedString(char* dest, uint32_t size) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const void* data) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool value);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* file);
    virtual void SavePreviewTransform(uint32_t chunk);
    virtual void LoadPreviewTransform(TESFile* file);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual uint32_t GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const void* subTag) const;
    virtual void Copy(TESForm* copy);
    virtual bool BelongsInGroup(void* groupForm, bool allowParentGroups, bool currentOnly);
    virtual void CreateGroupData(void* outGroupForm, void* parentGroup);
    virtual uint32_t GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;

    uint8_t GetFormType() const { return formType; }

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t field_1b;
};

class TESObjectREFR : public TESForm
{
public:
    char field_20[0xc0];
    TESForm* objectReference;
};

class Actor : public TESObjectREFR
{
};

class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    char field_20[0x20];
    uint16_t cellFlags;
};

class TESQuest : public TESForm
{
};

class MagicItem : public TESForm
{
};

class SpellItem : public MagicItem
{
};


class TESObjectBOOK : public TESObject
{
};

class TESActorBase : public TESObject
{
};


class BGSNote : public TESForm
{
};


class TESIdleForm : public TESForm
{
};


class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
};

struct Script
{
    char field_0[0x58];
    TESQuest* ownerQuest;
    TESQuest* GetOwnerQuest() const { return ownerQuest; }
};

struct ScriptCompileData
{
    char field_0[0x70];
    Script* script;
};

struct SCRIPT_LINE
{
    uint32_t uiLineNumber;
    char line[0x200];
    uint32_t uiSize;
    uint32_t uiOffset;
    char output[0x200];
    uint32_t uiOutputSize;
};

struct SCRIPT_PARAMETER
{
    const char* pParamName;
    int type;
    bool optional;
};

struct ScriptParameterTypeInfo
{
    int type;
    bool lookForVariable;
    bool isReference;
};

struct SCRIPT_WORD
{
    SCRIPT_WORD()
    {
        refIndex = 0;
        variableID = 0;
        variableType = 0;
        functionCode = 0;
        form = 0;
        memset(text, 0, sizeof(text));
    }

    char text[0x200];
    uint32_t refIndex;
    char variableType;
    uint32_t functionCode;
    uint32_t variableID;
    TESForm* form;
};

// A form-factory visitor that finds the form type whose name matches.
struct FindObjectTypeHelper
{
    const void* const* vtable;
    const char* typeName;
    int formType;
};

struct MovementSelectIdleState
{
    uint32_t field_0;
    uint32_t field_4;
};

// A movement enumeration visitor that finds the idle state whose name matches.
struct FindMovementIdleEnumHelper
{
    const void* const* vtable;
    MovementSelectIdleState fromState;
    MovementSelectIdleState toState;
    const char* stateName;
    bool found;
};

struct ConsoleManager;

extern ScriptParameterTypeInfo scriptParameterDefs[];
extern TESForm* pMapMarker;
extern ConsoleManager* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char* animGroupInfo[];
extern const char* sexName[];
extern const char* TESActorBaseData_pAlignmentNames[];
extern const char* pCriticalStageNames[];
extern const char* BGSRelationship_pRelationshipText[];
extern const void* const FindObjectTypeHelper_vftable[];
extern const void* const FindMovementIdleEnumHelper_vftable[];

int ScriptCompiler_GetNextWord(ScriptCompileData* compileData, SCRIPT_WORD* word, char* line, uint32_t* lineOffset, bool lookForVariable,
                  bool unknown);
bool ScriptCompileData_GetReferencedObject_SCRIPT_WORD(ScriptCompileData* compileData, SCRIPT_WORD* word, bool unknown1, bool unknown2);
void ScriptCompiler_ScriptError(ScriptCompileData* compileData, const char* format, ...);
void ConsoleLog_PrintLine(ConsoleManager* console, const char* format, ...);
bool TESContainer_ContainerCanHoldType(uint8_t formType);
void* TESObjectREFR_HasContainer(TESObjectREFR* reference);
bool TESScript_IsAnInteger(const char* text);
bool TESScript_IsAFloat(const char* text);
BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
void BSFixedString_dtor(BSFixedString* string);
const char* BSFixedString_QString(const BSFixedString* string);
bool MiscStatManager_GetValue(const BSFixedString* name, uint32_t* stat);
int BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* result, const char* text, int unknown1, uint32_t unknown2);
BGSBaseAlias* TESQuest_GetAlias_BSFixedString(TESQuest* quest, const BSFixedString* name);
int BSFurnitureMarkerUtils_GetFurnitureAnimationFilterTypeFromString(const BSFixedString* name);
void IFormFactory_VisitObjectFactories(FindObjectTypeHelper* visitor);
void IFormFactory_IFactoryVisitor_dtor(FindObjectTypeHelper* visitor);
void MovementLargeDelta_ForEachPossibleFromState(FindMovementIdleEnumHelper* visitor);
void MovementLargeDelta_ForEachPossibleToState(FindMovementIdleEnumHelper* visitor);
void MovementLargeDelta_IEnumVisitor_dtor(FindMovementIdleEnumHelper* visitor);
const char* MagicSystem_GetCastingSourceName(int source);
const char* MagicSystem_GetWardStateName(int state);

inline void InitMovementIdleHelper(FindMovementIdleEnumHelper* helper, const char* stateName)
{
    helper->vtable = FindMovementIdleEnumHelper_vftable;
    helper->fromState.field_0 = 0;
    helper->fromState.field_4 = 0;
    helper->toState.field_0 = 0;
    helper->toState.field_4 = 0;
    helper->found = false;
    helper->stateName = stateName;
}

inline void WriteIdleState(SCRIPT_LINE* line, const MovementSelectIdleState& state)
{
    uint32_t* dest = reinterpret_cast<uint32_t*>(&line->output[line->uiOutputSize]);
    dest[0] = state.field_0;
    dest[1] = state.field_4;
}

inline Actor* AsActor(TESObjectREFR* reference)
{
    return reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
}

// Copies a word for use as a format argument, with every '%' replaced by '0'.
inline void CopySafeText(char* dest, const char* text)
{
    const char* source = text;
    while (*source && static_cast<unsigned int>(source - text) < 0x1ff)
    {
        *dest++ = *source == '%' ? '0' : *source;
        ++source;
    }
    *dest = 0;
}

// Compiles the parameters of a script command line: reads each word, checks it against the parameter type and
// writes its compiled form to the line's output.
// src: console diagnostics name ScriptCompiler::StandardCompile.
bool ScriptCompilerStandardCompile(unsigned short parameterCount, const SCRIPT_PARAMETER* apParameters, SCRIPT_LINE* line,
                   ScriptCompileData* apCompileData)
{
    line->uiOffset = 0;
    char* countDestination = &line->output[line->uiOutputSize];
    *reinterpret_cast<unsigned short*>(countDestination) = parameterCount;
    line->uiOutputSize += 2;

    for (short index = 0; index < parameterCount; ++index)
    {
        bool lookForVariable = scriptParameterDefs[apParameters[index].type].lookForVariable;
        SCRIPT_WORD currentWord;
        int length = ScriptCompiler_GetNextWord(apCompileData, &currentWord, line->line, &line->uiOffset, lookForVariable, false);
        if (!length)
        {
            if (!apParameters[index].optional)
            {
                ScriptCompiler_ScriptError(apCompileData, "Missing parameter %s.\r\nCompiled script not saved!", apParameters[index].pParamName);
                return false;
            }
            *reinterpret_cast<unsigned short*>(countDestination) = index;
            return true;
        }

        if (!lookForVariable && (currentWord.refIndex || currentWord.variableType))
        {
            ScriptCompiler_ScriptError(apCompileData, "Parameter %s may not be a variable.\r\nCompiled script not saved!",
                          apParameters[index].pParamName);
            return false;
        }

        bool isNullReference = false;
        if (scriptParameterDefs[apParameters[index].type].isReference &&
            (!ScriptCompileData_GetReferencedObject_SCRIPT_WORD(apCompileData, &currentWord, false, false) || !currentWord.refIndex))
        {
            if (!apParameters[index].optional || (_stricmp(currentWord.text, "0") && _stricmp(currentWord.text, "nullptr")))
            {
                char cleanedLine[0x200];
                CopySafeText(cleanedLine, currentWord.text);
                ScriptCompiler_ScriptError(apCompileData, "Item '%s' not found for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                              apParameters[index].pParamName);
                return false;
            }
            isNullReference = true;
        }

        if (scriptParameterDefs[apParameters[index].type].isReference)
        {
            if (!isNullReference)
            {
                switch (apParameters[index].type)
                {
                case 3:
                    if (!currentWord.variableID && (!currentWord.form || !TESContainer_ContainerCanHoldType(currentWord.form->GetFormType())))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid inventory object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 53:
                    if (!currentWord.variableID &&
                        (!currentWord.form || (!TESContainer_ContainerCanHoldType(currentWord.form->GetFormType()) && currentWord.form->GetFormType() != 0x5e)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid inventory object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 56:
                    if (!currentWord.variableID && (!currentWord.form || (!currentWord.form->IsObject() && currentWord.form->GetFormType() != 0x5e)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 4:
                case 6:
                case 24:
                case 26:
                    if (!currentWord.variableID)
                    {
                        TESObjectREFR* reference = dynamic_cast<TESObjectREFR*>(currentWord.form);
                        if (!reference)
                        {
                            char cleanedLine[0x200];
                            CopySafeText(cleanedLine, currentWord.text);
                            ScriptCompiler_ScriptError(apCompileData,
                                          "Invalid object reference '%s' for parameter %s.\r\nCompiled script not saved!",
                                          cleanedLine, apParameters[index].pParamName);
                            return false;
                        }

                        switch (apParameters[index].type)
                        {
                        case 26:
                            if (!TESObjectREFR_HasContainer(reference))
                            {
                                char cleanedLine[0x200];
                                CopySafeText(cleanedLine, currentWord.text);
                                ScriptCompiler_ScriptError(
                                    apCompileData,
                                    "Invalid container reference '%s' for parameter %s.\r\nCompiled script not saved!",
                                    cleanedLine, apParameters[index].pParamName);
                                return false;
                            }
                            break;

                        case 24:
                            if (reference->objectReference != pMapMarker)
                            {
                                char cleanedLine[0x200];
                                CopySafeText(cleanedLine, currentWord.text);
                                ScriptCompiler_ScriptError(apCompileData,
                                              "Invalid map marker '%s' for parameter %s.\r\nCompiled script not saved!",
                                              cleanedLine, apParameters[index].pParamName);
                                return false;
                            }
                            break;

                        case 6:
                            if (!AsActor(reference))
                            {
                                char cleanedLine[0x200];
                                CopySafeText(cleanedLine, currentWord.text);
                                ScriptCompiler_ScriptError(apCompileData,
                                              "Invalid actor '%s' for parameter %s.\r\nCompiled script not saved!",
                                              cleanedLine, apParameters[index].pParamName);
                                return false;
                            }
                            break;
                        }
                    }
                    break;

                case 7:
                    if (!currentWord.variableID &&
                        (!currentWord.form || (!dynamic_cast<SpellItem*>(currentWord.form) && !dynamic_cast<TESObjectBOOK*>(currentWord.form))))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid spell item '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 9: {
                    TESObjectCELL* cell = dynamic_cast<TESObjectCELL*>(currentWord.form);
                    if (!currentWord.variableID && (!cell || !cell->IsInterior()))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid interior cell '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 50: {
                    BGSEncounterZone* zone = dynamic_cast<BGSEncounterZone*>(currentWord.form);
                    if (!currentWord.variableID && !zone)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid encounter zone '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 59: {
                    BGSKeyword* keyword = dynamic_cast<BGSKeyword*>(currentWord.form);
                    if (!currentWord.variableID && !keyword)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid keyword '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 60: {
                    BGSLocationRefType* refType = dynamic_cast<BGSLocationRefType*>(currentWord.form);
                    if (!currentWord.variableID && !refType)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid location ref type '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 51: {
                    TESIdleForm* idle = dynamic_cast<TESIdleForm*>(currentWord.form);
                    if (!currentWord.variableID && !idle)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Idle form'%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 37: {
                    BGSListForm* list = dynamic_cast<BGSListForm*>(currentWord.form);
                    if (!currentWord.variableID && !list)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid form list '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 38: {
                    BGSMenuIcon* icon = dynamic_cast<BGSMenuIcon*>(currentWord.form);
                    if (!currentWord.variableID && !icon)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid menu icon '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 39: {
                    BGSPerk* perk = dynamic_cast<BGSPerk*>(currentWord.form);
                    if (!currentWord.variableID && !perk)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid perk '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 40: {
                    BGSNote* note = dynamic_cast<BGSNote*>(currentWord.form);
                    if (!currentWord.variableID && !note)
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid note '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 27:
                    if (!currentWord.variableID &&
                        (!currentWord.form || (currentWord.form->GetFormType() != 0x4a && currentWord.form->GetFormType() != 0x5e)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid worldspace or formlist '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 11:
                    if (!currentWord.variableID && (!currentWord.form || !dynamic_cast<MagicItem*>(currentWord.form)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid magic item '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 31:
                    if (!currentWord.variableID && (!currentWord.form || !dynamic_cast<EffectSetting*>(currentWord.form)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid effect setting '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 12:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x84))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid sound '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 57:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x71))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid music type '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 13: {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x4e))
                    {
                        ScriptCompiler_ScriptError(apCompileData, "Invalid topic '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 14: {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x50))
                    {
                        ScriptCompiler_ScriptError(apCompileData, "Invalid info '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 15: {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x11))
                    {
                        ScriptCompiler_ScriptError(apCompileData, "Invalid race '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 16: {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x0d))
                    {
                        ScriptCompiler_ScriptError(apCompileData, "Invalid class '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                }
                break;

                case 17:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x0e))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid faction '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 19:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x0b))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid global '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 20:
                    if (!currentWord.variableID && (!currentWord.form || (currentWord.form->GetFormType() != 0x2a &&
                                                            currentWord.form->GetFormType() != 0x37 &&
                                                            currentWord.form->GetFormType() != 0x5e)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid furniture object/list '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 21:
                    if (!currentWord.variableID && (!currentWord.form || !dynamic_cast<TESObject*>(currentWord.form)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid object '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 25:
                    if (!currentWord.variableID && (!currentWord.form || !dynamic_cast<TESActorBase*>(currentWord.form)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid actor base '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 29:
                    if (!currentWord.variableID && (!currentWord.form || !dynamic_cast<TESPackage*>(currentWord.form)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid package '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 30:
                    if (!currentWord.variableID && (!currentWord.form || !dynamic_cast<TESCombatStyle*>(currentWord.form)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid combat style '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 33:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x39))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid weather '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 42:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x5d))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Imagespace Modifier '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 43:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x5c))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Imagespace '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 34:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x2d))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid NPC '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 35:
                    if (!currentWord.variableID &&
                        (!currentWord.form || (currentWord.form->GetFormType() != 0x2d && currentWord.form->GetFormType() != 0x0e)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid owner '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 36:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x58))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Effect Shader '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 52:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x6c))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid message '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 61:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x6b))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid location '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 62:
                case 78:
                    if (!currentWord.variableID)
                    {
                        if (!currentWord.form)
                        {
                            char cleanedLine[0x200];
                            CopySafeText(cleanedLine, currentWord.text);
                            ScriptCompiler_ScriptError(apCompileData, "Invalid form '%s' for parameter %s.\r\nCompiled script not saved!",
                                          cleanedLine, apParameters[index].pParamName);
                            return false;
                        }
                        if (currentWord.form->IsReference())
                        {
                            char cleanedLine[0x200];
                            CopySafeText(cleanedLine, currentWord.text);
                            ScriptCompiler_ScriptError(
                                apCompileData,
                                "Form '%s' for parameter %s is a reference, which is not allowed\r\nCompiled script not saved!",
                                cleanedLine, apParameters[index].pParamName);
                            return false;
                        }
                    }
                    break;

                case 79:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x3d))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData, "Invalid Region '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 84:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x0c))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Damage Type '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 55:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x7c))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid EquipSlot '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 67:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x7e))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid BGSScene '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 69:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x7f))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid BGSAssociationType '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 49:
                    if (!currentWord.variableID &&
                        (!currentWord.form || (currentWord.form->GetFormType() != 0x65 && currentWord.form->GetFormType() != 0x5e)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid VoiceType/FormList '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 75:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x3c))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid BGSReferenceEffect '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 77:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x86))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid sound category type '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 80:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x06))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid BGSAction '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 5:
                    if (!currentWord.variableID && (!currentWord.form || currentWord.form->GetFormType() != 0x62))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid ActorValue '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                      apParameters[index].pParamName);
                        return false;
                    }
                    break;

                case 86:
                    if (!currentWord.variableID &&
                        (!currentWord.form || (currentWord.form->GetFormType() != 0x04 && currentWord.form->GetFormType() != 0x5e)))
                    {
                        char cleanedLine[0x200];
                        CopySafeText(cleanedLine, currentWord.text);
                        ScriptCompiler_ScriptError(apCompileData,
                                      "Invalid Keyword/FormList '%s' for parameter %s.\r\nCompiled script not saved!",
                                      cleanedLine, apParameters[index].pParamName);
                        return false;
                    }
                    break;

                default:
                    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,
                                  "Param type '%d' (referenced object) unimplemented in ScriptCompiler::StandardCompile.",
                                  apParameters[index].type);
                    return false;
                }
            }

            char* output = line->output;
            output[line->uiOutputSize] = 'r';
            line->uiOutputSize++;
            *reinterpret_cast<unsigned short*>(&output[line->uiOutputSize]) = static_cast<unsigned short>(currentWord.refIndex);
            line->uiOutputSize += 2;
        }
        else
        {
            switch (apParameters[index].type)
            {
            case 0:
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) = static_cast<unsigned short>(length);
                line->uiOutputSize += 2;
                memcpy(&line->output[line->uiOutputSize], currentWord.text, length);
                line->uiOutputSize += length;
                break;

            case 1:
            case 2:
            case 23:
            case 85: {
                char* output = line->output;
                if (currentWord.refIndex)
                {
                    if (currentWord.variableType == 'G')
                    {
                        output[line->uiOutputSize] = 'G';
                        line->uiOutputSize++;
                    }
                    else
                    {
                        output[line->uiOutputSize] = 'r';
                        line->uiOutputSize++;
                    }
                    *reinterpret_cast<unsigned short*>(&output[line->uiOutputSize]) =
                        static_cast<unsigned short>(currentWord.refIndex);
                    line->uiOutputSize += 2;
                }

                if (currentWord.variableType != 'G')
                {
                    if (currentWord.variableID > 0)
                    {
                        output[line->uiOutputSize] = currentWord.variableType;
                        line->uiOutputSize++;
                        *reinterpret_cast<unsigned short*>(&output[line->uiOutputSize]) =
                            static_cast<unsigned short>(currentWord.variableID);
                        line->uiOutputSize += 2;
                    }
                    else if (apParameters[index].type == 1 || apParameters[index].type == 23 || apParameters[index].type == 85)
                    {
                        if (!TESScript_IsAnInteger(currentWord.text))
                        {
                            char cleanedLine[0x200];
                            CopySafeText(cleanedLine, currentWord.text);
                            ScriptCompiler_ScriptError(apCompileData,
                                          "Unknown variable '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                          apParameters[index].pParamName);
                            return false;
                        }
                        output[line->uiOutputSize] = 'n';
                        line->uiOutputSize++;
                        *reinterpret_cast<int*>(&output[line->uiOutputSize]) = atol(currentWord.text);
                        line->uiOutputSize += 4;
                    }
                    else
                    {
                        if (!TESScript_IsAFloat(currentWord.text))
                        {
                            char cleanedLine[0x200];
                            CopySafeText(cleanedLine, currentWord.text);
                            ScriptCompiler_ScriptError(apCompileData,
                                          "Unknown variable '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                          apParameters[index].pParamName);
                            return false;
                        }
                        output[line->uiOutputSize] = 'z';
                        line->uiOutputSize++;
                        *reinterpret_cast<float*>(&output[line->uiOutputSize]) = static_cast<float>(atof(currentWord.text));
                        line->uiOutputSize += 4;
                    }
                }
            }
            break;

            case 54: {
                short alignment;
                for (alignment = 0; alignment < 5; ++alignment)
                {
                    if (!_stricmp(TESActorBaseData_pAlignmentNames[alignment], currentWord.text))
                        break;
                }
                if (alignment == 5)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(apCompileData, "Invalid alignment '%s' for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[index].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) = alignment;
                line->uiOutputSize += 2;
            }
            break;

            case 58: {
                short stage;
                for (stage = 0; stage < 7; ++stage)
                {
                    if (!_stricmp(pCriticalStageNames[stage], currentWord.text))
                        break;
                }
                if (stage == 7)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid CriticalStage '%s' for parameter %s.\r\nCompiled script not saved!", cleanedLine,
                                  apParameters[index].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) = stage;
                line->uiOutputSize += 2;
            }
            break;

            case 68: {
                int source = 4;
                for (unsigned int i = 0; i < 4 && source == 4; ++i)
                {
                    if (!_stricmp(currentWord.text, MagicSystem_GetCastingSourceName(i)))
                        source = i;
                }
                if (source >= 4)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid Casting Source '%s' for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[index].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) = static_cast<unsigned short>(source);
                line->uiOutputSize += 2;
            }
            break;

            case 70: {
                int state = 3;
                for (unsigned int i = 0; i < 3 && state == 3; ++i)
                {
                    if (!_stricmp(currentWord.text, MagicSystem_GetWardStateName(i)))
                        state = i;
                }
                if (state >= 3)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(apCompileData, "Invalid Ward State '%s' for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[index].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) = static_cast<unsigned short>(state);
                line->uiOutputSize += 2;
            }
            break;

            case 87: {
                BSFixedString propname;
                BSFixedString_ctor_char(&propname, currentWord.text);
                int entryType = BSFurnitureMarkerUtils_GetFurnitureAnimationFilterTypeFromString(&propname);
                if (!entryType)
                {
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid Furniture Entry Type '%s' for parameter %s.\r\nCompiled script not saved!",
                                  currentWord.text, apParameters[index].pParamName);
                    BSFixedString_dtor(&propname);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) =
                    static_cast<unsigned short>(entryType);
                line->uiOutputSize += 2;
                BSFixedString_dtor(&propname);
            }
            break;

            case 66: {
                short rank;
                for (rank = 0; rank < 9; ++rank)
                {
                    if (!_stricmp(BGSRelationship_pRelationshipText[rank], currentWord.text))
                        break;
                }
                if (rank == 9)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid Relationship Rank '%s' for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[index].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) = rank;
                line->uiOutputSize += 2;
            }
            break;

            case 63: {
                TESQuest* quest = apCompileData->script ? apCompileData->script->GetOwnerQuest() : nullptr;
                if (!quest)
                {
                    ScriptCompiler_ScriptError(apCompileData, "No owner quest on script for parameter %s.\r\nCompiled script not saved!",
                                  apParameters[index].pParamName);
                    return false;
                }
                BSFixedString aliasName;
                BGSBaseAlias* alias = TESQuest_GetAlias_BSFixedString(quest, BSFixedString_ctor_char(&aliasName, currentWord.text));
                BSFixedString_dtor(&aliasName);
                if (!alias)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid Alias '%s' for parameter %s in owner quest '%s'.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[index].pParamName, quest->GetFormEditorID());
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) =
                    static_cast<unsigned short>(alias->aliasID);
                line->uiOutputSize += 2;
            }
            break;

            case 41: {
                BSFixedString currFixedString;
                BSFixedString_ctor_char(&currFixedString, currentWord.text);
                uint32_t stat = 0;
                if (!MiscStatManager_GetValue(&currFixedString, &stat))
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(apCompileData, "Invalid misc stat '%s' for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[index].pParamName);
                    BSFixedString_dtor(&currFixedString);
                    return false;
                }
                uint32_t statHash = 0;
                BSCRC32_GenerateCRC_char_ForceCaseMode(&statHash, BSFixedString_QString(&currFixedString), BSCRC32::FORCE_CASE_NONE, 0);
                *reinterpret_cast<uint32_t*>(&line->output[line->uiOutputSize]) = statHash;
                line->uiOutputSize += 4;
                BSFixedString_dtor(&currFixedString);
            }
            break;

            case 28: {
                if (!TESScript_IsAnInteger(currentWord.text))
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid crime type '%s' for parameter %s.  Crime type must be a numeric value from "
                                  "0-%d.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[index].pParamName, 6);
                    return false;
                }
                int crimeType = atol(currentWord.text);
                if (crimeType < 0 || crimeType > 6)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Invalid crime type '%s' for parameter %s.  Crime type must be a numeric value from "
                                  "0-%d.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[index].pParamName, 6);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) =
                    static_cast<unsigned short>(crimeType);
                line->uiOutputSize += 2;
            }
            break;

            case 8: {
                char axis = static_cast<char>(toupper(currentWord.text[0]));
                if (axis != 'X' && axis != 'Y' && axis != 'Z')
                {
                    ScriptCompiler_ScriptError(apCompileData, "Axis (X,Y,Z) required for parameter %s.\r\nCompiled script not saved!",
                                  apParameters[index].pParamName);
                    return false;
                }
                line->output[line->uiOutputSize] = axis;
                line->uiOutputSize++;
            }
            break;

            case 18: {
                int sex = 2;
                if (!_stricmp(currentWord.text, sexName[0]))
                    sex = 0;
                else if (!_stricmp(currentWord.text, sexName[1]))
                    sex = 1;
                if (sex == 2)
                {
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Sex (Male, Female) required for parameter %s.\r\nCompiled script not saved!",
                                  apParameters[index].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) = static_cast<unsigned short>(sex);
                line->uiOutputSize += 2;
            }
            break;

            case 10: {
                int group = 255;
                for (int i = 0; i < 3; ++i)
                {
                    if (!_stricmp(currentWord.text, animGroupInfo[i]))
                    {
                        group = i;
                        break;
                    }
                }
                if (group == 255)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(apCompileData,
                                  "Animation group \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[index].pParamName);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) = static_cast<unsigned short>(group);
                line->uiOutputSize += 2;
            }
            break;

            case 32: {
                FindObjectTypeHelper helper;
                helper.vtable = FindObjectTypeHelper_vftable;
                helper.typeName = currentWord.text;
                helper.formType = 0x7e;
                IFormFactory_VisitObjectFactories(&helper);
                if (helper.formType == 0x7e)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(apCompileData, "Form Type \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                                  cleanedLine, apParameters[index].pParamName);
                    IFormFactory_IFactoryVisitor_dtor(&helper);
                    return false;
                }
                *reinterpret_cast<unsigned short*>(&line->output[line->uiOutputSize]) =
                    static_cast<unsigned short>(helper.formType);
                line->uiOutputSize += 2;
                IFormFactory_IFactoryVisitor_dtor(&helper);
            }
            break;

            case 81: {
                FindMovementIdleEnumHelper helper;
                InitMovementIdleHelper(&helper, currentWord.text);
                MovementLargeDelta_ForEachPossibleFromState(&helper);
                if (!helper.found)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(
                        apCompileData,
                        "Movement Select Idle From State \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                        cleanedLine, apParameters[index].pParamName);
                    MovementLargeDelta_IEnumVisitor_dtor(&helper);
                    return false;
                }
                WriteIdleState(line, helper.fromState);
                line->uiOutputSize += 8;
                MovementLargeDelta_IEnumVisitor_dtor(&helper);
            }
            break;

            case 82: {
                FindMovementIdleEnumHelper helper;
                InitMovementIdleHelper(&helper, currentWord.text);
                MovementLargeDelta_ForEachPossibleToState(&helper);
                if (!helper.found)
                {
                    char cleanedLine[0x200];
                    CopySafeText(cleanedLine, currentWord.text);
                    ScriptCompiler_ScriptError(
                        apCompileData,
                        "Movement Select Idle To State \"%s\" not found for parameter %s.\r\nCompiled script not saved!",
                        cleanedLine, apParameters[index].pParamName);
                    MovementLargeDelta_IEnumVisitor_dtor(&helper);
                    return false;
                }
                WriteIdleState(line, helper.toState);
                line->uiOutputSize += 8;
                MovementLargeDelta_IEnumVisitor_dtor(&helper);
            }
            break;

            default:
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Param type '%d' unimplemented in ScriptCompiler::StandardCompile.",
                              apParameters[index].type);
                return false;
            }
        }
    }

    if (line->uiOffset < line->uiSize)
    {
        ScriptCompiler_ScriptError(apCompileData, "Expected end of line.\r\nCompiled script not saved!");
        return false;
    }
    return true;
}
}   // namespace ns_ScriptCompiler_StandardCompile

// @f4 0x1404eae70  shared/tesforms/gameplay/TESScriptCompiler.cpp:3637
namespace ns_ScriptCompiler_MessageBoxCompile_TESScriptCompiler {
void ScriptCompiler_MessageBoxCompile_bool(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void ScriptCompiler_MessageBoxCompile_TESScriptCompiler(unsigned __int64 asParamCount, unsigned __int64 apParameters, unsigned __int64 apScriptLine, unsigned __int64 apCompileData)
{
	ScriptCompiler_MessageBoxCompile_bool(asParamCount, apParameters, apScriptLine, apCompileData, 1, 0);
}
}   // namespace ns_ScriptCompiler_MessageBoxCompile_TESScriptCompiler

// @f4 0x1404eae90  shared/tesforms/gameplay/TESScriptCompiler.cpp:3651
namespace ns_ScriptCompiler_MessageCompile {
void ScriptCompiler_MessageBoxCompile_bool(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void ScriptCompiler_MessageCompile(unsigned __int64 asParamCount, unsigned __int64 apParameters, unsigned __int64 apScriptLine, unsigned __int64 apCompileData)
{
	ScriptCompiler_MessageBoxCompile_bool(asParamCount, apParameters, apScriptLine, apCompileData, 0, 0);
}
}   // namespace ns_ScriptCompiler_MessageCompile

// @f4 0x1404eaeb0  shared/tesforms/gameplay/TESScriptCompiler.cpp:3665
namespace ns_ScriptCompiler_OldMessageCompile {
void ScriptCompiler_MessageBoxCompile_bool(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned char);

void ScriptCompiler_OldMessageCompile(unsigned __int64 asParamCount, unsigned __int64 apParameters, unsigned __int64 apScriptLine, unsigned __int64 apCompileData)
{
	ScriptCompiler_MessageBoxCompile_bool(asParamCount, apParameters, apScriptLine, apCompileData, 0, 1);
}
}   // namespace ns_ScriptCompiler_OldMessageCompile

// @f4 0x1404eb6a0  shared/tesforms/gameplay/TESScriptCompiler.cpp:1223
namespace ns_ScriptCompiler_IsValidVariableName {
struct Object;
struct Localm228;

struct Object
{
	unsigned char u0;
};

struct Localm228
{
	char pad00[0x200];
	unsigned int u200;
	unsigned char u204;
	char pad205[0x3];
	unsigned __int64 u208;
	unsigned __int64 u210;
	char pad218[0x8];
};

unsigned __int64 TESForm_GetFormByEditorID_char();
extern "C" void* __cdecl memset(void*, int, size_t);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
unsigned char ScriptCompiler_GetFunction(void*);

unsigned char ScriptCompiler_IsValidVariableName(Object* apVarName)
{
	Localm228 checkword;
	if (apVarName)
	{
	if (apVarName->u0)
	{
	unsigned __int64 r0 = TESForm_GetFormByEditorID_char();
	if (!r0)
	{
	checkword.u200 = (unsigned int)r0;
	checkword.u208 = r0;
	checkword.u204 = (unsigned char)r0;
	checkword.u210 = r0;
	memset(&checkword, 0, 0x200);
	strcpy_s((char*)&checkword, 0x200, (const char*)apVarName);
	unsigned char function = ScriptCompiler_GetFunction(&checkword);
	return !(unsigned char)function;
	}
	}
	}
	return 0;
}
}   // namespace ns_ScriptCompiler_IsValidVariableName

// @f4 0x1404eb730  shared/tesforms/gameplay/TESScriptCompiler.cpp:320
namespace ns_ScriptCompiler_ScriptError {
class ScriptCompileData;
class BSString;

extern const char str_empty[];
extern const char str_SCRIPTS_Script_s_line_u_s[];
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void* imp_vsprintf;

int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSString* result, const char* format, ...);
void ConsoleLog_PrintLine(void* consoleLog, const char* text);
void MemoryManager_UpdateInitState(void* pool, unsigned int* initState);
void MemoryManager_Deallocate(void* pool, void* block, bool aligned);

class BSString
{
public:
    char* data;
    unsigned int length;
};

class Script;
class ScriptCompileData
{
public:
    const char* input;
    unsigned int uiInputOffset;
    unsigned int eCompilerIndex;
    BSString cScriptName;
    unsigned int eLastError;
    bool bIsPartialScript;
    unsigned int uiLastLineNumber;
    char* pOutput;
    unsigned int uiOutputOffset;
    uint8_t header[20];
    uint8_t listVariables[16];
    uint8_t listRefObjects[16];
    Script* pCurrentScript;
    uint8_t listLines[16];
};

class ScriptCompiler
{
public:
    static void ScriptError(ScriptCompileData* apCompileData, const char* text, ...);
};

// src: PC_PDB_2019 0x1404eb730
void ScriptCompiler::ScriptError(ScriptCompileData* apCompileData, const char* text, ...)
{
    char buffer[0x110];

    ((int (__cdecl*)(char*, const char*, ...))imp_vsprintf)(buffer, text, (va_list)((uint8_t*)&text + 8));

    BSString cErrorMessage;
    cErrorMessage.data = nullptr;
    cErrorMessage.length = 0;

    const char* scriptName = apCompileData->cScriptName.data;
    const char* name = scriptName ? scriptName : str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&cErrorMessage, str_SCRIPTS_Script_s_line_u_s, name, apCompileData->uiLastLineNumber, buffer);

    if (apCompileData->eCompilerIndex == SYSTEM_WINDOW_COMPILER)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, buffer);

    char* data = cErrorMessage.data;
    if (data) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, data, false);
    }
}
}   // namespace ns_ScriptCompiler_ScriptError

// @f4 0x1404eb800  shared/tesforms/gameplay/TESScriptCompiler.cpp:1731
struct RecordDescriptor;

extern RecordDescriptor scriptConsole[];
extern RecordDescriptor scriptFunctions_2[];

RecordDescriptor* ScriptCompiler_GetFunctionDef(int32_t recordId)
{
    if (recordId >= 0x100 && recordId <= 0x308)
        return reinterpret_cast<RecordDescriptor*>(reinterpret_cast<char*>(scriptConsole) + static_cast<int64_t>(recordId - 0x100) * 0x50);
    if (recordId >= 0x1000 && recordId <= 0x1331)
        return reinterpret_cast<RecordDescriptor*>(reinterpret_cast<char*>(scriptFunctions_2) + static_cast<int64_t>(recordId - 0x1000) * 0x50);
    return 0;
}

// @f4 0x1404eb860  shared/tesforms/gameplay/TESScriptCompiler.cpp:349
namespace ns_ScriptCompiler_Compile {

struct ListNode {
    SCRIPT_LINE* item;
    ListNode* next;
};

struct Script {
    char pad_00[0x2c];
    int32_t m_header_m_uiLastID;
    uint8_t m_header_bIsQuestScript;
    uint8_t m_header_bIsMagicEffectScript;
    uint8_t m_header_bIsCompiled;
};

struct ScriptCompileData {
    void* input;
    char pad_08[0x18];
    int32_t eLastError;
    uint8_t bIsPartialScript;
    char pad_25[3];
    int32_t uiLastLineNumber;
    char pad_2c[0xc];
    int32_t uiOutputOffset;
    char pad_3c[8];
    int32_t header_dataSize;
    int32_t header_m_uiLastID;
    uint8_t header_bIsQuestScript;
    uint8_t header_bIsMagicEffectScript;
    char pad_4e[0x2a];
    ListNode listLines;
};

struct Context;

extern char str_You_need_to_start_scripts_with_scriptnam;
uint32_t ScriptCompiler_GetNextExpression(Context* context, ScriptCompileData* target);
bool ScriptCompiler_VerifyBlocks(Context* context, ScriptCompileData* target);
void ScriptCompiler_ScriptError(ScriptCompileData* target, const void* text);
bool ScriptCompiler_CompileLine(Context* context, Script* source, ScriptCompileData* target, SCRIPT_LINE* item);
bool ScriptCompileData_VerifyReferencedObjectList(ScriptCompileData* target);
void Script_Init(Script* source, ScriptCompileData* target);

bool ScriptCompiler_Compile(Context* context, Script* apScript, ScriptCompileData* apCompileData)
{
    if (!apScript || !apCompileData)
        return false;
    apScript->m_header_bIsCompiled = 0;
    apCompileData->header_bIsQuestScript = apScript->m_header_bIsQuestScript;
    apCompileData->header_bIsMagicEffectScript = apScript->m_header_bIsMagicEffectScript;
    apCompileData->header_m_uiLastID = apScript->m_header_m_uiLastID;
    if (apCompileData->input) {
        while (ScriptCompiler_GetNextExpression(context, apCompileData) != 0xffff) {
        }
        if (apCompileData->eLastError > ERROR_SCRIPT_NOERROR)
            return false;
        apCompileData->uiLastLineNumber = 0;
        if (!apCompileData->bIsPartialScript) {
            ListNode* node = &apCompileData->listLines;
            if (!node || (!node->next && !node->item)) {
                ScriptCompiler_ScriptError(apCompileData, &str_You_need_to_start_scripts_with_scriptnam);
                return false;
            }
            int32_t kind = node->item->sExpression;
            if (kind == 0xffff)
                return false;
            if (kind != 0x1d) {
                ScriptCompiler_ScriptError(apCompileData, &str_You_need_to_start_scripts_with_scriptnam);
                return false;
            }
            if (!ScriptCompiler_VerifyBlocks(context, apCompileData))
                return false;
        }
    }
    ListNode* node = &apCompileData->listLines;
    if (node) {
        do {
            if (!node->next && !node->item)
                break;
            SCRIPT_LINE* item = node->item;
            apCompileData->uiLastLineNumber = item->uiLineNumber;
            if (!ScriptCompiler_CompileLine(context, apScript, apCompileData, item))
                return false;
            node = node->next;
        } while (node);
    }
    apCompileData->header_dataSize = apCompileData->uiOutputOffset;
    if (!ScriptCompileData_VerifyReferencedObjectList(apCompileData))
        return false;
    Script_Init(apScript, apCompileData);
    apScript->m_header_bIsCompiled = 1;
    return true;
}
}   // namespace ns_ScriptCompiler_Compile

// @f4 0x1404ec590  shared/tesforms/gameplay/TESScriptCompiler.cpp:549
#pragma push_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
namespace ns_ScriptCompiler_GetNextExpression {
#define BSSIMPLELIST_SPECIAL_MEMBERS

extern const char str_Syntax_Error_s_Could_not_parse_this_line[]; // format for the line-read error
extern const char str_Script_command_s_is_a_console_only_comma[]; // format for the console-only command error
extern const char str_Script_command_s_not_found[]; // format for the command-not-found error
extern const char str_Syntax_Error_Missing_script_name[]; // format for the missing script name error
extern const char str_Syntax_Error_No_condition_specified_for[]; // format for the empty script name error

class Script;
class ScriptVariable;
struct SCRIPT_REFERENCED_OBJECT;

enum SCRIPT_OUTPUT {}; // src: PC_PDB_2019 0x1404ec590
enum SCRIPT_ERROR {};
enum COMPILER_NAME {};


template <class T, int Length, class Policy>
class BSStringT
{
public:
    bool Set(const char* text, uint64_t length);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint8_t unknown00c[4];
};

struct SCRIPT_LINE // src: PC_PDB_2019 (member layout)
{
    SCRIPT_LINE()
    {
        uiLineNumber = 0;
        uiSize = 0;
        uiOffset = 0;
        uiOutputSize = 0;
        eScriptError = (SCRIPT_ERROR)0;
        memset(pLine, 0, sizeof(pLine));
        memset(pOutput, 0, sizeof(pOutput));
    }

    uint32_t uiLineNumber;
    char pLine[512];
    uint32_t uiSize;
    uint32_t uiOffset;
    char pOutput[512];
    uint32_t uiOutputSize;
    SCRIPT_OUTPUT sExpression;
    uint32_t uiRefObjectIndex;
    SCRIPT_ERROR eScriptError;
};

struct SCRIPT_WORD // src: PC_PDB_2019 (member layout)
{
    SCRIPT_WORD()
    {
        uiRefObjectIndex = 0;
        eFunctionCode = (SCRIPT_OUTPUT)0;
        uiVariableID = 0;
        cVariableType = 0;
        pForm = 0;
        memset(pText, 0, sizeof(pText));
    }

    char pText[512];
    uint32_t uiRefObjectIndex;
    char cVariableType;
    SCRIPT_OUTPUT eFunctionCode;
    uint32_t uiVariableID;
    TESForm* pForm;
};

class ScriptCompileData // src: PC_PDB_2019 (member layout)
{
public:
    const char* input;
    uint32_t uiInputOffset;
    COMPILER_NAME eCompilerIndex;
    BSStringT<char, -1, DynamicMemoryManagementPol> cScriptName;
    SCRIPT_ERROR eLastError;
    bool bIsPartialScript;
    uint8_t unknown025[3];
    uint32_t uiLastLineNumber;
    char* pOutput;
    uint32_t uiOutputOffset;
    uint8_t unknown03c[0x14];
    BSSimpleList<ScriptVariable*> listVariables;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;
    Script* pCurrentScript;
    BSSimpleList<SCRIPT_LINE*> listLines;
};

class ScriptCompiler // src: PC_PDB_2019 0x1404ec590
{
public:
    static void ScriptError(ScriptCompileData* apCompileData, const char* format, ...);

protected:
    SCRIPT_OUTPUT GetNextExpression(ScriptCompileData* apCompileData);
    static int GetNextLine(ScriptCompileData* apCompileData, SCRIPT_LINE* line);
    static int GetNextWord(ScriptCompileData* apCompileData, SCRIPT_WORD* word, const char* text, uint32_t& offset, bool first, bool second);
};


namespace
{
    void CleanText(char* cleanedText, const char* text)
    {
        char* dest = cleanedText;
        const char* source = text;
        while (*source != 0 && (uint32_t)(source - text) < 0x1ff)
        {
            *dest++ = (*source == '%') ? '0' : *source;
            ++source;
        }
        *dest = 0;
    }

    void CleanLineText(char* cleanedText, const char* text)
    {
        char* dest = cleanedText;
        const char* source = text;
        while (*source != 0 && (uint32_t)(source - text) < 0x1ff)
        {
            if (*source == '%') *dest = '0'; else *dest = *source;
            ++dest; ++source;
        }
        *dest = 0;
    }

    __forceinline void AppendLine(BSSimpleList<SCRIPT_LINE*>* node, SCRIPT_LINE* line) // without the forced inline the compiled function is 1088 bytes and leaves the list append as a call
    {
        while (node->m_pkNext != 0)
            node = node->m_pkNext;
        if (node->m_item != 0)
        {
            BSSimpleList<SCRIPT_LINE*>* newNode = ::new (MemoryManager::Instance().Allocate(sizeof(BSSimpleList<SCRIPT_LINE*>), 0, false)) BSSimpleList<SCRIPT_LINE*>(line);
            node->m_pkNext = newNode;
        }
        else
        {
            node->m_item = line;
        }
    }
}

SCRIPT_OUTPUT ScriptCompiler::GetNextExpression(ScriptCompileData* apCompileData) // src: PC_PDB_2019 0x1404ec590
{
    if (apCompileData->uiInputOffset >= strlen(apCompileData->input))
        return (SCRIPT_OUTPUT)0xffff;

    SCRIPT_LINE* line = ::new (MemoryManager::Instance().Allocate(sizeof(SCRIPT_LINE), 0, false)) SCRIPT_LINE;
    line->uiLineNumber = apCompileData->uiLastLineNumber + 1;

    int lineResult = GetNextLine(apCompileData, line);
    if (lineResult == 0)
    {
        apCompileData->eLastError = line->eScriptError;
        MemoryManager::Instance().Deallocate(line, false);
        return (SCRIPT_OUTPUT)0xffff;
    }
    apCompileData->uiInputOffset += lineResult;

    SCRIPT_WORD currentWord;
    char* pLine = line->pLine; // the line text pointer, read again below
    int wordResult = GetNextWord(apCompileData, &currentWord, pLine, line->uiOffset, true, true);
    if (wordResult == 0)
    {
        char cleanedLine[512];
        CleanLineText(cleanedLine, line->pLine);
        ScriptError(apCompileData, str_Syntax_Error_s_Could_not_parse_this_line, cleanedLine);
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    line->uiRefObjectIndex = currentWord.uiRefObjectIndex;
    bool bIsFunctionCode = currentWord.cVariableType == 0x58; // tested again for the not-found branch below
    if (bIsFunctionCode && (uint32_t)currentWord.eFunctionCode - 0x100 <= 0x208 && apCompileData->eCompilerIndex != SYSTEM_WINDOW_COMPILER)
    {
        char cleanedLine[512];
        CleanText(cleanedLine, currentWord.pText);
        ScriptError(apCompileData, str_Script_command_s_is_a_console_only_comma, cleanedLine);
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }
    if (!bIsFunctionCode)
    {
        ++apCompileData->uiLastLineNumber;
        char cleanedLine[512];
        CleanText(cleanedLine, currentWord.pText);
        ScriptError(apCompileData, str_Script_command_s_not_found, cleanedLine);
        apCompileData->eLastError = (SCRIPT_ERROR)0xd;
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    line->sExpression = currentWord.eFunctionCode;
    line->uiSize -= line->uiOffset;
    memmove_s(pLine, 0x200, line->pLine + line->uiOffset, line->uiSize + 1);
    apCompileData->uiLastLineNumber = line->uiLineNumber;

    if (line->sExpression == FLOW_SCRIPTNAME)
    {
        uint32_t uiOffset = 0;
        SCRIPT_WORD scriptWord;
        int secondResult = GetNextWord(apCompileData, &scriptWord, pLine, uiOffset, false, false);
        if (secondResult != 0)
        {
            apCompileData->cScriptName.Set(scriptWord.pText, 0);
        }
        else
        {
            ScriptError(apCompileData, str_Syntax_Error_Missing_script_name);
            apCompileData->eLastError = (SCRIPT_ERROR)1;
            delete line;
            return (SCRIPT_OUTPUT)0xffff;
        }
    }

    if ((line->sExpression == FLOW_IF || line->sExpression == FLOW_ELSEIF) && pLine[0] == 0)
    {
        ScriptError(apCompileData, str_Syntax_Error_No_condition_specified_for);
        apCompileData->eLastError = (SCRIPT_ERROR)6;
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    AppendLine(&apCompileData->listLines, line);
    return line->sExpression;
}
}   // namespace ns_ScriptCompiler_GetNextExpression
#pragma pop_macro("BSSIMPLELIST_SPECIAL_MEMBERS")

// @f4 0x1404eca70  shared/tesforms/gameplay/TESScriptCompiler.cpp:703
namespace ns_ScriptCompiler_GetNextLine {
struct SCRIPT_LINE {
    unsigned lineNumber;
    char line[512];
    unsigned size, offset;
    char output[512];
    unsigned outputSize;
    int expression;
    unsigned refObjectIndex;
    int scriptError;
};
class ScriptCompileData {
public:
    const char* input;
    unsigned inputOffset;
};
class ScriptCompiler {
public:
    static void ScriptError(ScriptCompileData* apCompileData, const char* apFormat, ...);
protected:
    static int GetNextLine(ScriptCompileData* apCompileData, SCRIPT_LINE* pScriptLine);
};

// src: PC_PDB_2019 0x1404eca70
int ScriptCompiler::GetNextLine(ScriptCompileData* apCompileData, SCRIPT_LINE* pScriptLine)
{
    const char* pInput = apCompileData->input + apCompileData->inputOffset;
    int iLength = 0;
    bool bEmpty = true;
    for (;;) {
        char c = pInput[iLength++];

        switch (c) {
        case '\0':
        case '\n':
            break;
        case ';':
            while (c != '\0' && c != '\n')
                c = pInput[iLength++];
        case '\r':
            if (c != '\0' && pInput[iLength] == '\n')
                ++iLength;
            break;
        default:
            if (pScriptLine->size + 1 >= 512) {
                ScriptError(apCompileData, "Max script line length (%d characters) exceeded.", 512);
                pScriptLine->scriptError = 16;
                return 0;
            }
            if (isalnum((unsigned char)c) || c == '"')
                bEmpty = false;
            else if (bEmpty)
                continue;
            pScriptLine->line[pScriptLine->size++] = c;
            continue;
        }
        if (!bEmpty) {
            while (pScriptLine->size && (pScriptLine->line[pScriptLine->size - 1] == ' ' || pScriptLine->line[pScriptLine->size - 1] == '\t'))
                pScriptLine->line[--pScriptLine->size] = '\0';
            if (pScriptLine->size) {
                pScriptLine->line[pScriptLine->size] = '\0';
                return iLength;
            }
        } else if (c == '\0')
            return 0;
        ++pScriptLine->lineNumber;
        pScriptLine->size = 0;
        memset(pScriptLine->line, 0, sizeof(pScriptLine->line));
    }
}
}   // namespace ns_ScriptCompiler_GetNextLine

// @f4 0x1404ecc00  shared/tesforms/gameplay/TESScriptCompiler.cpp:1753
namespace ns_ScriptCompiler_VerifyBlocks {
// The error text for a line that sits outside every begin/end block.
extern const char str_All_script_commands_must_be_inside_a_beg[];

// One line of a console script being compiled.  src: PC_PDB_2019 (class name)
struct ScriptLine {
    uint32_t lineNumber;  // src: reasoned name
    uint32_t unk004;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    int32_t statement;  // src: reasoned name
};

// The state of one script compilation.  src: PC_PDB_2019 (class name)
class ScriptCompileData {
public:
    uint64_t input;
    uint64_t unk08;
    uint64_t cScriptName_pString;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t errorLine;  // src: reasoned name
    uint32_t unk2c;
    uint64_t pOutput;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t listVariables_m_item;
    uint64_t listVariables_m_pkNext;
    uint64_t listRefObjects_m_item;
    uint64_t listRefObjects_m_pkNext;
    uint64_t pCurrentScript;
    BSSimpleList<ScriptLine*> lines;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class ScriptCompiler {
public:
    // src: PC_PDB_2019 0x1404eb730
    static void ScriptError(ScriptCompileData* data, const char* format, ...);

protected:
    bool VerifyBlocks(ScriptCompileData* data);
};

// Checks that every statement lies in a begin/end block and that blocks are neither nested nor unbalanced.
// src: PC_PDB_2019 0x1404ecc00
bool ScriptCompiler::VerifyBlocks(ScriptCompileData* apCompileData)
{
    bool inBlock = false;
    for (BSSimpleList<ScriptLine*>* node = &apCompileData->lines; node && (node->m_pkNext || node->m_item); node = node->m_pkNext) {
        ScriptLine* line = node->m_item;
        switch (line->statement) {
        case 0x10:
            if (inBlock) {
                apCompileData->errorLine = line->lineNumber;
                ScriptError(apCompileData, "Nested begin/end blocks are not allowed.");
                return false;
            }
            inBlock = true;
            break;
        case 0x11:
            if (!inBlock) {
                apCompileData->errorLine = line->lineNumber;
                ScriptError(apCompileData, "End without matching Begin.");
                return false;
            }
            inBlock = false;
            break;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x1D:
        case 0x1F:
            break;
        default:
            if (!inBlock) {
                apCompileData->errorLine = line->lineNumber;
                ScriptError(apCompileData, str_All_script_commands_must_be_inside_a_beg);
                return false;
            }
            break;
        }
    }
    return true;
}
}   // namespace ns_ScriptCompiler_VerifyBlocks

// @f4 0x1404ecd20  shared/tesforms/gameplay/TESScriptCompiler.cpp:1823
namespace ns_ScriptCompiler_CountBlockLines {
struct ScriptLine
{
    uint32_t number;
    uint8_t parsedText[0x40c];
    int32_t opcode;
};

struct ScriptLineNode
{
    ScriptLine* line;
    ScriptLineNode* next;
};

struct ScriptCompiler
{
    uint8_t compilerState[0x78];
    ScriptLineNode lines;
};

struct ScriptBlock;

void ScriptCompiler_ScriptError(ScriptCompiler* compiler, const char* message, ...);

int32_t ScriptCompiler_CountBlockLines(ScriptBlock* block, ScriptCompiler* apCompileData, const uint32_t& apStartingLine)
{
    int32_t statementCount = 0;
    int32_t foundEnd = 0;
    for (ScriptLineNode* node = &apCompileData->lines;
         node && (node->next || node->line); node = node->next)
    {
        if (foundEnd)
            return statementCount;

        ScriptLine* line = node->line;
        if (line->number > apStartingLine)
        {
            switch (line->opcode)
            {
            case 0x10:
                ScriptCompiler_ScriptError(apCompileData, "Nested begin/end blocks are not allowed.");
                return -1;
            case 0x11:
                foundEnd = 1;
                break;
            case 0x12:
            case 0x13:
            case 0x14:
                break;
            case 0xffff:
                ScriptCompiler_ScriptError(apCompileData, "Begin without matching end starting on line %u.", apStartingLine);
                return -1;
            default:
                ++statementCount;
                break;
            }
        }
    }
    if (foundEnd)
        return statementCount;

    ScriptCompiler_ScriptError(apCompileData, "Mismatched begin/end block starting on line %u.", apStartingLine);
    return -1;
}
}   // namespace ns_ScriptCompiler_CountBlockLines

// @f4 0x1404ecdf0  shared/tesforms/gameplay/TESScriptCompiler.cpp:1883
namespace ns_ScriptCompiler_CountIfLines {
// One compiled script line: its number, then its first token's type at +0x410.
struct ScriptLine {
    uint32_t lineNumber;
    uint8_t pad04[0x40c];
    int32_t token;
};

// A node of the singly linked list of script lines.
struct ScriptLineNode {
    ScriptLine* item;
    ScriptLineNode* next;
};

// The script compiler; its list of lines is at +0x78.
struct ScriptCompiler {
    uint8_t pad00[0x78];
    ScriptLineNode lines;
    int CountIfLines(ScriptCompiler* compiler, const uint32_t* line);
};

extern const char str_Mismatched_if_else_endif_block_starting[];

void ScriptCompiler_ScriptError(ScriptCompiler* compiler, const char* format, ...);

// Counts the lines after the given one up to the else/elseif/endif that closes its block, skipping nested
// if blocks (at most 10 deep) and lines of types 0x12-0x14. Reports an error and returns -1 when the block
// is never closed, nests too deep or meets a mismatched if/else/endif.
int ScriptCompiler::CountIfLines(ScriptCompiler* apCompileData, const uint32_t* apStartingLine)
{
    int count = 0;
    int depth = 0;
    int found = 0;
    for (ScriptLineNode* node = &apCompileData->lines; node && (node->next || node->item) && !found; node = node->next) {
        ScriptLine* current = node->item;
        if (current->lineNumber > *apStartingLine) {
            switch (current->token) {
            case 0x12:
            case 0x13:
            case 0x14:
                break;
            case 0x16:
                ++depth;
                ++count;
                if (depth >= 10) {
                    ScriptCompiler_ScriptError(apCompileData, "Max nesting of %d exceeded.", 10);
                    return -1;
                }
                break;
            case 0x17:
            case 0x18:
                if (depth == 0)
                    found = 1;
                else
                    ++count;
                break;
            case 0x19:
                if (depth == 0) {
                    found = 1;
                } else {
                    --depth;
                    ++count;
                }
                break;
            case 0xffff:
                ScriptCompiler_ScriptError(apCompileData, "Mismatched if/else/endif.");
                return -1;
            default:
                ++count;
                break;
            }
        }
    }
    if (found)
        return count;
    ScriptCompiler_ScriptError(apCompileData, str_Mismatched_if_else_endif_block_starting, *apStartingLine);
    return -1;
}
}   // namespace ns_ScriptCompiler_CountIfLines

// @f4 0x1404ecf00  shared/tesforms/gameplay/TESScriptCompiler.cpp:1966
namespace ns_ScriptCompiler_ReplaceVariablesAndFunctions {
struct ScriptCompiler;
struct ScriptParameter;
struct ScriptCompileData {
    const char* input;
    unsigned inputOffset;
    int compilerIndex;
    struct { char* data; unsigned short length, capacity; } scriptName;
    int lastError;
    bool partial;
    unsigned lastLine;
    char* output;
    unsigned outputOffset;
    unsigned variables, references, dataSize, lastID;
    bool questScript;
};

struct ScriptLine {
    unsigned lineNumber;
    char line[512];
    unsigned size, offset;
    char output[512];
    unsigned outputSize;
    int expression;
    unsigned refObjectIndex;
    int scriptError;

    ScriptLine() : lineNumber(0), size(0), offset(0), outputSize(0), scriptError(0) {
        memset(line, 0, sizeof(line));
        memset(output, 0, sizeof(output));
    }
};

typedef bool (*CompileFunction)(unsigned short, const ScriptParameter*, ScriptLine*, ScriptCompileData*);

struct ScriptFunction {
    const char* name;
    const char* shortName;
    int opcode;
    const char* help;
    bool referenceFunction;
    unsigned short paramCount;
    const ScriptParameter* parameters;
    void* execute;
    CompileFunction compile;
    void* condition;
    bool editorFilter, invalidatesCellList;
};

struct ScriptToken {
    char text[512];
    unsigned reference;
    char kind;
    int opcode;
    unsigned variable;
    void* form;

    ScriptToken() {
        reference = 0;
        opcode = 0;
        kind = 0;
        variable = 0;
        form = 0;
        memset(text, 0, sizeof(text));
    }
};

extern ScriptFunction scriptConsole[], scriptFunctions_2[];
extern int ScriptCompiler_GetNextWord(ScriptCompileData*, ScriptToken*, const char*, unsigned*, bool, bool);
extern bool ScriptCompileData_GetReferencedObject_SCRIPT_WORD(ScriptCompileData*, ScriptToken*, bool, bool);
extern void ScriptCompiler_ScriptError(ScriptCompileData*, const char*, ...);

struct DiagnosticName {
    char text[512];

    explicit DiagnosticName(const char* name) {
        char* dst = text;
        const char* src = name;
        while (*src && static_cast<unsigned>(src - name) < sizeof(text) - 1) {
            *dst++ = *src == '%' ? '0' : *src;
            ++src;
        }
        *dst = 0;
    }
};

unsigned ScriptCompiler_ReplaceVariablesAndFunctions(ScriptCompiler*, ScriptCompileData* apCompileData, const ScriptLine* apScriptLine,
                       const char* apPostfix, char* apExpLine) {
    size_t length = strlen(apPostfix);
    unsigned written = 0;
    for (unsigned n = 0; n < length; ++n) {
        if (isalpha(static_cast<unsigned char>(apPostfix[n])) || apPostfix[n] == '"') {
            ScriptToken currentWord;
            if (!ScriptCompiler_GetNextWord(apCompileData, &currentWord, apPostfix, &n, true, true))
                return 0;
            if (currentWord.reference) {
                if (currentWord.kind == 'G')
                    apExpLine[written++] = currentWord.kind;
                else
                    apExpLine[written++] = 'r';
                *reinterpret_cast<unsigned short*>(apExpLine + written) = static_cast<unsigned short>(currentWord.reference);
                written += 2;
            }
            if (currentWord.variable > 0) {
                apExpLine[written++] = currentWord.kind;
                *reinterpret_cast<unsigned short*>(apExpLine + written) = static_cast<unsigned short>(currentWord.variable);
                written += 2;
            } else if (currentWord.kind == 'X') {
                apExpLine[written++] = currentWord.kind;
                *reinterpret_cast<unsigned short*>(apExpLine + written) = static_cast<unsigned short>(currentWord.opcode);
                written += 2;
                ScriptFunction* function = 0;
                if (currentWord.opcode >= 0x100 && currentWord.opcode < 0x309)
                    function = &scriptConsole[currentWord.opcode - 0x100];
                else if (currentWord.opcode >= 0x1000 && currentWord.opcode < 0x1332)
                    function = &scriptFunctions_2[currentWord.opcode - 0x1000];
                if (!function) {
                    ScriptCompiler_ScriptError(apCompileData, "Syntax Error.  Undefined function '%s'.", DiagnosticName(currentWord.text).text);
                    return 0;
                }
                if (function->referenceFunction && apCompileData->questScript && !currentWord.reference) {
                    ScriptCompiler_ScriptError(apCompileData, "Reference function '%s' requires explicit reference in quest script.", DiagnosticName(currentWord.text).text);
                    return 0;
                }
                if (function->parameters) {
                    const ScriptParameter* parameters = function->parameters;
                    CompileFunction compile = function->compile;
                    unsigned short paramCount = function->paramCount;
                    ScriptLine tempLine;
                    strcpy_s(tempLine.line, sizeof(tempLine.line), apPostfix + n);
                    tempLine.outputSize = 0;
                    tempLine.lineNumber = apScriptLine->lineNumber;
                    if (!compile(paramCount, parameters, &tempLine, apCompileData))
                        return 0;
                    unsigned size = tempLine.outputSize;
                    *reinterpret_cast<unsigned short*>(apExpLine + written) = static_cast<unsigned short>(size);
                    written += 2;
                    memcpy(apExpLine + written, tempLine.output, size);
                    written += size;
                    n += tempLine.offset;
                } else {
                    *reinterpret_cast<unsigned short*>(apExpLine + written) = 0;
                    written += 2;
                }
            } else if (currentWord.kind != 'G') {
                if (currentWord.reference || !ScriptCompileData_GetReferencedObject_SCRIPT_WORD(apCompileData, &currentWord, false, false)) {
                    ScriptCompiler_ScriptError(apCompileData, "Syntax Error.  Unknown command '%s'.", DiagnosticName(currentWord.text).text);
                    return 0;
                }
                apExpLine[written++] = 'Z';
                *reinterpret_cast<unsigned short*>(apExpLine + written) = static_cast<unsigned short>(currentWord.reference);
                written += 2;
            }
        }
        if (n < length)
            apExpLine[written++] = apPostfix[n];
    }
    apExpLine[written + 1] = 0;
    return written;
}
}   // namespace ns_ScriptCompiler_ReplaceVariablesAndFunctions

// @f4 0x1404ed390  shared/tesforms/gameplay/TESScriptCompiler.cpp:2107
namespace ns_ScriptCompiler_GetFunction {
extern "C" __declspec(dllimport) int _stricmp(const char *string1, const char *string2);

// A word of the script being compiled.

// One entry of a script-function table: the long and the short name of the function,
// its output code and the callbacks that run it.

// flow[], scriptFunctions[] and scriptConsole[] are contiguous tables of entries:
// each DAT_...d0 names a table, the DAT_...d8 symbols name the short-name cells the
// loops walk.
extern SCRIPT_FUNCTION flow_2[];
extern SCRIPT_FUNCTION scriptFunctions_2[];
extern SCRIPT_FUNCTION scriptConsole[];
extern const char *scriptFunctions_0_pShortName[];
extern const char *scriptFunctions_818_pShortName[];
extern const char *scriptConsole_521_pShortName[];

// Looks the word up in the flow, script-function and console tables and stores its
// function code. Returns 1 when the word names a function, 0 otherwise.
char ScriptCompiler_GetFunction(SCRIPT_WORD *apWord) // ScriptCompiler::GetFunction  // src: PDB 1.10.155
{
    int i = 0;
    int iConsole = 0;
    const char **pName;

    pName = &flow_2[0].pShortName;
    do
    {
        if (_stricmp(pName[-1], apWord->pText) == 0 || _stricmp(pName[0], apWord->pText) == 0)
        {
            apWord->cVariableType = 0x58;
            apWord->eFunctionCode = flow_2[i].eOutput;
            return 1;
        }
        pName += 10;
        ++i;
    } while ((__int64)pName < (__int64)scriptFunctions_0_pShortName);

    i = 0;
    pName = &scriptFunctions_2[0].pShortName;
    do
    {
        if (_stricmp(apWord->pText, pName[-1]) == 0 || _stricmp(apWord->pText, pName[0]) == 0)
        {
            apWord->cVariableType = 0x58;
            apWord->eFunctionCode = scriptFunctions_2[i].eOutput;
            return 1;
        }
        pName += 10;
        ++i;
    } while ((__int64)pName < (__int64)scriptFunctions_818_pShortName);

    pName = &scriptConsole[0].pShortName;
    do
    {
        if (_stricmp(apWord->pText, pName[-1]) == 0 || _stricmp(apWord->pText, pName[0]) == 0)
        {
            apWord->cVariableType = 0x58;
            apWord->eFunctionCode = scriptConsole[iConsole].eOutput;
            return 1;
        }
        pName += 10;
        ++iConsole;
    } while ((__int64)pName < (__int64)scriptConsole_521_pShortName);
    return 0;
}
}   // namespace ns_ScriptCompiler_GetFunction

// @f4 0x1404ed510  shared/tesforms/gameplay/TESScriptCompiler.cpp:802
namespace ns_ScriptCompiler_GetNextWord {
class TESFile;
class TBO_InstanceData;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
struct FORM;
struct FORM_GROUP;
template<class K, class V> class BSTHashMap;

class TESQuest : public TESForm {};

struct SCRIPT_WORD {
    char text[512];
    unsigned uiRefObjectIndex;
    char cVariableType;

    // Replace percent signs before including a token in an error message.
    void diagnosticText(char (&buffer)[512]) const {
        char* dst = buffer;
        const char* src = text;
        while (*src && static_cast<unsigned>(src - text) < sizeof(buffer) - 1) {
            *dst++ = *src == '%' ? '0' : *src;
            ++src;
        }
        *dst = 0;
    }
};

struct ScriptCompileData;
struct ScriptReference {
    char editorID[0x10];
    TESForm* form;
};
extern bool ScriptCompileData_GetVariable(ScriptCompileData*, SCRIPT_WORD*);
extern bool ScriptCompileData_GetReferencedObject_SCRIPT_WORD(ScriptCompileData*, SCRIPT_WORD*, bool, bool);
extern ScriptReference* ScriptCompileData_GetReferencedObject_uint(ScriptCompileData*, unsigned);
extern bool ScriptCompiler_GetFunction(SCRIPT_WORD*);
extern void ScriptCompiler_ScriptError(ScriptCompileData*, const char*, ...);
extern const char str_Syntax_Error_Mismatched_quotes[], str_Syntax_Error_Reference_not_allowed_in_th[], str_Syntax_Error_Invalid_reference_syntax[], str_Unknown_object_s[];
extern const char str_Unknown_variable_or_function_s[], str_Syntax_error_Invalid_reference_s_only_qu[], str_Syntax_error_Functions_may_not_be_called[];

int ScriptCompiler_GetNextWord(ScriptCompileData* apCompileData, SCRIPT_WORD* apNextWord, char* apExpLine,
                  unsigned& auiLineOffset, bool abAllowVariable, bool abAllowUnknownRef) {
    while (apExpLine[auiLineOffset] == ' ' || apExpLine[auiLineOffset] == '\t' || apExpLine[auiLineOffset] == ',')
        ++auiLineOffset;
    int length = 0;
    if (apExpLine[auiLineOffset] == '"') {
        int quotes = 0;
        for (int i = static_cast<int>(auiLineOffset); apExpLine[i]; ++i)
            if (apExpLine[i] == '"')
                ++quotes;
        if (quotes < 2 || (quotes & 1)) {
            ScriptCompiler_ScriptError(apCompileData, str_Syntax_Error_Mismatched_quotes);
            return 0;
        }
        char* open = strchr(apExpLine + auiLineOffset, '"');
        *open = ' ';
        char* close = strchr(apExpLine + auiLineOffset, '"');
        *close = 0;
        strcpy_s(apNextWord->text, sizeof(apNextWord->text), open + 1);
        length = static_cast<int>(strlen(apNextWord->text));
        *open = '"';
        *close = '"';
        auiLineOffset += length + 2;
        // A dot after a quoted name starts a qualified reference.
        if (apExpLine[auiLineOffset] == '.') {
            if (!abAllowVariable) {
                ScriptCompiler_ScriptError(apCompileData, str_Syntax_Error_Reference_not_allowed_in_th);
                return 0;
            }
            if (apNextWord->uiRefObjectIndex > 0) {
                ScriptCompiler_ScriptError(apCompileData, str_Syntax_Error_Invalid_reference_syntax);
                return 0;
            }
            ++auiLineOffset;
            if (!ScriptCompileData_GetReferencedObject_SCRIPT_WORD(apCompileData, apNextWord, false, abAllowUnknownRef)) {
                char cleanedLine[512];
                apNextWord->diagnosticText(cleanedLine);
                ScriptCompiler_ScriptError(apCompileData, str_Unknown_object_s, cleanedLine);
                return 0;
            }
            return ScriptCompiler_GetNextWord(apCompileData, apNextWord, apExpLine, auiLineOffset, true, abAllowUnknownRef);
        }
        apNextWord->text[length] = 0;
    }

    if (length == 0) {
        while (isalnum(static_cast<unsigned char>(apExpLine[auiLineOffset])) ||
               apExpLine[auiLineOffset] == '-' || apExpLine[auiLineOffset] == '.' || apExpLine[auiLineOffset] == '_') {
            apNextWord->text[length++] = apExpLine[auiLineOffset++];
            if (apNextWord->text[length - 1] == '.') {
                if (isalpha(static_cast<unsigned char>(apNextWord->text[0]))) {
                    if (!abAllowVariable) {
                        ScriptCompiler_ScriptError(apCompileData, str_Syntax_Error_Reference_not_allowed_in_th);
                        return 0;
                    }
                    if (apNextWord->uiRefObjectIndex != 0) {
                        ScriptCompiler_ScriptError(apCompileData, str_Syntax_Error_Invalid_reference_syntax);
                        return 0;
                    }
                    apNextWord->text[length - 1] = 0;
                    if (!ScriptCompileData_GetReferencedObject_SCRIPT_WORD(apCompileData, apNextWord, false, abAllowUnknownRef)) {
                        char cleanedLine[512];
                        apNextWord->diagnosticText(cleanedLine);
                        ScriptCompiler_ScriptError(apCompileData, str_Unknown_object_s, cleanedLine);
                        return 0;
                    }
                    return ScriptCompiler_GetNextWord(apCompileData, apNextWord, apExpLine, auiLineOffset, true, abAllowUnknownRef);
                }
                if (isdigit(static_cast<unsigned char>(apNextWord->text[0])) && abAllowVariable &&
                    apNextWord->uiRefObjectIndex == 0 && !isdigit(static_cast<unsigned char>(apExpLine[auiLineOffset]))) {
                    apNextWord->text[length - 1] = 0;
                    if (ScriptCompileData_GetReferencedObject_SCRIPT_WORD(apCompileData, apNextWord, false, abAllowUnknownRef))
                        return ScriptCompiler_GetNextWord(apCompileData, apNextWord, apExpLine, auiLineOffset, true, abAllowUnknownRef);
                    apNextWord->text[length - 1] = '.';
                }
            }
            apNextWord->text[length] = 0;
        }
    }

    if (abAllowVariable) {
        if (apNextWord->uiRefObjectIndex > 0) {
            if (!ScriptCompileData_GetVariable(apCompileData, apNextWord) && !ScriptCompiler_GetFunction(apNextWord)) {
                char cleanedLine[512];
                apNextWord->diagnosticText(cleanedLine);
                ScriptCompiler_ScriptError(apCompileData, str_Unknown_variable_or_function_s, cleanedLine);
                return 0;
            }
            ScriptReference* ref = ScriptCompileData_GetReferencedObject_uint(apCompileData, apNextWord->uiRefObjectIndex);
            TESObjectREFR* object = dynamic_cast<TESObjectREFR*>(ref->form);
            TESQuest* quest = dynamic_cast<TESQuest*>(ref->form);
            if (!object && !quest && !abAllowUnknownRef) {
                if (ref->form)
                    ScriptCompiler_ScriptError(apCompileData, str_Syntax_error_Invalid_reference_s_only_qu, ref->form->GetFormEditorID());
                return 0;
            }
            if (quest && apNextWord->cVariableType == 'X') {
                ScriptCompiler_ScriptError(apCompileData, str_Syntax_error_Functions_may_not_be_called);
                return 0;
            }
        }
        if (apNextWord->cVariableType == 0 && !ScriptCompileData_GetVariable(apCompileData, apNextWord))
            ScriptCompiler_GetFunction(apNextWord);
    }
    return length;
}
}   // namespace ns_ScriptCompiler_GetNextWord

// @f4 0x1404ed9b0  shared/tesforms/gameplay/TESScriptCompiler.cpp:2207
// src: parser caller and the tab, space and comma delimiters.
void SkipArgumentSeparators(const char* text, uint32_t& position)
{
    for (;;) {
        switch (text[position]) {
        case '\t':
        case ' ':
        case ',':
            ++position;
            break;
        default:
            return;
        }
    }
}

// @f4 0x1404ed9f0  shared/tesforms/gameplay/TESScriptCompiler.cpp:2180
// src: reasoned balanced-quote check
bool CheckQuotes(const char* base, int offset) {
    int quotes = 0;
    const char* p = base + (long long)offset;
    if (*(base + offset) == quotes) goto fail;
loop:
    if (*p == '"') ++quotes;
    ++p;
    if (*p != 0) goto loop;
    if (quotes < 2) goto fail;
    if ((quotes & 1) != 0) goto fail;
    return true;
fail:
    return false;
}

// @f4 0x1404eda30  shared/tesforms/gameplay/TESScriptCompiler.cpp:2148
// Returns true when the parentheses from pos to the end of the
// null-terminated string form a balanced sequence.
bool AreParenthesesBalanced(const char* str, int pos) // src: reasoned (balances '(' and ')' from an index to end of string; parser helper near script argument parsing)
{
    int balance = 0;
    for (int i = pos; str[i]; ++i)
    {
        switch (str[i])
        {
        case '(':
            ++balance;
            break;
        case ')':
            --balance;
            break;
        }
    }
    if (balance == 0) return true;
    return false;
}

// @f4 0x1404eda80  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESScriptCompiler_lambda_0da86e2f_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1404edab0  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESScriptCompiler_lambda_0da86e2f_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1404edb50  shared/tesforms/gameplay/TESScriptCompiler.cpp:989
// src: PC_PDB_2019 0x1404edb50
int axtoi(char* hexStg)
{
	int n = 0;
	int m = 0;
	int count;
	int intValue = 0;
	int digit[12];

	while (n < 8) {
		if (hexStg[n] == '\0')
			break;
		if (hexStg[n] > 0x29 && hexStg[n] < 0x40)
			digit[n] = hexStg[n] & 0x0f;
		else if (hexStg[n] >= 'a' && hexStg[n] <= 'f')
			digit[n] = (hexStg[n] & 0x0f) + 9;
		else if (hexStg[n] >= 'A' && hexStg[n] <= 'F')
			digit[n] = (hexStg[n] & 0x0f) + 9;
		else
			break;
		n++;
	}
	count = n;
	m = n - 1;
	n = 0;
	while (n < count) {
		intValue = intValue | (digit[n] << (m << 2));
		m--;
		n++;
	}
	return intValue;
}

// @f4 0x1404edc00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptCompiler_lambda_70a65a26_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScriptCompiler_lambda_70a65a26_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_70a65a26_operator_call

// @f4 0x1404edc80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptCompiler_lambda_c54b83fc_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptCompiler_lambda_c54b83fc_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_c54b83fc_operator_call

// @f4 0x1404edd00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScriptCompiler_lambda_b2238477_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESScriptCompiler_lambda_b2238477_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESScriptCompiler_lambda_b2238477_operator_call

// @f4 0x1404edd90  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESScriptCompiler_lambda_cb9107cb_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1404eddb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_cb9107cb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESScriptCompiler_lambda_cb9107cb_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_cb9107cb_helper_func_cdecl

// @f4 0x1404ede00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_9d1976e6_operator_call {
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

bool TESScriptCompiler_lambda_9d1976e6_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_9d1976e6_operator_call

// @f4 0x1404ede50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_9d1976e6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptCompiler_lambda_9d1976e6_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_9d1976e6_helper_func_cdecl

// @f4 0x1404edeb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_8189c6e1_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESScriptCompiler_lambda_8189c6e1_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_8189c6e1_operator_call

// @f4 0x1404edf00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScriptCompiler_lambda_8189c6e1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScriptCompiler_lambda_8189c6e1_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESScriptCompiler_lambda_8189c6e1_helper_func_cdecl

// @f4 0x1404ee030  bscore/BSTArray.h:712
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_579124e7(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x1404ee0b0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_88fa2f79_lambda_0eb64fde

// @f4 0x1404ee200  shared/tesforms/gameplay/TESScriptCompiler.h:90
namespace ns_SCRIPT_LINE_ctor {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

uint64_t SCRIPT_LINE_ctor(uint64_t self)
{
    *reinterpret_cast<uint32_t*>(self) = 0;
    *reinterpret_cast<uint64_t*>(self + 0x204) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x40c) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x418) = 0;
    memset_2((self + 4), 0, 0x200);
    memset_2(self + 0x20c, 0, 0x200);
    return self;
}
}   // namespace ns_SCRIPT_LINE_ctor

// @f4 0x1404ee250  shared/tesforms/gameplay/TESScriptCompiler.h:57
namespace ns_SCRIPT_WORD_ctor {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

uint64_t SCRIPT_WORD_ctor(SCRIPT_WORD* self)
{
    self->uiRefObjectIndex = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(self) + 0x208) = static_cast<uint64_t>(0);
    self->cVariableType = static_cast<uint8_t>(0);
    self->pForm = 0;
    memset_2(reinterpret_cast<uint64_t>(self), 0, 0x200);
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_SCRIPT_WORD_ctor

// @f4 0x1404ee290  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_SCRIPT_LINE_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_SCRIPT_LINE_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_SCRIPT_LINE_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_dtor

// @f4 0x1404ee350  shared/tesforms/gameplay/TESScriptCompiler.cpp:2260
namespace ns_FindMovementIdleEnumHelper_operator_call_CurrentState {
struct Localm118;
struct Object;
struct Arg1;

struct Localm118
{
	char pad00[0x110];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	char pad10[0x8];
	unsigned __int64 u18;
	unsigned char u20;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};

void MovementLargeDelta_GenerateIdleSelectionString_CurrentState(Arg1*, void*, unsigned int);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

unsigned int FindMovementIdleEnumHelper_operator_call_CurrentState(Object* apThis, Arg1* arFromState)
{
	Localm118 stateName;
	MovementLargeDelta_GenerateIdleSelectionString_CurrentState(arFromState, &stateName, 0x104);
	unsigned int u182 = (unsigned int)_stricmp((const char*)&stateName, (const char*)apThis->u18);
	unsigned char v0 = !(unsigned int)u182;
	apThis->u20 = v0;
	if (v0)
	{
	apThis->u8 = arFromState->u0;
	unsigned int v1 = arFromState->u4;
	apThis->uc = v1;
	return BSContainer::Stop;
	}
	return BSContainer::Continue;
}
}   // namespace ns_FindMovementIdleEnumHelper_operator_call_CurrentState

// @f4 0x1404ee3d0  shared/tesforms/gameplay/TESScriptCompiler.cpp:2275
namespace ns_FindMovementIdleEnumHelper_operator_call_DesiredState {
struct Localm118;
struct Object;
struct Arg1;

struct Localm118
{
	char pad00[0x110];
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned __int64 u18;
	unsigned char u20;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};

void MovementLargeDelta_GenerateIdleSelectionString_DesiredState(Arg1*, void*, unsigned int);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

unsigned int FindMovementIdleEnumHelper_operator_call_DesiredState(Object* apThis, Arg1* arToState)
{
	Localm118 stateName;
	MovementLargeDelta_GenerateIdleSelectionString_DesiredState(arToState, &stateName, 0x104);
	unsigned int u182 = (unsigned int)_stricmp((const char*)&stateName, (const char*)apThis->u18);
	unsigned char v0 = !(unsigned int)u182;
	apThis->u20 = v0;
	if (v0)
	{
	apThis->u10 = arToState->u0;
	unsigned int v1 = arToState->u4;
	apThis->u14 = v1;
	return BSContainer::Stop;
	}
	return BSContainer::Continue;
}
}   // namespace ns_FindMovementIdleEnumHelper_operator_call_DesiredState

// @f4 0x1404ee450
namespace ns_BSSimpleList_SCRIPT_LINE_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_SCRIPT_LINE_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_SCRIPT_LINE_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_SCRIPT_LINE_scalar_deleting_dtor(int flags)
{
    BSSimpleList_SCRIPT_LINE_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_scalar_deleting_dtor

// @f4 0x1404ee4b0
namespace ns_FindMovementIdleEnumHelper_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Enumeration helper that looks for a movement idle.
struct FindMovementIdleEnumHelper
{
    FindMovementIdleEnumHelper* FindMovementIdleEnumHelper_scalar_deleting_dtor(uint32_t flags);
};

void MovementLargeDelta_IEnumVisitor_dtor(FindMovementIdleEnumHelper* helper);

// Deleting destructor: runs the base destructor and frees the object when asked to.
FindMovementIdleEnumHelper* FindMovementIdleEnumHelper::FindMovementIdleEnumHelper_scalar_deleting_dtor(uint32_t flags)
{
    MovementLargeDelta_IEnumVisitor_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_FindMovementIdleEnumHelper_scalar_deleting_dtor

// @f4 0x1404ee510
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void IFormFactory_IFactoryVisitor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FindObjectTypeHelper_scalar_deleting_dtor(void* object, uint32_t flags)
{
    IFormFactory_IFactoryVisitor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1404ee570
namespace ns_MovementLargeDelta_IEnumVisitor_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MovementLargeDelta_IEnumVisitor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* MovementLargeDelta_IEnumVisitor_scalar_deleting_dtor(void* object, uint32_t flags)
{
    MovementLargeDelta_IEnumVisitor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementLargeDelta_IEnumVisitor_scalar_deleting_dtor

// @f4 0x1404ee5d0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_SCRIPT_LINE_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_SCRIPT_LINE_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_SCRIPT_LINE_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            node->next = apAllocateFn(value, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_AddTail

// @f4 0x1404ee6f0  bscore/BSSimpleList.inl:46
namespace ns_BSSimpleList_SCRIPT_LINE_IsEmpty {
class StandInClass {
public:
    bool BSSimpleList_SCRIPT_LINE_IsEmpty();
    void* ptr1;
    void* ptr2;
};

bool StandInClass::BSSimpleList_SCRIPT_LINE_IsEmpty()
{
    return ptr2 == nullptr && ptr1 == nullptr;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_IsEmpty

// @f4 0x1404ee710  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_SCRIPT_LINE_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct ListNode
{
    void* item;      // 00
    ListNode* next;  // 08

    void BSSimpleList_SCRIPT_LINE_RemoveAll(void (*a_func)(ListNode*, void*), void* a_context);
};

void ListNode::BSSimpleList_SCRIPT_LINE_RemoveAll(void (*apDeallocateFn)(ListNode*, void*), void* apArg)
{
    while (next) {
        ListNode* node = next;
        ListNode* following = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(next, apArg);
        } else if (ListNode* doomed = next) {
            doomed->BSSimpleList_SCRIPT_LINE_RemoveAll(0, 0);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_RemoveAll

// @f4 0x1404ee7e0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_SCRIPT_LINE_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_SCRIPT_LINE_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_SCRIPT_LINE_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(node, apArg);
        }
        else
        {
            BSSimpleList_SCRIPT_LINE_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_SCRIPT_LINE_RemoveHead

// @f4 0x1404ee8d0  shared/tesforms/gameplay/TESScriptCompiler.cpp:2231
class DispatchInterface_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FindObjectTypeHelper_VisitFactory(uint64_t self, uint64_t arFactory)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_16*>(arFactory)->Invoke();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint32_t callResult2 = static_cast<uint32_t>(_stricmp(reinterpret_cast<const char*>(value3), reinterpret_cast<const char*>(callResult1)));
    if (!(callResult2 != 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arFactory);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface_30*>(arFactory)->Invoke();
        *reinterpret_cast<uint32_t*>(self + 0x10) = static_cast<uint32_t>(callResult3);
        return 0;
    }
    return 1;
}

// @f4 0x1429d17e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler

// @f4 0x1429d1810  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESScriptCompiler()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d1820  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler);
}

// @f4 0x1429d1830  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler

// @f4 0x1429d1840  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler

// @f4 0x1429d1850  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler

// @f4 0x1429d1860  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler);
}

// @f4 0x1429d1870  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESScriptCompiler {
extern float DEG_1_TESScriptCompiler;
extern float real_41700000;
extern float DEG_15_TESScriptCompiler;

void init_DEG_15_TESScriptCompiler()
{
	DEG_15_TESScriptCompiler = real_41700000 * DEG_1_TESScriptCompiler;
}
}   // namespace ns_init_DEG_15_TESScriptCompiler

// @f4 0x1429d1890  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESScriptCompiler {
extern float DEG_TO_RAD_TESScriptCompiler;
extern float DEG_1_TESScriptCompiler;

void init_DEG_1_TESScriptCompiler()
{
    DEG_1_TESScriptCompiler = DEG_TO_RAD_TESScriptCompiler;
}
}   // namespace ns_init_DEG_1_TESScriptCompiler

// @f4 0x1429d18b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESScriptCompiler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESScriptCompiler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESScriptCompiler, 0);
}

// @f4 0x1429d18c0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_TESScriptCompiler;
extern float fBS2HkScaleSC_TESScriptCompiler;

float init_bhkConvert_fBS2HkScaleSC_TESScriptCompiler()
{
    fBS2HkScaleSC_TESScriptCompiler = 1.0f / fHk2BSScaleSC_TESScriptCompiler;
    return 1.0f / fHk2BSScaleSC_TESScriptCompiler;
}

// @f4 0x1429d18e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptCompiler {
extern float DEG_15_TESScriptCompiler;
extern float fMaxAngleToConsiderForwardC_TESScriptCompiler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptCompiler()
{
    fMaxAngleToConsiderForwardC_TESScriptCompiler = DEG_15_TESScriptCompiler;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScriptCompiler

// @f4 0x1429d1900  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESScriptCompiler {
extern float DEG_1_TESScriptCompiler;
extern float fSmallAngleS_TESScriptCompiler;

void init_Movement_Constants_fSmallAngleS_TESScriptCompiler()
{
    fSmallAngleS_TESScriptCompiler = DEG_1_TESScriptCompiler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESScriptCompiler

// @f4 0x1429d1920  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptCompiler {
extern float DEG_1_TESScriptCompiler;
extern float fSmallAngleSpeedS_TESScriptCompiler;

void init_Movement_Constants_fSmallAngleSpeedS_TESScriptCompiler()
{
    fSmallAngleSpeedS_TESScriptCompiler = DEG_1_TESScriptCompiler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScriptCompiler

// @f4 0x1429d1940  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_TESScriptCompiler;
extern "C" float vBS2HkScaleSC_TESScriptCompiler;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESScriptCompiler;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESScriptCompiler;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESScriptCompiler()
{
    float v = fBS2HkScaleSC_TESScriptCompiler;
    vBS2HkScaleSC_TESScriptCompiler = v;
    vBS2HkScaleSC_m128_f32_1_TESScriptCompiler = v;
    vBS2HkScaleSC_m128_f32_2_TESScriptCompiler = v;
}

// @f4 0x1429d1970  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScriptCompiler {
extern "C" float fHk2BSScaleSC_TESScriptCompiler;
extern "C" float vHk2BSScaleSC_TESScriptCompiler;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESScriptCompiler;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESScriptCompiler;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESScriptCompiler()
{
    float v = fHk2BSScaleSC_TESScriptCompiler;
    vHk2BSScaleSC_TESScriptCompiler = v;
    vHk2BSScaleSC_m128_f32_1_TESScriptCompiler = v;
    vHk2BSScaleSC_m128_f32_2_TESScriptCompiler = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScriptCompiler

// @f4 0x142b6c5f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScriptCompiler

// @f4 0x142b6c650
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScriptCompiler

// @f4 0x142b6c660
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScriptCompiler()
{
}

// @f4 0x142b6c670
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScriptCompiler

// @f4 0x142b6c680
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScriptCompiler

// @f4 0x142b6c690
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScriptCompiler
