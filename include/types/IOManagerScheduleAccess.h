// IOManagerScheduleAccess: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class IOTask;

struct IOManagerScheduleAccess
{
public:
    static IOTask *QParent(const IOTask *);
    static IOTask *QLeftChild(const IOTask *);
    static IOTask *QRightChild(const IOTask *);
};   // 0x1
