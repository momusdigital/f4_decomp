// Functions of shared/tesforms/character/BGSTopicSubtypeUnion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include <new>
#include "BSTArray.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "types/TESTopic.h"
#include "types/TESTopicInfo.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSKeyword.h"
#include "types/BGSStoryTeller.h"
#include "types/DialogueItem.h"
#include "types/BGSTopicSubtypeUnion.h"

// @f4 0x1405a0e50  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:40
struct Record
{
    unsigned int first;
    unsigned int second;
};

// src: reasoned - clears both record fields and returns the record.
Record* ClearRecordFields(Record* record)
{
    record->first = 0;
    record->second = 0;
    return record;
}

// @f4 0x1405a0e60  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:45
// The object whose leading two 32-bit fields this function clears.
struct UnkPairHolder
{
    int32_t unk00;     // 00
    int32_t unk04;     // 04
};

void BGSTopicSubtypeUnion_dtor(UnkPairHolder* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
}

// @f4 0x1405a0e70  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:196
namespace ns_BGSTopicSubtypeUnion_GetTopicInfo {
// addr: 0x1405a0e70
// src: Fallout 4 0x1405a0e70


struct SubtypeData
{
    int type;
    int pad[9];
};


extern SubtypeData pTopicSubtypeData_0_eType[];
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

TESForm* TESForm_GetFormByNumericID(unsigned int id);
TESTopicInfo* TESTopic_GetMatchingInfo_TESTopicInfo(
    const TESTopic* topic,
    bool& dispositionFailure,
    TESObjectREFR* speaker,
    TESObjectREFR* talkTarget,
    bool flag,
    TESTopic* p5,
    BSSimpleList<DialogueItem*>* p6,
    TESTopicInfo* p7);
TESTopicInfo* BGSStoryTeller_GetRunningQuestTopicInfo(
    BGSStoryTeller* storyTeller,
    int type,
    int subtype,
    TESObjectREFR* speaker,
    TESObjectREFR* talkTarget,
    TESTopic* topic,
    BGSDialogueBranch* branch,
    BGSKeyword* keyword);

TESTopicInfo* BGSTopicSubtypeUnion_GetTopicInfo(
    const BGSTopicSubtypeUnion* self,
    TESObjectREFR* apSpeaker,
    TESObjectREFR* apTalkTarget,
    bool& arbDispositionFailureOut)
{
    TESTopicInfo* result = nullptr;
    arbDispositionFailureOut = false;

    if (self->eMode == BGSTopicSubtypeUnion::TOPIC_MODE_SPECIFIC)
    {
        TESTopic* topic = (TESTopic*)TESForm_GetFormByNumericID(self->uiSpecificTopicID);
        if (topic)
        {
            result = TESTopic_GetMatchingInfo_TESTopicInfo(topic, arbDispositionFailureOut, apSpeaker, apTalkTarget, false, nullptr, nullptr, nullptr);
        }
    }
    else
    {
        int subtype = self->eGeneralTopicSubtype;
        int type = (subtype < 0x7d) ? pTopicSubtypeData_0_eType[subtype].type : 8;
        result = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, type, subtype, apSpeaker, apTalkTarget, nullptr, nullptr, nullptr);
    }

    return result;
}
}   // namespace ns_BGSTopicSubtypeUnion_GetTopicInfo

// @f4 0x1405a0f30  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:185
namespace ns_BGSTopicSubtypeUnion_QTopicSpecific {

extern "C" void* TESForm_GetFormByNumericID(uint32_t val);

extern "C" void* BGSTopicSubtypeUnion_QTopicSpecific(const BGSTopicSubtypeUnion* self)
{
    if (self->eMode == BGSTopicSubtypeUnion::TOPIC_MODE_SPECIFIC)
    {
        return TESForm_GetFormByNumericID(self->eGeneralTopicSubtype);
    }
    return 0;
}
}   // namespace ns_BGSTopicSubtypeUnion_QTopicSpecific

// @f4 0x1405a0f50  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:56
uint32_t BGSTopicSubtypeUnion_SetTopic(uint64_t self, uint64_t apTopic)
{
    *reinterpret_cast<uint32_t*>(self) = 0;
    if (apTopic == 0) {
        *reinterpret_cast<uint32_t*>(self + 0x4) = 0;
        return 0;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(apTopic + 0x14);
    *reinterpret_cast<uint32_t*>(self + 0x4) = value2;
    return value2;
}

// @f4 0x1405a0f70  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:67
// A 32-bit kind at +0x0 and a 32-bit value at +0x4.
struct KindAndValue
{
	int m_kind;   // 00
	int m_value;  // 04

	void BGSTopicSubtypeUnion_SetTopicSubtype(int a_value);
};

// Sets the kind to 1 and stores the value.
void KindAndValue::BGSTopicSubtypeUnion_SetTopicSubtype(int a_value)
{
	m_kind = 1;
	m_value = a_value;
}

// @f4 0x1405a0f80  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:170
namespace ns_BGSTopicSubtypeUnion_GetDescription {
class BSString;
int FormatBSString(BSString* out, const char* format, ...);

struct Entry
{
    const char* name;
    char pad[0x20];
};

struct TESTopic
{
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetName();
};

extern const char str_s[];
extern Entry pTopicSubtypeData[];

TESTopic* TESForm_GetFormByNumericID(uint32_t id);

struct BGSTopicSubtypeUnion
{
    int eMode;
    int index;

    int BGSTopicSubtypeUnion_GetDescription(BSString* out);
};

int BGSTopicSubtypeUnion::BGSTopicSubtypeUnion_GetDescription(BSString* arBuf)
{
    if (eMode == 0) {
        TESTopic* object = TESForm_GetFormByNumericID(index);
        const char* name = object ? object->GetName() : "NONE";
        return FormatBSString(arBuf, str_s, name);
    }
    return FormatBSString(arBuf, "(%s)", pTopicSubtypeData[index].name);
}
}   // namespace ns_BGSTopicSubtypeUnion_GetDescription

// @f4 0x1405a1010  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:74
// Does nothing (an empty override or callback).
void BGSTopicSubtypeUnion_InitItem()
{
}

// @f4 0x1405a1020  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:134
struct LoadBuffer;

struct SerializedReference
{
    uint8_t kind;
    uint32_t id;
};

struct FormReference
{
    uint32_t kind;
    uint32_t id;

    void BGSTopicSubtypeUnion_Load(LoadBuffer* buffer);
};

void TESFile_GetChunkData_uint(LoadBuffer* buffer, void* destination, uint32_t size);
void TESForm_AddCompileIndex(uint32_t* id, LoadBuffer* buffer);
uint32_t TESTopic_GetDialogueSubtypeFrom4CC(uint32_t id);

void FormReference::BGSTopicSubtypeUnion_Load(LoadBuffer* buffer)
{
    SerializedReference record = {};
    TESFile_GetChunkData_uint(buffer, &record, sizeof(record));
    kind = record.kind;
    if (kind == 0)
    {
        id = record.id;
        if (id)
        {
            TESForm_AddCompileIndex(&id, buffer);
        }
    }
    else
    {
        id = TESTopic_GetDialogueSubtypeFrom4CC(record.id);
        if (id == 0x7d)
        {
            id = 0;
        }
    }
}

// @f4 0x1405a10a0  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:104
namespace ns_BGSTopicSubtypeUnion_Copy {

struct OutputData
{
    uint32_t status;
    uint32_t value;
};

struct LookupResult
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
};

extern LookupResult* TESForm_GetFormByNumericID(uint32_t value);

void BGSTopicSubtypeUnion_Copy(OutputData* output, const BGSTopicSubtypeUnion* apOther)
{
    uint32_t kind = apOther->eMode;
    if (kind == 0)
    {
        LookupResult* found = TESForm_GetFormByNumericID(apOther->eGeneralTopicSubtype);
        output->status = 0;
        uint32_t resultValue = 0;
        if (found)
            resultValue = found->unknown014;
        output->value = resultValue;
        return;
    }
    uint32_t resultValue;
    if (kind == 1)
        resultValue = apOther->eGeneralTopicSubtype;
    else
        resultValue = 0x7d;
    output->status = 1;
    output->value = resultValue;
}
}   // namespace ns_BGSTopicSubtypeUnion_Copy

// @f4 0x1405a1100  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:114
struct Referenced;


Referenced* TESForm_GetFormByNumericID(uint32_t id);

bool BGSTopicSubtypeUnion::Compare(const BGSTopicSubtypeUnion* b) const
{
    uint32_t kind = eMode;
    bool result = kind != b->eMode;
    if (!result) {
        if (kind == 0) {
            Referenced* first = TESForm_GetFormByNumericID(eGeneralTopicSubtype);
            Referenced* second = b->eMode == 0 ? TESForm_GetFormByNumericID(b->eGeneralTopicSubtype) : 0;
            result = first != second;
        } else {
            result = eGeneralTopicSubtype != b->eGeneralTopicSubtype;
        }
    }
    return result;
}

// @f4 0x1405a1170  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:228
uint64_t BGSSaveGameBuffer_SaveDataEndian(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);
uint64_t BGSSaveGameBuffer_SaveFormID(uint64_t, uint32_t, uint32_t);

uint64_t BGSTopicSubtypeUnion_SaveGame(uint64_t self, uint64_t apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, self, 4, 4, 0);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self);
    if (!(value2 != 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x4);
        return BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, value3, 0);
    }
    const uint64_t callResult2 = BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, self + 0x4, 4, 4, 0);
    return callResult2;
}

// @f4 0x1405a11f0  shared/tesforms/character/BGSTopicSubtypeUnion.cpp:239
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);

uint64_t BGSTopicSubtypeUnion_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self, 4, 4);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self);
    if (!(value2 != 0)) {
        return BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, self + 0x4);
    }
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x4, 4, 4);
}
