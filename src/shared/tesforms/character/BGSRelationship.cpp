// Functions of shared/tesforms/character/BGSRelationship in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BucketNode.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/ScrapBuffer.h"
#include "types/BGSAssociationType.h"
#include "types/BGSLoadFormBuffer.h"

// @f4 0x140588120  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRelationship_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSRelationship_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSRelationship_lambda_3917b636_operator_call

// @f4 0x140588170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRelationship_lambda_4b841932_operator_call {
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

bool BGSRelationship_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSRelationship_lambda_4b841932_operator_call

// @f4 0x1405881c0  shared/tesforms/character/BGSRelationship.cpp:110
namespace ns_BGSRelationship_ctor {
struct BGSRelationship
{
	void** pVtable;
	char pad08[0x12];
	unsigned char cFormType;
	char pad1b[0x5];
	unsigned __int64 pNPC1;
	unsigned __int64 pNPC2;
	unsigned __int64 pAssocType;
	unsigned int uiPackedData;
};
extern void* BGSRelationship_vftable[];
void TESForm_ctor(BGSRelationship* apThis);

BGSRelationship* BGSRelationship_ctor(BGSRelationship* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = BGSRelationship_vftable;
	apThis->cFormType = 0x7d;
	apThis->pNPC1 = 0;
	apThis->pNPC2 = 0;
	apThis->pAssocType = 0;
	apThis->uiPackedData = 3;
	return apThis;
}
}   // namespace ns_BGSRelationship_ctor

// @f4 0x140588200  shared/tesforms/character/BGSRelationship.cpp:117
namespace ns_BGSRelationship_ctor_TESNPC {
struct BGSRelationship;

struct BGSRelationship
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};

extern void* BGSRelationship_vftable[];
void TESForm_ctor();

BGSRelationship* BGSRelationship_ctor_TESNPC(BGSRelationship* apThis, unsigned __int64 apParentNPC)
{
	TESForm_ctor();
	apThis->u20 = apParentNPC;
	apThis->pVtable = BGSRelationship_vftable;
	apThis->u1a = 0x7d;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 3;
	return apThis;
}
}   // namespace ns_BGSRelationship_ctor_TESNPC

// @f4 0x140588250  shared/tesforms/character/BGSRelationship.cpp:127
namespace ns_BGSRelationship_dtor {
class BGSRelationship;

// A form as the relationship reads it: its id at +0x14.
struct R8250Form {
    char unk00[0x14];   // 00
    uint32_t formID;    // 14
};

// One entry of the relationship table (24 bytes): the pair key, the relationship and the chain link.
struct R8250Entry {
    uint64_t key;              // 00
    BGSRelationship* value;    // 08
    R8250Entry* next;          // 10
};

// The game state flags: whether the game is shutting down at +0x100D.
struct R8250GameState {
    char unk0000[0x100D];      // 0000
    bool shuttingDown;         // 100D
};

extern R8250GameState* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // the game state
extern uint32_t BGSRelationship_RelationshipMap_uiSize;           // the relationship table's capacity
extern uint32_t BGSRelationship_RelationshipMap_uiFree;           // its free count
extern R8250Entry* BGSRelationship_RelationshipMap_pTerminator;        // its sentinel
extern R8250Entry* BGSRelationship_RelationshipMap_pTable;        // its entries

bool TESForm_IsCreated(BGSRelationship* relationship);  // whether the form was registered
void TESForm_ClearData(BGSRelationship* relationship);  // clears the form's components
void TESForm_dtor(BGSRelationship* relationship);  // the base form destructor
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a key

// src: RTTI .?AVBGSRelationship@@ (a TESForm); the destructor's body.
class BGSRelationship {
public:
    virtual ~BGSRelationship();

    char unk08[0x18];          // 08
    R8250Form* parent;         // 20
    R8250Form* child;          // 28
};

// Unfiles the relationship from the pair table (keyed by the two form ids, larger one high), then destroys the form.
__forceinline BGSRelationship::~BGSRelationship()
{
    if (TESForm_IsCreated(this) && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->shuttingDown && parent && child) {
        uint32_t low = child->formID;
        uint32_t high = parent->formID;
        if (high < low) {
            const uint32_t swap = low;
            low = high;
            high = swap;
        }
        const uint64_t key = (static_cast<uint64_t>(high) << 32) | low;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        R8250Entry* entries = BGSRelationship_RelationshipMap_pTable;
        if (entries) {
            R8250Entry* entry = &entries[hash & (BGSRelationship_RelationshipMap_uiSize - 1)];
            if (entry->next) {
                R8250Entry* previous = NULL;
                do {
                    if (entry->key == key) {
                        goto found;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != BGSRelationship_RelationshipMap_pTerminator);
                goto done;
            found:
                R8250Entry* next = entry->next;
                if (next == BGSRelationship_RelationshipMap_pTerminator) {
                    if (previous) {
                        previous->next = BGSRelationship_RelationshipMap_pTerminator;
                    }
                    entry->next = NULL;
                } else {
                    entry->next = NULL;
                    memcpy_s(entry, sizeof(R8250Entry), next, sizeof(R8250Entry));
                    next->next = NULL;
                }
                ++BGSRelationship_RelationshipMap_uiFree;
            }
        }
    }
done:
    TESForm_ClearData(this);
    TESForm_dtor(this);
}

// src: RTTI .?AVBGSRelationship@@; the destructor (not the deleting one).
void BGSRelationship_dtor(BGSRelationship* relationship)
{
    relationship->BGSRelationship::~BGSRelationship();
}
}   // namespace ns_BGSRelationship_dtor

// @f4 0x140588380  shared/tesforms/character/BGSRelationship.cpp:142
// Sets a relationship form's data to its defaults: no NPCs, no association type, packed data 3.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class TESNPC;

// src: RTTI (BGSRelationship)
class BGSRelationship
{
public:
    void InitializeData();

    unsigned char unknown000[0x20];
    TESNPC* npc1;
    TESNPC* npc2;
    BGSAssociationType* assocType;
    uint32_t packedData;
};

void BGSRelationship::InitializeData()
{
    npc1 = 0;
    npc2 = 0;
    assocType = 0;
    packedData = 3;
}

// @f4 0x1405883a0  shared/tesforms/character/BGSRelationship.cpp:193
namespace ns_BGSRelationship_Load {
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
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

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
    virtual bool Load(TESFile* file);                             // slot 9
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
    void SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

class TESNPC;
class BGSAssociationType;

// The DATA chunk as stored in the file.  src: reasoned name
struct RelationshipData
{
    uint32_t uiNPC1FormID;          // 00
    uint32_t uiNPC2FormID;          // 04
    uint32_t uiPackedData;          // 08
    uint32_t uiAssocTypeFormID;     // 0c
};

// src: PC_PDB_2019
class BGSRelationship : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    TESNPC* pNPC1;                          // 20
    TESNPC* pNPC2;                          // 28
    BGSAssociationType* pAssocType;         // 30
    uint32_t uiPackedData;                  // 38
};

// src: PC_PDB_2019 (BGSRelationship::Load)
bool BGSRelationship::Load(TESFile* apFile)
{
    FormTypeScope outer(0x62);
    if (apFile->GetTESForm() != 0x7d) {
        outer.Restore();
        return false;
    }
    LoadForm(apFile);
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
        case CHUNK_DATA: {
            RelationshipData data;
            apFile->GetChunkData(&data, sizeof(data));
            pNPC1 = (TESNPC*)(uintptr_t)data.uiNPC1FormID;
            pNPC2 = (TESNPC*)(uintptr_t)data.uiNPC2FormID;
            pAssocType = (BGSAssociationType*)(uintptr_t)data.uiAssocTypeFormID;
            uiPackedData = data.uiPackedData;
            break;
        }
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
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
    outer.Restore();
    return true;
}
}   // namespace ns_BGSRelationship_Load

// @f4 0x1405885a0  shared/tesforms/character/BGSRelationship.cpp:235
namespace ns_BGSRelationship_InitItemImpl {
class TESFile;
class TESForm;
struct RegionLocationHandleMapTag;

template <class Key, class Value, class Tag>
class BSTScatterTable
{
public:
    void Grow();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);   // CRC32 of a 64-bit key

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    void SetInitialized(bool initialized);                         // sets the initialized flag (0x8)

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;       // 10
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class BGSRelationship;

class TESNPC : public TESForm
{
public:
    void AddRelationship(BGSRelationship* relationship);            // adds the relationship to the NPC
};


class BGSRelationship : public TESForm
{
public:
    void InitItemImpl();

    TESNPC* m_npc1;                     // 20
    TESNPC* m_npc2;                     // 28
    BGSAssociationType* m_association;  // 30
};

inline uint32_t CalcHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// The global map of relationships, keyed by the two NPC form IDs (larger one in the high half).
class RelationshipMap : public BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag>
{
public:
    bool BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor(void* entries, uint32_t hash, uint64_t& key, BGSRelationship*& value, bool& inserted);

    __forceinline void Insert(uint64_t key, BGSRelationship* value)
    {
        const uint32_t hash = CalcHash(key);
        bool inserted;
        while (!BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor(m_entries, hash, key, value, inserted))
            Grow();
    }

    uint8_t pad00[0x20];
    void* m_entries;    // 20
};

extern RelationshipMap BGSRelationship_RelationshipMap_at_8;
extern __declspec(thread) uint32_t etMemContextS;  // form type being initialized on this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: RTTI (BGSRelationship vtable slot 22 = TESForm::InitItemImpl in the modding community's TESForm layout)
void BGSRelationship::InitItemImpl()
{
    FormTypeScope scope(0x62);
    if (!IsInitialized()) {
        if (m_npc1) {
            uint32_t uitempint = (uint32_t)(uintptr_t)m_npc1;
            AddCompileIndex(uitempint, GetFile(-1));
            TESForm* form = TESForm_GetFormByNumericID(uitempint);
            if (form && form->m_formType == 0x2d)
                m_npc1 = (TESNPC*)form;
            else
                m_npc1 = 0;
        }
        if (m_npc2) {
            uint32_t uitempint = (uint32_t)(uintptr_t)m_npc2;
            AddCompileIndex(uitempint, GetFile(-1));
            TESForm* form = TESForm_GetFormByNumericID(uitempint);
            if (form && form->m_formType == 0x2d)
                m_npc2 = (TESNPC*)form;
            else
                m_npc2 = 0;
        }
        if (m_association) {
            uint32_t uitempint = (uint32_t)(uintptr_t)m_association;
            AddCompileIndex(uitempint, GetFile(-1));
            TESForm* form = TESForm_GetFormByNumericID(uitempint);
            if (form && form->m_formType == 0x7f)
                m_association = (BGSAssociationType*)form;
            else
                m_association = 0;
        }
        if (m_npc1 && m_npc2) {
            uint32_t low = m_npc2->m_formID;
            uint32_t high = m_npc1->m_formID;
            if (high < low) { const uint32_t t = low; low = high; high = t; }
            BGSRelationship_RelationshipMap_at_8.Insert(((uint64_t)high << 32) | low, this);
            m_npc1->AddRelationship(this);
            if (m_npc1 != m_npc2) m_npc2->AddRelationship(this);
        }
        SetInitialized(true);
    }
    scope.Restore();
}
}   // namespace ns_BGSRelationship_InitItemImpl

// @f4 0x1405887b0  shared/tesforms/character/BGSRelationship.cpp:352
namespace ns_BGSRelationship_GetRelationshipLevel {
struct BGSRelationship
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 pNPC1;
    unsigned __int64 pNPC2;
    unsigned __int64 pAssocType;
    unsigned int uiPackedData;
    unsigned int GetRelationshipLevel() const;
};
unsigned int BGSRelationship::GetRelationshipLevel() const
{
    return uiPackedData & 0x7fffffffu;
}
}   // namespace ns_BGSRelationship_GetRelationshipLevel

// @f4 0x1405887c0  shared/tesforms/character/BGSRelationship.cpp:359
namespace ns_BGSRelationship_SetRelationshipLevel {
class BGSRelationship;

class BGSRelationship
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0x30];
	unsigned int uiPackedData;
public:
    void SetRelationshipLevel(unsigned int auiArg1);
};

void BGSRelationship::SetRelationshipLevel(unsigned int aeLevel)
{
	uiPackedData = uiPackedData & 0x80000000;
	uiPackedData = uiPackedData | (unsigned int)aeLevel;
	AddChange(2);
}
}   // namespace ns_BGSRelationship_SetRelationshipLevel

// @f4 0x1405887e0  shared/tesforms/character/BGSRelationship.cpp:373
namespace ns_BGSRelationship_GetSecret {
struct BGSRelationship
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int uiPackedData;
    unsigned int GetSecret() const;
};
unsigned int BGSRelationship::GetSecret() const
{
    return uiPackedData >> 0x1fu;
}
}   // namespace ns_BGSRelationship_GetSecret

// @f4 0x1405887f0  shared/tesforms/character/BGSRelationship.cpp:380
namespace ns_BGSRelationship_SetSecret {
struct BGSRelationship {
    void* vtable;
    uint8_t unk08[0x30];
    uint32_t uiPackedData;
};

extern "C" void BGSRelationship_SetSecret(BGSRelationship* self, bool abVal)
{
    if (abVal != 0)
    {
        self->uiPackedData |= 0x80000000U;
    }
    else
    {
        self->uiPackedData &= 0x7FFFFFFFU;
    }

    void* vtable = self->vtable;
    typedef void (*VFunc)(void*, uint32_t);
    VFunc fn = *reinterpret_cast<VFunc*>(reinterpret_cast<uint8_t*>(vtable) + 0x68);
    fn(self, 2);
}
}   // namespace ns_BGSRelationship_SetSecret

// @f4 0x140588820  shared/tesforms/character/BGSRelationship.cpp:394
namespace ns_BGSRelationship_GetParentAssociationLabel {
uint64_t TESActorBase_GetSex(uint64_t);
uint64_t BGSAssociationType_GetAssociationLabel(uint64_t, uint32_t, uint32_t);

uint64_t BGSRelationship_GetParentAssociationLabel(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x30);
        if (!(value2 == 0)) {
            const uint64_t callResult1 = TESActorBase_GetSex(value1);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x30);
            return BGSAssociationType_GetAssociationLabel(value4, BGSAssociationType::PARENT, static_cast<uint32_t>(callResult1));
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_BGSRelationship_GetParentAssociationLabel

// @f4 0x140588860  shared/tesforms/character/BGSRelationship.cpp:406
namespace ns_BGSRelationship_GetChildAssociationLabel {
extern "C" int TESActorBase_GetSex(void* self);
extern "C" int BGSAssociationType_GetAssociationLabel(void* self, int a, int b);

class TESNPC;
class BGSAssociationType;
struct BGSRelationship {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pNPC1;
    TESNPC* pNPC2;
    BGSAssociationType* pAssocType;
};

extern "C" int BGSRelationship_GetChildAssociationLabel(const BGSRelationship* self)
{
    if (self->pNPC2 == nullptr || self->pAssocType == nullptr) {
        return 0;
    }
    int sex = TESActorBase_GetSex(self->pNPC2);
    return BGSAssociationType_GetAssociationLabel(self->pAssocType, 1, sex);
}
}   // namespace ns_BGSRelationship_GetChildAssociationLabel

// @f4 0x1405888b0  shared/tesforms/character/BGSRelationship.cpp:418
namespace ns_BGSRelationship_GetFamilyRelationship {
struct BGSAssociationType
{
    uint8_t unk00[0x40];
    uint8_t flag : 1; // 0x40
    uint8_t unkHigh : 7;
};

// Reasoned: flag bit 0 of the data at 0x30 (false without data).
struct BGSRelationship
{
    bool BGSRelationship_GetFamilyRelationship() const;

    uint8_t             unk00[0x30];
    BGSAssociationType* data; // 0x30
};

bool BGSRelationship::BGSRelationship_GetFamilyRelationship() const
{
    if (data)
        return data->flag ? true : false;
    return false;
}
}   // namespace ns_BGSRelationship_GetFamilyRelationship

// @f4 0x1405888d0  shared/tesforms/character/BGSRelationship.cpp:508
namespace ns_BGSRelationship_NumericValueToRelationship {
extern uint32_t BGSRelationship_iNumericValueForRelationShip[];

uint32_t BGSRelationship_NumericValueToRelationship(int aiLevel)
{
    bool found = false;
    uint32_t result = 4;
    const uint32_t* current = BGSRelationship_iNumericValueForRelationShip;
    uint32_t index = 0;

    do
    {
        if (found)
            break;
        if (*current == aiLevel)
        {
            result = index;
            found = true;
        }
        ++index;
        ++current;
    } while (index < 9);

    return result;
}
}   // namespace ns_BGSRelationship_NumericValueToRelationship

// @f4 0x140588c20  shared/tesforms/character/BGSRelationship.cpp:595
namespace ns_BGSRelationship_GetRelationshipLevel_TESNPC {
// The rank of the relationship between two NPCs (its packed data without the top bit), or 4 when they have none.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class TESNPC;

// src: RTTI (BGSRelationship), members after CommonLibF4 TESForms.h
class BGSRelationship
{
public:
    virtual ~BGSRelationship();

    unsigned char unknown008[0x18];
    TESNPC* npc1;               // 20
    TESNPC* npc2;               // 28
    BGSAssociationType* assocType;            // 30 (BGSAssociationType)
    uint32_t packedData;        // 38
};

BGSRelationship* BGSRelationship_GetRelationship(TESNPC* first, TESNPC* second);

int32_t BGSRelationship_GetRelationshipLevel_TESNPC(TESNPC* apNPC1, TESNPC* apNPC2)
{
    BGSRelationship* relationship = BGSRelationship_GetRelationship(apNPC1, apNPC2);
    if (relationship)
        return relationship->packedData & 0x7FFFFFFF;
    return 4;
}
}   // namespace ns_BGSRelationship_GetRelationshipLevel_TESNPC

// @f4 0x140588c50  shared/tesforms/character/BGSRelationship.cpp:610
extern "C" void* BGSRelationship_GetRelationship();
extern "C" void* RelationshipValue_4;
extern "C" void* RelationshipValue;

extern "C" uint32_t BGSRelationship_GetRelationshipLevelValue()
{
    uint32_t saved = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(RelationshipValue_4) + 8);
    void* result = BGSRelationship_GetRelationship();
    if (result != nullptr) {
        uint32_t index = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x38);
        index &= 0x7FFFFFFFU;
        void* entry = reinterpret_cast<void**>(&RelationshipValue)[index];
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(entry) + 8);
    }
    return saved;
}

// @f4 0x140588ca0  shared/tesforms/character/BGSRelationship.cpp:634
namespace ns_BGSRelationship_GetRelationshipFavorPointsValue {
// Returns the id (+8) of the table entry selected by the current object's index (+0x38, top bit masked off), or the
// default entry's (index 4) id when there is no current object. Real name unknown.

struct TableEntry
{
    void* unk00;
    uint32_t id;   // 08
};

struct Current
{
    char unk00[0x38];
    uint32_t index;   // 38 (top bit is a flag)
};

extern TableEntry* FavorPointsValue[];
Current* BGSRelationship_GetRelationship();

uint32_t BGSRelationship_GetRelationshipFavorPointsValue()
{
    TableEntry* fallback = FavorPointsValue[4];
    uint32_t fallbackID = fallback ? fallback->id : 0;
    Current* current = BGSRelationship_GetRelationship();
    if (current) {
        TableEntry* entry = FavorPointsValue[current->index & 0x7fffffff];
        return entry ? entry->id : 0;
    }
    return fallbackID;
}
}   // namespace ns_BGSRelationship_GetRelationshipFavorPointsValue

// @f4 0x140588d10  shared/tesforms/character/BGSRelationship.cpp:625
namespace ns_BGSRelationship_GetRelationshipValue {
extern "C" {
    extern void* RelationshipValue[];
}

int32_t BGSRelationship_GetRelationshipValue(int32_t aeLevel) {
    void* ptr = RelationshipValue[aeLevel];
    struct Target {
        uint64_t unk00;
        uint32_t val;
    };
    Target* target = (Target*)ptr;
    return target->val;
}
}   // namespace ns_BGSRelationship_GetRelationshipValue

// @f4 0x140588d30  shared/tesforms/character/BGSRelationship.cpp:648
namespace ns_BGSRelationship_GetFavorPointsValue {
struct DataEntry
{
    uint8_t unk00[0x8];
    int32_t value;
};

extern "C" {
    extern DataEntry* FavorPointsValue[];
}

extern "C" int32_t BGSRelationship_GetFavorPointsValue(int32_t aeLevel)
{
    DataEntry* entry = FavorPointsValue[aeLevel];

    if (entry != nullptr)
    {
        return entry->value;
    }

    return 0;
}
}   // namespace ns_BGSRelationship_GetFavorPointsValue

// @f4 0x140588d50  shared/tesforms/character/BGSRelationship.cpp:660
namespace ns_BGSRelationship_SaveGame {
struct BGSRelationship {
    uint8_t unk00[0x20];
    uint64_t pNPC1;
    uint64_t pNPC2;
    uint64_t pAssocType;
    uint32_t uiPackedData;
};

struct BGSSaveFormBuffer {
    void* unk00;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    uint8_t unk18[3];
    uint8_t flagBytes[4];
};

void TESForm_SaveGame(BGSRelationship* source, BGSSaveFormBuffer* array);
bool TESForm_IsCreated(BGSRelationship* source);
void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveFormBuffer* array, uint64_t value, int options);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* array, uint32_t capacity);

void BGSRelationship_SaveGame(BGSRelationship* source, BGSSaveFormBuffer* apSaveGameBuffer)
{
    TESForm_SaveGame(source, apSaveGameBuffer);

    if (TESForm_IsCreated(source))
    {
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, source->pNPC1, 0);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, source->pNPC2, 0);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, source->pAssocType, 0);
    }

    uint32_t flags = *(uint32_t*)apSaveGameBuffer->flagBytes;
    if (((uint8_t)(flags >> 1) & 1) != 0)
    {
        uint32_t value = source->uiPackedData;
        uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
        if (newSize > apSaveGameBuffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
        uint32_t index = apSaveGameBuffer->iBufferPosition;
        *(uint32_t*)(index + apSaveGameBuffer->Buffer) = value;
        apSaveGameBuffer->iBufferPosition = newSize;
    }
}
}   // namespace ns_BGSRelationship_SaveGame

// @f4 0x140588fe0  shared/tesforms/character/BGSRelationship.cpp:705
namespace ns_BGSRelationship_InitLoadGame {
class TESFile;

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned) throw();
}

extern void TESForm_InitLoadGame(TESForm *self, BGSLoadFormBuffer *) throw();
class TESNPC : public TESForm {};

class BGSRelationship : public TESForm {
public:
  virtual void InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) throw();
  TESNPC *pNPC1;
  TESNPC *pNPC2;
  BGSAssociationType *pAssocType;
  unsigned uiPackedData;
};

struct RelationMap {
  struct Entry {
    unsigned __int64 key;
    BGSRelationship *value;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(unsigned __int64 key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline void Erase(unsigned __int64 key) {
    unsigned hash = Hash(key);
    if (entries) {
      Entry *cursor = entries + (hash & (capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == key) {
            Entry *next = cursor->next;
            if (next == sentinel) {
              if (previous)
                previous->next = sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != sentinel);
      }
    }
  }
};

extern RelationMap BGSRelationship_RelationshipMap_at_8;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) throw() : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() throw() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x140588fe0
void BGSRelationship::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  MemoryContext context(0x62);
  TESForm_InitLoadGame(this, apLoadGameBuffer);
  unsigned uitempID1 = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(pNPC1));
  if (uitempID1) {
    AddCompileIndex(uitempID1, GetFile(-1));
    pNPC1 = dynamic_cast<TESNPC *>(GetFormByNumericID(uitempID1));
  }
  unsigned uitempID2 = static_cast<unsigned>(reinterpret_cast<unsigned __int64>(pNPC2));
  if (uitempID2) {
    AddCompileIndex(uitempID2, GetFile(-1));
    pNPC2 = dynamic_cast<TESNPC *>(GetFormByNumericID(uitempID2));
  }
  if (!pNPC1 || !pNPC2) {
    unsigned id2 = uitempID2;
    unsigned id1 = uitempID1;
    if (id1 < id2) {
      unsigned t = id2;
      id2 = id1;
      id1 = t;
    }
    unsigned __int64 key = (unsigned __int64(id1) << 32) | id2;
    BGSRelationship_RelationshipMap_at_8.Erase(key);
  }
}
}   // namespace ns_BGSRelationship_InitLoadGame

// @f4 0x1405891a0  shared/tesforms/character/BGSRelationship.cpp:475
namespace ns_BGSRelationship_GetRelationship {
struct Entry
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

struct TESNPC
{
    char pad00[0x14];
    uint32_t iFormID;                      // 0x14
};

extern Entry* BGSRelationship_RelationshipMap_pTable;
extern uint32_t BGSRelationship_RelationshipMap_uiSize;
extern Entry* BGSRelationship_RelationshipMap_pTerminator;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

static Entry* Find(uint32_t hash, uint64_t key)
{
    Entry* result = 0;
    Entry* entries = BGSRelationship_RelationshipMap_pTable;
    if (entries)
    {
        Entry* entry = &entries[hash & (BGSRelationship_RelationshipMap_uiSize - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != BGSRelationship_RelationshipMap_pTerminator);
        }
    }
    return result;
}

void* BGSRelationship_GetRelationship(const TESNPC* a, const TESNPC* apNPC2)
{
    void* result = 0;
    if (a && apNPC2)
    {
        uint32_t lo = apNPC2->iFormID;
        uint32_t hi = a->iFormID;
        if (hi < lo)
        {
            uint32_t t = lo;
            lo = hi;
            hi = t;
        }
        uint64_t key = ((uint64_t)hi << 32) | lo;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* found = Find(hash, key);
        if (found)
            result = found->value;
    }
    return result;
}
}   // namespace ns_BGSRelationship_GetRelationship

// @f4 0x1405892a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRelationship_lambda_255561d0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSRelationship_lambda_255561d0_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSRelationship_lambda_255561d0_operator_call

// @f4 0x140589320  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRelationship_lambda_d6f5579a_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSRelationship_lambda_d6f5579a_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSRelationship_lambda_d6f5579a_operator_call

// @f4 0x1405893b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSRelationship_lambda_a46d01c5_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1405893d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRelationship_lambda_a46d01c5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSRelationship_lambda_a46d01c5_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSRelationship_lambda_a46d01c5_helper_func_cdecl

// @f4 0x140589420  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRelationship_lambda_bc5d60b4_operator_call {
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

bool BGSRelationship_lambda_bc5d60b4_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSRelationship_lambda_bc5d60b4_operator_call

// @f4 0x140589470  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRelationship_lambda_bc5d60b4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSRelationship_lambda_bc5d60b4_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSRelationship_lambda_bc5d60b4_helper_func_cdecl

// @f4 0x1405894d0  bscore/BSTScatterTable.h:606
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

// @f4 0x1405895a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BGSRelationship_BGSRelationship {
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BGSRelationship_BGSRelationship(HashMapCtl* map, BucketNode** apTable, unsigned int auiHashValue,
                   const unsigned long long* aKey, unsigned long long* aValue)
{
    BucketNode* hit = NULL;
    if (apTable != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & auiHashValue);
        BucketNode* nd = (BucketNode*)((unsigned char*)apTable + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *aKey;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *aValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BGSRelationship_BGSRelationship

// @f4 0x140589620  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSAssociationType {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSAssociationType; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSAssociationType(Reader* reader, BGSAssociationType** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSAssociationType*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSAssociationType

// @f4 0x140589680  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSRelationship(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSRelationship(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor

// @f4 0x1405897f0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BGSRelationship(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_uint64_BGSRelationship_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSRelationship(table);
    }
}

// @f4 0x140589990  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSRelationship_125_ctor {
class BGSRelationship;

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
ConcreteFormFactory<BGSRelationship, 125>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(125, this);
}
}   // namespace ns_ConcreteFormFactory_BGSRelationship_125_ctor

// @f4 0x140589a40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSRelationship {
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

void BSTScatterTableKernel_NoOpFunctor_BGSRelationship(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSRelationship(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSRelationship(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_BGSRelationship

// @f4 0x140589b20  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSRelationship_125_dtor {
class BGSRelationship;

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
ConcreteFormFactory<BGSRelationship, 125>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(125);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSRelationship_125_dtor

// @f4 0x140589ba0
namespace ns_ConcreteFormFactory_BGSRelationship_125_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSRelationship_125_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSRelationship; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSRelationship(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSRelationship_125_vftable;
    IFormFactory_UnregisterFormFactory(125);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSRelationship_125_scalar_deleting_dtor

// @f4 0x140589c10
namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSRelationship_125_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSRelationship; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSRelationship(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSRelationship_125_vftable;
    IFormFactory_UnregisterFormFactory(125);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_scalar_deleting_dtor

// @f4 0x140589c80
namespace ns_BGSRelationship_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSRelationship_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSRelationship_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSRelationship_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSRelationship_scalar_deleting_dtor

// @f4 0x140589ce0  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSRelationship(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x140589d50  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSRelationship_125_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned int u38;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSRelationship_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);

Result1* ConcreteFormFactory_BGSRelationship_125_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->u1a = 0x7d;
	r1->pVtable = BGSRelationship_vftable;
	r1->u38 = 3;
	r1->u20 = 0;
	r1->u28 = 0;
	r1->u30 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_BGSRelationship_125_Create

// @f4 0x140589de0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BGSRelationship_BGSRelationship_2 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BGSRelationship_BGSRelationship_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BGSRelationship_BGSRelationship_2

// @f4 0x140589e40  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSRelationship {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BGSRelationship(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSRelationship

// @f4 0x140589ee0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSRelationship_125_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSRelationship;

const ENUM_FORM_ID kRELA = static_cast<ENUM_FORM_ID>(0x7D);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSRelationship, kRELA>*)
{
    return kRELA;
}
}   // namespace ns_ConcreteFormFactory_BGSRelationship_125_GetFormID

// @f4 0x140589ef0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSRelationship_125_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSRelationship_125_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSRelationship_125_GetFormName

// @f4 0x140589f00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRelationship {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSRelationship(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSRelationship

// @f4 0x140589f60  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSRelationship;

const OBJECT_CATEGORY_TYPE kBGSRelationshipObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSRelationship, static_cast<ENUM_FORM_ID>(0x7D),
    static_cast<OBJECT_TYPE>(80), kBGSRelationshipObjectCategory> BGSRelationshipObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSRelationshipObjectFactory*)
{
    return kBGSRelationshipObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_GetObjectCategory

// @f4 0x140589f70  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSRelationship_125_80_5_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_GetObjectName

// @f4 0x140589f80  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSRelationship;

const OBJECT_TYPE kBGSRelationshipObjectType = static_cast<OBJECT_TYPE>(80);
typedef ConcreteObjectFormFactory<
    BGSRelationship, static_cast<ENUM_FORM_ID>(0x7D),
    kBGSRelationshipObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSRelationshipObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSRelationshipObjectFactory*)
{
    return kBGSRelationshipObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSRelationship_125_80_5_GetObjectType

// @f4 0x140589f90  shared/tesforms/character/BGSRelationship.h:133
// Reasoned: a 64-bit key for an unordered pair of ids (larger id in the high half).
uint64_t BGSRelationship_GetRelationshipKey(uint32_t a, uint32_t b)
{
    if (a < b)
    {
        uint32_t t = b;
        b = a;
        a = t;
    }
    return ((uint64_t)a << 32) | b;
}

// @f4 0x140589fb0  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BGSRelationship_BGSRelationship {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BGSRelationship_BGSRelationship(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BGSRelationship_BGSRelationship

// @f4 0x140589fd0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BGSRelationship_BGSRelationship_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x140589ff0  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_BGSRelationship {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSRelationship(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSRelationship

// @f4 0x14058a000  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BGSRelationship(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x14058a020  shared/tesforms/character/BGSAssociationType.h:62
namespace ns_BGSAssociationType_QFamilyAssociation {
struct BGSAssociationType
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int uiFlags;
    unsigned int QFamilyAssociation() const;
};
unsigned int BGSAssociationType::QFamilyAssociation() const
{
    return uiFlags & 0x1u;
}
}   // namespace ns_BGSAssociationType_QFamilyAssociation

// @f4 0x14058a030  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSRelationship {
extern void* BSTScatterTableKernel_deadbeef_BGSRelationship;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143714560.
void* BSTScatterTableKernel_QTerminatorAddr_BGSRelationship()
{
    return &BSTScatterTableKernel_deadbeef_BGSRelationship;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSRelationship

// @f4 0x14058a040  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSRelationship {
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

// src: reasoned
struct RegionLocationHandleMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag> RegionLocationScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_uint64_BGSRelationship_BSTScatterTableHeapAllocator(
    RegionLocationScatterTable* table,
    RegionLocationScatterTable::Entry* entries,
    uint32_t hash,
    RegionLocationScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_uint64_BGSRelationship_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSRelationship

// @f4 0x14058a150  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSRelationship {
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
void BSTScatterTableKernel_ConditionalRemoveAt_BGSRelationship(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSRelationship(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSRelationship(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSRelationship

// @f4 0x14058a1a0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSRelationship {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSRelationship(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSRelationship(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSRelationship(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSRelationship

// @f4 0x14058a1c0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSRelationship {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_BGSRelationship(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** aKey)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSRelationship(table, table->buckets, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSRelationship

// @f4 0x14058a220  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSRelationship(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_uint64_BGSRelationship_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSRelationship(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}

// @f4 0x14058a370  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BGSRelationship_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSRelationship(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_BGSRelationship_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_BGSRelationship_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSRelationship(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BGSRelationship_BSTScatterTableHeapAllocator

// @f4 0x1429d4980  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRelationship {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRelationship();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRelationship() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRelationship);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRelationship

// @f4 0x1429d49b0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSRelationship {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSRelationship(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSRelationship

// @f4 0x1429d49c0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRelationship;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRelationship(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRelationship);
}

// @f4 0x1429d49d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRelationship {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRelationship;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRelationship(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRelationship);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRelationship

// @f4 0x1429d49e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRelationship {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRelationship;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRelationship(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRelationship);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRelationship

// @f4 0x1429d49f0  shared/tesforms/character/BGSRelationship.cpp:44
namespace ns_init_BGSRelationship_RelationshipMap {
extern uint8_t atexit_BGSRelationship_RelationshipMap;
void* atexit_atonexit(void*);

void* init_BGSRelationship_RelationshipMap(void) {
    return atexit_atonexit(&atexit_BGSRelationship_RelationshipMap);
}
}   // namespace ns_init_BGSRelationship_RelationshipMap

// @f4 0x1429d4a00  bscore/bscoremath.h:47
extern float DEG_1_BGSRelationship;
extern float real_41700000;
extern float DEG_15_BGSRelationship;

void init_DEG_15_BGSRelationship()
{
	DEG_15_BGSRelationship = real_41700000 * DEG_1_BGSRelationship;
}

// @f4 0x1429d4a20  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSRelationship {
extern float DEG_TO_RAD_BGSRelationship;
extern float DEG_1_BGSRelationship;

void init_DEG_1_BGSRelationship()
{
    DEG_1_BGSRelationship = DEG_TO_RAD_BGSRelationship;
}
}   // namespace ns_init_DEG_1_BGSRelationship

// @f4 0x1429d4a40  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSRelationship {
extern unsigned char EmptyIdentifierSC_BGSRelationship[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSRelationship()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSRelationship, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSRelationship

// @f4 0x1429d4a50  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSRelationship {
extern float fHk2BSScaleSC_BGSRelationship;
extern float fBS2HkScaleSC_BGSRelationship;

float init_bhkConvert_fBS2HkScaleSC_BGSRelationship()
{
    fBS2HkScaleSC_BGSRelationship = 1.0f / fHk2BSScaleSC_BGSRelationship;
    return 1.0f / fHk2BSScaleSC_BGSRelationship;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSRelationship

// @f4 0x1429d4a70  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSRelationship;
extern float fMaxAngleToConsiderForwardC_BGSRelationship;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSRelationship()
{
    fMaxAngleToConsiderForwardC_BGSRelationship = DEG_15_BGSRelationship;
}

// @f4 0x1429d4a90  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSRelationship {
extern float DEG_1_BGSRelationship;
extern float fSmallAngleS_BGSRelationship;

void init_Movement_Constants_fSmallAngleS_BGSRelationship()
{
    fSmallAngleS_BGSRelationship = DEG_1_BGSRelationship;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSRelationship

// @f4 0x1429d4ab0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSRelationship {
extern float DEG_1_BGSRelationship;
extern float fSmallAngleSpeedS_BGSRelationship;

void init_Movement_Constants_fSmallAngleSpeedS_BGSRelationship()
{
    fSmallAngleSpeedS_BGSRelationship = DEG_1_BGSRelationship;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSRelationship

// @f4 0x1429d4ad0  shared/tesforms/character/BGSRelationship.cpp:25
namespace ns_init_sRelationshipFactory {
extern void* sRelationshipFactory;
extern void* ConcreteObjectFormFactory_BGSRelationship_125_80_5_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sRelationshipFactory();
int atexit_atonexit(void (*apFunc)());

void init_sRelationshipFactory()
{
	IFormFactory_RegisterFormFactory(0x7d, &sRelationshipFactory);
	sRelationshipFactory = ConcreteObjectFormFactory_BGSRelationship_125_80_5_vftable;
	atexit_atonexit(atexit_sRelationshipFactory);
}
}   // namespace ns_init_sRelationshipFactory

// @f4 0x1429d4b00  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSRelationship;
extern float vBS2HkScaleSC_BGSRelationship;
extern float vBS2HkScaleSC_m128_f32_1_BGSRelationship;
extern float vBS2HkScaleSC_m128_f32_2_BGSRelationship;

void init_bhkConvert_vBS2HkScaleSC_BGSRelationship()
{
	vBS2HkScaleSC_BGSRelationship = fBS2HkScaleSC_BGSRelationship;
	vBS2HkScaleSC_m128_f32_1_BGSRelationship = fBS2HkScaleSC_BGSRelationship;
	vBS2HkScaleSC_m128_f32_2_BGSRelationship = fBS2HkScaleSC_BGSRelationship;
}

// @f4 0x1429d4b30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSRelationship {
extern float fHk2BSScaleSC_BGSRelationship;
extern float vHk2BSScaleSC_BGSRelationship;
extern float vHk2BSScaleSC_m128_f32_1_BGSRelationship;
extern float vHk2BSScaleSC_m128_f32_2_BGSRelationship;

void init_bhkConvert_vHk2BSScaleSC_BGSRelationship()
{
	vHk2BSScaleSC_BGSRelationship = fHk2BSScaleSC_BGSRelationship;
	vHk2BSScaleSC_m128_f32_1_BGSRelationship = fHk2BSScaleSC_BGSRelationship;
	vHk2BSScaleSC_m128_f32_2_BGSRelationship = fHk2BSScaleSC_BGSRelationship;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSRelationship

// @f4 0x142b6dbf0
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

// @f4 0x142b6dc50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRelationship {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRelationship()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRelationship

// @f4 0x142b6dc60
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRelationship()
{
}

// @f4 0x142b6dc70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRelationship {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRelationship()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRelationship

// @f4 0x142b6dc80
namespace ns_atexit_BGSRelationship_RelationshipMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSRelationship_RelationshipMap_at_8;
void BSTScatterTableBase_dtor_BGSRelationship(void *object);

void atexit_BGSRelationship_RelationshipMap() { BSTScatterTableBase_dtor_BGSRelationship(&BGSRelationship_RelationshipMap_at_8); }
}   // namespace ns_atexit_BGSRelationship_RelationshipMap
