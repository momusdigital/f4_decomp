#pragma once
#include "f4_common.h"

class IOTask {
public:
    virtual ~IOTask();

    uint32_t uiState;
    uint8_t pad0C[3];
    uint8_t ePriority;
    uint8_t pad10[0x20];
    volatile long iRefCount;
    uint8_t pad34[0xc];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned __int64 GetKey() const;
    bool GetTaskCanceled() const;
    int GetState() const;
    bool SwitchState(int, int);
    void IncRefCount();
    void DecRefCount();
    unsigned char GetPriority() const;
    void SetPriority(unsigned char);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetTaskFinished() const;
};
