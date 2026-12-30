// Functions of shared/tesforms/gameplay/TESShout in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <intrin.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerList.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "types/BGSEquipSlot.h"
#include "types/TESFullName.h"
#include "types/BGSMenuDisplayObject.h"
#include "types/BGSEquipType.h"
#include "types/TESDescription.h"
#include "shared/BGSLocalizedString.h"
#include "types/BSFixedStringCS.h"
#include "enums/BSContainer.h"

// @f4 0x1405583c0  bsmain/Setting.h:704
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

int TESShout_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140558420  bsmain/Setting.h:728
// TESShout_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESShout_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESShout_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x140558540  shared/tesforms/gameplay/TESShout.cpp:69
namespace ns_TESShout_dtor {
struct TESShout;
struct Object2;

struct TESShout
{
    void* m0; // +0x0
    int8_t pad8[24u];
    void* __restrict m20; // +0x20
    char m28; // +0x28
    uint8_t pad29[0x7];
    bool m30; // +0x30
    uint8_t pad31[0xf];
    void* m40; // +0x40
    char pad48[0x8];
    void* m50; // +0x50
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char BaseFormComponent_vftable[];
extern bool TESShout_vftable_TESForm[];
extern unsigned char TESShout_vftable_TESFullName[];
extern unsigned char TESShout_vftable_BGSMenuDisplayObject[];
void BGSMenuDisplayObject_dtor(Object2*);
void TESForm_dtor(void*);
void BSFixedStringCS_dtor(void*);

void TESShout_dtor(TESShout* apArg1)
{
    apArg1->m0 = TESShout_vftable_TESForm;
    (&apArg1->m20)[0] = TESShout_vftable_TESFullName;
    Object2* sub = (Object2*)&apArg1->m30;
    apArg1->m50 = BaseFormComponent_vftable;
    sub->m0 = TESShout_vftable_BGSMenuDisplayObject;
    apArg1->m40 = BaseFormComponent_vftable;
    BGSMenuDisplayObject_dtor(sub);
    BSFixedStringCS_dtor(&apArg1->m28);
    apArg1->m20 = BaseFormComponent_vftable;
    TESForm_dtor(apArg1);
}
}   // namespace ns_TESShout_dtor

// @f4 0x1405585b0  shared/tesforms/gameplay/TESShout.cpp:79
namespace ns_TESShout_Load {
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
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_MDOB = 0x424F444D,
    CHUNK_ETYP = 0x50595445,
    CHUNK_DESC = 0x43534544,
    CHUNK_SNAM = 0x4D414E53,
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);             // reads the current chunk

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

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};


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
    void LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class TESBoundObject;
class SpellItem;

class BGSMenuDisplayObject
{
public:
    virtual ~BGSMenuDisplayObject();

    TESBoundObject* m_menuDisplayObject;    // 08
};

class BGSEquipType
{
public:
    virtual ~BGSEquipType();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void fn05();
    virtual void fn06();
    virtual void InitializeData();
    virtual void SetEquipSlot(BGSEquipSlot* slot);              // slot 8

    BGSEquipSlot* m_equipSlot;              // 08
};

class TESDescription
{
public:
    virtual ~TESDescription();
    void LoadDescriptionData(TESFile* file);                           // loads DESC

    uint8_t pad08[0x18 - 0x08];
};

// One word of a shout.  src: modding community (TESShout::Variation)
struct ShoutVariation
{
    void* m_word;                           // 00
    SpellItem* m_spell;                     // 08
    float m_recoveryTime;                   // 10
};

void TESFile_GetChunkDataStructStream_TESShout_Variation(TESFile* file, ShoutVariation* variation);  // loads one SNAM

class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription
{
public:
    bool Load(TESFile* file);

    ShoutVariation m_variations[3];         // 68
};

// src: RTTI (TESShout vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESShout::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0x7b)
        return false;
    LoadForm(apFile);
    uint32_t variation = 0;
    ChunkID chunk = apFile->TESFile_GetTESChunk();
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
            apFile->TESFile_GetChunkData_uint(editorID, apFile->m_chunkSize);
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
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->LoadFullNameChunk(apFile);
            break;
        case CHUNK_MDOB: {
            uint32_t uitempint = 0;
            apFile->TESFile_GetChunkData_uint(&uitempint, 4);
            m_menuDisplayObject = (TESBoundObject*)(uintptr_t)uitempint;
            break;
        }
        case CHUNK_ETYP: {
            uint32_t uitempint = 0;
            apFile->TESFile_GetChunkData_uint(&uitempint, 4);
            SetEquipSlot((BGSEquipSlot*)(uintptr_t)uitempint);
            break;
        }
        case CHUNK_DESC:
            static_cast<TESDescription*>(this)->LoadDescriptionData(apFile);
            break;
        case CHUNK_SNAM:
            TESFile_GetChunkDataStructStream_TESShout_Variation(apFile, &m_variations[variation]);
            ++variation;
            break;
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->TESFile_GetTESChunk();
    }
    return true;
}
}   // namespace ns_TESShout_Load

// @f4 0x140558850  shared/tesforms/gameplay/TESShout.cpp:123
namespace ns_TESShout_InitItemImpl {
// src: PC_PDB_2019 0x140558850

class TESFile;
class TESBoundObject;


class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    enum { kFlagInitialized = 3 };

    virtual void InitItemImpl();

    bool GetInitialized() const { return ((formFlags >> kFlagInitialized) & 1) != 0; }
    void SetInitialized(bool abInitialized);
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    TESFileArray* pSourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t ucUnknown1B;
    uint32_t uiUnknown1C;
};

class SpellItem : public TESForm {
public:
    enum { FORM_TYPE = 0x19 };
};

class TESWordOfPower : public TESForm {
public:
    enum { FORM_TYPE = 0x7A };
};





class TESShout : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSEquipType, public TESDescription {
public:
    // One of the shout's three variations; the form fields hold form IDs until the shout is initialized.
    struct Variation {
        TESWordOfPower* pWord;
        SpellItem* pSpell;
        float fRecoveryTime;
    };

    virtual void InitItemImpl();

    Variation pVariationsA[3];
};

// Resolves the word and spell form IDs of each variation to their forms, then marks the shout initialized.
void TESShout::InitItemImpl() {
    if (GetInitialized()) {
        return;
    }
    for (int i = 0; i < 3; ++i) {
        uint32_t iid = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pVariationsA[i].pWord));
        if (iid) {
            AddCompileIndex(iid, GetFile(-1));
            TESForm* pForm = GetFormByNumericID(iid);
            if (pForm && pForm->formType == TESWordOfPower::FORM_TYPE) {
                pVariationsA[i].pWord = static_cast<TESWordOfPower*>(pForm);
            } else {
                pVariationsA[i].pWord = nullptr;
            }
        }
        iid = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(pVariationsA[i].pSpell));
        if (iid) {
            AddCompileIndex(iid, GetFile(-1));
            TESForm* pForm = GetFormByNumericID(iid);
            if (pForm && pForm->formType == SpellItem::FORM_TYPE) {
                pVariationsA[i].pSpell = static_cast<SpellItem*>(pForm);
            } else {
                pVariationsA[i].pSpell = nullptr;
            }
        }
    }
    SetInitialized(true);
}
}   // namespace ns_TESShout_InitItemImpl

// @f4 0x140558940  shared/tesforms/gameplay/TESShout.cpp:176
namespace ns_TESShout_GetHighestKnownVariation {
// Vtable entries of TESWordOfPower in their recorded order; GetKnown is the
// method called by the variation scan.  // src: PDB 1.10.155
struct TESWordOfPower {
    virtual void dtr_BaseFormComponent() {}
    virtual unsigned int GetFormComponentType() { return 0; }
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent(void*) {}
    virtual void CopyComponent(void*, void*) {}
    virtual void CopyComponent_2(void*) {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual bool Load(void*) { return false; }
    virtual bool LoadPartial(void*) { return false; }
    virtual bool LoadEdit(void*) { return false; }
    virtual void* CreateDuplicateForm(bool, void*) { return nullptr; }
    virtual bool AddChange(int) { return false; }
    virtual void RemoveChange(int) {}
    virtual bool FindInFileFast(void*) { return false; }
    virtual bool CheckSaveGame(void*) { return false; }
    virtual void SaveGame(void*) {}
    virtual void LoadGame(void*) {}
    virtual void InitLoadGame(void*) {}
    virtual void FinishLoadGame(void*) {}
    virtual void Revert(void*) {}
    virtual void InitItemImpl() {}
    virtual void* GetRevertFile() { return nullptr; }
    virtual void* GetDescriptionOwnerFile() { return nullptr; }
    virtual unsigned int GetSavedFormType() { return 0; }
    virtual void GetFormDetailedString(char*, unsigned int) {}
    virtual bool GetKnown() { return false; }
};

struct TESShout {
    struct Variation {
        TESWordOfPower* pWord;
        void* pSpell;
        float fRecoveryTime;
    };

    char pad00[0x68];
    Variation pVariationsA[3];
    unsigned int GetHighestKnownVariation();
};

// TESShout::GetHighestKnownVariation  // src: PDB 1.10.155
unsigned int TESShout::GetHighestKnownVariation()
{
    int highestKnown = 0;
    TESShout::Variation* pVariationsA = this->pVariationsA;
    for (__int64 i = 0; i < 3; ++i) {
        if (pVariationsA->pWord != nullptr && !pVariationsA->pWord->GetKnown())
            break;
        ++highestKnown;
        ++pVariationsA;
    }
    return (unsigned int)(highestKnown - 1);
}
}   // namespace ns_TESShout_GetHighestKnownVariation

// @f4 0x1405589d0  shared/tesforms/gameplay/TESShout.cpp:207
namespace ns_TESShout_GetHighestVariation {
struct Variation
{
    void* unknown000;
    void* unknown008;
    uint8_t unknown010[8];
};

struct TESShout
{
    uint8_t unknown000[0x68];
    Variation entries[3];
    int GetHighestVariation();
};

int TESShout::GetHighestVariation()
{
    for (int index = 2; index >= 0; --index)
    {
        Variation* entry = &entries[index];
        if (entry->unknown000 && entry->unknown008)
        {
            return index;
        }
    }
    return 0;
}
}   // namespace ns_TESShout_GetHighestVariation

// @f4 0x140558a10  shared/tesforms/gameplay/TESShout.cpp:226
namespace ns_TESShout_GetLowestVariation {
struct Variation
{
    void*   m_pField0;
    void*   m_pField8;
    uint8_t m_auGap10[8];
};

struct TESShout
{
    uint8_t m_auGap00[0x68];
    Variation   m_kEntries[3];
    int GetLowestVariation();
};

int TESShout::GetLowestVariation()
{
    int count = 0;
    for (int i = 0; i < 3; ++i)
    {
        Variation* p = &m_kEntries[i];
        if (p->m_pField0 && p->m_pField8)
            break;
        ++count;
    }
    return count;
}
}   // namespace ns_TESShout_GetLowestVariation

// @f4 0x140558a50  shared/tesforms/gameplay/TESShout.cpp:238
namespace ns_TESShout_GetKnown {
// Minimal view of TESWordOfPower/TESForm; only the flag byte is needed.
// iFormFlags sits at +0x10; byte 2 of it is the "known" bit. (src: PDB 1.10.155)
struct TESWordOfPower
{
    char pad[0x12];
    unsigned char knownFlag : 1;  // BYTE2 of TESForm::iFormFlags
    unsigned char : 7;
};

// src: PDB 1.10.155 - TESShout::Variation
struct Variation
{
    TESWordOfPower* pWord;  // +0x00
    void* pSpell;         // +0x08
    float fRecoveryTime;  // +0x10
};  // size 0x18

struct TESShout
{
    char pad[0x68];
    Variation pVariationsA[3];  // +0x68
};

// TESShout::GetKnown  // src: PDB 1.10.155
bool GetKnown(TESShout* self)
{
    unsigned int index = 0;
    Variation* current = self->pVariationsA;
    do
    {
        if (current->pWord != nullptr)
        {
            TESWordOfPower* word = self->pVariationsA[index].pWord;
            return word->knownFlag;
        }
        ++index;
        ++current;
    } while (index < 3);
    return false;
}
}   // namespace ns_TESShout_GetKnown

// @f4 0x140558a80  shared/tesforms/gameplay/TESShout.cpp:294
namespace ns_TESShout_BuildWordDisplayString {


class TESWordOfPower : public TESForm
{
public:
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    BGSLocalizedString fullName;
};

class TESShout
{
public:
    struct Variation
    {
        TESWordOfPower* word;
        uint64_t SourceFiles_pArray;
        uint64_t unk10;
    };

    bool BuildWordDisplayString(char* buffer, uint32_t bufferSize);

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t pMenuDispObject;
    uint64_t unk40;
    uint64_t pEquipSlot;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    Variation variations[3];
};

// src: PC_PDB_2019 0x140558a80
bool TESShout::BuildWordDisplayString(char* apDisplayString, uint32_t uiLength)
{
    bool result = false;
    bool needSeparator = false;
    apDisplayString[0] = 0;

    int wordCount = 0;
    for (int64_t i = 0; i < 3; ++i)
    {
        TESWordOfPower* word = variations[i].word;
        if (word && !word->GetKnown())
            break;
        ++wordCount;
    }

    for (int i = 0; i <= wordCount - 1; ++i)
    {
        if (needSeparator)
            strcat_s(apDisplayString, uiLength, " ");
        TESWordOfPower* word = variations[i].word;
        if (word)
        {
            const char* name = word->fullName.QString();
            if (name)
            {
                strcat_s(apDisplayString, uiLength, name);
                needSeparator = true;
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_TESShout_BuildWordDisplayString

// @f4 0x140558bd0  shared/tesforms/gameplay/TESShout.cpp:258
// TESShout_GetEquipSlot: the pointer at +0xA0 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    void*    value;  // A0
};

Inner* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

void* TESShout_GetEquipSlot()
{
    return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
}

// @f4 0x140558bf0  shared/tesforms/gameplay/TESShout.cpp:265
// src: RTTI .?AVTESShout@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESShout {
public:
    virtual void SetEquipSlot();  // vtable slot 8
};

// Does nothing in this class.
void TESShout::SetEquipSlot()
{
}

// @f4 0x140558c00  shared/tesforms/gameplay/TESShout.cpp:331
uint64_t MagicItem_Preload(uint64_t);

void TESShout_Preload(uint64_t self)
{
    uint64_t loopValue1 = self + 0x70;
    uint64_t loopValue2 = static_cast<uint64_t>(3);
    for (;;) {
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value191 == 0)) {
            MagicItem_Preload(value191);
        }
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
        if (!(loopValue2 != 0)) {
            break;
        }
    }
}

// @f4 0x140558c40  shared/tesforms/gameplay/TESShout.cpp:339
uint64_t MagicItem_Unload(uint64_t, uint8_t);

void TESShout_Unload(uint64_t self)
{
    uint64_t loopValue1 = self + 0x70;
    uint64_t loopValue2 = static_cast<uint64_t>(3);
    for (;;) {
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value191 == 0)) {
            MagicItem_Unload(value191, 1);
        }
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
        if (!(loopValue2 != 0)) {
            break;
        }
    }
}

// @f4 0x140558c80  shared/tesforms/gameplay/TESShout.cpp:348
namespace ns_TESShout_Rumble {
namespace Rumble
{
    enum RUMBLE_TYPE
    {
        RUMBLE_TYPE_LIGHT = 0,
        RUMBLE_TYPE_HEAVY = 1,
        RUMBLE_TYPE_COUNT
    };

    void AddDiscreteRumble(RUMBLE_TYPE eType, float afStrength, float afDuration);
}

struct TESShout
{
    enum VariationID
    {
        VARIATION_IDLE = 0,
        VARIATION_ETERNAL = 1,
        VARIATION_BLOOD = 2
    };

    // src: PC_PDB_2019 0x140558c80
    static void Rumble(VariationID aeVariation);
};

extern "C" const float fShoutRumbleBigMotorFrequencyV1_uValue_str;
extern "C" const float fShoutRumbleBigMotorDurationV1_uValue_str;
extern "C" const float fShoutRumbleSmallMotorFrequencyV1_uValue_str;
extern "C" const float fShoutRumbleSmallMotorDurationV1_uValue_str;

extern "C" const float fShoutRumbleBigMotorFrequencyV2_uValue_str;
extern "C" const float fShoutRumbleBigMotorDurationV2_uValue_str;
extern "C" const float fShoutRumbleSmallMotorFrequencyV2_uValue_str;
extern "C" const float fShoutRumbleSmallMotorDurationV2_uValue_str;

extern "C" const float fShoutRumbleBigMotorFrequencyV3_uValue_str;
extern "C" const float fShoutRumbleBigMotorDurationV3_uValue_str;
extern "C" const float fShoutRumbleSmallMotorFrequencyV3_uValue_str;
extern "C" const float fShoutRumbleSmallMotorDurationV3_uValue_str;

void TESShout::Rumble(VariationID aeVariation)
{
    float fStrength = 0.0f;
    float fDuration = 0.0f;
    float fStrength2 = 0.0f;
    float fDuration2 = 0.0f;

    switch (aeVariation)
    {
    case VARIATION_IDLE:
        fStrength = fShoutRumbleBigMotorFrequencyV1_uValue_str;
        fDuration = fShoutRumbleBigMotorDurationV1_uValue_str;
        fStrength2 = fShoutRumbleSmallMotorFrequencyV1_uValue_str;
        fDuration2 = fShoutRumbleSmallMotorDurationV1_uValue_str;
        break;
    case VARIATION_ETERNAL:
        fStrength = fShoutRumbleBigMotorFrequencyV2_uValue_str;
        fDuration = fShoutRumbleBigMotorDurationV2_uValue_str;
        fStrength2 = fShoutRumbleSmallMotorFrequencyV2_uValue_str;
        fDuration2 = fShoutRumbleSmallMotorDurationV2_uValue_str;
        break;
    case VARIATION_BLOOD:
        fStrength = fShoutRumbleBigMotorFrequencyV3_uValue_str;
        fDuration = fShoutRumbleBigMotorDurationV3_uValue_str;
        fStrength2 = fShoutRumbleSmallMotorFrequencyV3_uValue_str;
        fDuration2 = fShoutRumbleSmallMotorDurationV3_uValue_str;
        break;
    }

    fStrength = (fStrength > 1.0f) ? 1.0f : ((0.0f <= fStrength) ? fStrength : 0.0f);
    fStrength2 = (fStrength2 > 1.0f) ? 1.0f : ((0.0f <= fStrength2) ? fStrength2 : 0.0f);

    if (fStrength > 0.0f && fDuration > 0.0f)
        Rumble::AddDiscreteRumble(Rumble::RUMBLE_TYPE_LIGHT, fStrength, fDuration);

    if (fStrength2 > 0.0f && fDuration2 > 0.0f)
        Rumble::AddDiscreteRumble(Rumble::RUMBLE_TYPE_HEAVY, fStrength2, fDuration2);
}
}   // namespace ns_TESShout_Rumble

// @f4 0x140558d90  shared/tesforms/gameplay/TESShout.cpp:276
namespace ns_TESShout_GetWordText {

// One localized shout word.  src: reasoned layout (the text at +0x30)
struct TESWordOfPower {
    uint8_t m_pad000[0x30];
    BSFixedStringCS Translation;   // +0x30
};

// One variation slot: a pointer to the word record (24-byte stride).
// src: reasoned layout
struct Variation {
    TESWordOfPower* pWord;      // +0x00
    uint8_t m_pad008[16];
};

// src: PC_PDB_2019 0x140558d90 (TESShout)
class TESShout {
public:
    enum VariationID {
        kVariation0 = 0
    };

    const char* GetWordText(VariationID aeVariation, unsigned int* apStringLength) const;

    uint8_t m_pad000[0x68];
    Variation pVariationsA[3];   // +0x68
};

// Localized length / text after the <ID=…> marker.
// src: traced callees 0x1401b2eb0 / 0x1401b2e10
extern "C" unsigned int BGSLocalizedString_QLength(const BSFixedStringCS* apString);
extern "C" const char* BGSLocalizedString_QString(const BSFixedStringCS* apString);

// Returns the word's text, optionally reporting its length.
//
// The positive guard is load-bearing: `if (pWord) { …; return tailcall; }
// return 0;` lays the null return out at the end (a cold `xor eax,eax`
// block), which is the game's `test rcx,rcx; je <zero-block>` layout.
const char* TESShout::GetWordText(VariationID aeVariation, unsigned int* apStringLength) const
{
    const Variation& var = pVariationsA[aeVariation];
    if (var.pWord)
    {
        if (apStringLength)
            *apStringLength = BGSLocalizedString_QLength(&var.pWord->Translation);

        return BGSLocalizedString_QString(&var.pWord->Translation);
    }
    return 0;
}
}   // namespace ns_TESShout_GetWordText

// @f4 0x140558f10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESShout_lambda_8eecd80f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESShout_lambda_8eecd80f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESShout_lambda_8eecd80f_operator_call

// @f4 0x140558f90  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESShout_lambda_21ca8bef_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140559020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESShout_lambda_641f8fb8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESShout_lambda_641f8fb8_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESShout_lambda_641f8fb8_operator_call

// @f4 0x140559040  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESShout_lambda_641f8fb8_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140559070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESShout_lambda_dd80361e_operator_call {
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

bool TESShout_lambda_dd80361e_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESShout_lambda_dd80361e_operator_call

// @f4 0x1405590c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESShout_lambda_dd80361e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESShout_lambda_dd80361e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESShout_lambda_dd80361e_helper_func_cdecl

// @f4 0x1405591b0  bscore/BSTArray.h:712
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_30eb5cf8(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x140559230  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904 {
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
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_3f69ae31_lambda_b926c904

// @f4 0x140559300  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_TESShout_Variation {
// A record's raw bytes are slurped into a scratch buffer first, so the loader can
// pick the fields it knows out of the front of the record and still let the buffer
// release consume whatever the record actually held.

struct TESFile
{
    uint8_t pad000[0x2b0];
    uint16_t m_currentform_sFormVersion;
    uint8_t pad2B2[0x6];
    uint32_t m_actualChunkSize;
};

struct ScratchBuffer
{
    uint8_t* buffer;
    uint32_t size;
    uint8_t* pos;
    uint16_t field18;
};

struct Variation
{
    uint64_t pWord;
    uint64_t pSpell;
    uint8_t field10[4];
    uint8_t pad14[4];
};

extern "C" {
void BSStreamer_ScrapAllocator_Allocate(ScratchBuffer* self);
void BSStreamer_ScrapAllocator_Free(ScratchBuffer* self);
bool TESFile_GetChunkData_uint(TESFile* stream, void* dest, uint32_t size);
}

static inline void ReadBytes(ScratchBuffer& self, void* dest, uint32_t size)
{
    uint8_t* out = static_cast<uint8_t*>(dest);
    for (uint32_t i = 0; i < size; ++i)
        out[i] = *self.pos++;
}

bool TESFile_GetChunkDataStructStream_TESShout_Variation(TESFile* stream, Variation* aStruct)
{
    ScratchBuffer scratch;
    scratch.size = stream->m_actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&scratch);
    scratch.pos = scratch.buffer;
    scratch.field18 = stream->m_currentform_sFormVersion;

    bool result = TESFile_GetChunkData_uint(stream, scratch.pos, scratch.size);
    if (result)
    {
        uint32_t first = 0;
        uint32_t second = 0;
        ReadBytes(scratch, &first, 4);
        ReadBytes(scratch, &second, 4);
        ReadBytes(scratch, aStruct->field10, 4);
        aStruct->pWord = first;
        aStruct->pSpell = second;
    }

    BSStreamer_ScrapAllocator_Free(&scratch);
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_TESShout_Variation

// @f4 0x140559430  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESShout_123_ctor {
class TESShout;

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
ConcreteFormFactory<TESShout, 123>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(123, this);
}
}   // namespace ns_ConcreteFormFactory_TESShout_123_ctor

// @f4 0x140559560
namespace ns_ConcreteFormFactory_TESShout_123_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESShout (form type 0x7b).
struct TESShoutFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_TESShout_123_vftable; // ConcreteFormFactory<TESShout, 123> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESShoutFormFactory* factory);

// src: RTTI ConcreteFormFactory<TESShout,123> (scalar deleting destructor)
TESShoutFormFactory* TESShoutFormFactory_DeletingDestructor(TESShoutFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_TESShout_123_vftable;
    IFormFactory_UnregisterFormFactory(0x7b);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESShout_123_scalar_deleting_dtor

// @f4 0x1405595d0
namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for TESShout (form type 0x7b).
struct TESShoutFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_TESShout_123_vftable; // ConcreteFormFactory<TESShout, 123> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(TESShoutFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<TESShout, 123, 79, 9> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
TESShoutFormFactory* ConcreteObjectFormFactory_TESShout_ScalarDeletingDestructor(TESShoutFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_TESShout_123_vftable;
    IFormFactory_UnregisterFormFactory(0x7b);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_scalar_deleting_dtor

// @f4 0x140559640
namespace ns_TESShout_scalar_deleting_dtor {
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;

// Prepares the memory manager before its first use.  src: reasoned name
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);

// The vtables the shout's subobjects point at.  src: RTTI
extern "C" char TESShout_vftable_TESForm[];  // ??_7TESShout@@6B@
extern "C" char TESShout_vftable_TESFullName[];  // ??_7TESShout@@6BTESFullName@@@
extern "C" char TESShout_vftable_BGSMenuDisplayObject[];  // ??_7TESShout@@6BBGSMenuDisplayObject@@@
extern "C" char BaseFormComponent_vftable[];  // ??_7BaseFormComponent@@6B@

// Destroys the menu-display part.  src: reasoned name
extern "C" void BGSMenuDisplayObject_dtor(void* part);

// Destroys the component at 0x28.  src: reasoned name
extern "C" void BSFixedStringCS_dtor(void* part);

// Destroys the form part.  src: RTTI (TESForm)
extern "C" void TESForm_dtor(void* self);

// A shout form with the four component subobjects this destructor touches.
// src: RTTI (TESShout)
struct TESShout {
    void** vtable;        // +0x00
    char pad08[0x18];
    void** fullNameVtbl;  // +0x20
    void* component28;    // +0x28
    void** menuVtbl;      // +0x30
    char pad38[8];
    void** component40;   // +0x40
    char pad48[8];
    void** component50;   // +0x50
};

// Destroys the shout and frees its storage when the deleting flag is set.
// src: RTTI (TESShout scalar deleting destructor)
void* TESShout_scalar_deleting_dtor(TESShout* self, unsigned int flags)
{
    self->vtable = reinterpret_cast<void**>(TESShout_vftable_TESForm);
    self->fullNameVtbl = reinterpret_cast<void**>(TESShout_vftable_TESFullName);
    self->menuVtbl = reinterpret_cast<void**>(TESShout_vftable_BGSMenuDisplayObject);
    self->component50 = reinterpret_cast<void**>(BaseFormComponent_vftable);
    self->component40 = reinterpret_cast<void**>(BaseFormComponent_vftable);

    BGSMenuDisplayObject_dtor(&self->menuVtbl);
    BSFixedStringCS_dtor(&self->component28);
    self->fullNameVtbl = reinterpret_cast<void**>(BaseFormComponent_vftable);

    TESForm_dtor(self);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(self, false);
    }

    return self;
}
}   // namespace ns_TESShout_scalar_deleting_dtor

// @f4 0x1405596f0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESShout_123_Create {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}


// TESShout: a form class (0xB0 bytes).
class TESShout {
public:
    // TESShout::TESShout  // src: modding community (Buffout 4 PDB)
    TESForm* TESShout_ctor();
};

// ConcreteFormFactory<TESShout, 123>: makes the forms of type 123.
class TESShoutFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESShout.
TESForm* TESShoutFormFactory::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0xB0, 0, false);  // sizeof(TESShout)
    if (memory) {
        return static_cast<TESShout*>(memory)->TESShout_ctor();
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESShout_123_Create

// @f4 0x140559740  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESShout_123_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESShout;

const ENUM_FORM_ID kSHOU = static_cast<ENUM_FORM_ID>(0x7B);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESShout, kSHOU>*)
{
    return kSHOU;
}
}   // namespace ns_ConcreteFormFactory_TESShout_123_GetFormID

// @f4 0x140559750  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESShout_123_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESShout_123_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESShout_123_GetFormName

// @f4 0x140559760  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESShout;

const OBJECT_CATEGORY_TYPE kTESShoutObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(9);
typedef ConcreteObjectFormFactory<
    TESShout, static_cast<ENUM_FORM_ID>(0x7B),
    static_cast<OBJECT_TYPE>(79), kTESShoutObjectCategory> TESShoutObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESShoutObjectFactory*)
{
    return kTESShoutObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectCategory

// @f4 0x140559770  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectName

// @f4 0x140559780  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESShout;

const OBJECT_TYPE kTESShoutObjectType = static_cast<OBJECT_TYPE>(79);
typedef ConcreteObjectFormFactory<
    TESShout, static_cast<ENUM_FORM_ID>(0x7B),
    kTESShoutObjectType, static_cast<OBJECT_CATEGORY_TYPE>(9)> TESShoutObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESShoutObjectFactory*)
{
    return kTESShoutObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_TESShout_123_79_9_GetObjectType

// @f4 0x140559790  shared/tesforms/gameplay/TESWordOfPower.h:51
namespace ns_TESWordOfPower_GetTranslation {
struct TESWordOfPower;

struct TESWordOfPower
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    void GetTranslation();
};

void BGSLocalizedString_QString(void*);

void TESWordOfPower::GetTranslation()
{
    BGSLocalizedString_QString(&m30);
}
}   // namespace ns_TESWordOfPower_GetTranslation

// @f4 0x1405597a0  shared/tesforms/gameplay/TESWordOfPower.h:52
namespace ns_TESWordOfPower_GetTranslationLength {
struct TESWordOfPower;

struct TESWordOfPower
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    void GetTranslationLength();
};

extern "C" uint32_t BGSLocalizedString_QLength(void*);

void TESWordOfPower::GetTranslationLength()
{
    BGSLocalizedString_QLength(&m30);
}
}   // namespace ns_TESWordOfPower_GetTranslationLength

// @f4 0x1405597b0  shared/formcomponents/TESForm.h:492
namespace ns_TESForm_GetUnlocked {
struct TESForm
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    bool flag : 1;
    bool GetUnlocked() const;
};
bool TESForm::GetUnlocked() const
{
    return flag;
}
}   // namespace ns_TESForm_GetUnlocked

// @f4 0x1405597c0  shared/tesforms/gameplay/TESShout.h:172
// True when both pointers of the pair are set.

struct PointerPair
{
	bool TESShout_Variation_IsValid() const;

	void* first;   // 00
	void* second;  // 08
};

bool PointerPair::TESShout_Variation_IsValid() const
{
	return first && second;
}

// @f4 0x1405597e0  shared/tesforms/gameplay/TESShout.h:124
// src: reasoned - reads a 64-bit slot from records spaced three slots apart after fourteen leading slots.
unsigned __int64 GetStridedRecordValue(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) * 3 + 14];
}

// @f4 0x1429d2450  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESShout {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESShout();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESShout()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESShout);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESShout

// @f4 0x1429d2460  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESShout();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESShout()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESShout);
}

// @f4 0x1429d29b0  shared/tesforms/gameplay/TESShout.cpp:58
namespace ns_init_sShoutFactory {
extern void* sShoutFactory;
extern void* ConcreteObjectFormFactory_TESShout_123_79_9_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sShoutFactory();
int atexit_atonexit(void (*apFunc)());

void init_sShoutFactory()
{
	IFormFactory_RegisterFormFactory(0x7b, &sShoutFactory);
	sShoutFactory = ConcreteObjectFormFactory_TESShout_123_79_9_vftable;
	atexit_atonexit(atexit_sShoutFactory);
}
}   // namespace ns_init_sShoutFactory

// @f4 0x142b6cc40
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESShout()
{
}

// @f4 0x142b6cc50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESShout {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESShout()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESShout
