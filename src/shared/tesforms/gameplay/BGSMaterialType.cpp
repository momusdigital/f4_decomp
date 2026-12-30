// Functions of shared/tesforms/gameplay/BGSMaterialType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSSpinLock.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HashMap.h"
#include "shared/IFormFactory.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "shared/ScatterTableEntry.h"
#include "shared/ScatterEntry.h"
#include "enums/BSCRC32.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x1404b2e30  shared/tesforms/gameplay/BGSMaterialType.cpp:35
namespace ns_BGSMaterialType_ctor {
extern "C" void TESForm_ctor(void* self);
extern "C" void TESModel_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void* BGSMaterialType_vftable;
extern "C" uint32_t NiColor_WHITE;
extern "C" uint32_t NiColor_WHITE_g;
extern "C" uint32_t NiColor_WHITE_b;

struct BGSMaterialType {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0x5];
    uint64_t unk20;
    uint8_t unk28[0x28];
    uint64_t pParentType;
    uint64_t pHavokImpactDataSet;
    uint8_t unk60[0x8];
    uint32_t uiMaterialID;
    uint32_t MaterialColor_r;
    uint32_t MaterialColor_g;
    uint32_t MaterialColor_b;
    uint32_t fBuoyancy;
    uint32_t uiFlags;
};

extern "C" BGSMaterialType* BGSMaterialType_ctor(BGSMaterialType* self)
{
    TESForm_ctor(self);
    self->vtable = &BGSMaterialType_vftable;
    TESModel_ctor(&self->unk20);
    self->pParentType = 0;
    self->pHavokImpactDataSet = 0;
    BSFixedString_ctor(&self->unk60);
    self->uiMaterialID = 0;
    self->MaterialColor_r = NiColor_WHITE;
    self->MaterialColor_g = NiColor_WHITE_g;
    self->MaterialColor_b = NiColor_WHITE_b;
    self->fBuoyancy = 0x3f800000U;
    self->uiFlags = 0;
    self->cFormType = 0x66;
    return self;
}
}   // namespace ns_BGSMaterialType_ctor

// @f4 0x1404b3020  shared/tesforms/gameplay/BGSMaterialType.cpp:71
namespace ns_BGSMaterialType_Load {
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
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void GetChunkData(char* buffer);                             // reads the chunk as a string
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


class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)
    BSFixedString* BSFixedString_ctor_char(const char* string);             // constructor
    BSFixedString& BSFixedString_operator_assign_2(BSFixedString& other);           // move assignment
    void BSFixedString_dtor();                                         // destructor

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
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

// src: reasoned name (named member at 0x20, virtual setter at slot 8)
class TESModel
{
public:
    virtual void vf00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf05();
    virtual void vf06();
    virtual void GetModel();
    virtual void SetName(const char* name);                       // slot 8

    uint8_t pad08[0x30 - 0x08];
};

class BGSImpactDataSet;

// src: RTTI (BGSMaterialType)
class BGSMaterialType : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    void BGSMaterialType_CalcMaterialID();                                         // CalcMaterialID

    TESModel m_name;                // 20 ANAM
    BGSMaterialType* m_parent;              // 50 PNAM
    BGSImpactDataSet* m_havokImpactDataSet; // 58 HNAM
    BSFixedString m_breakableFXModel;       // 60 MNAM
    uint8_t pad68[0x6c - 0x68];
    float m_color[3];                       // 6c CNAM
    float m_buoyancy;                       // 78 BNAM
    uint32_t m_flags;                       // 7c FNAM
};

// src: symbol map (BGSMaterialType::Load)
bool BGSMaterialType::Load(TESFile* apFile)
{
    FormTypeScope outer(0x62);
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
        case CHUNK_ANAM: {
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_chunkSize, 8);
            char* name = buffer.m_data;
            apFile->GetChunkData(name);
            m_name.SetName(name);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            break;
        }
        case CHUNK_PNAM: {
            uint32_t uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            m_parent = (BGSMaterialType*)(uintptr_t)uitempint;
            break;
        }
        case CHUNK_MNAM: {
            char buffer[0x104];
            apFile->GetChunkData(buffer, sizeof(buffer));
            BSFixedString model;
            m_breakableFXModel.BSFixedString_operator_assign_2(*model.BSFixedString_ctor_char(buffer));
            model.BSFixedString_dtor();
            BGSMaterialType_CalcMaterialID();
            break;
        }
        case CHUNK_CNAM:
            apFile->GetChunkData(m_color, sizeof(m_color));
            break;
        case CHUNK_BNAM:
            apFile->GetChunkData(&m_buoyancy, sizeof(m_buoyancy));
            break;
        case CHUNK_FNAM:
            apFile->GetChunkData(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_HNAM: {
            uint32_t uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            m_havokImpactDataSet = (BGSImpactDataSet*)(uintptr_t)uitempint;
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
}   // namespace ns_BGSMaterialType_Load

// @f4 0x1404b33a0  shared/tesforms/gameplay/BGSMaterialType.cpp:158
namespace ns_BGSMaterialType_InitItemImpl {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESFile;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    TESFile* GetFile(int32_t aiIndex);
    // src: symbol map (TESForm::SetInitialized)
    void SetInitialized(bool abInitialized);

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: PC_PDB_2019
class BGSImpactDataSet : public TESForm
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, typename Traits::ValueType arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

class BGSMaterialType;

typedef BSTScatterTableTraits<uint32_t, BGSMaterialType*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSMaterialType*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    MaterialTypeTraits;

extern BSTScatterTable<MaterialTypeTraits> BGSMaterialType_MaterialIDMap_at_8;    // the material ID -> material type map

// src: PC_PDB_2019
class BGSMaterialType : public TESForm
{
public:
    virtual void InitItemImpl();

    uint8_t BreakableFXModel[0x50 - 0x20];  // 20 (TESModel)
    BGSMaterialType* pParentType;           // 50
    BGSImpactDataSet* pHavokImpactDataSet;  // 58
    const char* MaterialName;               // 60 (BSFixedString)
    uint32_t uiMaterialID;                  // 68
    float MaterialColor[3];                 // 6c (NiColor)
    float fBuoyancy;                        // 78
    uint32_t uiFlags;                       // 7c
};

// src: PC_PDB_2019 0x1404b33a0
void BGSMaterialType::InitItemImpl()
{
    FormTypeScope scope(0x62);
    if (!IsInitialized()) {
        {
            uint32_t uitempint;
            if (pParentType) {
                uitempint = (uint32_t)(uintptr_t)pParentType;
                AddCompileIndex(uitempint, GetFile(-1));
                TESForm* pform = GetFormByNumericID(uitempint);
                if (pform && pform->cFormType == 0x66)
                    pParentType = static_cast<BGSMaterialType*>(pform);
                else
                    pParentType = 0;
            }
            if (pHavokImpactDataSet) {
                uitempint = (uint32_t)(uintptr_t)pHavokImpactDataSet;
                AddCompileIndex(uitempint, GetFile(-1));
                TESForm* pform = GetFormByNumericID(uitempint);
                if (pform && pform->cFormType == 0x68)
                    pHavokImpactDataSet = static_cast<BGSImpactDataSet*>(pform);
                else
                    pHavokImpactDataSet = 0;
            }
        }
        BGSMaterialType_MaterialIDMap_at_8.SetAt(uiMaterialID, this);
        SetInitialized(true);
    }
    scope.Restore();
}
}   // namespace ns_BGSMaterialType_InitItemImpl

// @f4 0x1404b3520  shared/tesforms/gameplay/BGSMaterialType.cpp:63
class BGSMaterialType_ClearData_Interface
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();    virtual void Run(); // 0x18
};

// Reasoned: forwards to the interface member at 0x20.
struct BGSMaterialType_ClearData_Owner
{
    void BGSMaterialType_ClearData();

    uint8_t                 unk00[0x20];
    BGSMaterialType_ClearData_Interface part; // 0x20
};

void BGSMaterialType_ClearData_Owner::BGSMaterialType_ClearData()
{
    part.Run();
}

// @f4 0x1404b3540  shared/tesforms/gameplay/BGSMaterialType.cpp:284
struct Node
{
    uint8_t unknown000[0x50];
    Node* unknown050;
};

bool BGSMaterialType_IsDescendant(Node* first, Node* last)
{
    bool found = false;
    if (last != nullptr && first != nullptr) {
        do {
            if (found)
                break;
            found = (first == last);
            if (!found)
                first = first->unknown050;
        } while (first != nullptr);
    }
    return found;
}

// @f4 0x1404b3570  shared/tesforms/gameplay/BGSMaterialType.cpp:274
namespace ns_BGSMaterialType_GetModelForBreakableFX {
struct BGSMaterialType {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    void* GetModelForBreakableFX();
};

void* BGSMaterialType::GetModelForBreakableFX() {
    return &unk28;
}
}   // namespace ns_BGSMaterialType_GetModelForBreakableFX

// @f4 0x1404b3580  shared/tesforms/gameplay/BGSMaterialType.cpp:235
namespace ns_BGSMaterialType_GetMaterialFromID {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct BGSMaterialTypeHashEntry
{
    uint32_t key;
    uint8_t pad04[4];
    void* value;
    BGSMaterialTypeHashEntry* next;
};

extern uint32_t BGSMaterialType_MaterialIDMap_uiSize;
extern BGSMaterialTypeHashEntry* BGSMaterialType_MaterialIDMap_pTerminator;
extern BGSMaterialTypeHashEntry* BGSMaterialType_MaterialIDMap_pTable;

__forceinline BGSMaterialTypeHashEntry* find_entry(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    BGSMaterialTypeHashEntry* result = 0;
    BGSMaterialTypeHashEntry* entries = BGSMaterialType_MaterialIDMap_pTable;
    if (entries)
    {
        BGSMaterialTypeHashEntry* entry = &entries[(uint64_t)(BGSMaterialType_MaterialIDMap_uiSize - 1) & hash];
        if (entry && entry->next)
        {
            BGSMaterialTypeHashEntry* sentinel = BGSMaterialType_MaterialIDMap_pTerminator;
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result;
}

// src: PC_PDB_2019 0x1404b3580
void* BGSMaterialType_GetMaterialFromID(unsigned int auiID)
{
    void* value = 0;
    BGSMaterialTypeHashEntry* entry = find_entry(auiID);
    if (entry)
        value = entry->value;
    return value;
}
}   // namespace ns_BGSMaterialType_GetMaterialFromID

// @f4 0x1404b3600  shared/tesforms/gameplay/BGSMaterialType.cpp:247
namespace ns_BGSMaterialType_GetColorByMaterial {
uint64_t BGSMaterialType_GetMaterialFromID();

extern unsigned char NiColor_WHITE[];

uint64_t BGSMaterialType_GetColorByMaterial()
{
    const uint64_t callResult1 = BGSMaterialType_GetMaterialFromID();
    if (!(callResult1 == 0)) {
        return (callResult1 + 0x6c);
    }
    return reinterpret_cast<uintptr_t>(NiColor_WHITE);
}
}   // namespace ns_BGSMaterialType_GetColorByMaterial

// @f4 0x1404b3630  shared/tesforms/gameplay/BGSMaterialType.cpp:256
namespace ns_BGSMaterialType_GetIsStairs {
struct BGSMaterialType_GetIsStairs_Data
{
    uint8_t unk00[0x7c];
    uint8_t flag : 1; // 0x7c
    uint8_t unkHigh : 7;
};

struct BGSMaterialType_GetIsStairs_Object;
BGSMaterialType_GetIsStairs_Data* BGSMaterialType_GetMaterialFromID(BGSMaterialType_GetIsStairs_Object* object);

// Reasoned: whether the object's data has the flag set (bit 0 at 0x7c).
struct BGSMaterialType_GetIsStairs_Object
{
    bool BGSMaterialType_GetIsStairs();
};

bool BGSMaterialType_GetIsStairs_Object::BGSMaterialType_GetIsStairs()
{
    BGSMaterialType_GetIsStairs_Data* data = BGSMaterialType_GetMaterialFromID(this);
    if (data)
        return data->flag;
    return false;
}
}   // namespace ns_BGSMaterialType_GetIsStairs

// @f4 0x1404b3660  shared/tesforms/gameplay/BGSMaterialType.cpp:265
namespace ns_BGSMaterialType_GetMaterialName {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
Object* BGSMaterialType_GetMaterialFromID(void*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

bool BGSMaterialType_GetMaterialName(void* auiMaterialCRC, void* arMaterialName)
{
    Object* result = (Object*)(BGSMaterialType_GetMaterialFromID(auiMaterialCRC, arMaterialName));
    void* value4;
    if (result != 0)
    {
        value4 = &result->m60;
    }
    else
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        value4 = BSFixedString_QEmptyString_empty;
    }
    BSFixedString_operator_assign(arMaterialName, value4);
    return (result != 0);
}
}   // namespace ns_BGSMaterialType_GetMaterialName

// @f4 0x1404b36f0  shared/tesforms/gameplay/BGSMaterialType.cpp:222
namespace ns_BGSMaterialType_CalcMaterialID {
class BGSMaterialType;
extern "C" void* BSFixedString_QString(void* self);
extern "C" void BSCRC32_GenerateCRC_char_ForceCaseMode(void* self, void* ptr, uint32_t flag, uint32_t zero);

extern "C" void BGSMaterialType_CalcMaterialID(BGSMaterialType* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* result = BSFixedString_QString(p + 0x60);
    if (result != nullptr) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(p + 0x68, result, BSCRC32::FORCE_CASE_LOWER, 0);
    } else {
        *reinterpret_cast<uint32_t*>(p + 0x68) = 0;
    }
}
}   // namespace ns_BGSMaterialType_CalcMaterialID

// @f4 0x1404b3730  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSMaterialType {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSMaterialType

// @f4 0x1404b3800  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSMaterialType {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSMaterialType(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSMaterialType

// @f4 0x1404b3870  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_BGSMaterialType {
// Empties a scatter table: calls the given function on the key and value of every used entry and unlinks it;
// when asked, also frees the entry array. The free count and index restart at the capacity.

typedef unsigned int uint32_t;

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* heap, int* state);                 // heap initialization
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);  // MemoryManager::Deallocate (src: CommonLibF4)

inline void FreeMemory(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
}

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char key[8];
        unsigned char value[8];
        Entry* next;
    };

    typedef void (*DestroyFunction)(void* key, void* value);

    void BSTScatterTableBase_KillTable_uint_BGSMaterialType(DestroyFunction destroy, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x10];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable_uint_BGSMaterialType(DestroyFunction aFunctor, bool abFreeMemory)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            FreeMemory(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BGSMaterialType

// @f4 0x1404b3930  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSMaterialType_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSMaterialType(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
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
bool BSTScatterTableKernel_SetAt_BGSMaterialType_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BGSMaterialType(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSMaterialType_NoOpPreviousValueFunctor

// @f4 0x1404b3aa0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSMaterialType_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSMaterialType_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BGSMaterialType(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSMaterialType_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSMaterialType_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_BGSMaterialType(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSMaterialType_BSTScatterTableKernel

// @f4 0x1404b3c30  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSMaterialType_102_ctor {
class BGSMaterialType;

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
ConcreteFormFactory<BGSMaterialType, 102>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(102, this);
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialType_102_ctor

// @f4 0x1404b3ce0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_BGSMaterialType {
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

void BSTScatterTableKernel_NoOpFunctor_uint_BGSMaterialType(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_BGSMaterialType(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_BGSMaterialType(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_uint_BGSMaterialType

// @f4 0x1404b3dd0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSMaterialType_102_dtor {
class BGSMaterialType;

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
ConcreteFormFactory<BGSMaterialType, 102>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(102);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialType_102_dtor

// @f4 0x1404b3e50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMaterialType_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<uint, BGSMaterialType*>: one slot of the hash table.
struct UintBGSMaterialTypeEntry {
    uint32_t key;
    void* value;
    UintBGSMaterialTypeEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSMaterialTypeEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSMaterialType_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSMaterialTypeEntry* UintBGSMaterialTypeEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSMaterialType_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMaterialType_BSTScatterTableDefaultKVStorage

// @f4 0x1404b3ea0
namespace ns_ConcreteFormFactory_BGSMaterialType_102_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMaterialType (form type 0x66).
struct BGSMaterialTypeFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSMaterialType_102_vftable; // ConcreteFormFactory<BGSMaterialType, 102> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSMaterialTypeFormFactory* factory);

// src: RTTI ConcreteFormFactory<BGSMaterialType,102> (scalar deleting destructor)
BGSMaterialTypeFormFactory* BGSMaterialTypeFormFactory_DeletingDestructor(BGSMaterialTypeFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSMaterialType_102_vftable;
    IFormFactory_UnregisterFormFactory(0x66);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialType_102_scalar_deleting_dtor

// @f4 0x1404b3f10
namespace ns_ConcreteObjectFormFactory_BGSMaterialType_102_75_6_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSMaterialType_102_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMaterialType; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMaterialType(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSMaterialType_102_vftable;
    IFormFactory_UnregisterFormFactory(102);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialType_102_75_6_scalar_deleting_dtor

// @f4 0x1404b3f80
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSMaterialType_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMaterialType_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSMaterialType_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1404b3fe0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSMaterialType_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<uint, BGSMaterialType*>: one slot of the hash table.
struct UintBGSMaterialTypeEntry {
    uint32_t key;
    void* value;
    UintBGSMaterialTypeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSMaterialType*>>
struct UintBGSMaterialTypeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSMaterialType_BSTScatterTableDefaultKVStorage(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSMaterialTypeEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSMaterialType_BSTScatterTableDefaultKVStorage(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(UintBGSMaterialTypeEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSMaterialType_BSTScatterTableDefaultKVStorage

// @f4 0x1404b4050  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSMaterialType_102_Create {
class MemoryManager;
class BGSMaterialType;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMaterialType* BGSMaterialType_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMaterialType, static_cast<ENUM_FORM_ID>(102)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMaterialType* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMaterialType* ConcreteFormFactory<BGSMaterialType, static_cast<ENUM_FORM_ID>(102)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x80;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSMaterialType_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialType_102_Create

// @f4 0x1404b40a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BGSMaterialType {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BGSMaterialType(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BGSMaterialType

// @f4 0x1404b4100  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSMaterialType_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSMaterialType_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSMaterialType_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSMaterialType_2

// @f4 0x1404b4160  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSMaterialType {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t m_next;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_uint_BGSMaterialType(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSMaterialType

// @f4 0x1404b41f0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSMaterialType_102_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMaterialType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMaterialTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x66);
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialType_102_GetFormID

// @f4 0x1404b4200  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSMaterialType_102_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSMaterialType_102_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSMaterialType_102_GetFormName

// @f4 0x1404b4210  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSMaterialType {
// BSTScatterTableEntry<uint, BGSMaterialType*>: one slot of the hash table.
struct UintBGSMaterialTypeEntry {
    uint32_t key;
    void* value;
    UintBGSMaterialTypeEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSMaterialType*: the counts of a hash table.
struct UintBGSMaterialTypeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSMaterialTypeEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSMaterialType(UintBGSMaterialTypeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSMaterialTypeEntry* UintBGSMaterialTypeEntryKernel::BSTScatterTableKernel_GetNewEntry_uint_BGSMaterialType(UintBGSMaterialTypeEntry* apTable)
{
    UintBGSMaterialTypeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSMaterialType

// @f4 0x1404b4270  shared/formcomponents/TESForm.h:235
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMaterialType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMaterialTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}

// @f4 0x1404b4280  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSMaterialType_102_75_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSMaterialType_102_75_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialType_102_75_6_GetObjectName

// @f4 0x1404b4290  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSMaterialType_102_75_6_GetObjectType {
class BGSMaterialType;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSMaterialType, 102, 75, 6> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSMaterialType, 102, 75, 6>::GetObjectType() const
{
    return OBJECT_MATERIALTYPE;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialType_102_75_6_GetObjectType

// @f4 0x1404b42a0  bscore/BSTScatterTable.h:217
// 0x18-stride element.
struct Elem150 {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

// Table descriptor: capacity-1 mask source at +4.
struct Cap150 {
    char pad1[4];           // Q4 debt (0x00-0x03)
    uint32_t f04;           // +0x04 capacity
};

void* BSTScatterTableKernel_HashToEntry_BGSMaterialType(Cap150* self, void* table, uint32_t key)
{
    Elem150* t = (Elem150*)table;
    return &t[(self->f04 - 1) & key];
}

// @f4 0x1404b42c0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSMaterialType_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1404b42e0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSMaterialType_BSTScatterTableHeapAllocator(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1404b42f0  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_uint_BGSMaterialType(ArrayObject* obj, void** data)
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

// @f4 0x1404b4310  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_uint_BGSMaterialType()
{
}

// @f4 0x1404b4320  shared/tesforms/gameplay/BGSMaterialType.h:65
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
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
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
};
unsigned int BGSMaterialType_QIsStairs(const Record* record)
{
    return record->unk7c & 0x1u;
}

// @f4 0x1404b4330  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSMaterialType_QKey(void* self) { return self; }

// @f4 0x1404b4340  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_uint_BGSMaterialType(void* self) { return self; }

// @f4 0x1404b4350  shared/tesforms/gameplay/BGSMaterialType.h:63
struct BGSMaterialType {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t BreakableFXModel_cModel;
    uint64_t BreakableFXModel_pTexturesA;
    uint64_t BreakableFXModel_pMaterialsA;
    uint64_t BreakableFXModel_pAddonsA;
    uint64_t unk48;
    uint64_t pParentType;
    uint64_t pHavokImpactDataSet;
    uint64_t MaterialName;
    uint32_t uiMaterialID;
    uint8_t unk6C;
    void* QMaterialColor();
};

void* BGSMaterialType::QMaterialColor() {
    return &unk6C;
}

// @f4 0x1404b4360  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_uint_BGSMaterialType[];

void* BSTScatterTableKernel_QTerminatorAddr_uint_BGSMaterialType()
{
    return BSTScatterTableKernel_deadbeef_uint_BGSMaterialType;
}

// @f4 0x1404b4370  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSMaterialType_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSMaterialType_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSMaterialType_QValue

// @f4 0x1404b4380  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_uint_BGSMaterialType {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_uint_BGSMaterialType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_BGSMaterialType

// @f4 0x1404b4390  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_BGSMaterialType {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BGSMaterialType_BSTScatterTableHeapAllocator(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_uint_BGSMaterialType();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_uint_BGSMaterialType() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSMaterialType_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BGSMaterialType

// @f4 0x1404b44a0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSMaterialType {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSMaterialType(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BGSMaterialType(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSMaterialType(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSMaterialType

// @f4 0x1404b44f0  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSMaterialType(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSMaterialType(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSMaterialType(self, a, b, c, scratch);
}

// @f4 0x1404b4510  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSMaterialType {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSMaterialType(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BGSMaterialType(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSMaterialType(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSMaterialType

// @f4 0x1404b4570  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSMaterialType_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSMaterialType(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSMaterialType_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BGSMaterialType(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSMaterialType_BSTScatterTableHeapAllocator

// @f4 0x1404b46c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSMaterialType_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSMaterialType_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BGSMaterialType(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSMaterialType_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSMaterialType_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BGSMaterialType(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSMaterialType_BSTScatterTableHeapAllocator

// @f4 0x1429cfe80  shared/tesforms/gameplay/BGSMaterialType.cpp:25
namespace ns_init_BGSMaterialType_MaterialIDMap {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BGSMaterialType_MaterialIDMap();

void init_BGSMaterialType_MaterialIDMap()
{
    atexit_atonexit(atexit_BGSMaterialType_MaterialIDMap);
}
}   // namespace ns_init_BGSMaterialType_MaterialIDMap

// @f4 0x1429cfe90  shared/tesforms/gameplay/BGSMaterialType.cpp:21
namespace ns_init_sMaterialTypeFactory {
extern void* sMaterialTypeFactory;
extern void* ConcreteObjectFormFactory_BGSMaterialType_102_75_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sMaterialTypeFactory();
int atexit_atonexit(void (*apFunc)());

void init_sMaterialTypeFactory()
{
	IFormFactory_RegisterFormFactory(0x66, &sMaterialTypeFactory);
	sMaterialTypeFactory = ConcreteObjectFormFactory_BGSMaterialType_102_75_6_vftable;
	atexit_atonexit(atexit_sMaterialTypeFactory);
}
}   // namespace ns_init_sMaterialTypeFactory

// @f4 0x142b6bb70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSMaterialType_MaterialIDMap_at_8;
void BSTScatterTableBase_dtor_uint_BGSMaterialType(void *object);

void atexit_BGSMaterialType_MaterialIDMap() { BSTScatterTableBase_dtor_uint_BGSMaterialType(&BGSMaterialType_MaterialIDMap_at_8); }
