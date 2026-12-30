// QuickContainerStateData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BSFixedStringCS.h"

struct QuickContainerStateData
{
public:
    bool IsStealingMode() const;
    bool ShouldHideItemList() const;

    __declspec(align(8)) uint8_t ItemDataA[0x88];   // BSTSmallArray<InventoryItemDisplayData,5>, 0x0
    __declspec(align(4)) uint8_t hContainerRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x88
    __declspec(align(4)) uint8_t hInventoryRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8c
    BSFixedStringCS AButtonText;   // 0x90
    BSFixedString ContainerName;   // 0x98
    BSFixedStringCS PerkButtonText;   // 0xa0
    int SelectedClipIndex;   // 0xa8
    int eMode;   // 0xac
    bool PerkButtonEnabled;   // 0xb0
    bool IsNewContainer;   // 0xb1
    bool AddedDroppedItems;   // 0xb2
    bool IsLocked;   // 0xb3
    bool ButtonAEnabled;   // 0xb4
    bool ButtonXEnabled;   // 0xb5
    bool RefreshContainerSize;   // 0xb6
    bool ContainerActivated;   // 0xb7

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool HasPerkButton() const;
    bool CanNavigateList() const;
    bool IsBasicContainer() const;
};   // 0xb8
