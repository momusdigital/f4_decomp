#pragma once
#include "f4_common.h"

// src: PC_PDB_2019 (hkDataObject), 8 bytes
class hkDataClass;
class hkDataObjectImpl;
struct hkDataObject_Handle;
class hkDataObject_Value;
class hkDataObject {
public:
    uint8_t m_data[8];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkDataObject_Handle getHandle() const;
    const hkDataObjectImpl *getImplementation() const;
    hkDataObjectImpl *getImplementation();
    const hkDataClass getClass() const;
    unsigned int isNull() const;
    int getMemberIterator() const;
    unsigned int isValid(int) const;
    int getNextMember(int) const;
    const hkDataObject_Value getMemberValue(int) const;
    const char *getMemberName(int) const;
    void destroyMember(const char *);
};
