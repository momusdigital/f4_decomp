// hkbMessageLog: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbMessageLog
{
public:
    int getNumMessages();
    const char *getMessage(int);
    void addMessage(const char *);
    void clearMessages();

    void *m_messages;   // hkArray<hkStringPtr,hkContainerHeapAllocator> *, 0x0
    int m_maxMessages;   // 0x8
};   // 0x10
