#include "f4_common.h"

#define BSTARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include <new>
#include "types/ExtraDataList.h"

class TESBoundObject;


inline ExtraDataList& operator*(
    const BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>& extra)
{
    return *extra.pPtr;
}

// src: PC_PDB_2019, GetStackAt symbol and stack layout
class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t refCount;
        Stack* next;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra;
    };

    const Stack* GetStackAt(uint32_t index) const;

    const TESBoundObject* object;
    Stack* stack;
};

// src: PC_PDB_2019, allocator symbols and inline storage layout
class BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocatorCore() : capacity(0), usingLocalStorage(true) {}

    void Deallocate() throw(); // Q14: The allocator cleanup does not unwind.

    uint32_t capacity : 31;
    uint32_t usingLocalStorage : 1;
    union {
        uint16_t localStorage[4];
        uint16_t* heapStorage;
    };
};

// src: Reasoned adapter for the small allocator's extended buffer
class StackIndexAllocator : public BSTSmallArrayHeapAllocator<8> {
public:
    StackIndexAllocator() { new (ExtendedBuffer) BSTSmallArrayHeapAllocatorCore; }

    BSTSmallArrayHeapAllocatorCore& Core()
    {
        return *reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(ExtendedBuffer);
    }
};

// src: Reasoned name for a stack group's inline array of indices
class StackIndexArray : public StackIndexAllocator, public BSTArrayBase {
public:
    ~StackIndexArray()
    {
        if (Core().usingLocalStorage || Core().heapStorage) {
            Core().Deallocate();
            size = 0;
        }
    }

    uint16_t* Data()
    {
        uint16_t* data;
        if (Core().usingLocalStorage)
            data = Core().localStorage;
        else
            data = Core().heapStorage;
        return data;
    }

    // Q14: The append uses the engine allocator's failure return.
    __declspec(nothrow) void Add(const uint16_t& index)
    {
        const uint32_t slot = AddUninitialized(
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >(this), Core().capacity, sizeof(index));

        if (slot != UINT32_MAX) {
            new (&Data()[slot]) uint16_t(index);
        }
    }
};

// src: PC_PDB_2019, stack array copy constructor symbol
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(StackIndexArray* destination, const StackIndexArray& source) throw();

// src: Reasoned name from the tuple of a representative stack and its indices
struct StackGroup {
    const BGSInventoryItem::Stack* stack;
    StackIndexArray indices;
};

typedef BSTArray<StackGroup, BSScrapArrayAllocator> StackGroups;
typedef BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PartialUpdateObjects;

// src: Reasoned names for the scrap array's iterator bounds
inline StackGroup* begin(StackGroups& groups)
{
    StackGroup* first;
    if (groups.size == 0)
        first = nullptr;
    else
        first = static_cast<StackGroup*>(groups.QBuffer());
    return first;
}

inline StackGroup* end(StackGroups& groups)
{
    StackGroup* last;
    if (groups.size == 0)
        last = nullptr;
    else
        last = static_cast<StackGroup*>(groups.QBuffer()) + groups.size;
    return last;
}

// Q14: The append uses the engine allocator's failure return.
__declspec(nothrow) inline void AppendStackGroup(StackGroups& groups, const StackGroup& entry)
{
    const uint32_t slot = groups.AddUninitialized(
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&groups), groups.QAllocSize(), sizeof(StackGroup));

    if (slot != UINT32_MAX) {
        StackGroup* destination = static_cast<StackGroup*>(groups.QBuffer()) + slot;
        if (destination) {
            destination->stack = entry.stack;
            BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(&destination->indices, entry.indices);
        }
    }
}

// src: PC_PDB_2019, inventory UI helper symbols
namespace InventoryUserUIUtils {
    // Form types this file tests.  src: modding community (ENUM_FORM_ID)
    enum { kArmor = 0x1d, kWeapon = 0x2b };

    // src: PC_PDB_2019 (TESForm::cFormType)
    inline uint8_t FormType(const TESBoundObject* apObj) { return reinterpret_cast<const uint8_t*>(apObj)[0x1a]; }

    // The index of the object in the list, or -1.
    inline int32_t Find(const PartialUpdateObjects& arItems, const TESBoundObject* apObj)
    {
        int32_t found = -1;
        for (uint32_t i = 0; i < arItems.size && found == -1; ++i) {
            if ((*reinterpret_cast<const TESBoundObject* const* const*>(&arItems))[i] == apObj)
                found = i;
        }
        return found;
    }

    // src: PC_PDB_2019 0x140af01b0. Defined in the same file as the lambda, so the compiler can see that the call
    // leaves the item alone.
    bool ShouldPerformPartialUpdate(const TESBoundObject* apObj, const PartialUpdateObjects& arUpdateItemsA,
        bool aShouldUpdateWeapons, bool aShouldUpdateArmor)
    {
        bool update = apObj && !(aShouldUpdateWeapons && FormType(apObj) == kWeapon) && !(aShouldUpdateArmor && FormType(apObj) == kArmor)
            && Find(arUpdateItemsA, apObj) != -1;
        return update || Find(arUpdateItemsA, apObj) != -1;
    }
    bool IsValidItem(const BGSInventoryItem& item, const BGSInventoryItem::Stack* stack);
}

// src: Reasoned names for the partial update inputs
struct PartialUpdateContext {
    const PartialUpdateObjects* objects;
    const bool* shouldUpdateWeapons;
    const bool* shouldUpdateArmor;
};

// src: PC_PDB_2019, inventory stack iteration result
namespace BSContainer {
    enum ForEachResult { kContinue = 1 };
}

// src: PC_PDB_2019 0x140af4600, stack grouping closure
struct lambda_af80ec7b665694b9764561e6f8b32104 {
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const;

    StackGroups* groups;
    uint16_t* stackIndex;
    const PartialUpdateContext* update;
    const BGSInventoryItem* item;
};

// src: PC_PDB_2019 0x140af4600
BSContainer::ForEachResult lambda_af80ec7b665694b9764561e6f8b32104::operator()(
    const BGSInventoryItem::Stack& arStack) const
{
    bool found = false;
    for (StackGroup& entry : *groups) {
        if (!arStack.extra.pPtr->CompareListForUI(*entry.stack->extra)) {
            entry.indices.Add(*stackIndex);
            found = true;
        }
    }

    if (!found) {
        const BGSInventoryItem& rItem = *item;
        const uint32_t index = *stackIndex;
        if (InventoryUserUIUtils::ShouldPerformPartialUpdate(rItem.object, *update->objects,
                *update->shouldUpdateWeapons, *update->shouldUpdateArmor)
            && rItem.object && rItem.stack
            && InventoryUserUIUtils::IsValidItem(rItem, rItem.GetStackAt(index))) {
            StackGroup newEntryInfo;
            newEntryInfo.stack = &arStack;
            newEntryInfo.indices.Add(*stackIndex);
            AppendStackGroup(*groups, newEntryInfo);
        }
    }

    ++*stackIndex;
    return BSContainer::kContinue;
}
