#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "shared/BGSObjectInstance.h"
#include "types/BGSEquipSlot.h"
#include "types/EquippedItemData.h"

class ActorValueInfo;


class ActorEquipManager {
public:
    bool UnequipSlot(Actor* actor, const BGSEquipSlot* slot, bool a3, bool a4);   // 0x140e1c390
};
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;


struct EquippedItem {
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    void* extra;
    EquippedItemData* stack;
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct UnequipFunctor {
    const ActorValueInfo* conditionValue;
    Actor* actor;

    BSContainer::ForEachResult operator()(EquippedItem& item) const {
        BSContainer::ForEachResult ret = BSContainer::kContinue;
        const BGSEquipSlot* slot = item.equipSlot;
        if (item.equipSlot->ConditionRequired(conditionValue)) {   // Q14: read through item, not the local, to get the bytes.
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipSlot(actor, slot, true, false);
            ret = BSContainer::kStop;
        }
        return ret;
    }
};

template<> class BSTArray<EquippedItem, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    EquippedItem* begin() {
        if (size == 0)
            return 0;
        return (EquippedItem*)data;
    }
    EquippedItem* end() {
        if (size == 0)
            return 0;
        return (EquippedItem*)data + size;
    }
    template<class F> BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x140ca8770
template<> BSContainer::ForEachResult BSTArray<EquippedItem, BSScrapArrayAllocator>::ForEach<UnequipFunctor>(const UnequipFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    EquippedItem* it = begin();
    EquippedItem* last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
