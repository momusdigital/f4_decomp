// BSPackedTaskQueue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSPackedTask;
class BSPackedTaskQueue
{
public:
    bool Process();

    __declspec(align(8)) uint8_t Queue[0x28];   // BSTCommonScrapHeapMessageQueue<BSPackedTask>, 0x0
    void *pUnpackFunc;   // function *, 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Enqueue(const BSPackedTask &);
    void Kill();
};   // 0x30
