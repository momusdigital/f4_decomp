// src/f4staging/f4blk_140610000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x1406110a0
namespace f4m_1406110a0 {
// The hash table this insert walks; the bucket block sits at 0x20.  src: reasoned name
typedef struct
{
    char pad00[0x20];
    void* field20;   // 0x20
} HashTable;

extern "C" void FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t seed);
extern "C" bool FUN_14060b1a0(HashTable* table, void* field20, uint32_t hash,
                             uint32_t* key, void* value, void* out);
extern "C" void FUN_14060ff40(HashTable* table);

// Inserts one keyed entry, growing the table until the insert reports success.
// src: reasoned name
void AddEntry(HashTable* table, uint32_t* key, void* value)
{
    // An eight-byte slot the hash function writes its 32-bit hash into.
    double hashSlot;
    FUN_141b107a0((uint32_t*)&hashSlot, *key, 0);
    uint32_t hash = *(uint32_t*)&hashSlot;

    uint32_t result;
    while (!FUN_14060b1a0(table, table->field20, hash, key, value, &result))
        FUN_14060ff40(table);
}
}   // namespace f4m_1406110a0

// @f4 0x140611130
namespace f4m_140611130 {
struct HashMap_140611130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14060b310(HashMap_140611130* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140610050(HashMap_140611130* map);

void FUN_140611130(HashMap_140611130* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14060b310(map, map->entries, keyHash, key, value, &result))
        FUN_140610050(map);
}
}   // namespace f4m_140611130

// @f4 0x1406111c0
namespace f4m_1406111c0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern "C" bool FUN_14060b480(void* self, void* table, uint32_t hash, const void* key, const void* value, void* result);
extern "C" void FUN_140610160(void* self);

// The hash table this insert walks; the bucket block sits at 0x20.  src: reasoned name
struct InsertTable {
    char pad00[0x20];
    void* buckets;  // 0x20
};

// Inserts one key/value pair, growing the table until the insert succeeds.  src: reasoned name
void InsertTable_Insert(InsertTable* self, const uint64_t* key, const void* value)
{
    uint32_t result;

    // An eight-byte slot the hash function writes its 32-bit hash into.
    double hashSlot;
    FUN_141b10830((uint32_t*)&hashSlot, *key, 0);
    uint32_t hash = *(uint32_t*)&hashSlot;

    while (!FUN_14060b480(self, self->buckets, hash, key, value, &result))
        FUN_140610160(self);
}
}   // namespace f4m_1406111c0

// @f4 0x140611250
namespace f4m_140611250 {
struct HashMap_140611250
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14060b5f0(HashMap_140611250* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140610270(HashMap_140611250* map);

void FUN_140611250(HashMap_140611250* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14060b5f0(map, map->entries, keyHash, key, value, &result))
        FUN_140610270(map);
}
}   // namespace f4m_140611250

// @f4 0x140611790
namespace f4m_140611790 {
// src: PC_PDB_2019 0x140611790
extern "C" void FUN_141b0f450(void* buffer, void* fence);
extern "C" void* FUN_141b0efd0(void* buffer, uint64_t size, uint32_t align, bool zero);
extern "C" void* FUN_14060c450(void* self);
extern uint32_t DAT_1438cce00;
extern void* DAT_1438cc980;

struct FaceData { uint8_t pad[0x50]; float a, b, c; };
struct Race { uint8_t pad[0x698]; FaceData* slots[2]; };

void FUN_140611790(Race* self, int32_t sex, const NiPoint3& scales)
{
    FaceData* d = self->slots[sex];
    if (!d) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x68, 0, false);
        d = mem ? (FaceData*)FUN_14060c450(mem) : nullptr;
        { FaceData** slot = &self->slots[sex]; *slot = d; }
    }
    d->a = scales.x;
    d->b = scales.y;
    d->c = scales.z;
}
}   // namespace f4m_140611790

// @f4 0x140611a00
namespace f4m_140611a00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140611a00(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140611a00

// @f4 0x140611a50
namespace f4m_140611a50 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140611a50(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140611a50

// @f4 0x140611ac0
namespace f4m_140611ac0 {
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

int FUN_140611ac0(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_140611ac0

// @f4 0x140611b20
namespace f4m_140611b20 {
// FUN_140611b20: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140611b20;

class Checker_140611b20 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140611b20* a_item);  // 20
};

struct Callback_140611b20 {
    bool*              result;   // 00
    Checker_140611b20* checker;  // 08

    uint32_t FUN_140611b20(void* a_key, Item_140611b20* a_item);
};

uint32_t Callback_140611b20::FUN_140611b20(void* a_key, Item_140611b20* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140611b20

// @f4 0x140611b60
namespace f4m_140611b60 {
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
int FUN_140611b60(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_140611b60

// @f4 0x140611b90
namespace f4m_140611b90 {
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
int FUN_140611b90(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140611b90

// @f4 0x140611bc0
namespace f4m_140611bc0 {
// src: RTTI
class TESForm
{
public:
    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t formID);

    void* vtable;
    void* sourceFiles;        // src: modding community
    uint32_t formFlags;       // src: modding community
    uint32_t formID;          // src: modding community
    uint16_t inGameFormFlags; // src: modding community
    uint8_t formType;         // src: modding community
};

// src: RTTI (form type 4)
class BGSKeyword : public TESForm
{
};

namespace BSStreamer
{
    // src: PC_PDB_2019 (class name from LoadFrom's signature)
    class ScrapStreamer
    {
    public:
        // src: reasoned name
        template <class T> void Read(T& value) const
        {
            uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
            for (uint32_t i = 0; i < sizeof(T); ++i)
            {
                bytes[i] = *current++;
            }
        }

        // src: reasoned name
        void Skip(uint32_t size) const { current += size; }

        void* unk00;
        void* unk08;
        mutable const uint8_t* current; // src: reasoned name
        uint16_t version;               // src: reasoned name
    };
}

// src: PC_PDB_2019 (class name)
class RESPONSE_DATA_FILE
{
public:
    // src: PC_PDB_2019 0x140611bc0
    void LoadFrom(const BSStreamer::ScrapStreamer& stream);

    BGSKeyword* keyword; // src: reasoned name
    uint64_t unk08;
    int32_t unk10;
    int32_t unk14;
    uint16_t unk18;
    uint8_t unk1A;
    uint8_t unk1B;
};

// src: PC_PDB_2019 0x140611bc0
void RESPONSE_DATA_FILE::LoadFrom(const BSStreamer::ScrapStreamer& stream)
{
    uint32_t keywordID = 0;
    if (stream.version < 0x56)
    {
        stream.Skip(8);
    }
    else
    {
        stream.Read(keywordID);
        if (keywordID != 0xFFFFFFFF)
        {
            TESForm* form = TESForm::GetFormByNumericID(keywordID);
            keyword = (form && form->formType == 4) ? static_cast<BGSKeyword*>(form) : 0;
        }
    }
    if (stream.version < 0x77)
    {
        stream.Skip(4);
    }
    uint32_t value = 0;
    stream.Read(unk1A);
    stream.Read(value);
    stream.Read(unk1B);
    stream.Read(unk18);
    if (stream.version >= 0x74)
    {
        stream.Read(unk10);
        stream.Read(unk14);
    }
    else
    {
        unk10 = -1;
        unk14 = -1;
    }
    unk08 = value;
}
}   // namespace f4m_140611bc0

// @f4 0x140611d80
namespace f4m_140611d80 {
class BSFixedStringCS
{
public:
    const void* entry;
};

extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern "C" void DAT_142b57d10();
void FUN_141b41d40(BSFixedString* self, const char* text);
const char* FUN_141b41fe0(const BSFixedString* self);
void FUN_141b42740(BSFixedStringCS* self, const char* text);
int FUN_142936bcc(void (*func)());

struct ExpressionDefaults
{
    uint16_t flags;
    uint16_t faceArchetype;
};

class TESResponse
{
public:
    TESResponse();

private:
    BSFixedStringCS responseText;
    TESResponse* next;
    uint16_t emotion;
    ExpressionDefaults expression;
};

// src: PC_PDB_2019 0x140611d80
TESResponse::TESResponse()
{
    unsigned int initialized = DAT_1458d4178;
    if (!(initialized & 1))
    {
        DAT_1458d4178 = initialized | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    FUN_141b42740(&responseText, FUN_141b41fe0(&DAT_1458d4170));
    TESResponse*& n = next;
    n = 0;
    emotion = 0;
    uint32_t defaults = 0xffff0000;
    memcpy(&expression, &defaults, sizeof(expression));
}
}   // namespace f4m_140611d80

// @f4 0x140611e00
namespace f4m_140611e00 {
extern "C" void FUN_140612de0(void* self, int value);
extern "C" void FUN_140613450(void* self, int value);
extern "C" void FUN_140612720(void* self, int value);
extern "C" void FUN_140612940(void* self, int value);
extern "C" void FUN_140612b60(void* self, int value);
extern "C" void FUN_140613000(void* self, uint32_t value);
extern "C" void FUN_140613220(void* self, uint32_t value);
extern "C" void FUN_141b427e0(void* self);

extern "C" void FUN_140611e00(void* self)
{
    FUN_140612de0(self, 0);
    FUN_140613450(self, 0);
    FUN_140612720(self, 0);
    FUN_140612940(self, 0);
    FUN_140612b60(self, 0);
    FUN_140613000(self, 0xFFFFFFFFU);
    FUN_140613220(self, 0xFFFFFFFFU);
    FUN_141b427e0(self);
}
}   // namespace f4m_140611e00

// @f4 0x140611e70
namespace f4m_140611e70 {
extern uint64_t FUN_140568ff0(uint64_t, uint64_t);
extern uint64_t FUN_140569070(uint64_t, uint64_t);
extern uint64_t FUN_140612680(uint64_t);
extern void FUN_140612720(uint64_t, uint64_t);
extern uint64_t FUN_1406128a0(uint64_t);
extern void FUN_140612940(uint64_t, uint64_t);
extern uint64_t FUN_140612ac0(uint64_t);
extern void FUN_140612b60(uint64_t, uint64_t);
extern uint64_t FUN_140612d40(uint64_t);
extern void FUN_140612de0(uint64_t, uint64_t);
extern uint64_t FUN_140612f60(uint64_t);
extern void FUN_140613000(uint64_t, uint64_t);
extern uint64_t FUN_140613180(uint64_t);
extern void FUN_140613220(uint64_t, uint64_t);
extern uint64_t FUN_1406133a0(uint64_t);
extern void FUN_140613450(uint64_t, uint64_t);
extern void FUN_141b42850(uint64_t, uint64_t);

void FUN_140611e70(int64_t argument1,int64_t argument2)
{
  uint8_t value1;
  uint16_t value2;
  uint32_t value3;
  uint64_t value4;

  memcpy_s((void *)(argument1 + 0x10), (size_t)(4), (const void *)(argument2 + 0x10), (size_t)(4));
  FUN_141b42850((uint64_t)(argument1), (uint64_t)(argument2));
  value4 = FUN_140612680((uint64_t)(argument2));
  FUN_140612720((uint64_t)(argument1), (uint64_t)(value4));
  value4 = FUN_1406128a0((uint64_t)(argument2));
  FUN_140612940((uint64_t)(argument1), (uint64_t)(value4));
  *(uint16_t *)(argument1 + 0x10) = *(uint16_t *)(argument2 + 0x10);
  value4 = FUN_140612d40((uint64_t)(argument2));
  FUN_140612de0((uint64_t)(argument1), (uint64_t)(value4));
  value3 = (uint32_t)FUN_140612f60((uint64_t)(argument2));
  FUN_140613000((uint64_t)(argument1), (uint64_t)(value3));
  value3 = (uint32_t)FUN_140613180((uint64_t)(argument2));
  FUN_140613220((uint64_t)(argument1), (uint64_t)(value3));
  value1 = (uint8_t)FUN_1406133a0((uint64_t)(argument2));
  FUN_140613450((uint64_t)(argument1), (uint64_t)(value1));
  value4 = FUN_140612ac0((uint64_t)(argument2));
  FUN_140612b60((uint64_t)(argument1), (uint64_t)(value4));
  value4 = FUN_140569070((uint64_t)(0xf), (uint64_t)(*(uint16_t *)(argument2 + 0x14)));
  value2 = (uint16_t)FUN_140568ff0((uint64_t)(value4), (uint64_t)(0xf));
  *(uint16_t *)(argument1 + 0x14) = value2;
  return;
}
}   // namespace f4m_140611e70

// @f4 0x140611f80
namespace f4m_140611f80 {
enum ChunkID
{
    CHUNK_TRDA = 0x41445254,
    CHUNK_TRDT = 0x54445254,
};

class TESFile
{
public:
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

namespace BSStreamer
{
    // src: symbol map (BSStreamer::ScrapAllocator::Allocate / Free)
    struct ScrapAllocator
    {
        void FUN_141b47f50();                                     // Allocate
        void FUN_141b47fb0();                                     // Free

        char* m_data;       // 00
        uint32_t m_size;    // 08
    };

    // src: symbol map (BSStreamer::ScrapStreamer): a chunk loaded into scrap memory, read value by value
    class ScrapStreamer : public ScrapAllocator
    {
    public:
        void Start(uint16_t version)
        {
            m_cur = m_data;
            m_version = version;
        }

        // Copies the next value out of the chunk, byte by byte.  src: reasoned name
        template <class T> void Read(T& arValue) const
        {
            char* pDest = (char*)&arValue;
            for (uint32_t i = 0; i < sizeof(T); ++i)
                pDest[i] = *const_cast<ScrapStreamer*>(this)->m_cur++;
        }
        void Skip(uint32_t auiBytes) const { const_cast<ScrapStreamer*>(this)->m_cur += auiBytes; }

        char* m_cur;            // 10
        uint16_t m_version;     // 18
    };
}

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t pad00[0x1a];
    uint8_t cFormType;      // 1a
};

class BGSKeyword
{
public:
    enum KeywordType
    {
        KT_FACE_ARCHETYPE = 15,     // src: reasoned name (the type of BGSTypedKeywordValue<15>)
    };

    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class BGSSoundDescriptorForm;

// The TRDA chunk.  src: symbol map (RESPONSE_DATA_FILE::LoadFrom); field names: reasoned
struct RESPONSE_DATA_FILE
{
    void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

    BGSKeyword* pFaceArchetype;             // 00
    BGSSoundDescriptorForm* pVoiceSound;    // 08
    uint32_t uiCameraTargetAlias;           // 10
    uint32_t uiCameraLocationAlias;         // 14
    uint16_t usInterruptPercentage;         // 18
    uint8_t cResponseNumber;                // 1a
    bool bUseEmotionAnim;                   // 1b
};

// The old TRDT chunk.  src: reasoned name (layout from the code)
struct RESPONSE_DATA_OLD
{
    uint32_t uiEmotionType;                 // 00
    uint32_t uiEmotionValue;                // 04
    uint32_t uiUnused;                      // 08
    uint8_t cResponseNumber;                // 0c
    uint32_t uiVoiceSoundFormID;            // 10
    bool bUseEmotionAnim;                   // 14
    uint16_t usInterruptPercentage;         // 16
};

// src: PC_PDB_2019
template <int N>
struct BGSTypedKeywordValue
{
    uint16_t usIndex;
};

// src: PC_PDB_2019
class TESResponse
{
public:
    // src: PC_PDB_2019 (field names: reasoned)
    struct RespData
    {
        uint16_t usInterruptPercentage;     // 00
        uint8_t cResponseNumber;            // 02
        bool bUseEmotionAnim;               // 03
    };

    void Load(TESFile* apFile);
    void SetVoiceSound(BGSSoundDescriptorForm* apSound);
    void SetCameraTargetAlias(uint32_t auiAlias);
    void SetCameraLocationAlias(uint32_t auiAlias);

    const char* ResponseText;                   // 00 (a BGSLocalizedStringIL)
    TESResponse* pNext;                         // 08
    RespData Data;                              // 10
    BGSTypedKeywordValue<15> FaceArchetype;     // 14
};

// Defined in this unit ahead of TESResponse::Load (the caller relies on it not keeping the address of the data).
// The body is reconstructed from 0x140611bc0 but not matched on its own.  src: symbol map (RESPONSE_DATA_FILE::LoadFrom)
inline void RESPONSE_DATA_FILE::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
    uint32_t uiFormID = 0;
    if (arStreamer.m_version < 0x56) {
        arStreamer.Skip(8);
    } else {
        arStreamer.Read(uiFormID);
        if (uiFormID != (uint32_t)-1) {
            TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
            pFaceArchetype = pForm && pForm->cFormType == 4 ? (BGSKeyword*)pForm : 0;
        }
    }
    if (arStreamer.m_version < 0x77)
        arStreamer.Skip(4);
    uiFormID = 0;
    arStreamer.Read(cResponseNumber);
    arStreamer.Read(uiFormID);
    arStreamer.Read(bUseEmotionAnim);
    arStreamer.Read(usInterruptPercentage);
    if (arStreamer.m_version >= 0x74) {
        arStreamer.Read(uiCameraTargetAlias);
        arStreamer.Read(uiCameraLocationAlias);
    } else {
        uiCameraTargetAlias = (uint32_t)-1;
        uiCameraLocationAlias = (uint32_t)-1;
    }
    pVoiceSound = (BGSSoundDescriptorForm*)(uintptr_t)uiFormID;
}

// src: PC_PDB_2019 (TESResponse::Load)
void TESResponse::Load(TESFile* apFile)
{
    if (!apFile)
        return;
    if (apFile->FUN_1401316e0() == CHUNK_TRDA) {
        RESPONSE_DATA_FILE filedata;
        filedata.pFaceArchetype = 0;
        filedata.pVoiceSound = 0;
        filedata.uiCameraTargetAlias = (uint32_t)-1;
        filedata.uiCameraLocationAlias = (uint32_t)-1;
        filedata.usInterruptPercentage = 0;
        filedata.cResponseNumber = 0;
        filedata.bUseEmotionAnim = true;
        {
            BSStreamer::ScrapStreamer stream;
            stream.m_size = apFile->m_chunkSize;
            stream.FUN_141b47f50();
            stream.Start(apFile->m_formVersion);
            if (apFile->FUN_1401317f0(stream.m_data, stream.m_size))
                filedata.LoadFrom(stream);
            stream.FUN_141b47fb0();
        }
        Data.bUseEmotionAnim = filedata.bUseEmotionAnim;
        Data.cResponseNumber = filedata.cResponseNumber;
        Data.usInterruptPercentage = filedata.usInterruptPercentage;
        SetVoiceSound(filedata.pVoiceSound);
        FaceArchetype.usIndex = BGSKeyword::GetIndexForTypedKeyword(filedata.pFaceArchetype, BGSKeyword::KT_FACE_ARCHETYPE);
        SetCameraTargetAlias(filedata.uiCameraTargetAlias);
        SetCameraLocationAlias(filedata.uiCameraLocationAlias);
    } else if (apFile->FUN_1401316e0() == CHUNK_TRDT) {
        RESPONSE_DATA_OLD oldData;
        oldData.uiEmotionType = 0;
        oldData.usInterruptPercentage = 0;
        oldData.uiEmotionValue = 50;
        oldData.uiUnused = 0;
        oldData.cResponseNumber = 0;
        oldData.uiVoiceSoundFormID = 0;
        oldData.bUseEmotionAnim = true;
        apFile->FUN_1401317f0(&oldData, sizeof(oldData));
        Data.bUseEmotionAnim = oldData.bUseEmotionAnim;
        Data.cResponseNumber = oldData.cResponseNumber;
        Data.usInterruptPercentage = oldData.usInterruptPercentage;
        SetVoiceSound((BGSSoundDescriptorForm*)(uintptr_t)oldData.uiVoiceSoundFormID);
    }
}
}   // namespace f4m_140611f80
