// Functions of shared/tesforms/gameplay/TESScript in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESForm.h"
#include "ENUM_FORM_ID.h"
#include <stdarg.h>
#include <stddef.h>
#include <windows.h>
#include "BSTArray.h"
#include "Setting.h"
#include <ctype.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include <intrin.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/InstancePool.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PoolState.h"
#include "shared/ValueChainNode.h"
#include "BaseFormComponent.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/CriticalSection.h"
#include "fields/ScriptLocals.h"
#include "fields/Script.h"
#include "fields/ScriptCompileData.h"
#include "types/Script.h"
#include "types/SCRIPT_LOCAL.h"
#include "types/SCRIPT_EFFECT_DATA.h"
#include "types/ACTION_OBJECT.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormData.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/SCRIPT_HEADER.h"
#include "enums/BSContainer.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x1404e05e0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESScript_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1404e0600  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESScript_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESScript_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1404e0640  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESScript_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1404e0650  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScript_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScript_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESScript_lambda_3917b636_operator_call

// @f4 0x1404e06a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScript_lambda_4b841932_operator_call {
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

bool TESScript_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScript_lambda_4b841932_operator_call

// @f4 0x1404e06f0  shared/tesforms/gameplay/TESScript.cpp:184
namespace ns_ScriptLocals_ctor {
struct ScriptLocals
{
	unsigned __int64 m_pMasterScript;
	unsigned __int64 u8;
	unsigned __int64 m_pActionList;
	unsigned __int64 m_pLocalList;
	unsigned __int64 m_pScriptEffectData;
};


ScriptLocals* ScriptLocals_ctor(ScriptLocals* apThis)
{
	apThis->u8 = 0;
	apThis->m_pActionList = 0;
	apThis->m_pLocalList = 0;
	apThis->m_pMasterScript = 0;
	apThis->m_pScriptEffectData = 0;
	return apThis;
}
}   // namespace ns_ScriptLocals_ctor

// @f4 0x1404e0710  shared/tesforms/gameplay/TESScript.cpp:194
namespace ns_ScriptLocals_dtor {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void ScriptLocals_ClearActionList(void);
extern void ScriptLocals_ClearVariableList(uint64_t);
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void ScriptLocals_dtor(int64_t self)
{
  int64_t pScriptEffectData;

  ScriptLocals_ClearActionList();
  ScriptLocals_ClearVariableList((uint64_t)(self));
  pScriptEffectData = *(int64_t *)&((fields::ScriptLocals *)self)->m_pScriptEffectData;
  if (pScriptEffectData == 0) {
    return;
  }
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(pScriptEffectData), (uint64_t)(0));
  return;
}
}   // namespace ns_ScriptLocals_dtor

// @f4 0x1404e0770  shared/tesforms/gameplay/TESScript.cpp:318
namespace ns_ScriptLocals_ClearActionFlags {

struct Entry
{
    ACTION_OBJECT* first;
    Entry* next;
};

struct ScriptLocals
{
    uint8_t unknown000[0x10];
    Entry* m_pActionList;
    void ClearActionFlags();
};

void ScriptLocals::ClearActionFlags()
{
    Entry* entry = m_pActionList;
    if (entry)
    {
        uint32_t zero = 0;
        do
        {
            ACTION_OBJECT* target = entry->first;
            if (target)
            {
                Entry* next = entry->next;
                target->iFlags = zero;
                entry = next;
            }
            else
                break;
        } while (entry);
    }
}
}   // namespace ns_ScriptLocals_ClearActionFlags

// @f4 0x1404e07a0  shared/tesforms/gameplay/TESScript.cpp:288
namespace ns_ScriptLocals_SetActionFlag {
class ScriptLocals {
public:
 Script* m_pMasterScript;char m_cFlags;BSSimpleList<ACTION_OBJECT*>* m_pActionList;
 BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList;SCRIPT_EFFECT_DATA* m_pScriptEffectData;
 ACTION_OBJECT* SelectActionObject(TESForm* form)const {
  ACTION_OBJECT* empty=0;
  const BSSimpleList<ACTION_OBJECT*>* node=m_pActionList;
  while(node&&node->m_item){
   ACTION_OBJECT* action=node->m_item;
   if(action->pForm==form)return action;
   if(!action->pForm)empty=action;
   node=node->m_pkNext;
  }
  return empty;
 }
 bool SetActionFlag(TESForm*,unsigned int);
};
// src: PC_PDB_2019 0x1404e07a0
bool ScriptLocals::SetActionFlag(TESForm* apActionForm,unsigned int aiFlag) {
 bool result=false;
 if(!m_pActionList)return false;
 {
  ACTION_OBJECT* action=SelectActionObject(apActionForm);
  if(action){action->iFlags|=aiFlag;result=true;}
  action=SelectActionObject(0);
  if(action){action->iFlags|=aiFlag;result=true;}
 }
 return result;
}
}   // namespace ns_ScriptLocals_SetActionFlag

// @f4 0x1404e0840  shared/tesforms/gameplay/TESScript.cpp:266
namespace ns_ScriptLocals_AddActionObject {
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name for the allocation context restored on exit.
struct ScopedAllocationContext {
    explicit ScopedAllocationContext(uint32_t context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedAllocationContext()
    {
        etMemContextS = previous;
    }

    uint32_t previous;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned) throw();

// src: reasoned names from the record's key, initial state, and list links.

struct RegistrationNode {
    RegistrationNode(ACTION_OBJECT* registration = nullptr) throw() : registration(registration), next(nullptr) {}

    ACTION_OBJECT* registration;
    RegistrationNode* next;
};

// src: reasoned name for an object with a lazily allocated registration list.
struct ScriptLocals {
    Script* m_pMasterScript;
    void* registrationData;
    RegistrationNode* m_pActionList;
    void AddActionObject(TESForm* object);
};

// src: reasoned name from the duplicate-key check and insertion at the list head.
void ScriptLocals::AddActionObject(TESForm* apActionForm)
{
    ScopedAllocationContext context(20);

    if (!m_pActionList) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        m_pActionList = new (MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(RegistrationNode), 0, false))
            RegistrationNode();
    }

    for (RegistrationNode* node = m_pActionList; node && node->registration; node = node->next) {
        if (node->registration->pForm == apActionForm) {
            return;
        }
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ACTION_OBJECT* registration = static_cast<ACTION_OBJECT*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ACTION_OBJECT), 0, false));
    registration->pForm = apActionForm;
    registration->iFlags = 0;

    RegistrationNode* head = m_pActionList;
    if (head->registration) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        RegistrationNode* previousHead =
            new (MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(RegistrationNode), 0, false))
                RegistrationNode(head->registration);
        previousHead->next = head->next;
        head->next = previousHead;
    } else {
        head->registration = registration;
        return;
    }
    head->registration = registration;
}
}   // namespace ns_ScriptLocals_AddActionObject

// @f4 0x1404e09d0  shared/tesforms/gameplay/TESScript.cpp:334
namespace ns_ScriptLocals_CheckActionFlag {
class TESForm;
extern "C" void ScriptLocals_AddActionObject(void* self, void* a2, unsigned int a3);

struct Node { void* m_p0; void* m_p8; };
struct Entry { void* m_p0; unsigned int m_u8; };
    struct ScriptLocals { char pad000[0x10]; Node* m_p10;
    bool CheckActionFlag(TESForm* apActionForm, unsigned int aiFlag);
};

bool ScriptLocals::CheckActionFlag(TESForm* apActionForm, unsigned int aiFlag)
{
    for (Node* n = m_p10; n != NULL; n = (Node*)n->m_p8)
    {
        Entry* e = (Entry*)n->m_p0;
        if (e == NULL)
            break;
        if (e->m_p0 == apActionForm)
        {
            if ((e->m_u8 & aiFlag) != 0)
                return true;
            goto fail;
        }
    }
    ScriptLocals_AddActionObject(this, apActionForm, aiFlag);
fail:
    return false;
}
}   // namespace ns_ScriptLocals_CheckActionFlag

// @f4 0x1404e0bb0  shared/tesforms/gameplay/TESScript.cpp:226
namespace ns_ScriptLocals_ClearVariableList {
// Script local variable storage used by a running script instance.


// Per-instance script variable and action storage.  // src: PDB 1.10.155
struct ScriptLocals
{
    Script* m_pMasterScript;
    char m_cFlags;
    BSSimpleList<void*>* m_pActionList;
    BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList;
    SCRIPT_EFFECT_DATA* m_pScriptEffectData;

    void ClearVariableList();  // src: PDB 1.10.155
};

extern unsigned char MemoryManager_Instance_cbuffer[];  // allocator state
extern unsigned MemoryManager_Instance_uiinitFence;         // allocator init fence

void MemoryManager_UpdateInitState(char* initialized, unsigned* pFence);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

void BSSimpleList_SCRIPT_LOCAL_dtor(BSSimpleList<SCRIPT_LOCAL*>* node);

// Empties the variable list, freeing every stored value and the list nodes.
void ScriptLocals::ClearVariableList()
{
    BSSimpleList<SCRIPT_LOCAL*>* list = m_pLocalList;
    if (list != nullptr)
    {
        while (m_pLocalList->m_item != nullptr)
        {
            BSSimpleList<SCRIPT_LOCAL*>* node = m_pLocalList;
            BSSimpleList<SCRIPT_LOCAL*>* next = node->m_pkNext;
            SCRIPT_LOCAL* item = node->m_item;
            if (next != nullptr)
            {
                node->m_pkNext = next->m_pkNext;
                node->m_item = next->m_item;
                next->m_pkNext = nullptr;
                BSSimpleList_SCRIPT_LOCAL_dtor(next);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, next, false);
            }
            else
            {
                node->m_item = nullptr;
            }
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, item, false);
        }
        BSSimpleList<SCRIPT_LOCAL*>* headNode = m_pLocalList;
        if (headNode != nullptr)
        {
            BSSimpleList_SCRIPT_LOCAL_dtor(headNode);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, headNode, false);
        }
        m_pLocalList = nullptr;
    }
}
}   // namespace ns_ScriptLocals_ClearVariableList

// @f4 0x1404e0ce0  shared/tesforms/gameplay/TESScript.cpp:353
namespace ns_ScriptLocals_CopyActionList {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
static inline void *AllocateSmall() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.Allocate(16, 0, false);
}

struct ACTION_OBJECT {
  TESForm *pForm;
  unsigned int uiFlags;
  static void *operator new(size_t) { return AllocateSmall(); }
  static void operator delete(void *);
};
typedef BSSimpleList<ACTION_OBJECT *> ActionList;
struct ActionNode : ActionList {
  ActionNode() {
    m_item = 0;
    m_pkNext = 0;
  }
  ActionNode(ACTION_OBJECT *item) {
    m_item = item;
    m_pkNext = 0;
  }
  static void *operator new(size_t) throw() { return AllocateSmall(); }
  static void operator delete(void *);
};
static __forceinline void AddHead(ActionList *list, ACTION_OBJECT *item) {
  if (list->m_item) {
    ActionList *copy = new ActionNode(list->m_item);
    copy->m_pkNext = list->m_pkNext;
    list->m_pkNext = copy;
  }
  list->m_item = item;
}
static __forceinline void AddTail(ActionList *list, ACTION_OBJECT *item) {
  ActionList *node = list;
  while (node->m_pkNext)
    node = node->m_pkNext;
  if (node->m_item)
    node->m_pkNext = new ActionNode(item);
  else
    node->m_item = item;
}

class Script;
struct SCRIPT_LOCAL;
struct SCRIPT_EFFECT_DATA;
class ScriptLocals {
public:
  Script *m_pMasterScript;
  char m_cFlags;
  ActionList *m_pActionList;
  BSSimpleList<SCRIPT_LOCAL *> *m_pLocalList;
  SCRIPT_EFFECT_DATA *m_pScriptEffectData;
  void ClearActionList();
  void CopyActionList(ScriptLocals *pCopy);
};

// src: PC_PDB_2019 0x1404e0ce0
void ScriptLocals::CopyActionList(ScriptLocals *pCopy) {
  if (m_pActionList)
    ClearActionList();
  if (!pCopy)
    return;
  ActionList *source = pCopy->m_pActionList;
  if (!source || (!source->m_pkNext && !source->m_item))
    return;
  ActionList *current = m_pActionList;
  for (ActionList *node = source; node; node = node->m_pkNext) {
    ACTION_OBJECT *item = node->m_item;
    if (!item)
      break;
    ACTION_OBJECT *copy = new ACTION_OBJECT;
    copy->pForm = item->pForm;
    copy->uiFlags = item->uiFlags;
    if (!current) {
      m_pActionList = new ActionNode;
      AddHead(m_pActionList, copy);
      current = m_pActionList;
    } else {
      AddTail(current, copy);
      current = current->m_pkNext;
    }
  }
}
}   // namespace ns_ScriptLocals_CopyActionList

// @f4 0x1404e0ef0  shared/tesforms/gameplay/TESScript.cpp:247
namespace ns_ScriptLocals_InitializeData {
// The first base initialiser.  src: traced callee
extern "C" void ScriptLocals_ClearActionList(void* pObject);

// The second base initialiser.  src: traced callee
extern "C" void ScriptLocals_ClearVariableList(void* pObject);

// Resolves the argument to a stored object.  src: traced callee
extern "C" void* Script_CreateLocalList(void* pObject);

// The object being initialised.  src: reasoned name
class Script;
struct ScriptLocals {
    void* m_pMasterScript;   // +0x00
    uint8_t m_pad008[0x10];
    void* m_pLocalList;   // +0x18
    void InitializeData(Script* pArg);
};

// Initialises the object and stores the resolved argument.  src: reasoned name
void ScriptLocals::InitializeData(Script* apScript)
{
    ScriptLocals_ClearActionList(this);
    ScriptLocals_ClearVariableList(this);

    m_pMasterScript = apScript;
    if (apScript)
        m_pLocalList = Script_CreateLocalList(apScript);
}
}   // namespace ns_ScriptLocals_InitializeData

// @f4 0x1404e0f40  shared/tesforms/gameplay/TESScript.cpp:481
namespace ns_ScriptLocals_SetVariable {

struct ValueLink
{
    SCRIPT_LOCAL* entry;
    ValueLink* next;
};

struct ScriptLocals
{
    Script* m_pMasterScript;
    uint64_t unknown08;
    uint64_t m_pActionList;
    ValueLink* m_pLocalList;
    void SetVariable(uint32_t id, float value);
};

struct ValueCacheEntry
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint32_t id;
};

extern __declspec(thread) ScriptLocals* Script_pLastScriptLocals;
extern __declspec(thread) ValueCacheEntry* Script_pLastRefObject;
extern __declspec(thread) void* Script_pLastRefSearchScript;
extern __declspec(thread) int32_t Script_iLastRefSearchIndex;

inline void InvalidateValueCache(ScriptLocals* store, uint32_t id)
{
    if (Script_pLastScriptLocals == store)
    {
        ValueCacheEntry* cached = Script_pLastRefObject;
        if (cached && cached->id == id)
        {
            Script_pLastRefSearchScript = 0;
            Script_pLastScriptLocals = 0;
            Script_iLastRefSearchIndex = -1;
            Script_pLastRefObject = 0;
        }
    }
}

void ScriptLocals::SetVariable(uint32_t auiID, float value)
{
    ValueLink* link = m_pLocalList;
    while (link)
    {
        SCRIPT_LOCAL* entry = link->entry;
        if (!entry)
        {
            return;
        }
        link = link->next;
        if (entry->uiID == auiID)
        {
            entry->fValue = value;
            InvalidateValueCache(this, auiID);
            return;
        }
    }
}
}   // namespace ns_ScriptLocals_SetVariable

// @f4 0x1404e0fd0  shared/tesforms/gameplay/TESScript.cpp:426
namespace ns_ScriptLocals_GetVariable {
// src: PC_PDB_2019 0x1404e0fd0

struct ScriptVariable {
    uint32_t uiID;
    float fValue;
};

struct ScriptVariableNode {
    ScriptVariable* pItem;
    ScriptVariableNode* pNext;
};

class Script;

class ScriptLocals {
public:
    uint8_t pad00[0x18];
    ScriptVariableNode* pVarList;

    float GetVariable(uint32_t auiID, const Script* apScript) const;
};

extern __declspec(thread) const ScriptLocals* ScriptLocals_pLastVarSearchScriptLocals;
extern __declspec(thread) uint32_t ScriptLocals_iLastVarSearchID;
extern __declspec(thread) ScriptVariable* ScriptLocals_pLastVar;

float ScriptLocals::GetVariable(uint32_t auiID, const Script* apScript) const {
    (void)apScript;
    ScriptVariable* pVar = nullptr;

    if (ScriptLocals_pLastVarSearchScriptLocals == this && ScriptLocals_iLastVarSearchID == auiID) {
        pVar = ScriptLocals_pLastVar;
    }

    if (!pVar) {
        for (const ScriptVariableNode* pNode = pVarList; pNode && (pNode->pNext || pNode->pItem); pNode = pNode->pNext) {
            ScriptVariable* pCur = pNode->pItem;
            if (pCur->uiID == auiID) {
                pVar = pCur;
                break;
            }
        }
    }

    ScriptLocals_pLastVarSearchScriptLocals = this;
    ScriptLocals_iLastVarSearchID = auiID;
    ScriptLocals_pLastVar = pVar;

    if (pVar) {
        return pVar->fValue;
    }
    return 0.0f;
}
}   // namespace ns_ScriptLocals_GetVariable

// @f4 0x1404e10a0  shared/tesforms/gameplay/TESScript.cpp:521
namespace ns_ScriptLocals_IsReferenceVariable {
struct SCRIPT_REFERENCED_OBJECT
{
    uint8_t unknown000[0x18];
    uint32_t uiVariableID;
};

struct ListNode
{
    SCRIPT_REFERENCED_OBJECT* unknown000;
    ListNode* unknown008;
};

struct Script
{
    uint8_t unknown000[0x60];
    ListNode listRefObjects;
};

struct ScriptLocals
{
    Script* m_pMasterScript;
    bool IsReferenceVariable(uint32_t value);
};

bool ScriptLocals::IsReferenceVariable(uint32_t auiID)
{
    Script* node = m_pMasterScript;
    if (node == nullptr)
        return false;
    ListNode* current = &node->listRefObjects;
    while (current != nullptr)
    {
        SCRIPT_REFERENCED_OBJECT* data = current->unknown000;
        if (data == nullptr)
            return false;
        if (data->uiVariableID == auiID)
            return true;
        current = current->unknown008;
    }
    return false;
}
}   // namespace ns_ScriptLocals_IsReferenceVariable

// @f4 0x1404e1320  shared/tesforms/gameplay/TESScript.cpp:594
namespace ns_ScriptLocals_LoadGame {

// src: symbol map (MemoryManager::UpdateInitState)
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
extern MemoryManager MemoryManager_Instance_cbuffer;     // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;          // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}


// src: PC_PDB_2019 (ACTION_OBJECT)
struct ACTION_OBJECT
{
    TESForm* pForm;     // 00
    uint32_t uiFlags;   // 08
};


class ScriptLocals;

// src: reasoned name (the cached variable lookup of the running script: owner, variable, and its index)
struct ScriptVariableCacheEntry
{
    uint8_t pad00[0x18];
    uint32_t uiID;      // 18
};
extern __declspec(thread) void* Script_pLastRefSearchScript;
extern __declspec(thread) uint32_t Script_iLastRefSearchIndex;
extern __declspec(thread) ScriptVariableCacheEntry* Script_pLastRefObject;
extern __declspec(thread) ScriptLocals* Script_pLastScriptLocals;

// src: PC_PDB_2019 (ScriptRunManager)
class ScriptRunManager
{
public:
    // src: symbol map (ScriptRunManager::Instance)
    static ScriptRunManager* Instance();
    // src: symbol map (ScriptRunManager::InitActionList)
    bool InitActionList(Script* script, TESObjectREFR* ref, ScriptLocals* locals);
};

class ScriptLocals
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    // src: symbol map (ScriptLocals::SetActionFlag)
    bool SetActionFlag(TESForm* form, uint32_t flag);

    // src: reasoned name (finds a local variable by ID)
    SCRIPT_LOCAL* GetVariable(uint32_t id) const
    {
        for (BSSimpleList<SCRIPT_LOCAL*>* node = m_pLocalList; node; ) {
            SCRIPT_LOCAL* local = node->m_item;
            if (!local)
                break;
            node = node->m_pkNext;
            if (local->uiID == id)
                return local;
        }
        return 0;
    }

    // src: reasoned name (sets a loaded variable and drops the thread's cached lookup of it)
    void SetVariable(uint32_t id, float value)
    {
        SCRIPT_LOCAL* local = GetVariable(id);
        if (local) {
            local->fValue = value;
            if (Script_pLastScriptLocals == this && Script_pLastRefObject && Script_pLastRefObject->uiID == id) {
                Script_pLastRefSearchScript = 0;
                Script_pLastScriptLocals = 0;
                Script_iLastRefSearchIndex = (uint32_t)-1;
                Script_pLastRefObject = 0;
            }
        }
    }

    Script* m_pMasterScript;                        // 00
    char m_cFlags;                                  // 08
    BSSimpleList<ACTION_OBJECT*>* m_pActionList;    // 10
    BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList;      // 18
    SCRIPT_EFFECT_DATA* m_pScriptEffectData;        // 20
};

// src: PC_PDB_2019 0x1404e1320
void ScriptLocals::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < count; ++i) {
        float fvalue = 0.0f;
        uint32_t ivarID = 0;
        apLoadGameBuffer->LoadDataEndian(&ivarID, 4, 4);
        if (ivarID & 0x80000000) {
            ivarID &= ~0x80000000;
            uint32_t irefID = 0;
            apLoadGameBuffer->LoadFormID(irefID);
            fvalue = *(float*)&irefID;
        } else {
            apLoadGameBuffer->LoadDataEndian(&fvalue, 4, 4);
        }
        SetVariable(ivarID, fvalue);
    }
    bool bhasScriptEffectData = false;
    apLoadGameBuffer->LoadDataEndian(&bhasScriptEffectData, 1, 1);
    if (bhasScriptEffectData) {
        m_pScriptEffectData = (SCRIPT_EFFECT_DATA*)GetMemoryManager().Allocate(sizeof(SCRIPT_EFFECT_DATA), 0, false);
        apLoadGameBuffer->LoadDataEndian(m_pScriptEffectData, sizeof(SCRIPT_EFFECT_DATA), 1);
    }
    bool bonLoadFlagSet = false;
    apLoadGameBuffer->LoadDataEndian(&bonLoadFlagSet, 1, 1);
    if (!m_pActionList) {
        TESObjectREFR* ref = apLoadGameBuffer->GetReference();
        ScriptRunManager::Instance()->InitActionList(m_pMasterScript, ref, this);
    } else {
        for (BSSimpleList<ACTION_OBJECT*>* node = m_pActionList; node; ) {
            ACTION_OBJECT* action = node->m_item;
            if (!action)
                break;
            node = node->m_pkNext;
            action->uiFlags = 0;
        }
    }
    if (bonLoadFlagSet)
        SetActionFlag(0, 0x1000);
}
}   // namespace ns_ScriptLocals_LoadGame

// @f4 0x1404e1590  shared/tesforms/gameplay/TESScript.cpp:637


extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState) throw();
void MemoryManager_Deallocate(void* pool, void* block, uint32_t flags) throw();


void ScriptLocals_ClearVariableList(ScriptLocals* locals) throw();
BSSimpleList<SCRIPT_LOCAL*>* Script_CreateLocalList(Script* script) throw();

struct ScriptLocalNode
{
    SCRIPT_LOCAL* value;
    ScriptLocalNode* next;
};

struct ScriptLocalCount
{
    uint8_t pad0[8];
    int count;
};

// src: PC_PDB_2019 0x1404e1590
void ScriptLocals::Revert(BGSLoadFormBuffer* buffer)
{
    ScriptLocals_ClearVariableList(this);

    ScriptLocalNode* node = (ScriptLocalNode*)m_pActionList;
    int zero = 0;
    if (node != nullptr)
    {
        do
        {
            SCRIPT_LOCAL* local = node->value;
            if (local == nullptr)
                break;
            node = node->next;
            ((ScriptLocalCount*)local)->count = zero;
        } while (node != nullptr);
    }

    if (m_pMasterScript != nullptr)
        m_pLocalList = Script_CreateLocalList(m_pMasterScript);

    void* effectData = m_pScriptEffectData;
    if (effectData != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, effectData, 0);
    }
    m_pScriptEffectData = nullptr;
}

// @f4 0x1404e1630  shared/tesforms/gameplay/TESScript.cpp:547
namespace ns_ScriptLocals_ClearOptimizations {
extern __declspec(thread) uint64_t ScriptLocals_pLastVarSearchScriptLocals;
extern __declspec(thread) uint32_t ScriptLocals_iLastVarSearchID;
extern __declspec(thread) uint64_t ScriptLocals_pLastVar;

void ScriptLocals_ClearOptimizations()
{
    ScriptLocals_pLastVarSearchScriptLocals = static_cast<uint64_t>(0);
    ScriptLocals_iLastVarSearchID = 0xffffffffu;
    ScriptLocals_pLastVar = static_cast<uint64_t>(0);
}
}   // namespace ns_ScriptLocals_ClearOptimizations

// @f4 0x1404e1670  shared/tesforms/gameplay/TESScript.cpp:658
namespace ns_Script_ctor {
extern __declspec(thread) bool Script_m_bSystemOutput;
class TESFileArray;
class TESForm {
public:
    TESForm();
    virtual ~TESForm();
    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
struct SCRIPT_HEADER {
    void Clear() { memset(this, 0, sizeof(*this)); }
    unsigned int variableCount;
    unsigned int refObjectCount;
    unsigned int dataSize;
    unsigned int lastID;
    unsigned int scriptFlags;
};
struct SCRIPT_REFERENCED_OBJECT;
class ScriptVariable;
template<class T> struct ScriptList : BSSimpleList<T> {
    ScriptList() { m_item = 0; m_pkNext = 0; }
};
class TESQuest;
class Script : public TESForm {
public:
    Script();
    virtual ~Script();
    SCRIPT_HEADER header;
    char* text;
    char* data;
    float fProfilerTimer;
    float fQuestScriptDelay;
    float fQuestScriptGetSecondsBuffer;
    TESQuest* pParentQuest;
    ScriptList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;
    ScriptList<ScriptVariable*> listVariables;
};
// src: PC_PDB_2019 0x1404e1670
Script::Script() : TESForm() {
    header.Clear();
    data = 0;
    text = 0;
    Script_m_bSystemOutput = false;
    pParentQuest = 0;
    fProfilerTimer = 0;
    fQuestScriptDelay = 0;
    fQuestScriptGetSecondsBuffer = 0;
    cFormType = 22;
}
}   // namespace ns_Script_ctor

// @f4 0x1404e16f0  shared/tesforms/gameplay/TESScript.cpp:666
namespace ns_Script_dtor {
struct Member60
{
	char data[0x10];
};

struct Member70
{
	char data[0x8];
};

struct Script
{
	void** pVtable;
	char pad08[0x58];
	Member60 listRefObjects;
	Member70 listVariables;
};
extern void* Script_vftable[];
void Script_ClearData(Script* apThis);
void BSSimpleList_ScriptVariable_dtor(void* apThis);
void BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor(void* apThis);
void TESForm_dtor(Script* apThis);

void Script_dtor(Script* apThis)
{
	apThis->pVtable = Script_vftable;
	Script_ClearData(apThis);
	BSSimpleList_ScriptVariable_dtor(&apThis->listVariables);
	BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor(&apThis->listRefObjects);
	TESForm_dtor(apThis);
}
}   // namespace ns_Script_dtor

// @f4 0x1404e1730  shared/tesforms/gameplay/TESScript.cpp:672
namespace ns_Script_InitializeData {

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;

protected:
    enum { kScriptForm = 22 };
    uint8_t formType;
};


class TESQuest;
class Script : public TESForm {
public:
    virtual void InitializeData();

private:
    SCRIPT_HEADER header;
    char* text;
    char* compiledData;
    float profilerTimer;
    float questScriptDelay;
    float questScriptElapsed;
    TESQuest* parentQuest;
};

extern __declspec(thread) bool Script_m_bSystemOutput;  // Enables console output during condition evaluation.

// src: PC_PDB_2019 0x1404e1730
void Script::InitializeData()
{
    memset(&header, 0, sizeof(header));
    compiledData = nullptr;
    text = nullptr;
    Script_m_bSystemOutput = false;
    parentQuest = nullptr;
    profilerTimer = 0.0f;
    questScriptDelay = 0.0f;
    questScriptElapsed = 0.0f;
    formType = kScriptForm;
}
}   // namespace ns_Script_InitializeData

// @f4 0x1404e1780  shared/tesforms/gameplay/TESScript.cpp:707
namespace ns_Script_ClearData {
// Globals guarded by the engine's global object lock.
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

// Engine helpers.
void MemoryManager_UpdateInitState(BSSpinLock* lock, uint32_t* state);
void MemoryManager_Deallocate(BSSpinLock* lock, void* value, int flags);
void Script_ClearVariableList(void* script);
void Script_ClearAllReferenceObjects(void* script);

// Script (RTTI: ??_R0?AVScript@@@8). Only the fields touched here are modelled.
struct Script {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* ref38;
    void* ref40;

    void ReleaseReferences();
};

// Clears the script's two global references under the shared lock.  // src: RTTI (Script), virtual slot 8
void Script::ReleaseReferences()
{
    void* ref = ref40;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ref, 0);

    ref = ref38;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ref, 0);

    Script_ClearVariableList(this);
    return Script_ClearAllReferenceObjects(this);
}
}   // namespace ns_Script_ClearData

// @f4 0x1404e1820  shared/tesforms/gameplay/TESScript.cpp:985
namespace ns_Script_Init {
// src: PC_PDB_2019 0x1404e1820 (declaration types; members are read and written at byte offsets)

extern uint8_t str_empty[];
bool Script_NeedsUpdate(uint8_t*, uint8_t*);
void Script_SetCompileData(uint8_t*, uint32_t, uint8_t*);
void Script_CopyReferencedObjectList(uint8_t*, uint8_t*, uint8_t*);
void Script_CopyVariableList(uint8_t*, uint8_t*, uint8_t*);
void Script_ClearAllReferenceObjects(uint8_t*);
void Script_ClearVariableList(uint8_t*);

void Script_Init(uint8_t* self, uint8_t* apCompileData)
{
    uint64_t v0;
    uint64_t v1;
    bool needsUpdate;
    if (((uint8_t)((uint8_t)(((fields::Script *)self)->iFormFlags >> (uint8_t)0x3) & (uint8_t)0x1) == (uint8_t)0x0)) {
        ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0xb0))();
    }
    if (((uint16_t)((fields::ScriptCompileData *)apCompileData)->cScriptName_sLen == (uint16_t)0xffff)) {
        v0 = ((uint64_t)(uint32_t)((fields::ScriptCompileData *)apCompileData)->cScriptName_sLen | 0xffffffffffffffffull);
        do {
            v0 = (v0 + (uint64_t)1);
        } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ScriptCompileData *)apCompileData)->cScriptName_pString + v0)) != (uint8_t)0x0));
        v1 = v0;
    } else {
        v1 = (uint64_t)(uint32_t)(uint16_t)((fields::ScriptCompileData *)apCompileData)->cScriptName_sLen;
    }
    if (((uint32_t)v1 == 0)) {
        ((void (*)(uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x140))(self, (uint8_t)0x1);
        return;
    } else {
        needsUpdate = Script_NeedsUpdate(self, apCompileData);
        if (((uint8_t)needsUpdate != (uint8_t)0x0)) {
            ((void (*)(uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x1d8))(self, ((*(uint64_t *)&((fields::ScriptCompileData *)apCompileData)->cScriptName_pString != (uint64_t)0) ? *(uint64_t *)&((fields::ScriptCompileData *)apCompileData)->cScriptName_pString : (uint64_t)str_empty));
            *(uint64_t*)(self + 0x20) = *(uint64_t*)(apCompileData + 0x3c);
            *(uint64_t*)(self + 0x28) = *(uint64_t*)(apCompileData + 0x44);
            *(uint32_t*)(self + 0x30) = *(uint32_t*)(apCompileData + 0x4c);
            Script_SetCompileData(self, ((uint32_t*)(self + 0x28))[0], (uint8_t*)*(uint64_t *)&((fields::ScriptCompileData *)apCompileData)->pOutput);
            Script_ClearAllReferenceObjects(self);
            Script_ClearVariableList(self);
            if ((((fields::Script *)self)->m_header_dataSize != 0)) {
                Script_CopyReferencedObjectList((apCompileData + 0x60), (self + 0x60), self);
                Script_CopyVariableList((apCompileData + 0x50), (self + 0x70), self);
            }
            ((void (*)(uint8_t*, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x140))(self, 0);
            ((void (*)(uint8_t*, uint8_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)(self) + 0x148))(self, (uint8_t)0x1);
        }
        return;
    }
}
}   // namespace ns_Script_Init

// @f4 0x1404e1950  shared/tesforms/gameplay/TESScript.cpp:1029
namespace ns_Script_NeedsUpdate {
// A string with a cached length; 0xffff means the length was too long to cache.
struct CachedString
{
    const char* data;          // 0x00
    uint16_t length;           // 0x08

    uint32_t GetLength() const
    {
        return length == 0xffff ? (uint32_t)strlen(data) : length;
    }

    const char* c_str() const
    {
        return data ? data : "";
    }
};

// A singly linked list node holding one item.
template <class T>
struct SimpleList
{
    T* item;                   // 0x00
    SimpleList* next;          // 0x08

    uint32_t ItemCount() const
    {
        uint32_t count = 0;
        for (const SimpleList* node = this; node; node = node->next) {
            if (node->item)
                ++count;
        }
        return count;
    }
};

struct Condition;
struct Keyword
{
    char unk00[0x10];
    void* unk10;               // 0x10
};

bool ScriptVariable_Compare(Condition* left, Condition* right);

struct ScriptCompileData
{
    char unk00[0x10];
    CachedString cScriptName;         // 0x10
    char unk20[0x10];
    const uint8_t* pOutput;      // 0x30
    char unk38[0x08];
    uint32_t header_refObjectCount;            // 0x40
    uint32_t byteCount;        // 0x44
    char unk48[0x08];
    SimpleList<Condition> conditions;  // 0x50
    SimpleList<Keyword> keywords;      // 0x60
};

class Script
{
public:
    virtual void Slot00();
    // slots 0x1c8 and 0x1d0
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Slot28();
    virtual void Slot30(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType();
    virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform();
    virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater(); virtual void Slot190();
    virtual void Slot198(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual int HasName();             // 0x1c8
    virtual const char* GetName();     // 0x1d0

    char unk08[0x1c];
    uint32_t m_header_refObjectCount;            // 0x24
    uint32_t byteCount;        // 0x28
    char unk2c[0x14];
    const uint8_t* m_data;      // 0x40
    char unk48[0x18];
    SimpleList<Keyword> keywords;      // 0x60
    SimpleList<Condition> conditions;  // 0x70
public:
    bool NeedsUpdate(ScriptCompileData* description);
};

// Returns true when the description differs from the record.
bool Script::NeedsUpdate(ScriptCompileData* apCompileData)
{
    if (HasName() && apCompileData->cScriptName.GetLength()) {
        const char* name = apCompileData->cScriptName.c_str();
        if (_stricmp(GetName(), name) != 0)
            return true;
    }
    if (byteCount != apCompileData->byteCount)
        return true;
    if (m_header_refObjectCount != apCompileData->header_refObjectCount)
        return true;
    const uint8_t* theirBytes = apCompileData->pOutput;
    for (uint32_t i = 0; i < byteCount; ++i, ++theirBytes) {
        if (m_data[i] != *theirBytes)
            return true;
    }

    const SimpleList<Condition>* theirConditions = &apCompileData->conditions;
    const SimpleList<Condition>* ourConditions = &conditions;
    if (theirConditions->ItemCount() != ourConditions->ItemCount())
        return true;
    for (; theirConditions && ourConditions; theirConditions = theirConditions->next, ourConditions = ourConditions->next) {
        Condition* theirs = theirConditions->item;
        Condition* ours = ourConditions->item;
        if (theirs && ours && ScriptVariable_Compare(theirs, ours))
            return true;
    }

    const SimpleList<Keyword>* theirKeywords = &apCompileData->keywords;
    const SimpleList<Keyword>* ourKeywords = &keywords;
    if (theirKeywords->ItemCount() != ourKeywords->ItemCount())
        return true;
    for (; theirKeywords && ourKeywords; theirKeywords = theirKeywords->next, ourKeywords = ourKeywords->next) {
        Keyword* theirs = theirKeywords->item;
        Keyword* ours = ourKeywords->item;
        if (theirs && ours && theirs->unk10 != ours->unk10)
            return true;
    }
    return false;
}
}   // namespace ns_Script_NeedsUpdate

// @f4 0x1404e1b60  shared/tesforms/gameplay/TESScript.cpp:753
namespace ns_Script_CopyResultScript {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The counters copied as one block.
struct SCRIPT_HEADER {
    struct Pair {
        uint32_t first;
        uint32_t second;
    };

    SCRIPT_HEADER& operator=(const SCRIPT_HEADER& other)
    {
        usage = other.usage;
        limits = other.limits;
        unknown10 = other.unknown10;
        return *this;
    }

    Pair usage;
    Pair limits;
    uint32_t unknown10;
};

struct Script {
    bool GetShared() const { return (iFormFlags >> 3) & 1; }

    uint8_t unknown00[0x10];
    uint32_t iFormFlags;
    uint8_t unknown14[0xc];
    SCRIPT_HEADER counters;
    void* m_text;
    void* items;
    uint8_t unknown48[0x18];
    uint8_t firstList[0x10];
    uint8_t secondList[0x10];

    void Script_CopyResultScript(Script* source);
};

void Script_SetCompileData(Script* settings, uint32_t size, void* items);
void Script_ClearAllReferenceObjects(Script* settings);
void Script_CopyReferencedObjectList(const void* from, void* to, Script* owner);
void Script_ClearVariableList(Script* settings);
void Script_CopyVariableList(const void* from, void* to, Script* owner);
void Script_SetText(Script* settings, void* extra);
void TESForm_SetInitialized(Script* settings, bool shared);

// Copies the settings from source, rebuilding the lists that belong to this object.
void Script::Script_CopyResultScript(Script* apScriptToCopy)
{
    if (apScriptToCopy) {
        counters = apScriptToCopy->counters;
        counters.usage.first = 0;
        Script_SetCompileData(this, counters.limits.first, apScriptToCopy->items);
        Script_ClearAllReferenceObjects(this);
        Script_CopyReferencedObjectList(apScriptToCopy->firstList, firstList, this);
        Script_ClearVariableList(this);
        Script_CopyVariableList(apScriptToCopy->secondList, secondList, this);
        if (apScriptToCopy->m_text) {
            Script_SetText(this, apScriptToCopy->m_text);
        } else {
            void* block = m_text;
            if (block) {
                GetMemoryManager().Deallocate(block, false);
            }
            m_text = 0;
        }
        TESForm_SetInitialized(this, apScriptToCopy->GetShared());
    }
}
}   // namespace ns_Script_CopyResultScript

// @f4 0x1404e1c60  shared/tesforms/gameplay/TESScript.cpp:966
namespace ns_Script_SetCompileData {
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t a3, uint32_t a4);

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

struct Script {
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t m_header_dataSize;
    uint32_t m_header_m_uiLastID;
    uint64_t unk30, unk38;
    void* m_data;
    void SetCompileData(uint32_t n, const void* src);
};

void Script::SetCompileData(uint32_t auiDataSize, const void* apCompileData)
{
    auto old = m_data;
    if (MemoryManager_Instance_uiinitFence.owningThread != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, false);
    m_data = nullptr;
    m_header_dataSize = auiDataSize;
    if (auiDataSize == 0)
        return;
    size_t size = auiDataSize;
    if (MemoryManager_Instance_uiinitFence.owningThread != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* block = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, 0);
    memset(block, 0, size);
    m_data = block;
    memcpy(block, apCompileData, m_header_dataSize);
}
}   // namespace ns_Script_SetCompileData

// @f4 0x1404e1d30  shared/tesforms/gameplay/TESScript.cpp:1436
namespace ns_Script_Load {
// src: RTTI (Script). Loads a script record from the plugin file: reads every
// chunk, keeps the compiled data, the locals and the references.

struct TESFile
{
    uint64_t unk000[87];
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct AutoScrapBuffer
{
    char* pPtr;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);

struct ScriptVariable
{
    uint64_t unk00[2];
    uint8_t  name[0x10];         // +0x10
};

struct ScriptRef
{
    uint64_t unk00;
    uint32_t unk08;
    uint64_t form;               // +0x10
    uint32_t variable;           // +0x18
};

struct ListNode
{
    void*     item;
    ListNode* next;
};


class Script
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void V09();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadBounds(TESFile* file); virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void* GetObjectTemplate();

    bool Load(TESFile* file);

    uint64_t unk08[3];
    uint8_t  header[0x14];       // +0x20
    uint32_t unk34;
    uint64_t m_text;
    char*    data;               // +0x40
    uint64_t unk48[2];
    uint64_t lastID;             // +0x58
    ListNode refs;               // +0x60
    ListNode locals;             // +0x70
};

int32_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(Script* form, TESFile* file);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESFile_GetChunkData_char(TESFile* file, char* buffer);
void    TESForm_LoadVMData(Script* form, TESFile* file);
void    TESForm_LoadSoundTagComponent(Script* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, uint64_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
ScriptVariable* ScriptVariable_ctor_TESScriptVariable(ScriptVariable* local);
void    ScriptVariable_Load(ScriptVariable* local, TESFile* file);
void    BSStringT_char_1_DynamicMemoryManagementPol_Set(void* name, const char* text, uint32_t length);

bool Script::Load(TESFile* pFile)
{
    ScriptVariable* local = 0;
    if (TESFile_GetTESForm(pFile) != 0x16)
        return false;
    TESForm_LoadForm(this, pFile);
    int32_t chunk = TESFile_GetTESChunk(pFile);
    while (chunk) {
        {
            switch (chunk) {
            case 'DNBO':
                LoadBounds(pFile);
                break;
            case 'DIDE':
                {
                    ContextSave context(0x62);
                    AutoScrapBuffer buffer;
                    MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, pFile->chunkSize, 8);
                    char* text = buffer.pPtr;
                    TESFile_GetChunkData_uint(pFile, text, pFile->chunkSize);
                    SetFormEditorID(text);
                    MemoryManager_AutoScrapBuffer_dtor(&buffer);
                    context.Restore();
                }
                break;
            case 'DAMV':
                TESForm_LoadVMData(this, pFile);
                break;
            case 'ADCS':
                {
                    int64_t size = (int32_t)pFile->chunkSize;
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    data = (char*)MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
                    memset(data, 0, size);
                    TESFile_GetChunkData_char(pFile, data);
                }
                break;
            case 'DSLS':
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    ScriptVariable* mem = (ScriptVariable*)MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
                    if (mem)
                        local = ScriptVariable_ctor_TESScriptVariable(mem);
                    else
                        local = 0;
                    ScriptVariable_Load(local, pFile);
                    if (local) {
                    ListNode* node = &locals;
                    while (node->next)
                        node = node->next;
                    if (node->item) {
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        ListNode* added = (ListNode*)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
                        if (added) {
                            added->item = local;
                            added->next = 0;
                        } else {
                            added = 0;
                        }
                        node->next = added;
                    } else {
                        node->item = local;
                    }
                    }
                }
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        BGSMod_Template_Items_Load(objectTemplate, pFile);
                }
                break;
            case 'MANQ':
                {
                    uint32_t value = 0;
                    TESFile_GetChunkData_uint(pFile, &value, 4);
                    lastID = value;
                }
                break;
            case 'MANR':
                {
                    uint32_t value;
                    TESFile_GetChunkData_uint(pFile, &value, 4);
                }
                break;
            case 'NRTP':
                LoadPattern(pFile);
                break;
            case 'ORCS':
            case 'VRCS':
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    ScriptRef* ref = (ScriptRef*)MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
                    if (ref) {
                        ref->unk00 = 0;
                        ref->unk08 = 0;
                        ref->form = 0;
                        ref->variable = 0;
                    } else {
                        ref = 0;
                    }
                    uint32_t value;
                    TESFile_GetChunkData_uint(pFile, &value, 4);
                    if (chunk == 'ORCS')
                        ref->form = value;
                    else
                        ref->variable = value;
                    ListNode* node = &refs;
                    while (node->next)
                        node = node->next;
                    if (node->item) {
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        ListNode* added = (ListNode*)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
                        if (added) {
                            added->item = ref;
                            added->next = 0;
                        } else {
                            added = 0;
                        }
                        node->next = added;
                    } else {
                        node->item = ref;
                    }
                }
                break;
            case 'PCTS':
                TESForm_LoadSoundTagComponent(this, pFile);
                break;
            case 'RHCS':
                TESFile_GetChunkData_uint(pFile, header, 0x14);
                break;
            case 'RVCS':
                if (local) {
                    AutoScrapBuffer buffer;
                    MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, pFile->chunkSize, 8);
                    char* text = buffer.pPtr;
                    TESFile_GetChunkData_uint(pFile, text, 0x200);
                    BSStringT_char_1_DynamicMemoryManagementPol_Set(local->name, text, 0);
                    MemoryManager_AutoScrapBuffer_dtor(&buffer);
                }
                break;
            }
        }
        if (!TESFile_NextChunk(pFile))
            break;
        chunk = TESFile_GetTESChunk(pFile);
    }
    return true;
}
}   // namespace ns_Script_Load

// @f4 0x1404e2250  shared/tesforms/gameplay/TESScript.cpp:1579
namespace ns_Script_SetText {
// src: PC_PDB_2019 0x1404e2250
// void Script::SetText(const char* newText): replaces the script's source text with a copy of newText.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (Script : TESForm); only the field this function uses.
class Script
{
public:
    void SetText(const char* newText);

    void* vtable;          // 00 (TESForm)
    char formData[0x30];   // 08 (TESForm)
    char* text;            // 38
};

void Script::SetText(const char* newText)
{
    char* oldText = text;
    if (oldText)
        MemoryManager::GetSingleton().Deallocate(oldText, false);
    if (newText) {
        size_t length = strlen(newText);
        size_t size = length + 1;
        char* copy = (char*)MemoryManager::GetSingleton().Allocate(size, 0, false);
        memset(copy, 0, size);
        text = copy;
        memcpy(copy, newText, length);
    } else {
        text = 0;
    }
}
}   // namespace ns_Script_SetText

// @f4 0x1404e2350  shared/tesforms/gameplay/TESScript.cpp:1662
namespace ns_Script_CloneLocals {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();

protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence) throw();

public:
    // src: PC_PDB_2019 (the singleton lives in a static buffer built on first use)
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    static char MemoryManager_Instance_cbuffer[];       // cbuffer
    static uint32_t MemoryManager_Instance_uiinitFence;     // uiinitFence
};

struct ACTION_OBJECT;
struct SCRIPT_LOCAL;
struct SCRIPT_EFFECT_DATA;
class Script;

// src: PC_PDB_2019 (ScriptLocals, a running script's local variables)
class ScriptLocals
{
public:
    // clears the flags and both lists in one go (0x18 bytes from m_cFlags), then the two pointers around them
    ScriptLocals() { memset(&m_cFlags, 0, 0x18); m_pMasterScript = 0; m_pScriptEffectData = 0; }

    void Init(Script* pScript, BSSimpleList<SCRIPT_LOCAL*>* pLocalList)
    {
        m_pMasterScript = pScript;
        m_pLocalList = pLocalList;
    }

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* p);

    Script* m_pMasterScript;                        // 00
    char m_cFlags;                                  // 08
    BSSimpleList<ACTION_OBJECT*>* m_pActionList;    // 10
    BSSimpleList<SCRIPT_LOCAL*>* m_pLocalList;      // 18
    SCRIPT_EFFECT_DATA* m_pScriptEffectData;        // 20
};

// src: PC_PDB_2019 (Script, Shared/TESForms/Gameplay/TESScript.h)
class Script
{
public:
    ScriptLocals* CloneLocals();
    BSSimpleList<SCRIPT_LOCAL*>* CreateLocalList() throw();
};

// src: PC_PDB_2019 0x1404e2350
ScriptLocals* Script::CloneLocals()
{
    MemoryContextScope scope(0x14);
    ScriptLocals* pLocals = new ScriptLocals;
    pLocals->Init(this, CreateLocalList());
    return pLocals;
}
}   // namespace ns_Script_CloneLocals

// @f4 0x1404e2410  shared/tesforms/gameplay/TESScript.cpp:1675
namespace ns_Script_CreateLocalList {
// src: PDB 1.10.155
struct SCRIPT_LOCAL {
    unsigned int uiID;
    float fValue;
    bool bIsInteger;
};

// src: PDB 1.10.155
struct ScriptVariable {
    SCRIPT_LOCAL data;      // 00
    void* cName[2];         // BSStringT<char> name  // src: PDB 1.10.155
};


struct Script {
    char _pad[0x70];
    BSSimpleList<ScriptVariable*> listVariables;  // src: PDB 1.10.155
    BSSimpleList<SCRIPT_LOCAL*>* CreateLocalList();
};

extern __declspec(thread) int etMemContextS;   // per-thread marker at .tls + 0x9c0
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// MemoryManager::Allocate  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);

// Saves the thread-local marker on construction; the caller restores it when done.
struct Marker {
    int saved;
    Marker()
        : saved(etMemContextS)
    {
        etMemContextS = 0x14;
    }
};

// Script::CreateLocalList  // src: PDB 1.10.155
BSSimpleList<SCRIPT_LOCAL*>*Script::CreateLocalList()
{
    Marker marker;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* pHeadMem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (unsigned)sizeof(BSSimpleList<SCRIPT_LOCAL*>), 0, false);
    BSSimpleList<SCRIPT_LOCAL*>* pList;
    if (pHeadMem != nullptr) {
        pList = (BSSimpleList<SCRIPT_LOCAL*>*)pHeadMem;
        pList->m_item = nullptr;
        pList->m_pkNext = nullptr;
    } else {
        pList = nullptr;
    }

    BSSimpleList<ScriptVariable*>* pVariables = &listVariables;
    if (pVariables != nullptr) {
        do {
            ScriptVariable* pVariable = pVariables->m_item;
            if (pVariable == nullptr)
                break;
            pVariables = pVariables->m_pkNext;

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* pLocalMem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (unsigned)sizeof(SCRIPT_LOCAL), 0, false);
            if (pLocalMem != nullptr) {
                SCRIPT_LOCAL* pLocal = (SCRIPT_LOCAL*)pLocalMem;
                pLocal->bIsInteger = pVariable->data.bIsInteger;
                pLocal->uiID = pVariable->data.uiID;
                pLocal->fValue = pVariable->data.fValue;

                BSSimpleList<SCRIPT_LOCAL*>* pLast = pList;
                while (pLast->m_pkNext != nullptr)
                    pLast = pLast->m_pkNext;

                if (pLast->m_item != nullptr) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    void* pNodeMem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (unsigned)sizeof(BSSimpleList<SCRIPT_LOCAL*>), 0, false);
                    BSSimpleList<SCRIPT_LOCAL*>* pNode;
                    if (pNodeMem != nullptr) {
                        pNode = (BSSimpleList<SCRIPT_LOCAL*>*)pNodeMem;
                        pNode->m_item = pLocal;
                        pNode->m_pkNext = nullptr;
                    } else {
                        pNode = nullptr;
                    }
                    pLast->m_pkNext = pNode;
                } else {
                    pLast->m_item = pLocal;
                }
            }
        } while (pVariables != nullptr);
    }

    etMemContextS = marker.saved;
    return pList;
}
}   // namespace ns_Script_CreateLocalList

// @f4 0x1404e25e0  shared/tesforms/gameplay/TESScript.cpp:1734
namespace ns_Script_Run {
struct Script;
class TESForm;
struct SCRIPT_REFERENCED_OBJECT {
  char header[0x10];
  TESForm* pForm;
  unsigned uiVariableID;
};
struct VariableNode {
  SCRIPT_REFERENCED_OBJECT *value;
  VariableNode *next;
};
class BGSStoryEvent;
struct TESQuest {
  char formState[0xf0];
  float updateInterval;
  char questState[0x1d4];
  BGSStoryEvent* context;
};
struct Script {
  char formState[0x28];
  unsigned dataSize;
  unsigned short metadata[2];
  bool isQuestScript;
  char scriptState[0x1b];
  float questScriptDelay, questScriptGetSecondsBuffer;
  TESQuest *owner;
  VariableNode refObjects;
};
extern __declspec(thread) Script *Script_pLastRefSearchScript;
extern __declspec(thread) TESQuest *Script_pScopeQuest;
extern __declspec(thread) void *Script_pScopePackageDataList;
extern __declspec(thread) TESObjectREFR *Script_pScopeRef;
extern __declspec(thread) TESObjectREFR *Script_pScopeActor;
extern __declspec(thread) void *Script_pScopeEvent;
extern float appTimer_fDelta, fQuestScriptDelayTime_uValue_str;
struct ScriptExecutor;
struct ScriptLocals;
extern ScriptExecutor *ScriptRunManager_Instance();
extern bool ScriptRunManager_Run(ScriptExecutor *, Script *, TESObjectREFR *,
                          ScriptLocals *, TESObjectREFR *, bool, bool, bool,
                          float);
bool Script_Run(Script *script, TESObjectREFR *ownerObject, ScriptLocals *ownerVars,
                   TESObjectREFR *ownerContainer, bool abIsPartialScript) {
  if (!abIsPartialScript && script->dataSize <= 4)
    return false;
  if (script->isQuestScript && script->questScriptDelay > 0.0f) {
    script->questScriptDelay -= appTimer_fDelta;
    script->questScriptGetSecondsBuffer += appTimer_fDelta;
    if (!(script->questScriptDelay <= 0.0f))
      return false;
  }
  TESQuest *savedOwner = Script_pScopeQuest;
  TESQuest *owner = script->owner;
  Script_pScopeQuest = owner;
  void *context = owner ? owner->context : 0;
  void *savedContext = Script_pScopeEvent;
  Script_pScopeEvent = context;
  TESObjectREFR *actor =
      ownerObject ? (ownerObject->cFormType == 0x41 ? ownerObject : 0) : 0;
  TESObjectREFR *savedActor = Script_pScopeActor;
  Script_pScopeActor = actor;
  TESObjectREFR *savedReference = Script_pScopeRef;
  Script_pScopeRef = ownerObject;
  void *savedResult = Script_pScopePackageDataList;
  Script_pScopePackageDataList = 0;
  bool result = ScriptRunManager_Run(ScriptRunManager_Instance(), script, ownerObject, ownerVars, ownerContainer,
                              abIsPartialScript, false, false, 0.0f);
  Script_pScopeQuest = savedOwner;
  Script_pScopeEvent = savedContext;
  Script_pScopeActor = savedActor;
  Script_pScopeRef = savedReference;
  Script_pScopePackageDataList = savedResult;
  if (script->isQuestScript && fQuestScriptDelayTime_uValue_str > 0.0f) {
    if (script->owner && script->owner->updateInterval > 0.0f)
      script->questScriptDelay += script->owner->updateInterval;
    else
      script->questScriptDelay += fQuestScriptDelayTime_uValue_str;
    script->questScriptGetSecondsBuffer = 0.0f;
  }
  if (Script_pLastRefSearchScript == script)
    Script_pLastRefSearchScript = 0;
  for (VariableNode *node = &script->refObjects;
       node && (node->next || node->value); node = node->next) {
    SCRIPT_REFERENCED_OBJECT *ref = node->value;
    if (ref && ref->uiVariableID)
      ref->pForm = 0;
  }
  return result;
}
}   // namespace ns_Script_Run

// @f4 0x1404e2860  shared/tesforms/gameplay/TESScript.cpp:1786
namespace ns_Script_RunScriptEffectStart {
class Script;
class ScriptLocals;
class TESObjectREFR;
// Script_RunScriptEffectStart: target of this claim (address-derived name, flagged Q9).
// The two helpers below are existing engine functions, referenced by their
// address-derived names.

extern "C" void* ScriptRunManager_Instance(void* a, void* b, void* c);
extern "C" void* ScriptRunManager_Run(void* result, void* a, void* b, void* c,
                               void* d, bool e, bool f, bool g, float h);

void Script_RunScriptEffectStart(Script* a, TESObjectREFR* apTargetRef, ScriptLocals* apEffectLocals)
{
    void* result = ScriptRunManager_Instance(a, apTargetRef, apEffectLocals);
    ScriptRunManager_Run(result, a, apTargetRef, apEffectLocals, nullptr, false, true, false, 0.0f);
}
}   // namespace ns_Script_RunScriptEffectStart

// @f4 0x1404e28d0  shared/tesforms/gameplay/TESScript.cpp:1794
namespace ns_Script_RunScriptEffectFinish {
class Script;
class ScriptLocals;
class TESObjectREFR;
void* ScriptRunManager_Instance(void*);
void ScriptRunManager_Run(void*, void*, void*, void*, int64_t, uint8_t, uint8_t, bool, float);

void Script_RunScriptEffectFinish(Script* object, TESObjectREFR* apTargetRef, ScriptLocals* apEffectLocals)
{
    ScriptRunManager_Run(ScriptRunManager_Instance(object), object, apTargetRef, apEffectLocals, 0, 0, 0, true, 0.0f);
}
}   // namespace ns_Script_RunScriptEffectFinish

// @f4 0x1404e2940  shared/tesforms/gameplay/TESScript.cpp:1803
namespace ns_Script_RunScriptEffectUpdate {
class ScriptLocals;
class TESObjectREFR;
class Script;
struct Manager;

Manager* ScriptRunManager_Instance(Script* self);
void ScriptRunManager_Run(Manager* manager, Script* self, void* a, void* b, void* c, bool d, bool e, bool f, float g);

class Script
{
public:
    void Script_RunScriptEffectUpdate(TESObjectREFR* a, ScriptLocals* b, float g);
};

void Script::Script_RunScriptEffectUpdate(TESObjectREFR* apTargetRef, ScriptLocals* apEffectLocals, float afSecondsElapsed)
{
    ScriptRunManager_Run(ScriptRunManager_Instance(this), this, apTargetRef, apEffectLocals, 0, false, false, false, afSecondsElapsed);
}
}   // namespace ns_Script_RunScriptEffectUpdate

// @f4 0x1404e2af0  shared/tesforms/gameplay/TESScript.cpp:1836
namespace ns_Script_RunPartialScript {
uint64_t Script_Run(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

extern __declspec(thread) uint8_t Script_m_bSystemOutput;

uint8_t Script_RunPartialScript(uint64_t self, uint64_t aeCompilerIndex, uint64_t apOwnerObject, uint64_t apOwnerLocals)
{
    if (!(static_cast<uint32_t>(aeCompilerIndex) != 1)) {
        Script_m_bSystemOutput = static_cast<uint8_t>(aeCompilerIndex);
    }
    Script_Run(self, apOwnerObject, apOwnerLocals, 0, 1);
    Script_m_bSystemOutput = 0;
    return 1;
}
}   // namespace ns_Script_RunPartialScript

// @f4 0x1404e3000  shared/tesforms/gameplay/TESScript.cpp:1915
// One name-keyed record: an identifier, a one-byte kind and an optional name.
struct LookupEntry
{
    uint32_t id;
    uint32_t pad04;
    uint8_t kind;
    uint8_t pad09[7];
    const char* name;
};

// Chain node: the record it carries and the next node, or none at the end.
struct LookupLink
{
    LookupEntry* entry;
    LookupLink* next;
};

// Owner of the chain searched here; its first node is stored inline.
struct LookupList
{
    uint8_t pad00[0x70];
    LookupLink links;
};

char Script_FindVariable(LookupList* list, const char* name, uint32_t* outId)
{
    LookupLink* link = &list->links;
    while (link != 0)
    {
        LookupEntry* entry = link->entry;
        if (entry == 0)
        {
            break;
        }

        LookupLink* next = link->next;
        if (_stricmp(entry->name != 0 ? entry->name : "", name) == 0)
        {
            *outId = entry->id;
            return entry->kind != 0 ? 0x73 : 0x66;
        }
        link = next;
    }

    *outId = 0;
    return 0;
}

// @f4 0x1404e3090  shared/tesforms/gameplay/TESScript.cpp:1393
namespace ns_Script_CopyReferencedObjectList {
class BSString;
class MemoryManager;
void Script_CopyReferencedObjectList(uint8_t *a1, uint8_t *a2,uint8_t *a3);
class BSString {
public:
    bool Set(char const *, unsigned __int64);
};
class MemoryManager {
    friend void Script_CopyReferencedObjectList(uint8_t *a1, uint8_t *a2,uint8_t *a3);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void Script_CopyReferencedObjectList(uint8_t *pCopyFromList, uint8_t *pCopyToList,uint8_t *apOwner)
{
    int64_t *v1;
    int64_t v2;
    uint8_t *v3;
    uint8_t *self;
    uint64_t *v4;
    char *v5;

    if (pCopyToList != (uint8_t *)0x0) {
        for (; (pCopyFromList != (uint8_t *)0x0 && ((*(int64_t *)(pCopyFromList + 8) != 0 || (*(int64_t *)pCopyFromList != 0)))); pCopyFromList = *(uint8_t **)(pCopyFromList + 8)) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            self = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x20, 0, false)));
            if (self != (uint8_t *)0x0) {
                v1 = *(int64_t **)pCopyFromList;
                *(uint64_t *)self = 0;
                *(uint32_t *)(self + 8) = 0;
                v5 = "";
                if ((char *)*v1 != (char *)0x0) {
                    v5 = (char *)*v1;
                }
                ((BSString *)(self))->Set((char const *)(v5), 0);
                *(int64_t *)(self + 0x10) = v1[2];
                *(int *)(self + 0x18) = (int)v1[3];
                v2 = *(int64_t *)(pCopyToList + 8);
                v3 = pCopyToList;
                while (v2 != 0) {
                    v3 = *(uint8_t **)(v3 + 8);
                    v2 = *(int64_t *)(v3 + 8);
                }
                if (*(int64_t *)v3 != 0) {
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                    }
                    v4 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x10, 0, false))));
                    uint64_t *node;
                    if (v4 != (uint64_t *)0x0) {
                        v4[0] = (uint64_t)(self);
                        v4[1] = 0;
                        node = v4;
                    }
                    else {
                        node = (uint64_t *)0x0;
                    }
                    *(uint64_t **)(v3 + 8) = node;
                }
                else {
                    *(uint8_t **)v3 = self;
                }
            }
        }
    }
    return;
}
}   // namespace ns_Script_CopyReferencedObjectList

// @f4 0x1404e3320  shared/tesforms/gameplay/TESScript.cpp:1383
void Script_InitItem(void*, void*);

void Script_InitItemImpl(void* apArg1)
{
    Script_InitItem(apArg1, apArg1);
}

// @f4 0x1404e3610  shared/tesforms/gameplay/TESScript.cpp:1358
namespace ns_Script_CheckParentQuest {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    uint32_t formID;            // 0x14
    bool IsDeleted() const { return (flags >> 3) & 1; }
};

class Script : public TESForm
{
public:
    bool Script_CheckParentQuest(TESForm* other);
    uint32_t GetRefID() { uint32_t id = refId; AddCompileIndex(id, GetFile(-1)); return id; }

    char pad18[0x58 - 0x18];
    union
    {
        uint32_t refId;         // 0x58
        TESForm* pParentQuest;
    };
};

bool Script::Script_CheckParentQuest(TESForm* apOwner)
{
    bool result = true;
    if (pParentQuest && pParentQuest != apOwner) {
        result = false;
        if (!IsDeleted()) {
            uint32_t uitempint = refId;
            AddCompileIndex(uitempint, GetFile(-1));
            if (uitempint == apOwner->formID)
                result = true;
        }
    }
    return result;
}
}   // namespace ns_Script_CheckParentQuest

// @f4 0x1404e36a0  shared/tesforms/gameplay/TESScript.cpp:1854
namespace ns_Script_GetReferencedObject {
// src: PC_PDB_2019 0x1404e36a0
// Shared/TESForms/Gameplay/TESScript.cpp

class Script;
class TESForm;

class ScriptLocals
{
public:
    float GetVariable(unsigned int aiVariableID, const Script* apScript) const;
};

struct SCRIPT_REFERENCED_OBJECT
{
    uint64_t cEditorID_pString;             // +0x00  cEditorID
    uint64_t unk08;             // +0x08
    TESForm* pForm;             // +0x10
    unsigned int uiVariableID;  // +0x18
    unsigned int unk1c;         // +0x1c
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int aiFormID);
};

class Script
{
public:
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int aiIndex, ScriptLocals* apScriptLocals);

private:
    uint64_t unk00;            // +0x00
    uint64_t SourceFiles_pArray;            // +0x08
    uint64_t unk10;            // +0x10
    uint64_t unk18;            // +0x18
    unsigned int m_header_variableCount;        // +0x20
    unsigned int m_uiRefCount; // +0x24
    uint64_t unk28;            // +0x28
    uint64_t unk30;            // +0x30
    uint64_t m_text;            // +0x38
    uint64_t m_data;            // +0x40
    uint64_t unk48;            // +0x48
    uint64_t unk50;            // +0x50
    uint64_t pParentQuest;            // +0x58
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> m_referencedObjects; // +0x60
};

union SCRIPT_VALUE
{
    float f;
    unsigned int u;
};

extern __declspec(thread) Script* Script_pLastRefSearchScript;
extern __declspec(thread) unsigned int Script_iLastRefSearchIndex;
extern __declspec(thread) SCRIPT_REFERENCED_OBJECT* Script_pLastRefObject;
extern __declspec(thread) ScriptLocals* Script_pLastScriptLocals;

SCRIPT_REFERENCED_OBJECT* Script::GetReferencedObject(unsigned int aiIndex, ScriptLocals* apScriptLocals)
{
    if (!aiIndex)
        return 0;
    if (aiIndex > m_uiRefCount)
        return 0;

    if (Script_pLastRefSearchScript == this && Script_iLastRefSearchIndex == aiIndex && Script_pLastScriptLocals == apScriptLocals)
        return Script_pLastRefObject;

    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pNode = &m_referencedObjects;
    unsigned int i = 1;
    while (pNode && (pNode->m_pkNext || pNode->m_item) && i < aiIndex)
    {
        pNode = pNode->m_pkNext;
        ++i;
    }
    if (!pNode)
        return 0;

    SCRIPT_REFERENCED_OBJECT* pObject = pNode->m_item;
    if (pObject->uiVariableID && apScriptLocals)
    {
        SCRIPT_VALUE formID;
        formID.f = apScriptLocals->GetVariable(pObject->uiVariableID, this);
        if (formID.u)
            pObject->pForm = TESForm::GetFormByNumericID(formID.u);
    }

    Script_pLastRefSearchScript = this;
    Script_pLastScriptLocals = apScriptLocals;
    Script_pLastRefObject = pObject;
    Script_iLastRefSearchIndex = aiIndex;
    return pObject;
}
}   // namespace ns_Script_GetReferencedObject

// @f4 0x1404e37d0  shared/tesforms/gameplay/TESScript.cpp:2259
namespace ns_Script_ParseParameters {
// Script::ParseParameters: walks the compiled parameter data for a script
// function, reading each parameter in turn and, for the ref-typed ones,
// resolving the referenced object and checking its form against the type the
// parameter declares before storing it through the caller's variadic output
// pointers. Plain parameters are read inline from the compiled data (or
// through GetValue for the numeric ones). Output is only written when the
// script's flag bit is set; otherwise a missing ref parameter is walked past
// when it is optional and the rest still fail.

class ConsoleLog;
class TESContainer;

// src: local parameter type table, 88 entries indexed by SCRIPT_PARAM_TYPE
struct ScriptParamInfo
{
    SCRIPT_PARAM_TYPE type;
    bool canBeVariable;
    bool isReference;
    unsigned char padding[2];
};
static_assert(sizeof(ScriptParamInfo) == 8, "parameter type entry");
extern ScriptParamInfo scriptParameterDefs[];
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_Param_type_d_referenced_object_unimpleme[];

class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID formType);
};

struct SCRIPT_REFERENCED_OBJECT
{
    uint8_t editorData[0x10];
    TESForm* pObject;
};

class SpellItem : public TESForm
{
};

class MagicItem : public TESForm
{
};

class EffectSetting : public TESForm
{
};

class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int referenceIndex, ScriptLocals* apScriptLocals);
    static bool GetValue(float& fValue, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, bool bWriteOutput);
    bool GetIsCompiled()
    {
        return ((iFormFlags >> 3) & 1) != 0;
    }

    uint8_t scriptData[0x60];
};

// src: PC_PDB_2019 0x1404e37d0
static_assert(sizeof(SCRIPT_PARAMETER)==16,"stride");
static_assert(offsetof(SCRIPT_PARAMETER, eParamType) == 8, "eParamType");
static_assert(offsetof(SCRIPT_PARAMETER, bOptional) == 12, "bOptional");
static_assert(offsetof(SCRIPT_REFERENCED_OBJECT, pObject) == 16, "pObject");
static_assert(offsetof(ScriptParamInfo, isReference) == 5, "reference indicator");
static inline bool IsRefForm32(ENUM_FORM_ID eType)
{
    switch (eType)
    {
    case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
    case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
        return true;
    default:
        return false;
    }
}
bool Script::ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...)
{
    if (!apParameters)
        return false;

    short paramCount = *(short*)(apCompiledParams + auiOffset);
    auiOffset += 2;

    va_list ap;
    va_start(ap, apScriptLocals);

    for (short paramIndex = 0; paramIndex < paramCount; ++paramIndex)
    {
        if (scriptParameterDefs[apParameters[paramIndex].eParamType].isReference)
        {
            if (apCompiledParams[auiOffset++] != 0x72)
                return false;

            short referenceIndex = *(short*)(apCompiledParams + auiOffset);
            auiOffset += 2;

            SCRIPT_REFERENCED_OBJECT* referencedObject = apScript->GetReferencedObject(referenceIndex, apScriptLocals);

            if (apScript->GetIsCompiled() && referencedObject && referencedObject->pObject)
            {
                switch (static_cast<int>(apParameters[paramIndex].eParamType))
                {
                case 3:
                    if (!TESContainer::ContainerCanHoldType(static_cast<ENUM_FORM_ID>(referencedObject->pObject->cFormType)))
                        return false;
                case 21:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = 0;
                        if (!referencedObject->pObject)
                            return false;
                        if (referencedObject->pObject->IsObject())
                            *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 53:
                    if (!TESContainer::ContainerCanHoldType(static_cast<ENUM_FORM_ID>(referencedObject->pObject->cFormType)) && referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 56:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = 0;
                        if (!referencedObject->pObject)
                            return false;
                        if (referencedObject->pObject->IsObject() || referencedObject->pObject->cFormType == 0x5e)
                            *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 4:
                case 24:
                case 26:
                    if (!IsRefForm32(static_cast<ENUM_FORM_ID>(referencedObject->pObject->cFormType)))
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = 0;
                        if (!referencedObject->pObject)
                            return false;
                        if (!IsRefForm32(static_cast<ENUM_FORM_ID>(referencedObject->pObject->cFormType)))
                            return false;
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 6:
                    if (referencedObject->pObject->cFormType != 0x41)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 9:
                    if (referencedObject->pObject->cFormType != 0x3f)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 27:
                    if (referencedObject->pObject->cFormType != 0x4a && referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 7:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = dynamic_cast<SpellItem*>(referencedObject->pObject);
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 11:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = dynamic_cast<MagicItem*>(referencedObject->pObject);
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 31:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = dynamic_cast<EffectSetting*>(referencedObject->pObject);
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 12:
                    if (referencedObject->pObject->cFormType != 0x12)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 57:
                    if (referencedObject->pObject->cFormType != 0x71)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 13:
                    if (referencedObject->pObject->cFormType != 0x4e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 14:
                    if (referencedObject->pObject->cFormType != 0x50)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 15:
                    if (referencedObject->pObject->cFormType != 0x11)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 50:
                    if (referencedObject->pObject->cFormType != 0x6a)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 59:
                    if (referencedObject->pObject->cFormType != 4)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 60:
                    if (referencedObject->pObject->cFormType != 5)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 16:
                    if (referencedObject->pObject->cFormType != 0xd)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 17:
                    if (referencedObject->pObject->cFormType != 0xe)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 19:
                    if (referencedObject->pObject->cFormType != 0xb)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 20:
                    if (referencedObject->pObject->cFormType != 0x2a && referencedObject->pObject->cFormType != 0x37 && referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 25:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = 0;
                        if (!referencedObject->pObject)
                            return false;
                        if (referencedObject->pObject->cFormType != 0x2d)
                            return false;
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 29:
                    if (referencedObject->pObject->cFormType != 0x52)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 30:
                    if (referencedObject->pObject->cFormType != 0x53)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 33:
                    if (referencedObject->pObject->cFormType != 0x39)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 42:
                    if (referencedObject->pObject->cFormType != 0x5d)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 43:
                    if (referencedObject->pObject->cFormType != 0x5c)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 34:
                    if (referencedObject->pObject->cFormType != 0x2d)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 35:
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = 0;
                        if (!referencedObject->pObject)
                            return false;
                        ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(referencedObject->pObject->cFormType);
                        if (eFormType == 0xe)
                            *ppForm = referencedObject->pObject;
                        else if (eFormType == 0x2d)
                            *ppForm = referencedObject->pObject;
                        else
                            return false;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 36:
                    if (referencedObject->pObject->cFormType != 0x58)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 37:
                    if (referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 38:
                    if (referencedObject->pObject->cFormType != 0xa)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 39:
                    if (referencedObject->pObject->cFormType != 0x5f)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 40:
                    if (referencedObject->pObject->cFormType != 0x32)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 52:
                    if (referencedObject->pObject->cFormType != 0x6c)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 61:
                    if (referencedObject->pObject->cFormType != 0x6b)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 62:
                case 78:
                    if (referencedObject->pObject->IsReference())
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 79:
                    if (referencedObject->pObject->cFormType != 0x3d)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 84:
                    if (referencedObject->pObject->cFormType != 0xc)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 67:
                    if (referencedObject->pObject->cFormType != 0x7e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 69:
                    if (referencedObject->pObject->cFormType != 0x7f)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 49:
                    if (referencedObject->pObject->cFormType != 0x65 && referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 75:
                    if (referencedObject->pObject->cFormType != 0x3c)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 77:
                    if (referencedObject->pObject->cFormType != 0x86)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 80:
                    if (referencedObject->pObject->cFormType != 6)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 5:
                    if (referencedObject->pObject->cFormType != 0x62)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                case 86:
                    if (referencedObject->pObject->cFormType != 4 && referencedObject->pObject->cFormType != 0x5e)
                        return false;
                    {
                        TESForm** ppForm = va_arg(ap, TESForm**);
                        *ppForm = referencedObject->pObject;
                        if (!*ppForm)
                            return false;
                    }
                    break;
                default:
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Param_type_d_referenced_object_unimpleme, apParameters[paramIndex].eParamType);
                    return false;
                }
            }
            else
            {
                if (referencedObject)
                    return false;
                if (!apParameters[paramIndex].bOptional)
                    return false;
                va_arg(ap, void*);
            }
        }
        else
        {
            switch (static_cast<int>(apParameters[paramIndex].eParamType))
            {
            case 0:
                {
                    short stringLength = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                    {
                        char* dest = va_arg(ap, char*);
                        memcpy(dest, apCompiledParams + auiOffset, stringLength);
                        dest[stringLength] = 0;
                    }
                    auiOffset += stringLength;
                }
                break;
            case 1:
            case 23:
                {
                    float dValue = 0.0f;
                    if (!GetValue(dValue, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, true))
                        return false;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = static_cast<int>(dValue);
                }
                break;
            case 2:
                {
                    float dValue = 0.0f;
                    if (!GetValue(dValue, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, true))
                        return false;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, float*) = dValue;
                }
                break;
            case 8:
                if (apScript->GetIsCompiled())
                    *va_arg(ap, unsigned char*) = apCompiledParams[auiOffset];
                ++auiOffset;
                break;
            case 10:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 18:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 28:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 54:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 55:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 58:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 63:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 66:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 68:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 70:
                {
                    short value = *(short*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 41:
                {
                    int value = *(int*)(apCompiledParams + auiOffset);
                    auiOffset += 4;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = value;
                }
                break;
            case 32:
                {
                    uint16_t value = *(uint16_t*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, unsigned char*) = static_cast<unsigned char>(value);
                }
                break;
            case 81:
                {
                    const int* pSrc = reinterpret_cast<const int*>(apCompiledParams + auiOffset);
                    auiOffset += 8;
                    if (apScript->GetIsCompiled())
                    {
                        int* dest = va_arg(ap, int*);
                        dest[0] = pSrc[0];
                        dest[1] = pSrc[1];
                    }
                }
                break;
            case 82:
                {
                    const int* pSrc = reinterpret_cast<const int*>(apCompiledParams + auiOffset);
                    auiOffset += 8;
                    if (apScript->GetIsCompiled())
                    {
                        int* dest = va_arg(ap, int*);
                        dest[0] = pSrc[0];
                        dest[1] = pSrc[1];
                    }
                }
                break;
            case 87:
                {
                    uint16_t value = *(uint16_t*)(apCompiledParams + auiOffset);
                    auiOffset += 2;
                    if (apScript->GetIsCompiled())
                        *va_arg(ap, int*) = static_cast<int>(value) << 16;
                }
                break;
            default:
                return false;
            }
        }
    }

    return true;
}
}   // namespace ns_Script_ParseParameters

// @f4 0x1404e4170  shared/tesforms/gameplay/TESScript.cpp:2008
namespace ns_Script_GetValue {
// src: PC_PDB_2019

// src: PC_PDB_2019
template <class CharT, int InlineCapacity, class AllocatorPolicy>
struct BSStringT
{
    CharT* pString;
    unsigned short usCapacity;
    unsigned short usSize;
};

// src: PC_PDB_2019
struct SCRIPT_REFERENCED_OBJECT
{
    BSStringT<char, -1, DynamicMemoryManagementPol> cEditorID;
    TESForm* pForm;
    unsigned int uiVariableID;
};

// src: PC_PDB_2019
enum SCRIPT_OUTPUT : int;

// src: RTTI, with fields named for the global variable form
class TESGlobal : public TESForm
{
public:
    BSStringT<char, -1, DynamicMemoryManagementPol> sFormula;
    float fValue;
};

// src: PC_PDB_2019
class Script : public TESForm
{
public:
    SCRIPT_REFERENCED_OBJECT* GetReferencedObject(unsigned int auiIndex, ScriptLocals* apScriptLocals); // src: PC_PDB_2019 0x1404e36a0
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledData,
                                unsigned int& auiDataOffset, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                                ...); // src: PC_PDB_2019 0x1404e37d0
    static bool GetValue(float& adValue, const char* apCompiledData, unsigned int& auiDataOffset,
                         TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                         ScriptLocals* apScriptLocals, bool abEndian);
};

// src: PC_PDB_2019
struct SCRIPT_FUNCTION
{
    typedef bool (*Execute)(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                            Script*, ScriptLocals*, float&, unsigned int&);

    const char* pFunctionName;
    const char* pShortName;
    SCRIPT_OUTPUT eOutput;
    const char* pHelpString;
    bool bReferenceFunction;
    unsigned short sParamCount;
    const SCRIPT_PARAMETER* pParameters;
    Execute pExecuteFunction;
};

// src: PC_PDB_2019
class ScriptCompiler
{
public:
    static SCRIPT_FUNCTION* GetFunctionDef(SCRIPT_OUTPUT aeOutput); // src: PC_PDB_2019 0x1404eb800
};

// src: PC_PDB_2019 ScriptLocals::GetVariable
float ScriptLocals_GetVariable(const ScriptLocals* apScriptLocals, unsigned int auiVariableID, const Script* apScript);

// src: PC_PDB_2019 0x1404e4170
bool Script::GetValue(float& adValue, const char* apCompiledData, unsigned int& auiDataOffset,
                      TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                      ScriptLocals* apScriptLocals, bool abEndian)
{
    if (!apScriptLocals)
        return false;

    SCRIPT_REFERENCED_OBJECT* pReferencedObject = nullptr;
    if (abEndian)
    {
        const unsigned char scriptFlags = static_cast<unsigned char>(apScript->iFormFlags >> 3);
        abEndian = (scriptFlags & 1) ? false : abEndian;
    }

    // Q14: Keep the floating-point literal's operand offset separate from the script cursor.
    char valueType = apCompiledData[auiDataOffset];
    const size_t operandOffset = auiDataOffset + 1;
    ++auiDataOffset;
    switch (valueType)
    {
    default:
        if (valueType == 'z')
        {
            memcpy(&adValue, apCompiledData + operandOffset, sizeof(adValue));
            auiDataOffset += sizeof(adValue);
            return true;
        }
        if (valueType != 'X')
            goto readVariable;
        break;

    case 'n':
        adValue = static_cast<float>(*reinterpret_cast<const int*>(apCompiledData + auiDataOffset));
        auiDataOffset += sizeof(int);
        return true;

    case 'G':
    case 'Z':
    case 'r':
    {
        const short refIndex = *reinterpret_cast<const short*>(apCompiledData + auiDataOffset);
        auiDataOffset += sizeof(refIndex);
        pReferencedObject = apScript->GetReferencedObject(refIndex, apScriptLocals);

        // Q14: Keep the resolved-reference branch as a single block.
        if (pReferencedObject)
        {
            TESForm* pForm = pReferencedObject->pForm;
            if (!pForm && !abEndian)
            {
                if (!pReferencedObject->uiVariableID)
                    return false;
                adValue = 0.0f;
                return true;
            }

            if (valueType == 'G')
            {
                if (pForm)
                    adValue = static_cast<TESGlobal*>(pForm)->fValue;
                return true;
            }

            if (valueType == 'Z')
            {
                if (pForm)
                    memcpy(&adValue, &pForm->iFormID, sizeof(adValue));
                return true;
            }

            valueType = apCompiledData[auiDataOffset++];
            if (valueType != 'X')
                goto readVariable;
        }
        else
        {
            return false;
        }
        break;
    }
    }

    {
        const short opcode = *reinterpret_cast<const short*>(apCompiledData + auiDataOffset);
        auiDataOffset += 2 * sizeof(short);
        SCRIPT_FUNCTION* pFunction = ScriptCompiler::GetFunctionDef(static_cast<SCRIPT_OUTPUT>(opcode));
        if (!pFunction)
            return false;

        if (pReferencedObject && pReferencedObject->pForm)
        {
            TESForm* pForm = pReferencedObject->pForm;
            const unsigned int formType = pForm->cFormType;
            // src: reasoned bounds for reference form types
            const unsigned int firstReferenceForm = 0x40;
            const unsigned int lastReferenceForm = 0x49;
            apRefObject = formType >= firstReferenceForm && formType <= lastReferenceForm
                ? static_cast<TESObjectREFR*>(pForm)
                : nullptr;
        }

        const SCRIPT_PARAMETER* pParameters = pFunction->pParameters;
        if (abEndian)
        {
            if (pParameters)
                ParseParameters(pParameters, apCompiledData, auiDataOffset, apRefObject,
                                apContainer, apScript, apScriptLocals);
            return false;
        }

        if ((!pFunction->bReferenceFunction || apRefObject) && pFunction->pExecuteFunction &&
            pFunction->pExecuteFunction(pParameters, apCompiledData, apRefObject, apContainer,
                                        apScript, apScriptLocals, adValue, auiDataOffset))
            return true;
        return false;
    }

readVariable:
    const short variableIndex = *reinterpret_cast<const short*>(apCompiledData + auiDataOffset);
    auiDataOffset += sizeof(variableIndex);
    switch (valueType)
    {
    case 'f':
    case 'l':
    case 's':
        adValue = ScriptLocals_GetVariable(apScriptLocals, variableIndex, apScript);
        return true;
    default:
        return false;
    }
}
}   // namespace ns_Script_GetValue

// @f4 0x1404e4400  shared/tesforms/gameplay/TESScript.cpp:2217
// Script_PutNumericIDInFloat: copies the 32-bit value stored at src to the location dst points at.
void Script_PutNumericIDInFloat(uint32_t* src, uint32_t* dst) {
    *dst = *src;
}

// @f4 0x1404e4410  shared/tesforms/gameplay/TESScript.cpp:2225
// Script_GetNumericIDFromFloat: copy one 32-bit value from the source into the
// destination.
void Script_GetNumericIDFromFloat(int* dst, const int* src) {
  *dst = *src;
}

// @f4 0x1404e4670  shared/tesforms/gameplay/TESScript.cpp:825
namespace ns_Script_AddPendingEnabledReference {
struct Script {
    static void AddPendingEnabledReference(TESObjectREFR* apRef);
};
struct CRITICAL_SECTION { char opaque[40]; };

extern "C" __declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION* cs);
extern "C" void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR*>* list, void* fn, void* arg);   // RemoveAll
extern "C" bool Script_IsPendingEnabledReference(TESObjectREFR* ref);                                      // IsPendingEnabledReference
extern "C" void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int flags, bool clear);
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool clear);
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);

extern "C" CRITICAL_SECTION Script_ScriptRefListCrit;
extern "C" BSSimpleList<TESObjectREFR*> Script_ReferencesToDisable;
extern "C" BSSimpleList<TESObjectREFR*>* Script_ReferencesToDisable_m_pkNext;
extern "C" TESObjectREFR* Script_ReferencesToEnable;
extern "C" BSSimpleList<TESObjectREFR*>* Script_ReferencesToEnable_m_pkNext;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

void Script::AddPendingEnabledReference(TESObjectREFR* apRef)
{
    EnterCriticalSection(&Script_ScriptRefListCrit);
    if (apRef) {
        BSSimpleList<TESObjectREFR*>* node = &Script_ReferencesToDisable;
        BSSimpleList<TESObjectREFR*>* nextNode = Script_ReferencesToDisable_m_pkNext;
        if (nextNode || Script_ReferencesToDisable.m_item) {
            node = &Script_ReferencesToDisable;
            BSSimpleList<TESObjectREFR*>* previous = node;
            do {
                if (node->m_item == apRef)
                    break;
                previous = node;
                node = node->m_pkNext;
            } while (node);
            if (!node)
                goto afterRemove;
            if (node == &Script_ReferencesToDisable) {
                if (nextNode) {
                    Script_ReferencesToDisable_m_pkNext = nextNode->m_pkNext;
                    Script_ReferencesToDisable.m_item = nextNode->m_item;
                    nextNode->m_pkNext = 0;
                    BSSimpleList_TESObjectREFR_RemoveAll(nextNode, 0, 0);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, nextNode, false);
                }
                else
                    Script_ReferencesToDisable.m_item = 0;
            }
            else {
                previous->m_pkNext = node->m_pkNext;
                node->m_pkNext = 0;
                BSSimpleList_TESObjectREFR_RemoveAll(node, 0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
            }
        }

    afterRemove:
        if (!Script_IsPendingEnabledReference(apRef)) {
            if (Script_ReferencesToEnable) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                BSSimpleList<TESObjectREFR*>* fresh = static_cast<BSSimpleList<TESObjectREFR*>*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x10, 0, false));
                if (fresh) {
                    fresh->m_item = Script_ReferencesToEnable;
                    fresh->m_pkNext = 0;
                }
                else
                    fresh = 0;
                fresh->m_pkNext = Script_ReferencesToEnable_m_pkNext;
                Script_ReferencesToEnable_m_pkNext = fresh;
            }
            Script_ReferencesToEnable = apRef;
        }
    }
    LeaveCriticalSection(&Script_ScriptRefListCrit);
}
}   // namespace ns_Script_AddPendingEnabledReference

// @f4 0x1404e4820  shared/tesforms/gameplay/TESScript.cpp:877
namespace ns_Script_IsPendingEnabledReference {
class TESObjectREFR;
struct Node
{
    void* value;
    Node* next;
};

extern CRITICAL_SECTION Script_ScriptRefListCrit;
extern Node Script_ReferencesToEnable;

bool Script_IsPendingEnabledReference(TESObjectREFR* apRef)
{
    bool found = false;
    EnterCriticalSection(&Script_ScriptRefListCrit);
    if (apRef != NULL)
    {
        Node* node = &Script_ReferencesToEnable;
        while (node != NULL)
        {
            if (node->value == apRef)
            {
                found = true;
                break;
            }
            node = node->next;
        }
    }
    LeaveCriticalSection(&Script_ScriptRefListCrit);
    return found;
}
}   // namespace ns_Script_IsPendingEnabledReference

// @f4 0x1404e4890  shared/tesforms/gameplay/TESScript.cpp:860
namespace ns_Script_IsPendingDisabledReference {
struct RegistryObject;
struct CriticalSection;

extern CriticalSection Script_ScriptRefListCrit;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection*);

struct RegistryLink
{
    RegistryObject* object;
    RegistryLink* next;
};

extern RegistryLink Script_ReferencesToDisable;

bool Script_IsPendingDisabledReference(RegistryObject* apRef)
{
    bool found = false;
    EnterCriticalSection(&Script_ScriptRefListCrit);
    if (apRef) {
        RegistryLink* link = &Script_ReferencesToDisable;
        do {
            if (link->object == apRef) {
                found = true;
                break;
            }
            link = link->next;
        } while (link);
    }
    LeaveCriticalSection(&Script_ScriptRefListCrit);
    return found;
}
}   // namespace ns_Script_IsPendingDisabledReference

// @f4 0x1404e4900  shared/tesforms/gameplay/TESScript.cpp:894
namespace ns_Script_IsPendingFadeDisabledReference {
class TESObjectREFR;
struct Node
{
    void* value;
    Node* next;
};

extern CRITICAL_SECTION Script_ScriptRefListCrit;
extern Node Script_ReferencesToFadeDisable;

bool Script_IsPendingFadeDisabledReference(TESObjectREFR* apRef)
{
    bool found = false;
    EnterCriticalSection(&Script_ScriptRefListCrit);
    if (apRef != NULL)
    {
        Node* node = &Script_ReferencesToFadeDisable;
        while (node != NULL)
        {
            if (node->value == apRef)
            {
                found = true;
                break;
            }
            node = node->next;
        }
    }
    LeaveCriticalSection(&Script_ScriptRefListCrit);
    return found;
}
}   // namespace ns_Script_IsPendingFadeDisabledReference

// @f4 0x1404e4970  shared/tesforms/gameplay/TESScript.cpp:842
namespace ns_Script_RemoveDelayedScriptActionReference {
class TESObjectREFR;
struct CriticalSection;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CriticalSection *);
extern CriticalSection Script_ScriptRefListCrit;
extern int MemoryManager_Instance_uiinitFence;
struct GameHeap;
extern GameHeap MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(GameHeap *, int *);
extern void MemoryManager_Deallocate(GameHeap *, void *, bool);
struct ObjectList;
extern void BSSimpleList_TESObjectREFR_RemoveAll(ObjectList *, void *, void *);
struct ObjectList {
  void *object;
  ObjectList *next;
  ~ObjectList() { BSSimpleList_TESObjectREFR_RemoveAll(this, 0, 0); }
  void operator delete(void *memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
  }
};
extern ObjectList Script_ReferencesToEnable, Script_ReferencesToDisable, Script_ReferencesToFadeDisable, Script_ReferencesToDelete;

void Script_RemoveDelayedScriptActionReference(TESObjectREFR* apRef) {
  if (apRef) {
    EnterCriticalSection(&Script_ScriptRefListCrit);
    {
      ObjectList &head = Script_ReferencesToEnable;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == apRef) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    {
      ObjectList &head = Script_ReferencesToDisable;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == apRef) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    {
      ObjectList &head = Script_ReferencesToFadeDisable;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == apRef) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    {
      ObjectList &head = Script_ReferencesToDelete;
      if (head.next || head.object) {
        ObjectList *current = &head;
        ObjectList *previous = &head;
        do {
          if (current->object == apRef) {
            if (current == &head) {
              ObjectList *second = head.next;
              if (second) {
                head.next = second->next;
                head.object = second->object;
                second->next = 0;
                delete second;
              } else
                head.object = 0;
            } else {
              previous->next = current->next;
              current->next = 0;
              delete current;
            }
            break;
          }
          previous = current;
          current = current->next;
        } while (current);
      }
    }
    LeaveCriticalSection(&Script_ScriptRefListCrit);
  }
}
}   // namespace ns_Script_RemoveDelayedScriptActionReference

// @f4 0x1404e4d40  shared/tesforms/gameplay/TESScript.cpp:909
namespace ns_Script_RunDelayedScriptActionsOnReferences {
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CriticalSection *);
extern CriticalSection Script_ScriptRefListCrit;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);

struct SceneState;
struct SceneTable {
  void (*base[6])();
  SceneState *(*getRoot)(SceneState *);
};
struct SceneState {
  SceneTable *methods;
  char objectState[0x100];
  unsigned flags;
  char fadeState[0x94];
  float fade;
  bool testFlag(unsigned bit) const {
    __int64 const &word = flags;
    return (word & (static_cast<size_t>(1) << bit)) != 0;
  }
};
struct TESObjectREFR;
struct ReferenceTable {
  void (*base[140])();
  SceneState *(*get3D)(TESObjectREFR *);
  void (*more[35])();
  void (*disable)(TESObjectREFR *);
};
struct TESObjectREFR {
  ReferenceTable *methods;
};
void TESObjectREFR_Enable(TESObjectREFR *, bool);
unsigned *TESObjectREFR_GetHandle(TESObjectREFR *, unsigned *);
void DeferredDeleter_Add_BSPointerHandle(const unsigned *);
extern bool BSFadeNode_bFadeEnabled;

typedef BSSimpleList<TESObjectREFR *> ReferenceList;
extern ReferenceList Script_ReferencesToEnable, Script_ReferencesToDisable, Script_ReferencesToFadeDisable, Script_ReferencesToDelete;
void BSSimpleList_TESObjectREFR_RemoveAll(ReferenceList *, void *, void *);

static inline void releaseNode(ReferenceList *node) {
  node->m_pkNext = 0;
  BSSimpleList_TESObjectREFR_RemoveAll(node, 0, 0);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(node, false);
}
static inline void popFront(ReferenceList &head) {
  ReferenceList *second = head.m_pkNext;
  if (second) {
    head.m_pkNext = second->m_pkNext;
    head.m_item = second->m_item;
    releaseNode(second);
  } else {
    head.m_item = 0;
  }
}
static inline void removeReference(ReferenceList &head, TESObjectREFR *ref) {
  if (head.m_pkNext || head.m_item) {
    ReferenceList *node = &head;
    ReferenceList *previous = &head;
    do {
      if (node->m_item == ref) {
        if (node == &head) {
          ReferenceList *second = head.m_pkNext;
          if (second) {
            head.m_pkNext = second->m_pkNext;
            head.m_item = second->m_item;
            releaseNode(second);
          } else {
            head.m_item = 0;
          }
        } else {
          previous->m_pkNext = node->m_pkNext;
          releaseNode(node);
        }
        break;
      }
      previous = node;
      node = node->m_pkNext;
    } while (node);
  }
}
struct Script {
  static void RunDelayedScriptActionsOnReferences();
};
// src: PC_PDB_2019 0x1404e4d40
void Script::RunDelayedScriptActionsOnReferences() {
  EnterCriticalSection(&Script_ScriptRefListCrit);
  while (Script_ReferencesToEnable.m_pkNext || Script_ReferencesToEnable.m_item) {
    TESObjectREFR *ref = Script_ReferencesToEnable.m_item;
    popFront(Script_ReferencesToEnable);
    TESObjectREFR_Enable(ref, true);
  }
  while (Script_ReferencesToDisable.m_pkNext || Script_ReferencesToDisable.m_item) {
    TESObjectREFR *ref = Script_ReferencesToDisable.m_item;
    popFront(Script_ReferencesToDisable);
    ref->methods->disable(ref);
  }
  for (ReferenceList *node = &Script_ReferencesToFadeDisable; node;) {
    ReferenceList *next = node->m_pkNext;
    if (!next && !node->m_item)
      break;
    TESObjectREFR *ref = node->m_item;
    SceneState *scene = ref->methods->get3D(ref);
    if (!scene || !scene->testFlag(14) ||
        !(scene = scene->methods->getRoot(scene)) ||
        (!scene->testFlag(15) && BSFadeNode_bFadeEnabled && scene->fade <= 0.0f)) {
      ref->methods->disable(ref);
      removeReference(Script_ReferencesToFadeDisable, ref);
      next = node != &Script_ReferencesToFadeDisable ? next : &Script_ReferencesToFadeDisable;
    }
    node = next;
  }
  while (Script_ReferencesToDelete.m_pkNext || Script_ReferencesToDelete.m_item) {
    TESObjectREFR *ref = Script_ReferencesToDelete.m_item;
    popFront(Script_ReferencesToDelete);
    unsigned handle;
    DeferredDeleter_Add_BSPointerHandle(TESObjectREFR_GetHandle(ref, &handle));
  }
  LeaveCriticalSection(&Script_ScriptRefListCrit);
}
}   // namespace ns_Script_RunDelayedScriptActionsOnReferences

// @f4 0x1404e5100  shared/tesforms/gameplay/TESScript.cpp:1942
namespace ns_Script_SetProcessScripts {
extern unsigned char bProcessScripts;
void Script_SetProcessScripts(bool abProcessScripts)
{
    bProcessScripts = abProcessScripts;
}
}   // namespace ns_Script_SetProcessScripts

// @f4 0x1404e5110  shared/tesforms/gameplay/TESScript.cpp:1949
namespace ns_Script_GetProcessScripts {
extern uint8_t bProcessScripts;

uint32_t Script_GetProcessScripts()
{
    return bProcessScripts;
}
}   // namespace ns_Script_GetProcessScripts

// @f4 0x1404e5120  shared/tesforms/gameplay/TESScript.cpp:1965
namespace ns_Script_ClearAllProfilerTimers {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI

// Clears the profiler timers of one script (a function of an unnamed namespace); 0 stops the walk.  src: modding
// community (Buffout 4 PDB)
int32_t ClearProfilerTimersFunctor(TESForm* script);

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x278];  // src: reasoned (the scripts start at +0x278)
    PointerArray<TESForm> scripts;
};

// The data handler.  src: reasoned
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// A console script.  src: RTTI
class Script {
public:
    // Script::ClearAllProfilerTimers  // src: modding community (Buffout 4 PDB)
    static void ClearAllProfilerTimers();
};

// Clears the profiler timers of every script.
void Script::ClearAllProfilerTimers()
{
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler) {
        for (TESForm* script : BSTSingletonSDMBase_pinstanceS_TESDataHandler->scripts) {
            if (script && !ClearProfilerTimersFunctor(script)) {
                break;
            }
        }
    }
}
}   // namespace ns_Script_ClearAllProfilerTimers

// @f4 0x1404e5190  shared/tesforms/gameplay/TESScript.cpp:3210
namespace ns_Script_ClearOptimizations {
extern __declspec(thread) uint64_t Script_pLastRefSearchScript;
extern __declspec(thread) uint64_t Script_pLastScriptLocals;
extern __declspec(thread) uint32_t Script_iLastRefSearchIndex;
extern __declspec(thread) uint64_t Script_pLastRefObject;

void Script_ClearOptimizations()
{
    Script_pLastRefSearchScript = static_cast<uint64_t>(0);
    Script_pLastScriptLocals = static_cast<uint64_t>(0);
    Script_iLastRefSearchIndex = 0xffffffffu;
    Script_pLastRefObject = static_cast<uint64_t>(0);
}
}   // namespace ns_Script_ClearOptimizations

// @f4 0x1404e51e0  shared/tesforms/gameplay/TESScript.cpp:3223
namespace ns_Script_ClearOptimizationsForVar {
extern __declspec(thread) uint64_t Script_pLastScriptLocals;
extern __declspec(thread) uint64_t Script_pLastRefObject;
extern __declspec(thread) uint64_t Script_pLastRefSearchScript;
extern __declspec(thread) uint32_t Script_iLastRefSearchIndex;

void Script_ClearOptimizationsForVar(uint64_t apVarData, uint64_t auiVarID)
{
    const uint64_t value261 = Script_pLastScriptLocals;
    if (!(value261 != apVarData)) {
        const uint64_t value371 = Script_pLastRefObject;
        if (!(value371 == 0)) {
            const uint32_t value461 = *reinterpret_cast<const uint32_t*>(value371 + 0x18);
            if (!(value461 != static_cast<uint32_t>(auiVarID))) {
                Script_pLastRefSearchScript = static_cast<uint64_t>(0);
                Script_pLastScriptLocals = static_cast<uint64_t>(0);
                Script_iLastRefSearchIndex = 0xffffffffu;
                Script_pLastRefObject = static_cast<uint64_t>(0);
            }
        }
    }
}
}   // namespace ns_Script_ClearOptimizationsForVar

// @f4 0x1404e5240  shared/tesforms/gameplay/TESScript.cpp:3237
namespace ns_Script_ClearLocalVariableRefObjects {
struct SCRIPT_REFERENCED_OBJECT {
    char field_00[0x10];
    uint64_t pForm;
    int32_t uiVariableID;
};

struct ListNode {
    SCRIPT_REFERENCED_OBJECT* entry;
    ListNode* next;
};

struct Script {
    char field_00[0x60];
    ListNode listRefObjects;
    void ClearLocalVariableRefObjects();
};

extern __declspec(thread) Script* Script_pLastRefSearchScript;

void Script::ClearLocalVariableRefObjects()
{
    if (Script_pLastRefSearchScript == this) {
        Script_pLastRefSearchScript = 0;
    }
    ListNode* node = &listRefObjects;
    while (node) {
        if (!node->next && !node->entry) {
            break;
        }
        SCRIPT_REFERENCED_OBJECT* entry = node->entry;
        if (entry && entry->uiVariableID) {
            entry->pForm = 0;
        }
        node = node->next;
    }
}
}   // namespace ns_Script_ClearLocalVariableRefObjects

// @f4 0x1404e52a0  shared/tesforms/gameplay/TESScript.cpp:728
namespace ns_Script_ClearAllReferenceObjects {
// src: PC_PDB_2019 0x1404e52a0

struct SCRIPT_REFERENCED_OBJECT;

class Script
{
protected:
    void ClearAllReferenceObjects();

public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> m_referencedObjects;
};

struct SCRIPT_REFERENCED_OBJECT
{
    void* object;
};

extern "C"
{
    bool BSSimpleList_SCRIPT_REFERENCED_OBJECT_IsEmpty(BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* apList);
    void BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* apNode,
                       void* apCallback, void* apParam);
    void MemoryManager_Deallocate(char* apManager, void* apMemory, bool abUnknown);
    void MemoryManager_UpdateInitState(char* apManager, unsigned int* apInitState);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern __declspec(thread) Script* Script_pLastRefSearchScript;
}

inline void FreeMemory(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apMemory, false);
}

void Script::ClearAllReferenceObjects()
{
    if (Script_pLastRefSearchScript == this)
        Script_pLastRefSearchScript = 0;

    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pList = &m_referencedObjects;
    while (pList && !BSSimpleList_SCRIPT_REFERENCED_OBJECT_IsEmpty(pList))
    {
        SCRIPT_REFERENCED_OBJECT* pRef = pList->m_item;
        if (pRef)
        {
            void* pObject = pRef->object;
            if (pObject)
            {
                FreeMemory(pObject);
                pRef->object = 0;
            }
            FreeMemory(pRef);
        }

        BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pNext = pList->m_pkNext;
        if (pNext)
        {
            pList->m_pkNext = pNext->m_pkNext;
            pList->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(pNext, 0, 0);
            FreeMemory(pNext);
        }
        else
        {
            pList->m_item = 0;
        }
    }
}
}   // namespace ns_Script_ClearAllReferenceObjects

// @f4 0x1404e5520  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESScript_lambda_dc9725cb_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1404e5550  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESScript_lambda_dc9725cb_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1404e55b0  shared/tesforms/gameplay/TESScript.cpp:1956
namespace ns_ClearProfilerTimersFunctor {
struct Object
{
	char pad00[0x48];
	unsigned int u48;
};


int ClearProfilerTimersFunctor(Object* apForm)
{
	apForm->u48 = 0;
	return BSContainer::Continue;
}
}   // namespace ns_ClearProfilerTimersFunctor

// @f4 0x1404e55d0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESScript_lambda_7d0d8eff_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1404e55e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScript_lambda_7d0d8eff_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScript_lambda_7d0d8eff_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESScript_lambda_7d0d8eff_operator_call

// @f4 0x1404e5660  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScript_lambda_2ada5622_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScript_lambda_2ada5622_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESScript_lambda_2ada5622_operator_call

// @f4 0x1404e56e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESScript_lambda_747b1c41_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESScript_lambda_747b1c41_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESScript_lambda_747b1c41_operator_call

// @f4 0x1404e5770  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScript_lambda_c5996049_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESScript_lambda_c5996049_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESScript_lambda_c5996049_operator_call

// @f4 0x1404e5790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScript_lambda_c5996049_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESScript_lambda_c5996049_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESScript_lambda_c5996049_helper_func_cdecl

// @f4 0x1404e57e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScript_lambda_569fe8d0_operator_call {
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

bool TESScript_lambda_569fe8d0_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScript_lambda_569fe8d0_operator_call

// @f4 0x1404e5830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScript_lambda_569fe8d0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScript_lambda_569fe8d0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESScript_lambda_569fe8d0_helper_func_cdecl

// @f4 0x1404e58d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScript_lambda_18903b99_operator_call {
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

bool TESScript_lambda_18903b99_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESScript_lambda_18903b99_operator_call

// @f4 0x1404e5920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESScript_lambda_18903b99_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESScript_lambda_18903b99_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESScript_lambda_18903b99_helper_func_cdecl

// @f4 0x1404e5980  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_BSContainer_ForEachResult_cdecl_TESForm {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};


// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<BSContainer::ForEachResult_(TESForm*)>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType_BSContainer_ForEachResult_cdecl_TESForm(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType_BSContainer_ForEachResult_cdecl_TESForm<BSContainer::ForEachResult(TESForm*)>(ENUM_FORM_ID type, BSContainer::ForEachResult (&functor)(TESForm*))
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_BSContainer_ForEachResult_cdecl_TESForm

// @f4 0x1404e5ab0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_Script_22_ctor {
class Script;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<Script, 22>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(22, this);
}
}   // namespace ns_ConcreteFormFactory_Script_22_ctor

// @f4 0x1404e5b40  shared/tesforms/gameplay/TESScriptShared.h:1951
namespace ns_SCRIPT_REFERENCED_OBJECT_ctor {
// A heap string with 16-bit length and capacity.
struct BSString {
    void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* text, size_t maxLength);

    const char* c_str() const { return data ? data : ""; }

    char* data;
    uint16_t length;
    uint16_t capacity;
};

// A named entry: the name string, a pointer and a 32-bit value.
class TESForm;
struct SCRIPT_REFERENCED_OBJECT {
    BSString name;
    TESForm* pForm;
    uint32_t uiVariableID;

    SCRIPT_REFERENCED_OBJECT* SCRIPT_REFERENCED_OBJECT_ctor(const SCRIPT_REFERENCED_OBJECT& other);
};

// Copies another entry: an empty name set to the other's text, then the remaining fields.
SCRIPT_REFERENCED_OBJECT* SCRIPT_REFERENCED_OBJECT::SCRIPT_REFERENCED_OBJECT_ctor(const SCRIPT_REFERENCED_OBJECT& apCopy)
{
    name.data = 0;
    name.length = 0;
    name.capacity = 0;
    name.BSStringT_char_1_DynamicMemoryManagementPol_Set(apCopy.name.c_str(), 0);
    pForm = apCopy.pForm;
    uiVariableID = apCopy.uiVariableID;
    return this;
}
}   // namespace ns_SCRIPT_REFERENCED_OBJECT_ctor

// @f4 0x1404e5bb0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_ACTION_OBJECT_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_ACTION_OBJECT_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_ACTION_OBJECT_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_ACTION_OBJECT_dtor

// @f4 0x1404e5c50  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_SCRIPT_LOCAL_dtor {
// BSSimpleList_SCRIPT_LOCAL_dtor: clears a singly linked list, unlinking and freeing every node after the head
// to the pool, then empties the head item.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct SimpleListNode
{
    void BSSimpleList_SCRIPT_LOCAL_dtor();

    void* item;
    SimpleListNode* next;
};

void SimpleListNode::BSSimpleList_SCRIPT_LOCAL_dtor()
{
    while (next) {
        SimpleListNode* following = next->next;
        next->next = 0;
        SimpleListNode* node = next;
        if (node) {
            node->BSSimpleList_SCRIPT_LOCAL_dtor();
            if (MemoryManager_Instance_uiinitFence.state != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        next = following;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_SCRIPT_LOCAL_dtor

// @f4 0x1404e5cf0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor

// @f4 0x1404e5d90  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_ScriptVariable_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_ScriptVariable_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_ScriptVariable_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_ScriptVariable_dtor

// @f4 0x1404e5e30  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_Script_22_dtor {
class Script;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<Script, 22>::~ConcreteFormFactory()
{
    UnregisterFormFactory(22);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_Script_22_dtor

// @f4 0x1404e5e90
namespace ns_SCRIPT_REFERENCED_OBJECT_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void SCRIPT_REFERENCED_OBJECT_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_SCRIPT_REFERENCED_OBJECT_dtor

// @f4 0x1404e5ef0
namespace ns_ScriptVariable_dtor {
struct ScriptVariable
{
    uint8_t unknown000[0x10];
    void* cName_pString;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* counter);

void ScriptVariable_dtor(ScriptVariable* object)
{
    void* allocation = object->cName_pString;
    if (allocation != NULL)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(allocation, false);
        object->cName_pString = NULL;
    }
}
}   // namespace ns_ScriptVariable_dtor

// @f4 0x1404e5f50  bscore/bsstring.h:543
namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_operator_assign_TESScript {
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern unsigned char str_empty[];

uint64_t BSStringT_char_1_DynamicMemoryManagementPol_operator_assign(uint64_t self, uint64_t arString)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arString);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(str_empty), 0);
    return self;
}
}   // namespace ns_BSStringT_char_1_DynamicMemoryManagementPol_operator_assign_TESScript

// @f4 0x1404e5f80
namespace ns_BSSimpleList_ACTION_OBJECT_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSSimpleList_ACTION_OBJECT_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSSimpleList_ACTION_OBJECT_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSSimpleList_ACTION_OBJECT_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSSimpleList_ACTION_OBJECT_scalar_deleting_dtor

// @f4 0x1404e5fe0
namespace ns_BSSimpleList_SCRIPT_LOCAL_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSSimpleList_SCRIPT_LOCAL_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSSimpleList_SCRIPT_LOCAL_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSSimpleList_SCRIPT_LOCAL_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSSimpleList_SCRIPT_LOCAL_scalar_deleting_dtor

// @f4 0x1404e6040
namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_scalar_deleting_dtor {
struct MemoryManager;
struct ConditionList;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(ConditionList* object, void (*cleanup)(void*, void*), void* context);

ConditionList* BSSimpleList_SCRIPT_REFERENCED_OBJECT_scalar_deleting_dtor(ConditionList* object, uint32_t deletionFlags)
{
    BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(object, nullptr, nullptr);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_scalar_deleting_dtor

// @f4 0x1404e60a0
namespace ns_BSSimpleList_ScriptVariable_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_ScriptVariable_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_ScriptVariable_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_ScriptVariable_scalar_deleting_dtor(int flags)
{
    BSSimpleList_ScriptVariable_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_ScriptVariable_scalar_deleting_dtor

// @f4 0x1404e6100
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_Script_22_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class Script;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<Script, 22>* ConcreteFormFactory_Script_22_scalar_deleting_dtor(ConcreteFormFactory<Script, 22>* object, unsigned int flags)
{
    object->ConcreteFormFactory<Script, 22>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_Script_22_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e6170
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_Script_22_66_9_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class Script;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<Script, 22>* ConcreteObjectFormFactory_Script_22_66_9_scalar_deleting_dtor(ConcreteFormFactory<Script, 22>* object, unsigned int flags)
{
    object->ConcreteFormFactory<Script, 22>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_Script_22_66_9_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e61e0
namespace ns_SCRIPT_REFERENCED_OBJECT_scalar_deleting_dtor {
struct SCRIPT_REFERENCED_OBJECT;

struct SCRIPT_REFERENCED_OBJECT
{
    void* cEditorID_pString; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

SCRIPT_REFERENCED_OBJECT* SCRIPT_REFERENCED_OBJECT_scalar_deleting_dtor(SCRIPT_REFERENCED_OBJECT* apArg1, int apArg2)
{
    void* value3 = apArg1->cEditorID_pString;
    if (apArg1->cEditorID_pString != 0)
    {
        void* value2 = apArg1->cEditorID_pString;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value = apArg1->cEditorID_pString;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value2 = value;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
        apArg1->cEditorID_pString = 0;
        value3 = value2;
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_SCRIPT_REFERENCED_OBJECT_scalar_deleting_dtor

// @f4 0x1404e6280
namespace ns_Script_scalar_deleting_dtor {
extern const void* Script_vftable[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void Script_ClearData(void* script);
extern void BSSimpleList_ScriptVariable_dtor(void* member);
extern void BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor(void* member);
extern void TESForm_dtor(void* script);
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void MemoryManager_Deallocate(void* allocator, void* memory, bool aligned);

// src: RTTI Script; reasoned deleting-destructor name.
void* DestroyScriptAndOptionallyFree(void* script, unsigned int flags)
{
    *static_cast<const void**>(script) = Script_vftable;
    Script_ClearData(script);
    BSSimpleList_ScriptVariable_dtor(static_cast<char*>(script) + 0x70);
    BSSimpleList_SCRIPT_REFERENCED_OBJECT_dtor(static_cast<char*>(script) + 0x60);
    TESForm_dtor(script);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, script, false);
    }
    return script;
}
}   // namespace ns_Script_scalar_deleting_dtor

// @f4 0x1404e6300
namespace ns_ScriptVariable_scalar_deleting_dtor {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool alignedBlock);

struct ScriptVariable {
    uint64_t unk00;
    uint64_t unk08;
    void* cName_pString;

    ScriptVariable* ScriptVariable_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: frees the owned buffer, then the object itself when bit 0 of flags is set.
ScriptVariable* ScriptVariable::ScriptVariable_scalar_deleting_dtor(uint32_t flags)
{
    void* memory = cName_pString;
    if (memory) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
        cName_pString = 0;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ScriptVariable_scalar_deleting_dtor

// @f4 0x1404e63a0  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_ACTION_OBJECT_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_ACTION_OBJECT_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_ACTION_OBJECT_AddHead

// @f4 0x1404e6440  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_ACTION_OBJECT_AddTail {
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

    void BSSimpleList_ACTION_OBJECT_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_ACTION_OBJECT_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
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
}   // namespace ns_BSSimpleList_ACTION_OBJECT_AddTail

// @f4 0x1404e6510  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_SCRIPT_LOCAL_AddTail {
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

    void BSSimpleList_SCRIPT_LOCAL_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_SCRIPT_LOCAL_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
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
}   // namespace ns_BSSimpleList_SCRIPT_LOCAL_AddTail

// @f4 0x1404e65e0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_AddTail {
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

    void BSSimpleList_SCRIPT_REFERENCED_OBJECT_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_SCRIPT_REFERENCED_OBJECT_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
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
}   // namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_AddTail

// @f4 0x1404e66b0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_ScriptVariable_AddTail {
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

    void BSSimpleList_ScriptVariable_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_ScriptVariable_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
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
}   // namespace ns_BSSimpleList_ScriptVariable_AddTail

// @f4 0x1404e6790  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_Script_22_Create {
class MemoryManager;
class Script;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern Script* Script_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<Script, static_cast<ENUM_FORM_ID>(22)> {
public:
    virtual ~ConcreteFormFactory();
    virtual Script* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
Script* ConcreteFormFactory<Script, static_cast<ENUM_FORM_ID>(22)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x80;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return Script_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_Script_22_Create

// @f4 0x1404e6810  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_Script_22_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: Script factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetScriptFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x16);
}
}   // namespace ns_ConcreteFormFactory_Script_22_GetFormID

// @f4 0x1404e6820  shared/formcomponents/TESForm.h:215
class ScriptFactory
{
public:
    virtual ~ScriptFactory();
    virtual const char* ConcreteFormFactory_Script_22_GetFormName() const;

private:
    const char* formName;
};

const char* ScriptFactory::ConcreteFormFactory_Script_22_GetFormName() const
{
    return formName;
}

// @f4 0x1404e6830  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_ACTION_OBJECT_GetItem(void* self) { return self; }

// @f4 0x1404e6840  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_SCRIPT_LOCAL_GetItem(void* self) { return self; }

// @f4 0x1404e6850  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_SCRIPT_REFERENCED_OBJECT_GetItem(void* self) { return self; }

// @f4 0x1404e6860  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_ScriptVariable_GetItem(void* self) { return self; }

// @f4 0x1404e6870  shared/tesforms/gameplay/TESScript.h:138
namespace ns_ScriptLocals_GetLocalList_TESScript {
struct ScriptLocals {
    uint64_t m_pMasterScript;
    uint64_t unk08;
    uint64_t m_pActionList;
    void* m_pLocalList;
    void* GetLocalList();
};

void* ScriptLocals::GetLocalList() {
    return m_pLocalList;
}
}   // namespace ns_ScriptLocals_GetLocalList_TESScript

// @f4 0x1404e6880  shared/tesforms/gameplay/TESScript.h:139
namespace ns_ScriptLocals_GetLocalList_TESScript_2 {
struct ScriptLocals {
    uint64_t m_pMasterScript;
    uint64_t unk08;
    uint64_t m_pActionList;
    void* m_pLocalList;
    void* GetLocalList();
};

void* ScriptLocals::GetLocalList() {
    return m_pLocalList;
}
}   // namespace ns_ScriptLocals_GetLocalList_TESScript_2

// @f4 0x1404e6890  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_ACTION_OBJECT_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_ACTION_OBJECT_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_ACTION_OBJECT_GetNext

// @f4 0x1404e68a0  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_SCRIPT_LOCAL_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_SCRIPT_LOCAL_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_SCRIPT_LOCAL_GetNext

// @f4 0x1404e68b0  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_SCRIPT_REFERENCED_OBJECT_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_GetNext

// @f4 0x1404e68c0  bscore/BSSimpleList.inl:86
namespace ns_BSSimpleList_ScriptVariable_GetNext {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSSimpleList_ScriptVariable_GetNext(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSSimpleList_ScriptVariable_GetNext

// @f4 0x1404e68d0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_Script_22_66_9_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: Script factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetScriptFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace ns_ConcreteObjectFormFactory_Script_22_66_9_GetObjectCategory

// @f4 0x1404e68e0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_Script_22_66_9_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_Script_22_66_9_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_Script_22_66_9_GetObjectName

// @f4 0x1404e68f0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_Script_22_66_9_GetObjectType {
class Script;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<Script, 22, 66, 9> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<Script, 22, 66, 9>::GetObjectType() const
{
    return OBJECT_SCRIPT;
}
}   // namespace ns_ConcreteObjectFormFactory_Script_22_66_9_GetObjectType

// @f4 0x1404e6900  shared/tesforms/gameplay/TESScript.h:261
namespace ns_Script_GetReferencedObjectList {
struct Script {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_text;
    uint64_t m_data;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t pParentQuest;
    uint8_t unk60;
    void* GetReferencedObjectList();
};

void* Script::GetReferencedObjectList() {
    return &unk60;
}
}   // namespace ns_Script_GetReferencedObjectList

// @f4 0x1404e6910  shared/tesforms/gameplay/TESScriptCompiler.h:146
namespace ns_ScriptCompileData_GetReferencedObjectList {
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
    uint64_t listVariables_m_item;
    uint64_t listVariables_m_pkNext;
    uint8_t unk60;
    void* GetReferencedObjectList();
};

void* ScriptCompileData::GetReferencedObjectList() {
    return &unk60;
}
}   // namespace ns_ScriptCompileData_GetReferencedObjectList

// @f4 0x1404e6920  shared/tesforms/character/TESQuest.h:378
namespace ns_TESQuest_GetScriptProcessingDelay {
// TESQuest_GetScriptProcessingDelay: returns the float at +0xF0.
// src: reasoned (name unknown)
struct TESQuest {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t strFullName;  // 30
    uint64_t InstanceDataA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t FileOffsetA_pBuffer;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pAliasesA_pBuffer;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t pAliasedLocMap_pTerminator;  // A0
    uint64_t unkA8;  // A8
    uint64_t pAliasedLocMap_pTable;  // B0
    uint64_t hAliasedHandlesA_pBuffer;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t AliasAccessLock;  // D0
    uint64_t pNonDormantLocation;  // D8
    uint64_t pQuestCompleteXPGlobal;  // E0
    uint64_t cSWFFile;  // E8
    float    data_fQuestDelayTime;  // F0

    float TESQuest_GetScriptProcessingDelay();
};

float TESQuest::TESQuest_GetScriptProcessingDelay()
{
    return data_fQuestDelayTime;
}
}   // namespace ns_TESQuest_GetScriptProcessingDelay

// @f4 0x1404e6930  shared/tesforms/gameplay/TESScript.h:202
namespace ns_Script_GetText {
struct Script {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* m_text;
    void* GetText();
};

void* Script::GetText() {
    return m_text;
}
}   // namespace ns_Script_GetText

// @f4 0x1404e6940  shared/tesforms/gameplay/TESScript.h:254
namespace ns_Script_GetVariableList_TESScript {
struct Script {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_text;
    uint64_t m_data;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t pParentQuest;
    uint64_t listRefObjects_m_item;
    uint64_t listRefObjects_m_pkNext;
    uint8_t unk70;
    void* GetVariableList();
};

void* Script::GetVariableList() {
    return &unk70;
}
}   // namespace ns_Script_GetVariableList_TESScript

// @f4 0x1404e6950  shared/tesforms/gameplay/TESScript.h:255
namespace ns_Script_GetVariableList_TESScript_2 {
struct Script {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_text;
    uint64_t m_data;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t pParentQuest;
    uint64_t listRefObjects_m_item;
    uint64_t listRefObjects_m_pkNext;
    uint8_t unk70;
    void* GetVariableList();
};

void* Script::GetVariableList() {
    return &unk70;
}
}   // namespace ns_Script_GetVariableList_TESScript_2

// @f4 0x1404e6960  shared/tesforms/gameplay/TESScriptCompiler.h:150
namespace ns_ScriptCompileData_GetVariableList {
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
    uint8_t unk50;
    void* GetVariableList();
};

void* ScriptCompileData::GetVariableList() {
    return &unk50;
}
}   // namespace ns_ScriptCompileData_GetVariableList

// @f4 0x1404e6970  bscore/BSSimpleList.inl:46
namespace ns_BSSimpleList_ACTION_OBJECT_IsEmpty {
class StandInClass {
public:
    bool BSSimpleList_ACTION_OBJECT_IsEmpty();
    void* ptr1;
    void* ptr2;
};

bool StandInClass::BSSimpleList_ACTION_OBJECT_IsEmpty()
{
    return ptr2 == nullptr && ptr1 == nullptr;
}
}   // namespace ns_BSSimpleList_ACTION_OBJECT_IsEmpty

// @f4 0x1404e6990  bscore/BSSimpleList.inl:46
namespace ns_BSSimpleList_SCRIPT_LOCAL_IsEmpty {
class StandInClass {
public:
    bool IsEmpty();
    void* ptr1;
    void* ptr2;
};

bool StandInClass::IsEmpty()
{
    return ptr2 == nullptr && ptr1 == nullptr;
}
}   // namespace ns_BSSimpleList_SCRIPT_LOCAL_IsEmpty

// @f4 0x1404e69b0  bscore/BSSimpleList.inl:46
namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_IsEmpty {
class StandInClass {
public:
    bool BSSimpleList_SCRIPT_REFERENCED_OBJECT_IsEmpty();
    void* ptr1;
    void* ptr2;
};

bool StandInClass::BSSimpleList_SCRIPT_REFERENCED_OBJECT_IsEmpty()
{
    return ptr2 == nullptr && ptr1 == nullptr;
}
}   // namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_IsEmpty

// @f4 0x1404e69d0  bscore/BSSimpleList.inl:46
namespace ns_BSSimpleList_ScriptVariable_IsEmpty {
struct Pair {
    void* first;
    void* second;
};

// True when both pointers are empty.
bool BSSimpleList_ScriptVariable_IsEmpty(Pair* pair)
{
    return pair->second == nullptr && pair->first == nullptr;
}
}   // namespace ns_BSSimpleList_ScriptVariable_IsEmpty

// @f4 0x1404e69f0  bscore/BSSimpleList.inl:218
namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_ItemsInList {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int BSSimpleList_SCRIPT_REFERENCED_OBJECT_ItemsInList(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_ItemsInList

// @f4 0x1404e6a10  bscore/BSSimpleList.inl:218
namespace ns_BSSimpleList_ScriptVariable_ItemsInList {
struct ListEntry {
    void* data;
    ListEntry* next;
};

int BSSimpleList_ScriptVariable_ItemsInList(ListEntry* entry)
{
    int count = 0;
    while (entry != nullptr)
    {
        if (entry->data != nullptr)
        {
            count++;
        }
        entry = entry->next;
    }
    return count;
}
}   // namespace ns_BSSimpleList_ScriptVariable_ItemsInList

// @f4 0x1404e6a30  bscore/BSCriticalSection.h:59
extern void (*imp_LeaveCriticalSection)(void);

void BSCriticalSection_Leave(void)
{
    imp_LeaveCriticalSection();
    return;
}

// @f4 0x1404e6a40  shared/tesforms/gameplay/TESScript.h:247
namespace ns_Script_QParentQuest {
class TESQuest;
struct Script {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_text;
    uint64_t m_data;
    uint64_t unk48;
    uint64_t unk50;
    TESQuest* pParentQuest;
    TESQuest* QParentQuest();
};

TESQuest* Script::QParentQuest() {
    return pParentQuest;
}
}   // namespace ns_Script_QParentQuest

// @f4 0x1404e6a50  shared/tesforms/character/TESQuest.h:775
struct Obj {
    char m_pad_0x0[0x2c8];
    void* m_value;
};

void* TESQuest_QStartingEventData(Obj* self) { return self->m_value; }

// @f4 0x1404e6a60  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_SCRIPT_REFERENCED_OBJECT_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(node, apArg);
        else
        {
            BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_Remove

// @f4 0x1404e6b90  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_ACTION_OBJECT_RemoveAll {

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_ACTION_OBJECT_scalar_deleting_dtor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_ACTION_OBJECT_RemoveAll(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (apDeallocateFn != NULL)
            apDeallocateFn(list->head, apArg);
        else if (list->head != NULL)
            BSSimpleList_ACTION_OBJECT_scalar_deleting_dtor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace ns_BSSimpleList_ACTION_OBJECT_RemoveAll

// @f4 0x1404e6c20  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_SCRIPT_LOCAL_RemoveAll {

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_SCRIPT_LOCAL_scalar_deleting_dtor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_SCRIPT_LOCAL_RemoveAll(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (apDeallocateFn != NULL)
            apDeallocateFn(list->head, apArg);
        else if (list->head != NULL)
            BSSimpleList_SCRIPT_LOCAL_scalar_deleting_dtor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace ns_BSSimpleList_SCRIPT_LOCAL_RemoveAll

// @f4 0x1404e6cb0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct ListNode
{
    void* item;      // 00
    ListNode* next;  // 08

    void BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(void (*a_func)(ListNode*, void*), void* a_context);
};

void ListNode::BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(void (*apDeallocateFn)(ListNode*, void*), void* apArg)
{
    while (next) {
        ListNode* node = next;
        ListNode* following = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(next, apArg);
        } else if (ListNode* doomed = next) {
            doomed->BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(0, 0);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll

// @f4 0x1404e6d80  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_ScriptVariable_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

struct ListNode
{
    void* item;      // 00
    ListNode* next;  // 08

    void BSSimpleList_ScriptVariable_RemoveAll(void (*a_func)(ListNode*, void*), void* a_context);
};

void ListNode::BSSimpleList_ScriptVariable_RemoveAll(void (*apDeallocateFn)(ListNode*, void*), void* apArg)
{
    while (next) {
        ListNode* node = next;
        ListNode* following = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(next, apArg);
        } else if (ListNode* doomed = next) {
            doomed->BSSimpleList_ScriptVariable_RemoveAll(0, 0);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(doomed, false);
        }
        next = following;
    }
    item = 0;
}
}   // namespace ns_BSSimpleList_ScriptVariable_RemoveAll

// @f4 0x1404e6e50  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_ACTION_OBJECT_RemoveHead {
// BSSimpleList_ACTION_OBJECT_RemoveHead: removes the first item of a simple list whose head node is kept in place: the second node's item and
// link move into the head, and that node is handed to the given deleter (with its context) or, without one, destroyed
// (BSSimpleList_ACTION_OBJECT_dtor) and its memory returned to the heap. An empty list just clears the head's item. The list and its
// nodes are private stand-ins in own words; MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_ACTION_OBJECT_dtor(ListNode* node);   // the node's destructor

struct SimpleList
{
    void BSSimpleList_ACTION_OBJECT_RemoveHead(NodeDeleter deleter, void* context);

    ListNode head;
};

void SimpleList::BSSimpleList_ACTION_OBJECT_RemoveHead(NodeDeleter apDeallocateFn, void* apArg)
{
    ListNode* second = head.next;
    if (second)
    {
        head.next = second->next;
        head.item = second->item;
        second->next = 0;
        if (apDeallocateFn)
        {
            apDeallocateFn(second, apArg);
        }
        else
        {
            BSSimpleList_ACTION_OBJECT_dtor(second);
            GetMemoryManager().Deallocate(second, false);
        }
    }
    else
    {
        head.item = 0;
    }
}
}   // namespace ns_BSSimpleList_ACTION_OBJECT_RemoveHead

// @f4 0x1404e6ed0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_SCRIPT_LOCAL_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void BSSimpleList_SCRIPT_LOCAL_dtor(ListNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

typedef void (*ReleaseNode)(ListNode* node, void* context);

void BSSimpleList_SCRIPT_LOCAL_RemoveHead(ListNode* head, ReleaseNode apDeallocateFn, void* apArg)
{
    ListNode* next = head->next;
    if (next)
    {
        head->next = next->next;
        head->item = next->item;
        next->next = 0;
        if (apDeallocateFn)
        {
            return apDeallocateFn(next, apArg);
        }
        BSSimpleList_SCRIPT_LOCAL_dtor(next);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, next, false);
    }
    head->item = 0;
}
}   // namespace ns_BSSimpleList_SCRIPT_LOCAL_RemoveHead

// @f4 0x1404e6f50  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveHead {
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

void BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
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
            BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveAll(node, 0, 0);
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
}   // namespace ns_BSSimpleList_SCRIPT_REFERENCED_OBJECT_RemoveHead

// @f4 0x1404e6fe0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_ScriptVariable_RemoveHead {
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

void BSSimpleList_ScriptVariable_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_ScriptVariable_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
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
            BSSimpleList_ScriptVariable_RemoveAll(node, 0, 0);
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
}   // namespace ns_BSSimpleList_ScriptVariable_RemoveHead

// @f4 0x1404e7180  bscore/newoverloads.h:82
#pragma push_macro("LocalMemoryManager")
namespace ns_ourCalloc {
// addr: 0x1404e7180
// src: Fallout calloc wrapper ourCalloc (PC_PDB_2019 0x1404e7180)

extern "C" void* __cdecl memset(void* dst, int val, size_t count);

void* ourCalloc(unsigned __int64 aNum, unsigned __int64 aSize);

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
    friend void* ourCalloc(unsigned __int64 aNum, unsigned __int64 aSize);
protected:
    static void UpdateInitState(char* aManager, unsigned int* aState);
public:
    void* Allocate(unsigned __int64 aSize, unsigned int aAlignment, bool aAligned);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

void* ourCalloc(unsigned __int64 aNum, unsigned __int64 aSize)
{
    aSize *= aNum;
    if (MemoryManager_Instance_uiinitFence != 2)
        LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* p = MemoryManager_Instance_cbuffer.Allocate(aSize, 0, false);
    memset(p, 0, aSize);
    return p;
}
}   // namespace ns_ourCalloc
#pragma pop_macro("LocalMemoryManager")

// @f4 0x1429d14c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScript {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScript();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScript() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScript);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESScript

// @f4 0x1429d14f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESScript()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d1500  bscore/bstsingleton.h:138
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

// @f4 0x1429d1550  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScript {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScript();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScript()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScript);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScript

// @f4 0x1429d1560  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScript {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScript();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScript()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScript);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScript

// @f4 0x1429d1570  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScript {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScript();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScript()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScript);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScript

// @f4 0x1429d1580  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScript {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScript();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScript()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScript);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScript

// @f4 0x1429d1590  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScript {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScript();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScript()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScript);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScript

// @f4 0x1429d15a0  shared/tesforms/gameplay/TESScript.cpp:127
namespace ns_init_Script_ReferencesToDelete {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_Script_ReferencesToDelete();

void init_Script_ReferencesToDelete()
{
    atexit_atonexit(atexit_Script_ReferencesToDelete);
}
}   // namespace ns_init_Script_ReferencesToDelete

// @f4 0x1429d15b0  shared/tesforms/gameplay/TESScript.cpp:125
namespace ns_init_Script_ReferencesToDisable {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_Script_ReferencesToDisable();

void init_Script_ReferencesToDisable()
{
    atexit_atonexit(atexit_Script_ReferencesToDisable);
}
}   // namespace ns_init_Script_ReferencesToDisable

// @f4 0x1429d15c0  shared/tesforms/gameplay/TESScript.cpp:126
namespace ns_init_Script_ReferencesToEnable {
void atexit_Script_ReferencesToEnable();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Script_ReferencesToEnable()
{
    atexit_atonexit(atexit_Script_ReferencesToEnable);
}
}   // namespace ns_init_Script_ReferencesToEnable

// @f4 0x1429d15d0  shared/tesforms/gameplay/TESScript.cpp:128
namespace ns_init_Script_ReferencesToFadeDisable {
void atexit_Script_ReferencesToFadeDisable();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Script_ReferencesToFadeDisable()
{
    atexit_atonexit(atexit_Script_ReferencesToFadeDisable);
}
}   // namespace ns_init_Script_ReferencesToFadeDisable

// @f4 0x1429d15e0  shared/tesforms/gameplay/TESScript.cpp:124
namespace ns_init_Script_ScriptRefListCrit {
extern unsigned char Script_ScriptRefListCrit[];
extern unsigned char atexit_Script_ScriptRefListCrit[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_Script_ScriptRefListCrit()
{
    InitializeCriticalSection(&Script_ScriptRefListCrit);
    atexit_atonexit((void (*)())&atexit_Script_ScriptRefListCrit);
}
}   // namespace ns_init_Script_ScriptRefListCrit

// @f4 0x1429d1610  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESScript {
extern float DEG_1_TESScript;
extern float real_41700000;
extern float DEG_15_TESScript;

void init_DEG_15_TESScript()
{
	DEG_15_TESScript = real_41700000 * DEG_1_TESScript;
}
}   // namespace ns_init_DEG_15_TESScript

// @f4 0x1429d1630  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESScript {
extern float DEG_TO_RAD_TESScript;
extern float DEG_1_TESScript;

void init_DEG_1_TESScript()
{
    DEG_1_TESScript = DEG_TO_RAD_TESScript;
}
}   // namespace ns_init_DEG_1_TESScript

// @f4 0x1429d1650  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESScript[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESScript()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESScript, 0);
}

// @f4 0x1429d1660  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESScript {
extern float fHk2BSScaleSC_TESScript;
extern float fBS2HkScaleSC_TESScript;

float init_bhkConvert_fBS2HkScaleSC_TESScript()
{
    fBS2HkScaleSC_TESScript = 1.0f / fHk2BSScaleSC_TESScript;
    return 1.0f / fHk2BSScaleSC_TESScript;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESScript

// @f4 0x1429d1680  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScript {
extern float DEG_15_TESScript;
extern float fMaxAngleToConsiderForwardC_TESScript;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScript()
{
    fMaxAngleToConsiderForwardC_TESScript = DEG_15_TESScript;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESScript

// @f4 0x1429d1710  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESScript {
extern float DEG_1_TESScript;
extern float fSmallAngleS_TESScript;

void init_Movement_Constants_fSmallAngleS_TESScript()
{
    fSmallAngleS_TESScript = DEG_1_TESScript;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESScript

// @f4 0x1429d1730  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScript {
extern float DEG_1_TESScript;
extern float fSmallAngleSpeedS_TESScript;

void init_Movement_Constants_fSmallAngleSpeedS_TESScript()
{
    fSmallAngleSpeedS_TESScript = DEG_1_TESScript;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESScript

// @f4 0x1429d1750  shared/tesforms/gameplay/TESScript.cpp:119
namespace ns_init_sScriptFactory {
extern void* sScriptFactory;
extern void* ConcreteObjectFormFactory_Script_22_66_9_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sScriptFactory();
int atexit_atonexit(void (*apFunc)());

void init_sScriptFactory()
{
	IFormFactory_RegisterFormFactory(0x16, &sScriptFactory);
	sScriptFactory = ConcreteObjectFormFactory_Script_22_66_9_vftable;
	atexit_atonexit(atexit_sScriptFactory);
}
}   // namespace ns_init_sScriptFactory

// @f4 0x1429d1780  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESScript {
extern "C" float fBS2HkScaleSC_TESScript;
extern "C" float vBS2HkScaleSC_TESScript;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESScript;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESScript;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESScript()
{
    float v = fBS2HkScaleSC_TESScript;
    vBS2HkScaleSC_TESScript = v;
    vBS2HkScaleSC_m128_f32_1_TESScript = v;
    vBS2HkScaleSC_m128_f32_2_TESScript = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESScript

// @f4 0x1429d17b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScript {
extern "C" float fHk2BSScaleSC_TESScript;
extern "C" float vHk2BSScaleSC_TESScript;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESScript;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESScript;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESScript()
{
    float v = fHk2BSScaleSC_TESScript;
    vHk2BSScaleSC_TESScript = v;
    vHk2BSScaleSC_m128_f32_1_TESScript = v;
    vHk2BSScaleSC_m128_f32_2_TESScript = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESScript

// @f4 0x142b6c480
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142b6c4e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScript {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScript()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESScript

// @f4 0x142b6c4f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScript {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScript()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESScript

// @f4 0x142b6c500
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScript {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScript()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESScript

// @f4 0x142b6c510
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScript {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScript()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESScript

// @f4 0x142b6c520
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScript {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScript()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESScript

// @f4 0x142b6c530
namespace ns_atexit_Script_ReferencesToDelete {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Script_ReferencesToDelete;
void BSSimpleList_TESObjectREFR_dtor(void *object);

void atexit_Script_ReferencesToDelete() { BSSimpleList_TESObjectREFR_dtor(&Script_ReferencesToDelete); }
}   // namespace ns_atexit_Script_ReferencesToDelete

// @f4 0x142b6c540
namespace ns_atexit_Script_ReferencesToDisable {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Script_ReferencesToDisable;
void BSSimpleList_TESObjectREFR_dtor(void *object);

void atexit_Script_ReferencesToDisable() { BSSimpleList_TESObjectREFR_dtor(&Script_ReferencesToDisable); }
}   // namespace ns_atexit_Script_ReferencesToDisable

// @f4 0x142b6c550
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Script_ReferencesToEnable;
void BSSimpleList_TESObjectREFR_dtor(void *object);

void atexit_Script_ReferencesToEnable() { BSSimpleList_TESObjectREFR_dtor(&Script_ReferencesToEnable); }

// @f4 0x142b6c560
namespace ns_atexit_Script_ReferencesToFadeDisable {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Script_ReferencesToFadeDisable;
void BSSimpleList_TESObjectREFR_dtor(void *object);

void atexit_Script_ReferencesToFadeDisable() { BSSimpleList_TESObjectREFR_dtor(&Script_ReferencesToFadeDisable); }
}   // namespace ns_atexit_Script_ReferencesToFadeDisable

// @f4 0x142b6c570
namespace ns_atexit_Script_ScriptRefListCrit {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION Script_ScriptRefListCrit;

void atexit_Script_ScriptRefListCrit()
{
    DeleteCriticalSection(&Script_ScriptRefListCrit);
}
}   // namespace ns_atexit_Script_ScriptRefListCrit
