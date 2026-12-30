// Functions of game/misc/BGSCreatedObjectManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <cstdint>

// @f4 0x140d16230  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BGSCreatedObjectManager_CreatedMagicItemData_EnchantmentItem_int {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_BGSCreatedObjectManager_CreatedMagicItemData_EnchantmentItem_int(ArrayWrapper* array, void* aP0, uint32_t aP1)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = aP0;
            entry->field_08 = aP1;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSCreatedObjectManager_CreatedMagicItemData_EnchantmentItem_int

// @f4 0x140d162a0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BGSCreatedObjectManager_CreatedMagicItemData_EnchantmentItem_uint {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_BGSCreatedObjectManager_CreatedMagicItemData_EnchantmentItem_uint(ArrayWrapper* array, void* aP0, uint32_t aP1)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = aP0;
            entry->field_08 = aP1;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSCreatedObjectManager_CreatedMagicItemData_EnchantmentItem_uint

// @f4 0x140d16310  game/misc/BGSCreatedObjectManager.cpp:296
namespace ns_MagicItemCreationHelpers_AddCreatedItem_EnchantmentItem {
// Adds a created magic item to the created-object list, or bumps the count of a matching item already listed.

// src: RTTI
class MagicItem {
public:
    virtual ~MagicItem();
};

// src: RTTI
class EnchantmentItem : public MagicItem {
};

// src: RTTI
class EffectItem;

// src: PC_PDB_2019 (class key)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2>
    uint32_t Add(A1 arg1, A2 arg2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(this->data) + index) T(arg1, arg2);
        }
        return index;
    }
};

class BGSCreatedObjectManager {
public:
    // src: PC_PDB_2019
    struct CreatedMagicItemData {
        CreatedMagicItemData(MagicItem* item, uint32_t refCount) : item(item), refCount(refCount) {}

        MagicItem* item;
        uint32_t refCount;
    };
};

uint32_t IndexForMatch_BSTArray_BGSCreatedObjectManager(const BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>& items, const BSTArray<EffectItem, BSTArrayHeapAllocator>& effects);

namespace MagicItemCreationHelpers {

template <class T>
T* AddCreatedItem(BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>& arTargetArray, const BSTArray<EffectItem, BSTArrayHeapAllocator>& arEffectDataA, T* (*CreationFunc)(const BSTArray<EffectItem, BSTArrayHeapAllocator>&, bool), bool abCreatonFuncBoolParam)
{
    uint32_t index = IndexForMatch_BSTArray_BGSCreatedObjectManager(arTargetArray, arEffectDataA);
    T* result;
    if (index < arTargetArray.size && (result = dynamic_cast<T*>(static_cast<BGSCreatedObjectManager::CreatedMagicItemData*>(arTargetArray.data)[index].item)) != 0) {
        ++static_cast<BGSCreatedObjectManager::CreatedMagicItemData*>(arTargetArray.data)[index].refCount;
    } else {
        result = CreationFunc(arEffectDataA, abCreatonFuncBoolParam);
        arTargetArray.Add(result, 1u);
    }
    return result;
}

// src: PC_PDB_2019 0x140d16310
template EnchantmentItem* AddCreatedItem<EnchantmentItem>(BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>&, const BSTArray<EffectItem, BSTArrayHeapAllocator>&, EnchantmentItem* (*)(const BSTArray<EffectItem, BSTArrayHeapAllocator>&, bool), bool);

}
}   // namespace ns_MagicItemCreationHelpers_AddCreatedItem_EnchantmentItem

// @f4 0x140d17b00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSCreatedObjectManager {
struct BGSCreatedObjectManager_CreatedMagicItemData;  // BGSCreatedObjectManager::CreatedMagicItemData

// BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>
struct BGSCreatedObjectManager_CreatedMagicItemDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSCreatedObjectManager_CreatedMagicItemDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSCreatedObjectManager::CreatedMagicItemData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSCreatedObjectManager
