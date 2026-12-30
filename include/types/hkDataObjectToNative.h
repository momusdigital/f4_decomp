// hkDataObjectToNative: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkClassMember;
class hkClassNameRegistry;
class hkDataObject;
class hkDataObject_Value;
struct hkResult;

class hkDataObjectToNative
{
public:
    const hkClass *findClassOf(const hkDataObject &);
    hkResult fillNativeEnumMember(void *, const hkClassMember &, const hkDataObject_Value &, const hkClass &);
    const hkClass *getMemberClassAndCheck(const hkClassMember &, const hkDataObject &);

    const hkClassNameRegistry *m_classReg;   // 0x0
    unsigned int m_allocatedOnHeap;   // 0x8
};   // 0x10
