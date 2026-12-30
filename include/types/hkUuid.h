// hkUuid: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkResult;
class hkStringBuf;

class hkUuid
{
public:
    void setRandom();
    hkResult setFromString(const char *);
    void setCombination(const hkUuid &, const char *);
    void setCombination(const hkUuid &, const hkUuid &);
    const char *toString(hkStringBuf &) const;

    unsigned int m_data[4];   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkUuid &getNil();
    static bool isValidUuidString(const char *);
};   // 0x10
