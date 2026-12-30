// Functions of shared/tesforms/character/TESTopic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include <string.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/ArenaPage.h"
#include "shared/BlockPool.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NodeQueue.h"
#include "shared/ObjectArena.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerBlockPool.h"
#include "shared/PoolBlock.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/QueueNode.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/ValueChainNode.h"
#include "TESObjectREFR.h"
#include "CHUNK_ID.h"
#include "shared/TESCondition.h"
#include "fields/TESTopic.h"
#include "types/TESFullName.h"
#include "types/BGSKeyword.h"
#include "types/TESTopicInfo.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/TBO_InstanceData.h"
#include "types/FORM.h"
#include "types/FORM_GROUP.h"
#include "types/DIALOGUE_DATA.h"
#include "types/TESTopic.h"
#include "types/QueuedPromoteQuestTask.h"
#include "types/DialogueItem.h"
#include "types/BGSDialogueBranch.h"
#include "enums/BSContainer.h"
#include "enums/CHARISMA_CHALLENGE_SUCCESS.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"

// @f4 0x140618860  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTopic_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESTopic_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESTopic_lambda_3917b636_operator_call

// @f4 0x1406188b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTopic_lambda_4b841932_operator_call {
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

bool TESTopic_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESTopic_lambda_4b841932_operator_call

// @f4 0x140618920  bsmain/Setting.h:704
namespace ns_TESTopic_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESTopic_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_TESTopic_lambda_b4f61d57_operator_call

// @f4 0x140618980  bsmain/Setting.h:728
namespace ns_TESTopic_lambda_8070c6ed_operator_call {
// TESTopic_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESTopic_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESTopic_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESTopic_lambda_8070c6ed_operator_call

// @f4 0x1406191d0  shared/tesforms/character/TESTopic.cpp:732
namespace ns_TESTopic_InitItemImpl {
class TESFile;

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

class TESForm
{
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* GetFormByNumericID(uint32_t formID);
    // src: symbol map (TESForm::GetFile)
    TESFile* GetFile(int32_t index);
    // src: symbol map (TESForm::AddCompileIndex)
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    // src: symbol map (TESForm::SetInitialized)
    void SetInitialized(bool initialized);
    // src: symbol map (TESForm::InitItem)
    void InitItem();

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;       // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};


class TESTopic;

class TESQuest : public TESForm
{
public:
    // src: symbol map (TESQuest::AddTopic)
    void AddTopic(TESTopic* topic);
};

class BGSDialogueBranch : public TESForm
{
};


class TESTopicInfo : public TESForm
{
public:
    // src: symbol map (TESTopicInfo::SetInfoIndex)
    void TESTopicInfo_SetInfoIndex(uint16_t index);

    TESTopic* pParentTopic;     // 20
};

// src: PC_PDB_2019 (DIALOGUE_DATA)
struct DIALOGUE_DATA
{
    uint8_t cFlags;     // 00
    uint8_t eType;      // 01
    uint16_t eSubtype;  // 02
};

// src: reasoned name (the topic -> owner quest form ID table filled while the topics load)
struct TopicQuestMap
{
    struct Entry
    {
        TESTopic* key;      // 00
        uint32_t value;     // 08
        Entry* next;        // 10
    };

    Entry* Find(TESTopic* key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    bool GetAt(TESTopic* key, uint32_t& value) const
    {
        Entry* entry = Find(key);
        const bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;    // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;      // 18
    uint8_t pad20[0x28 - 0x20];
    Entry* m_entries;       // 28
};

extern TopicQuestMap OldFileFormIDMap;

class TESTopic : public TESForm, public TESFullName
{
public:
    // src: PC_PDB_2019 (TESTopic::InfoTree)
    struct InfoTree;

    virtual void InitItemImpl();

    // src: symbol map (TESTopic::Compact)
    void TESTopic_Compact(bool shrink);
    // src: symbol map (TESTopic::InitInfoTree)
    void InitInfoTree();

    DIALOGUE_DATA m_Data;                   // 30
    uint32_t m_uiPriorityAndJournalIndex;   // 34
    BGSDialogueBranch* pOwnerBranch;        // 38
    TESQuest* pOwnerQuest;                  // 40
    BGSKeyword* pSubtypeKeyword;            // 48
    TESTopicInfo** pTopicInfosA;            // 50
    InfoTree* pInfoTree;                    // 58
    uint32_t uiNumTopicInfos;               // 60
    uint32_t uiTopicInfoAllocSize;          // 64
    uint32_t uiFirstFileOffset;             // 68
    BSFixedString cFormEditorID;            // 70
};

// src: PC_PDB_2019 0x1406191d0
void TESTopic::InitItemImpl()
{
    if (IsInitialized())
        return;
    SetInitialized(true);
    TESTopic_Compact(true);
    for (uint16_t i = 0; i < uiNumTopicInfos; ++i) {
        if (pTopicInfosA[i])
            pTopicInfosA[i]->TESTopicInfo_SetInfoIndex(i);
    }
    uint32_t uiid;
    if (!pOwnerQuest) {
        uiid = 0;
        uint32_t questID = 0;
        if (OldFileFormIDMap.GetAt(this, questID) && questID) {
            pOwnerQuest = (TESQuest*)(uintptr_t)questID;
            uiid = (uint32_t)(uintptr_t)pOwnerQuest;
            if (uiid) {
                AddCompileIndex(uiid, GetFile(-1));
                pOwnerQuest = dynamic_cast<TESQuest*>(GetFormByNumericID(uiid));
            }
        }
    }
    if (pOwnerBranch) {
        uiid = (uint32_t)(uintptr_t)pOwnerBranch;
        AddCompileIndex(uiid, GetFile(-1));
        TESForm* form = GetFormByNumericID(uiid);
        if (form && form->m_formType == 0x77)
            pOwnerBranch = static_cast<BGSDialogueBranch*>(form);
        else
            pOwnerBranch = 0;
    }
    if (pOwnerQuest)
        pOwnerQuest->AddTopic(this);
    for (uint16_t i = 0; i < uiNumTopicInfos; ++i) {
        TESTopicInfo* info = pTopicInfosA[i];
        if (info) {
            info->pParentTopic = this;
            info->InitItem();
            info->TESTopicInfo_SetInfoIndex(i);
        }
    }
    InitInfoTree();
    uint32_t tempID = (uint32_t)(uintptr_t)pSubtypeKeyword;
    if (tempID) {
        AddCompileIndex(tempID, GetFile(-1));
        pSubtypeKeyword = dynamic_cast<BGSKeyword*>(GetFormByNumericID(tempID));
    }
    if (pSubtypeKeyword && m_Data.eSubtype != DST_PLAYERDIALOGUE_CUSTOM)
        pSubtypeKeyword = 0;
}
}   // namespace ns_TESTopic_InitItemImpl

// @f4 0x140619430  shared/tesforms/character/TESTopic.cpp:2125
namespace ns_TESTopic_SetAltered {
struct TESForm {
    virtual void v00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void v05(); virtual void v06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void v40(); virtual void SetDelete(bool);
};
struct TESTopic {
    void* vt; char pad[8]; unsigned int flags; char pad2[0x2c]; TESForm* owner;
    void TESForm_SetAltered(bool);
    void SetAltered(bool deleted);
};
void TESTopic::SetAltered(bool abVal) {
    unsigned int f = flags;
    if (!(static_cast<unsigned char>(f >> 14) & 1) && abVal && (static_cast<unsigned char>(f >> 3) & 1) && owner)
        owner->SetDelete(true);
    TESForm_SetAltered(abVal);
}
}   // namespace ns_TESTopic_SetAltered

// @f4 0x140619490  shared/tesforms/character/TESTopic.cpp:2147
namespace ns_TESTopic_BelongsInGroup {
// addr: 0x140619490
// src: public PC_PDB_2019 0x140619490 TESTopic::BelongsInGroup


struct TESTopic
{
    char pad00[0x40];
    TESForm* pOwnerQuest;
};

extern unsigned int formEnumString_2_iFormString;
extern unsigned int formEnumString_78_iFormString;

bool TESForm_FormIDMatchesWithoutIndex(const TESForm* apForm, unsigned int aiFormID);

bool TESTopic_BelongsInGroup(TESTopic* self, FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString_2_iFormString)
    {
        TESForm* quest = self->pOwnerQuest;
        if (quest)
        {
            if (abAllowParentGroups)
                result = quest->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!result)
            {
                if (apGroupFORM->iFormID == 10 && TESForm_FormIDMatchesWithoutIndex(quest, apGroupFORM->flags))
                    result = true;
                else if (apGroupFORM->iFormID == 0 && apGroupFORM->flags == formEnumString_78_iFormString)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_TESTopic_BelongsInGroup

// @f4 0x140619560  shared/tesforms/character/TESTopic.cpp:2215
namespace ns_TESTopic_CreateGroupData {
// Fills a group header for the form's quest when there is a header, a top-level quest group as the parent, and a quest: group type 10 labelled with the quest's form ID. Without that, only the header's record code is cleared.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// FORM after CommonLibF4 TESFile.h.
struct FORM
{
    uint32_t form;             // 00
    uint32_t length;           // 04
    uint32_t flags;            // 08
    uint32_t formID;           // 0C
    uint32_t versionControl;   // 10
    uint16_t formVersion;      // 14
    uint16_t vcVersion;        // 16
};

// FORM_GROUP (CommonLibF4 TESFile.h names the type only); its fields are named by their offset.
struct FORM_GROUP
{
    unsigned char unknown00[0x8];
    uint32_t GroupData_flags;   // 08
    uint32_t GroupData_iFormID;   // 0C
};

// One entry of the game's table of form types; the record code is named in our own words.
struct FormTypeEntry
{
    uint32_t recordCode;   // 00
    unsigned char unknown04[0x14];
};

extern FormTypeEntry formEnumString_0_iFormString[];   // the form type table

// src: RTTI (TESForm); formID after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0xC];
    uint32_t formID;   // 014
    unsigned char unknown018[0x8];
};

// src: RTTI (TESQuest)
class TESQuest : public TESForm
{
};

// src: RTTI (TESTopic); ownerQuest after CommonLibF4 TESForms.h
class TESTopic : public TESForm
{
public:
    void CreateGroupData(FORM* header, FORM_GROUP* group);   // CreateGroupData

    unsigned char unknown020[0x20];
    TESQuest* ownerQuest;   // 040
};

void TESTopic::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (apOutGroupFORM)
    {
        apOutGroupFORM->form = 0;
        if (apParentGroup)
        {
            TESQuest* owner = ownerQuest;
            if (owner && apParentGroup->GroupData_iFormID == 0 && apParentGroup->GroupData_flags == formEnumString_0_iFormString[0x50].recordCode)
            {
                apOutGroupFORM->form = formEnumString_0_iFormString[2].recordCode;
                apOutGroupFORM->formID = 10;
                apOutGroupFORM->flags = owner->formID;
                apOutGroupFORM->length = 0;
                apOutGroupFORM->versionControl = 0;
            }
        }
    }
}
}   // namespace ns_TESTopic_CreateGroupData

// @f4 0x1406195b0  shared/tesforms/character/TESTopic.cpp:524
extern char pTopicSubtypeData_0_uiUniqueID[];
struct Rec { int key; char rest[0x24]; };
int TESTopic_GetDialogueSubtypeFrom4CC(unsigned int key)
{
    const Rec* table = (const Rec*)pTopicSubtypeData_0_uiUniqueID;
    int found = 0x7d;
    unsigned int index = 0;
loop:
    if (index >= 0x7d) goto done;
    if (table[index].key == key) found = (int)index;
    ++index;
    if (found == 0x7d) goto loop;
done:
    return found;
}

// @f4 0x1406195e0  shared/tesforms/character/TESTopic.cpp:537
namespace ns_TESTopic_SetTopicPriority {
class TESTopic;
extern "C" float real_42c80000;
extern "C" float real_3f800000;

extern "C" void TESTopic_SetTopicPriority(TESTopic* self, float afPriority)
{
    uint32_t eax = 0;
    if (afPriority > real_42c80000) {
        eax = 0xFF;
    } else if (afPriority >= real_3f800000) {
        eax = static_cast<uint32_t>(static_cast<int64_t>(afPriority));
    }
    uint32_t* field = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x34);
    *field = (*field & 0xFFFFFF) | (eax << 24);
}
}   // namespace ns_TESTopic_SetTopicPriority

// @f4 0x140619620  shared/tesforms/character/TESTopic.cpp:518
struct TESTopic_IsNonMenuTopic_Info
{
    uint8_t flag;
    uint8_t unk01[0x27];
};

extern const TESTopic_IsNonMenuTopic_Info pTopicSubtypeData_0_bIsMenuTopic[]; // per-type flags (40-byte stride)

// Reasoned: whether the flag for this object's type (0x32) is clear.
struct TESTopic_IsNonMenuTopic_Object
{
    bool TESTopic_IsNonMenuTopic() const;

    uint8_t  unk00[0x32];
    uint16_t type; // 0x32
};

bool TESTopic_IsNonMenuTopic_Object::TESTopic_IsNonMenuTopic() const
{
    return pTopicSubtypeData_0_bIsMenuTopic[type].flag == 0;
}

// @f4 0x140619640  shared/tesforms/character/TESTopic.cpp:995
namespace ns_TESTopic_GetInfoByID {
class TESTopic
{
public:
    unsigned int GetInfoCount() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 96); }
    TESTopicInfo* GetInfo(unsigned int index) const
    {
        if (index >= GetInfoCount())
            return 0;
        return (*reinterpret_cast<TESTopicInfo* const* const*>(reinterpret_cast<const char*>(this) + 80))[index];
    }
    TESTopicInfo* GetInfoByID(unsigned int aiInfoID, bool abReverse);
};

// src: PC_PDB_2019 0x140619640
TESTopicInfo* TESTopic::GetInfoByID(unsigned int aiInfoID, bool abReverse)
{
    TESTopicInfo* found = 0;
    if (abReverse && GetInfoCount())
    {
        for (unsigned int i = GetInfoCount(); i; --i)
        {
            TESTopicInfo* info = (*reinterpret_cast<TESTopicInfo***>(reinterpret_cast<char*>(this) + 80))[i - 1];
            if (info && info->GetFormID() == aiInfoID)
            {
                found = info;
                i = 1;
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < GetInfoCount(); ++i)
        {
            TESTopicInfo* info = GetInfo(i);
            if (info && info->GetFormID() == aiInfoID)
            {
                found = info;
                i = GetInfoCount();
            }
        }
    }
    return found;
}
}   // namespace ns_TESTopic_GetInfoByID

// @f4 0x1406196f0  shared/tesforms/character/TESTopic.cpp:1030
namespace ns_TESTopic_GetValidInfoByIndex {
struct TESTopicInfo // src: reasoned
{
    uint64_t headerData[2]; // src: reasoned
    uint32_t iFormFlags;         // src: reasoned

    bool IsFilteredOut() const // src: reasoned
    {
        return ( ( iFormFlags >> 5 ) & 1 ) != 0;
    }
};

struct TESTopic // src: reasoned
{
    void*                 vftable;   // src: reasoned
    uint64_t              SourceFiles;   // src: reasoned
    uint64_t              field10;   // src: reasoned
    uint64_t              field18;   // src: reasoned
    uint64_t              field20;   // src: reasoned
    uint64_t              strFullName;   // src: reasoned
    uint64_t              field30;   // src: reasoned
    uint64_t              pOwnerBranch;   // src: reasoned
    uint64_t              pOwnerQuest;   // src: reasoned
    uint64_t              pSubtypeKeyword;   // src: reasoned
    BSTArrayHeapAllocator allocator; // src: reasoned
    BSTArrayBase          arrayBase; // src: reasoned

    TESTopicInfo* TESTopic_GetValidInfoByIndex( uint32_t targetIndex ); // src: reasoned
};

TESTopicInfo* TESTopic::TESTopic_GetValidInfoByIndex( uint32_t auiInfoIndex ) // src: reasoned
{
    TESTopicInfo* result      = nullptr;
    uint32_t   activeIndex = 0;
    uint32_t   totalCount  = arrayBase.size;

    for ( uint32_t i = 0; result == nullptr && i < totalCount; ++i )
    {
        TESTopicInfo** entries = static_cast<TESTopicInfo**>( allocator.data );
        TESTopicInfo*  entry   = entries[activeIndex];
        if ( entry != nullptr && !entry->IsFilteredOut() )
        {
            if ( activeIndex == auiInfoIndex )
            {
                result = static_cast<TESTopicInfo**>( allocator.data )[auiInfoIndex];
            }
            ++activeIndex;
        }
    }

    return result;
}
}   // namespace ns_TESTopic_GetValidInfoByIndex

// @f4 0x1406197a0  shared/tesforms/character/TESTopic.cpp:979
namespace ns_TESTopic_ClearSaidOnceInfos {
struct TESTopicInfo
{
    char pad[0x43];
    uint8_t bSaidOnce;
    uint16_t pad44 : 2;
    uint16_t bit2 : 1;
    bool IsBit2() const { return bit2; }
};

struct TESTopic
{
    char pad[0x50];
    TESTopicInfo** pTopicInfosA;
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t uiNumTopicInfos;
    void ClearSaidOnceInfos();
};
void TESTopicInfo_ResetSaidOnceFlags(TESTopicInfo* item);
void TESTopic::ClearSaidOnceInfos()
{
    for (uint32_t i = 0; i < uiNumTopicInfos; ++i)
    {
        TESTopicInfo* item = pTopicInfosA[i];
        if (item && item->IsBit2() && item->bSaidOnce)
            TESTopicInfo_ResetSaidOnceFlags(item);
    }
}
}   // namespace ns_TESTopic_ClearSaidOnceInfos

// @f4 0x140619800  shared/tesforms/character/TESTopic.cpp:2086
namespace ns_TESTopic_GetFullNameLength {
namespace detail
{
    template <class C, bool I> class BSFixedString;
}

unsigned int GetLocalizedFullNameLength(const detail::BSFixedString<char, true>& name);

// Type info with its default name at 8.
struct TypeInfo
{
    void*       unk00;
    const char* name; // 0x08
};

// A 40-byte per-type table entry.
struct Entry
{
    TypeInfo* info; // 0x00
    uint8_t             unk08[0x20];
};

extern Entry pTopicSubtypeData_0_pDefaultTopicTextSetting[];

struct Object
{
    uint32_t Sun_GetSunOcclusionPercent();

    void*    unk00;
    uint8_t  name[8]; // 0x08
    uint8_t  unk10[2];
    uint16_t type;    // 0x12
};

// The localised name's length, or the type's default name length.
uint32_t Object::Sun_GetSunOcclusionPercent()
{
    uint32_t length = GetLocalizedFullNameLength(*(const detail::BSFixedString<char, true>*)name);
    if (length)
    {
        return length;
    }
    return (uint32_t)strlen(pTopicSubtypeData_0_pDefaultTopicTextSetting[type].info->name);
}
}   // namespace ns_TESTopic_GetFullNameLength

// @f4 0x140619850  shared/tesforms/character/TESTopic.cpp:2098
namespace ns_TESTopic_GetFullName {
extern "C" const char* BGSLocalizedString_QString(const void* fixedString);

struct LocalizedTextEntry {
    uint64_t unk00;
    const char* text;
};

class TESFileArray;
struct TESTopic {
    uint64_t unk00;
    TESFileArray* SourceFiles;
    uint8_t unk10;
    uint8_t unk11;
    uint16_t typeIndex;
};

extern LocalizedTextEntry* pTopicSubtypeData_0_pDefaultTopicTextSetting[];

const char* TESTopic_GetFullName(const TESTopic* owner)
{
    if (BGSLocalizedString_QString(&owner->SourceFiles) != 0)
    {
        const char* text = BGSLocalizedString_QString(&owner->SourceFiles);
        if (*text != 0)
        {
            return BGSLocalizedString_QString(&owner->SourceFiles);
        }
    }
    uint16_t index = owner->typeIndex;
    LocalizedTextEntry** table = pTopicSubtypeData_0_pDefaultTopicTextSetting;
    return table[index * 5]->text;
}
}   // namespace ns_TESTopic_GetFullName

// @f4 0x1406198c0  shared/tesforms/character/TESTopic.cpp:1058
namespace ns_TESTopic_ResetInfoIndexes {
struct TESTopic;

void TESTopicInfo_SetInfoIndex(void* item, uint16_t index);

struct TESTopic {
    uint8_t unk00[0x50];
    void** pTopicInfosA;
    uint8_t unk58[0x08];
    uint32_t uiNumTopicInfos;
    void ResetInfoIndexes();
};

void TESTopic::ResetInfoIndexes()
{
    for (uint16_t i = 0; i < uiNumTopicInfos; ++i) {
        void* item = pTopicInfosA[i];
        if (item != 0)
            TESTopicInfo_SetInfoIndex(item, i);
    }
}
}   // namespace ns_TESTopic_ResetInfoIndexes

// @f4 0x140619920  shared/tesforms/character/TESTopic.cpp:874
namespace ns_TESTopic_InsertInfo {
struct TESTopic;
struct TESTopicInfo {
  char formHeader[0x14];
  unsigned iFormID;
  void *formData;
  TESTopic *pParentTopic;
  char responseData[0x18];
  unsigned short iInfoIndex;
};
extern void TESTopicInfo_SetInfoIndex(TESTopicInfo *, unsigned short);
extern void *operator_new_array(size_t);
struct InfoSlot {
  TESTopicInfo *info;
  static void *operator new[](size_t bytes) { return operator_new_array(bytes); }
};
struct TESTopic {
  char topicData[0x50];
  InfoSlot *pTopicInfosA;
  void *pInfoTree;
  unsigned count, capacity;
    bool InsertInfo(TESTopicInfo *info, unsigned after);
};
static TESTopicInfo *findForm(TESTopic *topic, unsigned formID) {
  TESTopicInfo *previous = 0;
  if (topic->count) {
    for (unsigned i = topic->count; i; --i) {
      TESTopicInfo *item = topic->pTopicInfosA[i - 1].info;
      if (item && item->iFormID == formID) {
        previous = item;
        i = 1;
      }
    }
  }
  return previous;
}
extern void TESTopic_InsertTopicInfoAt(TESTopic *, unsigned, TESTopicInfo *);
extern void TESTopic_Compact(TESTopic *, bool);

extern void operator_delete_array(void *);

static unsigned insertionPoint(TESTopic *topic, TESTopicInfo *previous) {
  unsigned position = ~0u;
  if (previous) {
    if (previous->iInfoIndex == 0xffff) {
      for (unsigned i = 0; i < topic->count; ++i) {
        if (topic->pTopicInfosA[i].info == previous) {
          position = i + 1;
          i = topic->count;
        }
      }
    } else
      position = previous->iInfoIndex + 1;
  } else
    position = 0;
  return position;
}
bool TESTopic::InsertInfo(TESTopicInfo *apInfo, unsigned auiPrevInfoID) {
  if (!apInfo)
    return false;
  switch (auiPrevInfoID) {
  case 0: {
    TESTopic_InsertTopicInfoAt(this, 0, apInfo);
    TESTopic_Compact(this, false);
    break;
  }
  case ~0u: {
    if (apInfo->iInfoIndex == 0xffff) {

      if (capacity) {
        unsigned index = count;
        while (index &&
               (index - 1 >= count || !pTopicInfosA[index - 1].info))
          --index;
        TESTopicInfo_SetInfoIndex(apInfo, static_cast<unsigned short>(index));
        if (index < count)
          pTopicInfosA[index].info = apInfo;
        else if (index < capacity) {
          pTopicInfosA[count].info = apInfo;
          ++count;
        } else {
          unsigned doubled = capacity * 2;
          capacity = doubled > 2 ? doubled : 2;
          InfoSlot *grown = new InfoSlot[capacity];
          for (unsigned i = 0; i < count; ++i)
            grown[i].info = pTopicInfosA[i].info;
          grown[count].info = apInfo;
          operator_delete_array(pTopicInfosA);
          ++count;
          pTopicInfosA = grown;
        }
      } else {
        pTopicInfosA = new InfoSlot[1];
        pTopicInfosA[0].info = apInfo;
        TESTopicInfo_SetInfoIndex(apInfo, 0);
        capacity = 1;
        count = 1;
      }
    }
    break;
  }
  default: {
    if (apInfo->iInfoIndex < count)
      pTopicInfosA[apInfo->iInfoIndex].info = 0;
    TESTopicInfo *previous = findForm(this, auiPrevInfoID);
    if (previous) {
      TESTopic_InsertTopicInfoAt(this, insertionPoint(this, previous), apInfo);
    } else {
      TESTopic_InsertTopicInfoAt(this, 0, apInfo);
    }
    TESTopic_Compact(this, false);
    break;
  }
  }
  for (unsigned short i = 0; i < count; ++i) {
    if (pTopicInfosA[i].info)
      TESTopicInfo_SetInfoIndex(pTopicInfosA[i].info, i);
  }
  apInfo->pParentTopic = this;
  return true;
}
}   // namespace ns_TESTopic_InsertInfo

// @f4 0x140619bb0  shared/tesforms/character/TESTopic.cpp:1906
namespace ns_TESTopic_RemoveTopicInfo {
// Clears the slot that holds the given item and, when one was found, refreshes the owner and tells every
// remaining item its slot number.

class SlotItem;

class TESTopic
{
public:
    void TESTopic_RemoveTopicInfo(SlotItem* item);

    char       unknown_00[0x50];
    SlotItem** pTopicInfosA;               // 0x50
    uint32_t   unknown_58;
    uint32_t   unknown_5c;
    uint32_t   uiNumTopicInfos;               // 0x60
};

void TESTopic_Compact(TESTopic* owner, uint32_t flags);
void TESTopicInfo_SetInfoIndex(SlotItem* item, uint16_t slot);

void TESTopic::TESTopic_RemoveTopicInfo(SlotItem* apInfo)
{
    uint32_t zero = 0;
    bool found = false;
    uint32_t i = zero;
    uint32_t n = uiNumTopicInfos;
    if (n)
    {
        do
        {
            if (pTopicInfosA[i] == apInfo)
            {
                pTopicInfosA[i] = 0;
                n = uiNumTopicInfos;
                found = true;
                i = n;
            }
            ++i;
        } while (i < n);
        if (found)
        {
            TESTopic_Compact(this, 0);
            if (uiNumTopicInfos > zero)
            {
                uint16_t j = 0;
                do
                {
                    if (pTopicInfosA[j])
                        TESTopicInfo_SetInfoIndex(pTopicInfosA[j], j);
                    ++j;
                } while (j < uiNumTopicInfos);
            }
        }
    }
}
}   // namespace ns_TESTopic_RemoveTopicInfo

// @f4 0x140619c80  shared/tesforms/character/TESTopic.cpp:1078
namespace ns_TESTopic_AddTopicToSortedList {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct SortedItem;

bool TESTopic_CompareTopics(SortedItem* current, SortedItem* item, bool flag);

struct SortedItemList {
    SortedItem* item;
    SortedItemList* next;

    bool IsEmpty() const { return !next && !item; }

    void BSSimpleList_TESTopic_AddTail(SortedItem* const& value, SortedItemList* (*create)(SortedItem*, void*), void* context);
};

void TESTopic_AddTopicToSortedList(SortedItem* apTopic, SortedItemList* apTopicList, bool abUsePriority)
{
    SortedItem* value = apTopic;
    if (!value || !apTopicList)
        return;
    if (apTopicList->IsEmpty()) {
        apTopicList->item = value;
        return;
    }
    SortedItemList* node = apTopicList;
    while (!node->IsEmpty()) {
        if (node->item == value)
            return;
        if (TESTopic_CompareTopics(node->item, value, abUsePriority)) {
            if (node->item) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(SortedItemList), 0, false);
                SortedItemList* moved;
                if (memory) {
                    moved = static_cast<SortedItemList*>(memory);
                    moved->item = node->item;
                    moved->next = 0;
                } else {
                    moved = 0;
                }
                moved->next = node->next;
                node->next = moved;
            }
            node->item = value;
            return;
        }
        if (!node->next) {
            node->BSSimpleList_TESTopic_AddTail(apTopic, 0, 0);
            return;
        }
        node = node->next;
    }
}
}   // namespace ns_TESTopic_AddTopicToSortedList

// @f4 0x140619db0  shared/tesforms/character/TESTopic.cpp:1134

// src: PC_PDB_2019 0x140619db0
// TESTopic layout and virtual slots (0-58) from PC_PDB_2019 (BaseFormComponent 0-6, TESForm 7-58).

struct TESFile; 


bool TESTopic::CompareTopics(TESTopic* apTopic1, TESTopic* apTopic2, bool abUsePriority)
{
    bool bRetVal = false;
    if (apTopic1 && apTopic2)
    {
        if (abUsePriority)
        {
            unsigned int cPri1 = apTopic1->m_uiPriorityAndJournalIndex >> 24;
            unsigned int cPri2 = apTopic2->m_uiPriorityAndJournalIndex >> 24;
            bRetVal = cPri2 > cPri1 || (cPri2 == cPri1 && _stricmp(apTopic1->GetFormEditorID(), apTopic2->GetFormEditorID()) > 0);
        }
        else
        {
            bRetVal = _stricmp(apTopic1->GetFormEditorID(), apTopic2->GetFormEditorID()) > 0;
        }
    }
    return bRetVal;
}


// @f4 0x14061a1d0  shared/tesforms/character/TESTopic.cpp:1881
namespace ns_TESTopic_IsParentForm {
class TESTopic;

bool TESTopic_IsParentForm(const TESTopic*)
{
    return true;
}
}   // namespace ns_TESTopic_IsParentForm

// @f4 0x14061a1e0  shared/tesforms/character/TESTopic.cpp:1890
namespace ns_TESTopic_IsFormTypeChild {
// TESTopic virtual slot 62 (src: RTTI). Compares the incoming character
// against 'O' and reports whether they are equal.
class TESTopic
{
public:
    virtual bool IsFormTypeChild(unsigned char c);
};

bool TESTopic::IsFormTypeChild(unsigned char aeType)
{
    return aeType == 'O';
}
}   // namespace ns_TESTopic_IsFormTypeChild

// @f4 0x14061a1f0  shared/tesforms/character/TESTopic.cpp:1899

bool TESTopic::IsFormTypeDialogueChild(unsigned char value)
{
    return value == 0x4fu;
}


// @f4 0x14061a7a0  shared/tesforms/character/TESTopic.cpp:1254
namespace ns_TESTopic_GetMatchingInfo {
uint64_t TESTopic_GetMatchingInfo_TESTopicInfo(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t, uint64_t, uint64_t, uint64_t);

uint64_t TESTopic_GetMatchingInfo(uint64_t self, uint64_t apSpeaker, uint64_t apTarget)
{
    uint8_t bInfoRefusal;
    bInfoRefusal = 0;
    const uint64_t callResult1 = TESTopic_GetMatchingInfo_TESTopicInfo(self, reinterpret_cast<uintptr_t>(&bInfoRefusal), apSpeaker, apTarget, static_cast<uint8_t>(0), static_cast<uint64_t>(0), static_cast<uint64_t>(0), static_cast<uint64_t>(0));
    const uint8_t value3 = bInfoRefusal;
    return (value3 != static_cast<uint8_t>(0)) ? static_cast<uint64_t>(0) : callResult1;
}
}   // namespace ns_TESTopic_GetMatchingInfo

// @f4 0x14061a7f0  shared/tesforms/character/TESTopic.cpp:1269
namespace ns_TESTopic_GetMatchingInfo_bool {
void TESTopic_GetMatchingInfo_TESTopicInfo(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64, unsigned __int64, unsigned __int64);

void TESTopic_GetMatchingInfo_bool(unsigned __int64 auiArg0, unsigned __int64 abDispositionFailure, unsigned __int64 apSpeaker, unsigned __int64 apTarget)
{
	TESTopic_GetMatchingInfo_TESTopicInfo(auiArg0, abDispositionFailure, apSpeaker, apTarget, 0, 0, 0, 0);
}
}   // namespace ns_TESTopic_GetMatchingInfo_bool

// @f4 0x14061a820  shared/tesforms/character/TESTopic.cpp:1476
namespace ns_TESTopic_GetMatchingInfo_TESTopicInfo {
class TESQuest;
class TESTopic;
struct ConditionCheckParams;
extern bool TESCondition_IsTrue_ConditionCheckParams(TESCondition const *self, struct ConditionCheckParams & aParamData);
extern class TESTopicInfo * TESTopic_GetMatchingInfoHelper(TESTopic const *self, class TESQuest * apQuest, bool & abDispositionFailure, class TESObjectREFR * apSpeaker, class TESObjectREFR * apTarget, bool abIsConversation, class TESTopic * apPreviousTopic, void * apConversationList, class TESTopicInfo * apAllowedInfoGroup);
struct TESFormMethods {
    void* precedingMethods[0x4c];
    TESCondition* (*GetConditions)(const TESQuest*);
};
class TESFileArray;
class TESForm {
public:
    TESFormMethods* methods;
    TESFileArray* sourceFiles;
    unsigned iFormFlags;
    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }
};
class TESQuest : public TESForm {
    char questState[0xdc];
public:
    unsigned short flags;
    char runningState[0x1da];
    QueuedPromoteQuestTask* spPromoteTask;
    bool IsEnabled() const { return (flags & 1) != 0; }
    bool IsStopping() const { return (flags & 0x80) != 0; }
    bool IsRunning() const { return IsEnabled() && !IsStopping() && !spPromoteTask; }
};
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR*, TESObjectREFR*, const TESForm*);
    void* context[12];
    unsigned uiExtraFormCount;
    bool bOutDispFailure;
};
struct DIALOGUE_DATA { unsigned char flags, category; unsigned short subtype; };
class TESTopic : public TESForm {
    char topicState[0x18];
    DIALOGUE_DATA m_Data;
    unsigned m_uiPriorityAndJournalIndex;
    BGSDialogueBranch* pOwnerBranch;
    TESQuest* pOwnerQuest;
    BGSKeyword* pSubtypeKeyword;
    TESTopicInfo** pTopicInfosA;
    void* pInfoTree;
public:
    TESTopicInfo* GetMatchingInfo(bool&,TESObjectREFR*,TESObjectREFR*,bool,TESTopic*,BSSimpleList<DialogueItem*>*,TESTopicInfo*) const;
};

// src: PC_PDB_2019 0x14061a820
TESTopicInfo* TESTopic::GetMatchingInfo(bool& abDispositionFailure, TESObjectREFR* apSpeaker, TESObjectREFR* apTarget,
    bool abIsConversation, TESTopic* apPreviousTopic, BSSimpleList<DialogueItem*>* apConversationList,
    TESTopicInfo* apAllowedInfoGroup) const {
    abDispositionFailure = false;
    TESTopicInfo* result = 0;
    if (!IsDeleted() && pInfoTree) {
        TESQuest* quest = pOwnerQuest;
        if (quest && quest->IsRunning()) {
            ConditionCheckParams conditionParams(apSpeaker, apTarget, quest);
            if (m_Data.subtype == 17 || TESCondition_IsTrue_ConditionCheckParams(quest->methods->GetConditions(quest), conditionParams))
                result = TESTopic_GetMatchingInfoHelper(this, quest, abDispositionFailure, apSpeaker, apTarget,
                                       abIsConversation, apPreviousTopic, apConversationList, apAllowedInfoGroup);
        }
    }
    return result;
}
}   // namespace ns_TESTopic_GetMatchingInfo_TESTopicInfo

// @f4 0x14061aa60  shared/tesforms/character/TESTopic.cpp:1529
namespace ns_TESTopic_GetTopicChallangeSuccess {
// addr: 0x14061aa60
// src: PC_PDB_2019 0x14061aa60
// src: public symbols, TESTopic::GetTopicChallangeSuccess
extern "C" unsigned int TESTopicInfo_GetSuccessLevel(void* info);
struct TESTopic {
    char pad[0x50];
    void** pTopicInfosA;
    void* pInfoTree;
    unsigned int uiNumTopicInfos;
    unsigned int GetTopicChallangeSuccess();
};
unsigned int TESTopic::GetTopicChallangeSuccess() {
    int r = -1;
    for (unsigned int i = 0; i < uiNumTopicInfos; i++) {
        if (r == 0) break;
        void* info = pTopicInfosA[i];
        if (info && (r == -1 || (int)TESTopicInfo_GetSuccessLevel(info) != -1))
            r = TESTopicInfo_GetSuccessLevel(info);
    }
    return r;
}
}   // namespace ns_TESTopic_GetTopicChallangeSuccess

// @f4 0x14061aaf0  shared/tesforms/character/TESTopic.cpp:1547
namespace ns_TESTopic_ResetChallengeInfos {
// Stand-in owner: the array of element pointers lives at 0x50, its count at 0x60.
// src: REASONED - the loop shape matches the engine's pointer-array teardown pattern.
class TESTopic {
public:
    void TESTopic_ResetChallengeInfos();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t pOwnerBranch;
    uint64_t pOwnerQuest;
    uint64_t pSubtypeKeyword;
    void** pTopicInfosA;
    uint64_t pInfoTree;
    uint32_t uiNumTopicInfos;
};

void TESTopicInfo_SetSuccessLevel(void* element, int arg);
void TESTopicInfo_SetHasPlayerHeardAlready(void* element, int arg);

void TESTopic::TESTopic_ResetChallengeInfos() {
    for (uint32_t i = 0; i < uiNumTopicInfos; ++i) {
        void* element = pTopicInfosA[i];
        if (element) {
            TESTopicInfo_SetSuccessLevel(element, CC_SUCCESS_NONE);
            TESTopicInfo_SetHasPlayerHeardAlready(element, 0);
        }
    }
}
}   // namespace ns_TESTopic_ResetChallengeInfos

// @f4 0x14061ab60  shared/tesforms/character/TESTopic.cpp:1869
struct TESTopic_ResetTopics_Sub {
    virtual void TESTopic_ResetTopics_vf0();
    virtual void TESTopic_ResetTopics_vf1();
    virtual void TESTopic_ResetTopics_vf2();
    virtual void TESTopic_ResetTopics_vf3();
    virtual void TESTopic_ResetTopics_vf4();
    virtual void TESTopic_ResetTopics_vf5();
    virtual void TESTopic_ResetTopics_vf6();
    virtual void TESTopic_ResetTopics_vf7();
    virtual void TESTopic_ResetTopics_vf8();
    virtual void TESTopic_ResetTopics_vf9();
    virtual void TESTopic_ResetTopics_vf10();
    virtual void TESTopic_ResetTopics_vf11();
    virtual void TESTopic_ResetTopics_vf12();
    virtual void TESTopic_ResetTopics_vf13();
    virtual void TESTopic_ResetTopics_vf14();
    virtual void TESTopic_ResetTopics_vf15();
    virtual void TESTopic_ResetTopics_vf16();
    virtual void TESTopic_ResetTopics_vf17();
    virtual void TESTopic_ResetTopics_vf18();
    virtual void TESTopic_ResetTopics_vf19();
    virtual void TESTopic_ResetTopics_vf20();
    virtual void TESTopic_ResetTopics_vf21();
    virtual void TESTopic_ResetTopics_vf22();
    virtual void TESTopic_ResetTopics_vf23();
    virtual void TESTopic_ResetTopics_vf24();
    virtual void TESTopic_ResetTopics_vf25();
    virtual void TESTopic_ResetTopics_vf26();
    virtual void TESTopic_ResetTopics_vf27();
    virtual void TESTopic_ResetTopics_vf28();
    virtual void TESTopic_ResetTopics_vf29();
    virtual void TESTopic_ResetTopics_vf30();
    virtual void TESTopic_ResetTopics_vf31();
    virtual void TESTopic_ResetTopics_vf32();
    virtual void TESTopic_ResetTopics_vf33();
    virtual void TESTopic_ResetTopics_vf34();
    virtual void TESTopic_ResetTopics_vf35();
    virtual void TESTopic_ResetTopics_vf36();
    virtual void TESTopic_ResetTopics_vf37();
    virtual void TESTopic_ResetTopics_vf38();
    virtual void TESTopic_ResetTopics_vf39();
    virtual void TESTopic_ResetTopics_vf40();
    virtual void TESTopic_ResetTopics_vf41(uint32_t arg);
};

struct TESTopic_ResetTopics_Obj {
    uint8_t unk00[0x34];
    uint32_t flags;
    uint8_t unk38[0x18];
    TESTopic_ResetTopics_Sub** items;
    uint8_t unk58[0x08];
    uint32_t count;
};

extern "C" void TESTopic_ResetTopics(TESTopic_ResetTopics_Obj* self)
{
    self->flags &= 0xFF000000U;
    for (uint32_t i = 0; i < self->count; ++i) {
        TESTopic_ResetTopics_Sub* item = self->items[i];
        item->TESTopic_ResetTopics_vf41(0);
    }
}

// @f4 0x14061abb0  shared/tesforms/character/TESTopic.cpp:449
namespace ns_TESTopic_GetFormEditorID {
class TESTopic;
extern "C" void* BSFixedString_QString(void* self);
extern "C" void* str_empty;

extern "C" void* TESTopic_GetFormEditorID(void* self)
{
    void* sub = reinterpret_cast<uint8_t*>(self) + 0x70;
    void* result = BSFixedString_QString(sub);
    if (result != nullptr) {
        return BSFixedString_QString(sub);
    }
    return &str_empty;
}
}   // namespace ns_TESTopic_GetFormEditorID

// @f4 0x14061ac70  shared/tesforms/character/TESTopic.cpp:2025
namespace ns_TESTopic_GetHasSameOwnerQuest {
// src: PC_PDB_2019 0x14061ac70

class TESFile {
public:
    char m_pad00[0x14];
    unsigned int m_compileIndex;
};

class TESForm {
public:
    TESFile* GetFile(int aFileType);
    static void AddCompileIndex(unsigned int& aIndex, TESFile* apFile);

    char m_pad00[0x10];
    unsigned int m_flags;
    char m_pad14[0x2C];
    union {
        TESFile* m_pCompileFile;
        unsigned int m_uiCompileIndex;
    };
};

bool TESTopic_GetHasSameOwnerQuest(TESForm* pSelf, TESForm* apTopic)
{
    unsigned int imyQuestID = 0;
    if (((unsigned char)(pSelf->m_flags >> 3)) & 1)
    {
        TESFile* pFile = pSelf->m_pCompileFile;
        unsigned int uiIndex = pFile ? pFile->m_compileIndex : 0;
        imyQuestID = uiIndex;
    }
    else
    {
        imyQuestID = pSelf->m_uiCompileIndex;
        TESForm::AddCompileIndex(imyQuestID, pSelf->GetFile(-1));
    }

    unsigned int iyourQuestID = 0;
    if (((unsigned char)(apTopic->m_flags >> 3)) & 1)
    {
        TESFile* pFile = apTopic->m_pCompileFile;
        iyourQuestID = pFile ? pFile->m_compileIndex : 0;
    }
    else
    {
        iyourQuestID = apTopic->m_uiCompileIndex;
        TESForm::AddCompileIndex(iyourQuestID, apTopic->GetFile(-1));
    }

    return imyQuestID == iyourQuestID;
}
}   // namespace ns_TESTopic_GetHasSameOwnerQuest

// @f4 0x14061afb0  shared/tesforms/character/TESTopic.cpp:2075
namespace ns_TESTopic_KillSDM {
extern uint8_t MemoryManager_Instance_cbuffer[];   // the block allocator
extern int32_t MemoryManager_Instance_uiinitFence;     // its init state, 2 once ready

void MemoryManager_UpdateInitState(void* allocator, int32_t* state);
void MemoryManager_Deallocate(void* allocator, void* block, int flags);
void BSFixedString_dtor(void* str); // releases a fixed string

// src: reasoned (a table entry: an allocated name and its data)
struct Entry
{
    void*    name; // 0x00
    uint64_t unk08[4];
};

extern Entry pTopicSubtypeData_0_pDefaultTopicTextSettingString[125];

// Frees every entry's name block in the table.
void TESTopic_KillSDM()
{
    Entry* entry = pTopicSubtypeData_0_pDefaultTopicTextSettingString;
    size_t count = 125;
    do
    {
        void* name = entry->name;
        if (name)
        {
            BSFixedString_dtor(name);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, name, 0);
        }
        ++entry;
    } while (--count);
}
}   // namespace ns_TESTopic_KillSDM

// @f4 0x14061b030  shared/tesforms/character/TESTopic.cpp:1518
namespace ns_TESTopic_GetMatchingInfo_BSSimpleList_DialogueItem {
class TESTopicInfo;
class TESObjectREFR;
class TESTopic;
void* TESTopic_GetMatchingInfo_TESTopicInfo(void* a, void* b, void* c, void* d, uint8_t e, void* f, void* g, void* h);

void* TESTopic_GetMatchingInfo_BSSimpleList_DialogueItem(void* apTopic, void* abDispositionFailure, void* apSpeaker, void* apTarget, bool abIsConversation, void* apPreviousTopic, void* apConversationList) {
    if (apTopic)
        return TESTopic_GetMatchingInfo_TESTopicInfo(apTopic, abDispositionFailure, apSpeaker, apTarget, abIsConversation, apPreviousTopic, apConversationList, 0);
    return 0;
}
}   // namespace ns_TESTopic_GetMatchingInfo_BSSimpleList_DialogueItem

// @f4 0x14061c0d0  shared/tesforms/character/TESTopic.cpp:1924
namespace ns_TESTopic_InsertTopicInfoAt {
class TESTopicInfo;
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// One slot of the owner's list (a pointer), allocated on the engine heap.
struct C0D0Slot {
    void* item;   // 00

    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    static void operator delete[](void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(block, false);
    }
};

// The owner of the list: its slots at +0x50, size at +0x60 and capacity at +0x64.
struct TESTopic {
    char unk00[0x50];          // 00
    C0D0Slot* pTopicInfosA;           // 50
    char unk58[0x08];          // 58
    uint32_t uiNumTopicInfos;             // 60
    uint32_t uiTopicInfoAllocSize;         // 64
    void InsertTopicInfoAt(uint32_t index, TESTopicInfo* item);
};

void TESTopic_Compact(TESTopic* owner, void* unk);   // prepares the list

// src: reasoned name (inserts into the owner's list; the real name is not known yet).
// Inserts the item at the index (at most the end), moving the later items up; a full list is regrown to twice its
// capacity (at least 2) first.
void TESTopic::InsertTopicInfoAt(uint32_t auiIndex, TESTopicInfo* apInfo)
{
    TESTopic_Compact(this, NULL);
    const uint32_t size = uiNumTopicInfos;
    if (auiIndex > size) {
        auiIndex = size;
    }
    if (size < uiTopicInfoAllocSize) {
        for (uint32_t i = size; i > auiIndex; --i) {
            pTopicInfosA[i] = pTopicInfosA[i - 1];
        }
        pTopicInfosA[auiIndex].item = apInfo;
        ++uiNumTopicInfos;
        return;
    }
    const uint32_t doubled = uiTopicInfoAllocSize * 2;
    uiTopicInfoAllocSize = doubled > 2 ? doubled : 2;
    C0D0Slot* slots = new C0D0Slot[uiTopicInfoAllocSize];
    for (uint32_t i = 0; i < auiIndex; ++i) {
        slots[i] = pTopicInfosA[i];
    }
    slots[auiIndex].item = apInfo;
    for (uint32_t i = auiIndex; i < uiNumTopicInfos; ++i) {
        slots[i + 1] = pTopicInfosA[i];
    }
    delete[] pTopicInfosA;
    ++uiNumTopicInfos;
    pTopicInfosA = slots;
}
}   // namespace ns_TESTopic_InsertTopicInfoAt

// @f4 0x14061c3f0  shared/tesforms/character/TESTopic.cpp:1566
namespace ns_TESTopic_InitInfoTree {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t TESTopic_InfoTree_ctor(uint64_t, uint64_t, uint64_t);

void TESTopic_InitInfoTree(int64_t self)

{
  uint32_t uiNumTopicInfos2;
  int64_t value2;
  uint64_t uiNumTopicInfos3;

  value2 = *(int64_t *)&((fields::TESTopic *)self)->pInfoTree;
  if (value2 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value2),(uint64_t)(0));
  }
  uiNumTopicInfos2 = ((fields::TESTopic *)self)->uiNumTopicInfos;
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  value2 = MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)((uint64_t)uiNumTopicInfos2 * 4 + 4),(uint64_t)(0),(uint64_t)(0));
  if (value2 != 0) {
    uiNumTopicInfos3 = TESTopic_InfoTree_ctor((uint64_t)(value2),(uint64_t)(*(uint64_t *)&((fields::TESTopic *)self)->pTopicInfosA),(uint64_t)(((fields::TESTopic *)self)->uiNumTopicInfos));
    *(uint64_t *)&((fields::TESTopic *)self)->pInfoTree = uiNumTopicInfos3;
    return;
  }
  *(uint64_t *)&((fields::TESTopic *)self)->pInfoTree = 0;
  return;
}
}   // namespace ns_TESTopic_InitInfoTree

// @f4 0x14061c4b0  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESTopic_lambda_8de6e4b6_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14061c4e0  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_TESTopic_lambda_8de6e4b6_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int TESTopic_lambda_8de6e4b6_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESTopic_lambda_8de6e4b6_helper_func_cdecl

// @f4 0x14061c510  shared/tesforms/character/TESTopic.cpp:1157
namespace ns_QuickSortTopicCompare {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

struct Vtbl {
    uint8_t unk00[0x1d0];
    const char* (__fastcall* getName)(void* self);
};

struct Obj {
    Vtbl* vtable;
};

extern "C" int QuickSortTopicCompare(Obj* apForm1, Obj* apForm2)
{
    const char* a = apForm2->vtable->getName(apForm2);
    const char* b = apForm1->vtable->getName(apForm1);
    return _stricmp(b, a);
}
}   // namespace ns_QuickSortTopicCompare

// @f4 0x14061c560  shared/tesforms/character/TESTopic.cpp:1165
namespace ns_QuickSortTopicCompareByPriority {
// Sort comparison of two forms: by the type byte at +0x37 first, then case-insensitively by the text from virtual
// slot 58 (the form's name/editor id). Real name unknown.

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* lhs, const char* rhs);

class TESTopic
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk50();
    virtual void Unk51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetSortName() const;   // slot 58

    uint32_t GetKind() const { return kind; }

    char unk08[0x37 - 0x08];
    uint8_t kind;   // 37
};

int CompareForms(const TESTopic* apForm1, const TESTopic* apForm2)
{
    uint32_t lhsKind = apForm1->GetKind();
    uint32_t rhsKind = apForm2->GetKind();
    if (lhsKind == rhsKind)
        return _stricmp(apForm1->GetSortName(), apForm2->GetSortName());
    return rhsKind > lhsKind ? 1 : -1;
}
}   // namespace ns_QuickSortTopicCompareByPriority

// @f4 0x14061c5e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTopic_lambda_054a0478_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESTopic_lambda_054a0478_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESTopic_lambda_054a0478_operator_call

// @f4 0x14061c660  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTopic_lambda_49d89b0d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESTopic_lambda_49d89b0d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESTopic_lambda_49d89b0d_operator_call

// @f4 0x14061c6f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTopic_lambda_81c0c0d4_operator_call {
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

bool TESTopic_lambda_81c0c0d4_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESTopic_lambda_81c0c0d4_operator_call

// @f4 0x14061c740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTopic_lambda_81c0c0d4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESTopic_lambda_81c0c0d4_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESTopic_lambda_81c0c0d4_helper_func_cdecl

// @f4 0x14061c800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTopic_lambda_bbfb1cf4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESTopic_lambda_bbfb1cf4_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESTopic_lambda_bbfb1cf4_operator_call

// @f4 0x14061c820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTopic_lambda_bbfb1cf4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESTopic_lambda_bbfb1cf4_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESTopic_lambda_bbfb1cf4_helper_func_cdecl

// @f4 0x14061c850  bscore/bstarrayalg.inl:118
namespace ns_ArrayBuildHeap_TESForm_int_cdecl_TESForm_TESForm_BSTArrayHeapAllocator {
// Orders two elements: negative when the first sorts before the second.
// src: reasoned name
typedef int (*ElementCompare)(void* left, void* right);

// Moves one element down a binary heap until both children are ordered before it.
// src: reasoned name
void SiftDown(BSTArrayHeapAllocator* arArray, uint32_t auiStart, uint32_t auiEnd, ElementCompare arFunctor)
{
    void* item = ((void**)arArray->data)[auiStart];
    uint32_t parent = auiStart;
    uint32_t child = auiStart * 2 + 1;
    if (child < auiEnd)
    {
        do
        {
            uint32_t right = child + 1;
            if (right < auiEnd && arFunctor(((void**)arArray->data)[child], ((void**)arArray->data)[right]) < 0)
                child = right;
            void** base = (void**)arArray->data;
            if (arFunctor((base + child)[0], item) < 0)
                break;
            ((void**)arArray->data)[parent] = ((void**)arArray->data)[child];
            parent = child;
            child = child * 2 + 1;
        } while (child < auiEnd);
    }
    ((void**)arArray->data)[parent] = item;
}
}   // namespace ns_ArrayBuildHeap_TESForm_int_cdecl_TESForm_TESForm_BSTArrayHeapAllocator

// @f4 0x14061c910  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESTopic: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESTopic(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x14061c930  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESTopic_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_TESTopic_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_TESTopic_BSIntToType

// @f4 0x14061c950  bscore/BSTScatterTable.h:606
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x14061ca80  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESTopic {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TESTopic(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopic

// @f4 0x14061caf0  bscore/bstarrayalg.inl:148
namespace ns_HeapSort_TESForm_int_cdecl_TESForm_TESForm_BSTArrayHeapAllocator {
class TESForm;
class FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
void ArrayBuildHeap_TESForm_int_cdecl_TESForm_TESForm_BSTArrayHeapAllocator(FormArray& arArray, int iIndex, unsigned iSize, int (&arFunctor)(TESForm*, TESForm*));
// src: PC_PDB_2019 0x14061caf0
void HeapSort_TESForm_int_cdecl_TESForm_TESForm_BSTArrayHeapAllocator(FormArray& arArray, int (&arFunctor)(TESForm*, TESForm*))
{
    unsigned iSize = arArray.size;
    if (iSize > 1)
    {
        int i = (iSize >> 1) - 1;
        for (; i >= 0; --i)
            ArrayBuildHeap_TESForm_int_cdecl_TESForm_TESForm_BSTArrayHeapAllocator(arArray, i, arArray.size, arFunctor);
        int iLast = arArray.size - 1;
        __int64 iEnd = iLast;
        if (iLast > 0)
        {
            do
            {
                TESForm* pFirst = static_cast<TESForm**>(arArray.data)[0];
                TESForm** pBuffer = static_cast<TESForm**>(arArray.data);
                pBuffer[0] = pBuffer[iEnd];
                pBuffer[iEnd] = pFirst;
                ArrayBuildHeap_TESForm_int_cdecl_TESForm_TESForm_BSTArrayHeapAllocator(arArray, 0, iLast--, arFunctor);
                --iEnd;
            } while (iLast > 0);
        }
    }
}
}   // namespace ns_HeapSort_TESForm_int_cdecl_TESForm_TESForm_BSTArrayHeapAllocator

// @f4 0x14061cb90  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESTopic_uint {
// Clears a scatter table: hands every occupied entry's key and value to a_destroy and unlinks it, optionally returns
// the entry storage to the pooled heap, then resets the free counters to the capacity.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern HeapPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

static inline void PoolFree(void* a_memory)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(a_memory, 0);
}

typedef void (*EntryDestroyer)(uint64_t& a_key, uint64_t& a_value);

struct ScatterTable
{
	void BSTScatterTableBase_KillTable_TESTopic_uint(EntryDestroyer a_destroy, bool a_release);

	uint32_t unk00;        // 00
	uint32_t capacity;     // 04
	uint32_t freeCount;    // 08
	uint32_t freeOffset;   // 0C
	TableEntry* eolPtr;    // 10
	uint64_t unk18;        // 18
	TableEntry* entries;   // 20
};

void ScatterTable::BSTScatterTableBase_KillTable_TESTopic_uint(EntryDestroyer aFunctor, bool abFreeMemory)
{
	if (entries) {
		TableEntry* entry = entries;
		uint32_t remaining = capacity;
		while (remaining) {
			--remaining;
			if (entry->next) {
				aFunctor(entry->key, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			PoolFree(entries);
			capacity = 0;
			entries = 0;
		}
	} else {
		capacity = 0;
	}
	freeCount = capacity;
	freeOffset = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESTopic_uint

// @f4 0x14061cc50  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESTopic_BGSScene {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESTopic_BGSScene(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESTopic_BGSScene

// @f4 0x14061cd10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESTopic_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESTopic_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESTopic_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopic_uint(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopic_NoOpPreviousValueFunctor

// @f4 0x14061ce80  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopic_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TESTopic_uint(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESTopic_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESTopic_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopic_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESTopic_uint(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopic_uint_BSTScatterTableKernel

// @f4 0x14061d030  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x14061d1a0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESTopic_78_ctor {
class TESTopic;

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
ConcreteFormFactory<TESTopic, 78>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(78, this);
}
}   // namespace ns_ConcreteFormFactory_TESTopic_78_ctor

// @f4 0x14061d1d0  shared/tesforms/character/TESTopic.cpp:153
namespace ns_TESTopic_InfoTree_ctor {
struct TESTopicInfo {
    char pad[0x40];
    uint16_t iInfoIndex;
};

struct Item;
TESTopicInfo* TESTopicInfo_GetParentInfoGroup(Item* item);

struct Node {
    uint16_t next;
    uint16_t head;
};

struct InfoTree {
    Node Roots;

    InfoTree* TESTopic_InfoTree_ctor(Item** items, uint32_t count);
};

InfoTree* InfoTree::TESTopic_InfoTree_ctor(Item** apInfoA, uint32_t auiNumTopicInfos)
{
    Roots.next = 0xffff;
    Roots.head = 0xffff;
    Node* links = (Node*)(&Roots + 1);
    for (uint32_t i = 0; i < auiNumTopicInfos; ++i) {
        links[i].next = 0xffff;
        links[i].head = 0xffff;
    }
    for (uint32_t i = 0; i < auiNumTopicInfos; ++i) {
        if (!apInfoA[i])
            continue;
        TESTopicInfo* t = TESTopicInfo_GetParentInfoGroup(apInfoA[i]);
        Node* l = t ? &links[t->iInfoIndex] : &Roots;
        if (l->head == 0xffff) {
            l->head = (uint16_t)i;
        } else {
            uint16_t cur = l->head;
            uint16_t nxt = links[cur].next;
            while (nxt != 0xffff) {
                cur = nxt;
                nxt = links[nxt].next;
            }
            links[cur].next = (uint16_t)i;
            links[(uint16_t)i].next = 0xffff;
        }
    }
    return this;
}
}   // namespace ns_TESTopic_InfoTree_ctor

// @f4 0x14061d340  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESTopic_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESTopic_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESTopic_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESTopic_dtor

// @f4 0x14061d440  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_dtor {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x14061d580  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESTopic_uint {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESTopic_uint(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESTopic_uint(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESTopic_uint(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESTopic_uint

// @f4 0x14061d640  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TESTopic_BGSScene {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESTopic_BGSScene(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESTopic_BGSScene(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESTopic_BGSScene(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESTopic_BGSScene

// @f4 0x14061d770  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESTopic_78_dtor {
class TESTopic;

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
ConcreteFormFactory<TESTopic, 78>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(78);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESTopic_78_dtor

// @f4 0x14061d7c0  shared/tesforms/character/TESTopic.cpp:195
namespace ns_TESTopic_InfoTree_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* TESTopic_InfoTree_operator_new(size_t auiSize, uint32_t auiNodeCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiSize + static_cast<size_t>(auiNodeCount) * 4, 0, false);
}
}   // namespace ns_TESTopic_InfoTree_operator_new

// @f4 0x14061d810  shared/tesforms/character/TESTopic.cpp:198
namespace ns_TESTopic_InfoTree_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void TESTopic_InfoTree_operator_delete(void* apMem)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apMem, false);
}
}   // namespace ns_TESTopic_InfoTree_operator_delete

// @f4 0x14061d8f4
namespace ns_TESTopic_vector_deleting_dtor {
// src: reasoned from the two deleting destructor entries of TESTopic.
// Expose the deletion flags explicitly on both sides of the override.
class TopicForm : public TESForm
{
public:
    virtual void* TESTopic_scalar_deleting_dtor(unsigned int flags) = 0;
};

class TopicFullName
{
public:
    virtual void* TESTopic_scalar_deleting_dtor(unsigned int flags) = 0;
};

// src: PC_PDB_2019 0x14061d8f4
// src: RTTI TESTopic, secondary deleting destructor thunk
template <class Form, class FullName>
class TopicDeletion : public Form, public FullName
{
public:
    TopicDeletion() {}
    virtual void* TESTopic_scalar_deleting_dtor(unsigned int flags);
};
template TopicDeletion<TopicForm, TopicFullName>::TopicDeletion();
}   // namespace ns_TESTopic_vector_deleting_dtor

// @f4 0x14061d900
namespace ns_BSSimpleList_TESTopic_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSSimpleList_TESTopic_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSSimpleList_TESTopic_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSSimpleList_TESTopic_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSSimpleList_TESTopic_scalar_deleting_dtor

// @f4 0x14061d960
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopic_BSTScatterTableDefaultKVStorage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESTopic_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESTopic_BSTScatterTableDefaultKVStorage

// @f4 0x14061d9b0
namespace ns_ConcreteFormFactory_TESTopic_78_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESTopic_78_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESTopic; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESTopic(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESTopic_78_vftable;
    IFormFactory_UnregisterFormFactory(78);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESTopic_78_scalar_deleting_dtor

// @f4 0x14061da20
namespace ns_TESTopic_InfoTree_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESTopic_InfoTree_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_TESTopic_InfoTree_scalar_deleting_dtor

// @f4 0x14061da70
namespace ns_TESTopic_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESTopic_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESTopic_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESTopic_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESTopic_scalar_deleting_dtor

// @f4 0x14061dad0  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESTopicInfo_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}

// @f4 0x14061db30  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Add {
void** BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x14061db60  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_TESTopic_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_TESTopic_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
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
}   // namespace ns_BSSimpleList_TESTopic_AddHead

// @f4 0x14061dc00  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESTopic_AddTail {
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

    void BSSimpleList_TESTopic_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_TESTopic_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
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
}   // namespace ns_BSSimpleList_TESTopic_AddTail

// @f4 0x14061dcd0  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_TESTopicInfo_BSTArrayHeapAllocator_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x14061dd10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopic_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESTopic_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESTopic_BSTScatterTableDefaultKVStorage

// @f4 0x14061dd60  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x14061ddd0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool abFreeMemory)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, abFreeMemory);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, abFreeMemory);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (abFreeMemory) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x14061df20  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x14061dfd0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESTopic_78_Create {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void TESTopic_ctor(void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ConcreteFormFactory_TESTopic_78_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 120, 0, 0);
    if (result != 0) {
        TESTopic_ctor(result, DT_PLAYERDIALOGUE);
    }
}
}   // namespace ns_ConcreteFormFactory_TESTopic_78_Create

// @f4 0x14061e020  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESTopic_uint(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x14061e0c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESTopic_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_TESTopic_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESTopic_2

// @f4 0x14061e120  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TESTopic_uint {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_TESTopic_uint(uint8_t* self, const uint64_t* aKey, uint32_t* aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *aKey;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESTopic_uint

// @f4 0x14061e1c0  shared/tesforms/character/TESTopic.h:445
namespace ns_TESTopic_GetFormEditorIDLength {
struct TESTopic;

struct TESTopic
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

int BSFixedString_QLength(void*);

void TESTopic_GetFormEditorIDLength(TESTopic* apArg1)
{
    BSFixedString_QLength(&apArg1->m70);
}
}   // namespace ns_TESTopic_GetFormEditorIDLength

// @f4 0x14061e1d0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESTopic_78_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESTopic;

const ENUM_FORM_ID kDIAL = static_cast<ENUM_FORM_ID>(0x4E);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESTopic, kDIAL>*)
{
    return kDIAL;
}
}   // namespace ns_ConcreteFormFactory_TESTopic_78_GetFormID

// @f4 0x14061e1e0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESTopic_78_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESTopic_78_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESTopic_78_GetFormName

// @f4 0x14061e1f0  shared/tesforms/character/TESTopicInfo.h:288
namespace ns_TESTopicInfo_GetInfoIndex {
struct TESTopicInfo {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pParentTopic;
    uint64_t pResetGlobal;
    uint64_t pDataInfo;
    uint64_t objConditions;
    uint16_t iInfoIndex;
    unsigned int GetInfoIndex();
};

unsigned int TESTopicInfo::GetInfoIndex() {
    return iInfoIndex;
}
}   // namespace ns_TESTopicInfo_GetInfoIndex

// @f4 0x14061e200  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_DialogueItem_GetItem(void* self) { return self; }

// @f4 0x14061e210  bscore/BSSimpleList.inl:80
namespace ns_BSSimpleList_TESTopic_GetItem {
// Returns the object itself.
void* BSSimpleList_TESTopic_GetItem(void* self) { return self; }
}   // namespace ns_BSSimpleList_TESTopic_GetItem

// @f4 0x14061e220  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopic_uint {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESTopic_uint(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESTopic_uint

// @f4 0x14061e2b0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESTopic_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_TESTopic_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESTopic_Hash

// @f4 0x14061e340  bscore/BSTArray.inl:745
namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_DialogueResponse_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_Insert

// @f4 0x14061e3b0  game/dialogue/DialogueItem.h:72
namespace ns_DialogueItem_InsertResponse {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void DialogueItem_InsertResponse(uint64_t self, uint64_t apResponse)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((self + 16), reinterpret_cast<uintptr_t>(&localState1), value2, value1, 0, 8);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self);
    if (value6 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value6) = apResponse;
    return;
}
}   // namespace ns_DialogueItem_InsertResponse

// @f4 0x14061e410  bscore/BSTArray.inl:1024
namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_DialogueResponse_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_DialogueResponse_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_DialogueResponse_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x14061e4d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopic_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESTopic_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopic_uint

// @f4 0x14061e4e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopic_BGSScene {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESTopic_BGSScene()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESTopic_BGSScene

// @f4 0x14061e4f0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_PageEnd {
// An object with an embedded member at offset 0x100.
struct Object {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_PageEnd();
};

// Returns the address of the embedded member at 0x100.
void* Object::BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_PageEnd()
{
    return unk100;
}
}   // namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x14061e500  bscore/BSTObjectArena.h:68
void* BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x14061e510  shared/tesforms/character/TESTopic.h:230
namespace ns_TESTopic_QDoAllBeforeRepeating {
struct TESTopic
{
    signed char unk00;
    signed char unk01;
    signed char unk02;
    signed char unk03;
    signed char unk04;
    signed char unk05;
    signed char unk06;
    signed char unk07;
    signed char unk08;
    signed char unk09;
    signed char unk0a;
    signed char unk0b;
    signed char unk0c;
    signed char unk0d;
    signed char unk0e;
    signed char unk0f;
    signed char unk10;
    signed char unk11;
    signed char unk12;
    signed char unk13;
    signed char unk14;
    signed char unk15;
    signed char unk16;
    signed char unk17;
    signed char unk18;
    signed char unk19;
    signed char cFormType;
    signed char unk1b;
    signed char unk1c;
    signed char unk1d;
    signed char unk1e;
    signed char unk1f;
    signed char unk20;
    signed char unk21;
    signed char unk22;
    signed char unk23;
    signed char unk24;
    signed char unk25;
    signed char unk26;
    signed char unk27;
    signed char unk28;
    signed char unk29;
    signed char unk2a;
    signed char unk2b;
    signed char unk2c;
    signed char unk2d;
    signed char unk2e;
    signed char unk2f;
    signed char m_Data_cFlags;
    int QDoAllBeforeRepeating() const;
};
int TESTopic::QDoAllBeforeRepeating() const
{
    return m_Data_cFlags & 0x1;
}
}   // namespace ns_TESTopic_QDoAllBeforeRepeating

// @f4 0x14061e520  shared/tesforms/character/TESTopicInfo.h:381
namespace ns_TESTopicInfo_QDoAllBeforeRepeating {
// Reasoned: true while bit 11 of the 16-bit flags at 0x44 is clear.
struct TESTopicInfo
{
    bool TESTopicInfo_QDoAllBeforeRepeating() const;
    bool IsBit11() const { return bit11 ? true : false; }

    uint8_t  unk00[0x44];
    uint16_t unkLow : 11; // 0x44
    uint16_t bit11 : 1;
    uint16_t unkHigh : 4;
};

bool TESTopicInfo::TESTopicInfo_QDoAllBeforeRepeating() const
{
    return IsBit11() ? false : true;
}
}   // namespace ns_TESTopicInfo_QDoAllBeforeRepeating

// @f4 0x14061e530  bscore/BSTObjectArena.h:157
class NiAVObject {
public:
    bool BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_QEmpty()
{
    return flags == 0;
}

// @f4 0x14061e540  shared/tesforms/character/TESTopic.cpp:204
namespace ns_TESTopic_InfoTree_QFirstChild {
struct Entry
{
    unsigned short first;
    unsigned short second;
};

// src: reasoned - reads the second 16-bit field after the leading entry.
unsigned short GetEntrySecondValue(const Entry* entries, unsigned short ausNode)
{
    return entries[static_cast<unsigned __int64>(ausNode) + 1].second;
}
}   // namespace ns_TESTopic_InfoTree_QFirstChild

// @f4 0x14061e550  shared/tesforms/character/TESTopic.cpp:211
namespace ns_TESTopic_InfoTree_QFirstRoot {
struct InfoTree {
    uint16_t Roots_usLeft;
    uint16_t Roots_usRight;
    unsigned int QFirstRoot();
};

unsigned int InfoTree::QFirstRoot() {
    return Roots_usRight;
}
}   // namespace ns_TESTopic_InfoTree_QFirstRoot

// @f4 0x14061e560  shared/tesforms/character/BGSDialogueBranch.h:109
namespace ns_BGSDialogueBranch_QFlagIsSet {
// An object with a 32-bit set of flags at +0x20.
class TESFileArray;
struct BGSDialogueBranch
{
	void* unk00;           // 00
	TESFileArray* SourceFiles;           // 08
	void* unk10;           // 10
	void* unk18;           // 18
	unsigned int uiFlags;  // 20

	bool BGSDialogueBranch_QFlagIsSet(unsigned int a_bit) const;
};

// True when flag number a_bit is set.
bool BGSDialogueBranch::BGSDialogueBranch_QFlagIsSet(unsigned int aeFlag) const
{
	return (uiFlags & (1u << aeFlag)) ? true : false;
}
}   // namespace ns_BGSDialogueBranch_QFlagIsSet

// @f4 0x14061e570  shared/tesforms/character/TESTopicInfo.h:435
// Reasoned: bit 15 of the 16-bit flags at 0x44.
struct TESTopicInfo_QHasSaidOnceBeforeRepeat_Object
{
    bool IsTop() const { return top ? true : false; }
    bool TESTopicInfo_QHasSaidOnceBeforeRepeat() const;

    uint8_t  unk00[0x44];
    uint16_t unkLow : 15; // 0x44
    uint16_t top : 1;
};

bool TESTopicInfo_QHasSaidOnceBeforeRepeat_Object::TESTopicInfo_QHasSaidOnceBeforeRepeat() const
{
    return IsTop();
}

// @f4 0x14061e580  shared/tesforms/character/TESTopicInfo.h:407
namespace ns_TESTopicInfo_QHasTimeUntilReset {
// src: reasoned name
class TESGlobal;
struct TESTopicInfo {
    char unknown000[0x28];
    TESGlobal* pResetGlobal;
    char unknown030[0x16];
    uint16_t m_Data_usTimeUntilReset;

    bool TESTopicInfo_QHasTimeUntilReset() const;
};

// True when the object has a count or data.
bool TESTopicInfo::TESTopicInfo_QHasTimeUntilReset() const
{
    return m_Data_usTimeUntilReset != 0 || pResetGlobal != 0;
}
}   // namespace ns_TESTopicInfo_QHasTimeUntilReset

// @f4 0x14061e5a0  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_TESTopic_unsigned_int_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESTopic_unsigned_int_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESTopic_unsigned_int_QKey

// @f4 0x14061e5b0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESTopic(void* self) { return self; }

// @f4 0x14061e5c0  shared/tesforms/character/TESTopic.cpp:123
namespace ns_TESTopic_InfoTree_Node_QLeft {
struct Node
{
    uint16_t usLeft; // 0x00
    uint32_t QLeft() const;
};

// Returns the 16-bit field at offset 0x0.
uint32_t Node::QLeft() const
{
    return usLeft;
}
}   // namespace ns_TESTopic_InfoTree_Node_QLeft

// @f4 0x14061e5d0  shared/tesforms/character/TESTopic.cpp:142
namespace ns_TESTopic_InfoTree_QNodeA {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* TESTopic_InfoTree_QNodeA(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_TESTopic_InfoTree_QNodeA

// @f4 0x14061e5e0  shared/tesforms/character/TESTopic.cpp:139
namespace ns_TESTopic_InfoTree_QNodeA_2 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* TESTopic_InfoTree_QNodeA_2(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_TESTopic_InfoTree_QNodeA_2

// @f4 0x14061e5f0  shared/tesforms/character/TESTopic.cpp:125
namespace ns_TESTopic_InfoTree_Node_QRight {
struct Node {
    uint16_t usLeft;
    uint16_t usRight;
    unsigned int QRight();
};

unsigned int Node::QRight() {
    return usRight;
}
}   // namespace ns_TESTopic_InfoTree_Node_QRight

// @f4 0x14061e600  shared/tesforms/character/TESTopic.cpp:207
namespace ns_TESTopic_InfoTree_QSibling {
struct Entry
{
    unsigned short first;
    unsigned short second;
};

// src: reasoned - reads the first 16-bit field after the leading entry.
unsigned short GetEntryFirstValue(const Entry* entries, unsigned short ausNode)
{
    return entries[static_cast<unsigned __int64>(ausNode) + 1].first;
}
}   // namespace ns_TESTopic_InfoTree_QSibling

// @f4 0x14061e610  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_QSize {
struct Object
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

// Returns the 32-bit field at offset 0x38.
uint32_t BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_QSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x14061e620  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESTopic_uint {
extern void* BSTScatterTableKernel_deadbeef_TESTopic_uint;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437178f4.
void* BSTScatterTableKernel_QTerminatorAddr_TESTopic_uint()
{
    return &BSTScatterTableKernel_deadbeef_TESTopic_uint;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESTopic_uint

// @f4 0x14061e630  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_TESTopic_BGSScene;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437178f0.
void* BSTScatterTableKernel_QTerminatorAddr_BGSScene()
{
    return &BSTScatterTableKernel_deadbeef_TESTopic_BGSScene;
}

// @f4 0x14061e640  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESTopic_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESTopic_unsigned_int_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESTopic_unsigned_int_QValue

// @f4 0x14061e650  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESTopic_uint {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESTopic_uint(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESTopic_uint

// @f4 0x14061e660  bscore/BSRandom.h:66
void BSRandom_UnsignedInt_uint_2();

void RandomUnsignedInt(void)
{
    BSRandom_UnsignedInt_uint_2();
    return;
}

// @f4 0x14061e670  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TESTopic_uint {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESTopic_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TESTopic_uint();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TESTopic_uint() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESTopic_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESTopic_uint

// @f4 0x14061e780  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESTopic_Remove {
struct ListNode {
    void* item;
    ListNode* next;
};

void BSSimpleList_TESTopic_dtor(ListNode* node);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void BSSimpleList_TESTopic_Remove(ListNode* list, void** itemPointer, NodeCallback apDeallocateFn, void* apArg)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn) {
                apDeallocateFn(second, apArg);
                return;
            }
            BSSimpleList_TESTopic_dtor(second);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (apDeallocateFn) {
            apDeallocateFn(node, apArg);
            return;
        }
        BSSimpleList_TESTopic_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
}
}   // namespace ns_BSSimpleList_TESTopic_Remove

// @f4 0x14061e8b0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESTopic_uint {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_AlwaysMatchFunctor(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESTopic_uint(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_AlwaysMatchFunctor(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESTopic_uint

// @f4 0x14061e900  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESTopic_BSTScatterTableDefaultKVStorage {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESTopic_BSTScatterTableDefaultKVStorage(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESTopic_BSTScatterTableDefaultKVStorage

// @f4 0x14061e920  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESTopic_RemoveAll {

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* BSSimpleList_TESTopic_scalar_deleting_dtor(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void BSSimpleList_TESTopic_RemoveAll(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (apDeallocateFn != NULL)
            apDeallocateFn(list->head, apArg);
        else if (list->head != NULL)
            BSSimpleList_TESTopic_scalar_deleting_dtor(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace ns_BSSimpleList_TESTopic_RemoveAll

// @f4 0x14061e9b0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESTopic_RemoveHead {
extern "C" void BSSimpleList_TESTopic_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
};

struct List {
    Node* head;
    Node* tail;
};

extern "C" void BSSimpleList_TESTopic_RemoveHead(List* self, void (*apDeallocateFn)(void*, void*), void* apArg)
{
    Node* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (apDeallocateFn != nullptr) {
            apDeallocateFn(node, apArg);
            return;
        }
        BSSimpleList_TESTopic_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace ns_BSSimpleList_TESTopic_RemoveHead

// @f4 0x14061ea30  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x14061eab0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESTopic_uint {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_AlwaysMatchFunctor(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_TESTopic_uint(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_TESTopic_AlwaysMatchFunctor(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESTopic_uint

// @f4 0x14061eb00  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x14061ebb0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESTopic_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESTopic_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESTopic_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESTopic_uint(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESTopic_BSTScatterTableHeapAllocator

// @f4 0x14061ed00  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESTopic_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESTopic_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESTopic_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESTopic_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESTopic_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESTopic_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESTopic_uint_BSTScatterTableHeapAllocator

// @f4 0x14061ee60  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_TESTopicInfo_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1429d83f0  shared/tesforms/character/TESTopic.cpp:238
namespace ns_init_TESTopic_AllTopicInSceneMap {
extern uint8_t atexit_TESTopic_AllTopicInSceneMap;
void* atexit_atonexit(void*);

void* init_TESTopic_AllTopicInSceneMap(void) {
    return atexit_atonexit(&atexit_TESTopic_AllTopicInSceneMap);
}
}   // namespace ns_init_TESTopic_AllTopicInSceneMap

// @f4 0x1429d8400  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopic {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopic();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopic() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopic);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTopic

// @f4 0x1429d8430  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTopic {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTopic(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTopic

// @f4 0x1429d8440  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopic {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopic;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopic(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopic

// @f4 0x1429d8450  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTopic {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTopic;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTopic(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTopic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTopic

// @f4 0x1429d8460  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopic {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopic;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopic(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopic

// @f4 0x1429d8470  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTopic {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTopic;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTopic(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTopic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTopic

// @f4 0x1429d8480  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopic {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopic;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopic(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopic

// @f4 0x1429d8490  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESTopic {
extern float DEG_1_TESTopic;
extern float real_41700000;
extern float DEG_15_TESTopic;

void init_DEG_15_TESTopic()
{
	DEG_15_TESTopic = real_41700000 * DEG_1_TESTopic;
}
}   // namespace ns_init_DEG_15_TESTopic

// @f4 0x1429d84b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESTopic {
extern float DEG_TO_RAD_TESTopic;
extern float DEG_1_TESTopic;

void init_DEG_1_TESTopic()
{
    DEG_1_TESTopic = DEG_TO_RAD_TESTopic;
}
}   // namespace ns_init_DEG_1_TESTopic

// @f4 0x1429d84d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESTopic[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESTopic()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESTopic, 0);
}

// @f4 0x1429d84e0  shared/tesforms/character/TESTopic.cpp:481
extern uint8_t atexit_OldFileFormIDMap;
void* atexit_atonexit(void*);

void* init_OldFileFormIDMap(void) {
    return atexit_atonexit(&atexit_OldFileFormIDMap);
}

// @f4 0x1429d8550  shared/tesforms/character/TESTopic.cpp:68
namespace ns_init_cResult {
void atexit_cResult();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_cResult()
{
    atexit_atonexit(atexit_cResult);
}
}   // namespace ns_init_cResult

// @f4 0x1429d8560  shared/tesforms/character/TESTopic.cpp:69
namespace ns_init_cSoundFile {
void atexit_cSoundFile();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_cSoundFile()
{
    atexit_atonexit(atexit_cSoundFile);
}
}   // namespace ns_init_cSoundFile

// @f4 0x1429d8570  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTopic {
extern float fHk2BSScaleSC_TESTopic;
extern float fBS2HkScaleSC_TESTopic;

float init_bhkConvert_fBS2HkScaleSC_TESTopic()
{
    fBS2HkScaleSC_TESTopic = 1.0f / fHk2BSScaleSC_TESTopic;
    return 1.0f / fHk2BSScaleSC_TESTopic;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTopic

// @f4 0x1429d8590  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTopic {
extern float DEG_15_TESTopic;
extern float fMaxAngleToConsiderForwardC_TESTopic;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTopic()
{
    fMaxAngleToConsiderForwardC_TESTopic = DEG_15_TESTopic;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTopic

// @f4 0x1429d85b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESTopic {
extern float DEG_1_TESTopic;
extern float fSmallAngleS_TESTopic;

void init_Movement_Constants_fSmallAngleS_TESTopic()
{
    fSmallAngleS_TESTopic = DEG_1_TESTopic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESTopic

// @f4 0x1429d85d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTopic {
extern float DEG_1_TESTopic;
extern float fSmallAngleSpeedS_TESTopic;

void init_Movement_Constants_fSmallAngleSpeedS_TESTopic()
{
    fSmallAngleSpeedS_TESTopic = DEG_1_TESTopic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTopic

// @f4 0x1429d85f0  shared/tesforms/character/TESTopic.cpp:231
namespace ns_init_sDefaultPlayerAddressDisplayMiss {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sDefaultPlayerAddressDisplayMiss[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sDefaultPlayerAddressDisplayMiss();
int atexit_atonexit(void (*callback)());

// src: string sDefaultPlayerAddressDisplayMiss; registers the game setting and its exit handler.
int RegisterSDefaultPlayerAddressDisplayMiss() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sDefaultPlayerAddressDisplayMiss);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sDefaultPlayerAddressDisplayMiss);
}
}   // namespace ns_init_sDefaultPlayerAddressDisplayMiss

// @f4 0x1429d8650  shared/tesforms/character/TESTopic.cpp:229
namespace ns_init_sDefaultPlayerAddressDisplayMr {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sDefaultPlayerAddressDisplayMr[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sDefaultPlayerAddressDisplayMr();
int atexit_atonexit(void (*callback)());

// src: string sDefaultPlayerAddressDisplayMr; registers the game setting and its exit handler.
int RegisterSDefaultPlayerAddressDisplayMr() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sDefaultPlayerAddressDisplayMr);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sDefaultPlayerAddressDisplayMr);
}
}   // namespace ns_init_sDefaultPlayerAddressDisplayMr

// @f4 0x1429d86b0  shared/tesforms/character/TESTopic.cpp:232
namespace ns_init_sDefaultPlayerAddressFileMiss {
// init_sDefaultPlayerAddressFileMiss: static initialiser. With the thread's context value set to 0x63 it builds the
// object, registers sDefaultPlayerAddressFileMiss with the registry, then schedules the matching cleanup at exit.

extern __declspec(thread) unsigned int etMemContextS;

class Registry
{
public:
    virtual void Unk_00();
    virtual void Register(void* a_entry);
};

extern Registry* SettingT_GameSettingCollection_pCollection;
extern unsigned char sDefaultPlayerAddressFileMiss[];

void SettingT_GameSettingCollection_InitCollection();
void atexit_sDefaultPlayerAddressFileMiss();
int atexit_atonexit(void (*a_function)());

int init_sDefaultPlayerAddressFileMiss()
{
    unsigned int saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sDefaultPlayerAddressFileMiss);
    etMemContextS = saved;
    return atexit_atonexit(atexit_sDefaultPlayerAddressFileMiss);
}
}   // namespace ns_init_sDefaultPlayerAddressFileMiss

// @f4 0x1429d8710  shared/tesforms/character/TESTopic.cpp:230
namespace ns_init_sDefaultPlayerAddressFileMr {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sDefaultPlayerAddressFileMr[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sDefaultPlayerAddressFileMr();
int atexit_atonexit(void (*callback)());

// src: string sDefaultPlayerAddressFileMr; registers the game setting and its exit handler.
int RegisterSDefaultPlayerAddressFileMr() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sDefaultPlayerAddressFileMr);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_sDefaultPlayerAddressFileMr);
}
}   // namespace ns_init_sDefaultPlayerAddressFileMr

// @f4 0x1429d87d0  shared/tesforms/character/TESTopic.cpp:227
namespace ns_init_sTopicFactory {
extern unsigned char sTopicFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sTopicFactory();

void init_sTopicFactory()
{
    IFormFactory_RegisterFormFactory(0x4e, sTopicFactory);
    atexit_atonexit(atexit_sTopicFactory);
}
}   // namespace ns_init_sTopicFactory

// @f4 0x1429d8800  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESTopic {
extern float fBS2HkScaleSC_TESTopic;
extern float vBS2HkScaleSC_TESTopic;
extern float vBS2HkScaleSC_m128_f32_1_TESTopic;
extern float vBS2HkScaleSC_m128_f32_2_TESTopic;

void init_bhkConvert_vBS2HkScaleSC_TESTopic()
{
	vBS2HkScaleSC_TESTopic = fBS2HkScaleSC_TESTopic;
	vBS2HkScaleSC_m128_f32_1_TESTopic = fBS2HkScaleSC_TESTopic;
	vBS2HkScaleSC_m128_f32_2_TESTopic = fBS2HkScaleSC_TESTopic;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESTopic

// @f4 0x1429d8830  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESTopic {
extern float fHk2BSScaleSC_TESTopic;
extern float vHk2BSScaleSC_TESTopic;
extern float vHk2BSScaleSC_m128_f32_1_TESTopic;
extern float vHk2BSScaleSC_m128_f32_2_TESTopic;

void init_bhkConvert_vHk2BSScaleSC_TESTopic()
{
	vHk2BSScaleSC_TESTopic = fHk2BSScaleSC_TESTopic;
	vHk2BSScaleSC_m128_f32_1_TESTopic = fHk2BSScaleSC_TESTopic;
	vHk2BSScaleSC_m128_f32_2_TESTopic = fHk2BSScaleSC_TESTopic;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESTopic

// @f4 0x142b6f960
namespace ns_atexit_TESTopic_AllTopicInSceneMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTopic_AllTopicInSceneMap_at_8;
void BSTScatterTableBase_dtor_TESTopic_BGSScene(void *object);

void atexit_TESTopic_AllTopicInSceneMap() { BSTScatterTableBase_dtor_TESTopic_BGSScene(&TESTopic_AllTopicInSceneMap_at_8); }
}   // namespace ns_atexit_TESTopic_AllTopicInSceneMap

// @f4 0x142b6f970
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

// @f4 0x142b6f9d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTopic

// @f4 0x142b6f9e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTopic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTopic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTopic

// @f4 0x142b6f9f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTopic

// @f4 0x142b6fa00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTopic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTopic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTopic

// @f4 0x142b6fa10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTopic

// @f4 0x142b6fa20
namespace ns_atexit_OldFileFormIDMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OldFileFormIDMap_at_8;
void BSTScatterTableBase_dtor_TESTopic_uint(void *object);

void atexit_OldFileFormIDMap() { BSTScatterTableBase_dtor_TESTopic_uint(&OldFileFormIDMap_at_8); }
}   // namespace ns_atexit_OldFileFormIDMap

// @f4 0x142b6fa70
namespace ns_atexit_cResult {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* cResult;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_cResult()
{
    void* rbx = cResult;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        cResult = 0;
    }
}
}   // namespace ns_atexit_cResult

// @f4 0x142b6fad0
namespace ns_atexit_cSoundFile {
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* cSoundFile;

// Returns the global block to the memory pool and clears the pointer.
void atexit_cSoundFile()
{
    void* block = cSoundFile;
    if (block) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
        cSoundFile = 0;
    }
}
}   // namespace ns_atexit_cSoundFile

// @f4 0x142b6fb30
namespace ns_atexit_sDefaultPlayerAddressDisplayMiss {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sDefaultPlayerAddressDisplayMiss" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sDefaultPlayerAddressDisplayMiss;

void SettingDestructor_sDefaultPlayerAddressDisplayMiss()
{
    sDefaultPlayerAddressDisplayMiss = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sDefaultPlayerAddressDisplayMiss);

    Setting_dtor(&sDefaultPlayerAddressDisplayMiss);
}
}   // namespace ns_atexit_sDefaultPlayerAddressDisplayMiss

// @f4 0x142b6fb70
namespace ns_atexit_sDefaultPlayerAddressDisplayMr {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sDefaultPlayerAddressDisplayMr" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sDefaultPlayerAddressDisplayMr;

void SettingDestructor_sDefaultPlayerAddressDisplayMr()
{
    sDefaultPlayerAddressDisplayMr = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sDefaultPlayerAddressDisplayMr);

    Setting_dtor(&sDefaultPlayerAddressDisplayMr);
}
}   // namespace ns_atexit_sDefaultPlayerAddressDisplayMr

// @f4 0x142b6fbb0
namespace ns_atexit_sDefaultPlayerAddressFileMiss {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sDefaultPlayerAddressFileMiss" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sDefaultPlayerAddressFileMiss;

void SettingDestructor_sDefaultPlayerAddressFileMiss()
{
    sDefaultPlayerAddressFileMiss = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sDefaultPlayerAddressFileMiss);

    Setting_dtor(&sDefaultPlayerAddressFileMiss);
}
}   // namespace ns_atexit_sDefaultPlayerAddressFileMiss

// @f4 0x142b6fbf0
namespace ns_atexit_sDefaultPlayerAddressFileMr {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sDefaultPlayerAddressFileMr" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sDefaultPlayerAddressFileMr;

void SettingDestructor_sDefaultPlayerAddressFileMr()
{
    sDefaultPlayerAddressFileMr = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sDefaultPlayerAddressFileMr);

    Setting_dtor(&sDefaultPlayerAddressFileMr);
}
}   // namespace ns_atexit_sDefaultPlayerAddressFileMr
