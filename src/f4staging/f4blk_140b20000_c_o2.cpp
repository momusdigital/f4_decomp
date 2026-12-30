// src/f4staging/f4blk_140b20000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <string.h>

// @f4 0x140b2c350
namespace f4m_140b2c350 {
extern "C" void* FUN_140569070(uint32_t a, uint32_t b);
extern "C" void* FUN_1401a7c70(void* a, uint32_t b);
extern "C" bool FUN_1412c1ce0(void* a, void* b, void* c, void* d);

struct Cls_140b2c350 {
    uint16_t* data;
    uint32_t count;
};

struct Sub_140b2c350 {
    uint8_t* unk00;
    void** unk08;
    uint8_t* unk10;
    uint8_t* unk18;
};

struct Inner_140b2c350 {
    uint8_t unk00[8];
    uint32_t flags;
    uint8_t* unk10;
};

extern "C" void FUN_140b2c350(Cls_140b2c350* self, Sub_140b2c350* arg)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* rbp = FUN_140569070(2, self->data[i]);
            Inner_140b2c350* inner = reinterpret_cast<Inner_140b2c350*>(arg->unk10);
            uint8_t* p;
            if (inner->flags & 0x80000000U) {
                p = reinterpret_cast<uint8_t*>(inner) + 0x10;
            } else {
                p = inner->unk10;
            }
            void* r = FUN_1401a7c70(*arg->unk08, *reinterpret_cast<uint16_t*>(p));
            bool res = FUN_1412c1ce0(rbp, *arg->unk08, r, arg->unk18);
            *arg->unk00 = res;
            if (*arg->unk00 != 0) {
                break;
            }
            ++i;
        } while (i < self->count);
    }
}
}   // namespace f4m_140b2c350

// @f4 0x140b2c770
namespace f4m_140b2c770 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140b2c9c0(void* owner, void* value);

void FUN_140b2c770(void* owner, void* value)
{
    void* saved = value;
    FUN_140b2c9c0(owner, &saved);
}
}   // namespace f4m_140b2c770

// @f4 0x140b2c790
namespace f4m_140b2c790 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140b2d180(void* owner, void* value);

void FUN_140b2c790(void* owner, void* value)
{
    void* saved = value;
    FUN_140b2d180(owner, &saved);
}
}   // namespace f4m_140b2c790

// @f4 0x140b2c7b0
namespace f4m_140b2c7b0 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140b2cfd0(void* owner, void* value);

void FUN_140b2c7b0(void* owner, void* value)
{
    void* saved = value;
    FUN_140b2cfd0(owner, &saved);
}
}   // namespace f4m_140b2c7b0

// @f4 0x140b2c7d0
namespace f4m_140b2c7d0 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140b2cab0(void* owner, void* value);

void FUN_140b2c7d0(void* owner, void* value)
{
    void* saved = value;
    FUN_140b2cab0(owner, &saved);
}
}   // namespace f4m_140b2c7d0

// @f4 0x140b2c7f0
namespace f4m_140b2c7f0 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140b2ce60(void* owner, void* value);

void FUN_140b2c7f0(void* owner, void* value)
{
    void* saved = value;
    FUN_140b2ce60(owner, &saved);
}
}   // namespace f4m_140b2c7f0

// @f4 0x140b2c810
namespace f4m_140b2c810 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140b2cc70(void* owner, void* value);

void FUN_140b2c810(void* owner, void* value)
{
    void* saved = value;
    FUN_140b2cc70(owner, &saved);
}
}   // namespace f4m_140b2c810

// @f4 0x140b2c830
namespace f4m_140b2c830 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140b2d280(void* owner, void* value);

void FUN_140b2c830(void* owner, void* value)
{
    void* saved = value;
    FUN_140b2d280(owner, &saved);
}
}   // namespace f4m_140b2c830

// @f4 0x140b2c850
namespace f4m_140b2c850 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140b2cb80(void* owner, void* value);

void FUN_140b2c850(void* owner, void* value)
{
    void* saved = value;
    FUN_140b2cb80(owner, &saved);
}
}   // namespace f4m_140b2c850

// @f4 0x140b2c870
namespace f4m_140b2c870 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140b2cd70(void* owner, void* value);

void FUN_140b2c870(void* owner, void* value)
{
    void* saved = value;
    FUN_140b2cd70(owner, &saved);
}
}   // namespace f4m_140b2c870

// @f4 0x140b2c890
namespace f4m_140b2c890 {
// stand-in: only the form flags are used here
class TESForm {
public:
    bool IsFlag7Set() const { return (formFlags >> 7) & 1; }

    void* vtable;
    uint64_t unk08;
    uint32_t formFlags;
};

TESForm* FUN_14003ca20(uint32_t formID);

// stand-in: one 8-byte entry of the packed list
struct PackedFormEntry {
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
};

// stand-in: the header of one chunk of the packed block
struct PackedChunkHeader {
    uint32_t size : 24;
    uint32_t type : 8;
};

// stand-in: a packed block of chunks; the chunk headers start at headerOffset
struct PackedFormData {
    uint8_t* data;
    uint32_t headerOffset;

    PackedChunkHeader* GetHeaders() const { return data ? (PackedChunkHeader*)(data + headerOffset) : 0; }

    // the entries of the chunk of the given type (chunks are sorted by type and end with type 0xFF)
    uint32_t GetChunk(uint8_t chunkType, PackedFormEntry*& entries) const
    {
        entries = 0;
        if (PackedChunkHeader* header = GetHeaders()) {
            uint32_t offset = 0;
            for (uint32_t i = 0; i < chunkType + 1u; i++, header++) {
                if (header->type == chunkType) {
                    entries = (PackedFormEntry*)(data + offset);
                    return header->size / sizeof(PackedFormEntry);
                }
                if (header->type == 0xFF)
                    break;
                offset += header->size;
            }
        }
        return 0;
    }
};

// stand-in: the object whose byte at 0x31 selects the entries (0xFF matches every entry)
struct PackedFormFilter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t selector;
};

// the caller's matching functor (captures by reference)
struct FindPackedFormValue {
    TESForm*& form;
    uint8_t& unk05;
    PackedFormFilter& filter;
    uint32_t& result;
    uint32_t& value;
    bool& found;

    void operator()(PackedFormEntry& entry, TESForm* entryForm)
    {
        if (entryForm == form && entry.unk05 == unk05 && (entry.unk04 == filter.selector || filter.selector == 0xFF)) {
            result = value;
            found = true;
        }
    }
};

// wraps a functor and optionally skips forms with flag 7 set
struct SkipFlaggedForms {
    bool& skipFlagged;
    FindPackedFormValue& functor;

    void operator()(PackedFormEntry& entry, TESForm* entryForm)
    {
        if (skipFlagged && entryForm->IsFlag7Set())
            return;
        functor(entry, entryForm);
    }
};

class PackedFormOwner {
public:
    void FUN_140b2c890(SkipFlaggedForms& functor);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    PackedFormData* packed;
};

// calls the functor for every entry of chunk 0 whose form exists and whose byte 6 is clear
void PackedFormOwner::FUN_140b2c890(SkipFlaggedForms& functor)
{
    if (!packed)
        return;
    PackedFormEntry* entries;
    uint32_t count = packed->GetChunk(0, entries);
    for (uint32_t i = 0; i < count; i++) {
        TESForm* form = FUN_14003ca20(entries[i].formID);
        if (form && !entries[i].unk06)
            functor(entries[i], form);
    }
}
}   // namespace f4m_140b2c890

// @f4 0x140b2c9a0
namespace f4m_140b2c9a0 {
// Second argument points at an 8-byte value the callee reads.
void FUN_140b2d350(void* owner, void* value);

void FUN_140b2c9a0(void* owner, void* value)
{
    void* saved = value;
    FUN_140b2d350(owner, &saved);
}
}   // namespace f4m_140b2c9a0

// @f4 0x140b2c9c0
namespace f4m_140b2c9c0 {
void* FUN_14003ca20(uint32_t formId);

struct RecordTable_140b2c9c0 {
    uint8_t* payload;              
    uint32_t length;               
    uint32_t unk0c;                
};

struct TableEntry_140b2c9c0 {
    uint32_t formId;               
    uint8_t unk04;                 
    uint8_t unk05;                 
    uint8_t unk06;                 
    uint8_t unk07;                 
};

struct FormRecord_140b2c9c0 {
    void* unk00;                   
    void* unk08;                   
    uint32_t flags;                
};

struct MatchContext_140b2c9c0 {
    FormRecord_140b2c9c0** record; 
    uint8_t* matchBytePtr;         
    uint32_t* destValue;           
    uint32_t* srcValue;            
    uint8_t* flagByte;             
};

struct OuterContext_140b2c9c0 {
    uint8_t* flag;                 
    MatchContext_140b2c9c0* match; 
};

struct TableOwner_140b2c9c0 {
    void* unk00;                   
    void* unk08;                   
    void* unk10;                   
    RecordTable_140b2c9c0* table;  
};

void FUN_140b2c9c0(TableOwner_140b2c9c0* owner, OuterContext_140b2c9c0** contextPtr)
{
    RecordTable_140b2c9c0* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140b2c9c0* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140b2c9c0*)(payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_140b2c9c0* entry = &entries[index];
        FormRecord_140b2c9c0* record = (FormRecord_140b2c9c0*)FUN_14003ca20(entry->formId);
        if (record == 0)
            continue;

        OuterContext_140b2c9c0* outer = *contextPtr;
        if (entry->unk06 != 0)
            continue;

        if (*outer->flag != 0 && ((uint8_t)(record->flags >> 7) & 1) != 0)
            continue;

        MatchContext_140b2c9c0* match = outer->match;
        if (record != *match->record)
            continue;
        if (entry->unk05 != *match->matchBytePtr)
            continue;
        *match->destValue = *match->srcValue;
        *match->flagByte = 1;
    }
}
}   // namespace f4m_140b2c9c0

// @f4 0x140b2cab0
namespace f4m_140b2cab0 {
void* FUN_14003ca20(uint32_t formId);

struct RecordTable_140b2cab0 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140b2cab0 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_140b2cab0 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_140b2cab0* table;   
};

int FUN_140b28780(void* context, void* record, TableEntry_140b2cab0* entry);

void FUN_140b2cab0(void* object, void* contextPtr)
{
    TableOwner_140b2cab0* owner = (TableOwner_140b2cab0*)object;
    void** context = (void**)contextPtr;
    RecordTable_140b2cab0* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140b2cab0* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140b2cab0*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140b2cab0* entry = &entries[index];
        void* record = FUN_14003ca20(entry->formId);
        if (record != 0)
        {
            if (FUN_140b28780(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140b2cab0

// @f4 0x140b2cb80
namespace f4m_140b2cb80 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* FUN_14003ca20(uint32_t id);
extern int FUN_140b288d0(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void FUN_140b2cb80(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = FUN_14003ca20(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!FUN_140b288d0(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_140b2cb80

// @f4 0x140b2cc70
namespace f4m_140b2cc70 {
struct RecordTable_140b2cc70 {
    uint8_t* payload;                 
    uint32_t length;                  
    uint32_t unk0c;                   
};

struct TableOwner_140b2cc70 {
    void* unk00;                      
    void* unk08;                      
    void* unk10;                      
    RecordTable_140b2cc70* table;     
};

struct TableEntry_140b2cc70 {
    uint32_t formId;                  
    uint16_t unk04;                   
    uint8_t flag;                     
    uint8_t unk07;                    
};

struct FormRecord_140b2cc70 {
    void* unk00;                      
    void* unk08;                      
    uint32_t flags;                   
    uint32_t unk14;                   
};

struct Result_140b2cc70 {
    void* unk00;                      
    void* unk08;                      
};

struct Inner_140b2cc70 {
    Result_140b2cc70** slot;          
    void* unk08;                      
};

struct Context_140b2cc70 {
    uint8_t* flag;                    
    Inner_140b2cc70* inner;           
};
void* FUN_14003ca20(uint32_t);
Result_140b2cc70* FUN_140154b60(FormRecord_140b2cc70* record, uint32_t type);
void FUN_140b2c3f0(void* target, void* source);

void FUN_140b2cc70(void* object, void* contextPtr)
{
    TableOwner_140b2cc70* owner = (TableOwner_140b2cc70*)object;
    Context_140b2cc70** context = (Context_140b2cc70**)contextPtr;
    RecordTable_140b2cc70* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140b2cc70* entries = 0;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140b2cc70*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scanEntries;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scanEntries:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_140b2cc70* entry = &entries[index];
        FormRecord_140b2cc70* record = reinterpret_cast<FormRecord_140b2cc70*>(FUN_14003ca20(entry->formId));
        if (record == 0)
            continue;

        Context_140b2cc70* ctx = *context;
        if (entry->flag != 0)
            continue;
        if (*ctx->flag != 0 && ((uint8_t)(record->flags >> 7) & 1) != 0)
            continue;

        Inner_140b2cc70* inner = ctx->inner;
        Result_140b2cc70* result = FUN_140154b60(record, 0x41505041);
        *inner->slot = result;
        Result_140b2cc70* stored = *inner->slot;
        if (stored != 0)
            FUN_140b2c3f0(&stored->unk08, inner->unk08);
    }
}
}   // namespace f4m_140b2cc70

// @f4 0x140b2cd70
namespace f4m_140b2cd70 {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct Holder
{
    uint8_t unk_00[0x18];
    Stream* stream;
};

extern Item* FUN_14003ca20(uint32_t id);
extern int FUN_140b23510(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void FUN_140b2cd70(Holder* holder, Environment* environment)
{
    Stream* stream = holder->stream;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = FUN_14003ca20(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = environment->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!FUN_140b23510(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace f4m_140b2cd70

// @f4 0x140b2ce60
namespace f4m_140b2ce60 {
class BGSKeyword
{
public:
    enum KeywordType
    {
        kType_None = 0,
        kType_ComponentTechLevel = 1,
        kType_AttachPoint = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

class TESFullName
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual const char* GetFullName() const;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm, public TESFullName
        {
        public:
            uint64_t f28, f30, f38, f40, f48, f50, f58, f60;
            uint64_t f68, f70, f78, f80, f88, f90, f98, fa0;
            uint64_t fa8, fb0, fb8;
            unsigned short usAttachPointIndex;
        };
    }
}

struct ModIndexData
{
    unsigned int uiModFormID;
    unsigned char ucIndex;
    unsigned char ucRank;
    unsigned char ucOptional;
    unsigned char ucUnused;
};

struct BSDataBufferHeapAllocator
{
    unsigned char* pBuffer;
    unsigned int uiSize;
    unsigned int uiUnused;
};

template <unsigned int TCount, class Allocator>
class BSTDataBuffer : public Allocator
{
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int auiFormID);

    template <class Functor>
    void ForEachModIndexData(const Functor& arFunctor) const;

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

struct ExamineMenuSlot
{
    void* pUnk00;
    BGSKeyword* pAttachPoint;
};

class ExamineMenuBase
{
public:
    uint64_t f000, f008, f010, f018, f020, f028, f030, f038;
    uint64_t f040, f048, f050, f058, f060, f068, f070, f078;
    uint64_t f080, f088, f090, f098, f0a0, f0a8, f0b0, f0b8;
    uint64_t f0c0, f0c8, f0d0, f0d8, f0e0, f0e8, f0f0, f0f8;
    uint64_t f100, f108, f110, f118, f120, f128, f130, f138;
    uint64_t f140, f148, f150, f158, f160, f168, f170, f178;
    uint64_t f180, f188, f190, f198, f1a0, f1a8, f1b0, f1b8;
    uint64_t f1c0, f1c8, f1d0, f1d8, f1e0, f1e8, f1f0, f1f8;
    uint64_t f200, f208, f210, f218, f220, f228, f230, f238;
    uint64_t f240, f248, f250, f258, f260, f268, f270, f278;
    uint64_t f280, f288, f290, f298, f2a0, f2a8, f2b0, f2b8;
    uint64_t f2c0, f2c8, f2d0, f2d8, f2e0, f2e8, f2f0, f2f8;
    uint64_t f300, f308, f310, f318, f320, f328, f330, f338;
    uint64_t f340, f348, f350, f358, f360, f368, f370, f378;
    uint64_t f380, f388, f390, f398, f3a0, f3a8, f3b0, f3b8;
    uint64_t f3c0, f3c8, f3d0, f3d8, f3e0, f3e8, f3f0, f3f8;
    uint64_t f400, f408, f410, f418, f420, f428, f430, f438;
};

class ExamineMenu : public ExamineMenuBase
{
public:
    ExamineMenuSlot* pSlots;
    uint64_t f448, f450, f458;
    unsigned int uiSelectedSlot;
};

struct ExamineModResult
{
    ExamineMenu* pMenu;
    BGSMod::Attachment::Mod** ppOutMod;
    unsigned char* pOutRank;
};

struct ExamineModInnerFunctor
{
    bool* pbSkipFlag;
    ExamineModResult* pResult;
};

struct lambda_ad144527df063e4f96ef1f7437adc3e5
{
    ExamineModInnerFunctor* pInner;
};

// src: PC_PDB_2019 0x140b2ce60
template <>
void BGSObjectInstanceExtra::ForEachModIndexData<lambda_ad144527df063e4f96ef1f7437adc3e5>(const lambda_ad144527df063e4f96ef1f7437adc3e5& arFunctor) const
{
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pBuf = pValues;
    if (!pBuf)
        return;

    unsigned int uiCount = 0;
    const ModIndexData* pEntries = 0;

    if (pBuf->pBuffer)
    {
        const unsigned char* pMeta = pBuf->pBuffer + pBuf->uiSize;
        if (pMeta)
        {
            unsigned int uiOffset = 0;
            for (unsigned int i = 0; i < 1; ++i)
            {
                unsigned char ucTag = pMeta[3];
                if (ucTag == 0)
                {
                    uiCount = *reinterpret_cast<const unsigned int*>(pMeta) >> 3;
                    pEntries = reinterpret_cast<const ModIndexData*>(pBuf->pBuffer + uiOffset);
                    uiCount &= 0x1fffff;
                    goto found;
                }
                if (ucTag == 0xff)
                    break;
                uiOffset += *reinterpret_cast<const unsigned int*>(pMeta) & 0xffffff;
                pMeta += 4;
            }
        }
    }
    pEntries = 0;
    uiCount = 0;

found:
    for (unsigned int uiIdx = 0; uiIdx < uiCount; ++uiIdx)
    {
        const ModIndexData& rEntry = pEntries[uiIdx];
        BGSMod::Attachment::Mod* pMod = BGSObjectInstanceExtra::GetModFromID(rEntry.uiModFormID);
        if (pMod)
        {
            ExamineModInnerFunctor* pInner = arFunctor.pInner;
            if (rEntry.ucOptional == 0)
            {
                if (!*pInner->pbSkipFlag || (static_cast<unsigned char>(pMod->iFormFlags >> 7) & 1) == 0)
                {
                    unsigned char ucRank = rEntry.ucRank;
                    ExamineModResult* pRes = pInner->pResult;
                    BGSKeyword* pKeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kType_AttachPoint, pMod->usAttachPointIndex);

                    ExamineMenu* pMenu = pRes->pMenu;
                    if (pKeyword == pMenu->pSlots[pMenu->uiSelectedSlot].pAttachPoint &&
                        (static_cast<unsigned char>(pMod->iFormFlags >> 7) & 1) == 0)
                    {
                        const char* pName = pMod->GetFullName();
                        if (strlen(pName) != 0)
                        {
                            *pRes->ppOutMod = pMod;
                            *pRes->pOutRank = ucRank;
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140b2ce60

// @f4 0x140b2cfd0
namespace f4m_140b2cfd0 {
namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

namespace BGSMod {
    namespace Attachment {
        class Mod {
        public:
            uint8_t pad00[0x10];
            uint32_t flags;
        };
    }
}

struct BSDataBufferHeapAllocator {
    const uint8_t* buffer;
    uint32_t size;
};

union DataBufferEntryHeader {
    uint32_t raw;
    struct {
        uint8_t bytes[3];
        uint8_t type;
    };
};

template <uint32_t N, class Allocator>
struct BSTDataBuffer : public Allocator {
    template <class T>
    void GetBlock(uint32_t blockType, const T*& outPtr, uint32_t& outCount) const {
        if (buffer) {
            const DataBufferEntryHeader* header = reinterpret_cast<const DataBufferEntryHeader*>(buffer + size);
            if (header) {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < N; ++i, ++header) {
                    uint8_t tag = header->type;
                    if (tag == blockType) {
                        outPtr = reinterpret_cast<const T*>(buffer + offset);
                        outCount = (header->raw & 0xffffff) / sizeof(T);
                        return;
                    }
                    if (tag == 0xff) {
                        break;
                    }
                    offset += header->raw & 0xffffff;
                }
            }
        }
        outPtr = 0;
        outCount = 0;
    }
};

struct ModIndexData {
    uint32_t modID;
    uint8_t index;
    uint8_t rank;
    uint8_t optional;
    uint8_t pad;
};

struct ExamineMenuModMatchInner {
    BGSMod::Attachment::Mod* mod;
    uint8_t* rankPtr;
    bool* foundPtr;
};

struct ExamineMenuModMatchOuter {
    bool* skipLoosePtr;
    ExamineMenuModMatchInner* inner;
};

struct ExamineMenuModMatchLambda {
    ExamineMenuModMatchOuter* outer;

    BSContainer::ForEachResult operator()(BGSMod::Attachment::Mod* mod, const ModIndexData& data) const {
        ExamineMenuModMatchOuter* o = outer;
        if (data.optional == 0) {
            if (*o->skipLoosePtr && ((uint8_t)(mod->flags >> 7) & 1)) {
                return BSContainer::Continue;
            }
            ExamineMenuModMatchInner* inner = o->inner;
            if (mod == inner->mod && *inner->rankPtr == data.rank) {
                *inner->foundPtr = true;
            }
            return (*inner->foundPtr == 0) ? BSContainer::Continue : BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int id);

    void ForEachModIndexData(const ExamineMenuModMatchLambda& arFunctor) const;

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

// src: PC_PDB_2019 0x140b2cfd0
void BGSObjectInstanceExtra::ForEachModIndexData(const ExamineMenuModMatchLambda& arFunctor) const {
    if (!pValues) {
        return;
    }

    const ModIndexData* entries = 0;
    uint32_t count = 0;
    pValues->GetBlock<ModIndexData>(0, entries, count);
    for (uint32_t i = 0; i < count; ++i) {
        BGSMod::Attachment::Mod* mod = GetModFromID(entries[i].modID);
        if (mod) {
            if (arFunctor(mod, entries[i]) == BSContainer::Stop) {
                break;
            }
        }
    }
}
}   // namespace f4m_140b2cfd0
