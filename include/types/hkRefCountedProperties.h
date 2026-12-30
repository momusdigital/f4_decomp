// hkRefCountedProperties: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkReferencedObject;

class hkClass;
class hkRefCountedProperties
{
public:
    void addProperty(unsigned short, hkReferencedObject *);
    void removeProperty(unsigned short);
    hkReferencedObject *accessProperty(unsigned short) const;
    int getNumKeys() const;
    unsigned short getKey(int) const;
    void addPropertyInternal(unsigned short, hkReferencedObject *, int);

    __declspec(align(8)) uint8_t m_entries[0x10];   // hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator>, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    void replaceProperty(unsigned short, hkReferencedObject *);
};   // 0x10
