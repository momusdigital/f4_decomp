// InventoryUserUIInterfaceEntry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class InventoryUserUIInterfaceEntry
{
public:
    void AddStackID(unsigned int);
    void RemoveStackID(unsigned int);
    unsigned int QStackID(unsigned int) const;
    unsigned int GetEntryCount() const;
    int GetFilterFlag() const;
    bool GetIsFavorite() const;
    bool GetIsFeaturedItem() const;
    void SetQuickkeyIndex(char);

    __declspec(align(4)) uint8_t hInvHandle[0x4];   // InventoryInterface::Handle, 0x0
    __declspec(align(8)) uint8_t usStackIndexA[0x18];   // BSTSmallArray<unsigned short,4>, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void DropItem(unsigned int);
};   // 0x20
