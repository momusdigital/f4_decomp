// src/f4staging/f4blk_140d10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>

// @f4 0x140d1c040
namespace f4m_140d1c040 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d1c040(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d1c040

// @f4 0x140d1c060
namespace f4m_140d1c060 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d1c060(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d1c060

// @f4 0x140d1c0d0
namespace f4m_140d1c0d0 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t FUN_140d1c0d0(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_140d1c0d0

// @f4 0x140d1c1b0
namespace f4m_140d1c1b0 {
// src: reasoned name; searches indirect pointer storage from a supplied index.
unsigned int FindIndirectPointerEntry(void* array, void* const* value, unsigned int start)
{
    char* state = static_cast<char*>(array);
    unsigned int result = 0xffffffffu;
    for (unsigned int index = start;
         index < *reinterpret_cast<unsigned int*>(state + 0x18) && result == 0xffffffffu; ++index) {
        if ((*reinterpret_cast<void***>(state + 8))[index] == *value)
            result = index;
    }
    return result;
}
}   // namespace f4m_140d1c1b0

// @f4 0x140d1c200
namespace f4m_140d1c200 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_140d1c200(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140d1c200

// @f4 0x140d1c360
namespace f4m_140d1c360 {
struct Element
{
    uint8_t unknown000[0x20];
};

class Visitor
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_140d1c360(Visitor* visitor) const;

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140d1c360(Visitor* visitor) const
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->unknown008(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140d1c360

// @f4 0x140d1c3d0
namespace f4m_140d1c3d0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140d1c3d0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// What an armor addon points to at 0x208.
class Unknown140d1c3d0Item;

// An armor addon form; the collected pointer sits at 0x208.  src: PC_PDB_2019 (TESObjectARMA)
class Unknown140d1c3d0Addon {
public:
    virtual ~Unknown140d1c3d0Addon();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    Unknown140d1c3d0Item* item;
};

// A form and its instance data.  src: PC_PDB_2019 (BGSObjectInstance)
struct BGSObjectInstance {
    void* object;
    void* instanceData;
};

// An equipped object of a biped.  src: PC_PDB_2019 (BIPOBJECT)
struct BIPOBJECT {
    BGSObjectInstance Parent;
    void* pModExtra;
    Unknown140d1c3d0Addon* pArmorAddon;
    void* pPart;
    void* pSkinTexture;
    void* spPartClone;
    void* HandleList;
    void* spObjectGraphManager;
    void* spHitEffect;
    bool bSkinned;
};

// A BSScrapArray of item pointers.
struct Unknown140d1c3d0Array {
    uint32_t GetItemIndex(Unknown140d1c3d0Item* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < base.size && index == (uint32_t)-1; ++i) {
            if (static_cast<Unknown140d1c3d0Item**>(allocator.data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The lambda's capture: the array, by reference.
struct Unknown140d1c3d0Lambda {
    Unknown140d1c3d0Array* items;
};

// The objects a biped wears.  src: PC_PDB_2019 (BipedAnim)
class BipedAnim {
public:
    // BipedAnim::ForEachBipedObject<lambda>  src: PC_PDB_2019 0x140d1c3d0
    void FUN_140d1c3d0(const Unknown140d1c3d0Lambda& visitor) const;

    uint32_t refCount;
    void* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    uint32_t hActorRef;
};

// Collects, once each, what the armor addons of the worn objects point to.
void BipedAnim::FUN_140d1c3d0(const Unknown140d1c3d0Lambda& visitor) const
{
    for (uint32_t i = 0; i < 44; ++i) {
        const BIPOBJECT& bipObject = object[i];
        if (bipObject.pArmorAddon) {
            Unknown140d1c3d0Item* item = bipObject.pArmorAddon->item;
            if (item) {
                Unknown140d1c3d0Array* items = visitor.items;
                if (items->GetItemIndex(item) == (uint32_t)-1) {
                    Unknown140d1c3d0Functor functor;
                    functor.vtable = DAT_142c49db8;
                    functor.allocator = &items->allocator;
                    uint32_t index = items->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), items->allocator.capacity, sizeof(Unknown140d1c3d0Item*));
                    functor.vtable = DAT_142c496c8;
                    if (index != (uint32_t)-1) {
                        Unknown140d1c3d0Item** slot = static_cast<Unknown140d1c3d0Item**>(items->allocator.data) + index;
                        if (slot) {
                            *slot = item;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140d1c3d0

// @f4 0x140d1c4c0
namespace f4m_140d1c4c0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

// BSFixedString::QString (the shared header does not declare it)
const char* FUN_141b41fe0(const BSFixedString* apString);

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

namespace
{
    // Finds the form whose editor ID is the name (case ignored).
    // src: PC_PDB_2019 (anonymous FindImpactEffectFunctor)
    struct FindImpactEffectFunctor
    {
        BSContainer::ForEachResult operator()(TESForm* apForm)
        {
            if (apForm)
            {
                const char* pName = FUN_141b41fe0(&sName);
                if (!_stricmp(pName, apForm->GetFormEditorID()))
                {
                    pFound = apForm;
                    return BSContainer::kStop;
                }
            }
            return BSContainer::kContinue;
        }

        BSFixedString sName;   // 0x00
        TESForm* pFound;       // 0x08
    };
}

class TESObjectList;

// src: PC_PDB_2019 (TESDataHandler: its forms by type from 0x68, 159 arrays)
class TESDataHandler
{
public:
    // Calls the functor on every form of a type until it asks to stop.
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    char cData00[0x60];
    TESObjectList* pObjectList;           // 0x60
    BSTArray<TESForm*> pFormArrayA[159];  // 0x68
};

// src: PC_PDB_2019 0x140d1c4c0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& rForms = pFormArrayA[aeType];
    for (BSTArray<TESForm*>::iterator it = rForms.begin(), itEnd = rForms.end(); it != itEnd; ++it)
    {
        if (arFunc(*it) == BSContainer::kStop)
            break;
    }
}

template void TESDataHandler::ForEachFormOfType<FindImpactEffectFunctor>(ENUM_FORM_ID aeType, FindImpactEffectFunctor& arFunc);
}   // namespace f4m_140d1c4c0

// @f4 0x140d1c570
namespace f4m_140d1c570 {
// Stand-in for the object initialised here (its fields are anonymous in the
// game's type information).
struct UnkObject_140d10000 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void FUN_141b10d00(void*);

UnkObject_140d10000* FUN_140d1c570(UnkObject_140d10000* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    FUN_141b10d00(&obj->unk18);
    return obj;
}
}   // namespace f4m_140d1c570

// @f4 0x140d1c5a0
namespace f4m_140d1c5a0 {
// Object whose fields are anonymous in the game's type information.
struct UnkObject_140d1c5a0 {
    void* unk00;      // +0x00
    void* unk08;      // +0x08
    uint32_t unk10;   // +0x10
    void* unk18;      // +0x18
};

extern void FUN_141b10d00(void*);

UnkObject_140d1c5a0* FUN_140d1c5a0(UnkObject_140d1c5a0* obj)
{
    obj->unk00 = 0;
    obj->unk08 = 0;
    obj->unk10 = 0;
    FUN_141b10d00(&obj->unk18);
    return obj;
}
}   // namespace f4m_140d1c5a0

// @f4 0x140d1c5d0
namespace f4m_140d1c5d0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor18ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x18);
    return fields;
}
}   // namespace f4m_140d1c5d0

// @f4 0x140d1c6e0
namespace f4m_140d1c6e0 {
void FUN_141b41d40(void*);

void* FUN_140d1c6e0(void* apArg1)
{
    FUN_141b41d40(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace f4m_140d1c6e0

// @f4 0x140d1c720
namespace f4m_140d1c720 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140d1c720();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140d1c720()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140d1c720

// @f4 0x140d1c750
namespace f4m_140d1c750 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140d1c750();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140d1c750()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140d1c750

// @f4 0x140d1c780
namespace f4m_140d1c780 {
struct BGSImpactManager_SoundHandlePool_HandleEntry;  // BGSImpactManager::SoundHandlePool::HandleEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>
struct BGSImpactManager_SoundHandlePool_HandleEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140d1c780();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSImpactManager_SoundHandlePool_HandleEntryArray::FUN_140d1c780()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140d1c780

// @f4 0x140d1c830
namespace f4m_140d1c830 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140d1c830(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140d1c830

// @f4 0x140d1c9e0
namespace f4m_140d1c9e0 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* _Str1, const char* _Str2);

// src: PC_PDB_2019 (TESForm vtable slot 58 is GetFormEditorID). Only the slot this function calls is named;
// the earlier slots keep the layout.
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual const char* GetFormEditorID() const;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace
{
// src: PC_PDB_2019 (finds the form whose editor ID is the wanted name)
class FindImpactEffectFunctor
{
public:
    BSContainer::ForEachResult operator()(TESForm* apForm);

    BSFixedString strEditorID;   // 00
    TESForm* pFoundForm;         // 08
};

// src: PC_PDB_2019 0x140d1c9e0
BSContainer::ForEachResult FindImpactEffectFunctor::operator()(TESForm* apForm)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const char* pWantedID = strEditorID.QString();
    if (_stricmp(pWantedID, apForm->GetFormEditorID()) == 0)
    {
        pFoundForm = apForm;
        eResult = BSContainer::kStop;
    }
    return eResult;
}
}
}   // namespace f4m_140d1c9e0

// @f4 0x140d1ca50
namespace f4m_140d1ca50 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_140d1ca50(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140d1ca50

// @f4 0x140d1cab0
namespace f4m_140d1cab0 {
// The same machine code as BSTArray<CombatTargetArc,BSTArrayHeapAllocator>::Add(CombatTargetArc&&) (0x14109c230); the declarations below are named after that copy's types.

// CombatTargetArc
struct CombatTargetArc {
    CombatTargetArc(const CombatTargetArc& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140d1cab0(CombatTargetArc&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t CombatTargetArcArray::FUN_140d1cab0(CombatTargetArc&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatTargetArc));
    new (&static_cast<CombatTargetArc*>(data)[index]) CombatTargetArc(static_cast<CombatTargetArc&&>(item));
    return index;
}
}   // namespace f4m_140d1cab0

// @f4 0x140d1cb50
namespace f4m_140d1cb50 {
// src: PC_PDB_2019 0x140d1cb50
// Appends a copy of a collision-sound history item to the impact manager's circular list, creating the list's
// sentinel node first when needed. False when an allocation fails.

extern char DAT_1438cc980[];          // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (BSTListNode<T>)
template <class T>
class BSTListNode
{
public:
    BSTListNode* pNext;   // 00
    BSTListNode* pPrev;   // 08
    T Item;               // 10
};

// src: PC_PDB_2019 (BSTListHeapAllocator<T>)
template <class T>
class BSTListHeapAllocator
{
public:
    BSTListNode<T>* AllocateNode()
    {
        return (BSTListNode<T>*)MemoryManager::GetSingleton().Allocate(sizeof(BSTListNode<T>), 0, false);
    }
};

// src: PC_PDB_2019 (BSTList<T, Allocator>)
template <class T, template <class> class Allocator>
class BSTList : public Allocator<T>
{
public:
    bool AddBack(const T& aValue);

private:
    bool CreateList()
    {
        pList = this->AllocateNode();
        if (pList)
        {
            pList->pNext = pList;
            pList->pPrev = pList;
        }
        return pList != 0;
    }

    BSTListNode<T>* CreateNode(const T& aValue)
    {
        BSTListNode<T>* pNode = this->AllocateNode();
        if (pNode)
            new (&pNode->Item) T(aValue);
        return pNode;
    }

    BSTListNode<T>* pList;   // 00
};

template <class T, template <class> class Allocator>
bool BSTList<T, Allocator>::AddBack(const T& aValue)
{
    bool bAdded = false;
    if (pList || CreateList())
    {
        BSTListNode<T>* pNode = CreateNode(aValue);
        if (pNode)
        {
            pNode->pNext = pList;
            pNode->pPrev = pList->pPrev;
            pList->pPrev->pNext = pNode;
            pList->pPrev = pNode;
            bAdded = true;
        }
    }
    return bAdded;
}

namespace BGSImpactManager
{
    // src: PC_PDB_2019 (BGSImpactManager::CollisionSoundHistoryItem)
    struct CollisionSoundHistoryItem
    {
        unsigned int MType1;                   // 00
        unsigned int MType2;                   // 04
        unsigned __int64 uiLastCollisionTime;  // 08
    };
}

template bool BSTList<BGSImpactManager::CollisionSoundHistoryItem, BSTListHeapAllocator>::AddBack(
    const BGSImpactManager::CollisionSoundHistoryItem& aValue);
}   // namespace f4m_140d1cb50

// @f4 0x140d1cc40
namespace f4m_140d1cc40 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_140d1cc40();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140d1cc40()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140d1cc40

// @f4 0x140d1cc80
namespace f4m_140d1cc80 {
struct BGSImpactManager_SoundHandlePool_HandleEntry;  // BGSImpactManager::SoundHandlePool::HandleEntry

// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>
struct BGSImpactManager_SoundHandlePool_HandleEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSImpactManager_SoundHandlePool_HandleEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSImpactManager::SoundHandlePool::HandleEntry) */);
}
}   // namespace f4m_140d1cc80

// @f4 0x140d1ccc0
namespace f4m_140d1ccc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140d1ccc0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, 32, 0, false);
}
}   // namespace f4m_140d1ccc0

// @f4 0x140d1cd20
namespace f4m_140d1cd20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140d1cd20(bool enable);
};

void NiCamera::FUN_140d1cd20(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140d1cd20

// @f4 0x140d1cd50
namespace f4m_140d1cd50 {
struct BGSImpactManagerDebugDatum;  // BGSImpactManagerDebugDatum

// BSTArray<BGSImpactManagerDebugDatum, BSTArrayHeapAllocator>
struct BGSImpactManagerDebugDatumArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSImpactManagerDebugDatumArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d1cd50

// @f4 0x140d1cd80
namespace f4m_140d1cd80 {
struct BGSImpactManager_SoundHandlePool_HandleEntry;  // BGSImpactManager::SoundHandlePool::HandleEntry

// BSTArray<BGSImpactManager::SoundHandlePool::HandleEntry, BSTArrayHeapAllocator>
struct BGSImpactManager_SoundHandlePool_HandleEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSImpactManager_SoundHandlePool_HandleEntryArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140d1cd80

// @f4 0x140d1cdb0
namespace f4m_140d1cdb0 {
struct Entry_140d1cdb0
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner_140d1cdb0
{
    Entry_140d1cdb0* entries;
};

void FUN_140d1cdb0(Owner_140d1cdb0* owner, uint32_t index, uint32_t count)
{
    Entry_140d1cdb0* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
        {
            entry->unk00 = 0;
            entry->unk08 = 0;
            entry->unk10 = 0;
            entry->unk18 = 0;
        }
        ++entry;
    }
}
}   // namespace f4m_140d1cdb0

// @f4 0x140d1cdf0
namespace f4m_140d1cdf0 {
struct FUN_140d1cdf0_Target
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" void FUN_140d1cdf0(FUN_140d1cdf0_Target* self, void* val_rdx)
{
    FUN_140d1cdf0_Target* target = (FUN_140d1cdf0_Target*)((uintptr_t)self + 0x10);
    if (target != nullptr)
    {
        void* rdx_val0 = *(void**)val_rdx;
        target->unk00 = (uint64_t)rdx_val0;
        void* rdx_val8 = *(void**)((uint8_t*)val_rdx + 0x8);
        target->unk08 = (uint64_t)rdx_val8;
    }
}
}   // namespace f4m_140d1cdf0

// @f4 0x140d1ce10
namespace f4m_140d1ce10 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct List_140d1ce10 {
    void** head;
};

extern "C" bool FUN_140d1ce10(List_140d1ce10* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* p = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
    self->head = (void**)p;
    if (p != nullptr) {
        *(void**)p = p;
        void* q = self->head;
        *(void**)((uint8_t*)q + 8) = q;
    }
    return self->head != nullptr;
}
}   // namespace f4m_140d1ce10

// @f4 0x140d1ce70
namespace f4m_140d1ce70 {
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct CollisionSoundHistoryItem
{
    uint64_t uiData0;
    uint64_t uiData1;
};

struct HistoryNode
{
    HistoryNode* pNext;
    HistoryNode* pPrev;
    CollisionSoundHistoryItem kItem;
};

struct HistoryList
{
    HistoryNode* FUN_140d1ce70(const CollisionSoundHistoryItem& aP0);
};

HistoryNode* HistoryList::FUN_140d1ce70(const CollisionSoundHistoryItem& aP0)
{
    HistoryNode* pNode = (HistoryNode*)MemoryManager::GetSingleton().Allocate(sizeof(HistoryNode), 0, false);
    if (pNode)
        new (&pNode->kItem) CollisionSoundHistoryItem(aP0);
    return pNode;
}
}   // namespace f4m_140d1ce70

// @f4 0x140d1ced0
namespace f4m_140d1ced0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140d1ced0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140d1ced0

// @f4 0x140d1cf40
namespace f4m_140d1cf40 {
// Does nothing (an empty override or callback).
void FUN_140d1cf40()
{
}
}   // namespace f4m_140d1cf40

// @f4 0x140d1cf50
namespace f4m_140d1cf50 {
void* FUN_140d1cf50(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_140d1cf50

// @f4 0x140d1cf60
namespace f4m_140d1cf60 {
float FUN_140d1cf60(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa8);
}
}   // namespace f4m_140d1cf60

// @f4 0x140d1cf70
namespace f4m_140d1cf70 {
float FUN_140d1cf70(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}
}   // namespace f4m_140d1cf70

// @f4 0x140d1cf80
namespace f4m_140d1cf80 {
float FUN_140d1cf80(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa0);
}
}   // namespace f4m_140d1cf80

// @f4 0x140d1cf90
namespace f4m_140d1cf90 {
// Returns the float at offset 0x50 of the object, its twenty-first float slot.
float FUN_140d1cf90(float* fields)
{
    return fields[20];
}
}   // namespace f4m_140d1cf90

// @f4 0x140d1cfa0
namespace f4m_140d1cfa0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
};
int FUN_140d1cfa0(const UnknownRecord* record)
{
    return record->unk54;
}
}   // namespace f4m_140d1cfa0

// @f4 0x140d1cfb0
namespace f4m_140d1cfb0 {
struct UnkObject {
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
    void* unk78;
};

void* FUN_140d1cfb0(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_140d1cfb0

// @f4 0x140d1cfc0
namespace f4m_140d1cfc0 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_140d1cfc0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140d1cfc0

// @f4 0x140d1cfd0
namespace f4m_140d1cfd0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140d1cfd0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140d1cfd0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 24);
}
}   // namespace f4m_140d1cfd0
