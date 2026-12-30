// hkDataWorldCloner: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkDataArray;
class hkDataClassImpl;
struct hkDataClass_MemberInfo;
class hkDataObject;
struct hkResult;

class hkDataWorldCloner
{
public:
    hkResult clone();
    void copyArray(hkDataArray &, const hkDataArray &, int);
    void copyValue(hkDataObject &, const hkDataObject &, const hkDataClass_MemberInfo &);
    hkDataClassImpl *findDestClass(const char *);
    void copyObjectMembers(hkDataObject &, const hkDataObject &);
    hkDataObject copyObject(const hkDataObject &);

    __declspec(align(8)) uint8_t m_dstWorld[0x8];   // hkDataWorld &, 0x0
    __declspec(align(8)) uint8_t m_srcWorld[0x8];   // const hkDataWorld &, 0x8
    __declspec(align(8)) uint8_t m_copied[0x10];   // hkMap<hkDataObject_Handle,hkDataObject_Handle,hkMapOperations<hkDataObject_Handle>,hkConta, 0x10
};   // 0x20
