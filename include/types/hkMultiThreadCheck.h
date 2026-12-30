// hkMultiThreadCheck: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkMemoryAllocator;
class hkMultiThreadCheck
{
public:
    bool isCheckingEnabled() const;
    static void accessCheckWithParent(const hkMultiThreadCheck *, int, const hkMultiThreadCheck &, int);
    void markForReadImpl(int);
    void markForWriteImpl();
    bool isMarkedForWriteImpl();
    void unmarkForReadImpl();
    void unmarkForWriteImpl();

    unsigned int m_threadId;   // 0x0
    int m_stackTraceId;   // 0x4
    unsigned short m_markCount;   // 0x8
    unsigned short m_markBitStack;   // 0xa

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    void disableChecks();
    void enableChecks();
    void reenableChecks();
    static void staticInit(hkMemoryAllocator *);
    static void staticQuit();
};   // 0xc
