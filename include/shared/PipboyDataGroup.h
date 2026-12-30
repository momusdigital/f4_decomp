#pragma once
#include "f4_common.h"

struct PipboyDataGroupArg_PipboyDataGroup_ctor;
struct PipboyObject;

class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent);
    virtual ~PipboyDataGroup();
    char groupData[0x90];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LockDataGroup();
    void UnlockDataGroup();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Clear();
    void DispatchChanges();
};
