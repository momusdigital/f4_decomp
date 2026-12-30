// Functions of shared/tesforms/character/BGSMovementType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ChainTarget.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/ScatterTable.h"
#include "shared/ScrapBuffer.h"
#include "TESForm.h"
#include "BSTSingletonImplicit.h"

// @f4 0x14056c7c0  shared/tesforms/character/BGSMovementType.cpp:48
namespace ns_BGSMovementType_ctor {
// src: PC_PDB_2019 0x14056c7c0
// BGSMovementType::BGSMovementType (Shared/TESForms/Character/BGSMovementType.cpp): an empty movement type, every
// speed zero and a flight angle gain of 0.1.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    TESForm();
    virtual ~TESForm();

    char unk08[0x1a - 0x08];
    unsigned char formType;   // 1a
    char unk1b[0x20 - 0x1b];
};

namespace Movement
{
    // src: PC_PDB_2019 (Movement::MaxSpeeds, reduced to its 28 speed values)
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 28; ++i) {
                speeds[i] = 0.0f;
            }
        }

        float speeds[28];
    };

    // src: PC_PDB_2019 (Movement::TypeData)
    struct TypeData
    {
        TypeData() : floatHeight(0.0f), flightAngleGain(0.1f) {}

        BSFixedString typeName;   // 00
        MaxSpeeds defaultData;    // 08
        float floatHeight;        // 78
        float flightAngleGain;    // 7c
    };
}

class BGSMovementType : public TESForm
{
public:
    BGSMovementType();
    virtual ~BGSMovementType();

    Movement::TypeData MovementTypeData;   // 20
};

BGSMovementType::BGSMovementType()
{
    formType = 0x83;   // FormType::MOVT
}
}   // namespace ns_BGSMovementType_ctor

// @f4 0x14056c8b0  shared/tesforms/character/BGSMovementType.cpp:63
namespace ns_BGSMovementType_InitializeData {
struct AliasName;

struct Object2
{
    void* unk00;
};

struct BGSMovementType
{
    uint8_t unk00[0x20];
    void* unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    float matrix[3][4];
    uint32_t unk98;
    uint32_t unk9c;
};

extern float fDefaultPitchSpeedC;
extern float fDefaultRollSpeedC;
extern float fDefaultYawSpeedC;
AliasName* BSFixedString_ctor_char(AliasName*,const char*);
void BSFixedString_dtor(void* string);
void BSFixedString_operator_assign_2(void* destination, void* string);

void BGSMovementType_InitializeData(BGSMovementType* __restrict object)
{
    Object2 temp;
    void* str = BSFixedString_ctor_char((AliasName*)&temp, 0);
    BSFixedString_operator_assign_2(&object->unk20, str);
    BSFixedString_dtor(&temp);

    object->unk2c = 0x42c80000;
    object->unk28 = 0;
    object->unk30 = 0x43c80000;
    object->unk34 = 0x442f0000;
    object->unk38 = 0;

    uint32_t count = 4;

    object->unk3c = 0x42c80000;
    object->unk40 = 0x43c80000;
    object->unk44 = 0x442f0000;
    object->unk48 = 0;

    object->unk4c = 0x42c80000;
    object->unk50 = 0x43c80000;
    object->unk54 = 0x442f0000;
    object->unk58 = 0;

    object->unk5c = 0x42c80000;
    object->unk60 = 0x43c80000;
    object->unk64 = 0x442f0000;

    for (uint32_t i = 0; i < count; ++i) {
        object->matrix[0][i] = fDefaultPitchSpeedC;
        object->matrix[1][i] = fDefaultRollSpeedC;
        object->matrix[2][i] = fDefaultYawSpeedC;
    }

    object->unk98 = 0;
    object->unk9c = 0x3dcccccd;
}
}   // namespace ns_BGSMovementType_InitializeData

// @f4 0x14056c9a0  shared/tesforms/character/BGSMovementType.cpp:89
namespace ns_BGSMovementType_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_SPED = 0x44455053,
    CHUNK_JNAM = 0x4D414E4A,
    CHUNK_LNAM = 0x4D414E4C,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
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
    uint32_t QLength() const;

    const char* m_data;
};

namespace Movement
{
    // src: symbol map (Movement::MaxSpeeds)
    struct MaxSpeeds
    {
        uint8_t pad00[0x70];
    };
}

// src: RTTI (BGSMovementType)
class BGSMovementType : public TESForm
{
public:
    virtual bool Load(TESFile* file);
    static void LoadMaxSpeeds(TESFile* file, Movement::MaxSpeeds& speeds);

    BSFixedString m_typeName;           // 20
    Movement::MaxSpeeds m_maxSpeeds;    // 28
    float m_floatHeight;                // 98
    float m_flightAngleGain;            // 9c
};

// src: symbol map (BGSMovementType::Load)
bool BGSMovementType::Load(TESFile* apFile)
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
        case CHUNK_MNAM: {
            char buffer[0x104];
            apFile->GetChunkData(buffer, sizeof(buffer));
            BSFixedString name;
            m_typeName.BSFixedString_operator_assign_2(*name.BSFixedString_ctor_char(buffer));
            name.BSFixedString_dtor();
            m_typeName.QLength();
            break;
        }
        case CHUNK_SPED:
            LoadMaxSpeeds(apFile, m_maxSpeeds);
            break;
        case CHUNK_JNAM:
            apFile->GetChunkData(&m_floatHeight, sizeof(m_floatHeight));
            break;
        case CHUNK_LNAM:
            apFile->GetChunkData(&m_flightAngleGain, sizeof(m_flightAngleGain));
            break;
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
}   // namespace ns_BGSMovementType_Load

// @f4 0x14056cc20  shared/tesforms/character/BGSMovementType.cpp:144
namespace ns_BGSMovementType_InitItemImpl {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019 (copy constructor as a placeholder)
class BSFixedString
{
public:
    void BSFixedString_ctor_2(const BSFixedString& arOther);   // BSFixedString::BSFixedString(const BSFixedString&)

    bool operator==(const BSFixedString& arOther) const { return m_data == arOther.m_data; }

    const char* m_data;         // 00
};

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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.m_data, 0);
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
            entry->key.BSFixedString_ctor_2(arKey);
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
            free->key.BSFixedString_ctor_2(arKey);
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
            entry->key.BSFixedString_ctor_2(arKey);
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
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

class BGSMovementType;

typedef BSTScatterTableTraits<BSFixedString, BGSMovementType*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSMovementType*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    MovementTypeTraits;

extern BSTScatterTable<MovementTypeTraits> BGSMovementType_MovementTypeMap_at_8;    // the type name -> movement type map

namespace Movement
{
    // src: PC_PDB_2019
    struct TypeData
    {
        BSFixedString sTypeName;            // 00
        uint8_t pad08[0x80 - 0x08];
    };
}

// src: PC_PDB_2019
class BGSMovementType : public TESForm
{
public:
    virtual void InitItemImpl();

    Movement::TypeData MovementTypeData;    // 20
};

// src: PC_PDB_2019 0x14056cc20
void BGSMovementType::InitItemImpl()
{
    FormTypeScope scope(0x62);
    if (!IsInitialized()) {
        BGSMovementType_MovementTypeMap_at_8.SetAt(MovementTypeData.sTypeName, this);
        SetInitialized(true);
    }
    scope.Restore();
}
}   // namespace ns_BGSMovementType_InitItemImpl

// @f4 0x14056cd20  shared/tesforms/character/BGSMovementType.cpp:189
namespace ns_BGSMovementType_LoadMaxSpeeds {
// src: PC_PDB_2019 0x14056cd20

// The file object as far as this loader touches it: the stored format version
// of the record being read sits at offset 0x2B0.
struct TESFile {
    unsigned char m_reserved[0x2B0];
    unsigned short usRecordVersion;

    bool GetChunkData(void* apData, unsigned int auiSize);
};

namespace Movement {

// The seven speed entries of a movement type, four floats each, 112 bytes in total.
struct MaxSpeeds {
    float Speeds[7][4];
};

}

class BGSMovementType {
public:
    static void LoadMaxSpeeds(TESFile* apFile, Movement::MaxSpeeds& arSpeeds);
};

// src: PC_PDB_2019 0x14056cd20
void BGSMovementType::LoadMaxSpeeds(TESFile* apFile, Movement::MaxSpeeds& arSpeeds)
{
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j)
            arSpeeds.Speeds[i][j] *= 0.0f;
    }

    if (!apFile)
        return;

    const unsigned short usVersion = apFile->usRecordVersion;

    if (usVersion < 104) {
        float oldSpeeds[17];
        for (int k = 0; k < 17; ++k)
            oldSpeeds[k] = 0.0f;

        if (usVersion <= 27) {
            apFile->GetChunkData(oldSpeeds, 40);
            oldSpeeds[12] = oldSpeeds[8];
            oldSpeeds[13] = oldSpeeds[9];
            oldSpeeds[10] = oldSpeeds[8];
            oldSpeeds[11] = oldSpeeds[9];
        } else if (usVersion < 60) {
            apFile->GetChunkData(oldSpeeds, 44);
            oldSpeeds[12] = oldSpeeds[8];
            oldSpeeds[13] = oldSpeeds[9];
            oldSpeeds[10] = oldSpeeds[8];
            oldSpeeds[11] = oldSpeeds[9];
        } else {
            apFile->GetChunkData(oldSpeeds, 68);
        }

        arSpeeds.Speeds[0][1] = oldSpeeds[0];
        arSpeeds.Speeds[0][2] = oldSpeeds[1];
        arSpeeds.Speeds[1][1] = oldSpeeds[2];
        arSpeeds.Speeds[2][2] = oldSpeeds[5];
        arSpeeds.Speeds[2][1] = oldSpeeds[4];
        arSpeeds.Speeds[1][2] = oldSpeeds[3];
        arSpeeds.Speeds[5][1] = oldSpeeds[10];
        arSpeeds.Speeds[5][2] = oldSpeeds[11];
        arSpeeds.Speeds[5][0] = oldSpeeds[10];
        arSpeeds.Speeds[5][3] = oldSpeeds[11];
        arSpeeds.Speeds[6][2] = oldSpeeds[13];
        arSpeeds.Speeds[6][3] = oldSpeeds[13];
        arSpeeds.Speeds[3][1] = oldSpeeds[6];
        arSpeeds.Speeds[3][2] = oldSpeeds[7];
        arSpeeds.Speeds[4][1] = oldSpeeds[8];
        arSpeeds.Speeds[4][2] = oldSpeeds[9];
        arSpeeds.Speeds[4][0] = oldSpeeds[8];
        arSpeeds.Speeds[4][3] = oldSpeeds[9];
        arSpeeds.Speeds[6][1] = oldSpeeds[12];
        arSpeeds.Speeds[6][0] = oldSpeeds[12];
        arSpeeds.Speeds[2][3] = oldSpeeds[5] * 1.75f;
    } else {
        apFile->GetChunkData(&arSpeeds, sizeof(arSpeeds));
    }
}
}   // namespace ns_BGSMovementType_LoadMaxSpeeds

// @f4 0x14056cf30  shared/tesforms/character/BGSMovementType.cpp:260
namespace ns_BGSMovementType_GetMovementTypeFromID {
// addr: 0x14056cf30
// src: public symbol PC_PDB_2019 0x14056cf30
// BGSMovementType::GetMovementTypeFromID(aTypeName)

// BSCRC32::GenerateCRC
extern void BSCRC32_GenerateCRC_uint64(uint32_t& crc, unsigned __int64 data, uint32_t seed);

// The type name is an interned string, held and compared as a single pointer.
typedef const void* TypeName;

class LocalBGSMovementType;

struct Entry
{
    TypeName key;             // 0x00
    LocalBGSMovementType* value;   // 0x08
    Entry* next;              // 0x10
};

extern Entry* BGSMovementType_MovementTypeMap_pTable;  // entries
extern uint32_t BGSMovementType_MovementTypeMap_uiSize;          // capacity
extern Entry* BGSMovementType_MovementTypeMap_pTerminator;  // end-of-chain sentinel

class LocalBGSMovementType
{
public:
    static LocalBGSMovementType* BGSMovementType_GetMovementTypeFromID(const TypeName& aTypeName);

    bool IsDeleted() const { return (flags >> 5) & 1; }

    static Entry* Find(uint32_t hash, const TypeName& key)
    {
        Entry* result = 0;
        if (BGSMovementType_MovementTypeMap_pTable)
        {
            Entry* entry = &BGSMovementType_MovementTypeMap_pTable[hash & (BGSMovementType_MovementTypeMap_uiSize - 1)];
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
                } while (entry && entry != BGSMovementType_MovementTypeMap_pTerminator);
            }
        }
        return result;
    }

    char pad00[0x10];
    uint32_t flags;                     // 0x10
};

LocalBGSMovementType* LocalBGSMovementType::BGSMovementType_GetMovementTypeFromID(const TypeName& aTypeName)
{
    LocalBGSMovementType* result = 0;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)aTypeName, 0);
    Entry* found = Find(hash, aTypeName);
    if (found)
    {
        result = found->value;
        if (result && result->IsDeleted())
            return 0;
    }
    return result;
}
}   // namespace ns_BGSMovementType_GetMovementTypeFromID

// @f4 0x14056cfe0  shared/tesforms/character/BGSMovementType.cpp:272
class BGSMovementType;

class BGSDefaultObjectManager {
public:
    TESForm* defaultObjects[225];
};


class BGSMovementType {
public:
    enum BaseMoveType {
        kWalk = 0,
        kRun = 1,
        kSneak = 2,
        kSprint = 3
    };

    static BGSMovementType* GetDefaultMovementType(BaseMoveType aeType);
};

// src: PC_PDB_2019 0x14056cfe0
BGSMovementType* BGSMovementType::GetDefaultMovementType(BaseMoveType aeType) {
    BGSMovementType* result = nullptr;
    switch (aeType) {
    case kWalk:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[221];
        break;
    case kRun:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[222];
        break;
    case kSneak:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[223];
        break;
    case kSprint:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[224];
        break;
    }
    return result;
}

// @f4 0x14056d040  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSMovementType {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry
{
    BSFixedString key;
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

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const BSFixedString* arKey)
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
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSMovementType

// @f4 0x14056d140  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSMovementType {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool BSTScatterTableKernel_GetAt_BGSMovementType(HashTable* table, HashNode* apTable, uint32_t auiHashValue, uint64_t* aKey, uint64_t* aValue)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & auiHashValue;
        HashNode* node = &apTable[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *aKey;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSMovementType

// @f4 0x14056d1b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSMovementType {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BGSMovementType(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSMovementType

// @f4 0x14056d270  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSMovementType_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BGSMovementType(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSMovementType(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_BGSMovementType_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_BGSMovementType_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSMovementType(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BGSMovementType(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BGSMovementType(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BGSMovementType_NoOpPreviousValueFunctor

// @f4 0x14056d3e0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMovementType_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSMovementType(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSMovementType_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMovementType_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSMovementType_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSMovementType(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMovementType_BSTScatterTableKernel

// @f4 0x14056d510  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BGSMovementType_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_BGSMovementType_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BGSMovementType_ctor

// @f4 0x14056d540  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BGSMovementType {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct BSTScatterTableEntry_ctor_BGSMovementType
{
	BSFixedString kName;
	void* pB;
	void* pA;
	BSTScatterTableEntry_ctor_BGSMovementType(void* apA, const BSFixedString& aName, void* const& apB);
};

BSTScatterTableEntry_ctor_BGSMovementType::BSTScatterTableEntry_ctor_BGSMovementType(void* apNext, const BSFixedString& aKey, void* const& aValue) :
	kName(aKey),
	pB(aValue),
	pA(apNext)
{
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSMovementType

// @f4 0x14056d5b0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSMovementType_131_ctor {
class BGSMovementType;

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
ConcreteFormFactory<BGSMovementType, 131>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(131, this);
}
}   // namespace ns_ConcreteFormFactory_BGSMovementType_131_ctor

// @f4 0x14056d630  bspathfinding/MovementDefines.h:265
uint64_t BSFixedString_ctor();

uint64_t Movement_TypeData_ctor(uint64_t self)
{
    BSFixedString_ctor();
    __stosd(reinterpret_cast<unsigned long*>(self + 0x8), static_cast<unsigned long>(0), static_cast<uint64_t>(0x1c));
    *reinterpret_cast<uint32_t*>(self + 0x78) = 0;
    *reinterpret_cast<uint32_t*>(self + 0x7c) = 0x3dcccccd;
    return self;
}

// @f4 0x14056d6b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSMovementType {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BGSMovementType(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BGSMovementType(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSMovementType(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSMovementType

// @f4 0x14056d7c0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSMovementType_131_dtor {
class BGSMovementType;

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
ConcreteFormFactory<BGSMovementType, 131>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(131);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSMovementType_131_dtor

// @f4 0x14056d850
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMovementType {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSMovementType(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMovementType

// @f4 0x14056d8b0
namespace ns_ConcreteFormFactory_BGSMovementType_131_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void IFormFactory_dtor(void* factory);
void IFormFactory_UnregisterFormFactory(uint8_t formType);

class BGSMovementType;

template<class Form, uint32_t FormType>
struct ConcreteFormFactory
{
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }

    virtual Form* Create();
};

struct MovementTypeFactory : ConcreteFormFactory<BGSMovementType, 0x83>
{
    MovementTypeFactory* ConcreteFormFactory_BGSMovementType_131_scalar_deleting_dtor(uint32_t flags);
};

MovementTypeFactory* MovementTypeFactory::ConcreteFormFactory_BGSMovementType_131_scalar_deleting_dtor(uint32_t flags)
{
    this->ConcreteFormFactory::~ConcreteFormFactory();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ConcreteFormFactory_BGSMovementType_131_scalar_deleting_dtor

// @f4 0x14056d920
namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSMovementType (form type 0x83).
struct BGSMovementTypeFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSMovementType_131_vftable; // ConcreteFormFactory<BGSMovementType, 131> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSMovementTypeFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSMovementType, 131, 91, 5> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSMovementTypeFormFactory* ConcreteObjectFormFactory_BGSMovementType_ScalarDeletingDestructor(BGSMovementTypeFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSMovementType_131_vftable;
    IFormFactory_UnregisterFormFactory(0x83);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_scalar_deleting_dtor

// @f4 0x14056d990
namespace ns_BGSMovementType_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSMovementType_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMovementType_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSMovementType_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSMovementType_scalar_deleting_dtor

// @f4 0x14056d9f0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSMovementType {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSMovementType(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSMovementType

// @f4 0x14056da40  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSMovementType {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BGSMovementType(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSMovementType

// @f4 0x14056da90  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSMovementType_131_Create {
class MemoryManager;
class BGSMovementType;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMovementType* BGSMovementType_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMovementType, static_cast<ENUM_FORM_ID>(131)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMovementType* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMovementType* ConcreteFormFactory<BGSMovementType, static_cast<ENUM_FORM_ID>(131)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0xa0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSMovementType_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSMovementType_131_Create

// @f4 0x14056dae0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSMovementType {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSMovementType(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSMovementType

// @f4 0x14056db40  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSMovementType_2 {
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
ScatterEntry24* BSTScatterTableKernel_GetAt_BGSMovementType_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSMovementType_2

// @f4 0x14056dba0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSMovementType {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BGSMovementType(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSMovementType

// @f4 0x14056dc40  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSMovementType_131_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSMovementType;

const ENUM_FORM_ID kMOVT = static_cast<ENUM_FORM_ID>(0x83);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSMovementType, kMOVT>*)
{
    return kMOVT;
}
}   // namespace ns_ConcreteFormFactory_BGSMovementType_131_GetFormID

// @f4 0x14056dc50  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSMovementType_131_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSMovementType_131_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSMovementType_131_GetFormName

// @f4 0x14056dc60  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSMovementType {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BGSMovementType(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSMovementType

// @f4 0x14056dcc0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSMovementType;

const OBJECT_CATEGORY_TYPE kBGSMovementTypeObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSMovementType, static_cast<ENUM_FORM_ID>(0x83),
    static_cast<OBJECT_TYPE>(91), kBGSMovementTypeObjectCategory> BGSMovementTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSMovementTypeObjectFactory*)
{
    return kBGSMovementTypeObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_GetObjectCategory

// @f4 0x14056dcd0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSMovementType_131_91_5_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_GetObjectName

// @f4 0x14056dce0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSMovementType;

const OBJECT_TYPE kBGSMovementTypeObjectType = static_cast<OBJECT_TYPE>(91);
typedef ConcreteObjectFormFactory<
    BGSMovementType, static_cast<ENUM_FORM_ID>(0x83),
    kBGSMovementTypeObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSMovementTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSMovementTypeObjectFactory*)
{
    return kBGSMovementTypeObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSMovementType_131_91_5_GetObjectType

// @f4 0x14056dcf0  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BGSMovementType {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_BGSMovementType(char* apThis, Entry18* apTable, unsigned int auiHashValue)
{
	return &apTable[auiHashValue & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSMovementType

// @f4 0x14056dd10  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BGSMovementType_2 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_BGSMovementType_2(char* apThis, Entry18* apTable, unsigned int auiHashValue)
{
	return &apTable[auiHashValue & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSMovementType_2

// @f4 0x14056dd30  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSMovementType(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x14056dd40  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BGSMovementType(ArrayObject* obj, void** data)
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

// @f4 0x14056dd60  bspathfinding/MovementDefines.h:119
struct WeightTable {
    float weights[7][4];
};

// src: reasoned name (scales a 7x4 weight table by a non-negative factor)
void ScaleWeightTable(WeightTable* table, float scale)
{
    if (scale >= 0.0f) {
        for (int i = 0; i < 7; ++i)
            for (int j = 0; j < 4; ++j)
                table->weights[i][j] *= scale;
    }
}

// @f4 0x14056ddc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSMovementType {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSMovementType()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSMovementType

// @f4 0x14056ddd0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BSFixedString_BGSMovementType_QKey(void* self) { return self; }

// @f4 0x14056dde0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSMovementType(void* self) { return self; }

// @f4 0x14056ddf0  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BGSMovementType;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143713cf8.
void* BSTScatterTableKernel_QTerminatorAddr_BGSMovementType()
{
    return &BSTScatterTableKernel_deadbeef_BGSMovementType;
}

// @f4 0x14056de00  shared/tesforms/character/BGSMovementType.h:62
namespace ns_BGSMovementType_QTypeName {
struct BGSMovementType {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
    void* QTypeName();
};

void* BGSMovementType::QTypeName() {
    return &unk20;
}
}   // namespace ns_BGSMovementType_QTypeName

// @f4 0x14056de10  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BGSMovementType_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_BGSMovementType_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BGSMovementType_QValue

// @f4 0x14056de20  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSMovementType {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSMovementType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSMovementType

// @f4 0x14056de30  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSMovementType {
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
struct WorldCellTertiaryMapTag;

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
typedef BSTScatterTable<uint64_t, uint64_t, WorldCellTertiaryMapTag> WorldCellTertiaryScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSFixedString_BGSMovementType_BSTScatterTableHeapAllocator(
    WorldCellTertiaryScatterTable* table,
    WorldCellTertiaryScatterTable::Entry* entries,
    uint32_t hash,
    WorldCellTertiaryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, WorldCellTertiaryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, WorldCellTertiaryMapTag>::Grow() {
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
                BSTScatterTableKernel_SetAt_BSFixedString_BGSMovementType_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSMovementType

// @f4 0x14056df40  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BGSMovementType {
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
void BSTScatterTableKernel_ConditionalRemoveAt_BGSMovementType(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSMovementType(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSMovementType(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSMovementType

// @f4 0x14056df90  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSMovementType {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSMovementType(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_BGSMovementType(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_BGSMovementType(Entry* apTable, uint32_t auiHashValue, const uint32_t& aKey)
{
    Pair functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSMovementType(apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSMovementType

// @f4 0x14056dfb0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSMovementType {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_BGSMovementType(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** aKey)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSMovementType(table, table->buckets, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSMovementType

// @f4 0x14056e010  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSMovementType(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFixedString_BGSMovementType_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSMovementType(table, entries);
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

// @f4 0x14056e160  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMovementType_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BGSMovementType_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSMovementType(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMovementType_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BGSMovementType_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSMovementType(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSMovementType_BSTScatterTableHeapAllocator

// @f4 0x1429d3cf0  shared/tesforms/character/BGSMovementType.cpp:44
namespace ns_init_BGSMovementType_MovementTypeMap {
void atexit_BGSMovementType_MovementTypeMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BGSMovementType_MovementTypeMap()
{
    atexit_atonexit(atexit_BGSMovementType_MovementTypeMap);
}
}   // namespace ns_init_BGSMovementType_MovementTypeMap

// @f4 0x1429d3d00  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSMovementType {
extern float DEG_1_BGSMovementType;
extern float real_41700000;
extern float DEG_15_BGSMovementType;

void init_DEG_15_BGSMovementType()
{
	DEG_15_BGSMovementType = real_41700000 * DEG_1_BGSMovementType;
}
}   // namespace ns_init_DEG_15_BGSMovementType

// @f4 0x1429d3d20  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSMovementType {
extern float DEG_TO_RAD_BGSMovementType;
extern float DEG_1_BGSMovementType;

void init_DEG_1_BGSMovementType()
{
    DEG_1_BGSMovementType = DEG_TO_RAD_BGSMovementType;
}
}   // namespace ns_init_DEG_1_BGSMovementType

// @f4 0x1429d3d40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSMovementType {
extern float DEG_15_BGSMovementType;
extern float fMaxAngleToConsiderForwardC_BGSMovementType;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSMovementType()
{
    fMaxAngleToConsiderForwardC_BGSMovementType = DEG_15_BGSMovementType;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSMovementType

// @f4 0x1429d3d60  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSMovementType {
extern float DEG_1_BGSMovementType;
extern float fSmallAngleS_BGSMovementType;

void init_Movement_Constants_fSmallAngleS_BGSMovementType()
{
    fSmallAngleS_BGSMovementType = DEG_1_BGSMovementType;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSMovementType

// @f4 0x1429d3d80  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSMovementType {
extern float DEG_1_BGSMovementType;
extern float fSmallAngleSpeedS_BGSMovementType;

void init_Movement_Constants_fSmallAngleSpeedS_BGSMovementType()
{
    fSmallAngleSpeedS_BGSMovementType = DEG_1_BGSMovementType;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSMovementType

// @f4 0x1429d3da0  shared/tesforms/character/BGSMovementType.cpp:40
namespace ns_init_sMovementTypeFactory {
extern void* sMovementTypeFactory;
extern void* ConcreteObjectFormFactory_BGSMovementType_131_91_5_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sMovementTypeFactory();
int atexit_atonexit(void (*apFunc)());

void init_sMovementTypeFactory()
{
	IFormFactory_RegisterFormFactory(0x83, &sMovementTypeFactory);
	sMovementTypeFactory = ConcreteObjectFormFactory_BGSMovementType_131_91_5_vftable;
	atexit_atonexit(atexit_sMovementTypeFactory);
}
}   // namespace ns_init_sMovementTypeFactory

// @f4 0x142b6d470
namespace ns_atexit_BGSMovementType_MovementTypeMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSMovementType_MovementTypeMap_at_8;
void BSTScatterTableBase_dtor_BGSMovementType(void *object);

void atexit_BGSMovementType_MovementTypeMap() { BSTScatterTableBase_dtor_BGSMovementType(&BGSMovementType_MovementTypeMap_at_8); }
}   // namespace ns_atexit_BGSMovementType_MovementTypeMap
