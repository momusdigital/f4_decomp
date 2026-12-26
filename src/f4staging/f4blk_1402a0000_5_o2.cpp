// src/f4staging/f4blk_1402a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1402a5030
namespace f4m_1402a5030 {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* apElement) : pElement(apElement) {}
        const T& operator*() const { return *pElement; }
        const_iterator& operator++() { ++pElement; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T* pElement;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace BSStreamer {
    class ScrapStreamer {
    public:
        template <typename T>
        void Write(const T& arValue)
        {
            const uint8_t* pBytes = reinterpret_cast<const uint8_t*>(&arValue);
            for (size_t i = 0; i < sizeof(T); ++i) {
                *pCursor = pBytes[i];
                ++pCursor;
            }
        }

        uint64_t unk00;
        uint64_t unk08;
        uint8_t* pCursor;
        uint64_t unk18;
    };
}

namespace BGSCharacterTint {
    class Entry;

    namespace Template {
        class Group;

        class Groups {
        public:
            BSTArray<Group*, BSTArrayHeapAllocator> GroupsA;
        };
    }

    struct SaveEntryFunctor {
        const Template::Groups& rTemplate;
        BSStreamer::ScrapStreamer& rStreamer;

        SaveEntryFunctor(const Template::Groups& arTemplate, BSStreamer::ScrapStreamer& arStreamer)
            : rTemplate(arTemplate), rStreamer(arStreamer) {}

        BSContainer::ForEachResult operator()(Entry* apEntry) const;
    };

    class Entries {
    public:
        BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;

        void SaveToBuffer(const Template::Groups& arTemplate, BSStreamer::ScrapStreamer& arStreamer) const;
    };
}

extern BSContainer::ForEachResult FUN_1402a7320(const BGSCharacterTint::SaveEntryFunctor* apFunctor, BGSCharacterTint::Entry* apEntry);

inline BSContainer::ForEachResult BGSCharacterTint::SaveEntryFunctor::operator()(BGSCharacterTint::Entry* apEntry) const
{
    return FUN_1402a7320(this, apEntry);
}

// src: PC_PDB_2019 0x1402a5030
void BGSCharacterTint::Entries::SaveToBuffer(const Template::Groups& arTemplate, BSStreamer::ScrapStreamer& arStreamer) const
{
    uint32_t uiCount = EntriesA.size;
    arStreamer.Write(uiCount);
    EntriesA.ForEach(SaveEntryFunctor(arTemplate, arStreamer));
}
}   // namespace f4m_1402a5030

// @f4 0x1402a50e0
namespace f4m_1402a50e0 {
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

struct Unknown1402a50e0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace BSStreamer {
class ScrapStreamer {
public:
    char pad00[0x10];
    mutable const uint8_t* cursor;
};
}

class BGSCharacterTint {
public:
    class Entry;
    class Entries;
    class Template {
    public:
        class Entry {
        public:
            uint16_t usidLink;
        };
        class Groups;
    };
    enum EntrySlot {
        kSlotLast = 0x17
    };
    class Entry {
    public:
        virtual void Slot00();
        virtual void Slot01();
        virtual void Slot02();
        virtual void Slot03();
        virtual void Slot04();
        virtual int GetType();
        static Entry* Create(const Template::Entry& arTemplate);

        char pad08[0x0a];
        uint8_t ucAlpha;
        char pad13[5];
        uint32_t uiColor;
    };
};

class BGSCharacterTint::Entries {
public:
    void Clear();
    Entry* GetFirstEntryForSlot(const Template::Groups* apTemplate, EntrySlot aeSlot) const;
    void Sort(const Template::Groups* apTemplate);
    void LoadFromBuffer(const Template::Groups* apTemplate, const BSStreamer::ScrapStreamer& arStreamer, uint32_t aNumEntries);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Unknown1402a50e0Visitor {
    void* lambda;
};
extern void FUN_1402a8e00(const void* self, Unknown1402a50e0Visitor* visitor);
extern void FUN_1402a8d30(const void* self, Unknown1402a50e0Visitor* visitor);
extern const float DAT_142c4b7a8;

struct Unknown1402a50e0FindLambda {
    const uint16_t* usidLink;
    BGSCharacterTint::Template::Entry** result;
};

struct Unknown1402a50e0SlotLambda {
    BGSCharacterTint::Entries* entries;
    bool* found;
};

template <class T>
__forceinline void Read(const BSStreamer::ScrapStreamer& arStreamer, T& aValue)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(&aValue);
    for (uint32_t i = 0; i < sizeof(T); ++i) {
        *dst++ = *arStreamer.cursor++;
    }
}

__forceinline BGSCharacterTint::Template::Entry* FindTemplateEntry(const BGSCharacterTint::Template::Groups* apTemplate, uint16_t id)
{
    BGSCharacterTint::Template::Entry* result = 0;
    Unknown1402a50e0FindLambda lambda = { &id, &result };
    Unknown1402a50e0Visitor visitor = { &lambda };
    FUN_1402a8e00(apTemplate, &visitor);
    return result;
}

// src: PC_PDB_2019 0x1402a50e0
void BGSCharacterTint::Entries::LoadFromBuffer(const Template::Groups* apTemplate, const BSStreamer::ScrapStreamer& arStreamer, uint32_t aNumEntries)
{
    Clear();
    for (uint32_t i = 0; i < aNumEntries; ++i) {
        uint16_t usidLink = 0;
        Read(arStreamer, usidLink);
        if (apTemplate) {
            Template::Entry* entry = FindTemplateEntry(apTemplate, usidLink);
            if (entry) {
                Entry* tint = Entry::Create(*entry);
                float fvalue = 0.0f;
                uint32_t uicolor = 0;
                Read(arStreamer, uicolor);
                Read(arStreamer, fvalue);
                fvalue *= DAT_142c4b7a8; tint->ucAlpha = (uint8_t)(int64_t)fvalue;
                if (tint->GetType() == 1) {
                    tint->uiColor = uicolor;
                }
                uint32_t capacity = allocator.capacity;
                BSTArrayBase* arr = &base;
                Unknown1402a50e0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &allocator;
                uint32_t index = arr->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
                functor.vtable = DAT_142c496c8;
                if (index != 0xffffffff) {
                    Entry** slot = &static_cast<Entry**>(allocator.data)[index];
                    if (slot) {
                        *slot = tint;
                    }
                }
                continue;
            }
        }
        arStreamer.cursor += 8;
    }
    if (aNumEntries && apTemplate) {
        bool found = GetFirstEntryForSlot(apTemplate, kSlotLast) != 0;
        Unknown1402a50e0SlotLambda lambda = { this, &found };
        Unknown1402a50e0Visitor visitor = { &lambda };
        FUN_1402a8d30(apTemplate, &visitor);
        Sort(apTemplate);
    }
}
}   // namespace f4m_1402a50e0

// @f4 0x1402a54c0
namespace f4m_1402a54c0 {
// BGSCharacterTint::Entry::Clone  // src: PDB 1.10.155

extern const unsigned char DAT_142c6ac98[]; // MaskEntry vftable
extern const unsigned char DAT_142c6acd8[]; // PaletteEntry vftable
extern const unsigned char DAT_142c6ad18[]; // TextureSetEntry vftable
extern unsigned char DAT_1438cc980[];       // MemoryManager instance buffer
extern unsigned DAT_1438cce00;              // instance init fence

void FUN_141b0f450(unsigned char* buffer, unsigned* fence);
void* FUN_141b0efd0(unsigned char* buffer, unsigned size, unsigned alignment, bool clear);

// Layout and virtual order from BGSCharacterTint::Entry and its vtables. // src: PDB 1.10.155
namespace Tint {
enum class EntryType : int { Mask = 0, Palette = 1, TextureSet = 2 };

struct TemplateEntry;

struct Entry {
    virtual void dtr_Entry() = 0;
    virtual bool GetIsIdentical(const Entry* other) = 0;
    virtual void CopyData(const Entry* other) = 0;
    virtual void SetFromTemplateDefault(const TemplateEntry* source) = 0;
    virtual bool GetMatchesTemplateDefault(const TemplateEntry* source) = 0;
    virtual EntryType GetType() = 0;
    virtual void LoadFromImpl(const void* stream) = 0;

    TemplateEntry* pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
};

struct MaskEntry : Entry {};

struct PaletteEntry : MaskEntry {
    unsigned int uiTintingColor;
    unsigned short usSwatchID;
};

struct TextureSetEntry : Entry {};
} // namespace Tint

struct VTableHeader {
    const void* vftable;
};

Tint::Entry* CloneCharacterTintEntry(Tint::Entry* arEntryToClone)
{
    Tint::Entry* cloned = nullptr;

    switch (arEntryToClone->GetType()) {
    case Tint::EntryType::TextureSet: {
        if (DAT_1438cce00 != 2u)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        Tint::TextureSetEntry* entry = static_cast<Tint::TextureSetEntry*>(
            FUN_141b0efd0(DAT_1438cc980, sizeof(Tint::TextureSetEntry), 0u, false));
        if (entry != nullptr) {
            entry->usIDLink = arEntryToClone->usIDLink;
            reinterpret_cast<VTableHeader*>(entry)->vftable = DAT_142c6ad18;
            entry->pTemplate = nullptr;
            entry->cTintingValue = 0;
            cloned = entry;
        }
        break;
    }
    case Tint::EntryType::Palette: {
        if (DAT_1438cce00 != 2u)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        Tint::PaletteEntry* entry = static_cast<Tint::PaletteEntry*>(
            FUN_141b0efd0(DAT_1438cc980, sizeof(Tint::PaletteEntry), 0u, false));
        if (entry != nullptr) {
            unsigned short idLink = arEntryToClone->usIDLink;
            entry->pTemplate = nullptr;
            entry->cTintingValue = 0;
            entry->usIDLink = idLink;
            entry->uiTintingColor = 0xffffffffu;
            reinterpret_cast<VTableHeader*>(entry)->vftable = DAT_142c6acd8;
            entry->usSwatchID = 0xffffu;
            cloned = entry;
        }
        break;
    }
    case Tint::EntryType::Mask: {
        if (DAT_1438cce00 != 2u)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        Tint::MaskEntry* entry = static_cast<Tint::MaskEntry*>(
            FUN_141b0efd0(DAT_1438cc980, sizeof(Tint::MaskEntry), 0u, false));
        if (entry != nullptr) {
            entry->usIDLink = arEntryToClone->usIDLink;
            reinterpret_cast<VTableHeader*>(entry)->vftable = DAT_142c6ac98;
            entry->pTemplate = nullptr;
            entry->cTintingValue = 0;
            cloned = entry;
        }
        break;
    }
    }

    cloned->CopyData(arEntryToClone);
    return cloned;
}
}   // namespace f4m_1402a54c0

// @f4 0x1402a5620
namespace f4m_1402a5620 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint32_t unknown028();
};

struct Fields
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint8_t unknown012;
};

bool FUN_1402a5620(Object* left, Object* right)
{
    uint32_t rightType = right->unknown028();
    uint32_t leftType = left->unknown028();
    bool matched = (leftType == rightType);
    if (matched)
    {
        Fields* leftFields = (Fields*)left;
        Fields* rightFields = (Fields*)right;
        matched = (leftFields->unknown012 == rightFields->unknown012 &&
                   leftFields->unknown010 == rightFields->unknown010);
    }
    return matched;
}
}   // namespace f4m_1402a5620

// @f4 0x1402a5690
namespace f4m_1402a5690 {
class Arg1;
class Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	char pad08[0xa];
	unsigned char u12;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	char pad08[0xa];
	unsigned char u12;
};



void FUN_1402a5690(Object* apThis, Arg1* apArg1)
{
	apArg1->V5();
	apThis->V5();
	unsigned char v0 = apArg1->u12;
	apThis->u12 = (unsigned char)v0;
}
}   // namespace f4m_1402a5690

// @f4 0x1402a56d0
namespace f4m_1402a56d0 {
extern float DAT_142c4b7a8;

struct FUN_1402a56d0_Object
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct FUN_1402a56d0_Source
{
    virtual void unknown000();
    virtual float unknown008();
};

void FUN_1402a56d0(FUN_1402a56d0_Object* object, FUN_1402a56d0_Source* source)
{
    object->unknown012 = static_cast<uint8_t>(static_cast<int64_t>(source->unknown008() * DAT_142c4b7a8));
}
}   // namespace f4m_1402a56d0

// @f4 0x1402a5750
namespace f4m_1402a5750 {
struct TintEntryBase_1402a5750
{
    void** vtable;              
    uint64_t unk08;             
    uint16_t index;             
    uint8_t unk12;              
    uint8_t unk13[5];           
};

struct PaletteEntry_1402a5750
{
    void** vtable;              
    uint64_t unk08;             
    uint16_t index;             
    uint8_t unk12;              
    uint8_t unk13[5];           
    uint32_t unk18;             
    uint16_t unk1c;             
    uint8_t unk1e[2];           
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_142c6ac98[];
extern void* DAT_142c6acd8[];
extern void* DAT_142c6ad18[];

void FUN_141b0f450(void*, int*);

static inline void ensureAllocator_1402a5750()
{
    if ((*reinterpret_cast<uint32_t*>(&DAT_1438cce00)) != 2)
        FUN_141b0f450(reinterpret_cast<MemoryManager*>(&DAT_1438cc980), reinterpret_cast<int*>(reinterpret_cast<uint32_t*>(&DAT_1438cce00)));
}

void* FUN_1402a5750(uint32_t value)
{
    uint32_t packed = value;
    uint16_t type = (uint16_t)value;
    uint16_t index = (uint16_t)(packed >> 16);
    TintEntryBase_1402a5750* entry;

    switch (type)
    {
    case 0:
        ensureAllocator_1402a5750();
        entry = (TintEntryBase_1402a5750*)(*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Allocate(0x18, 0, false);
        if (entry)
            entry->vtable = DAT_142c6ac98;
        else
            return 0;
        break;
    case 1:
    {
        ensureAllocator_1402a5750();
        PaletteEntry_1402a5750* palette = (PaletteEntry_1402a5750*)(*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Allocate(0x20, 0, false);
        if (palette)
        {
            palette->unk18 = 0xffffffff;
            palette->vtable = DAT_142c6acd8;
            palette->unk1c = 0xffff;
            entry = (TintEntryBase_1402a5750*)(palette);
        }
        else
            return 0;
        break;
    }
    case 2:
        ensureAllocator_1402a5750();
        entry = (TintEntryBase_1402a5750*)(*reinterpret_cast<MemoryManager*>(&DAT_1438cc980)).Allocate(0x18, 0, false);
        if (entry)
            entry->vtable = DAT_142c6ad18;
        else
            return 0;
        break;
    default:
        return 0;
    }

    entry->unk12 = 0;
    entry->index = index;
    entry->unk08 = 0;
    return entry;
}
}   // namespace f4m_1402a5750

// @f4 0x1402a5880
namespace f4m_1402a5880 {
struct Self_1402a5880 { char pad0[0x12]; uint8_t b; };
struct Stream_1402a5880 { char pad0[0x10]; char* p; };
void FUN_1402a5880(Self_1402a5880* self, Stream_1402a5880* st)
{
    unsigned char c = (unsigned char)*st->p;
    self->b = c;
    ++st->p;
    ((void (**)(Self_1402a5880*))(*(void***)self))[6](self);
}
}   // namespace f4m_1402a5880

// @f4 0x1402a58a0
namespace f4m_1402a58a0 {
// Does nothing (an empty override or callback).
void FUN_1402a58a0()
{
}
}   // namespace f4m_1402a58a0

// @f4 0x1402a58b0
namespace f4m_1402a58b0 {
// src: RTTI - BGSCharacterTint::MaskEntry, virtual function slot 5.
int FUN_1402a58b0()
{
	return 0;
}
}   // namespace f4m_1402a58b0

// @f4 0x1402a58c0
namespace f4m_1402a58c0 {
namespace BGSCharacterTint
{
    namespace Template { class Entry; }

    class Entry
    {
    public:
        virtual ~Entry();
        virtual void Load();
        virtual void Save() const;
        virtual Entry* Clone() const;
        virtual bool GetIsIdentical(const Entry& arCompare) const;
        virtual unsigned int GetType() const;

    protected:
        Template::Entry* pTemplate;
        const uint16_t usIDLink;
        uint8_t cTintingValue;

        bool HasSameType(const Entry& arCompare) const
        {
            const unsigned int compareType = arCompare.GetType();
            return GetType() == compareType ? true : false;
        }

        bool HasSameTint(const Entry& arCompare) const
        {
            return cTintingValue == arCompare.cTintingValue && usIDLink == arCompare.usIDLink;
        }
    };

    class MaskEntry : public Entry
    {
    protected:
        bool HasSameMask(const Entry& arCompare) const
        {
            bool identical = HasSameType(arCompare);
            if (identical)
                identical = HasSameTint(arCompare);
            return identical;
        }
    };

    class PaletteEntry : public MaskEntry
    {
    public:
        bool FUN_1402a58c0(const Entry& arCompare) const;

    private:
        uint32_t uiTintingColor;
        uint16_t usSwatchID;
    };
}

bool BGSCharacterTint::PaletteEntry::FUN_1402a58c0(const Entry& arCompare) const
{
    bool identical = HasSameMask(arCompare);
    if (identical)
    {
        const PaletteEntry& palette = static_cast<const PaletteEntry&>(arCompare);
        identical = uiTintingColor == palette.uiTintingColor && usSwatchID == palette.usSwatchID;
    }
    return identical;
}
}   // namespace f4m_1402a58c0

// @f4 0x1402a5950
namespace f4m_1402a5950 {
struct Cls_1402a5950 {
    void* vtable;
    uint8_t unk08[0xa];
    uint8_t unk12;
    uint8_t unk13[5];
    uint32_t unk18;
    uint16_t unk1c;
};

extern "C" void FUN_1402a5950(Cls_1402a5950* self, Cls_1402a5950* other)
{
    void** vtbl = *reinterpret_cast<void***>(other);
    reinterpret_cast<void(*)(Cls_1402a5950*)>(vtbl[5])(other);
    void** vtbl2 = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(Cls_1402a5950*)>(vtbl2[5])(self);
    self->unk12 = other->unk12;
    void** vtbl3 = *reinterpret_cast<void***>(other);
    uint32_t ebx = reinterpret_cast<uint32_t(*)(Cls_1402a5950*)>(vtbl3[5])(other);
    void** vtbl4 = *reinterpret_cast<void***>(self);
    uint32_t eax = reinterpret_cast<uint32_t(*)(Cls_1402a5950*)>(vtbl4[5])(self);
    if (eax == ebx) {
        self->unk18 = other->unk18;
        self->unk1c = other->unk1c;
    }
}
}   // namespace f4m_1402a5950

// @f4 0x1402a59c0
namespace f4m_1402a59c0 {
namespace BGSCharacterTint {
class PaletteEntry;
enum class EntryType : uint32_t { kMask, kPalette, kTexture, kUnknown };

// src: RTTI and the modding community virtual interface.
EntryType GetType(PaletteEntry*)
{
    return EntryType::kPalette;
}
}
}   // namespace f4m_1402a59c0

// @f4 0x1402a59d0
namespace f4m_1402a59d0 {
// addr: 0x1402a59d0
// src: PC_PDB_2019 0x1402a59d0
// src: public symbol name, PC_PDB_2019 0x1402a59d0

struct TintSwatch_1402a59d0
{
    uint8_t pad00[0x30];
    uint32_t color;
    uint8_t pad34[0xC];
    uint32_t flags;
};

struct TintSlot_1402a59d0
{
    TintSwatch_1402a59d0* swatch;
    uint8_t pad08[8];
    uint16_t id;
    uint8_t pad12[6];
};

// BGSCharacterTint::Template::Entry
struct TemplateEntry_1402a59d0
{
    virtual void V0();
    virtual float V1();
    uint8_t pad08[0x10];
    int type;
    uint8_t pad1C[0xC];
    uint32_t index;
    TintSlot_1402a59d0* slots;
    uint8_t pad38[8];
    uint32_t count;
};

// BGSCharacterTint::PaletteEntry
struct PaletteEntry_1402a59d0
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual int V5();
    uint8_t pad08[0x12 - 0x8];
    uint8_t alpha;
    uint8_t pad13[5];
    uint32_t uiTintingColor;
    uint16_t usSwatchID;
};

extern float DAT_142c4b7a8;

// BGSCharacterTint::PaletteEntry::SetFromTemplateDefault
void FUN_1402a59d0(PaletteEntry_1402a59d0* self, TemplateEntry_1402a59d0& t)
{
    int kind = 0;
    if (t.type >= 7) {
        kind = (t.type >= 0x15) + 1;
    }
    if (self->V5() != kind) return;

    self->alpha = (uint8_t)(uint32_t)(t.V1() * DAT_142c4b7a8);

    uint32_t color = 0xffffff;
    if (t.index < t.count) {
        TintSwatch_1402a59d0* s = t.slots[t.index].swatch;
        if (s) {
            if (s->flags & 2) color = 0;
            else color = s->color;
        }
    }
    self->uiTintingColor = color;

    uint16_t id = 0xffff;
    if (t.index < t.count) id = t.slots[t.index].id;
    self->usSwatchID = id;
}
}   // namespace f4m_1402a59d0

// @f4 0x1402a5b60
namespace f4m_1402a5b60 {
// addr: 0x1402a5b60
// src: reasoned

struct Cursor_1402a5b60
{
    uint8_t pad[0x10];
    uint8_t* position;
};

struct SubPayload_1402a5b60
{
    uint8_t first;
    uint8_t second;
};

struct Payload_1402a5b60
{
    uint8_t pad[0x18];
    uint8_t fields[4];
    SubPayload_1402a5b60 tail;
};

void FUN_1402a5b60(Payload_1402a5b60* payload, Cursor_1402a5b60* cursor)
{
    for (int i = 0; i < 4; ++i)
        payload->fields[i] = *cursor->position++;

    SubPayload_1402a5b60* tail = &payload->tail;
    tail->first = *cursor->position++;
    tail->second = *cursor->position++;
}
}   // namespace f4m_1402a5b60

// @f4 0x1402a5bd0
namespace f4m_1402a5bd0 {
namespace BGSCharacterTint {
class TextureSetEntry;
enum class EntryType : uint32_t { kMask, kPalette, kTexture, kUnknown };

// src: RTTI and the modding community virtual interface.
EntryType GetType(TextureSetEntry*)
{
    return EntryType::kTexture;
}
}
}   // namespace f4m_1402a5bd0

// @f4 0x1402a5be0
namespace f4m_1402a5be0 {
// Tears down an array: every element is visited by FUN_1402a8670 with an empty functor, the heap block is freed
// (the clear is inlined twice, once from the owner and once from the array), then the count and the allocator are
// destroyed through their placeholder destructors.
struct ElementDestroyer
{
	ElementDestroyer() {}
};

struct ArrayOwner_1402a5be0
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase m_base;                // 10

	void Clear()
	{
		if (m_allocator.data)
		{
			m_allocator.Deallocate();
			BSTArrayBase& base = m_base;
			base.size = 0;
		}
	}

	void FUN_1402a5be0();
};

void FUN_1402a8670(ArrayOwner_1402a5be0* a_array, const ElementDestroyer& a_functor);
void FUN_141b10fc0(BSTArrayBase* a_base);
void FUN_141b11250(BSTArrayHeapAllocator* a_allocator);

void ArrayOwner_1402a5be0::FUN_1402a5be0()
{
	FUN_1402a8670(this, ElementDestroyer());
	Clear();
	Clear();
	FUN_141b10fc0(&m_base);
	FUN_141b11250(&m_allocator);
}
}   // namespace f4m_1402a5be0

// @f4 0x1402a5d30
namespace f4m_1402a5d30 {
// addr: 0x1402a5d30
// src: reasoned

extern "C" bool FUN_1402a8e00(void* groups, void* pred);

struct Elem_1402a5d30
{
    uint8_t  unk00[0x1c];
    uint16_t id;
};

Elem_1402a5d30* FUN_1402a5d30(void* groups, uint16_t id)
{
    void* target = groups;
    Elem_1402a5d30* result = NULL;
    auto lambda = [&id, &result](Elem_1402a5d30* elem) -> bool
    {
        if (elem->id == id)
        {
            result = elem;
            return true;
        }
        return false;
    };
    auto pred = &lambda;
    FUN_1402a8e00(target, &pred);
    return result;
}
}   // namespace f4m_1402a5d30

// @f4 0x1402a5d80
namespace f4m_1402a5d80 {
// addr: 0x1402a5d80
// src: reasoned from callee traversal and stack layout

struct Arguments_1402a5d80
{
    int32_t* key;
    void**   result;
};

struct Object_1402a5d80;
void FUN_1402a88e0(Object_1402a5d80* object, Arguments_1402a5d80* const& arguments);

struct Object_1402a5d80
{
    void* FUN_1402a5d80(int32_t key);
};

void* Object_1402a5d80::FUN_1402a5d80(int32_t key)
{
    Object_1402a5d80* self = this;
    void* result = NULL;
    Arguments_1402a5d80 arguments = { &key, &result };
    FUN_1402a88e0(self, &arguments);
    return result;
}
}   // namespace f4m_1402a5d80

// @f4 0x1402a5dd0
namespace f4m_1402a5dd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void* FUN_1402a9940(void*, int, unsigned short);
void* FUN_1402a99d0(void*, int, unsigned short);
void* FUN_1402a9a80(void*, int, unsigned short);

void* FUN_1402a5dd0(int aeSlot, unsigned short ausID)
{
    int type = 0;
    if (aeSlot >= 7)
    {
        type = (aeSlot >= 0x15 ? 1 : 0) + 1;
    }
    switch (type)
    {
    case 0:
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        {
            void* result = FUN_141b0efd0(DAT_1438cc980, 0 + 0x30, 0, 0);
            if (result != 0)
            {
                return FUN_1402a9940(result, aeSlot, ausID);
            }
        }
        break;
    case 1:
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        {
            void* result = FUN_141b0efd0(DAT_1438cc980, 0 + 0x48, 0, 0);
            if (result != 0)
            {
                return FUN_1402a99d0(result, aeSlot, ausID);
            }
        }
        break;
    case 2:
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        {
            void* result = FUN_141b0efd0(DAT_1438cc980, 0 + 0x40, 0, 0);
            if (result != 0)
            {
                return FUN_1402a9a80(result, aeSlot, ausID);
            }
        }
        break;
    }
    return 0;
}
}   // namespace f4m_1402a5dd0

// @f4 0x1402a5f50
namespace f4m_1402a5f50 {
// Returns zero as a float.
float FUN_1402a5f50() { return 0.0f; }
}   // namespace f4m_1402a5f50

// @f4 0x1402a5f60
namespace f4m_1402a5f60 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_14072aae0(void*);

void FUN_1402a5f60(Object* apArg1)
{
    FUN_14072aae0(&apArg1->m10);
}
}   // namespace f4m_1402a5f60

// @f4 0x1402a5f70
namespace f4m_1402a5f70 {
extern "C" void* FUN_1402a5dd0(uint32_t a, uint16_t b, void* c);

struct Obj_1402a5f70 {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint16_t unk1c;
};

extern "C" void* FUN_1402a5f70(Obj_1402a5f70* self, void* arg)
{
    void* result = FUN_1402a5dd0(self->unk18, self->unk1c, arg);
    void** vtable = *reinterpret_cast<void***>(result);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[3]);
    fn(result, self);
    return result;
}
}   // namespace f4m_1402a5f70

// @f4 0x1402a5fb0
namespace f4m_1402a5fb0 {
// Forward declarations for types not in shared headers
struct TESCondition;

// Callee declarations
extern "C" void __fastcall FUN_141b42850(BSFixedString *dst, const BSFixedString *src);
extern "C" void __fastcall FUN_14072ac20(TESCondition **dst, TESCondition **src, void *unk);

// EntrySlot enum values from PDB
enum EntrySlot {
    Slot_Palettes_Start = 7,
    Slot_Textures_Start = 0x15
};

// BGSCharacterTint::Template::Entry layout from F4SE (offsets match disassembly)
struct Entry {
    void *vtable;              // 0x00
    BSFixedString name;        // 0x08
    TESCondition *conditions;  // 0x10
    uint32_t slot;             // 0x18
    uint16_t templateIndex;    // 0x1C
    uint8_t flags;             // 0x1E
    uint8_t pad1F;             // 0x1F
};

// BGSCharacterTint::Template::Entry::CopyData  // src: PDB 1.10.155
void __fastcall FUN_1402a5fb0(Entry *pThis, Entry *arCopy)
{
    int v2 = 0;
    EntrySlot eSlot = (EntrySlot)arCopy->slot;
    int v6 = 0;
    if (eSlot >= Slot_Palettes_Start) {
        v6 = (eSlot >= Slot_Textures_Start) + 1;
    }
    EntrySlot v7 = (EntrySlot)pThis->slot;
    if (v7 >= Slot_Palettes_Start) {
        v2 = (v7 >= Slot_Textures_Start) + 1;
    }
    if (v2 == v6) {
        FUN_141b42850(&pThis->name, &arCopy->name);
        uint8_t cFlags = arCopy->flags;
        pThis->flags = cFlags;
        FUN_14072ac20(&pThis->conditions, &arCopy->conditions, nullptr);
    }
}
}   // namespace f4m_1402a5fb0
