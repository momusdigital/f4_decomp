// Functions of game/interface/menus/ContainerMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Setting.h"
#include <float.h>
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "types/ScrapHeap.h"
#include "types/TBO_InstanceData.h"

// @f4 0x141266fb0  game/interface/menus/ContainerMenu.cpp:791
namespace ns_ContainerMenu_lambda_22f1914c_operator_call {
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void BSTArrayBase_dtor(BSTArrayBase* array);

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}


// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = data + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
    T* GetData() const { return data; }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::kContinue) {
                return result;
            }
        }
        return BSContainer::kContinue;
    }
};

// The inline-storage allocator of BSTSmallArray: N bytes of items live inside the object until it outgrows them.
// src: RTTI (class key, template argument)
class BSTSmallArrayHeapAllocatorCore {
public:
    // src: PC_PDB_2019 (bound name)
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* GetData() const { return local ? (void*)buffer : heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[N];
    };
};
// A BSTArray that keeps up to N items inside the object.  src: modding community (Buffout 4 PDB)
template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;
    T* GetItems() const { return static_cast<T*>(Allocator::GetData()); }
    T* begin() const { return size == 0 ? 0 : Allocator::GetData(); }
    T* end() const { return size == 0 ? 0 : Allocator::GetData() + size; }
    __forceinline ~BSTSmallArray()
    {
        if (Allocator::GetData()) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        // src: PC_PDB_2019 (bound name)
        ~Handle();
        bool operator==(const Handle& other) const { return id == other.id; }
        unsigned int id;
    };
}

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name and field names)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const { return usStackIndexA.GetItems()[0]; }
    // src: PC_PDB_2019 (bound name)
    void AddStackID(unsigned int stack);

    InventoryInterface::Handle hInvHandle;           // +00
    BSTSmallArray<uint16_t, 4> usStackIndexA;        // +08
};

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // Visits each entry while the functor goes on and the list has not changed.  src: reasoned
    template <class F>
    void ForEachEntry(const F& functor) const
    {
        InventoryUserUIInterfaceEntry* it = entryCount == 0 ? 0 : entries;
        InventoryUserUIInterfaceEntry* last = entryCount == 0 ? 0 : entries + entryCount;
        for (; it != last && !listChanged; ++it) {
            if (functor(*it) == BSContainer::kStop) {
                break;
            }
        }
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool listChanged;                         // +78
    uint8_t pad79[7];
};

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound names)
    TBO_InstanceData* GetInstanceData(unsigned int stack) const;
    int GetInventoryValue(unsigned int stack, bool scaled) const;

    TESForm* object;
};
// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// The weight of a form.  src: PC_PDB_2019 (class name)
class TESWeightForm {
public:
    // src: PC_PDB_2019 (bound name)
    static float GetFormWeight(const TESForm* form, const TBO_InstanceData* instance);
};

// The weight of one stack of an item.  src: reasoned
inline float GetStackWeight(const BGSInventoryItem& item, unsigned int stack)
{
    TESForm* object = item.object;
    return TESWeightForm::GetFormWeight(object, item.GetInstanceData(stack));
}

// The least value per weight that "take all" takes (FLT_MAX: take everything).  src: PC_PDB_2019 (symbol name)
extern SettingT<INISettingCollection> fPackratRatio;

struct _lambda_22f1914c3f3dfb16fe491be57ef60eec_;
// The menu that shows a container's items next to the player's.  src: PC_PDB_2019 (class name)
class ContainerMenu {
    // A lambda of TakeAllItems, which can reach the menu's protected members.  src: reasoned
    friend struct _lambda_22f1914c3f3dfb16fe491be57ef60eec_;
public:
    // What a transfer did.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum TRANSFER_RESULT {
        kTransferFailed = 0,
        kTransferDone = 1,
        kTransferTooHeavy = 2,
    };
    // src: PC_PDB_2019 (bound names)
    TRANSFER_RESULT TransferItem(const InventoryUserUIInterfaceEntry& entry, unsigned int count, bool playSound);
protected:
    bool IsPlantedExplosiveWeapon(const BGSInventoryItem& item, unsigned int stack) const;
};

// The lambda of ContainerMenu::TakeAllItems that takes one collected entry, written as a class named after its type
// (lambda types cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_22f1914c3f3dfb16fe491be57ef60eec_ {
    ContainerMenu* menu;
    // _lambda_22f1914c3f3dfb16fe491be57ef60eec_::operator()  // src: PC_PDB_2019 0x141266fb0
    BSContainer::ForEachResult ContainerMenu_lambda_22f1914c_operator_call(const InventoryUserUIInterfaceEntry& entry) const;
};

// Takes the whole entry, unless it is an explosive the player planted or its value per weight is below the packrat
// ratio; stops taking when a transfer fails or the player cannot carry more.
// src: PC_PDB_2019 0x141266fb0
BSContainer::ForEachResult _lambda_22f1914c3f3dfb16fe491be57ef60eec_::ContainerMenu_lambda_22f1914c_operator_call(
    const InventoryUserUIInterfaceEntry& arEntry) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.hInvHandle.id);
    if (item && !menu->IsPlantedExplosiveWeapon(*item, arEntry.GetFirstStack())) {
        float weight = GetStackWeight(*item, arEntry.GetFirstStack());
        weight = weight > 0.0f ? weight : 0.0f;
        unsigned int value = item->GetInventoryValue(arEntry.GetFirstStack(), false);
        if (fPackratRatio.uValue.f == FLT_MAX || !(weight > 0.0f) || float(value) / weight > fPackratRatio.uValue.f) {
            ContainerMenu::TRANSFER_RESULT transfer = menu->TransferItem(arEntry, unsigned int(-1), true);
            if (transfer == ContainerMenu::kTransferFailed || transfer == ContainerMenu::kTransferTooHeavy) {
                result = BSContainer::kStop;
            }
        }
    }
    return result;
}
}   // namespace ns_ContainerMenu_lambda_22f1914c_operator_call
