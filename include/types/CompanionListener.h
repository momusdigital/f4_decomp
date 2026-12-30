// CompanionListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IMultiActivateUser.h"

class CompanionListener : public IMultiActivateUser
{
public:
    virtual ~CompanionListener();
    virtual void OnButtonRelease(int);
    static void EndCompanionCommandState();

    const char *pCommandText;   // 0x10
    __declspec(align(8)) uint8_t _IsEnabled[0x18];   // BSTValueEventSource<CompanionMenuEnabled>, 0x18
};   // 0x30
