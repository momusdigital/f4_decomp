// hkStringPtr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkStringPtr
{
public:
    const char *cString() const;
    int getLength() const;
    void printf(const char *, ...);
    void set(const char *, int);
    void setPointerAligned(const char *);
    int compareTo(const char *) const;

    const char *m_stringAndFlag;   // 0x0
};   // 0x8
