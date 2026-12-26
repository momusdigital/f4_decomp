// src/f4staging/f4blk_140030000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>

// @f4 0x14003e040
namespace f4m_14003e040 {
struct VT { char pad[0x38]; void* (*fn)(void*); };
struct Obj { char pad[0x48]; VT* vt; };
struct Self { int* counter; };

int FUN_14003e040(Self* self, Obj* obj)
{
    void* r = obj->vt->fn(&obj->vt);
    if (r && *(char*)r)
        ++*self->counter;
    return 1;
}
}   // namespace f4m_14003e040

// @f4 0x14003e0a0
namespace f4m_14003e0a0 {
struct VT { char pad[0x38]; void* (*fn)(void*); };
struct Obj { char pad[0x48]; VT* vt; };
struct Self { uint8_t* a; uint8_t* b; uint8_t* c; };

extern "C" void FUN_1402f2f80(void* p, void* q, uint8_t x, uint8_t y);

int FUN_14003e0a0(Self* self, Obj* o)
{
    void* r = o->vt->fn(&o->vt);
    if (r && *(char*)r)
        FUN_1402f2f80(o, self->a, *self->b, *self->c);
    return 1;
}
}   // namespace f4m_14003e0a0

// @f4 0x14003e110
namespace f4m_14003e110 {
extern "C" {
void FUN_140053080(void* a, int b, int c, void* d, uint64_t e);
}

int FUN_14003e110(void*** pp, void* a)
{
    FUN_140053080(a, 0, 0, **pp, 0);
    return 1;
}
}   // namespace f4m_14003e110

// @f4 0x14003e170
namespace f4m_14003e170 {
int FormatTextBuffer(char* buf, uint64_t size, const char* fmt, ...);
extern char DAT_142c4bde0[];
extern "C" int FUN_1402f3290(void* p, void* q, char* text);

struct Self { int* counter; void* field8; };
struct Flags { char pad[4]; uint8_t flag; };

int FUN_14003e170(Self* self, void* p, Flags* f)
{
    uint8_t flag = f->flag;
    void* f8 = self->field8;
    int r8 = 0;
    if (p)
    {
        char buf[8];
        char* text = 0;
        if (flag)
        {
            FormatTextBuffer(buf, 8, DAT_142c4bde0, flag);
            text = buf;
        }
        r8 = FUN_1402f3290(p, f8, text);
    }
    *self->counter += r8;
    return 1;
}
}   // namespace f4m_14003e170

// @f4 0x14003e220
namespace f4m_14003e220 {
// One packed entry: a 20-bit value and an 8-bit type (0xff ends the list).
struct PackedEntry14003e220 {
    uint32_t flags : 4;
    uint32_t value : 20;
    uint32_t type : 8;
};

struct PackedOwner14003e220 {
    uint8_t unknown00[0x88];
    char* data;
    uint32_t entryOffset;

    uint32_t GetValue() const
    {
        PackedEntry14003e220* entries = GetEntries();
        if (entries) {
            for (uint32_t i = 0; i < 2; ++i, ++entries) {
                if (entries->type == 1)
                    return entries->value;
                if (entries->type == 0xff)
                    break;
            }
        }
        return 0;
    }

    PackedEntry14003e220* GetEntries() const { return data ? reinterpret_cast<PackedEntry14003e220*>(data + entryOffset) : 0; }
};

struct PackedKey14003e220 {
    uint32_t unknown00;
    uint8_t index;
};

struct PackedEntryCounter14003e220 {
    PackedOwner14003e220** target;
    uint8_t* index;
    bool* found;
    uint32_t* visited;
    uint32_t* total;

    int operator()(PackedOwner14003e220* owner, const PackedKey14003e220* key) const;
};

// src: reasoned name (stops at the target owner, otherwise counts the owner and sums its first type-1 entry value)
int PackedEntryCounter14003e220::operator()(PackedOwner14003e220* owner, const PackedKey14003e220* key) const
{
    if (*target == owner && (*index == key->index || *index == 0xff)) {
        *found = true;
    } else {
        ++*visited;
        *total += owner->GetValue();
    }
    return !*found;
}
}   // namespace f4m_14003e220

// @f4 0x14003e2c0
namespace f4m_14003e2c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14003e2c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14003e2c0

// @f4 0x14003e2e0
namespace f4m_14003e2e0 {
struct Item_14003e2e0
{
    char pad[0x14];
    uint32_t id;
};

struct Matcher_14003e2e0
{
    bool* found;
    Item_14003e2e0* target;

    bool FUN_14003e2e0(Item_14003e2e0* item);
};

bool Matcher_14003e2e0::FUN_14003e2e0(Item_14003e2e0* item)
{
    uint32_t id = target->id;
    *found = item->id == id;
    return !*found;
}
}   // namespace f4m_14003e2e0

// @f4 0x14003e310
namespace f4m_14003e310 {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* FUN_14003e310(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace f4m_14003e310

// @f4 0x14003e330
namespace f4m_14003e330 {
class BGSKeyword;

class BGSAttachParentArray {
public:
    uint32_t GetParentGroupNumber(BGSKeyword*) const;
};

class KeywordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {};

struct ScatterEntry;
struct NoOpPreviousValueFunctor {};

struct ScatterKernel {
    uint8_t pad[0x20];
    ScatterEntry* entries;
};

struct KeywordParentMap {
    uint8_t pad[8];
    ScatterKernel table;
};

bool FUN_140041ac0(ScatterKernel*, ScatterEntry*, uint32_t, BGSKeyword* const&,
                   BGSAttachParentArray const* const&, NoOpPreviousValueFunctor&);
void FUN_140043dc0(ScatterKernel*);

namespace BSCRC32 {
    void GenerateCRC(uint32_t&, uint64_t, uint32_t);
}

struct Inserter {
    KeywordScrapArray* keywords;
    BGSAttachParentArray** parentSlot;
    KeywordParentMap* parentMap;
};

// src: PC_PDB_2019 0x14003e330
int KeywordParentInserter(Inserter* self, BGSKeyword* apKeyword)
{
    if (apKeyword) {
        BGSKeyword* keyword = apKeyword;
        KeywordScrapArray* list = self->keywords;
        uint32_t index = list->AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(list),
            list->capacity, sizeof(BGSKeyword*));
        if (index != static_cast<uint32_t>(-1)) {
            BGSKeyword** slot = static_cast<BGSKeyword**>(list->data) + index;
            if (slot)
                *slot = keyword;
        }
        if (*self->parentSlot && (*self->parentSlot)->GetParentGroupNumber(keyword)) {
            BGSAttachParentArray const* const& parent = *self->parentSlot;
            ScatterKernel* table = &self->parentMap->table;
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(keyword), 0);
            uint32_t crc = hash;
            NoOpPreviousValueFunctor previous;
            while (!FUN_140041ac0(table, table->entries, crc, apKeyword, parent, previous))
                FUN_140043dc0(table);
        }
    }
    return 1;
}
}   // namespace f4m_14003e330

// @f4 0x14003e490
namespace f4m_14003e490 {
extern "C" {
void* FUN_140154b60(void* p, int tag);
void FUN_1400404c0(void* p, void* q);
}
struct Self { void** p; void* q; };

int FUN_14003e490(Self* self, void* o)
{
    void* r = FUN_140154b60(o, 0x41505041);
    if (r)
    {
        *self->p = r;
        FUN_1400404c0((char*)r + 8, self->q);
        *self->p = 0;
    }
    return 1;
}
}   // namespace f4m_14003e490

// @f4 0x14003e6f0
namespace f4m_14003e6f0 {
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    void* unk10;
};

// The packed mod values of an object instance: the data and the offset of the first block header.
struct ModValuesBuffer
{
    const unsigned char* pData;
    unsigned int uiHeaderOffset;
};

// A block header: 24 bits of size (or count and flags) and the block type.
struct ModBlockHeader
{
    unsigned int uiSize : 24;
    unsigned int ucType : 8;
};

struct ModListHeader
{
    unsigned int uiFlags : 3;
    unsigned int uiCount : 21;
    unsigned int ucType : 8;
};

// One mod: the form, the rank/index and the value.
struct ModEntry
{
    unsigned int uiFormID;
    unsigned char ucIndex;
    unsigned char ucValue;
    unsigned char ucFlag;
    unsigned char ucPad;
};

// The form as the mod list sees it: the lookup by numeric id and the flags and type every entry is checked against.
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* vftable;
    void* unk08;
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;      // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
};

// Counts the mods of an instance: the first entry (the item itself) is skipped when abFirst is set.
struct ModCountFunctor
{
    bool* rbFirst;
    unsigned int* ruiCount;
};

// Compares one mod of arCompare against arThis.
struct ModCompareFunctor
{
    const class BGSObjectInstanceExtra* rThis;
    bool* rbDifferent;
};

// Skips the first entry (the item itself), then compares.
struct ModSkipFirstFunctor
{
    bool* rbFirst;
    const ModCompareFunctor* rCompare;
};

struct ModDataFunctor
{
    const ModSkipFirstFunctor* rSkipFirst;
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    unsigned int GetNumMods(bool abFirst) const
    {
        unsigned int uiCount = 0;
        ModCountFunctor functor;
        functor.rbFirst = &abFirst;
        functor.ruiCount = &uiCount;
        FUN_140040aa0(functor);
        return uiCount;
    }

    void FUN_140040aa0(const ModCountFunctor& arFunctor) const;
    void FUN_1400413d0(const ModDataFunctor& arFunctor) const;

    const ModValuesBuffer* pValues;   // 0x18
    unsigned short usItemIndex;       // 0x20
};

// FUN_140040aa0: the instance's ForEachModIndexData with GetNumMods's counting functor inlined: walks the value
// blocks to the mod list and counts the entries whose form is a keyword. Its body belongs in this file: CommonCompare's
// stack layout needs the compiler to see that the functor's address does not escape this call.
void BGSObjectInstanceExtra::FUN_140040aa0(const ModCountFunctor& arFunctor) const
{
    if (pValues)
    {
        const unsigned char* pData = pValues->pData;
        const ModEntry* pEntry = nullptr;
        unsigned int uiCount = 0;
        bool bFound = false;
        if (pData)
        {
            const ModBlockHeader* pHeader = (const ModBlockHeader*)(pData + pValues->uiHeaderOffset);
            if (pHeader)
            {
                unsigned int uiOffset = 0;
                for (unsigned int uiIndex = 0; uiIndex < 1; ++uiIndex, ++pHeader)
                {
                    if (pHeader->ucType == 0)
                    {
                        pEntry = (const ModEntry*)(pData + uiOffset);
                        uiCount = ((const ModListHeader*)pHeader)->uiCount;
                        bFound = true;
                        break;
                    }
                    if (pHeader->ucType == 0xFF)
                    {
                        break;
                    }
                    uiOffset += pHeader->uiSize;
                }
            }
        }
        if (!bFound)
        {
            uiCount = 0;   // Q14: already 0; keeping the merge's zero where it is
        }
        for (unsigned int ui = 0; ui < uiCount; ++ui, ++pEntry)
        {
            TESForm* pForm = TESForm::GetFormByNumericID(pEntry->uiFormID);
            // Q14: the byte cast keeps the shift-and-test of the flag
            if (pForm && pForm->cFormType == 0x90 && (!*arFunctor.rbFirst || !((unsigned char)(pForm->iFormFlags >> 7) & 1)))
            {
                ++*arFunctor.ruiCount;
            }
        }
    }
}

namespace
{

// src: PC_PDB_2019 0x14003e6f0
// Whether two instances differ: other item indexes, another number of mods, or a mod the other one does not have.
bool CommonCompare(const BGSObjectInstanceExtra& arThis, const BGSObjectInstanceExtra& arCompare, unsigned short ausItemIndex1,
                   unsigned short ausItemIndex2)
{
    bool bdifferent = ausItemIndex1 != ausItemIndex2;
    if (!bdifferent && arCompare.GetNumMods(true) == arThis.GetNumMods(true))
    {
        bdifferent = false;
        ModCompareFunctor compare;
        compare.rThis = &arThis;
        compare.rbDifferent = &bdifferent;
        bool bFirst = true;
        ModSkipFirstFunctor skipFirst;
        skipFirst.rbFirst = &bFirst;
        skipFirst.rCompare = &compare;
        ModDataFunctor data;
        data.rSkipFirst = &skipFirst;
        arCompare.FUN_1400413d0(data);
        return bdifferent;
    }
    return true;
}

}

bool (*const g_keepCommonCompare)(const BGSObjectInstanceExtra&, const BGSObjectInstanceExtra&, unsigned short, unsigned short) = CommonCompare;
}   // namespace f4m_14003e6f0

// @f4 0x14003e7f0
namespace f4m_14003e7f0 {
struct CallbackOwner {
    void* context;
    bool* result;
};

struct CallbackArguments {
    bool* found;
    void* value;
    uint32_t* index;
    bool* flag;
};

struct CallbackState {
    bool* active;
    CallbackArguments* arguments;
};

struct Callback {
    CallbackState* state;
};

extern "C" void FUN_140040c30(void* context, Callback* callback);

int FUN_14003e7f0(CallbackOwner* self, void* value, uint32_t index, bool flag)
{
    bool found = false;
    bool active = true;
    CallbackArguments arguments = { &found, value, &index, &flag };
    CallbackState state = { &active, &arguments };
    Callback callback = { &state };

    FUN_140040c30(self->context, &callback);
    *self->result = !found;
    return !*self->result;
}
}   // namespace f4m_14003e7f0

// @f4 0x14003e900
namespace f4m_14003e900 {
uint64_t FUN_140152c90(uint32_t);

uint32_t FUN_14003e900(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = FUN_140152c90(value1);
    if (!(callResult1 == 0)) {
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x1a);
        if (!(value3 != 0x90)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
            if (!(value5 == 0)) {
                const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
                if (!((static_cast<uint8_t>((value6 >> 7)) & 1) != 0)) {
                    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                    *reinterpret_cast<uint32_t*>(value7) = (*reinterpret_cast<const uint32_t*>(value7) + 1);
                    return 1;
                }
                return 1;
            }
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            *reinterpret_cast<uint32_t*>(value6) = (*reinterpret_cast<const uint32_t*>(value6) + 1);
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_14003e900

// @f4 0x14003e970
namespace f4m_14003e970 {
// addr: 0x14003e970
// src: reasoned

struct ExtraData14003e970 {
    uint8_t pad00[0x28];
    uint32_t value;
    uint8_t flag;
};

struct MatchState14003e970 {
    bool* matched;
    uint32_t* targetValue;
    uint32_t* targetFlag;
};

extern "C" const char DAT_146542bd8[];
ExtraData14003e970* FUN_141b97a10(void* object, const char* name);

int FUN_14003e970(MatchState14003e970* state, void* object)
{
    ExtraData14003e970* extra;
    *state->matched = object &&
        (extra = FUN_141b97a10(object, DAT_146542bd8)) != nullptr &&
        extra->value == *state->targetValue &&
        *state->targetFlag == extra->flag;
    return *state->matched == false;
}
}   // namespace f4m_14003e970

// @f4 0x14003e9e0
namespace f4m_14003e9e0 {
extern "C" void FUN_1400403f0(void* object, void*** argument);

void FUN_14003e9e0(void* object, void* value)
{
    if (object) {
        if (value) {
            void** argument = &value;
            FUN_1400403f0(object, &argument);
        }
    }
}
}   // namespace f4m_14003e9e0

// @f4 0x14003ea30
namespace f4m_14003ea30 {
struct Form {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45(bool value) = 0;
};

struct LinkedFormData {
    uint8_t reserved[0x28];
    uint32_t formID;
};

struct ResolvedForm {
    uint8_t reserved[0x1a];
    uint8_t formType;
};

extern "C" {
extern uint8_t DAT_146542bd8;
LinkedFormData* FUN_141b97a10(Form* form, const void* key);
ResolvedForm* FUN_140152c90(uint32_t formID);
}

bool FUN_Unknown(ResolvedForm* const* const* expected, Form* form)
{
    if (form) {
        const LinkedFormData* data = FUN_141b97a10(form, &DAT_146542bd8);
        if (data) {
            const uint32_t formID = data->formID;
            if (formID) {
                ResolvedForm* matchingForm = 0;
                ResolvedForm* resolved = FUN_140152c90(formID);
                if (resolved && resolved->formType == 0x90)
                    matchingForm = resolved;

                if (matchingForm == **expected)
                    form->Slot45(true);
            }
        }
    }

    return true;
}
}   // namespace f4m_14003ea30

// @f4 0x14003eab0
namespace f4m_14003eab0 {
// src: the executable tests for the six-character "Decal:" prefix.
bool HasDecalPrefix(const char* text)
{
    return strncmp(text, "Decal:", sizeof("Decal:") - 1) == 0;
}
}   // namespace f4m_14003eab0

// @f4 0x14003eae0
namespace f4m_14003eae0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size ? static_cast<T*>(data) : 0; }
    T* end() { return size ? static_cast<T*>(data) + size : 0; }
};

class BSScrapArrayAllocator {
public:
    void* pAllocator;
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSFadeNode {
public:
    struct FlattenedGeometryData {
        uint8_t pad00[0x10];
        void* pGeometry;
        uint8_t pad18[0x08];
    };

    uint8_t pad00[0x168];
    BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator> kGeomArray;
};

class BGSBodyPart {
public:
    uint8_t pad00[0x120];
    uint8_t showIndex;
};

namespace {
struct ModDamageData;

struct DoUpdateLambda {
    uint32_t* showIndex;
    BSScrapArray<ModDamageData>* arModData;
    float* aNewCondition;
};
}

extern int FUN_14003eb90(const DoUpdateLambda* lambda, void* pGeometry);

struct GeomRange {
    BSFadeNode::FlattenedGeometryData* end;
    BSFadeNode::FlattenedGeometryData* it;
};

namespace {
// src: PC_PDB_2019 0x14003eae0
void DoUpdate(BSScrapArray<ModDamageData>& arModData, BSFadeNode& arRoot, BGSBodyPart& arBodyPart, float aNewCondition) {
    uint32_t showIndex = arBodyPart.showIndex;
    DoUpdateLambda fn = { &showIndex, &arModData, &aNewCondition };

    GeomRange range = { 0, 0 };
    if (arRoot.kGeomArray.size != 0) {
        range.it = static_cast<BSFadeNode::FlattenedGeometryData*>(arRoot.kGeomArray.data);
        range.end = range.it + arRoot.kGeomArray.size;
    }

    for (BSFadeNode::FlattenedGeometryData* it = range.it; it != range.end; ++it) {
        if (!FUN_14003eb90(&fn, it->pGeometry)) {
            break;
        }
    }
}
}

void* const g_DoUpdateRef = reinterpret_cast<void*>(&DoUpdate);
}   // namespace f4m_14003eae0

// @f4 0x14003eb90
namespace f4m_14003eb90 {
// src: PC_PDB_2019 0x14003eb90
// Geometry visitor lambda in BGSObjectInstanceExtra.cpp: for each geometry with segment data, shows or hides the
// sub-segments of the current segment according to the health threshold encoded in each sub-segment's user index
// (or hides damaged decal sub-segments), recording what changed.

class NiExtraData {
public:
    uint8_t unknown00[0x28];
    uint32_t formID;  // 28
};

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t unknown00[0x1a];
    uint8_t formType;  // 1a
};

class BSGeometrySegmentData {
public:
    uint32_t GetNumPrimitives(uint32_t segment, uint32_t subSegment) const;
    uint32_t GetSubSegmentCount(uint32_t segment) const;
    uint32_t GetUserIndex(uint32_t segment, uint32_t subSegment) const;
    bool GetSegmentEnabled(uint32_t segment, uint32_t subSegment) const;
    void EnableSegment(uint32_t segment, uint32_t subSegment, bool force);
    void DisableSegment(uint32_t segment, uint32_t subSegment, bool force);

    uint8_t unknown00[0x2c];
    uint32_t numSegments;      // 2c
    uint8_t unknown30[0x8];
    uint32_t sharedSegment;    // 38
    uint8_t unknown3c;         // 3c
    bool singleSegment;        // 3d
};

class BSGeometry;

struct BSGeometryVtbl {
    void* unknownSlots[59];
    BSGeometrySegmentData* (*GetSegmentData)(BSGeometry* geometry);  // 1d8
};

class NiObjectNET {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;

    BSGeometryVtbl* vtable;  // 00
    uint8_t unknown08[0x8];
    BSFixedString name;      // 10
};

class BSGeometry : public NiObjectNET {
};

struct SegmentChanges {
    uint8_t unknown00[0x10];
    bool shown;              // 10
    bool wasEnabled;         // 11
    bool hidden;             // 12
    bool updated;            // 13
};

class ObjectInstanceUpdate {
public:
    SegmentChanges* FUN_14003ff50(TESForm* form, NiExtraData* extraData);
};

extern BSFixedString DAT_146542bd8;
extern uint32_t DAT_143729180;

struct SegmentVisitor {
    uint32_t* segment;               // 00
    ObjectInstanceUpdate* update;    // 08
    float* healthPercent;            // 10

    int FUN_14003eb90(BSGeometry* apGeometry);
};

int SegmentVisitor::FUN_14003eb90(BSGeometry* apGeometry) {
    BSGeometrySegmentData* segmentData = apGeometry->vtable->GetSegmentData(apGeometry);
    if (segmentData) {
        uint32_t index = *segment;
        uint32_t segmentCount = segmentData->singleSegment ? 1 : segmentData->numSegments;
        if (index == segmentData->sharedSegment) {
            index = 0;
        }
        if (index < segmentCount) {
            NiExtraData* extraData = apGeometry->GetExtraData(DAT_146542bd8);
            TESForm* form;
            if (extraData && segmentData->GetNumPrimitives(*segment, 0xff) &&
                (form = TESForm::GetFormByNumericID(extraData->formID)) != 0 && form->formType == 0x90) {
                SegmentChanges* changes = update->FUN_14003ff50(form, extraData);
                uint32_t subSegmentCount = segmentData->GetSubSegmentCount(*segment);
                if (subSegmentCount) {
                    segmentData->singleSegment = false;
                    for (uint32_t subSegment = 0; subSegment < subSegmentCount; ++subSegment) {
                        uint32_t userIndex = segmentData->GetUserIndex(*segment, subSegment);
                        if (userIndex > 1) {
                            bool enabled = segmentData->GetSegmentEnabled(*segment, subSegment);
                            bool show;
                            if (userIndex > 2) {
                                float health = *healthPercent;
                                show = health > static_cast<float>(DAT_143729180) ? health > static_cast<float>(userIndex) : false;
                            } else {
                                show = !(*healthPercent <= 0.0f);
                            }
                            if (show) {
                                changes->shown = true;
                                changes->updated = true;
                                if (!enabled) {
                                    segmentData->EnableSegment(*segment, subSegment, false);
                                }
                            } else if (enabled) {
                                segmentData->DisableSegment(*segment, subSegment, false);
                            }
                            changes->wasEnabled |= enabled;
                            changes->hidden |= !show && enabled;
                        }
                    }
                } else {
                    changes->updated = true;
                }
            } else if (strncmp(apGeometry->name.QString(), "Decal:", 6) == 0) {
                uint32_t subSegmentCount = segmentData->GetSubSegmentCount(*segment);
                if (subSegmentCount) {
                    segmentData->singleSegment = false;
                    for (uint32_t subSegment = 0; subSegment < subSegmentCount; ++subSegment) {
                        if (segmentData->GetUserIndex(*segment, subSegment) > 1) {
                            bool enabled = segmentData->GetSegmentEnabled(*segment, subSegment);
                            if (*healthPercent <= static_cast<float>(DAT_143729180) && enabled) {
                                segmentData->DisableSegment(*segment, subSegment, false);
                            }
                        }
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_14003eb90

// @f4 0x14003eea0
namespace f4m_14003eea0 {
struct ReferenceData;
struct EquippedItem;
struct Actor;

class WeightSource
{
public:
    virtual ~WeightSource();
    virtual float GetWeight(ReferenceData* data);
};

struct WeightOwner
{
    uint8_t ownerData[0x58];
    WeightSource weights;
};

struct Actor
{
    uint8_t actorData[0x100];
    ReferenceData* loadedData;
};

struct VisitState
{
    void* visitor;
    void* pendingEntry;
    void* equipment;
    uint32_t pendingCount;
};

struct EquipmentVisitor
{
    WeightOwner** owner;
    const bool* forceVisit;
    VisitState* state;
    EquippedItem** item;
};

void FUN_14003eae0(VisitState* state, EquippedItem* item, Actor* actor, float weight);

bool FUN_14003eea0(EquipmentVisitor* visitor, Actor* actor)
{
    ReferenceData* data = actor->loadedData;
    if (data)
    {
        float weight = (*visitor->owner)->weights.GetWeight(data);
        if (!(weight >= 100.0f) || *visitor->forceVisit)
        {
            FUN_14003eae0(visitor->state, *visitor->item, actor, weight);
            if (visitor->state->pendingEntry)
                visitor->state->pendingCount = 0;
        }
    }
    return true;
}
}   // namespace f4m_14003eea0

// @f4 0x14003ef40
namespace f4m_14003ef40 {
extern "C" unsigned char DAT_146542bd8[];

struct GeometrySegmentData;
struct Geometry;

struct Geometry {
    virtual void reserved00() = 0;
    virtual void reserved01() = 0;
    virtual void reserved02() = 0;
    virtual void reserved03() = 0;
    virtual void reserved04() = 0;
    virtual void reserved05() = 0;
    virtual void reserved06() = 0;
    virtual void reserved07() = 0;
    virtual void reserved08() = 0;
    virtual void reserved09() = 0;
    virtual void reserved10() = 0;
    virtual void reserved11() = 0;
    virtual void reserved12() = 0;
    virtual void reserved13() = 0;
    virtual void reserved14() = 0;
    virtual void reserved15() = 0;
    virtual void reserved16() = 0;
    virtual void reserved17() = 0;
    virtual void reserved18() = 0;
    virtual void reserved19() = 0;
    virtual void reserved20() = 0;
    virtual void reserved21() = 0;
    virtual void reserved22() = 0;
    virtual void reserved23() = 0;
    virtual void reserved24() = 0;
    virtual void reserved25() = 0;
    virtual void reserved26() = 0;
    virtual void reserved27() = 0;
    virtual void reserved28() = 0;
    virtual void reserved29() = 0;
    virtual void reserved30() = 0;
    virtual void reserved31() = 0;
    virtual void reserved32() = 0;
    virtual void reserved33() = 0;
    virtual void reserved34() = 0;
    virtual void reserved35() = 0;
    virtual void reserved36() = 0;
    virtual void reserved37() = 0;
    virtual void reserved38() = 0;
    virtual void reserved39() = 0;
    virtual void reserved40() = 0;
    virtual void reserved41() = 0;
    virtual void reserved42() = 0;
    virtual void reserved43() = 0;
    virtual void reserved44() = 0;
    virtual void reserved45() = 0;
    virtual void reserved46() = 0;
    virtual void reserved47() = 0;
    virtual void reserved48() = 0;
    virtual void reserved49() = 0;
    virtual void reserved50() = 0;
    virtual void reserved51() = 0;
    virtual void reserved52() = 0;
    virtual void reserved53() = 0;
    virtual void reserved54() = 0;
    virtual void reserved55() = 0;
    virtual void reserved56() = 0;
    virtual void reserved57() = 0;
    virtual void reserved58() = 0;
    virtual GeometrySegmentData* GetSegmentData() = 0; // vtable +0x1d8
};

struct ObjectNet {
    virtual void reserved00() = 0;
    virtual void reserved01() = 0;
    virtual void reserved02() = 0;
    virtual void reserved03() = 0;
    virtual void reserved04() = 0;
    virtual void reserved05() = 0;
    virtual void reserved06() = 0;
    virtual void reserved07() = 0;
    virtual Geometry* IsGeometry() = 0; // vtable +0x40
    virtual void reserved09() = 0;
    virtual void reserved10() = 0;
    virtual void reserved11() = 0;
    virtual void reserved12() = 0;
    virtual void reserved13() = 0;
    virtual void reserved14() = 0;
    virtual void reserved15() = 0;
    virtual void reserved16() = 0;
    virtual void reserved17() = 0;
    virtual void reserved18() = 0;
    virtual void reserved19() = 0;
    virtual void reserved20() = 0;
    virtual void reserved21() = 0;
    virtual void reserved22() = 0;
    virtual void reserved23() = 0;
    virtual void reserved24() = 0;
    virtual void reserved25() = 0;
    virtual void reserved26() = 0;
    virtual void reserved27() = 0;
    virtual void reserved28() = 0;
    virtual void reserved29() = 0;
    virtual void reserved30() = 0;
    virtual void reserved31() = 0;
    virtual void reserved32() = 0;
    virtual void reserved33() = 0;
    virtual void reserved34() = 0;
    virtual void reserved35() = 0;
    virtual void reserved36() = 0;
    virtual void reserved37() = 0;
    virtual void reserved38() = 0;
    virtual void reserved39() = 0;
    virtual void reserved40() = 0;
    virtual void reserved41() = 0;
    virtual void reserved42() = 0;
    virtual void reserved43() = 0;
    virtual void reserved44() = 0;
    virtual void SetSwitchNode(uint8_t enable) = 0; // vtable +0x168
};

struct ExtraData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t formID; // +0x28
};

struct Form {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType; // +0x1a
};

struct ModAttachment {};

struct IndexData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint8_t primitiveIndex; // +0x120
};

struct CapturedObject {
    IndexData* indexData; // +0
};

struct VisitorState {
    CapturedObject* captured; // +0
    void* modArray;           // +8
};

extern "C" ExtraData* FUN_141b97a10(ObjectNet* object, const unsigned char* tag);
extern "C" int FUN_141b9d7a0(GeometrySegmentData* segment, uint8_t index, uint32_t limit);
extern "C" Form* FUN_140152c90(uint32_t formID);
extern "C" void FUN_14003fbf0(void* array, ModAttachment** item);

// BGSObjectInstanceExtra connect-point visitor.  src: reasoned
__int64 BGSObjectInstanceExtraVisitConnectPoint(VisitorState* state, ObjectNet* target)
{
    if (target != nullptr)
    {
        Geometry* geometry = target->IsGeometry();
        if (geometry != nullptr)
        {
            GeometrySegmentData* segmentData = geometry->GetSegmentData();
            ExtraData* extra = FUN_141b97a10(target, DAT_146542bd8);
            if (extra != nullptr && segmentData != nullptr)
            {
                if (FUN_141b9d7a0(segmentData, state->captured->indexData->primitiveIndex, 0xFF) != 0)
                {
                    ModAttachment* mod = nullptr;
                    Form* form = FUN_140152c90(extra->formID);
                    if (form != nullptr)
                        mod = (form->formType == 0x90) ? (ModAttachment*)form : nullptr;

                    ModAttachment* currentMod = mod;
                    if (mod != nullptr)
                        FUN_14003fbf0(state->modArray, &currentMod);

                    target->SetSwitchNode(1);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_14003ef40
