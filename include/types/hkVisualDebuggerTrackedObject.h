// hkVisualDebuggerTrackedObject: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;

struct hkVisualDebuggerTrackedObject
{
public:
    void *m_ptr;   // 0x0
    const hkClass *m_class;   // 0x8
    unsigned __int64 m_tag;   // 0x10
};   // 0x18
