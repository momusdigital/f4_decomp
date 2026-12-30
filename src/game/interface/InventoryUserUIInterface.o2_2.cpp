// Functions of game/interface/InventoryUserUIInterface in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "TESForm.h"
#include <new>
#include <type_traits>
#include "BSIntrusiveRefCounted.h"
#include "types/TESObject.h"
#include "types/ExtraDataList.h"

// @f4 0x140af68f0  shared/misc/BGSInventoryItem.h:265
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSContainer {
    // src: modding community
    enum ForEachResult { Stop, Continue };
}

class TESBoundObject : public TESObject {};


// src: reasoned layout for the intrusive stack references
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer {
public:
    T* pPtr;
};


class BGSInventoryItem {
public:
    // src: modding community
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
    };

    // src: PC_PDB_2019 0x1401a7c70
    const Stack* GetStackAt(uint32_t index) const;

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(const Functor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

// src: reasoned layout of the small allocator's extended buffer
class BSTSmallArrayHeapAllocatorCore {
public:
    // src: PC_PDB_2019 0x141b11be0
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        uint16_t inlineIndices[4];
        uint16_t* heapIndices;
    };
};

// src: reasoned name for the allocator used by the four-index small array
class StackIndexAllocator : public BSTSmallArrayHeapAllocator<8> {
public:
    StackIndexAllocator()
    {
        Core().capacity = 0;
        Core().local = 1;
    }

    BSTSmallArrayHeapAllocatorCore& Core()
    {
        return *reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(ExtendedBuffer);
    }

    void* QBuffer()
    {
        return Core().local ? Core().inlineIndices : Core().heapIndices;
    }

    uint32_t QAllocSize() const
    {
        return reinterpret_cast<const BSTSmallArrayHeapAllocatorCore*>(ExtendedBuffer)->capacity;
    }
    bool HasAllocated() { return Core().local || Core().heapIndices; }
};

// src: reasoned name for the small array of stack indices
class StackIndexArray : public BSTArray<uint16_t, StackIndexAllocator> {
public:
    void Clear()
    {
        if (HasAllocated()) {
            Core().Deallocate();
            size = 0;
        }
    }

    // Q14: The allocation failure is reported through the insertion index.
    uint32_t PushBack(const uint16_t& value) throw()
    {
        uint32_t index = AddUninitialized(
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >(this),
            QAllocSize(), sizeof(uint16_t));
        if (index != UINT32_MAX) {
            uint16_t* slot = static_cast<uint16_t*>(QBuffer()) + index;
            if (slot)
                ::new (slot) uint16_t(value);
        }
        return index;
    }
};

void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(StackIndexArray* dest, const StackIndexArray* source);

// src: reasoned name for the stack pointer and indices of a grouped UI entry
struct StackGroup {
    const BGSInventoryItem::Stack* stack;
    StackIndexArray indices;

    // Q14: Default construction initializes the inline index array.
    StackGroup() throw() {}
};

// src: reasoned name for the scratch array of grouped entries
class StackGroups : public BSTArray<StackGroup, BSScrapArrayAllocator> {
public:
    StackGroup* begin()
    {
        StackGroup* buffer = nullptr;
        if (size)
            buffer = static_cast<StackGroup*>(QBuffer());
        return buffer;
    }

    StackGroup* end()
    {
        if (!size)
            return nullptr;
        return static_cast<StackGroup*>(QBuffer()) + size;
    }

    // Q14: The allocation failure is reported through the insertion index.
    uint32_t PushBack(const StackGroup& entry) throw()
    {
        uint32_t index = AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
            QAllocSize(), sizeof(StackGroup));
        if (index != UINT32_MAX) {
            StackGroup* slot = static_cast<StackGroup*>(QBuffer()) + index;
            if (slot) {
                slot->stack = entry.stack;
                BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(&slot->indices, &entry.indices);
            }
        }
        return index;
    }
};

// src: reasoned name for the list of objects selected for an update
class UpdateObjects : public BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> {
public:
    // src: twin 0x14018d660
    int GetItemIndex(const TESBoundObject* const& object, uint32_t startIndex = 0) const
    {
        const uint32_t count = size;
        int result = -1;
        uint32_t index = startIndex;
        if (index < count) {
            // Q14: Track the buffer offset alongside the result index.
            size_t offset = static_cast<size_t>(index) * sizeof(object);
            do {
                if (result != -1)
                    break;
                const char* buffer = static_cast<const char*>(QBuffer());
                if (*reinterpret_cast<const TESBoundObject* const*>(offset + buffer) == object)
                    result = static_cast<int>(index);
                ++index;
                offset += sizeof(object);
            } while (index < count);
        }
        return result;
    }
};

namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 0x140aed570
    bool IsValidItem(const BGSInventoryItem& item, const BGSInventoryItem::Stack* stack);

    // src: PC_PDB_2019 0x140aed530
    inline bool IsValidItem(const BGSInventoryItem& item, uint32_t stackIndex)
    {
        return item.pObject && item.spStackData.pPtr && IsValidItem(item, item.GetStackAt(stackIndex));
    }

    // src: PC_PDB_2019 0x140af01b0
    inline bool ShouldPerformPartialUpdate(const TESBoundObject* object, const UpdateObjects& objects,
                                           bool skipWeapons, bool skipArmor)
    {
        // src: modding community
        const unsigned char weaponType = 0x2b;
        const unsigned char armorType = 0x1d;

        bool selected = false;
        if (object && !(skipWeapons && object->cFormType == weaponType)
                   && !(skipArmor && object->cFormType == armorType)) {
            selected = objects.GetItemIndex(object) != -1;
        }
        // Q14: Preserve the filtered lookup that precedes the unconditional result.
        return objects.GetItemIndex(object) != -1;
    }
}

// src: reasoned name for the partial update predicate's captures
struct PartialUpdateFilter {
    const UpdateObjects& objects;
    const bool& skipWeapons;
    const bool& skipArmor;

    bool operator()(const BGSInventoryItem& item, uint32_t stackIndex) const
    {
        const bool skipArmorForUpdate = skipArmor;
        return InventoryUserUIUtils::ShouldPerformPartialUpdate(item.pObject, objects, skipWeapons, skipArmorForUpdate)
            && InventoryUserUIUtils::IsValidItem(item, stackIndex);
    }
};

// src: PC_PDB_2019 0x140af68f0
class lambda_af80ec7b665694b9764561e6f8b32104 {
public:
    StackGroups& groups;
    uint16_t& stackIndex;
    const PartialUpdateFilter& filter;
    const BGSInventoryItem& item;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        bool found = false;
        for (StackGroup& group : groups) {
            const ExtraDataList* other = group.stack->spExtra.pPtr;
            if (!stack.spExtra.pPtr->CompareListForUI(*other)) {
                group.indices.PushBack(stackIndex);
                found = true;
            }
        }

        if (!found) {
            if (filter(item, stackIndex)) {
                // Q14: Construct the scratch entry for the duration of the insertion.
                std::aligned_storage<sizeof(StackGroup), __alignof(StackGroup)>::type storage;
                StackGroup* entry = ::new (&storage) StackGroup;
                entry->stack = &stack;
                entry->indices.PushBack(stackIndex);
                groups.PushBack(*entry);
                entry->indices.Clear();
                entry->~StackGroup();
            }
        }

        ++stackIndex;
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140af68f0
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<lambda_af80ec7b665694b9764561e6f8b32104>(
    const lambda_af80ec7b665694b9764561e6f8b32104& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    const Stack* stack = spStackData.pPtr;
    while (result == BSContainer::Continue) {
        if (!stack)
            break;
        result = arFunctor(*stack);
        stack = stack->spNextStack.pPtr;
    }
    return result;
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
