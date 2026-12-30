// PathFollowerStatePlayIdle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IPathFollowerState.h"

class PathFollowerStatePlayIdle : public IPathFollowerState
{
public:
    // src: PC_PDB_2019
    enum STATE
    {
        STATE_IDLE,
        STATE_PLAYING,
        STATE_DONE,
        STATE_PLAYED,
        STATE_PLAYING_THIS_FRAME,
        STATE_PLAYED_WAITING_ONE_FRAME,
    };

    virtual ~PathFollowerStatePlayIdle();

    __declspec(align(8)) uint8_t spIdleData[0x8];   // BSTSmartPointer<PathIdleData,BSTSmartPointerIntrusiveRefCount>, 0x8
    int eState;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void OnPlayIdleResult(const unsigned int, bool);
};   // 0x18
