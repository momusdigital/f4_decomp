#pragma once
#include "f4_common.h"

// src: PC_PDB_2019 (hkDataClass), 8 bytes
class hkDataClassImpl;
struct hkDataClass_MemberInfo;
class hkDataWorld;
class hkDataClass {
public:
    uint8_t m_data[8];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int isNull() const;
    const char *getName() const;
    int getVersion() const;
    hkDataClass getParent() const;
    const hkDataWorld *getWorld() const;
    int getNumDeclaredMembers() const;
    int getNumMembers() const;
    void getMemberInfo(int, hkDataClass_MemberInfo &) const;
    int getMemberIndexByName(const char *) const;
    hkDataClassImpl *getImplementation();
    const hkDataClassImpl *getImplementation() const;
};
