#include "f4_common.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "Setting.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/BGSEquipSlot.h"
#include "types/INSTANCE_FILTER.h"

class PlayerCharacter;

// src: reasoned from the inventory item's form comparison and stack methods.
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    class Stack* pStack;
    bool IsEquipped(unsigned int index) const throw(); // Q14: The inventory read introduces no exception frame.
    unsigned int SumStackCounts() const throw(); // Q14: The inventory read introduces no exception frame.
};

// src: reasoned from the inventory item's array iteration.
class InventoryItems : public BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> {
public:
    // src: reasoned from the array's current element and iterator operations.
    class const_iterator {
    public:
        explicit const_iterator(const BGSInventoryItem* item) : current(item) {}
        const BGSInventoryItem& operator*() const { return *current; }
        void operator++() { ++current; }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

    private:
        const BGSInventoryItem* current;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const BGSInventoryItem*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const BGSInventoryItem*>(data) + size);
    }

};

// src: reasoned from the inventory list's event source, item array, and read lock.
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    InventoryItems items;
    float cachedWeight;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > owner;
    BSReadWriteLock lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw(); // Q14: The lock operation introduces no exception frame.
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw(); // Q14: The lock operation introduces no exception frame.

template <class LockType>
struct InventoryReadPolicy {
    static void Lock(LockType& lock) { BSReadWriteLock_LockForRead(&lock); }
    static void Unlock(LockType& lock) { BSReadWriteLock_UnlockRead(&lock); }
};

// src: reasoned from the item lookup and the stack information it gathers.
struct EquipItemGatherData {
    TESBoundObject* item;
    bool found;
    bool equipped;
    unsigned short count;

    void Visit(const BGSInventoryItem& entry)
    {
        found = true;
        equipped = entry.IsEquipped(0);
        count = static_cast<unsigned short>(entry.SumStackCounts());
    }
};

typedef BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> ExtraListPtr;
void TESObjectREFR_AddInventoryItem(TESObjectREFR*, TESBoundObject*, const ExtraListPtr&, unsigned int,
                   TESObjectREFR*, const INSTANCE_FILTER*, const TESObjectREFR*);

// src: reasoned from the refcount release and virtual deletion of the instance data.
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

// src: PC_PDB_2019, BGSObjectInstance constructor and equip manager signature.
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019, EquipObject.
class ActorEquipManager {
public:
    bool EquipObject(Actor* actor, const BGSObjectInstance& object, unsigned int stackID,
                     unsigned int count, const BGSEquipSlot* slot, bool queue,
                     bool force, bool playSounds, bool applyNow, bool preventUnequip) throw(); // Q14: The equip call introduces no exception frame.
};
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern PlayerCharacter* pPlayer_2;
extern SettingT<GameSettingCollection> sEquipItemOnPlayer;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);

class PlayerCharacter {
public:
    void UpdatePlayer3d() throw(); // Q14: The HUD update introduces no exception frame.
};

class TESFullName {
public:
    static const char* GetFullName(const TESForm*) throw(); // Q14: The HUD update introduces no exception frame.
};


template <class Char, int Size, class MemoryPolicy>
class BSStringT {
public:
    BSStringT() : text(0), length(0), capacity(0) {}
    int SPrintF(const Char*, ...) throw(); // Q14: Formatting introduces no exception frame.

    Char* text;
    unsigned short length;
    unsigned short capacity;
};

namespace SendHUDMessage {
void ShowHUDMessage(const char*, const char*, bool, bool) throw(); // Q14: The HUD update introduces no exception frame.
}

class Script : public TESForm {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned int&, TESObjectREFR*,
                                TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool EquipItemFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*,
                                  Script*, ScriptLocals*, float&, unsigned int&);
};

// src: PC_PDB_2019 0x1405008c0
bool Script::EquipItemFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                               TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                               Script* apScript, ScriptLocals* apScriptLocals,
                               float& afReturnValue, unsigned int& auiOffset)
{
    TESBoundObject* pItem = 0;
    int iFlag = 0;
    unsigned int count;
    int iHideMessageFlag;
    // Q14: Keep the hand argument and the inventory lookup state together.
    struct EquipItemState {
        EquipItemGatherData gatherData;
        unsigned int uihand;
    } state;
    state.uihand = 4;
    iHideMessageFlag = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                         apScript, apScriptLocals, &pItem, &iFlag, &state.uihand, &iHideMessageFlag))
        return false;

    if (apRefObject) {
        Actor* actor = dynamic_cast<Actor*>(apRefObject);
        TESBoundObject* const item = pItem;
        const bool preventUnequip = iFlag > 0;
        if (item && actor) {
            BGSInventoryList* inventory = actor->pInventoryList;
            bool equip = true;
            count = 1;
            if (inventory) {
                state.gatherData.found = false;
                state.gatherData.equipped = false;
                state.gatherData.count = 0;
                state.gatherData.item = item;
                {
                    BSAutoLock<BSReadWriteLock, InventoryReadPolicy> lock(inventory->lock);
                    InventoryItems::const_iterator entry = inventory->items.begin();
                    const InventoryItems::const_iterator last = inventory->items.end();
                    for (; entry != last; ++entry) {
                        if ((*entry).pObject == state.gatherData.item) {
                            state.gatherData.Visit(*entry);
                            break;
                        }
                    }
                }
                if (state.gatherData.found) {
                    if (state.gatherData.equipped) {
                        // src: reasoned from the actor call on an already equipped item.
                        typedef void (*SetEquipStateLocked)(Actor*, TESBoundObject*, bool);
                        const unsigned int setEquipStateLockedSlot = 114;
                        (*reinterpret_cast<SetEquipStateLocked const* const*>(actor))
                            [setEquipStateLockedSlot](actor, item, preventUnequip);
                        equip = false;
                    }
                    const unsigned char ammoFormType = 0x2c; // src: modding community.
                    if (reinterpret_cast<TESForm*>(item)->cFormType == ammoFormType)
                        count = state.gatherData.count;
                } else {
                    const ExtraListPtr extra = {0};
                    TESObjectREFR_AddInventoryItem(actor, item, extra, 1, 0, 0, 0);
                }
            }
            if (equip) {
                {
                    BGSObjectInstance object(reinterpret_cast<TESForm*>(pItem), 0);
                    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(actor, object, 0, count, 0,
                                              true, preventUnequip, true, false, preventUnequip);
                }
                if (actor == reinterpret_cast<Actor*>(pPlayer_2) && iHideMessageFlag == 0) {
                    BSStringT<char, -1, DynamicMemoryManagementPol> pstring;
                    const char* fullName = TESFullName::GetFullName(reinterpret_cast<TESForm*>(pItem));
                    pstring.SPrintF("%s %s", fullName, sEquipItemOnPlayer.uValue.str);
                    char* const message = pstring.text;
                    SendHUDMessage::ShowHUDMessage(message ? message : "", 0, true, true);
                    pPlayer_2->UpdatePlayer3d();
                    if (message) {
                        // Q14: The buffer release uses the memory manager's inline singleton initialization.
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(message, false);
                    }
                }
            }
        }
    }
    return true;
}
