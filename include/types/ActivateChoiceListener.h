// ActivateChoiceListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IMultiActivateUser.h"

struct PickRefUpdateEvent;

class ActivateChoiceListener : public IMultiActivateUser
{
public:
    virtual ~ActivateChoiceListener();
    virtual void UpdatePickRef(const PickRefUpdateEvent &);
    virtual void OnButtonRelease(int);

    __declspec(align(8)) uint8_t ActivateChoiceListA[0x30];   // BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *,4>, 0x10
    float SkipDefaultChoice;   // 0x40
};   // 0x48
