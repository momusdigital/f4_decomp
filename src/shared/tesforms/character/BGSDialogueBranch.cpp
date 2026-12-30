// Functions of shared/tesforms/character/BGSDialogueBranch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdarg.h>
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "TESForm.h"
#include "shared/IFormFactory.h"
#include "types/TESTopic.h"
#include "types/BGSDialogueBranch.h"
#include "enums/DIALOGUE_TYPE.h"

// @f4 0x1405601f0  shared/tesforms/character/BGSDialogueBranch.cpp:28
namespace ns_BGSDialogueBranch_ctor {
struct BGSDialogueBranch
{
	void** pVtable;
	char pad08[0x12];
	unsigned char cFormType;
	char pad1b[0x5];
	unsigned int uiFlags;
	char pad24[0x4];
	unsigned __int64 pQuest;
	unsigned __int64 pStartingTopic;
	unsigned int eType;
};
extern void* BGSDialogueBranch_vftable[];
void TESForm_ctor(BGSDialogueBranch* apThis);

BGSDialogueBranch* BGSDialogueBranch_ctor(BGSDialogueBranch* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = BGSDialogueBranch_vftable;
	apThis->cFormType = 0x77;
	apThis->eType = DT_PLAYERDIALOGUE;
	apThis->pQuest = 0;
	apThis->pStartingTopic = 0;
	apThis->uiFlags = 1;
	return apThis;
}
}   // namespace ns_BGSDialogueBranch_ctor

// @f4 0x140560230  shared/tesforms/character/BGSDialogueBranch.cpp:38
namespace ns_BGSDialogueBranch_dtor {
class BGSDialogueBranch {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t InitializeData() = 0;
};
uint64_t TESForm_dtor(uint64_t);
uint64_t TESQuest_RemoveBranch(uint64_t, uint32_t, uint64_t);

extern unsigned char BGSDialogueBranch_vftable[];

uint64_t BGSDialogueBranch_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSDialogueBranch_vftable);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (!(value191 == 0)) {
        const uint32_t value281 = *reinterpret_cast<const uint32_t*>(self + 0x38);
        TESQuest_RemoveBranch(value191, value281, self);
    }
    reinterpret_cast<BGSDialogueBranch*>(self)->InitializeData();
    return TESForm_dtor(self);
}
}   // namespace ns_BGSDialogueBranch_dtor

// @f4 0x140560280  shared/tesforms/character/BGSDialogueBranch.cpp:47
namespace ns_BGSDialogueBranch_InitializeData {
// Sets a dialogue branch form's data to its defaults: flags 1, no quest, no starting topic.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class TESQuest;

// src: RTTI (BGSDialogueBranch)
class BGSDialogueBranch
{
public:
    void InitializeData();

    unsigned char unknown000[0x20];
    uint32_t flags;
    unsigned char unknown024[0x4];
    TESQuest* quest;
    TESTopic* startingTopic;
};

void BGSDialogueBranch::InitializeData()
{
    flags = 1;
    quest = 0;
    startingTopic = 0;
}
}   // namespace ns_BGSDialogueBranch_InitializeData

// @f4 0x1405602a0  shared/tesforms/character/BGSDialogueBranch.cpp:55
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void BGSDialogueBranch_ClearData(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s7();
    return;
}

// @f4 0x1405602b0  shared/tesforms/character/BGSDialogueBranch.cpp:61
namespace ns_BGSDialogueBranch_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_QNAM = 0x4D414E51,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_TNAM = 0x4D414E54,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};


extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();                                     // slot 8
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
    virtual void LoadBoundData(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID


class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void fn05();
    virtual void fn06();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class TESQuest : public TESForm
{
};

class TESTopic;

class BGSDialogueBranch : public TESForm
{
public:
    bool Load(TESFile* file);

    uint32_t m_flags;           // 20
    TESQuest* m_quest;          // 28
    TESTopic* m_startingTopic;  // 30
    uint32_t m_type;            // 38
};

// src: RTTI (BGSDialogueBranch vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSDialogueBranch::Load(TESFile* apFile)
{
    LoadForm(apFile);
    TESForm_SetInitialized(false);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->GetChunkData(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_DNAM:
            apFile->GetChunkData(&m_flags, 4);
            break;
        case CHUNK_QNAM: {
            uint32_t iid;
            apFile->GetChunkData(&iid, 4);
            m_quest = (TESQuest*)(uintptr_t)iid;
            iid = (uint32_t)(uintptr_t)m_quest;
            if (iid) {
                AddCompileIndex(iid, GetFile(-1));
                m_quest = dynamic_cast<TESQuest*>(TESForm_GetFormByNumericID(iid));
            }
            break;
        }
        case CHUNK_SNAM: {
            uint32_t iid = 0;
            apFile->GetChunkData(&iid, 4);
            m_startingTopic = (TESTopic*)(uintptr_t)iid;
            break;
        }
        case CHUNK_TNAM: {
            uint32_t type = 0;
            apFile->GetChunkData(&type, 4);
            m_type = type;
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSDialogueBranch_Load

// @f4 0x1405605a0  shared/tesforms/character/BGSDialogueBranch.cpp:123
namespace ns_BGSDialogueBranch_InitItemImpl {
class TESFile;

// src: RTTI — TESForm declares the two helpers this branch calls.
class TESForm {
public:
    TESFile* GetFile(int a);
    static void AddCompileIndex(uint32_t& a, TESFile* b);

    uint8_t unk00[0x10];
};

// src: RTTI — BGSDialogueBranch, virtual function slot 22.
struct BGSDialogueBranch : TESForm {
    uint32_t flags;
    uint8_t unk14[0x1c];
    uint64_t formOrIndex;
};

void* TESForm_GetFormByNumericID(uint32_t a);
void TESForm_SetInitialized(BGSDialogueBranch* a, bool b);

void BGSDialogueBranch_InitItemImpl(BGSDialogueBranch* self)
{
    if (((uint8_t)(self->flags >> 3) & 1) != 0)
        return;

    uint32_t index = (uint32_t)self->formOrIndex;
    TESFile* file = self->GetFile(-1);
    TESForm::AddCompileIndex(index, file);
    self->formOrIndex = 0;
    void* form = TESForm_GetFormByNumericID(index);
    if (form && ((uint8_t*)form)[0x1a] == 0x4e) {
        self->formOrIndex = (uint64_t)form;
        TESForm_SetInitialized(self, true);
    } else {
        self->formOrIndex = 0;
        TESForm_SetInitialized(self, true);
    }
}
}   // namespace ns_BGSDialogueBranch_InitItemImpl

// @f4 0x140560620  shared/tesforms/character/BGSDialogueBranch.cpp:209
namespace ns_BGSDialogueBranch_SetAltered {
struct Quest;
struct TESQuest;
typedef void (*TopicStateSetter)(TESQuest*, bool);

struct TESQuest {
    const void* const* dispatch;
};

class TESFileArray;
struct BGSDialogueBranch {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t fileIndex;
    uint8_t formType;
    Quest* quest;
    TESQuest* startingTopic;

    void SetAltered(bool enabled);
};

void TESForm_SetAltered(BGSDialogueBranch* branch, bool enabled);

void BGSDialogueBranch::SetAltered(bool abVal)
{
    const uint32_t flags = formFlags;
    const bool isTemporary = (flags >> 14) & 1;
    if (!isTemporary && abVal) {
        const bool initialized = (flags >> 3) & 1;
        if (initialized && startingTopic) {
            TESQuest* topic = startingTopic;
            const size_t stateSetterSlot = 41;
            reinterpret_cast<TopicStateSetter>(topic->dispatch[stateSetterSlot])(topic, true);
        }
    }
    TESForm_SetAltered(this, abVal);
}
}   // namespace ns_BGSDialogueBranch_SetAltered

// @f4 0x140560680  shared/tesforms/character/BGSDialogueBranch.cpp:231
namespace ns_BGSDialogueBranch_BelongsInGroup {
// addr: 0x140560680
// src: public PC_PDB_2019 0x140560680 BGSDialogueBranch::BelongsInGroup

struct FORM
{
    unsigned int form;
    unsigned int length;
    unsigned int flags;
    unsigned int iFormID;
};

struct TESForm
{
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual bool BelongsInGroup(FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly);
};

struct BGSDialogueBranch
{
    char pad00[0x20];
    unsigned int uiFlags;
    char pad24[4];
    TESForm* pQuest;
};

extern unsigned int formEnumString_2_iFormString;
extern unsigned int formEnumString_119_iFormString;

bool TESForm_FormIDMatchesWithoutIndex(const TESForm* apForm, unsigned int aiFormID);

bool BGSDialogueBranch_BelongsInGroup(BGSDialogueBranch* self, FORM* apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly)
{
    bool result = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString_2_iFormString)
    {
        TESForm* quest = self->pQuest;
        if (quest)
        {
            if (abAllowParentGroups)
                result = quest->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            if (!result)
            {
                if (apGroupFORM->iFormID == 10 && TESForm_FormIDMatchesWithoutIndex(quest, apGroupFORM->flags))
                    result = true;
                else if (apGroupFORM->iFormID == 0 && apGroupFORM->flags == formEnumString_119_iFormString)
                    result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_BGSDialogueBranch_BelongsInGroup

// @f4 0x140560750  shared/tesforms/character/BGSDialogueBranch.cpp:299
namespace ns_BGSDialogueBranch_CreateGroupData {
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

// src: RTTI (BGSDialogueBranch); quest after CommonLibF4 TESForms.h
class BGSDialogueBranch : public TESForm
{
public:
    void CreateGroupData(FORM* header, FORM_GROUP* group);   // CreateGroupData

    unsigned char unknown020[0x8];
    TESQuest* quest;   // 028
};

void BGSDialogueBranch::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (apOutGroupFORM)
    {
        apOutGroupFORM->form = 0;
        if (apParentGroup)
        {
            TESQuest* owner = quest;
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
}   // namespace ns_BGSDialogueBranch_CreateGroupData

// @f4 0x1405607a0  shared/tesforms/character/BGSDialogueBranch.cpp:188
struct IndexedEntry {
    uint8_t unk00[0x32];
    uint16_t index; // 32
};

struct IndexedEntryArray {
    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

class IndexedEntryOwner {
public:
    bool HasEntryWithIndex(uint32_t index);

    uint8_t unk00[0x28];
    void* source; // 28
};

IndexedEntryArray* TESQuest_GetTopicArray(void* source, void* filter, IndexedEntryOwner* owner);

// src: reasoned name (searches the owner's entry list for an entry with the given index)
bool IndexedEntryOwner::HasEntryWithIndex(uint32_t index)
{
    bool found = false;
    IndexedEntryArray* entries = TESQuest_GetTopicArray(source, 0, this);
    if (entries) {
        for (uint32_t i = 0; !found; ++i) {
            if (i >= entries->base.size)
                break;
            if (static_cast<IndexedEntry**>(entries->allocator.data)[i]->index == index)
                found = true;
        }
    }
    return found;
}

// @f4 0x140560810  shared/tesforms/character/BGSDialogueBranch.cpp:152
namespace ns_BGSDialogueBranch_SetQuest {
struct BGSDialogueBranch;

struct BGSDialogueBranch
{
	char pad00[0x10];
	unsigned int iFormFlags;
	char pad14[0x14];
	unsigned __int64 pQuest;
	char pad30[0x8];
	unsigned int eType;
    void SetQuest(unsigned __int64 auiArg1);
};

void TESQuest_RemoveBranch(unsigned __int64, unsigned int, BGSDialogueBranch*);
void TESQuest_AddBranch(unsigned __int64, unsigned int, BGSDialogueBranch*);

void BGSDialogueBranch::SetQuest(unsigned __int64 apQuest)
{
	if (!((unsigned char)(iFormFlags >> 0xe) & 1))
	{
	unsigned __int64 u282 = pQuest;
	if (u282)
	{
	TESQuest_RemoveBranch(u282, eType, this);
	}
	}
	unsigned int u102 = iFormFlags;
	pQuest = apQuest;
	if (!((unsigned char)(u102 >> 0xe) & 1))
	{
	if (apQuest)
	{
	TESQuest_AddBranch(apQuest, eType, this);
	}
	}
}
}   // namespace ns_BGSDialogueBranch_SetQuest

// @f4 0x140560870  shared/tesforms/character/BGSDialogueBranch.cpp:168

void BGSDialogueBranch::SetStartingTopic(TESTopic* value) {
    pStartingTopic = value;
}

// @f4 0x140560880  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSDialogueBranch_lambda_782ae04c_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1405608b0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSDialogueBranch_lambda_782ae04c_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1405608f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDialogueBranch_lambda_45003154_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDialogueBranch_lambda_45003154_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDialogueBranch_lambda_45003154_operator_call

// @f4 0x140560980  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDialogueBranch_lambda_48daa3ab_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSDialogueBranch_lambda_48daa3ab_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSDialogueBranch_lambda_48daa3ab_operator_call

// @f4 0x1405609a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDialogueBranch_lambda_48daa3ab_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSDialogueBranch_lambda_48daa3ab_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSDialogueBranch_lambda_48daa3ab_helper_func_cdecl

// @f4 0x1405609d0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSDialogueBranch_119_ctor {
class BGSDialogueBranch;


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
ConcreteFormFactory<BGSDialogueBranch, 119>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(119, this);
}
}   // namespace ns_ConcreteFormFactory_BGSDialogueBranch_119_ctor

// @f4 0x140560a00  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSDialogueBranch_119_dtor {
class BGSDialogueBranch;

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
ConcreteFormFactory<BGSDialogueBranch, 119>::~ConcreteFormFactory()
{
    UnregisterFormFactory(119);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSDialogueBranch_119_dtor

// @f4 0x140560ab0
namespace ns_BGSDialogueBranch_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the base class; its destructor is TESForm_dtor.
class Base_TESForm_dtor
{
public:
    virtual ~Base_TESForm_dtor() throw();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();

    char pad08[0x28 - 0x8];
};

void TESQuest_RemoveBranch(void* child, uint32_t id, void* owner);

// src: RTTI
class TESQuest;
class BGSDialogueBranch : public Base_TESForm_dtor
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }

    virtual ~BGSDialogueBranch() throw()
    {
        if (child)
            TESQuest_RemoveBranch(child, id, this);
        Base_TESForm_dtor* b = this;
        b->InitializeData();
    }

    void* BGSDialogueBranch_scalar_deleting_dtor(uint32_t flags);

    TESQuest* child;        // 0x28
    char pad30[0x8];
    uint32_t id;        // 0x38
};

void* BGSDialogueBranch::BGSDialogueBranch_scalar_deleting_dtor(uint32_t flags)
{
    this->BGSDialogueBranch::~BGSDialogueBranch();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BGSDialogueBranch_scalar_deleting_dtor

// @f4 0x140560b30  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSDialogueBranch_119_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSDialogueBranch_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);

Result1* ConcreteFormFactory_BGSDialogueBranch_119_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->u1a = 0x77;
	r1->pVtable = BGSDialogueBranch_vftable;
	r1->u20 = 1;
	r1->u38 = 0;
	r1->u28 = 0;
	r1->u30 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_BGSDialogueBranch_119_Create

// @f4 0x140560bb0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSDialogueBranch_119_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSDialogueBranch;

const ENUM_FORM_ID kDLBR = static_cast<ENUM_FORM_ID>(0x77);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSDialogueBranch, kDLBR>*)
{
    return kDLBR;
}
}   // namespace ns_ConcreteFormFactory_BGSDialogueBranch_119_GetFormID

// @f4 0x140560bc0  shared/formcomponents/TESForm.h:215
struct ObjectWithPointer8 {
  void *unk00;
  void *pointer8;
};

void *ConcreteFormFactory_BGSDialogueBranch_119_GetFormName(ObjectWithPointer8 *object) { return object->pointer8; }

// @f4 0x140560bd0  shared/tesforms/character/BGSDialogueBranch.h:103
namespace ns_BGSDialogueBranch_QQuest {
class TESQuest;
struct BGSDialogueBranch {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    TESQuest* pQuest;
    TESQuest* QQuest();
};

TESQuest* BGSDialogueBranch::QQuest() {
    return pQuest;
}
}   // namespace ns_BGSDialogueBranch_QQuest

// @f4 0x140560be0  shared/tesforms/character/BGSDialogueBranch.h:100
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[56];
    int value;
};

// Reads the value through argument 1.
int BGSDialogueBranch_QType(Owner* p) { return p->value; }

// @f4 0x1429d2d00  shared/tesforms/character/BGSDialogueBranch.cpp:23
extern unsigned char sDialogBranchFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sDialogBranchFactory();

void init_sDialogBranchFactory()
{
    IFormFactory_RegisterFormFactory(0x77, sDialogBranchFactory);
    atexit_atonexit(atexit_sDialogBranchFactory);
}
