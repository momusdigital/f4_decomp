// hkbVariableValueSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkReferencedObject;

class hkRefVariant;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    virtual ~hkbVariableValueSet();
    hkReferencedObject *getObject(int) const;
    void setObject(int, hkReferencedObject *);
    int addObject(hkReferencedObject *);
    void removeLastWord();
    void removeLastQuad();
    void removeLastObject();

    __declspec(align(8)) uint8_t m_wordVariableValues[0x10];   // hkArray<hkbVariableValue,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_quadVariableValues[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_variantVariableValues[0x10];   // hkArray<hkRefVariant,hkContainerHeapAllocator>, 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkRefVariant &accessObject(int);
};   // 0x40
