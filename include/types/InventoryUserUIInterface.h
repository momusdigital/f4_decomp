// InventoryUserUIInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "shared/InvInterfaceStateChangeEvent.h"

class InventoryUserUIInterfaceEntry;
class TESBoundObject;

class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    void UpdateInventory_Full();
    void UpdateInventory_Partial(const BSTArray<TESBoundObject const *,BSTArrayHeapAllocator> &);
    InventoryUserUIInterfaceEntry &GetEntry(int);
    void ClearEntries();
    void Reset();
    void QueueListUpdate();

    __declspec(align(4)) uint8_t hInventoryRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x58
    BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator> StackedEntriesA;   // 0x60
    bool bEntriesInvalid;   // 0x78
};   // 0x80
