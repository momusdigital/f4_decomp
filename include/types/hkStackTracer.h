// hkStackTracer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkStackTracer
{
public:
    virtual ~hkStackTracer();
    void dumpStackTrace(const unsigned __int64 *, int, void *, void *) const;
    int getStackTrace(unsigned __int64 *, int, int);
    void getModuleInfo(void *, void *) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void refreshSymbols();
};   // 0x8
