// src/f4staging/f4blk_140510000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <functional>
#include <string.h>
#include <stdint.h>

// @f4 0x140516360
namespace f4m_140516360 {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

class ExtraDataList;
class BSExtraData;
BSExtraData* GetOutfitItemExtraData(const ExtraDataList*);

class DynamicMemoryManagementPol;
template <class Char, int Size, class Policy> class BSStringT {
public:
    bool Set(const Char*, uint64_t);
};
class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol> {};
int FormatBSString(BSString*, const char*, ...);

class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t);

    struct Dispatch {
        void* precedingSlots[58];
        const char* (*GetName)(TESForm*);
    };
    Dispatch* dispatch;
    uint64_t formState;
    uint32_t formFlags;
    uint32_t formID;
};

class ExtraOutfitItem {
public:
    unsigned char extraData[0x18];
    uint32_t outfitID;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void FUN_141b41d40(BSFixedString*, const char*);
extern void FUN_142b57d10();
extern "C" int atexit(void (*callback)());

class DisplayInventoryFunctor {
public:
    BSContainer::ForEachResult operator()(const ExtraDataList& arExtra);

private:
    BSString OutfitString;
};

// src: PC_PDB_2019 0x140516360
BSContainer::ForEachResult DisplayInventoryFunctor::operator()(const ExtraDataList& arExtra)
{
    const ExtraOutfitItem* extra =
        reinterpret_cast<const ExtraOutfitItem*>(GetOutfitItemExtraData(&arExtra));
    uint32_t flags = DAT_1458d4178;
    if ((flags & 1) == 0) {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    const char* empty = DAT_1458d4170.QString();
    OutfitString.Set(empty, 0);
    if (extra) {
        TESForm* outfit = TESForm::GetFormByNumericID(extra->outfitID);
        if (outfit) {
            TESForm::Dispatch* dispatch = outfit->dispatch;
            uint32_t id = outfit->formID;
            const char* name = dispatch->GetName(outfit);
            FormatBSString(&OutfitString, " - Outfit '%s (%08X)'", name, id);
            return BSContainer::Continue;
        }
        FormatBSString(&OutfitString, " - Outfit 'MISSING (%08X)'", extra->outfitID);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140516360

// @f4 0x140516430
namespace f4m_140516430 {
// src: reasoned name. An entry keyed by its first field, followed by a chain of nodes.
class KeyedNodeEntry {
public:
    uint8_t FUN_1401a6c20(uint32_t index) const;  // a byte of the index-th node of the chain
    uint32_t FUN_1401a61d0() const;               // the sum of the chain's counts

    void* key;    // 00
    void* chain;  // 08
};

// src: reasoned name. A visitor that looks for the entry with its key and records what it found.
class FindKeyedEntryVisitor {
public:
    uint32_t FUN_140516430(KeyedNodeEntry* entry);

    void* key;          // 00
    bool found;         // 08
    uint8_t firstByte;  // 09
    uint16_t total;     // 0a
};

// On the entry with the key: records the first node's byte and the chain total, then stops the walk (0);
// otherwise asks for the next entry (1).
uint32_t FindKeyedEntryVisitor::FUN_140516430(KeyedNodeEntry* entry)
{
    if (entry->key == key) {
        found = true;
        firstByte = entry->FUN_1401a6c20(0);
        total = static_cast<uint16_t>(entry->FUN_1401a61d0());
        return 0;
    }
    return 1;
}
}   // namespace f4m_140516430

// @f4 0x140516780
namespace f4m_140516780 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140516780(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140516780

// @f4 0x1405167f0
namespace f4m_1405167f0 {
struct MemoryManager;
class BSFixedString;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// The stored callable of a std::function<void(BSFixedString&)> that lives on the game heap.
class FixedStringCallback : public std::_Func_base<void, BSFixedString&>
{
public:
    FixedStringCallback* FUN_1405167f0(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
FixedStringCallback* FixedStringCallback::FUN_1405167f0(uint32_t flags)
{
    this->std::_Func_base<void, BSFixedString&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1405167f0

// @f4 0x140516840
namespace f4m_140516840 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c9bd48;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140516840(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c9bd48;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140516840

// @f4 0x140516890
namespace f4m_140516890 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c632f8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140516890(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c632f8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140516890

// @f4 0x1405168e0
namespace f4m_1405168e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1416a5670(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1405168e0(void* object, uint32_t flags)
{
    FUN_1416a5670(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405168e0

// @f4 0x140516940
namespace f4m_140516940 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140516940(bool enable);
};

void NiCamera::FUN_140516940(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140516940

// @f4 0x140516970
namespace f4m_140516970 {
extern "C" void FUN_141b11be0(void* self);

struct FUN_140516970_Struct {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x3F8];
    uint32_t unk408;
};

extern "C" void FUN_140516970(FUN_140516970_Struct* self, uint8_t flag)
{
    void* ptr;
    if ((self->flags & 0x80000000U) != 0) {
        ptr = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        ptr = self->data;
    }
    if (ptr != nullptr) {
        if (flag != 0) {
            FUN_141b11be0(self);
        }
        self->unk408 = 0;
    }
}
}   // namespace f4m_140516970

// @f4 0x1405169b0
namespace f4m_1405169b0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1405169b0(bool enable);
};

void NiCamera::FUN_1405169b0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1405169b0

// @f4 0x1405169e0
namespace f4m_1405169e0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1405169e0(bool enable);
};

void NiCamera::FUN_1405169e0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1405169e0

// @f4 0x140516a10
namespace f4m_140516a10 {
// src: modding community (NiRefObject: virtual destructor, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

class ScrapHeap;

// src: reasoned name. A scrap-heap array of NiPointers: the allocator (heap, block, capacity) and the count at +0x18.
class ScrapPointerArray {
public:
    void FUN_141b114b0();  // returns the block to its scrap heap (the scrap allocator's Deallocate)
    void FUN_140516a10(bool freeMemory);

    ScrapHeap* heap;    // 00
    NiPointer* data;    // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Drops every element's reference, optionally gives the block back, and empties the array.
void ScrapPointerArray::FUN_140516a10(bool freeMemory)
{
    if (data) {
        NiPointer* item = data;
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            item[i].~NiPointer();
        }
        if (freeMemory) {
            FUN_141b114b0();
        }
        size = 0;
    }
}
}   // namespace f4m_140516a10

// @f4 0x140516ae0
namespace f4m_140516ae0 {
// src: modding community (NiRefObject: virtual destructor, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

// src: reasoned name. An array of NiPointers whose block sits at +8.
class NiPointerArray {
public:
    void FUN_140516ae0(uint32_t start, uint32_t count);

    void* unk00;      // 00
    NiPointer* data;  // 08
};

// Destroys count pointers from index start, dropping their references.
void NiPointerArray::FUN_140516ae0(uint32_t start, uint32_t count)
{
    NiPointer* item = data + start;
    for (uint32_t i = 0; i < count; ++i) {
        item[i].~NiPointer();
    }
}
}   // namespace f4m_140516ae0

// @f4 0x140516b30
namespace f4m_140516b30 {
extern uint64_t DAT_1458d0780;

void FUN_141b21fc0(uint64_t manager, uint32_t first, uint32_t second, uint8_t flag, uint32_t fourth);

void FUN_140516b30(const uint32_t& source, uint32_t second, uint8_t flag, uint32_t fourth)
{
    FUN_141b21fc0(DAT_1458d0780, source, second, flag, fourth);
}
}   // namespace f4m_140516b30

// @f4 0x140516cc0
namespace f4m_140516cc0 {
// src: modding community (TESForm; only the virtual table up to slot 0x2e is modelled)
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual bool PassesCollectTest() const;  // slot 0x2e (reasoned name: the visitor keeps the forms it accepts)
};

// src: RTTI .?AVTESImageSpaceModifier@@ (a TESForm)
class TESImageSpaceModifier : public TESForm {
};

TESForm* FUN_140152c90(uint32_t formID);  // looks a form up by its id

extern bool DAT_1436e95e9;                   // set once the game data is loaded
extern TESImageSpaceModifier* DAT_1459d66f0;  // the cached modifier

// src: reasoned name. Returns the image space modifier with form id 0x162, looked up once and cached; null while
// the game data is not loaded.
TESImageSpaceModifier* FUN_140516cc0()
{
    if (!DAT_1436e95e9) {
        return 0;
    }
    if (!DAT_1459d66f0) {
        DAT_1459d66f0 = dynamic_cast<TESImageSpaceModifier*>(FUN_140152c90(0x162));
    }
    return DAT_1459d66f0;
}
}   // namespace f4m_140516cc0

// @f4 0x140516d70
namespace f4m_140516d70 {
// src: reasoned name. An entry found by its name, which it keeps at +0x10.
struct NamedEntry {
    char unk00[0x10];
    const char* name;  // 10
};

// src: modding community (BSSimpleList: an inline head node; an empty list has no item and no next node)
struct NamedEntryNode {
    NamedEntry* item;      // 00
    NamedEntryNode* next;  // 08
};

// src: reasoned name. An owner with a list of named entries at +0x118.
class NamedEntryOwner {
public:
    NamedEntry* FUN_140516d70(const char* name);

    char unk000[0x118];
    NamedEntryNode entries;  // 118
};

// Returns the entry whose name equals name (case-insensitive), or null.
NamedEntry* NamedEntryOwner::FUN_140516d70(const char* name)
{
    NamedEntry* found = 0;
    if (name) {
        for (NamedEntryNode* node = &entries; node && (node->next || node->item); node = node->next) {
            NamedEntry* entry = node->item;
            if (_stricmp(entry->name, name) == 0) {
                found = entry;
                break;
            }
        }
    }
    return found;
}
}   // namespace f4m_140516d70

// @f4 0x140516e20
namespace f4m_140516e20 {
struct DispatchView140516e20 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void FUN_141b10d50(void* storage, const DispatchView140516e20* view, uint32_t index, uint32_t width);

void FUN_140516e20(void* self, uint32_t index)
{
    DispatchView140516e20 view = { DAT_142c4a948, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_140516e20

// @f4 0x140516f50
namespace f4m_140516f50 {
// FUN_140516f50: the pointer at +0xF8 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_140516f50 {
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
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    void*    value;  // F8
};

Inner_140516f50* FUN_14006b1f0();

void* FUN_140516f50()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_140516f50
