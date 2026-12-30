// hkDataClass_MemberInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkDataClassImpl;

struct hkDataClass_MemberInfo
{
public:
    const char *m_name;   // 0x0
    const hkDataClassImpl *m_owner;   // 0x8
    void *m_type;   // hkTypeManager::Type *, 0x10
    const void *m_valuePtr;   // 0x18
};   // 0x20
