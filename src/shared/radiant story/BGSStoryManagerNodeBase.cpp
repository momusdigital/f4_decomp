// Functions of shared/radiant story/BGSStoryManagerNodeBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "shared/OwnerStandIn.h"
#include "TESForm.h"
#include "types/TESConditionItem.h"
#include "shared/TESCondition.h"

// @f4 0x1407f1d80  shared/radiant story/BGSStoryManagerNodeBase.cpp:31
namespace ns_BGSStoryManagerNodeBase_InitializeData {
// Sets a story manager node's data to its defaults: the form's own defaults, then no parent or previous sibling, no
// quest limit and no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



class BGSStoryManagerBranchNode;

// src: RTTI (BGSStoryManagerNodeBase)
class BGSStoryManagerNodeBase : public TESForm
{
public:
    void InitializeData();

    unsigned char unknown020[0x8];
    BGSStoryManagerBranchNode* parent;
    BGSStoryManagerNodeBase* prevSibling;
    uint32_t maxQuests;
    uint32_t flags;
};

void BGSStoryManagerNodeBase::InitializeData()
{
    TESForm::InitializeData();
    parent = 0;
    prevSibling = 0;
    maxQuests = 0;
    flags = 0;
}
}   // namespace ns_BGSStoryManagerNodeBase_InitializeData

// @f4 0x1407f1db0  shared/radiant story/BGSStoryManagerNodeBase.cpp:45
namespace ns_BGSStoryManagerNodeBase_ClearData {
// Clears a story manager node's data: the form's own data and its conditions, then, unless the data handler is
// clearing all data, detaches an initialized node from its parent branch.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESDataHandler;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;                  // TESDataHandler::singleton (src: CommonLibF4 TESDataHandler.h, id 711558)

class TESDataHandler
{
public:
    static TESDataHandler* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_TESDataHandler; }   // src: CommonLibF4 TESDataHandler.h

    unsigned char unknown000[0x100D];
    bool clearingData;                   // src: CommonLibF4 TESDataHandler.h
};

class TESForm
{
public:
    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    void ClearData();                // TESForm::ClearData

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
    unsigned char unknown014[0xC];
};


class BGSStoryManagerNodeBase;

class BGSStoryManagerBranchNode
{
public:
    void RemoveChild(BGSStoryManagerNodeBase* child, uint32_t option);
};

// src: RTTI (BGSStoryManagerNodeBase); fields after CommonLibF4 BGSStoryManagerTreeForm.h.
class BGSStoryManagerNodeBase : public TESForm
{
public:
    void BGSStoryManagerNodeBase_ClearData();

    unsigned char unknown020[0x8];
    BGSStoryManagerBranchNode* parent;
    unsigned char unknown030[0x10];
    TESCondition conditions;
};

void BGSStoryManagerNodeBase::BGSStoryManagerNodeBase_ClearData()
{
    TESForm::ClearData();
    conditions.ClearAllConditionItems();
    if (!TESDataHandler::GetSingleton()->clearingData && TestFlag(3) && parent)
        parent->RemoveChild(this, 0);
}
}   // namespace ns_BGSStoryManagerNodeBase_ClearData

// @f4 0x1407f20b0  shared/radiant story/BGSStoryManagerNodeBase.cpp:180
struct TESFile;
struct BGSStoryManagerBranchNode;

struct BGSStoryManagerNodeBase
{
    uint8_t pad0[0x10];
    uint32_t formFlags;
    uint8_t pad14[0x6];
    uint8_t formType;
    uint8_t pad1b[0xd];
    BGSStoryManagerBranchNode* pParent;
    BGSStoryManagerNodeBase* pPrevSibling;
    uint32_t iMaxQuests;
    uint32_t iFlags;
    uint8_t Conditions;

    void InitItemImpl();
};

struct BGSStoryManagerBranchNode
{
    uint8_t pad0[0x48];
    BSTArrayHeapAllocator ChildrenAlloc;
    BSTArrayBase ChildrenBase;
};

extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char BGSStoryManagerBranchNode_RTTI_Type_Descriptor[];
extern unsigned char BGSStoryManagerNodeBase_RTTI_Type_Descriptor[];

void TESCondition_InitItem(void*, BGSStoryManagerNodeBase*);
void TESForm_SetInitialized(void*, unsigned char);
extern "C" TESFile* TESForm_GetFile(void*, int);
void TESForm_AddCompileIndex(uint32_t&, TESFile*);
void* TESForm_GetFormByNumericID(uint32_t);
void TESForm_InitItem(void*);
void BGSStoryManagerBranchNode_AddChild(BGSStoryManagerBranchNode*, BGSStoryManagerNodeBase*, int, bool);
bool TESForm_IsDefaultForm(void*);

void BGSStoryManagerNodeBase::InitItemImpl()
{
    if (((uint8_t)(this->formFlags >> 3) & 1) == 0)
    {
        TESCondition_InitItem(&this->Conditions, this);
        TESForm_SetInitialized(this, 1);

        uint32_t iparentID = *(uint32_t*)&this->pParent;
        uint32_t isiblingID = *(uint32_t*)&this->pPrevSibling;

        if (iparentID != 0)
        {
            TESFile* file = TESForm_GetFile(this, -1);
            TESForm_AddCompileIndex(iparentID, file);
            void* form = TESForm_GetFormByNumericID(iparentID);
            this->pParent = (BGSStoryManagerBranchNode*)__RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor, BGSStoryManagerBranchNode_RTTI_Type_Descriptor, 0);
        }

        if (isiblingID != 0)
        {
            TESFile* file = TESForm_GetFile(this, -1);
            TESForm_AddCompileIndex(isiblingID, file);
            void* form = TESForm_GetFormByNumericID(isiblingID);
            this->pPrevSibling = (BGSStoryManagerNodeBase*)__RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor, BGSStoryManagerNodeBase_RTTI_Type_Descriptor, 0);
        }

        if (this->pParent != 0)
        {
            TESForm_InitItem(this->pParent);
        }

        if (this->pPrevSibling != 0)
        {
            TESForm_InitItem(this->pPrevSibling);
        }

        BGSStoryManagerBranchNode* parent = this->pParent;
        if (parent != 0)
        {
            if (this->formType != 0x76)
            {
                int idx = -1;
                uint32_t i = 0;
                do
                {
                    if (i >= parent->ChildrenBase.size)
                    {
                        break;
                    }
                    BGSStoryManagerNodeBase** items = (BGSStoryManagerNodeBase**)parent->ChildrenAlloc.data;
                    if (this->pPrevSibling == items[i])
                    {
                        idx = (int)(i + 1);
                    }
                    ++i;
                } while (idx == -1);

                if (idx == -1)
                {
                    BGSStoryManagerBranchNode_AddChild(parent, this, -1, false);
                }
                else
                {
                    BGSStoryManagerBranchNode_AddChild(parent, this, idx, false);
                }
            }
        }
        else if (iparentID == 0)
        {
            TESForm_IsDefaultForm(this);
        }
    }
}

// @f4 0x1407f2240  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryManagerNodeBase_lambda_4ddb3f53_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryManagerNodeBase_lambda_4ddb3f53_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryManagerNodeBase_lambda_4ddb3f53_operator_call

// @f4 0x1407f22d0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSStoryManagerNodeBase_lambda_922721bf_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1407f22f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryManagerNodeBase_lambda_922721bf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSStoryManagerNodeBase_lambda_922721bf_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryManagerNodeBase_lambda_922721bf_helper_func_cdecl
