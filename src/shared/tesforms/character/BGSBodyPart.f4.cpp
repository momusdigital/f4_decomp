// Functions of shared/tesforms/character/BGSBodyPart in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <string.h>
#include "shared/SaveSource.h"
#include "TESForm.h"
#include "shared/BGSLocalizedString.h"
#include "shared/Point3.h"
#include "types/BGSMaterialType.h"
#include "types/BGSDebris.h"
#include "types/BGSImpactDataSet.h"
#include "types/TESModel.h"

// @f4 0x14055c0d0  shared/tesforms/character/BGSBodyPart.cpp:175
namespace ns_BGSBodyPart_ctor {
// A string kept once in the global string table.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    void* pData;
};
// A model file name with its texture data.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESModel : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESModel();
    char unk08[0x28];
};
// The values of one body part.  src: PC_PDB_2019 (class name); layout src: reasoned
class PART_DATA {
public:
    PART_DATA()
    {
        memset(this, 0, sizeof(*this));
        Initialize();
    }
    // src: PC_PDB_2019 (bound name)
    void Initialize();
    char unk00[0xa8];
};

class BGSArtObject;
class BGSTextureSet;
// src: PC_PDB_2019 (namespace name)
namespace BGSBodyPartDefs {
    // The animation variables of a hit reaction.  src: PC_PDB_2019 (struct name); layout src: reasoned (five strings)
    struct HitReactionData {
        BSFixedString unk00;
        BSFixedString unk08;
        BSFixedString unk10;
        BSFixedString unk18;
        BSFixedString unk20;
    };
}

// One part of a body: its names, model and gore data.  src: PC_PDB_2019 (class name, field names)
class BGSBodyPart {
public:
    // src: PC_PDB_2019 (bound name)
    BGSBodyPart();
    BSFixedString NodeName;
    BSFixedString TargetName;
    BSFixedString HitReactionVariablePrefix;
    BGSBodyPartDefs::HitReactionData RuntimeHitReactionData;
    BGSLocalizedString PartName;
    BSFixedString GoreObjectName;
    TESModel ExplosionSpecialDebris;
    PART_DATA Data;
    BGSArtObject* pDismemberBlood;
    BGSMaterialType* pBloodImpactMaterial;
    BGSMaterialType* pOnCrippleBloodImpactMaterial;
    BGSTextureSet* pMeatCapTextureSet;
    BGSTextureSet* pMeatCollarTextureSet;
};

BGSBodyPart::BGSBodyPart()
{
    TESModel* pModel = &ExplosionSpecialDebris;
    pModel->InitializeDataComponent();
    pBloodImpactMaterial = 0;
    pOnCrippleBloodImpactMaterial = 0;
    pDismemberBlood = 0;
    pMeatCapTextureSet = 0;
    pMeatCollarTextureSet = 0;
}
}   // namespace ns_BGSBodyPart_ctor

// @f4 0x14055c2d0  shared/tesforms/character/BGSBodyPart.cpp:482
namespace ns_BGSBodyPart_Load {
// Loads one body part (name, node names, part data, model, gore names) from
// the plugin file; old files use an older data layout that is converted.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t chunkSize;          // +0x2b8
};

struct AutoScrapBuffer
{
    char* data;
};

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

extern Point3 NiPoint3_ZERO;

class BGSExplosion;
struct OLD_PART_DATA
{
    OLD_PART_DATA()
        : damageMult(1.0f), unk08(0), unk10(0), scale18(1.0f), unk20(0), unk28(0), scale30(1.0f),
          translate(NiPoint3_ZERO), rotate(NiPoint3_ZERO), unk50(0), unk58(0), scale60(1.0f),
          flags(0), partType(0xff), healthPercent(5), actorValue(0xff), toHitChance(100),
          unk69(0), unk6a(0), unk6b(0), unk6c(0), unk6d(0), unk6e(0)
    {
    }

    float   damageMult;          // +0x00
    BGSDebris*   unk08;
    BGSExplosion*   unk10;
    float   scale18;
    BGSDebris*   unk20;
    BGSExplosion*   unk28;
    float   scale30;             // +0x30
    Point3  translate;           // +0x34
    Point3  rotate;              // +0x40
    BGSImpactDataSet*   unk50;
    BGSImpactDataSet*   unk58;
    float   scale60;             // +0x60
    uint8_t flags;               // +0x64
    uint8_t partType;
    uint8_t healthPercent;
    uint8_t actorValue;
    uint8_t toHitChance;         // +0x68
    uint8_t unk69;
    uint8_t unk6a;
    uint8_t unk6b;
    uint8_t unk6c;
    uint8_t unk6d;
    uint8_t unk6e;
};


int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESFile_GetChunkData_char(TESFile* file, char* buffer);
void    BGSLocalizedString_LoadChunk(void* list, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, size_t size, size_t align);
void    MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
void    BSFixedString_operator_assign_2(BSFixedString* dst, const BSFixedString& src);
const char* BSFixedString_QString(BSFixedString* text);
int     BSFixedString_QLength(BSFixedString* text);
void    TESFile_GetChunkDataStructStream_OLD_PART_DATA(TESFile* file, OLD_PART_DATA* data);
void    OLD_PART_DATA_CopyTo(OLD_PART_DATA* from, void* to);
void    TESFile_GetChunkDataStructStream_PART_DATA(TESFile* file, void* data);
void    TESModel_LoadModelChildDataChunk(TESModel* model, TESFile* file);
int     FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

extern BSFixedString FixedStrings_strHitReactionXChainTwist;
extern BSFixedString FixedStrings_strHitReactionYChainTwist;
extern BSFixedString FixedStrings_strHitReactionZChainTwist;

struct BGSBodyPart
{
    bool BGSBodyPart_Load(TESFile* file);

    BSFixedString partNode;      // +0x00
    BSFixedString targetName;    // +0x08
    BSFixedString goreBase;      // +0x10
    BSFixedString unk18;
    BSFixedString unk20;
    BSFixedString goreName1;     // +0x28
    BSFixedString goreName2;     // +0x30
    BSFixedString goreName3;     // +0x38
    uint64_t      unk40;         // +0x40
    BSFixedString limbName;      // +0x48
    TESModel     model;         // +0x50
    uint8_t       data[0xa8];    // +0x80
    uint64_t      unk128;
    uint64_t      unk130;
    uint64_t      unk138;
    uint64_t      unk140;
    uint64_t      unk148;
};

bool BGSBodyPart::BGSBodyPart_Load(TESFile* file)
{
    if (!file)
        return false;

    if (TESFile_GetTESChunk(file) == 0x4e545042)
    {
        BGSLocalizedString_LoadChunk(&unk40, file);
        if (!TESFile_NextChunk(file))
            return false;
    }
    if (TESFile_GetTESChunk(file) == 0x4d414e50)
    {
        if (!TESFile_NextChunk(file))
            return false;
    }
    if (TESFile_GetTESChunk(file) != 0x4e4e5042)
        return false;

    {
        AutoScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->chunkSize, 8);
        char* cbuffer = buffer.data;
        TESFile_GetChunkData_char(file, cbuffer);
        BSFixedString_operator_assign_2(&partNode, BSFixedString(cbuffer));
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (!TESFile_NextChunk(file))
        return false;
    if (TESFile_GetTESChunk(file) != 0x544e5042)
        return false;

    {
        AutoScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->chunkSize, 8);
        char* cbuffer = buffer.data;
        TESFile_GetChunkData_char(file, cbuffer);
        BSFixedString_operator_assign_2(&targetName, BSFixedString(cbuffer));
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (!TESFile_NextChunk(file))
        return false;
    if (TESFile_GetTESChunk(file) == 0x494e5042)
    {
        if (!TESFile_NextChunk(file))
            return false;
    }
    if (TESFile_GetTESChunk(file) != 0x444e5042)
        return false;

    if (file->version < 0x4e)
    {
        OLD_PART_DATA koldData;
        TESFile_GetChunkDataStructStream_OLD_PART_DATA(file, &koldData);
        OLD_PART_DATA_CopyTo(&koldData, data);
    }
    else
    {
        TESFile_GetChunkDataStructStream_PART_DATA(file, data);
    }

    if (!TESFile_NextChunk(file))
        return false;
    if (TESFile_GetTESChunk(file) != 0x314d414e)
        return false;

    if (file->chunkSize)
    {
        AutoScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->chunkSize, 8);
        char* cbuffer = buffer.data;
        TESFile_GetChunkData_char(file, cbuffer);
        model.SetModel(cbuffer);
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (file->version < 3)
    {
        if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != 0x324d414e)
            return file->version < 2;
        if (file->chunkSize)
        {
            AutoScrapBuffer buffer;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->chunkSize, 8);
            TESFile_GetChunkData_char(file, buffer.data);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
        }
        if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != 0x334d414e)
            return file->version < 2;
        if (file->chunkSize)
        {
            AutoScrapBuffer buffer;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->chunkSize, 8);
            TESFile_GetChunkData_char(file, buffer.data);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
        }
    }

    if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != 0x344d414e)
        return file->version < 2;

    if (file->chunkSize)
    {
        AutoScrapBuffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->chunkSize, 8);
        char* cbuffer = buffer.data;
        TESFile_GetChunkData_char(file, cbuffer);
        BSFixedString_operator_assign_2(&limbName, BSFixedString(cbuffer));
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }

    if (!TESFile_NextChunk(file) || TESFile_GetTESChunk(file) != 0x354d414e)
        return true;

    if (file->chunkSize != 0)
        TESModel_LoadModelChildDataChunk(&model, file);

    if (file->version < 0x2a)
        return true;

    char cbuffer[0x104];
    char tempName[0x104];

    if (TESFile_NextChunk(file) && TESFile_GetTESChunk(file) == 0x4d414e45)
    {
        TESFile_GetChunkData_char(file, cbuffer);
        BSFixedString_operator_assign_2(&unk18, BSFixedString(cbuffer));
    }
    if (TESFile_NextChunk(file) && TESFile_GetTESChunk(file) == 0x4d414e46)
    {
        TESFile_GetChunkData_char(file, cbuffer);
        BSFixedString_operator_assign_2(&unk20, BSFixedString(cbuffer));
    }
    if (TESFile_NextChunk(file))
    {
        if (TESFile_GetTESChunk(file) == 0x4d414e42)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_uint(file, &value, 4);
            unk128 = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == 0x4d414e49)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_uint(file, &value, 4);
            unk130 = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == 0x4d414e4a)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_uint(file, &value, 4);
            unk138 = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == 0x4d414e43)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_uint(file, &value, 4);
            unk140 = value;
            TESFile_NextChunk(file);
        }
        if (TESFile_GetTESChunk(file) == 0x324d414e)
        {
            uint32_t value = 0;
            TESFile_GetChunkData_uint(file, &value, 4);
            unk148 = value;
            TESFile_NextChunk(file);
        }
    }

    if (TESFile_GetTESChunk(file) != 0x4d414e44)
        return true;

    TESFile_GetChunkData_char(file, cbuffer);
    BSFixedString_operator_assign_2(&goreBase, BSFixedString(cbuffer));
    if (BSFixedString_QLength(&goreBase) != 0)
    {
        FormatTextBuffer(tempName, 0x104, "%s%s", BSFixedString_QString(&goreBase), BSFixedString_QString(&FixedStrings_strHitReactionXChainTwist));
        BSFixedString_operator_assign_2(&goreName1, BSFixedString(tempName));
        FormatTextBuffer(tempName, 0x104, "%s%s", BSFixedString_QString(&goreBase), BSFixedString_QString(&FixedStrings_strHitReactionYChainTwist));
        BSFixedString_operator_assign_2(&goreName2, BSFixedString(tempName));
        FormatTextBuffer(tempName, 0x104, "%s%s", BSFixedString_QString(&goreBase), BSFixedString_QString(&FixedStrings_strHitReactionZChainTwist));
        BSFixedString_operator_assign_2(&goreName3, BSFixedString(tempName));
    }
    return true;
}
}   // namespace ns_BGSBodyPart_Load

// @f4 0x14055de80  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_OLD_PART_DATA {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct ScrapStreamer
{
    ScrapStreamer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* pLoc;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void OLD_PART_DATA_LoadFrom(void* a_target, ScrapStreamer* a_buffer);

bool TESFile_GetChunkDataStructStream_OLD_PART_DATA(SaveSource* a_source, void* aStruct)
{
    ScrapStreamer buffer(a_source->dataSize);
    buffer.pLoc = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        OLD_PART_DATA_LoadFrom(aStruct, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_OLD_PART_DATA

// @f4 0x14055df00  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_PART_DATA {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct ScrapStreamer
{
    ScrapStreamer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* pLoc;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void PART_DATA_LoadFrom(void* a_target, ScrapStreamer* a_buffer);

bool TESFile_GetChunkDataStructStream_PART_DATA(SaveSource* a_source, void* aStruct)
{
    ScrapStreamer buffer(a_source->dataSize);
    buffer.pLoc = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        PART_DATA_LoadFrom(aStruct, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_PART_DATA
