// hkDataClassNative: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDataClassImpl.h"

class hkClass;
class hkDataWorldNative;

class hkClassMember;
struct hkDataClass_MemberInfo;
class hkDataClassNative : public hkDataClassImpl
{
public:
    virtual ~hkDataClassNative();

    const hkClass *m_class;   // 0x10
    hkDataWorldNative *m_world;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void fillMemberInfo(const hkClassMember &, hkDataClass_MemberInfo &) const;
};   // 0x20
