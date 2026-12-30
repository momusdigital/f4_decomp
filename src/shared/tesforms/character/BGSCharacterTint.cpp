// Functions of shared/tesforms/character/BGSCharacterTint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <float.h>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "shared/ColorValue.h"
#include "shared/DatabaseHandles.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/InitObject.h"
#include "shared/Interface.h"
#include "shared/ManagedObject.h"
#include "shared/Member10_Object.h"
#include "shared/Member20_Object.h"
#include "shared/Member8_Object.h"
#include "shared/PolymorphicObject.h"
#include "shared/ScatterTable.h"
#include "shared/SortedRange.h"
#include "shared/TableEntry.h"
#include "shared/BGSLocalizedString.h"
#include "shared/FixedString.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/TESCondition.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/TESConditionItem.h"
#include "types/BGSColorForm.h"
#include "types/FORM.h"
#include "enums/BGSCharacterTint.h"
#include "enums/BSContainer.h"

// @f4 0x1402a44c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCharacterTint_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSCharacterTint_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSCharacterTint_lambda_3917b636_operator_call

// @f4 0x1402a4510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCharacterTint_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSCharacterTint_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSCharacterTint_lambda_4b841932_operator_call

// @f4 0x1402a4560  shared/tesforms/character/BGSCharacterTint.cpp:70
int BGSCharacterTint_GetEntryType(int x)
{
    if (x < 7) return 0;
    return 1 + (x >= 0x15);
}

// @f4 0x1402a4580  shared/tesforms/character/BGSCharacterTint.cpp:84
// Compares two 32-bit keys for equality.
bool BGSCharacterTint_CheckTypes(unsigned int left, unsigned int right)
{
    return left == right;
}

// @f4 0x1402a4590  shared/tesforms/character/BGSCharacterTint.cpp:62
extern const char* const BGSCharacterTint_ppSlotNamesA[26];

// src: the tint category table includes Forehead mask, Lip color and Eyeliner.
const char* GetFaceTintCategoryName(int category)
{
    return category < 26 ? BGSCharacterTint_ppSlotNamesA[category] : 0;
}

// @f4 0x1402a45b0  shared/tesforms/character/BGSCharacterTint.cpp:305
namespace ns_BGSCharacterTint_Entries_Add {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};

extern bool BSTArrayBase_InsertUninitialized(
    BSTArrayBase* apArray,
    const BSTArrayBase::IAllocatorFunctor& arAllocator,
    void* apItems,
    uint32_t auiCapacity,
    uint32_t auiIndex,
    uint32_t auiItemSize);

template <typename T, typename Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* ptr;
        const_iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }
    };

    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return this->data[auiIndex]; }

    void Insert(uint32_t auiIndex, const T& arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        if (auiIndex >= size) {
            uint32_t uiAdded = AddUninitialized(functor, this->capacity, (uint32_t)sizeof(T));
            if (uiAdded != 0xffffffffu) {
                new (&static_cast<T*>(this->data)[uiAdded]) T(arItem);
            }
        } else {
            if (BSTArrayBase_InsertUninitialized(this, functor, this->data, this->capacity, auiIndex, (uint32_t)sizeof(T))) {
                new (&static_cast<T*>(this->data)[auiIndex]) T(arItem);
            }
        }
    }
};

namespace BGSCharacterTint {
    namespace Template {
        class Entry {
        public:
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint32_t unk18;
            uint16_t usID;
        };

        class Group {
        public:
            uint64_t unk00;
            uint64_t unk08;
            BSTArray<Entry*> EntriesA;
        };

        class Groups {
        public:
            BSTArray<Group*> GroupsA;
        };
    }

    class Entry {
    public:
        virtual ~Entry();
        Template::Entry* pTemplate;
        const uint16_t usIDLink;
        uint8_t cTintingValue;
    };

    class Entries {
    public:
        BSTArray<Entry*> EntriesA;

        void Add(Entry* apEntry, Template::Groups const* apSortTemplate);
    };
}

// src: PC_PDB_2019 0x1402a45b0
void BGSCharacterTint::Entries::Add(
    BGSCharacterTint::Entry* apEntry,
    BGSCharacterTint::Template::Groups const* apSortTemplate)
{
    uint32_t uiCount = EntriesA.size;
    uint32_t uiEntryIdx = 0;
    uint32_t uiInsertIdx = uiCount;

    if (apSortTemplate != 0) {
        BSTArray<Template::Group*>::const_iterator itGroup = apSortTemplate->GroupsA.begin();
        BSTArray<Template::Group*>::const_iterator itGroupEnd = apSortTemplate->GroupsA.end();
        for (; itGroup != itGroupEnd; ++itGroup) {
            Template::Group* pGroup = *itGroup;
            ForEachResult eContinue = kContinue;
            BSTArray<Template::Entry*>::const_iterator itEntry = pGroup->EntriesA.begin();
            BSTArray<Template::Entry*>::const_iterator itEntryEnd = pGroup->EntriesA.end();
            for (; itEntry != itEntryEnd; ++itEntry) {
                uint16_t usTemplateID = (*itEntry)->usID;
                if (apEntry->usIDLink == usTemplateID) {
                    uiInsertIdx = uiEntryIdx;
                    eContinue = kAbort;
                } else if (uiEntryIdx < uiCount && EntriesA[uiEntryIdx]->usIDLink == usTemplateID) {
                    ++uiEntryIdx;
                }
            }
            if (eContinue != kContinue) {
                break;
            }
        }
    }

    EntriesA.Insert(uiInsertIdx, apEntry);
}
}   // namespace ns_BGSCharacterTint_Entries_Add

// @f4 0x1402a4740  shared/tesforms/character/BGSCharacterTint.cpp:339
namespace ns_BGSCharacterTint_Entries_CopyFrom {
template <class T> class BSTArray;

// A character's tint entries.  src: modding community (F4SE BGSCharacterTint)
namespace BGSCharacterTint {
struct Entry;
}

typedef BSTArray<BGSCharacterTint::Entry*> TintArray;

// Copies each tint entry into the destination list.  src: modding community (F4SE GameCustomization)
struct CopyTintFunctor {
    TintArray* destination;
};

void BGSCharacterTint_Entries_Clear(TintArray* tints);
void BSTArray_ForEach_lambda_55a838d7(TintArray* tints, CopyTintFunctor& functor);

// Replaces the destination's tints with copies of the source's.  src: modding community (F4SE 0.6.23)
void CopyCharacterTints(TintArray* destination, TintArray* arEntries)
{
    BGSCharacterTint_Entries_Clear(destination);
    CopyTintFunctor functor = { destination };
    BSTArray_ForEach_lambda_55a838d7(arEntries, functor);
}
}   // namespace ns_BGSCharacterTint_Entries_CopyFrom

// @f4 0x1402a4780  shared/tesforms/character/BGSCharacterTint.cpp:353
namespace ns_BGSCharacterTint_Entries_GetEntryByID {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const
    {
        if (!size)
            return nullptr;
        return static_cast<const T*>(data);
    }

    const T* end() const
    {
        if (!size)
            return nullptr;
        return static_cast<const T*>(data) + size;
    }
};

namespace BGSCharacterTint {
namespace Template {
class Entry;
}

// src: modding community (CommonLibF4)
class Entry {
public:
    virtual ~Entry();

    Template::Entry* templateEntry;
    unsigned short idLink;
    unsigned char tintingValue;
};

class Entries {
public:
    Entry* GetEntryByID(unsigned short id) const;

    BSTArray<Entry*> entriesA;
};

// src: PC_PDB_2019 0x1402a4780
Entry* Entries::GetEntryByID(unsigned short ausID) const
{
    Entry* const* entry = entriesA.begin();
    Entry* const* end = entriesA.end();
    Entry* result = nullptr;
    for (; entry != end; ++entry) {
        Entry* tint = *entry;
        if (tint->idLink == ausID) {
            result = tint;
            break;
        }
    }
    return result;
}
}
}   // namespace ns_BGSCharacterTint_Entries_GetEntryByID

// @f4 0x1402a47d0  shared/tesforms/character/BGSCharacterTint.cpp:370
namespace ns_BGSCharacterTint_Entries_GetFirstEntryForSlot {
// addr: 0x1402a47d0
// src: public symbol name, PC_PDB_2019 0x1402a47d0 (BGSCharacterTint::Entries::GetFirstEntryForSlot)
// Returns the first tint entry whose template entry is in the requested slot and whose value is above zero.

extern "C" {
void BSTArray_ForEach_lambda_e19177ee(void* apGroups, void* apFunctor);
}

enum EntrySlot {
    kEntrySlotFirst = 0
};

class TemplateEntry {
public:
    void* pVTable;                 // +0x00
    void* pUnk08;                  // +0x08
    uint32_t uiUnk10;              // +0x10
    uint32_t uiUnk14;              // +0x14
    EntrySlot eSlot;     // +0x18
};

class TemplateGroups;

class Entry {
public:
    void* pVTable;                 // +0x00
    TemplateEntry* pTemplate; // +0x08
    const unsigned short usIDLink; // +0x10
    unsigned char cTintingValue;   // +0x12
};

template <class T>
struct LocalBSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? nullptr : (T*)data; }
    T* end() const { return empty() ? nullptr : (T*)data + size; }
};

struct FindContext {
    const unsigned short* pID;                      // +0x00
    TemplateEntry** ppTemplateEntry;      // +0x08
};

struct FindWrapper {
    FindContext* pContext; // +0x00
};

class Entries {
public:
    Entry* BGSCharacterTint_Entries_GetFirstEntryForSlot(const TemplateGroups* apTemplate, EntrySlot aeSlot) const;

    LocalBSTArray<Entry*> EntriesA; // +0x00
};

Entry* Entries::BGSCharacterTint_Entries_GetFirstEntryForSlot(const TemplateGroups* apTemplate, EntrySlot aeSlot) const
{
    Entry* pResult = nullptr;
    Entry** pCur = EntriesA.begin();
    Entry** pEnd = EntriesA.end();
    if (pCur != pEnd)
    {
        FindContext context;
        FindWrapper wrapper;
        wrapper.pContext = &context;
        for (; pCur != pEnd; ++pCur)
        {
            Entry* pEntry = *pCur;
            unsigned short usIDLink = pEntry->usIDLink;
            TemplateEntry* pTemplateEntry = nullptr;
            context.pID = &usIDLink;
            context.ppTemplateEntry = &pTemplateEntry;
            BSTArray_ForEach_lambda_e19177ee(const_cast<TemplateGroups*>(apTemplate), &wrapper);

            if (pTemplateEntry != nullptr && pTemplateEntry->eSlot == aeSlot)
            {
                if (static_cast<float>(pEntry->cTintingValue) * 0.01f > 0.0f)
                {
                    pResult = pEntry;
                    break;
                }
            }
        }
    }
    return pResult;
}
}   // namespace ns_BGSCharacterTint_Entries_GetFirstEntryForSlot

// @f4 0x1402a48e0  shared/tesforms/character/BGSCharacterTint.cpp:387
namespace ns_BGSCharacterTint_Entries_MakeContiguous {
// Creates the entry collection for the owner.  src: traced callee
extern "C" void* BGSCharacterTint_Entries_GetFirstEntryForSlot(void* self, void* container, uint32_t mode);

// Walks the collection and invokes the visitor.  src: traced callee
extern "C" void BSTArray_ForEach_lambda_c2be6e5a(void* container, void* visitor);

// Applies the collection back to the owner.  src: traced callee
extern "C" void BGSCharacterTint_Entries_Sort(void* self, void* container);

// The visitor closure: the owner and the success flag.  src: reasoned name
struct Visitor {
    void* self;   // 0x00
    bool* flag;   // 0x08
};

// Rebuilds the owner's collection from the given one.
// src: reasoned name
void BGSCharacterTint_Entries_MakeContiguous(void* self, void* container)
{
    if (container == NULL)
        return;

    void* created = BGSCharacterTint_Entries_GetFirstEntryForSlot(self, container, BGSCharacterTint::Slot_Brow);
    bool flag = created != NULL;

    Visitor visitor;
    visitor.self = self;
    visitor.flag = &flag;

    void* wrapper = &visitor;
    BSTArray_ForEach_lambda_c2be6e5a(container, &wrapper);
    BGSCharacterTint_Entries_Sort(self, container);
}
}   // namespace ns_BGSCharacterTint_Entries_MakeContiguous

// @f4 0x1402a4950  shared/tesforms/character/BGSCharacterTint.cpp:414
void BSTArray_ConditionalRemove_lambda_40579570(void*, void*, int);

void BGSCharacterTint_Entries_MakeMinimal(void* apArg1, void* apArg2)
{
    void* first = apArg1;
    apArg1 = (void*)&apArg2;
    BSTArray_ConditionalRemove_lambda_40579570(first, &apArg1, 0);
}

// @f4 0x1402a4d40  shared/tesforms/character/BGSCharacterTint.cpp:465
namespace ns_BGSCharacterTint_Entries_LoadGame {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern const float real_42c80000;


namespace BGSCharacterTint {
namespace Template {
class Entry;
class Groups;
}

struct FindContext {
    const uint16_t* id;
    Template::Entry** result;
};
struct FindFunctor {
    FindContext* context;
};
struct SlotContext {
    void* entries;
    bool* found;
};
struct SlotFunctor {
    SlotContext* context;
};

extern bool BSTArray_ForEach_lambda_e19177ee(const Template::Groups* self, FindFunctor* functor);
extern void BSTArray_ForEach_lambda_c2be6e5a(const Template::Groups* self, SlotFunctor* functor);

class Entry {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int GetType();
    char pad08[8];
    uint16_t uniqueID;
    uint8_t value;
    char pad13[5];
    uint32_t color;
};

namespace Template {
class Groups {
public:
    Entry* GetEntryByID(uint16_t ausID) const
    {
        const Groups* self = this;
        Entry* pret = 0;
        FindContext context = { &ausID, &pret };
        FindFunctor functor = { &context };
        BSTArray_ForEach_lambda_e19177ee(self, &functor);
        return pret;
    }
};
}
}

extern void BGSCharacterTint_Entries_Clear(void* self);
extern void* BGSCharacterTint_Entry_Create(void* arTemplate);
extern void* BGSCharacterTint_Entries_GetFirstEntryForSlot(void* self, const BGSCharacterTint::Template::Groups* apTemplate, int aeSlot);
extern void BGSCharacterTint_Entries_Sort(void* self, const BGSCharacterTint::Template::Groups* apTemplate);

namespace BGSCharacterTint {

__forceinline uint8_t LoadColorAndValue(BGSLoadFormBuffer* buf, uint32_t& color)
{
    float fvalue = 0.0f;
    buf->LoadDataEndian(&color, 4, 4);
    buf->LoadDataEndian(&fvalue, 4, 4);
    fvalue *= real_42c80000;
    return (uint8_t)(int64_t)fvalue;
}

class EntryArray {
public:
    Entry** Data() const { return static_cast<Entry**>(allocator.data); }

    void Push(Entry* apEntry)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Entry*(apEntry);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class Entries {
public:
    void LoadGame(const Template::Groups* apTemplate, BGSLoadFormBuffer* apLoadGameBuffer, unsigned int aNumEntriesToLoad);

    EntryArray EntriesA;
};

// src: PC_PDB_2019 0x1402a4d40
void Entries::LoadGame(const Template::Groups* apTemplate, BGSLoadFormBuffer* apLoadGameBuffer, unsigned int aNumEntriesToLoad)
{
    BGSCharacterTint_Entries_Clear(this);
    for (unsigned int i = 0; i < aNumEntriesToLoad; ++i) {
        uint16_t usidLink = 0;
        apLoadGameBuffer->LoadDataEndian(&usidLink, 2, 2);
        Template::Entry* pTemplateEntry = 0;
        if (apTemplate) {
            pTemplateEntry = apTemplate->GetEntryByID(usidLink);
        }
        if (pTemplateEntry) {
            Entry* pEntry = static_cast<Entry*>(BGSCharacterTint_Entry_Create(pTemplateEntry));
            uint32_t uicolor = 0;
            pEntry->value = LoadColorAndValue(apLoadGameBuffer, uicolor);
            if (pEntry->GetType() == 1) {
                pEntry->color = uicolor;
            }
            EntriesA.Push(pEntry);
        } else {
            uint32_t uiignore;
            float fignore;
            apLoadGameBuffer->LoadDataEndian(&uiignore, 4, 4);
            apLoadGameBuffer->LoadDataEndian(&fignore, 4, 4);
        }
    }
    if (aNumEntriesToLoad && apTemplate) {
        bool bFound = BGSCharacterTint_Entries_GetFirstEntryForSlot(this, apTemplate, ::BGSCharacterTint::Slot_Brow) != 0;
        SlotContext context = { this, &bFound };
        SlotFunctor functor = { &context };
        BSTArray_ForEach_lambda_c2be6e5a(apTemplate, &functor);
        BGSCharacterTint_Entries_Sort(this, apTemplate);
    }
}
}
}   // namespace ns_BGSCharacterTint_Entries_LoadGame

// @f4 0x1402a4f70  shared/tesforms/character/BGSCharacterTint.cpp:508
namespace ns_BGSCharacterTint_Entries_SaveGame {
// src: PC_PDB_2019
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    // Q14: Preserve the word value across buffer growth.
    void SaveData(const uint32_t* first, const uint32_t* last)
    {
        const uint32_t count = static_cast<uint32_t>(last - first) * sizeof(*first);
        const uint32_t value = *first;
        const uint32_t end = position + count;
        if (end > capacity)
            ExpandBuffer(end);

        if (count == sizeof(value))
            *reinterpret_cast<uint32_t*>(buffer + position) = value;
        else
            memcpy(buffer + position, first, count);
        position = end;
    }

protected:
    void ExpandBuffer(uint32_t capacity);

    unsigned char* buffer; // src: reasoned name for the writable bytes
    uint32_t capacity;
    uint32_t position;
};

class BGSSaveFormBuffer;

// src: PC_PDB_2019
namespace BGSCharacterTint {
    class Entry;

    namespace Template {
        class Groups;
    }

    // src: reasoned name for the visitor result
    enum EntryTraversalResult {
        ContinueEntryTraversal = 1
    };

    struct SaveEntry;
    extern "C" EntryTraversalResult BGSCharacterTint_lambda_36ffe065_operator_call(const SaveEntry* saveEntry, Entry* entry);

    // src: reasoned layout for the two captures used when saving an entry
    struct SaveEntry {
        SaveEntry(const Template::Groups& tintTemplate, BGSSaveFormBuffer*& saveBuffer)
            : tintTemplate(tintTemplate), saveBuffer(saveBuffer)
        {
        }

        EntryTraversalResult operator()(Entry* entry) const
        {
            return BGSCharacterTint_lambda_36ffe065_operator_call(this, entry);
        }

        const Template::Groups& tintTemplate;
        BGSSaveFormBuffer*& saveBuffer;
    };

    class Entries {
    public:
        void SaveGame(const Template::Groups& arTemplate, BGSSaveFormBuffer* apSaveGameBuffer) const;

    private:
        struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
            class ConstIterator {
            public:
                ConstIterator() : current(nullptr) {}
                explicit ConstIterator(Entry* const* element) : current(element) {}

                Entry* operator*() const { return *current; }
                void operator++() { ++current; }
                bool operator!=(const ConstIterator& other) const { return current != other.current; }

            private:
                Entry* const* current;
            };

            struct ConstRange {
                ConstIterator last;
                ConstIterator first;
            };

            ConstIterator begin() const { return GetRange().first; }
            ConstIterator end() const { return GetRange().last; }

            void ForEach(const SaveEntry& saveEntry) const
            {
                auto entry = begin();
                const ConstIterator last = end();
                for (; entry != last; ++entry) {
                    if (saveEntry(*entry) != ContinueEntryTraversal)
                        return;
                }
            }

            ConstRange GetRange() const
            {
                ConstRange range;
                if (size) {
                    Entry* const* first = static_cast<Entry* const*>(data);
                    range.last = ConstIterator(first + size);
                    range.first = ConstIterator(first);
                }
                return range;
            }
        };

        EntryArray EntriesA;
    };
}

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: PC_PDB_2019 0x1402a4f70
void BGSCharacterTint::Entries::SaveGame(const Template::Groups& arTemplate, BGSSaveFormBuffer* apSaveGameBuffer) const
{
    const uint32_t size = EntriesA.size;
    apSaveGameBuffer->SaveData(&size, &size + 1);

    EntriesA.ForEach(SaveEntry(arTemplate, apSaveGameBuffer));
}
}   // namespace ns_BGSCharacterTint_Entries_SaveGame

// @f4 0x1402a5030  shared/tesforms/character/BGSCharacterTint.cpp:549
namespace ns_BGSCharacterTint_Entries_SaveToBuffer {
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

extern BSContainer::ForEachResult BGSCharacterTint_lambda_859ff83c_operator_call(const BGSCharacterTint::SaveEntryFunctor* apFunctor, BGSCharacterTint::Entry* apEntry);

inline BSContainer::ForEachResult BGSCharacterTint::SaveEntryFunctor::operator()(BGSCharacterTint::Entry* apEntry) const
{
    return BGSCharacterTint_lambda_859ff83c_operator_call(this, apEntry);
}

// src: PC_PDB_2019 0x1402a5030
void BGSCharacterTint::Entries::SaveToBuffer(const Template::Groups& arTemplate, BSStreamer::ScrapStreamer& arStreamer) const
{
    uint32_t uiCount = EntriesA.size;
    arStreamer.Write(uiCount);
    EntriesA.ForEach(SaveEntryFunctor(arTemplate, arStreamer));
}
}   // namespace ns_BGSCharacterTint_Entries_SaveToBuffer

// @f4 0x1402a50e0  shared/tesforms/character/BGSCharacterTint.cpp:590
namespace ns_BGSCharacterTint_Entries_LoadFromBuffer {
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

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
extern void BSTArray_ForEach_lambda_e19177ee(const void* self, Unknown1402a50e0Visitor* visitor);
extern void BSTArray_ForEach_lambda_c2be6e5a(const void* self, Unknown1402a50e0Visitor* visitor);
extern const float real_42c80000;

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
    BSTArray_ForEach_lambda_e19177ee(apTemplate, &visitor);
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
                fvalue *= real_42c80000; tint->ucAlpha = (uint8_t)(int64_t)fvalue;
                if (tint->GetType() == 1) {
                    tint->uiColor = uicolor;
                }
                uint32_t capacity = allocator.capacity;
                BSTArrayBase* arr = &base;
                Unknown1402a50e0Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &allocator;
                uint32_t index = arr->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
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
        BSTArray_ForEach_lambda_c2be6e5a(apTemplate, &visitor);
        Sort(apTemplate);
    }
}
}   // namespace ns_BGSCharacterTint_Entries_LoadFromBuffer

// @f4 0x1402a54c0  shared/tesforms/character/BGSCharacterTint.cpp:144
namespace ns_BGSCharacterTint_Entry_Clone {
// BGSCharacterTint::Entry::Clone  // src: PDB 1.10.155

extern const unsigned char BGSCharacterTint_MaskEntry_vftable[]; // MaskEntry vftable
extern const unsigned char BGSCharacterTint_PaletteEntry_vftable[]; // PaletteEntry vftable
extern const unsigned char BGSCharacterTint_TextureSetEntry_vftable[]; // TextureSetEntry vftable
extern unsigned char MemoryManager_Instance_cbuffer[];       // MemoryManager instance buffer
extern unsigned MemoryManager_Instance_uiinitFence;              // instance init fence

void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
void* MemoryManager_Allocate(unsigned char* buffer, unsigned size, unsigned alignment, bool clear);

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
        if (MemoryManager_Instance_uiinitFence != 2u)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        Tint::TextureSetEntry* entry = static_cast<Tint::TextureSetEntry*>(
            MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Tint::TextureSetEntry), 0u, false));
        if (entry != nullptr) {
            entry->usIDLink = arEntryToClone->usIDLink;
            reinterpret_cast<VTableHeader*>(entry)->vftable = BGSCharacterTint_TextureSetEntry_vftable;
            entry->pTemplate = nullptr;
            entry->cTintingValue = 0;
            cloned = entry;
        }
        break;
    }
    case Tint::EntryType::Palette: {
        if (MemoryManager_Instance_uiinitFence != 2u)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        Tint::PaletteEntry* entry = static_cast<Tint::PaletteEntry*>(
            MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Tint::PaletteEntry), 0u, false));
        if (entry != nullptr) {
            unsigned short idLink = arEntryToClone->usIDLink;
            entry->pTemplate = nullptr;
            entry->cTintingValue = 0;
            entry->usIDLink = idLink;
            entry->uiTintingColor = 0xffffffffu;
            reinterpret_cast<VTableHeader*>(entry)->vftable = BGSCharacterTint_PaletteEntry_vftable;
            entry->usSwatchID = 0xffffu;
            cloned = entry;
        }
        break;
    }
    case Tint::EntryType::Mask: {
        if (MemoryManager_Instance_uiinitFence != 2u)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        Tint::MaskEntry* entry = static_cast<Tint::MaskEntry*>(
            MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Tint::MaskEntry), 0u, false));
        if (entry != nullptr) {
            entry->usIDLink = arEntryToClone->usIDLink;
            reinterpret_cast<VTableHeader*>(entry)->vftable = BGSCharacterTint_MaskEntry_vftable;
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
}   // namespace ns_BGSCharacterTint_Entry_Clone

// @f4 0x1402a5620  shared/tesforms/character/BGSCharacterTint.cpp:168
namespace ns_BGSCharacterTint_Entry_GetIsIdentical {
struct Entry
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

bool BGSCharacterTint_Entry_GetIsIdentical(Entry* left, Entry* arCompare)
{
    uint32_t rightType = arCompare->unknown028();
    uint32_t leftType = left->unknown028();
    bool matched = (leftType == rightType);
    if (matched)
    {
        Fields* leftFields = (Fields*)left;
        Fields* rightFields = (Fields*)arCompare;
        matched = (leftFields->unknown012 == rightFields->unknown012 &&
                   leftFields->unknown010 == rightFields->unknown010);
    }
    return matched;
}
}   // namespace ns_BGSCharacterTint_Entry_GetIsIdentical

// @f4 0x1402a5690  shared/tesforms/character/BGSCharacterTint.cpp:179
namespace ns_BGSCharacterTint_Entry_CopyData {
class Arg1;
class Entry;

class Arg1
{

public:
	virtual void V0();
	virtual void GetIsIdentical();
	virtual void CopyData();
	virtual void SetFromTemplateDefault();
	virtual void GetMatchesTemplateDefault();
	virtual void GetType();
	char pad08[0xa];
	unsigned char u12;
};

class Entry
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

void BGSCharacterTint_Entry_CopyData(Entry* apThis, Arg1* arCopy)
{
	arCopy->GetType();
	apThis->V5();
	unsigned char u122 = arCopy->u12;
	apThis->u12 = (unsigned char)u122;
}
}   // namespace ns_BGSCharacterTint_Entry_CopyData

// @f4 0x1402a56d0  shared/tesforms/character/BGSCharacterTint.cpp:187
namespace ns_BGSCharacterTint_Entry_SetFromTemplateDefault {
extern float real_42c80000;

struct Entry
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct BGSCharacterTint_Entry_SetFromTemplateDefault_Source
{
    virtual void unknown000();
    virtual float GetDefaultValue();
};

void BGSCharacterTint_Entry_SetFromTemplateDefault(Entry* object, BGSCharacterTint_Entry_SetFromTemplateDefault_Source* arTemplate)
{
    object->unknown012 = static_cast<uint8_t>(static_cast<int64_t>(arTemplate->GetDefaultValue() * real_42c80000));
}
}   // namespace ns_BGSCharacterTint_Entry_SetFromTemplateDefault

// @f4 0x1402a5750  shared/tesforms/character/BGSCharacterTint.cpp:118
namespace ns_BGSCharacterTint_Entry_CreateFromHeader {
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

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BGSCharacterTint_MaskEntry_vftable[];
extern void* BGSCharacterTint_PaletteEntry_vftable[];
extern void* BGSCharacterTint_TextureSetEntry_vftable[];

void MemoryManager_UpdateInitState(void*, int*);

static inline void ensureAllocator_1402a5750()
{
    if ((*&MemoryManager_Instance_uiinitFence) != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, reinterpret_cast<int*>(reinterpret_cast<uint32_t*>(&MemoryManager_Instance_uiinitFence)));
}

void* BGSCharacterTint_Entry_CreateFromHeader(uint32_t auiHeader)
{
    uint32_t packed = auiHeader;
    uint16_t type = (uint16_t)auiHeader;
    uint16_t index = (uint16_t)(packed >> 16);
    TintEntryBase_1402a5750* entry;

    switch (type)
    {
    case 0:
        ensureAllocator_1402a5750();
        entry = (TintEntryBase_1402a5750*)(*reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)).Allocate(0x18, 0, false);
        if (entry)
            entry->vtable = BGSCharacterTint_MaskEntry_vftable;
        else
            return 0;
        break;
    case 1:
    {
        ensureAllocator_1402a5750();
        PaletteEntry_1402a5750* palette = (PaletteEntry_1402a5750*)(*reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)).Allocate(0x20, 0, false);
        if (palette)
        {
            palette->unk18 = 0xffffffff;
            palette->vtable = BGSCharacterTint_PaletteEntry_vftable;
            palette->unk1c = 0xffff;
            entry = (TintEntryBase_1402a5750*)(palette);
        }
        else
            return 0;
        break;
    }
    case 2:
        ensureAllocator_1402a5750();
        entry = (TintEntryBase_1402a5750*)(*reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)).Allocate(0x18, 0, false);
        if (entry)
            entry->vtable = BGSCharacterTint_TextureSetEntry_vftable;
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
}   // namespace ns_BGSCharacterTint_Entry_CreateFromHeader

// @f4 0x1402a5880  shared/tesforms/character/BGSCharacterTint.cpp:210
namespace ns_BGSCharacterTint_Entry_LoadFrom {
struct Entry { char pad0[0x12]; uint8_t b; };
struct ScrapStreamer { char pad0[0x10]; char* p; };
void BGSCharacterTint_Entry_LoadFrom(Entry* self, ScrapStreamer* arStreamer)
{
    unsigned char c = (unsigned char)*arStreamer->p;
    self->b = c;
    ++arStreamer->p;
    ((void (**)(Entry*))(*(void***)self))[6](self);
}
}   // namespace ns_BGSCharacterTint_Entry_LoadFrom

// @f4 0x1402a58a0  shared/tesforms/character/BGSCharacterTint.cpp:202
// Does nothing (an empty override or callback).
void BGSCharacterTint_Entry_LoadFromImpl()
{
}

// @f4 0x1402a58b0  shared/tesforms/character/BGSCharacterTint.cpp:218
// src: RTTI - BGSCharacterTint::MaskEntry, virtual function slot 5.
int BGSCharacterTint_MaskEntry_GetType()
{
	return 0;
}

// @f4 0x1402a58c0  shared/tesforms/character/BGSCharacterTint.cpp:233
namespace ns_BGSCharacterTint_PaletteEntry_GetIsIdentical {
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
        bool BGSCharacterTint_PaletteEntry_GetIsIdentical(const Entry& arCompare) const;

    private:
        uint32_t uiTintingColor;
        uint16_t usSwatchID;
    };
}

bool BGSCharacterTint::PaletteEntry::BGSCharacterTint_PaletteEntry_GetIsIdentical(const Entry& arCompare) const
{
    bool identical = HasSameMask(arCompare);
    if (identical)
    {
        const PaletteEntry& palette = static_cast<const PaletteEntry&>(arCompare);
        identical = uiTintingColor == palette.uiTintingColor && usSwatchID == palette.usSwatchID;
    }
    return identical;
}
}   // namespace ns_BGSCharacterTint_PaletteEntry_GetIsIdentical

// @f4 0x1402a5950  shared/tesforms/character/BGSCharacterTint.cpp:247
struct Cls_1402a5950 {
    void* vtable;
    uint8_t unk08[0xa];
    uint8_t unk12;
    uint8_t unk13[5];
    uint32_t unk18;
    uint16_t unk1c;
};

extern "C" void BGSCharacterTint_PaletteEntry_CopyData(Cls_1402a5950* self, Cls_1402a5950* other)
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

// @f4 0x1402a59c0  shared/tesforms/character/BGSCharacterTint.cpp:225
namespace ns_BGSCharacterTint_PaletteEntry_GetType {
namespace BGSCharacterTint {
class PaletteEntry;
enum class EntryType : uint32_t { kMask, kPalette, kTexture, kUnknown };

// src: RTTI and the modding community virtual interface.
EntryType GetType(PaletteEntry*)
{
    return EntryType::kPalette;
}
}
}   // namespace ns_BGSCharacterTint_PaletteEntry_GetType

// @f4 0x1402a59d0  shared/tesforms/character/BGSCharacterTint.cpp:260
namespace ns_BGSCharacterTint_PaletteEntry_SetFromTemplateDefault {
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
    virtual float GetDefaultValue();
    uint8_t pad08[0x10];
    int type;
    uint8_t pad1C[0xC];
    uint32_t index;
    TintSlot_1402a59d0* slots;
    uint8_t pad38[8];
    uint32_t count;
};

// BGSCharacterTint::PaletteEntry
struct PaletteEntry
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

extern float real_42c80000;

// BGSCharacterTint::PaletteEntry::SetFromTemplateDefault
void BGSCharacterTint_PaletteEntry_SetFromTemplateDefault(PaletteEntry* self, TemplateEntry_1402a59d0& arTemplate)
{
    int kind = 0;
    if (arTemplate.type >= 7) {
        kind = (arTemplate.type >= 0x15) + 1;
    }
    if (self->V5() != kind) return;

    self->alpha = (uint8_t)(uint32_t)(arTemplate.GetDefaultValue() * real_42c80000);

    uint32_t color = 0xffffff;
    if (arTemplate.index < arTemplate.count) {
        TintSwatch_1402a59d0* s = arTemplate.slots[arTemplate.index].swatch;
        if (s) {
            if (s->flags & 2) color = 0;
            else color = s->color;
        }
    }
    self->uiTintingColor = color;

    uint16_t id = 0xffff;
    if (arTemplate.index < arTemplate.count) id = arTemplate.slots[arTemplate.index].id;
    self->usSwatchID = id;
}
}   // namespace ns_BGSCharacterTint_PaletteEntry_SetFromTemplateDefault

// @f4 0x1402a5b60  shared/tesforms/character/BGSCharacterTint.cpp:290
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

void BGSCharacterTint_PaletteEntry_LoadFromImpl(Payload_1402a5b60* payload, Cursor_1402a5b60* cursor)
{
    for (int i = 0; i < 4; ++i)
        payload->fields[i] = *cursor->position++;

    SubPayload_1402a5b60* tail = &payload->tail;
    tail->first = *cursor->position++;
    tail->second = *cursor->position++;
}

// @f4 0x1402a5bd0  shared/tesforms/character/BGSCharacterTint.cpp:297
namespace ns_BGSCharacterTint_TextureSetEntry_GetType {
namespace BGSCharacterTint {
class TextureSetEntry;
enum class EntryType : uint32_t { kMask, kPalette, kTexture, kUnknown };

// src: RTTI and the modding community virtual interface.
EntryType GetType(TextureSetEntry*)
{
    return EntryType::kTexture;
}
}
}   // namespace ns_BGSCharacterTint_TextureSetEntry_GetType

// @f4 0x1402a5be0  shared/tesforms/character/BGSCharacterTint.cpp:1220
namespace ns_BGSCharacterTint_Template_Groups_dtor {
// Tears down an array: every element is visited by BSTArray_ForEach_Template_Group with an empty functor, the heap block is freed
// (the clear is inlined twice, once from the owner and once from the array), then the count and the allocator are
// destroyed through their placeholder destructors.
struct ElementDestroyer
{
	ElementDestroyer() {}
};

struct Groups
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

	void BGSCharacterTint_Template_Groups_dtor();
};

void BSTArray_ForEach_Template_Group(Groups* a_array, const ElementDestroyer& a_functor);
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

void Groups::BGSCharacterTint_Template_Groups_dtor()
{
	BSTArray_ForEach_Template_Group(this, ElementDestroyer());
	Clear();
	Clear();
	BSTArrayBase_dtor(&m_base);
	BSTArrayHeapAllocator_dtor(&m_allocator);
}
}   // namespace ns_BGSCharacterTint_Template_Groups_dtor

// @f4 0x1402a5d30  shared/tesforms/character/BGSCharacterTint.cpp:1240
namespace ns_BGSCharacterTint_Template_Groups_GetEntryByID {
// addr: 0x1402a5d30
// src: reasoned

extern "C" bool BSTArray_ForEach_lambda_e19177ee(void* groups, void* pred);

struct Entry
{
    uint8_t  unk00[0x1c];
    uint16_t id;
};

Entry* BGSCharacterTint_Template_Groups_GetEntryByID(void* groups, uint16_t ausID)
{
    void* target = groups;
    Entry* result = NULL;
    auto lambda = [&ausID, &result](Entry* elem) -> bool
    {
        if (elem->id == ausID)
        {
            result = elem;
            return true;
        }
        return false;
    };
    auto pred = &lambda;
    BSTArray_ForEach_lambda_e19177ee(target, &pred);
    return result;
}
}   // namespace ns_BGSCharacterTint_Template_Groups_GetEntryByID

// @f4 0x1402a5d80  shared/tesforms/character/BGSCharacterTint.cpp:1254
namespace ns_BGSCharacterTint_Template_Groups_GetFirstEntryForSlot {
// addr: 0x1402a5d80
// src: reasoned from callee traversal and stack layout

struct Arguments_1402a5d80
{
    int32_t* key;
    void**   result;
};

struct Groups;
void BSTArray_ForEach_lambda_14051744(Groups* object, Arguments_1402a5d80* const& arguments);

struct Groups
{
    void* BGSCharacterTint_Template_Groups_GetFirstEntryForSlot(int32_t key);
};

void* Groups::BGSCharacterTint_Template_Groups_GetFirstEntryForSlot(int32_t aeSlot)
{
    Groups* self = this;
    void* pret = NULL;
    Arguments_1402a5d80 arguments = { &aeSlot, &pret };
    BSTArray_ForEach_lambda_14051744(self, &arguments);
    return pret;
}
}   // namespace ns_BGSCharacterTint_Template_Groups_GetFirstEntryForSlot

// @f4 0x1402a5dd0  shared/tesforms/character/BGSCharacterTint.cpp:767
namespace ns_BGSCharacterTint_Template_Entry_Create {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void* BGSCharacterTint_Template_Mask_ctor(void*, int, unsigned short);
void* BGSCharacterTint_Template_Palette_ctor(void*, int, unsigned short);
void* BGSCharacterTint_Template_TextureSet_ctor(void*, int, unsigned short);

void* BGSCharacterTint_Template_Entry_Create(int aeSlot, unsigned short ausID)
{
    int type = 0;
    if (aeSlot >= BGSCharacterTint::Slot_Palettes_Start)
    {
        type = (aeSlot >= BGSCharacterTint::Slot_Textures_Start ? 1 : 0) + 1;
    }
    switch (type)
    {
    case 0:
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        {
            void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x30, 0, 0);
            if (result != 0)
            {
                return BGSCharacterTint_Template_Mask_ctor(result, aeSlot, ausID);
            }
        }
        break;
    case 1:
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        {
            void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x48, 0, 0);
            if (result != 0)
            {
                return BGSCharacterTint_Template_Palette_ctor(result, aeSlot, ausID);
            }
        }
        break;
    case 2:
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        {
            void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x40, 0, 0);
            if (result != 0)
            {
                return BGSCharacterTint_Template_TextureSet_ctor(result, aeSlot, ausID);
            }
        }
        break;
    }
    return 0;
}
}   // namespace ns_BGSCharacterTint_Template_Entry_Create

// @f4 0x1402a5f50  shared/tesforms/character/BGSCharacterTint.cpp:807
// Returns zero as a float.
float BGSCharacterTint_Template_Entry_GetDefaultValue() { return 0.0f; }

// @f4 0x1402a5f60  shared/tesforms/character/BGSCharacterTint.cpp:813
namespace ns_BGSCharacterTint_Template_Entry_InitItem {
struct Entry;

struct Entry
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void TESCondition_InitItem(void*);

void BGSCharacterTint_Template_Entry_InitItem(Entry* apArg1)
{
    TESCondition_InitItem(&apArg1->m10);
}
}   // namespace ns_BGSCharacterTint_Template_Entry_InitItem

// @f4 0x1402a5f70  shared/tesforms/character/BGSCharacterTint.cpp:743
namespace ns_BGSCharacterTint_Template_Entry_Clone {
class TESForm;
extern "C" void* BGSCharacterTint_Template_Entry_Create(uint32_t a, uint16_t b, void* c);

struct Entry {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint16_t unk1c;
};

extern "C" void* BGSCharacterTint_Template_Entry_Clone(Entry* arEntryToClone, TESForm* apOwner)
{
    void* result = BGSCharacterTint_Template_Entry_Create(arEntryToClone->unk18, arEntryToClone->unk1c, apOwner);
    void** vtable = *reinterpret_cast<void***>(result);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[3]);
    fn(result, arEntryToClone);
    return result;
}
}   // namespace ns_BGSCharacterTint_Template_Entry_Clone

// @f4 0x1402a5fb0  shared/tesforms/character/BGSCharacterTint.cpp:752
namespace ns_BGSCharacterTint_Template_Entry_CopyData {
// Forward declarations for types not in shared headers
struct TESCondition;

// Callee declarations
extern "C" void __fastcall BSFixedStringCS_operator_assign(BSFixedString *dst, const BSFixedString *src);
extern "C" void __fastcall TESCondition_Copy(TESCondition **dst, TESCondition **src, void *unk);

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
void __fastcall BGSCharacterTint_Template_Entry_CopyData(Entry *pThis, Entry *arCopy)
{
    int v2 = 0;
    EntrySlot eSlot = (EntrySlot)arCopy->slot;
    int v6 = 0;
    if (eSlot >= Slot_Palettes_Start) {
        v6 = (eSlot >= Slot_Textures_Start) + 1;
    }
    EntrySlot slot2 = (EntrySlot)pThis->slot;
    if (slot2 >= Slot_Palettes_Start) {
        v2 = (slot2 >= Slot_Textures_Start) + 1;
    }
    if (v2 == v6) {
        BSFixedStringCS_operator_assign(&pThis->name, &arCopy->name);
        uint8_t cFlags = arCopy->flags;
        pThis->flags = cFlags;
        TESCondition_Copy(&pThis->conditions, &arCopy->conditions, nullptr);
    }
}
}   // namespace ns_BGSCharacterTint_Template_Entry_CopyData

// @f4 0x1402a6030  shared/tesforms/character/BGSCharacterTint.cpp:820
namespace ns_BGSCharacterTint_Template_Entry_Load {
// Stand-ins for the engine types whose layouts the shared headers do not carry yet.
enum CHUNK_ID
{
    CHUNK_TTGP = 0x50475454,
    CHUNK_TTEB = 0x42455454,
    CHUNK_TTEF = 0x46455454,
    CHUNK_CTDA = 0x41445443
};

class TESFile;

struct BGSLocalizedString
{
    void LoadChunk(TESFile& apFile);

    void* data;
};

struct TESCondition
{
    void Load(TESFile* apFile);

    TESConditionItem* head;
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
};

class BGSCharacterTint
{
public:
    class Template
    {
    public:
        class Entry
        {
        public:
            virtual ~Entry();
            virtual void Unk_01();
            virtual void Unk_02();
            virtual void Unk_03();
            virtual void Unk_04(TESFile* apFile);

            void Load(TESFile* apFile);

            BGSLocalizedString localizedString;
            TESCondition condition;
            uint8_t unk18[6];
            uint8_t unk1E;
        };
    };
};

// src: PC_PDB_2019 0x1402a6030
void BGSCharacterTint::Template::Entry::Load(TESFile* apFile)
{
    if (apFile->GetTESChunk() != CHUNK_TTGP)
        return;

    localizedString.LoadChunk(*apFile);
    if (!apFile->NextChunk())
        return;

    if (apFile->GetTESChunk() == CHUNK_TTEB)
    {
        if (!apFile->NextChunk())
            return;
    }

    if (apFile->GetTESChunk() == CHUNK_TTEF)
    {
        uint16_t ussaveFlags = 0;
        apFile->GetChunkData(&ussaveFlags, 2);
        unk1E = static_cast<uint8_t>(ussaveFlags);
        if (!apFile->NextChunk())
            return;
    }

    while (apFile->GetTESChunk() == CHUNK_CTDA)
    {
        condition.Load(apFile);
        if (!apFile->NextChunk())
            return;
    }

    Unk_04(apFile);
}
}   // namespace ns_BGSCharacterTint_Template_Entry_Load

// @f4 0x1402a6130  shared/tesforms/character/BGSCharacterTint.cpp:854
namespace ns_BGSCharacterTint_Template_Mask_CopyData {
extern "C" void BSFixedStringCS_operator_assign(void* a, void* b);
extern "C" void TESCondition_Copy(void* a, void* b, uint32_t c);
extern "C" void BSFixedString_operator_assign(void* a, void* b);

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    int32_t unk18;
    uint8_t unk1c[2];
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20[8];
    uint32_t unk28;
};

static inline int Helper(int32_t v)
{
    int r = 0;
    if (v >= 7) {
        r = (v >= 0x15) ? 1 : 0;
        ++r;
    }
    return r;
}

extern "C" void BGSCharacterTint_Template_Mask_CopyData(Cls* self, Cls* arCopy)
{
    int a = Helper(arCopy->unk18);
    int b = Helper(self->unk18);
    if (b == a) {
        BSFixedStringCS_operator_assign(self->unk08, arCopy->unk08);
        uint8_t v = arCopy->unk1e;
        self->unk1e = v;
        TESCondition_Copy(self->unk10, arCopy->unk10, 0);
    }
    int c = Helper(arCopy->unk18);
    if (c == 0 || Helper(arCopy->unk18) == 1) {
        BSFixedString_operator_assign(self->unk20, arCopy->unk20);
        self->unk28 = arCopy->unk28;
    }
}
}   // namespace ns_BGSCharacterTint_Template_Mask_CopyData

// @f4 0x1402a61f0  shared/tesforms/character/BGSCharacterTint.cpp:868
namespace ns_BGSCharacterTint_Template_Mask_LoadImpl {
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    const char* data;
};

struct TESFile;
uint32_t TESFile_GetTESChunk(TESFile* file);
bool TESFile_NextChunk(TESFile* file);
bool TESFile_GetChunkData_uint(TESFile* file, void* data, uint32_t size);
bool TESFile_GetChunkData_char(TESFile* file, char* buffer);

struct Mask {
    void BGSCharacterTint_Template_Mask_LoadImpl(TESFile* file);

    uint8_t unk00[0x20];
    BSFixedString cMaskTextureName;
    uint32_t eBlendOp;
};

// Loads the entry text (TETT) and its type (TETB).
void Mask::BGSCharacterTint_Template_Mask_LoadImpl(TESFile* apFile) {
    if (TESFile_GetTESChunk(apFile) == 0x54455454) {
        char ctexture[0x104];
        TESFile_GetChunkData_char(apFile, ctexture);
        cMaskTextureName = ctexture;
        if (TESFile_NextChunk(apFile) && TESFile_GetTESChunk(apFile) == 0x42455454) {
            uint32_t uiop = 0;
            TESFile_GetChunkData_uint(apFile, &uiop, 4);
            eBlendOp = uiop >= 5 ? 0 : uiop;
            TESFile_NextChunk(apFile);
        }
    }
}
}   // namespace ns_BGSCharacterTint_Template_Mask_LoadImpl

// @f4 0x1402a62b0  shared/tesforms/character/BGSCharacterTint.cpp:904
namespace ns_BGSCharacterTint_Template_Palette_ColorValue_LoadFrom {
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

        void* unk00;
        void* unk08;
        mutable const uint8_t* current; // src: reasoned name
        uint16_t version;               // src: reasoned name
    };
}

namespace BGSCharacterTint
{
    namespace Template
    {
        // src: PC_PDB_2019 (class name)
        class Palette
        {
        public:
            // src: PC_PDB_2019 (class name)
            class ColorValue
            {
            public:
                // src: PC_PDB_2019 0x1402a62b0
                void LoadFrom(const BSStreamer::ScrapStreamer& stream);

                uint64_t color;      // src: reasoned name
                float alpha;         // src: reasoned name
                uint32_t blendOp;    // src: reasoned name
                uint16_t index;      // src: reasoned name
            };
        };
    }
}

// src: PC_PDB_2019 0x1402a62b0
void BGSCharacterTint::Template::Palette::ColorValue::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
    uint32_t uiid = 0;
    arStreamer.Read(uiid);
    arStreamer.Read(alpha);
    arStreamer.Read(index);
    if (arStreamer.version >= 0x6e)
    {
        arStreamer.Read(blendOp);
    }
    color = uiid;
}
}   // namespace ns_BGSCharacterTint_Template_Palette_ColorValue_LoadFrom

// @f4 0x1402a63b0  shared/tesforms/character/BGSCharacterTint.cpp:976
namespace ns_BGSCharacterTint_Template_Palette_GetDefaultValue {
struct Palette { char pad0[0x28]; uint32_t idx; char pad2c[4]; char* base; char pad38[8]; uint32_t count; };
float BGSCharacterTint_Template_Palette_GetDefaultValue(Palette* self)
{
    uint32_t i = self->idx;
    float r = 0.0f;
    if (i < self->count) {
        uint64_t k = (uint64_t)i + (uint64_t)i * 2;
        r = *(float*)(self->base + k * 8 + 8);
    }
    return r;
}
}   // namespace ns_BGSCharacterTint_Template_Palette_GetDefaultValue

// @f4 0x1402a63e0  shared/tesforms/character/BGSCharacterTint.cpp:950
namespace ns_BGSCharacterTint_Template_Palette_GetDefaultColor {
struct Obj { char pad0[0x30]; uint32_t id; char pad34[0xc]; uint8_t flags; };
    struct Palette { char pad0[0x28]; uint32_t idx; char pad2c[4]; Obj** base; char pad38[8]; uint32_t count;
    uint32_t GetDefaultColor();
};
uint32_t Palette::GetDefaultColor()
{
    uint32_t i = idx;
    uint32_t r = 0xffffff;
    if (i < count) {
        uint64_t k = (uint64_t)i + (uint64_t)i * 2;
        Obj* o = base[k];
        if (o) r = (o->flags & 2) ? 0 : o->id;
    }
    return r;
}
}   // namespace ns_BGSCharacterTint_Template_Palette_GetDefaultColor

// @f4 0x1402a6420  shared/tesforms/character/BGSCharacterTint.cpp:964
struct StateEntry
{
    void* data;
    void* transition;
    uint16_t id;
};

struct StateTable
{
    uint32_t currentIndex;
    StateEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct StateController
{
    const StateTable& States() const
    {
        const size_t stateTableOffset = 0x28;
        return *reinterpret_cast<const StateTable*>(
            this + stateTableOffset);
    }
};

uint16_t BGSCharacterTint_Template_Palette_GetDefaultSwatchID(const StateController* controller)
{
    const StateTable& states = controller->States();
    uint16_t id = 0xffff;
    if (states.currentIndex < states.count)
        id = states.entries[states.currentIndex].id;
    return id;
}

// @f4 0x1402a6530  shared/tesforms/character/BGSCharacterTint.cpp:1033
namespace ns_BGSCharacterTint_Template_Palette_GetTintingSwatchIndex {
struct Elem
{
    uint8_t  m_auGap00[0x10];
    uint16_t m_uField10;
    uint8_t  m_auGap12[6];
};

struct Palette
{
    uint8_t  m_auGap00[0x30];
    Elem*    m_pField30;
    uint8_t  m_auGap38[8];
    uint32_t m_uField40;
    int GetTintingSwatchIndex(uint16_t key);
};

int Palette::GetTintingSwatchIndex(uint16_t usSwatchID)
{
    uint32_t count = m_uField40;
    int result = -1;
    uint32_t i = 0;
    Elem*& arr = m_pField30;
    do
    {
        if (i >= count)
            break;
        if (usSwatchID == arr[i].m_uField10)
            result = (int)i;
        i++;
    } while (result == -1);
    return result;
}
}   // namespace ns_BGSCharacterTint_Template_Palette_GetTintingSwatchIndex

// @f4 0x1402a66b0  shared/tesforms/character/BGSCharacterTint.cpp:923
namespace ns_BGSCharacterTint_Template_Palette_InitItem {
struct Palette;
struct Localm28;
struct Local8;

struct TESCondition
{
	char data[0x18];
};

struct Member30_Object
{
	char data[0x10];
};

struct Palette
{
	char pad00[0x10];
	TESCondition k10;
	unsigned int u28;
	char pad2c[0x4];
	Member30_Object k30;
	unsigned int u40;
};

struct Localm28
{
	void* p0;
	void* p8;
	Palette* p10;
};

struct Local8
{
	unsigned int u0;
};

void TESCondition_InitItem(void*);
unsigned __int64 BSTArray_ConditionalRemove_Template(void*, void*, unsigned int);

unsigned __int64 BGSCharacterTint_Template_Palette_InitItem(Palette* apThis, unsigned __int64 apOwnerForm)
{
	Localm28 kLocalm28;
	Local8 kLocal8;
	TESCondition_InitItem(&apThis->k10);
	kLocalm28.p0 = &apOwnerForm;
	kLocal8.u0 = 0;
	kLocalm28.p10 = apThis;
	kLocalm28.p8 = &kLocal8;
	unsigned __int64 r1 = BSTArray_ConditionalRemove_Template(&apThis->k30, &kLocalm28, 0);
	if (!apThis->u40)
	{
	apThis->u28 = 0xffffffff;
	}
	return r1;
}
}   // namespace ns_BGSCharacterTint_Template_Palette_InitItem

// @f4 0x1402a6720  shared/tesforms/character/BGSCharacterTint.cpp:887
namespace ns_BGSCharacterTint_Template_Palette_CopyData {
extern "C" void BSFixedStringCS_operator_assign(void* dst, void* src);
extern "C" void TESCondition_Copy(void* dst, void* src, uint32_t a);
extern "C" void BSFixedString_operator_assign(void* dst, void* src);
extern "C" void BSTArray_CopyTo_BGSCharacterTint(void* dst, void* src);

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    int32_t unk18;
    uint8_t unk1c[2];
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20[8];
    uint32_t unk28;
    uint8_t unk2c[4];
    uint8_t unk30[8];
};

static inline int Classify(int32_t v)
{
    int r = 0;
    if (v >= 7) {
        r = (v >= 0x15) ? 1 : 0;
        r += 1;
    }
    return r;
}

extern "C" void BGSCharacterTint_Template_Palette_CopyData(Cls* self, Cls* arCopy)
{
    int32_t edx = arCopy->unk18;

    int a = Classify(edx);
    int32_t r8d = self->unk18;
    int c = Classify(r8d);
    if (c != a) {
        return;
    }

    int c2 = Classify(edx);
    int a2 = Classify(r8d);
    if (a2 == c2) {
        BSFixedStringCS_operator_assign(&self->unk08, &arCopy->unk08);
        uint8_t b = arCopy->unk1e;
        self->unk1e = b;
        TESCondition_Copy(&self->unk10, &arCopy->unk10, 0);
    }

    if (Classify(arCopy->unk18) == 1) {
        BSFixedString_operator_assign(&self->unk20, &arCopy->unk20);
        self->unk28 = arCopy->unk28;
        BSTArray_CopyTo_BGSCharacterTint(&arCopy->unk30, &self->unk30);
    }
}
}   // namespace ns_BGSCharacterTint_Template_Palette_CopyData

// @f4 0x1402a6800  shared/tesforms/character/BGSCharacterTint.cpp:1047
namespace ns_BGSCharacterTint_Template_Palette_LoadImpl {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString::operator=)
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    const char* data;
};

// A plugin file being read chunk by chunk.
class TESFile;

uint32_t TESFile_GetTESChunk(TESFile* file);
void TESFile_GetChunkData_char(TESFile* file, char* text);
void TESFile_NextChunk(TESFile* file);
void TESFile_GetChunkData_uint(TESFile* file, void* data, uint32_t size);

class TESFile {
public:
    uint64_t unk000;
    uint64_t pThreadSafeParent;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t ThreadSafeFileMap_pTerminator;
    uint64_t unk030;
    uint64_t ThreadSafeFileMap_pTable;
    uint64_t spPageCache;
    uint64_t m_pLockedFile;
    uint64_t m_pFile;
    uint64_t pFormUserDataBitArray;
    uint64_t pFormVersionBitArray;
    uint64_t pFormIDBitArray;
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
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t m_pBuffer;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t m_pCurrCell;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint16_t m_currentform_sFormVersion;
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the chunk.
struct Unknown_Item {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

static const uint32_t kUnknown_ItemSize = sizeof(Unknown_Item);

// A temporary buffer that frees itself.
struct Unknown_Buffer {
    void* data;
};

void MemoryManager_AutoScrapBuffer_ctor_uint64(Unknown_Buffer* buffer, size_t size, uint32_t alignment) throw();
void MemoryManager_AutoScrapBuffer_dtor(Unknown_Buffer* buffer) throw();

void TESFile_GetChunkDataStructArrayStream(TESFile* file, Unknown_Item* items, uint32_t count);

// A BSTArray of 24-byte entries.
struct Unknown_Array {
    void Add(const Unknown_Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown_ItemSize);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Item*>(allocator.data) + index) Unknown_Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The chunk types this object reads.
static const uint32_t kUnknown_ChunkTETT = 0x54455454;
static const uint32_t kUnknown_ChunkTECT = 0x43455454;
static const uint32_t kUnknown_ChunkTEDT = 0x44455454;

class Palette {
public:
    void BGSCharacterTint_Template_Palette_LoadImpl(TESFile* file);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSFixedString unk20;
    uint32_t unk28;
    Unknown_Array unk30;
};

// Reads the text, the entries and the value chunks of the object.
void Palette::BGSCharacterTint_Template_Palette_LoadImpl(TESFile* apFile)
{
    if (TESFile_GetTESChunk(apFile) == kUnknown_ChunkTETT) {
        char ctexture[260];
        TESFile_GetChunkData_char(apFile, ctexture);
        unk20 = ctexture;
        TESFile_NextChunk(apFile);
    }
    if (TESFile_GetTESChunk(apFile) == kUnknown_ChunkTECT) {
        uint32_t entrySize = apFile->m_currentform_sFormVersion < 0x6e ? 10 : 14;
        uint32_t count = apFile->m_actualChunkSize / entrySize;
        Unknown_Buffer buffer;
        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, count * sizeof(Unknown_Item), 8);
        Unknown_Item* items = static_cast<Unknown_Item*>(buffer.data);
        TESFile_GetChunkDataStructArrayStream(apFile, items, count);
        for (uint32_t i = 0; i < count; ++i) {
            if (items[i].unk0c > 4) {
                items[i].unk0c = 0;
            }
            unk30.Add(items[i]);
        }
        TESFile_NextChunk(apFile);
        MemoryManager_AutoScrapBuffer_dtor(&buffer);
    }
    if (TESFile_GetTESChunk(apFile) == kUnknown_ChunkTEDT) {
        TESFile_GetChunkData_uint(apFile, &unk28, 4);
        TESFile_NextChunk(apFile);
    }
}
}   // namespace ns_BGSCharacterTint_Template_Palette_LoadImpl

// @f4 0x1402a69f0  shared/tesforms/character/BGSCharacterTint.cpp:1093
namespace ns_BGSCharacterTint_Template_TextureSet_GetDefaultValue {
// Owner of a float at 0x3c; the class is not identified yet.
class TextureSet {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int unk38;
    float unk3c;

    float BGSCharacterTint_Template_TextureSet_GetDefaultValue() const;
};

// Returns the float stored at 0x3c.
float TextureSet::BGSCharacterTint_Template_TextureSet_GetDefaultValue() const
{
    return unk3c;
}
}   // namespace ns_BGSCharacterTint_Template_TextureSet_GetDefaultValue

// @f4 0x1402a6a00  shared/tesforms/character/BGSCharacterTint.cpp:1102
namespace ns_BGSCharacterTint_Template_TextureSet_CopyData {
void BSFixedStringCS_operator_assign(void* dest, const void* source);              // assigns the name string

void BSFixedString_operator_assign(void* dest, const void* source);              // copies a texture path string
void TESCondition_Copy(void* dest, const void* source, int flags);   // copies the condition list

// src: RTTI
class BGSCharacterTint
{
public:
    // src: RTTI
    class Template
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        // Copies another template of the same slot group.
        virtual void CopyFrom(const Template& other) // slot 3
        {
            int32_t group = other.GetGroup();
            if (GetGroup() == group)
            {
                BSFixedStringCS_operator_assign(name, other.name);
                flag1E = other.flag1E;
                TESCondition_Copy(conditions, other.conditions, 0);
            }
        }

        // The slot group of the template: 0 for slots below 7, 1 below 21, 2 above.
        int32_t GetGroup() const
        {
            if (slot < 7)
                return 0;
            return slot >= 0x15 ? 2 : 1;
        }

        uint8_t       name[8]; // 0x08
        uint8_t       conditions[8]; // 0x10
        int32_t       slot;       // 0x18
        uint16_t      unk1C;
        uint8_t       flag1E;     // 0x1E
    };

    // src: RTTI
    class TextureSet : public Template
    {
    public:
        virtual void CopyFrom(const Template& other);

        uint8_t  diffuse[8]; // 0x20
        uint8_t  normal[8];  // 0x28
        uint8_t  specular[8]; // 0x30
        uint32_t unk38;      // 0x38
        uint32_t unk3C;      // 0x3C
    };
};

// Copies another tint template of the same slot group, including its texture paths.
void BGSCharacterTint::TextureSet::CopyFrom(const Template& base)
{
    Template::CopyFrom(base);
    const TextureSet& other = static_cast<const TextureSet&>(base);
    if (GetGroup() == other.GetGroup())
    {
        slot = other.slot;
        BSFixedString_operator_assign(diffuse, other.diffuse);
        BSFixedString_operator_assign(normal, other.normal);
        BSFixedString_operator_assign(specular, other.specular);
        unk3C = other.unk3C;
        unk38 = other.unk38;
    }
}
}   // namespace ns_BGSCharacterTint_Template_TextureSet_CopyData

// @f4 0x1402a6ae0  shared/tesforms/character/BGSCharacterTint.cpp:1119
namespace ns_BGSCharacterTint_Template_TextureSet_LoadImpl {
struct PluginReader;
struct StringEntry;


struct TextureSetData
{
    FixedString primaryTexture;
    FixedString secondaryTexture;
    FixedString tertiaryTexture;
    uint32_t blendSettings;
    uint32_t detailSettings;
};

struct TextureSet
{
    TextureSetData& Data()
    {
        const size_t textureDataOffset = 0x20;
        return *reinterpret_cast<TextureSetData*>(reinterpret_cast<char*>(this) + textureDataOffset);
    }

    void BGSCharacterTint_Template_TextureSet_LoadImpl(PluginReader* reader);
};

FixedString* BSFixedString_operator_shl(FixedString* destination, const char* source);
void TESFile_GetChunkData_char(PluginReader* reader, char* destination);
uint32_t TESFile_GetTESChunk(PluginReader* reader);
bool TESFile_NextChunk(PluginReader* reader);
void TESFile_GetChunkData_uint(PluginReader* reader, void* destination, uint32_t size);

inline void ReadTexturePath(PluginReader* reader, char* path, FixedString& destination)
{
    TESFile_GetChunkData_char(reader, path);
    BSFixedString_operator_shl(&destination, path);
    TESFile_NextChunk(reader);
}

void TextureSet::BGSCharacterTint_Template_TextureSet_LoadImpl(PluginReader* apFile)
{
    char ctexture[260];
    ReadTexturePath(apFile, ctexture, Data().primaryTexture);
    ReadTexturePath(apFile, ctexture, Data().secondaryTexture);
    ReadTexturePath(apFile, ctexture, Data().tertiaryTexture);

    const uint32_t blendChunk = 0x42455454;
    const uint32_t detailChunk = 0x44455454;
    if (TESFile_GetTESChunk(apFile) == blendChunk)
    {
        uint32_t uiop = 0;
        TESFile_GetChunkData_uint(apFile, &uiop, sizeof(uiop));
        Data().blendSettings = uiop;
        if (!TESFile_NextChunk(apFile))
            return;
    }
    if (TESFile_GetTESChunk(apFile) == detailChunk)
    {
        TESFile_GetChunkData_uint(apFile, &Data().detailSettings, sizeof(Data().detailSettings));
        TESFile_NextChunk(apFile);
    }
}
}   // namespace ns_BGSCharacterTint_Template_TextureSet_LoadImpl

// @f4 0x1402a6e00  shared/tesforms/character/BGSCharacterTint.cpp:312
namespace ns_BGSCharacterTint_lambda_1f408fee_operator_call {
struct Item
{
    char pad00[0x10];
    uint16_t id;
};

struct Elem
{
    char pad00[0x1c];
    uint16_t id;
};

struct List
{
    char pad00[0x10];
    Elem** data;
    char pad18[8];
    uint32_t size;

    Elem** begin() { return size == 0 ? 0 : data; }
    Elem** end() { return size == 0 ? 0 : data + size; }
};

struct Ctx
{
    Item** head;
    uint32_t* out;
    uint32_t* cursor;
    uint32_t* count;
    Item*** items;
};

// src: PC_PDB_2019 0x1402a6e00
int BGSCharacterTint_lambda_1f408fee_operator_call(Ctx* ctx, List* apGroup)
{
    int result = 1;
    Elem** it = apGroup->begin();
    Elem** last = apGroup->end();
    for (; it != last; ++it)
    {
        Elem* e = *it;
        uint16_t id = e->id;
        Item** headPtr = ctx->head;
        if (headPtr[0]->id == id)
        {
            result = 0;
            *ctx->out = *ctx->cursor;
        }
        else
        {
            uint32_t idx = *ctx->cursor;
            if (idx < *ctx->count && (*ctx->items)[idx]->id == id)
                (*ctx->cursor)++;
        }
    }
    return result;
}
}   // namespace ns_BGSCharacterTint_lambda_1f408fee_operator_call

// @f4 0x1402a6ec0  shared/tesforms/character/BGSCharacterTint.cpp:343
namespace ns_BGSCharacterTint_lambda_55a838d7_operator_call {
// Produces the value that is appended to the collection.  src: reasoned name
extern "C" void* BGSCharacterTint_Entry_Clone(void* description);

// A heap-backed BSTArray: the heap allocator's data and capacity followed by the element count.  src: reasoned name
struct HeapArray {
    BSTArrayHeapAllocator heap;  // 0x00
    BSTArrayBase base;           // 0x10
};

// Appends one uninitialized slot through the shared BSTArrayBase entry point.  src: reasoned name
__forceinline uint32_t AddUninitializedSlot(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator,
                                            uint32_t capacity, uint32_t itemSize)
{
    return base->AddUninitialized(const_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), capacity, itemSize);
}

// Appends the value produced from the description to the array held by the context.  src: reasoned name
int CollectHeapPointer(void* context, void* apEntry)
{
    void* value = BGSCharacterTint_Entry_Clone(apEntry);
    HeapArray* array = *(HeapArray**)context;

    uint32_t index = AddUninitializedSlot(&array->base,
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->heap), array->heap.capacity, 8);

    int result = 1;
    void** slot = &((void**)array->heap.data)[index];
    if (slot)
        *slot = value;

    return result;
}
}   // namespace ns_BGSCharacterTint_lambda_55a838d7_operator_call

// @f4 0x1402a6f50  shared/tesforms/character/BGSCharacterTint.cpp:393
namespace ns_BGSCharacterTint_lambda_9143ac06_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// The tint layers a character can wear.
class BGSCharacterTint
{
public:
    class Template
    {
    public:
        // A tint layer of a race's template list.
        class Entry
        {
        public:
            unsigned char ucData[0x18];  // 0x00
            unsigned int eType;          // 0x18
            unsigned short usID;         // 0x1C
        };
    };

    // A tint layer applied to a character.
    class Entry
    {
    public:
        static Entry* Create(const Template::Entry& arTemplate);

        void* pVtable;               // 0x00
        const Template::Entry* pTemplate;   // 0x08
        unsigned short usID;         // 0x10
    };
};

template <class T, class A> T* begin(BSTArray<T, A>& arArray) { return arArray.size == 0 ? 0 : (T*)arArray.data; }
template <class T, class A> T* end(BSTArray<T, A>& arArray) { return arArray.size == 0 ? 0 : (T*)arArray.data + arArray.size; }

template <>
class BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push_back(BGSCharacterTint::Entry* const& arValue)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        const unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(BGSCharacterTint::Entry*));
        if (uiIndex != (unsigned int)-1)
            new (&((BGSCharacterTint::Entry**)data)[uiIndex]) BGSCharacterTint::Entry*(arValue);
    }
};

// The lambda that adds an entry for each template the character does not have yet.
struct AddMissingEntries
{
    BSContainer::ForEachResult BGSCharacterTint_lambda_9143ac06_operator_call(const BGSCharacterTint::Template::Entry* apTemplate) const;

    BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>* pEntries;  // 0x00
    const bool* pbSkipType23;                                           // 0x08
};

// src: PC_PDB_2019 0x1402a6f50
BSContainer::ForEachResult AddMissingEntries::BGSCharacterTint_lambda_9143ac06_operator_call(const BGSCharacterTint::Template::Entry* apTemplate) const
{
    const unsigned short usID = apTemplate->usID;
    BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>& rEntries = *pEntries;
    BGSCharacterTint::Entry* pEntry = 0;
    for (BGSCharacterTint::Entry** pIter = begin(rEntries), **pEnd = end(rEntries); pIter != pEnd; ++pIter)
    {
        if ((*pIter)->usID == usID)
        {
            pEntry = *pIter;
            break;
        }
    }
    if (pEntry)
    {
        pEntry->pTemplate = apTemplate;
    }
    else if (!(*pbSkipType23 && apTemplate->eType == 23))
    {
        BGSCharacterTint::Entry* pNew = BGSCharacterTint::Entry::Create(*apTemplate);
        pNew->pTemplate = apTemplate;
        pEntries->push_back(pNew);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_BGSCharacterTint_lambda_9143ac06_operator_call

// @f4 0x1402a7070  shared/tesforms/character/BGSCharacterTint.cpp:415
namespace ns_BGSCharacterTint_lambda_40579570_operator_call {
// A tint entry of a character; slot 4 asks whether the entry no longer fits a tint template.
// src: reasoned (the code reads the template index at +0x10 and calls slot 4 with the found template)
struct Entry
{
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual bool VFunc4(void* apTemplate);

    uint64_t pTemplate;
    uint16_t usIndex;
};

// The lambda that looks for a template by index: it captures the index and the result by reference.
// src: reasoned (layout from the code)
struct FindTemplateFunctor
{
    uint16_t* pIndex;
    void** ppFound;
};

// The lambda handed to ForEach: it captures the search lambda by reference.
// src: PC_PDB_2019 (BSTArray<BGSCharacterTint::Template::Group*>::ForEach<lambda> is the callee)
struct GroupVisitor
{
    FindTemplateFunctor* pFind;
    GroupVisitor(FindTemplateFunctor* apFind) : pFind(apFind) {}
};

// BSTArray<BGSCharacterTint::Template::Group*>  src: PC_PDB_2019 (callee name)
class GroupArray
{
public:
    void BSTArray_ForEach_lambda_e19177ee(const GroupVisitor& arVisitor);   // ForEach<lambda>
};

struct GroupHolder
{
    GroupArray* pGroups;
};

// Stands in for the lambda in BGSCharacterTint.cpp: it captures the template groups by reference.
// src: PC_PDB_2019 0x1402a7070 (<lambda_405795701d86322eee8b1269d7edbd09>::operator())
struct TintCleanupFunctor
{
    GroupHolder* pHolder;

    int BGSCharacterTint_lambda_40579570_operator_call(Entry* apEntry, bool& arbRemove) const;
};

// Finds the tint template with the given index in the groups, or 0.
static inline void* FindTemplate(GroupArray* apGroups, uint16_t ausIndex)
{
    void* pFound = 0;
    FindTemplateFunctor kFind = { &ausIndex, &pFound };
    apGroups->BSTArray_ForEach_lambda_e19177ee(GroupVisitor(&kFind));
    return pFound;
}

// Marks a tint entry for removal when its template is gone or rejects it; always continues.
// src: PC_PDB_2019 0x1402a7070
int TintCleanupFunctor::BGSCharacterTint_lambda_40579570_operator_call(Entry* apEntry, bool& arbRemove) const
{
    void* pFound = FindTemplate(pHolder->pGroups, apEntry->usIndex);
    arbRemove = !pFound || apEntry->VFunc4(pFound);
    return BSContainer::Continue;
}
}   // namespace ns_BGSCharacterTint_lambda_40579570_operator_call

// @f4 0x1402a7120  shared/tesforms/character/BGSCharacterTint.cpp:513
namespace ns_BGSCharacterTint_lambda_36ffe065_operator_call {

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned auiFlags);
  template <class T> __forceinline void Write(T aValue) {
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      ExpandBuffer(end);
    *reinterpret_cast<T *>(Buffer.pBuffer + iBufferPosition) = aValue;
    iBufferPosition = end;
  }
  template <class T> __forceinline void SaveData(const T *apData, unsigned auiSize = sizeof(T), unsigned auiFlags = 0) {
    if (auiSize == sizeof(T))
      Write(*apData);
    else
      SaveDataEndian(apData, auiSize, sizeof(T), auiFlags);
  }

protected:
  void ExpandBuffer(unsigned int auiMinSize);

public:
  BGSSaveLoadBuffer Buffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

namespace BGSCharacterTint {
class Entry {
public:
  virtual ~Entry();
  virtual bool GetIsIdentical(const Entry &arCompare) const;
  virtual void CopyData(const Entry &arCopy);
  virtual void SetFromTemplateDefault(const void *apTemplate);
  virtual bool GetMatchesTemplateDefault(const void *apTemplate) const;
  virtual int GetType() const;
  void *pTemplate;
  const unsigned short usIDLink;
  unsigned char cTintingValue;
};
class PaletteEntry : public Entry {
public:
  unsigned int uiTintingColor;
};
class Entries;
}

struct FindEntryFunctor {
  const unsigned short &arusID;
  BGSCharacterTint::Entry *&arpEntry;
  FindEntryFunctor(const unsigned short &ausID, BGSCharacterTint::Entry *&apEntry)
      : arusID(ausID), arpEntry(apEntry) {}
};

extern void BSTArray_ForEach_lambda_e19177ee(const BGSCharacterTint::Entries *apEntries, const FindEntryFunctor *const *apFunctor);

static __forceinline BGSCharacterTint::Entry *FindEntry(const BGSCharacterTint::Entries *apEntries,
                                                        unsigned short ausID) {
  BGSCharacterTint::Entry *pfound = 0;
  FindEntryFunctor functor(ausID, pfound);
  const FindEntryFunctor *pfunctor = &functor;
  BSTArray_ForEach_lambda_e19177ee(apEntries, &pfunctor);
  return pfound;
}

struct Closure {
  const BGSCharacterTint::Entries *pEntries;
  BGSSaveGameBuffer *&apBuffer;
};

// src: PC_PDB_2019 0x1402a7120
int BGSCharacterTint_lambda_36ffe065_operator_call(Closure *self, BGSCharacterTint::Entry *apEntry) {
  if (FindEntry(self->pEntries, apEntry->usIDLink)) {
    unsigned short uiid = apEntry->usIDLink;
    self->apBuffer->SaveData(&uiid);
    unsigned int uicolor;
    if (apEntry->GetType() == 1) {
      uicolor = static_cast<BGSCharacterTint::PaletteEntry *>(apEntry)->uiTintingColor;
      self->apBuffer->SaveData(&uicolor);
    } else {
      uicolor = 0xffffffff;
      self->apBuffer->SaveData(&uicolor);
    }
    float fvalue = apEntry->cTintingValue * 0.01f;
    self->apBuffer->SaveData(&fvalue);
  } else {
    unsigned short uiignore16 = 0xffff;
    unsigned int uiignore32 = 0xffffffff;
    float fignore = FLT_MAX;
    self->apBuffer->SaveData(&uiignore16);
    self->apBuffer->SaveData(&uiignore32);
    self->apBuffer->SaveData(&fignore);
  }
  return BSContainer::Continue;
}
}   // namespace ns_BGSCharacterTint_lambda_36ffe065_operator_call

// @f4 0x1402a7320  shared/tesforms/character/BGSCharacterTint.cpp:554
namespace ns_BGSCharacterTint_lambda_859ff83c_operator_call {
// src: PDB 1.10.155
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

// src: PDB 1.10.155
enum BGSCharacterTint_EntryType {
    Type_Palette = 1,
    Type_Texture = 2,
    Type_Unknown = 3,
};

struct TemplateEntry;
struct TemplateGroup;
struct TemplateGroups;
struct GetEntryByIDFunctor;
struct ForEachEntryFunctor;
struct ScrapStreamer;
struct Entry;
struct PaletteEntry;

void BSTArray_ForEach_lambda_e19177ee(const TemplateGroups* groups, const ForEachEntryFunctor* functor);

// BSStreamer::ScrapStreamer  // src: PDB 1.10.155
// ScrapAllocator { BufferA, uiSize } then BaseT { pLoc, usVersion }.
struct ScrapStreamer {
    void* BufferA;          // +0x00
    uint32_t uiSize;        // +0x08
    uint32_t pad0C;         // +0x0C
    uint8_t* pLoc;          // +0x10
    uint16_t usVersion;     // +0x18

    template <typename T>
    void Write(T value)
    {
        const uint8_t* pBytes = (const uint8_t*)&value;
        for (uint32_t i = 0; i < sizeof(T); ++i)
            *pLoc++ = pBytes[i];
    }
};

// BGSCharacterTint::Template::Groups::GetEntryByID::<lambda>  // src: PDB 1.10.155
struct GetEntryByIDFunctor {
    unsigned short* ausID;          // +0x00
    TemplateEntry** pret;           // +0x08
};

// BGSCharacterTint::Template::Groups::ForEachEntry::<lambda>  // src: PDB 1.10.155
struct ForEachEntryFunctor {
    const GetEntryByIDFunctor* t;   // +0x00
};

// BGSCharacterTint::Template::Groups  // src: PDB 1.10.155
// GroupsA (BSTArray<TemplateGroup*,BSTArrayHeapAllocator>) sits at offset 0.
struct TemplateGroups {
    char GroupsA[0x18];

    TemplateEntry* GetEntryByID(uint16_t ausID) const
    {
        TemplateEntry* pret = nullptr;
        GetEntryByIDFunctor findEntry = { &ausID, &pret };
        ForEachEntryFunctor forEachEntry = { &findEntry };
        BSTArray_ForEach_lambda_e19177ee(this, &forEachEntry);
        return pret;
    }
};

// BGSCharacterTint::Entry  // src: PDB 1.10.155
struct Entry {
    virtual void dtr_Entry();                                       // vtable slot 0
    virtual bool GetIsIdentical(const Entry* apEntry);          // slot 1
    virtual void CopyData(const Entry* apEntry);                // slot 2
    virtual void SetFromTemplateDefault(const TemplateEntry* apEntry);  // slot 3
    virtual bool GetMatchesTemplateDefault(const TemplateEntry* apEntry); // slot 4
    virtual BGSCharacterTint_EntryType GetType();                   // slot 5
    virtual void LoadFromImpl(const ScrapStreamer* apStreamer);     // slot 6

    void* pTemplate;            // +0x08
    uint16_t usIDLink;          // +0x10
    uint8_t cTintingValue;      // +0x12
};

// BGSCharacterTint::PaletteEntry  // src: PDB 1.10.155
struct PaletteEntry : Entry {
    uint32_t uiTintingColor;    // +0x18
    uint16_t usSwatchID;        // +0x1C
};

// BGSCharacterTint::Entries::SaveToBuffer::<lambda_859ff83ce246fbbabbc08848e3d24d88>  // src: PC_PDB_2019 0x1402a7320
struct SaveToBufferFunctor {
    const TemplateGroups* arTemplate;   // +0x00
    ScrapStreamer* arStreamer;          // +0x08

    BSContainer::ForEachResult operator()(Entry* apEntry);
};

BSContainer::ForEachResult SaveToBufferFunctor::operator()(Entry* apEntry)
{
    const TemplateEntry* pTemplateEntry = arTemplate->GetEntryByID(apEntry->usIDLink);
    if (pTemplateEntry != nullptr)
    {
        arStreamer->Write(apEntry->usIDLink);
        if (apEntry->GetType() == Type_Palette)
            arStreamer->Write(static_cast<PaletteEntry*>(apEntry)->uiTintingColor);
        else
            arStreamer->Write((uint32_t)0xFFFFFFFF);
        arStreamer->Write((float)apEntry->cTintingValue * 0.01f);
    }
    else
    {
        arStreamer->Write((uint16_t)0xFFFF);
        arStreamer->Write((uint32_t)0xFFFFFFFF);
        arStreamer->Write(3.402823466e38f);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSCharacterTint_lambda_859ff83c_operator_call

// @f4 0x1402a74f0  shared/tesforms/character/BGSCharacterTint.cpp:707
namespace ns_BGSCharacterTint_lambda_0fa61855_operator_call {
// BGSCharacterTint::Entry, stand-in with the fields this code touches
struct TintEntry
{
    uint8_t pad00[0x10];
    uint16_t formId;      // +0x10, the wanted entry's key
    uint8_t pad12[0x0A];
    uint16_t tintIndex;   // +0x1c, this entry's key
};

// BSTArray<BGSCharacterTint::Entry*> as this code sees it
struct TintEntryArray
{
    TintEntry** begin() const { return count == 0 ? 0 : entries; }
    TintEntry** end() const { return count == 0 ? 0 : entries + count; }

    uint8_t pad00[0x10];
    TintEntry** entries;   // +0x10
    uint8_t pad18[0x08];
    uint32_t count;        // +0x20
};

// the lambda's captured state
struct TintMatchContext
{
    TintEntry** wanted;    // +0x00, address of the wanted entry slot
    uint8_t* table;        // +0x08, scatter table (SetAtImpl's this is table + 8)
    uint32_t* counter;     // +0x10, the index passed to SetAtImpl and raised per entry
};

extern "C" bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2(void* table, void* wantedSlot, uint32_t* index);

// src: PC_PDB_2019 0x1402a74f0
uint32_t BGSCharacterTint_lambda_0fa61855_operator_call(TintMatchContext* context, const TintEntryArray* apGroup)
{
    uint32_t result = 1;
    TintEntry** current = apGroup->begin();
    TintEntry** end = apGroup->end();
    for (; current != end; ++current)
    {
        TintEntry* entry = *current;
        TintEntry* wanted = *context->wanted;
        if (wanted->formId == entry->tintIndex)
        {
            BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2(context->table + 8, context->wanted, context->counter);
            result = 0;
        }
        ++*context->counter;
    }
    return result;
}
}   // namespace ns_BGSCharacterTint_lambda_0fa61855_operator_call

// @f4 0x1402a7590  shared/tesforms/character/BGSCharacterTint.cpp:723
namespace ns_BGSCharacterTint_lambda_4ca0cd41_operator_call {
namespace BSCRC32 {
    void __cdecl GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// src: PC_PDB_2019 0x1402a7590
struct TintEntry {
    const void* key;        // 0x00
    unsigned int value;     // 0x08
    unsigned int pad;       // 0x0c
    TintEntry* next;        // 0x10
};

struct TintTable {
    char pad0[0xc];
    unsigned int count;         // 0x0c
    char pad1[0x8];
    TintEntry* terminator;      // 0x18
    char pad2[0x8];
    TintEntry* entries;         // 0x28
};

union TintPtrBits {
    TintEntry* ptr;
    unsigned __int64 bits;
};

struct TintCompare {
    TintTable* table;           // 0x00
    // src: PC_PDB_2019 0x1402a7590 - character-tint entry sort comparator
    int operator()(const void* key1, const void* key2) const;
};

static TintEntry* FindEntry(TintTable* t, const void* key, unsigned int crc)
{
    TintEntry* found = nullptr;
    if (t->entries != nullptr)
    {
        TintEntry* entry = &t->entries[crc & (t->count - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != nullptr && entry != t->terminator);
        }
    }
    return found;
}

int TintCompare::operator()(const void* key1, const void* key2) const
{
    TintTable* t = this->table;
    int result = 0;
    unsigned int value1 = 0;

    unsigned int crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key1, 0);
    TintPtrBits bits1;
    bits1.ptr = FindEntry(t, key1, crc);
    if (bits1.ptr != nullptr)
        value1 = bits1.ptr->value;

    unsigned int value2 = 0;
    t = this->table;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)key2, 0);
    TintPtrBits bits2;
    bits2.ptr = FindEntry(t, key2, crc);
    if (bits2.ptr != nullptr)
    {
        value2 = bits2.ptr->value;
        if (value1 < value2)
            return -1;
    }
    if (value1 > value2)
        result = 1;
    return result;
}
}   // namespace ns_BGSCharacterTint_lambda_4ca0cd41_operator_call

// @f4 0x1402a7720  shared/tesforms/character/BGSCharacterTint.cpp:927
namespace ns_BGSCharacterTint_lambda_7848109b_operator_call {
// addr: 0x1402a7720
// src: reasoned, PC_PDB_2019 0x1402a7720

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference);
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t BGSColorForm_RTTI_Type_Descriptor[];

void* TESForm_GetFile(void* form, int index);
void TESForm_AddCompileIndex(uint32_t* formId, void* file);
void* TESForm_GetFormByNumericID(uint32_t formId);

struct TintOwner {
    uint8_t unk00[0x28];
    uint32_t count;
};

union TintSlot {
    uint32_t formId;
    void* object;
};

struct Lambda {
    void** form;
    uint32_t* index;
    TintOwner* owner;
};

int BGSCharacterTint_lambda_7848109b_operator_call(Lambda* self, TintSlot* arValue, bool* arRemove)
{
    uint32_t uiid = arValue->formId;
    if (uiid != 0) {
        void* form = *self->form;
        uiid = arValue->formId;
        if (form == 0)
            goto done;
        TESForm_AddCompileIndex(&uiid, TESForm_GetFile(form, -1));
        arValue->object = __RTDynamicCast(TESForm_GetFormByNumericID(uiid), 0, TESForm_RTTI_Type_Descriptor, BGSColorForm_RTTI_Type_Descriptor, 0);
        if (arValue->object != 0)
            goto done;
    }
    {
        TintOwner* owner = self->owner;
        uint32_t count = owner->count;
        if (*self->index < count)
            owner->count = count - 1;
        *arRemove = true;
    }
done:
    ++*self->index;
    return BSContainer::Continue;
}
}   // namespace ns_BGSCharacterTint_lambda_7848109b_operator_call

// @f4 0x1402a7890  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSCharacterTint_lambda_5b9aedcc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSCharacterTint_lambda_5b9aedcc_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSCharacterTint_lambda_5b9aedcc_operator_call

// @f4 0x1402a7920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCharacterTint_lambda_ff872916_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSCharacterTint_lambda_ff872916_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSCharacterTint_lambda_ff872916_operator_call

// @f4 0x1402a7970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSCharacterTint_lambda_ff872916_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSCharacterTint_lambda_ff872916_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSCharacterTint_lambda_ff872916_helper_func_cdecl

// @f4 0x1402a7b80  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_4ca0cd41 {
class PipboyObject;

namespace {
struct ItemEntrySorter {};
}

extern int BGSCharacterTint_lambda_4ca0cd41_operator_call(const void* self, PipboyObject* apP0, PipboyObject* apP1);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef PipboyObject* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x140c14d10
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && BGSCharacterTint_lambda_4ca0cd41_operator_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && BGSCharacterTint_lambda_4ca0cd41_operator_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_4ca0cd41

// @f4 0x1402a7c70  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_4ca0cd41 {
unsigned int ArrayPartitionRecursive_lambda_4ca0cd41(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_4ca0cd41(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_lambda_4ca0cd41(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_4ca0cd41(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_4ca0cd41

// @f4 0x1402a7d00  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSCharacterTint_Entry: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSCharacterTint_Entry(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1402a7d20  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSCharacterTint_Entry_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BGSCharacterTint_Entry_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BGSCharacterTint_Entry_BSIntToType

// @f4 0x1402a7d40  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator {
struct OwnedEntry;

struct OwnedEntryDispatch
{
    void (*destroy)(OwnedEntry*, uint32_t flags);
};

struct OwnedEntry
{
    OwnedEntryDispatch* dispatch;
};

struct OwnedEntryArray
{
    OwnedEntry** entries;
    size_t capacity;
    uint32_t count;

    OwnedEntry** Begin()
    {
        return count == 0 ? 0 : entries;
    }

    OwnedEntry** End()
    {
        return count == 0 ? 0 : entries + count;
    }
};

void BSTArrayHeapAllocator_Deallocate(OwnedEntryArray* array);

void ClearArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator(OwnedEntryArray* arArray, bool abFreeMemory)
{
    OwnedEntry** first = arArray->Begin();
    OwnedEntry** last = arArray->End();
    for (; first != last; ++first)
    {
        OwnedEntry* entry = *first;
        if (entry)
            entry->dispatch->destroy(entry, 1);
    }

    if (arArray->entries)
    {
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(arArray);
        arArray->count = 0;
    }
}
}   // namespace ns_ClearArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator

// @f4 0x1402a7dd0  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach_Template_Group(RecordArray* array, DestroyFunctor* functor);

void ClearArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator(RecordArray* array, bool abFreeMemory)
{
    DestroyFunctor functor;
    BSTArray_ForEach_Template_Group(array, &functor);
    if (array->heap.data) {
        if (abFreeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator

// @f4 0x1402a8140  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_7848109b {

class TESFile;

// One entry of the color list: a form ID while loading, the resolved form afterwards.
struct ColorEntry
{
    union
    {
        uint32_t formID;
        TESForm* form;
    };
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

struct ColorIterator
{
    ColorIterator(ColorEntry* entry) : entry(entry) {}
    // The end of an array of size entries starting at data (null when the array is empty).
    ColorIterator(ColorEntry* data, uint32_t size) : entry(!size ? 0 : data + size) {}
    ~ColorIterator() {}

    ColorEntry* entry;
};

struct ColorArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct FileHolder
{
    TESFile* file;
};

struct Palette
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t remaining;
};

struct ResolveContext
{
    FileHolder* holder;
    uint32_t* processed;
    Palette* counters;
};

void* TESForm_GetFile(TESFile* file, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formID, void* fileInfo);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

void BSTArray_ConditionalRemove_Template(ColorArray* list, ResolveContext* aFunctor, bool abRemoveFast)
{
    uint32_t formID;
    ColorIterator it(!list->size ? 0 : static_cast<ColorEntry*>(list->data));
    while (it.entry != ColorIterator(static_cast<ColorEntry*>(list->data), list->size).entry && true)
    {
        bool failed = false;
        uint32_t entryID = it.entry->formID;
        formID = entryID;
        if (entryID != 0)
        {
            TESFile* file = aFunctor->holder->file;
            formID = entryID;
            if (!file)
                goto next;
            TESForm_AddCompileIndex(&formID, TESForm_GetFile(file, -1));
            it.entry->form = dynamic_cast<BGSColorForm*>(TESForm_GetFormByNumericID(formID));
            if (it.entry->form)
                goto next;
        }
        if (*aFunctor->processed < aFunctor->counters->remaining)
            aFunctor->counters->remaining = aFunctor->counters->remaining - 1;
        failed = true;
next:
        ++*aFunctor->processed;
        if (failed)
        {
            if (abRemoveFast)
            {
                uint32_t index = (uint32_t)(it.entry - static_cast<ColorEntry*>(list->data));
                uint32_t after = list->size - index - 1;
                uint32_t count = after < 1 ? after : 1;
                list->MoveItems(list->data, index, list->size - count, count, sizeof(ColorEntry));
                --list->size;
                it = ColorIterator(!list->size ? 0 : static_cast<ColorEntry*>(list->data) + index);
            }
            else
            {
                uint32_t index = (uint32_t)(it.entry - static_cast<ColorEntry*>(list->data));
                if (list->size == 1)
                {
                    if (list->data)
                        list->size = 0;
                }
                else
                {
                    list->MoveItems(list->data, index, index + 1, list->size - index - 1, sizeof(ColorEntry));
                    --list->size;
                }
                it = ColorIterator(!list->size ? 0 : static_cast<ColorEntry*>(list->data) + index);
            }
        }
        else
        {
            ++it.entry;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_7848109b

// @f4 0x1402a8410  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BGSCharacterTint {
namespace BGSCharacterTint {
namespace Template {
class Palette
{
public:
    struct ColorValue
    {
        void* pColor;
        float fAlpha;
        uint32_t uiBlendOperation;
        uint16_t usTemplateIndex;
    };
};
}
}

typedef BGSCharacterTint::Template::Palette::ColorValue LocalColorValue;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

struct BGSCharacterTint_Template_Palette_ColorValue;

class BGSCharacterTint_Template_Palette_ColorValueArray
{
public:
    uint32_t Add(const BGSCharacterTint_Template_Palette_ColorValue& arItem);
};

template <>
inline uint32_t BSTArray<LocalColorValue, BSTArrayHeapAllocator>::Add(const LocalColorValue& arItem)
{
    return reinterpret_cast<BGSCharacterTint_Template_Palette_ColorValueArray*>(this)->Add(
        reinterpret_cast<const BGSCharacterTint_Template_Palette_ColorValue&>(arItem));
}

// src: PC_PDB_2019 0x1402a8410
template <>
template <>
bool BSTArray<LocalColorValue, BSTArrayHeapAllocator>::CopyTo<LocalColorValue, BSTArrayHeapAllocator>(BSTArray<LocalColorValue, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(LocalColorValue)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BGSCharacterTint

// @f4 0x1402a8570  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Entry(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1402a85c0  bscore/bstarrayalg.h:220
namespace ns_Find_BGSCharacterTint_Entry_BSTArrayHeapAllocator_BGSCharacterTint_Entry {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BGSCharacterTint_Entry_BSTArrayHeapAllocator_BGSCharacterTint_Entry(BGSCharacterTint_EntryPtrArray& arArray, BGSCharacterTint_Entry*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSCharacterTint_Entry**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSCharacterTint_Entry_BSTArrayHeapAllocator_BGSCharacterTint_Entry

// @f4 0x1402a8610  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSCharacterTint_Entry {
class Entry
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Entry** begin() const { return empty() ? 0 : data; }
    Entry** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_BGSCharacterTint_Entry();

    Entry** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_BGSCharacterTint_Entry()
{
    for (Entry* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_BGSCharacterTint_Entry

// @f4 0x1402a8670  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_Template_Group {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class Base_BSFixedStringCS_dtor
{
public:
    ~Base_BSFixedStringCS_dtor() throw();
    char pad[0x10];
};

class RawArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~RawArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Entry : public Base_BSFixedStringCS_dtor
{
public:
    ~Entry() throw() {}

    static void operator delete(void* p) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }

    RawArray items;   // 0x10
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    Entry** begin() { return size == 0 ? 0 : (Entry**)data; }
    Entry** end() { return size == 0 ? 0 : (Entry**)data + size; }

    int BSTArray_ForEach_Template_Group();
};

int EntryArray::BSTArray_ForEach_Template_Group()
{
    Entry** it = begin();
    Entry** last = end();
    for (; it != last; ++it)
    {
        Entry* entry = *it;
        if (entry)
            delete entry;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_Template_Group

// @f4 0x1402a8750  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_0fa61855 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int auiSeed);
}

template <class T>
class SimpleArrayIterator
{
public:
    SimpleArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    SimpleArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const SimpleArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T>
class SimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    __forceinline SimpleArrayIterator<T> begin() const
    {
        T* pFirst;
        if (!size)
            pFirst = 0;
        else
            pFirst = (T*)data;
        return SimpleArrayIterator<T>(pFirst);
    }

    __forceinline SimpleArrayIterator<T> end() const
    {
        T* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = (T*)data + size;
        return SimpleArrayIterator<T>(pLast);
    }
};

namespace BGSCharacterTint
{
class Entry
{
public:
    virtual ~Entry();

    void* pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
};

namespace Template
{
class Entry
{
public:
    virtual ~Entry();

    unsigned char Name[0x8];
    void* pChargenConditions;
    unsigned int eSlot;
    unsigned short usUniqueID;
    unsigned char cFlags;
};

class Group
{
public:
    unsigned char Name[0x8];
    unsigned int uiID;
    unsigned int uiChargenIndex;
    SimpleArray<Entry*> Entries;
};
}
}


struct TintScatterEntry;

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint(void* apTable, TintScatterEntry* apEntries, unsigned int auiHash, BGSCharacterTint::Entry* const& arKey, const unsigned int& arValue, NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash_BGSCharacterTint_Entry(void* apTable);

struct TintEntryHashPolicy
{
    __forceinline unsigned int operator()(BGSCharacterTint::Entry* const& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey, 0);
        return uiCRC;
    }
};

class TintPositionScatterTable
{
public:
    __forceinline void Insert(BGSCharacterTint::Entry* const& arKey, const unsigned int& arValue)
    {
        NoOpPreviousValueFunctor functor;
        unsigned int uiHash = TintEntryHashPolicy()(arKey);
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint(this, pEntries, uiHash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_BGSCharacterTint_Entry(this);
    }

    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiCapacity;
    void* pEOL;
    unsigned __int64 uiPad18;
    TintScatterEntry* pEntries;
};

class TintPositionMap
{
public:
    unsigned __int64 uiPad00;
    TintPositionScatterTable kTable;
};

struct TintPositionFinder
{
    BGSCharacterTint::Entry*& rpEntry;
    TintPositionMap& rPositionInTemplateMap;
    unsigned int& ruiCursor;

    __forceinline BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* apGroup) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (BGSCharacterTint::Template::Entry* pTemplateEntry : apGroup->Entries)
        {
            if (rpEntry->usIDLink == pTemplateEntry->usUniqueID)
            {
                rPositionInTemplateMap.kTable.Insert(rpEntry, ruiCursor);
                eResult = BSContainer::kStop;
            }
            ++ruiCursor;
        }
        return eResult;
    }
};

class TintGroupArray : public SimpleArray<BGSCharacterTint::Template::Group*>
{
public:
    BSContainer::ForEachResult BSTArray_ForEach_lambda_0fa61855(const TintPositionFinder& arFunctor) const;
};

// BSTArray<BGSCharacterTint::Template::Group*>::ForEach over a BGSCharacterTint.cpp lambda
BSContainer::ForEachResult TintGroupArray::BSTArray_ForEach_lambda_0fa61855(const TintPositionFinder& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSCharacterTint::Template::Group* pGroup : *this)
    {
        eResult = functor(pGroup);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_0fa61855

// @f4 0x1402a88e0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_14051744 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace BGSCharacterTint {
enum EntrySlot {
    kEntrySlot_Invalid = -1
};
}



namespace BGSCharacterTint {
namespace Template {
struct Entry;
struct Group;
}
}

struct BGSCharacterTint::Template::Entry {
    void* pVftable;
    BGSLocalizedString Name;
    TESCondition ChargenConditions;
    BGSCharacterTint::EntrySlot eSlot;
    uint16_t usUniqueID;
    uint8_t cFlags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* pCurrent;

        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const {
            return *pCurrent;
        }

        const_iterator& operator++() {
            ++pCurrent;
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const_iterator it = begin();
        const_iterator itEnd = end();
        while (it != itEnd) {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue) {
                break;
            }
            ++it;
        }
        return eResult;
    }
};

struct BGSCharacterTint::Template::Group {
    BGSLocalizedString Name;
    uint32_t ID;
    uint32_t ChargenIndex;
    BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator> EntriesA;
};

struct FindEntryContext {
    BGSCharacterTint::EntrySlot* aeSlot;
    BGSCharacterTint::Template::Entry** pret;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Entry* pEntry) const {
        if (pEntry->eSlot == *aeSlot) {
            *pret = pEntry;
        }
        return *pret == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

struct ForEachEntryLambda {
    const FindEntryContext* t;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* pGroup) const {
        return pGroup->EntriesA.ForEach(*t);
    }
};

// src: PC_PDB_2019 0x1402a88e0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>::ForEach<ForEachEntryLambda>(const ForEachEntryLambda& functor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const_iterator it = begin();
    const_iterator itEnd = end();
    while (it != itEnd) {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue) {
            break;
        }
        ++it;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_14051744

// @f4 0x1402a89c0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_1f408fee {
struct Item;
struct Context;

uint32_t BGSCharacterTint_lambda_1f408fee_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_1f408fee(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSCharacterTint_lambda_1f408fee_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_1f408fee

// @f4 0x1402a8a30  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_36ffe065 {
struct Item;
struct Context;

uint32_t BGSCharacterTint_lambda_36ffe065_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_36ffe065(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSCharacterTint_lambda_36ffe065_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_36ffe065

// @f4 0x1402a8aa0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_55a838d7 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

namespace Tint {
struct Entry;
}

// Returns a new copy of a tint entry.  src: modding community (symbol map)
Tint::Entry* CloneCharacterTintEntry(Tint::Entry* entry);

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<Tint::Entry*> on the heap allocator.
class Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(Tint::Entry* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Tint::Entry*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        Tint::Entry** slot = static_cast<Tint::Entry**>(data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

// Adds a copy of every visited entry to another array.
struct Unknown_Clone {
    Unknown_Result operator()(Tint::Entry* const& entry) const
    {
        Tint::Entry* copy = CloneCharacterTintEntry(entry);
        copies.Add(copy);
        return kContinue;
    }

    Entries& copies;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Tint::Entry** item) : item(item) {}
    Tint::Entry**& Get() { return item; }
    Tint::Entry*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Tint::Entry** item;
};

// A BSTArray<BGSCharacterTint::Entry*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Tint::Entry** first = nullptr;
        if (size) {
            first = static_cast<Tint::Entry**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Tint::Entry** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Tint::Entry**>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Visits every entry until the functor stops.  src: PC_PDB_2019 0x1402a8aa0 (BSTArray::ForEach)
    Unknown_Result BSTArray_ForEach_lambda_55a838d7(Unknown_Clone& functor);
};

Unknown_Result Unknown_Array::BSTArray_ForEach_lambda_55a838d7(Unknown_Clone& functor)
{
    Unknown_Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_55a838d7

// @f4 0x1402a8c50  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_859ff83c {
struct Record;
struct RecordWriter;
struct RecordCollection
{
    Record** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

int BGSCharacterTint_lambda_859ff83c_operator_call(RecordWriter* writer, Record* record);

int BSTArray_ForEach_lambda_859ff83c(const RecordCollection* collection, RecordWriter* functor)
{
    Record** end = 0;
    Record** begin = end;
    if (collection->count)
        begin = collection->entries;
    if (collection->count)
        end = collection->entries + collection->count;

    int result = 1;
    for (; begin != end; ++begin)
    {
        const int status = BGSCharacterTint_lambda_859ff83c_operator_call(functor, *begin);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_859ff83c

// @f4 0x1402a8cc0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_9143ac06 {
struct Item;
struct Context;

uint32_t BGSCharacterTint_lambda_9143ac06_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_9143ac06(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSCharacterTint_lambda_9143ac06_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_9143ac06

// @f4 0x1402a8d30  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_c2be6e5a {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BGSCharacterTint
{
    namespace Template
    {
        class Option;
        class Group;
    }
}

class OptionVisitor
{
public:
    BSContainer::ForEachResult BGSCharacterTint_lambda_9143ac06_operator_call(BGSCharacterTint::Template::Option* apOption) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    BSContainer::ForEachResult ForEachOption(const OptionVisitor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor.BGSCharacterTint_lambda_9143ac06_operator_call(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Group
        {
        public:
            const char* pNameData;
            unsigned __int64 uiNamePad;
            BSTArray<Option*, BSTArrayHeapAllocator> OptionsA;
        };
    }
}

class GroupVisitor
{
public:
    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* apGroup) const { return apGroup->OptionsA.ForEachOption(rOptionFunctor); }

    const OptionVisitor& rOptionFunctor;
};

struct TintGroupArray : public BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
{
    BSContainer::ForEachResult BSTArray_ForEach_lambda_c2be6e5a(const GroupVisitor& functor) const;
};

// src: PC_PDB_2019 0x1402a8d30
BSContainer::ForEachResult TintGroupArray::BSTArray_ForEach_lambda_c2be6e5a(const GroupVisitor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_c2be6e5a

// @f4 0x1402a8e00  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_e19177ee {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* ptr;

        const_iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const_iterator it = begin(), endIt = end(); it != endIt; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Entry
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint32_t unk18;
            uint16_t usUniqueID;
        };

        class Group
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            BSTArray<Entry*, BSTArrayHeapAllocator> entries;
        };
    }
}

struct FindTintEntryInner
{
    const uint16_t* pID;
    BGSCharacterTint::Template::Entry** ppResult;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Entry* pEntry) const
    {
        if (pEntry->usUniqueID == *pID)
            *ppResult = pEntry;
        return *ppResult == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

struct FindTintGroupFunctor
{
    const FindTintEntryInner* pInner;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* pGroup) const
    {
        return pGroup->entries.ForEach(*pInner);
    }
};

struct TintGroupArray : BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
{
    BSContainer::ForEachResult BSTArray_ForEach_lambda_e19177ee(const FindTintGroupFunctor& functor) const;
};

BSContainer::ForEachResult TintGroupArray::BSTArray_ForEach_lambda_e19177ee(const FindTintGroupFunctor& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const_iterator it = begin(), endIt = end(); it != endIt; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e19177ee

// @f4 0x1402a8f50  shared/tesforms/character/BGSCharacterTint.h:219
// addr: 0x1402a9010
// src: reasoned name

extern "C" void BSTArray_ForEach_lambda_e19177ee(void*, void*);

void BGSCharacterTint_Template_Groups_ForEachEntry_lambda_7d5d05b2(void* a, void* b)
{
    void* first = a;
    void* value = b;
    BSTArray_ForEach_lambda_e19177ee(first, &value);
}

// @f4 0x1402a8fe0  shared/tesforms/character/BGSCharacterTint.h:219
namespace ns_BGSCharacterTint_Template_Groups_ForEachEntry_lambda_81981a6f {
// addr: 0x1402a9010
// src: reasoned name

extern "C" void BSTArray_ForEach_lambda_14051744(void*, void*);

void BGSCharacterTint_Template_Groups_ForEachEntry_lambda_81981a6f(void* a, void* t)
{
    void* first = a;
    void* value = t;
    BSTArray_ForEach_lambda_14051744(first, &value);
}
}   // namespace ns_BGSCharacterTint_Template_Groups_ForEachEntry_lambda_81981a6f

// @f4 0x1402a9010  shared/tesforms/character/BGSCharacterTint.h:219
namespace ns_BGSCharacterTint_Template_Groups_ForEachEntry_lambda_9143ac06 {
// addr: 0x1402a9010
// src: reasoned name

extern "C" void BSTArray_ForEach_lambda_c2be6e5a(void*, void*);

void BGSCharacterTint_Template_Groups_ForEachEntry_lambda_9143ac06(void* a, void* t)
{
    void* first = a;
    void* value = t;
    BSTArray_ForEach_lambda_c2be6e5a(first, &value);
}
}   // namespace ns_BGSCharacterTint_Template_Groups_ForEachEntry_lambda_9143ac06

// @f4 0x1402a9050  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint {
struct Node
{
    void* key;
    uint32_t value;
    uint8_t unknown00c[4];
    Node* next;
};

struct BucketTable
{
    uint8_t unknown000[4];
    uint32_t count;
    uint8_t unknown008[8];
    Node* sentinel;
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint(BucketTable* table, Node* apTable, uint32_t auiHashValue, void** aKey, uint32_t* aValue)
{
    Node* found = NULL;
    if (apTable != NULL)
    {
        uint64_t index = (uint64_t)(table->count - 1) & auiHashValue;
        Node* node = &apTable[index];
        if (node != NULL && node->next != NULL)
        {
            void* searchKey = *aKey;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            }
            while (node != NULL && node != table->sentinel);
        }
    }
    bool foundAny = (found != NULL);
    if (foundAny)
        *aValue = found->value;
    return foundAny;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint

// @f4 0x1402a90c0  shared/fileio/TESFile.h:665
namespace ns_TESFile_GetChunkDataStructArrayStream {
// addr: 0x1402a90c0
// src: reasoned

struct ScrapStreamer
{
    uint8_t* buffer;
    uint32_t size;
    uint8_t* cursor;
    uint16_t version;
};


struct ColorValue
{
    void*    color;
    float    value;
    int32_t  blendOp;
    uint16_t swatchID;

    void BGSCharacterTint_Template_Palette_ColorValue_LoadFrom(const ScrapStreamer& streamer);
};

struct TESFile
{
    bool TESFile_GetChunkData_uint(void* data, uint32_t size);

    char                 pad0[0x29C];
    FORM m_currentform;
    int32_t              m_currentchunkID;
    uint32_t             m_actualChunkSize;
};

extern "C" void __fastcall BSStreamer_ScrapAllocator_Allocate(void* streamer);
extern "C" void __fastcall BSStreamer_ScrapAllocator_Free(void* streamer);

bool __fastcall TESFile_GetChunkDataStructArrayStream(TESFile* file, ColorValue* apData, uint32_t auiCount)
{
    ScrapStreamer streamer;
    streamer.size = file->m_actualChunkSize;
    BSStreamer_ScrapAllocator_Allocate(&streamer);
    streamer.cursor = streamer.buffer;
    streamer.version = file->m_currentform.sFormVersion;
    bool ok = file->TESFile_GetChunkData_uint(streamer.buffer, file->m_actualChunkSize);
    if (ok && auiCount != 0)
    {
        for (uint64_t i = auiCount; i != 0; --i)
        {
            apData->BGSCharacterTint_Template_Palette_ColorValue_LoadFrom(streamer);
            ++apData;
        }
    }
    BSStreamer_ScrapAllocator_Free(&streamer);
    return ok;
}
}   // namespace ns_TESFile_GetChunkDataStructArrayStream

// @f4 0x1402a9170  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSColorForm_DEFINED")
namespace ns_TESForm_InitItemTT_BGSColorForm {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSColorForm_DEFINED
#define F4_FORM_REFERENCE_BGSColorForm_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSColorForm(FormReference<BGSColorForm>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSColorForm*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSColorForm
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSColorForm_DEFINED")

// @f4 0x1402a91f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSCharacterTint_Entry {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_BGSCharacterTint_Entry(Map* m, DestroyFn aFunctor, bool abFreeMemory) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                aFunctor(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSCharacterTint_Entry

// @f4 0x1402a9290  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BGSCharacterTint_Entry_lambda_4ca0cd41_BSTArrayHeapAllocator {
// src: PDB 1.10.155
struct BGSCharacterTintEntry;

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator> layout:
// The template embeds the allocator functor (vtable at 0x00, data at 0x08, capacity at 0x10)
// followed by BSTArrayBase::size. But size is at 0x10 in the disassembly, so capacity and size
// share the offset — the template must lay out differently.
// Disassembly: mov esi, [rcx+0x10] reads size. So size is at 0x10.
struct BSTArray_BGSCharacterTintEntry {
    void* vtable;           // +0x00 (IAllocatorFunctor vtable)
    void* data;             // +0x08
    uint32_t size;          // +0x10
};

// Forward declarations for callees
unsigned int __fastcall ArrayPartitionRecursive_lambda_4ca0cd41(
    BSTArray_BGSCharacterTintEntry* array,
    void* functor,
    unsigned int lo,
    unsigned int hi);

void __fastcall ArrayQuickSortRecursive_lambda_4ca0cd41(
    BSTArray_BGSCharacterTintEntry* array,
    void* functor,
    unsigned int lo,
    unsigned int hi);

// QuickSort<BGSCharacterTint::Entry*,<lambda_4ca0cd413df6d902f019a1f39ee409a0>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
void __fastcall QuickSort_BGSCharacterTint_Entry_lambda_4ca0cd41_BSTArrayHeapAllocator(
    BSTArray_BGSCharacterTintEntry* arArray,
    void* arFunctor)
{
    unsigned int iSize = arArray->size;
    if (iSize > 1)
    {
        unsigned int v5 = iSize - 1;
        if (v5 != 0)
        {
            unsigned int v6 = ArrayPartitionRecursive_lambda_4ca0cd41(arArray, arFunctor, 0, v5);
            unsigned int v7 = v6;
            if (v6 != 0)
                ArrayQuickSortRecursive_lambda_4ca0cd41(arArray, arFunctor, 0, v6 - 1);
            if (v7 < arArray->size - 1)
                ArrayQuickSortRecursive_lambda_4ca0cd41(arArray, arFunctor, v7 + 1, v5);
        }
    }
}
}   // namespace ns_QuickSort_BGSCharacterTint_Entry_lambda_4ca0cd41_BSTArrayHeapAllocator

// @f4 0x1402a9310  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Entry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Entry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint

// @f4 0x1402a9480  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint {
void BSTScatterTableBase_Rehash_BGSCharacterTint_Entry(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSCharacterTint_Entry(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint

// @f4 0x1402a9540  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_ctor

// @f4 0x1402a9560  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_Palette {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Palette(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Palette

// @f4 0x1402a9640  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BGSCharacterTint_Entry_unsigned_int_ctor {
extern const char BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BGSCharacterTint_Entry_unsigned_int_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BGSCharacterTint_Entry_unsigned_int_ctor

// @f4 0x1402a96a0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BGSCharacterTint {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BGSCharacterTint(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSCharacterTint

// @f4 0x1402a9700  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BGSCharacterTint {
extern const char BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BGSCharacterTint(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BGSCharacterTint

// @f4 0x1402a97c0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BGSCharacterTint {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BGSCharacterTint(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BGSCharacterTint

// @f4 0x1402a9800  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BGSCharacterTint_Entry_unsigned_int_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BGSCharacterTint_Entry_unsigned_int_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BGSCharacterTint_Entry_unsigned_int_ctor

// @f4 0x1402a98a0  shared/tesforms/character/BGSCharacterTint.h:280
namespace ns_BGSCharacterTint_Template_Entry_ctor {
// BGSLocalizedString constructor. // src: PDB 1.10.155
extern void BGSLocalizedString_ctor(void* aName);

// TESCondition constructor. // src: PDB 1.10.155
extern void TESCondition_ctor(void* aConditions);

// Vftable of BGSCharacterTint::Template::Entry. // src: PDB 1.10.155
extern const unsigned char BGSCharacterTint_Template_Entry_vftable[];

// Layout of BGSCharacterTint::Template::Entry. // src: PDB 1.10.155
struct Entry
{
    const unsigned char* vftable; // 0x00
    char Name[8];                 // 0x08
    char ChargenConditions[8];    // 0x10
    int eSlot;                    // 0x18
    unsigned short usUniqueID;    // 0x1c
    unsigned char cFlags;         // 0x1e
};

// BGSCharacterTint::Template::Entry::Entry. // src: PDB 1.10.155
Entry* BGSCharacterTint_Template_Entry_ctor(Entry* aEntry, int aeSlot, unsigned short ausID)
{
    aEntry->vftable = BGSCharacterTint_Template_Entry_vftable;
    BGSLocalizedString_ctor(&aEntry->Name);
    TESCondition_ctor(&aEntry->ChargenConditions);
    aEntry->eSlot = aeSlot;
    aEntry->usUniqueID = ausID;
    aEntry->cFlags = 0;
    return aEntry;
}
}   // namespace ns_BGSCharacterTint_Template_Entry_ctor

// @f4 0x1402a9900  shared/tesforms/character/BGSCharacterTint.h:429
namespace ns_BGSCharacterTint_Template_Group_ctor {

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

namespace BGSCharacterTint {
namespace Template {
class Entry;

class Group {
public:
    Group();

private:
    BGSLocalizedString name;
    int index;
    uint32_t flags;
    BSTArray<Entry*> entriesA;
};

// src: PC_PDB_2019 0x1402a9900
Group::Group() : index(-1), flags(0) {}
}
}
}   // namespace ns_BGSCharacterTint_Template_Group_ctor

// @f4 0x1402a9940  shared/tesforms/character/BGSCharacterTint.h:302
namespace ns_BGSCharacterTint_Template_Mask_ctor {
struct Mask;

struct Mask
{
	void** pVtable;
	Member8_Object k8;
	Member10_Object k10;
	unsigned int eSlot;
	unsigned short usUniqueID;
	unsigned char cFlags;
	char pad1f[0x1];
	Member20_Object k20;
	unsigned int eBlendOp;
};

extern void* BGSCharacterTint_Template_Entry_vftable[];
extern void* BGSCharacterTint_Template_Mask_vftable[];
void BGSLocalizedString_ctor(void*);
void TESCondition_ctor(void*);
void BSFixedString_ctor(void*);

Mask* BGSCharacterTint_Template_Mask_ctor(Mask* apThis, unsigned int aeSlot, unsigned short ausID)
{
	apThis->pVtable = BGSCharacterTint_Template_Entry_vftable;
	BGSLocalizedString_ctor(&apThis->k8);
	TESCondition_ctor(&apThis->k10);
	apThis->pVtable = BGSCharacterTint_Template_Mask_vftable;
	apThis->eSlot = (unsigned int)aeSlot;
	apThis->usUniqueID = (unsigned short)((unsigned short)ausID);
	apThis->cFlags = 0;
	BSFixedString_ctor(&apThis->k20);
	apThis->eBlendOp = BGSCharacterTint::Op_Default;
	return apThis;
}
}   // namespace ns_BGSCharacterTint_Template_Mask_ctor

// @f4 0x1402a99d0  shared/tesforms/character/BGSCharacterTint.h:342
namespace ns_BGSCharacterTint_Template_Palette_ctor {
namespace BGSCharacterTint {
namespace Template {

// The sub-objects the palette ctor builds by name; declared only.
// src: reasoned name (each address is the only call site)
class _BGSLocalizedString_ctor {
public:
    _BGSLocalizedString_ctor();
    uint64_t m_pad;
};

class _TESCondition_ctor {
public:
    _TESCondition_ctor();
    uint64_t m_pad;
};

class _BSFixedString_ctor {
public:
    _BSFixedString_ctor();
    uint64_t m_pad;
};

class _BSTArrayHeapAllocator_ctor {
public:
    _BSTArrayHeapAllocator_ctor();
    uint64_t m_pad[2];
};

class _BSTArrayBase_ctor {
public:
    _BSTArrayBase_ctor();
    uint64_t m_pad[2];
};

// The tint template base: its vtable and the two sub-objects.  src: RTTI
// (??_7Entry@Template@BGSCharacterTint@@6B@)
class Entry {
public:
    Entry() {}
    virtual void Unknown0();

    _BGSLocalizedString_ctor m_field08;  // 0x08
    _TESCondition_ctor m_field10;  // 0x10
};

// A palette: the template plus the form, the flag pair and two arrays.
// src: RTTI (??_7Palette@Template@BGSCharacterTint@@6B@)
class Palette : public Entry {
public:
    Palette(int form, uint16_t flags);

private:
    int32_t m_form;              // 0x18
    uint16_t m_flags;            // 0x1c
    uint8_t m_flag;              // 0x1e
    _BSFixedString_ctor m_field20;    // 0x20
    int32_t m_index;             // 0x28
    _BSTArrayHeapAllocator_ctor m_array30;    // 0x30
    _BSTArrayBase_ctor m_array40;    // 0x40
};

}  // namespace Template
}  // namespace BGSCharacterTint

// Builds a palette: the template base, the form and flags and the arrays.
// src: RTTI (the class keys name this constructor)
BGSCharacterTint::Template::Palette::Palette(int aeSlot, uint16_t ausID)
    : m_form(aeSlot), m_flags(ausID), m_flag(0)
{
    m_index = -1;
}
}   // namespace ns_BGSCharacterTint_Template_Palette_ctor

// @f4 0x1402a9a80  shared/tesforms/character/BGSCharacterTint.h:395
namespace ns_BGSCharacterTint_Template_TextureSet_ctor {
struct Str { void* p; };
void BGSLocalizedString_ctor(void*);
void TESCondition_ctor(void*);
void BSFixedString_ctor(void*);
namespace BGSCharacterTint {
namespace Template {
class Entry {
public:
    virtual ~Entry() {}
    Str name; Str extra; unsigned int id; unsigned short slot; bool flag;
};
class TextureSet {
public:
    virtual ~TextureSet() {}
    Str name; Str extra; unsigned int id; unsigned short slot; bool flag;
    Str diffuse; Str normal; Str specular; struct Pair32 { unsigned int a, b; } extraData;
    TextureSet* BGSCharacterTint_Template_TextureSet_ctor(unsigned int id, unsigned short slot);
};
}
}
using namespace BGSCharacterTint::Template;
TextureSet* TextureSet::BGSCharacterTint_Template_TextureSet_ctor(unsigned int aeSlot, unsigned short ausID) {
#ifndef __clang__
    reinterpret_cast<Entry*>(this)->Entry::~Entry();
#endif
    BGSLocalizedString_ctor(&name);
    TESCondition_ctor(&extra);
#ifdef __clang__
    // Empty destructor calls do not install a vptr under Clang.
    extern void* textureSetTable[] __asm__("??_7TextureSet@Template@BGSCharacterTint@ns_BGSCharacterTint_Template_TextureSet_ctor@@6B@");
    *reinterpret_cast<void***>(this) = textureSetTable;
#else
    this->TextureSet::~TextureSet();
#endif
    id = aeSlot;
    slot = ausID;
    flag = false;
    BSFixedString_ctor(&diffuse);
    BSFixedString_ctor(&normal);
    BSFixedString_ctor(&specular);
    extraData.a = 0; extraData.b = 0;
    return this;
}
}   // namespace ns_BGSCharacterTint_Template_TextureSet_ctor

// @f4 0x1402a9b20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_dtor {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_EntryPtrArray::BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_dtor

// @f4 0x1402a9b60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_dtor {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_GroupPtrArray::BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_dtor

// @f4 0x1402a9ba0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_Palette {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_Palette();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_Palette_ColorValueArray::BSTArray_dtor_Palette()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_Palette

// @f4 0x1402a9c80  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSCharacterTint_Entry {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Entry(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_BGSCharacterTint_Entry(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Entry(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSCharacterTint_Entry

// @f4 0x1402a9d80  shared/tesforms/character/BGSCharacterTint.h:235
extern "C" {
    void TESCondition_dtor(void* param);
    void BSFixedStringCS_dtor(void* param);
}

extern "C" {
    extern const void* BGSCharacterTint_Template_Entry_vftable[];
}

void BGSCharacterTint_Template_Entry_dtor(void* self) {
    *(const void**)self = BGSCharacterTint_Template_Entry_vftable;
    TESCondition_dtor((uint8_t*)self + 0x10);
    BSFixedStringCS_dtor((uint8_t*)self + 0x8);
}

// @f4 0x1402a9e00
namespace ns_BGSCharacterTint_Template_Mask_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void TESCondition_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void* BGSCharacterTint_Template_Entry_vftable;

struct Mask {
    void* vtable;
    uint64_t Name;
    uint64_t ChargenConditions;
    uint64_t unk18;
    uint64_t cMaskTextureName;
};

extern "C" void BGSCharacterTint_Template_Mask_dtor(Mask* self)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &BGSCharacterTint_Template_Entry_vftable;
    TESCondition_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace ns_BGSCharacterTint_Template_Mask_dtor

// @f4 0x1402a9e50
namespace ns_BGSCharacterTint_Template_Palette_dtor {
// addr: 0x1402a9e50
// src: PC_PDB_2019 0x1402a9e50
// src: reasoned teardown of the tint palette through its member and base destructors.
extern "C" void BSTArrayHeapAllocator_Deallocate(void* p);
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);
extern "C" void BSFixedString_dtor(void* p);
extern "C" void TESCondition_dtor(void* p);
extern "C" void BSFixedStringCS_dtor(void* p);
extern unsigned char BGSCharacterTint_Template_Entry_vftable[];

struct PaletteAllocator {
    void* pData;
    unsigned int uiCapacity;
    ~PaletteAllocator() { BSTArrayHeapAllocator_dtor(this); }
};
struct PaletteArrayBase {
    unsigned int uiSize;
    ~PaletteArrayBase() { BSTArrayBase_dtor(this); }
};
struct PaletteColorArray {
    PaletteAllocator kAllocator;
    PaletteArrayBase kBase;
    ~PaletteColorArray() {
        if (kAllocator.pData) {
            BSTArrayHeapAllocator_Deallocate(&kAllocator);
            kBase.uiSize = 0;
        }
    }
};
struct BSFixedString {
    void* pData;
    ~BSFixedString() { BSFixedString_dtor(this); }
};
struct PaletteStringCS {
    void* pEntry;
    ~PaletteStringCS() { BSFixedStringCS_dtor(this); }
};
struct PaletteCondition {
    void* pHead;
    ~PaletteCondition() { TESCondition_dtor(this); }
};
struct TintEntry {
    void* pVtbl;
    PaletteStringCS kName;
    PaletteCondition kCondition;
    void* pPad;
    ~TintEntry() { pVtbl = BGSCharacterTint_Template_Entry_vftable; }
};
struct Palette : TintEntry {
    BSFixedString cMaskTextureName;
    unsigned int uiDefaultIndex;
    PaletteColorArray kColors;
    void BGSCharacterTint_Template_Palette_dtor();
};
void Palette::BGSCharacterTint_Template_Palette_dtor() {
    kColors.~PaletteColorArray();
    cMaskTextureName.~BSFixedString();
    TintEntry::~TintEntry();
}
}   // namespace ns_BGSCharacterTint_Template_Palette_dtor

// @f4 0x1402a9ed0
namespace ns_BGSCharacterTint_Template_TextureSet_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void TESCondition_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void* BGSCharacterTint_Template_Entry_vftable;

struct TextureSet {
    void* vtable;
    uint64_t Name;
    uint64_t ChargenConditions;
    uint64_t unk18;
    uint64_t cDiffuseTextureName;
    uint64_t cNormalTextureName;
    uint64_t cSmoothSpecTextureName;
};

extern "C" void BGSCharacterTint_Template_TextureSet_dtor(TextureSet* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedString_dtor(p + 0x30);
    BSFixedString_dtor(p + 0x28);
    BSFixedString_dtor(p + 0x20);
    self->vtable = &BGSCharacterTint_Template_Entry_vftable;
    TESCondition_dtor(p + 0x10);
    BSFixedStringCS_dtor(p + 8);
}
}   // namespace ns_BGSCharacterTint_Template_TextureSet_dtor

// @f4 0x1402aa0e0  bscore/bstarrayalg.h:114
int BSContainer_ArrayElementDeleter_BGSCharacterTint_Entry_operator_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}

// @f4 0x1402aa1b0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSColorForm_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSColorForm.
BGSColorForm* TESForm_DefaultFormIDResolver_BGSColorForm_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSColorForm*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSColorForm_operator_call

// @f4 0x1402aa1e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterTint_Entry {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterTint_Entry(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSCharacterTint_Entry

// @f4 0x1402aa230
namespace ns_BGSCharacterTint_Entry_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSCharacterTint_Entry_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSCharacterTint_Entry_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSCharacterTint_Entry_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSCharacterTint_Entry_scalar_deleting_dtor

// @f4 0x1402aa280
namespace ns_BGSCharacterTint_Template_Entry_scalar_deleting_dtor {
extern "C" void* BGSCharacterTint_Template_Entry_vftable;
extern "C" void TESCondition_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Entry {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" Entry* BGSCharacterTint_Template_Entry_scalar_deleting_dtor(Entry* self, uint32_t flags)
{
    self->vtable = &BGSCharacterTint_Template_Entry_vftable;
    TESCondition_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 0x8);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSCharacterTint_Template_Entry_scalar_deleting_dtor

// @f4 0x1402aa2f0
namespace ns_BGSCharacterTint_Template_Group_scalar_deleting_dtor {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    BSTArrayHeapAllocator allocator;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

extern "C" Cls* BGSCharacterTint_Template_Group_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    if (self->allocator.data != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&self->allocator);
        self->unk20 = 0;
    }
    BSTArrayBase_dtor(&self->unk20);
    BSTArrayHeapAllocator_dtor(&self->allocator);
    BSFixedStringCS_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSCharacterTint_Template_Group_scalar_deleting_dtor

// @f4 0x1402aa380
namespace ns_BGSCharacterTint_Template_Mask_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void TESCondition_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BGSCharacterTint_Template_Entry_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Mask {
    void* vtable;
    uint64_t Name;
    uint64_t ChargenConditions;
    uint64_t unk18;
    uint64_t cMaskTextureName;
};

extern "C" Mask* BGSCharacterTint_Template_Mask_scalar_deleting_dtor(Mask* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    self->vtable = &BGSCharacterTint_Template_Entry_vftable;
    TESCondition_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSFixedStringCS_dtor(reinterpret_cast<uint8_t*>(self) + 0x8);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSCharacterTint_Template_Mask_scalar_deleting_dtor

// @f4 0x1402aa400
namespace ns_BGSCharacterTint_MaskEntry_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

namespace BGSCharacterTint
{
    class Entry
    {
    public:
        virtual ~Entry() {}
        Entry* BGSCharacterTint_MaskEntry_scalar_deleting_dtor(uint32_t deleteFlags);
    };
}

BGSCharacterTint::Entry* BGSCharacterTint::Entry::BGSCharacterTint_MaskEntry_scalar_deleting_dtor(uint32_t deleteFlags)
{
    this->Entry::~Entry();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSCharacterTint_MaskEntry_scalar_deleting_dtor

// @f4 0x1402aa450
namespace ns_BGSCharacterTint_Template_Palette_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct TintTemplateEntry;
void BGSCharacterTint_Template_Palette_dtor(TintTemplateEntry* entry);

TintTemplateEntry* BGSCharacterTint_Template_Palette_scalar_deleting_dtor(TintTemplateEntry* entry, uint32_t deletionFlags)
{
    BGSCharacterTint_Template_Palette_dtor(entry);
    if (deletionFlags & 1)
        FreeMemory(entry);
    return entry;
}
}   // namespace ns_BGSCharacterTint_Template_Palette_scalar_deleting_dtor

// @f4 0x1402aa4b0
namespace ns_BGSCharacterTint_PaletteEntry_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSCharacterTint_Entry_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSCharacterTint_PaletteEntry_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSCharacterTint_Entry_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSCharacterTint_PaletteEntry_scalar_deleting_dtor

// @f4 0x1402aa500
namespace ns_BGSCharacterTint_Template_TextureSet_scalar_deleting_dtor {
struct TextureSet;

struct TextureSet
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned char m30; // +0x30
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSCharacterTint_Template_Entry_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESCondition_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSFixedStringCS_dtor(void*);

void* BGSCharacterTint_Template_TextureSet_scalar_deleting_dtor(TextureSet* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m30);
    BSFixedString_dtor(&apArg1->m28);
    BSFixedString_dtor(&apArg1->m20);
    apArg1->m0 = BGSCharacterTint_Template_Entry_vftable;
    TESCondition_dtor(&apArg1->m10);
    BSFixedStringCS_dtor(&apArg1->m8);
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
}   // namespace ns_BGSCharacterTint_Template_TextureSet_scalar_deleting_dtor

// @f4 0x1402aa590
namespace ns_BGSCharacterTint_TextureSetEntry_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSCharacterTint_Entry_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSCharacterTint_TextureSetEntry_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSCharacterTint_Entry_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSCharacterTint_TextureSetEntry_scalar_deleting_dtor

// @f4 0x1402aa5e0  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x1402aa640  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_Add_2 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_Add_2(BGSCharacterTint_Entry* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_EntryPtrArray::BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_Add_2(BGSCharacterTint_Entry* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Entry*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Entry**>(data)[index]) BGSCharacterTint_Entry*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_Add_2

// @f4 0x1402aa6a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_Add {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_Add(BGSCharacterTint_Template_Entry* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_Template_EntryPtrArray::BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_Add(BGSCharacterTint_Template_Entry* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Template_Entry*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Template_Entry**>(data)[index]) BGSCharacterTint_Template_Entry*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_Add

// @f4 0x1402aa700  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Add {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Add(BGSCharacterTint_Template_Group* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BGSCharacterTint_Template_GroupPtrArray::BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Add(BGSCharacterTint_Template_Group* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BGSCharacterTint_Template_Group*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BGSCharacterTint_Template_Group**>(data)[index]) BGSCharacterTint_Template_Group*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Add

// @f4 0x1402aa760  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_Palette {
// BGSCharacterTint::Template::Palette::ColorValue
struct ColorValue {
    uint64_t pColor;
    uint64_t value1;
    uint64_t value2;
};

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const ColorValue& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BGSCharacterTint_Template_Palette_ColorValueArray::Add(const ColorValue& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ColorValue));
    if (index != (uint32_t)-1) {
        new (&static_cast<ColorValue*>(data)[index]) ColorValue(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Palette

// @f4 0x1402aa7e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_AddUninitialized {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_EntryPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Entry*));
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1402aa820  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSCharacterTint_Template_Entry_BGSCharacterTint {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_EntryPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Entry*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSCharacterTint_Template_Entry_BGSCharacterTint

// @f4 0x1402aa860  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSCharacterTint_Template_Group_BGSCharacterTint {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_GroupPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Group*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSCharacterTint_Template_Group_BGSCharacterTint

// @f4 0x1402aa8a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Palette {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCharacterTint_Template_Palette_ColorValueArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Palette

// @f4 0x1402aa900  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_Clear {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_EntryPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_Clear

// @f4 0x1402aa930  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_Clear {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_EntryPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Entry_BSTArrayHeapAllocator_Clear

// @f4 0x1402aa960  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Clear {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_GroupPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSCharacterTint_Template_Group_BSTArrayHeapAllocator_Clear

// @f4 0x1402aa990  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_Palette {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSCharacterTint_Template_Palette_ColorValueArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Palette

// @f4 0x1402aa9c0  shared/tesforms/character/BGSCharacterTint.h:61
namespace ns_BGSCharacterTint_Entries_Clear {
// An object the array owns.
struct Entry {
    virtual ~Entry();
};

// An array of owned pointers, laid out as the engine's dynamic array.
struct Entries : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Entry** begin() { return empty() ? 0 : static_cast<Entry**>(data); }
    Entry** end() { return empty() ? 0 : static_cast<Entry**>(data) + size; }

    void BGSCharacterTint_Entries_Clear();
};

// Deletes every item the array points to, then frees the array's storage.
void Entries::BGSCharacterTint_Entries_Clear()
{
    Entry** item = begin();
    Entry** last = end();
    for (; item != last; ++item) {
        delete *item;
    }
    if (data) {
        Deallocate();
        size = 0;
    }
}
}   // namespace ns_BGSCharacterTint_Entries_Clear

// @f4 0x1402aaa40  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BGSCharacterTint {
void BSTArray_ConstructDefaultItems_BGSCharacterTint(uint8_t *self, uint32_t aiStartIndex,uint32_t aiCount)
{
    struct { uint64_t v; } w_v1;
    uint64_t *v2;

    v2 = (uint64_t *)(*(int64_t *)self + (uint64_t)aiStartIndex * 0x18);
    if (aiCount != 0) {
        w_v1.v = (uint64_t)aiCount;
        do {
            if (v2 != (uint64_t *)0x0) {
                *v2 = 0;
                v2[1] = 0;
                *(uint16_t *)(v2 + 2) = 0;
            }
            v2 = v2 + 3;
            w_v1.v = w_v1.v - 1;
        } while (w_v1.v != 0);
    }
    return;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSCharacterTint

// @f4 0x1402aaa80  bscore/BSTScatterTable.h:209
struct S { void* f0; uint32_t f8; char pc[4]; void* f10; };
void BSTScatterTableKernel_ConstructEntry_BGSCharacterTint_Entry(S* self, void* b, void* c, uint32_t* d)
{
    if (!self) return;
    self->f0 = *(void**)c;
    self->f8 = *d;
    self->f10 = b;
}

// @f4 0x1402aaaa0  bscore/bstscraphashmap.h:43
namespace ns_BSTScatterTableScrapAllocator_Deallocate_BGSCharacterTint {
void ScrapHeap_Deallocate(void*);

void BSTScatterTableScrapAllocator_Deallocate_BGSCharacterTint(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace ns_BSTScatterTableScrapAllocator_Deallocate_BGSCharacterTint

// @f4 0x1402aaab0  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_BGSCharacterTint(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}

// @f4 0x1402aaac0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1402aaad0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSCharacterTint_Entry()
{
}

// @f4 0x1402aaae0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Group()
{
}

// @f4 0x1402aaaf0  bscore/BSTArray.inl:1452
// Empty function: no references from any vtable, purpose unknown.
void BSTArray_DestructItems_Palette()
{
}

// @f4 0x1402aab00  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSCharacterTint {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Entry(void*);

void BSTHashMapBase_GetAt_BGSCharacterTint(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Entry(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSCharacterTint

// @f4 0x1402aab10  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2

// @f4 0x1402aab70  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Entry {
// Hash map bucket: key, value, then the chain link.
struct MapEntry
{
    void* key;
    uint32_t value;   // 0x08
    uint32_t pad0c;
    MapEntry* next;   // 0x10
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);

// Hash map keyed by pointer with 32-bit values.
struct PointerMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint8_t pad08[8];
    MapEntry* sentinel;  // 0x10
    uint64_t unk18;
    MapEntry* entries;   // 0x20

    // Walks the chain for hash looking for key; returns the entry or null.
    MapEntry* FindEntry(uint32_t hash, void* const* key) const
    {
        MapEntry* result = 0;
        if (entries)
        {
            MapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == *key)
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

    bool BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Entry(void* const* key, uint32_t* value) const;
};

// Looks key up and copies its value out when present.
bool PointerMap::BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Entry(void* const* aKey, uint32_t* aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    MapEntry* entry = FindEntry(hash, aKey);
    bool found = entry != 0;
    if (found)
        *aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSCharacterTint_Entry

// @f4 0x1402aac50  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Entry {
// BSTScatterTableEntry<BGSCharacterTint::Entry*, uint>: one slot of the hash table.
struct BGSCharacterTint_EntryUintEntry {
    void* key;
    uint32_t value;
    BGSCharacterTint_EntryUintEntry* next;
};

// BSTScatterTableKernel for keys BGSCharacterTint::Entry* and values uint: the counts of a hash table.
struct BGSCharacterTint_EntryUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSCharacterTint_EntryUintEntry* BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Entry(BGSCharacterTint_EntryUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSCharacterTint_EntryUintEntry* BGSCharacterTint_EntryUintEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Entry(BGSCharacterTint_EntryUintEntry* apTable)
{
    BGSCharacterTint_EntryUintEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Entry

// @f4 0x1402aad00  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSCharacterTint_Entry_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_BGSCharacterTint_Entry_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSCharacterTint_Entry_Hash

// @f4 0x1402aad90  bscore/BSTArray.inl:745
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_Insert

// @f4 0x1402aae00  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BGSCharacterTint {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_BGSCharacterTint(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_BGSCharacterTint(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_InsertUninitialized_BGSCharacterTint

// @f4 0x1402aae40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_MoveItems {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSCharacterTint_EntryPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSCharacterTint_Entry*));
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_MoveItems

// @f4 0x1402aae70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSCharacterTint {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSCharacterTint_Template_Palette_ColorValueArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
}
}   // namespace ns_BSTArray_MoveItems_BGSCharacterTint

// @f4 0x1402aaea0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Entry {
void BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Entry()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSCharacterTint_Entry

// @f4 0x1402aaeb0  bscore/BSTArray.inl:367
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int BSTArray_QAllocSize_BGSCharacterTint(Owner* p) { return p->value; }

// @f4 0x1402aaec0  shared/tesforms/character/BGSCharacterTint.h:253
struct ObjectWithField10 {
  void *unk00;
  void *unk08;
  void *field10;
};

void *BGSCharacterTint_Template_Entry_QChargenConditions(ObjectWithField10 *object) { return &object->field10; }

// @f4 0x1402aaed0  shared/tesforms/gameplay/BGSColorForm.h:49
namespace ns_BGSColorForm_QColor {
// Reasoned: the value at 0x30, or 0 while flag 2 (at 0x40) is set.
struct BGSColorForm
{
    uint32_t BGSColorForm_QColor() const;

    uint8_t  unk00[0x30];
    uint32_t uiColor; // 0x30
    uint8_t  unk34[0xc];
    uint8_t  flags; // 0x40
};

uint32_t BGSColorForm::BGSColorForm_QColor() const
{
    if (flags & 2)
        return 0;
    return uiColor;
}
}   // namespace ns_BGSColorForm_QColor

// @f4 0x1402aaee0  shared/tesforms/character/BGSCharacterTint.h:361
namespace ns_BGSCharacterTint_Template_Palette_QColorValues {
struct Palette {
    uint64_t unk00;
    uint64_t Name;
    uint64_t ChargenConditions;
    uint64_t unk18;
    uint64_t cMaskTextureName;
    uint64_t unk28;
    uint8_t unk30;
    void* QColorValues();
};

void* Palette::QColorValues() {
    return &unk30;
}
}   // namespace ns_BGSCharacterTint_Template_Palette_QColorValues

// @f4 0x1402aaef0  shared/tesforms/character/BGSCharacterTint.h:82
// Returns the object itself.
void* BGSCharacterTint_Entries_QEntries(void* self) { return self; }

// @f4 0x1402aaf00  shared/tesforms/character/BGSCharacterTint.h:445
namespace ns_BGSCharacterTint_Template_Group_QEntriesA {
struct Group {
    uint64_t Name;
    uint64_t unk08;
    uint8_t unk10;
    void* QEntriesA();
};

void* Group::QEntriesA() {
    return &unk10;
}
}   // namespace ns_BGSCharacterTint_Template_Group_QEntriesA

// @f4 0x1402aaf10  shared/tesforms/character/BGSCharacterTint.h:238
namespace ns_BGSCharacterTint_Template_Entry_QID {
struct Entry {
    uint64_t unk00;
    uint64_t Name;
    uint64_t ChargenConditions;
    uint32_t eSlot;
    uint16_t usUniqueID;
    unsigned int QID();
};

unsigned int Entry::QID() {
    return usUniqueID;
}
}   // namespace ns_BGSCharacterTint_Template_Entry_QID

// @f4 0x1402aaf20  shared/tesforms/character/BGSCharacterTint.h:108
namespace ns_BGSCharacterTint_Entry_QIDLink {
struct Entry
{
    uint8_t unk00[0x10];
    uint16_t usIDLink; // 0x10
    uint32_t QIDLink() const;
};

// Returns the 16-bit field at offset 0x10.
uint32_t Entry::QIDLink() const
{
    return usIDLink;
}
}   // namespace ns_BGSCharacterTint_Entry_QIDLink

// @f4 0x1402aaf30  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_BGSCharacterTint_Entry_unsigned_int_QKey(void* self) { return self; }

// @f4 0x1402aaf40  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSCharacterTint_Entry(void* self) { return self; }

// @f4 0x1402aaf50  shared/tesforms/character/BGSCharacterTint.h:244
namespace ns_BGSCharacterTint_Template_Entry_QOnOffOnly {
struct Entry
{
    unsigned __int64 unk00;
    unsigned __int64 Name;
    unsigned __int64 ChargenConditions;
    unsigned int eSlot;
    unsigned short usUniqueID;
    unsigned char cFlags;
    bool QOnOffOnly() const;
};

bool Entry::QOnOffOnly() const
{
    return (cFlags & 1u) > 0u;
}
}   // namespace ns_BGSCharacterTint_Template_Entry_QOnOffOnly

// @f4 0x1402aaf60  shared/tesforms/character/BGSCharacterTint.h:64
namespace ns_BGSCharacterTint_Entries_QSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Entries {
    uint8_t unknown0[16];
    int EntriesA_iSize;
    int QSize();
};

// Reads the value through argument 1.
int Entries::QSize() { return EntriesA_iSize; }
}   // namespace ns_BGSCharacterTint_Entries_QSize

// @f4 0x1402aaf70  shared/tesforms/character/BGSCharacterTint.h:241
namespace ns_BGSCharacterTint_Template_Entry_QSlot {
// Stand-in for the pointed-to type until include/ defines it.
struct Entry {
    uint8_t unknown0[24];
    int eSlot;
    int QSlot();
};

// Reads the value through argument 1.
int Entry::QSlot() { return eSlot; }
}   // namespace ns_BGSCharacterTint_Template_Entry_QSlot

// @f4 0x1402aaf80  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCharacterTint_Entry {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSCharacterTint_Entry()
{
    return BSTScatterTableKernel_deadbeef_BGSCharacterTint_Entry;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSCharacterTint_Entry

// @f4 0x1402aaf90  shared/tesforms/character/BGSCharacterTint.h:159
namespace ns_BGSCharacterTint_PaletteEntry_QTintingColor {
// Stand-in for the pointed-to type until include/ defines it.
struct PaletteEntry {
    uint8_t unknown0[24];
    int uiTintingColor;
    int QTintingColor();
};

// Reads the value through argument 1.
int PaletteEntry::QTintingColor() { return uiTintingColor; }
}   // namespace ns_BGSCharacterTint_PaletteEntry_QTintingColor

// @f4 0x1402aafa0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCharacterTint_Entry {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSCharacterTint_Entry(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSCharacterTint_Entry

// @f4 0x1402aafb0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSCharacterTint_Entry {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSCharacterTint_Entry(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSCharacterTint_Entry

// @f4 0x1402aafc0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSCharacterTint_Entry {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BGSCharacterTint_Entry();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BGSCharacterTint_Entry()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSCharacterTint_Entry

// @f4 0x1402ab090  bscore/BSTArray.inl:1040
void BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1402ab0f0  bscore/BSTArray.inl:1040
void BSTArray_Remove_BGSCharacterTint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}

// @f4 0x1402ab150  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1402ab1f0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_BGSCharacterTint {
struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    ColorValue* ptr; // +0x0
    Iter(ColorValue* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter BSTArray_RemoveAt_BGSCharacterTint(const VoltIter& it);
};

Iter NodeArray::BSTArray_RemoveAt_BGSCharacterTint(const VoltIter& aWhere)
{
    uint32_t index = (uint32_t)(((__int64)aWhere.ptr - (__int64)data) / (__int64)sizeof(ColorValue));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(ColorValue));
        --size;
    }
    return Iter(size == 0 ? 0 : (ColorValue*)data + index);
}
}   // namespace ns_BSTArray_RemoveAt_BGSCharacterTint

// @f4 0x1402ab2b0  shared/tesforms/character/BGSCharacterTint.h:65
// src: REASONED from the item movement and count update.
void EraseArrayElements(uint8_t* fields, uint32_t first) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    if (oldCount == 1) {
        if (heap->data) entries->size = 0;
        return;
    }
    entries->MoveItems(heap->data, first, first + 1, oldCount - first - 1, 8);
    --entries->size;
}

// @f4 0x1402ab300  bscore/BSTArray.inl:1121
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1402ab390  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveFast_uint {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSCharacterTint_EntryPtrArray::BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BGSCharacterTint_Entry*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_BGSCharacterTint_Entry_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1402ab3f0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BGSCharacterTint_Template_Palette_ColorValue_BSTArrayIterator {
struct Item {
    uint8_t unk00[0x18];
};

struct Arr {
    Item* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

Item** BSTArray_RemoveFast_BGSCharacterTint_Template_Palette_ColorValue_BSTArrayIterator(Arr* arr, Item** out, Item** aWhere) {
    uint32_t size = arr->base.size;
    intptr_t idx = *aWhere - arr->data;
    uint32_t moveCount = 1;
    if (size - (uint32_t)idx - 1 < moveCount) {
        moveCount = size - (uint32_t)idx - 1;
    }
    arr->base.MoveItems(arr->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(Item));
    arr->base.size--;
    if (arr->base.size == 0) {
        *out = 0;
    } else {
        *out = &arr->data[(uint32_t)idx];
    }
    return out;
}
}   // namespace ns_BSTArray_RemoveFast_BGSCharacterTint_Template_Palette_ColorValue_BSTArrayIterator

// @f4 0x1402ab4a0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BGSCharacterTint_Template_Palette_ColorValue_uint {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BGSCharacterTint_Template_Palette_ColorValue_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSCharacterTint_Template_Palette_ColorValueArray::BSTArray_RemoveFast_BGSCharacterTint_Template_Palette_ColorValue_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BGSCharacterTint_Template_Palette_ColorValue_uint

// @f4 0x1402ab500  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BGSCharacterTint {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BGSCharacterTint(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BGSCharacterTint(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 24);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSCharacterTint

// @f4 0x1402ab550  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Entry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSCharacterTint_Entry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2

// @f4 0x1402ab6a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSCharacterTint_Entry(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSCharacterTint_Entry(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSCharacterTint_Entry_BGSCharacterTint_2

// @f4 0x1402ab750  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BGSCharacterTint {
extern "C" bool BSTArrayHeapAllocator_Allocate(void *self, unsigned int count, unsigned int elementSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void *self, unsigned int count, unsigned int old, unsigned int a4,
                              unsigned int a5, unsigned int elementSize);
extern "C" void BSTArray_ConstructDefaultItems_BGSCharacterTint(void *self, unsigned int old, unsigned int added);

struct VectorStub
{
    void *data;
    unsigned int capacity;
    unsigned int unk0c;
    unsigned int count;

    bool BSTArray_SetSize_BGSCharacterTint(unsigned int wanted);
};

bool VectorStub::BSTArray_SetSize_BGSCharacterTint(unsigned int aiNewSize)
{
    bool ok = true;

    if (!aiNewSize) {
        if (this->data)
            this->count = 0;
    } else if (aiNewSize == this->count) {
        ok = true;
    } else {
        unsigned count = this->count;

        if (aiNewSize > this->capacity) {
            ok = this->capacity == 0 ? BSTArrayHeapAllocator_Allocate(this, aiNewSize, 24) : BSTArrayHeapAllocator_Reallocate(this, aiNewSize, count, 0, 0, 24);

            if (!ok)
                goto ret;

            count = this->count;
            BSTArray_ConstructDefaultItems_BGSCharacterTint(this, count, aiNewSize - count);
        } else if (aiNewSize >= count) {
            BSTArray_ConstructDefaultItems_BGSCharacterTint(this, count, aiNewSize - count);
        }
    }

    this->count = aiNewSize;
ret:
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BGSCharacterTint

// @f4 0x1429bf990  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSCharacterTint {
extern float DEG_1_BGSCharacterTint;
extern float real_41700000;
extern float DEG_15_BGSCharacterTint;

void init_DEG_15_BGSCharacterTint()
{
	DEG_15_BGSCharacterTint = real_41700000 * DEG_1_BGSCharacterTint;
}
}   // namespace ns_init_DEG_15_BGSCharacterTint

// @f4 0x1429bf9b0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSCharacterTint;
extern float DEG_1_BGSCharacterTint;

void init_DEG_1_BGSCharacterTint()
{
    DEG_1_BGSCharacterTint = DEG_TO_RAD_BGSCharacterTint;
}

// @f4 0x1429bf9d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSCharacterTint[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSCharacterTint()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSCharacterTint, 0);
}

// @f4 0x1429bf9e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSCharacterTint {
extern float DEG_15_BGSCharacterTint;
extern float fMaxAngleToConsiderForwardC_BGSCharacterTint;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSCharacterTint()
{
    fMaxAngleToConsiderForwardC_BGSCharacterTint = DEG_15_BGSCharacterTint;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSCharacterTint

// @f4 0x1429bfa00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSCharacterTint {
extern float DEG_1_BGSCharacterTint;
extern float fSmallAngleS_BGSCharacterTint;

void init_Movement_Constants_fSmallAngleS_BGSCharacterTint()
{
    fSmallAngleS_BGSCharacterTint = DEG_1_BGSCharacterTint;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSCharacterTint

// @f4 0x1429bfa20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSCharacterTint {
extern float DEG_1_BGSCharacterTint;
extern float fSmallAngleSpeedS_BGSCharacterTint;

void init_Movement_Constants_fSmallAngleSpeedS_BGSCharacterTint()
{
    fSmallAngleSpeedS_BGSCharacterTint = DEG_1_BGSCharacterTint;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSCharacterTint
