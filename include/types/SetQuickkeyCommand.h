// SetQuickkeyCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/PipboyCommand.h"

class SetQuickkeyCommand : public PipboyCommand
{
public:
    virtual ~SetQuickkeyCommand();

    unsigned int uiItemHandleId;   // 0x28
    unsigned int uiInventoryVersion;   // 0x2c
    unsigned int iQuickkeySlot;   // 0x30
    BSTArray<unsigned int,BSTArrayHeapAllocator> StackIds;   // 0x38
};   // 0x50
