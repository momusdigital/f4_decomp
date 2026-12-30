// hkDataClassImpl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDataRefCounted.h"

class hkBool;
struct hkDataClass_MemberInfo;
class hkDataWorld;

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataClassImpl();
    virtual const hkDataWorld *getWorld() const;
    virtual const char *getName() const;
    virtual int getVersion() const;
    virtual hkDataClassImpl *getParent() const;
    virtual hkBool isSuperClass(const hkDataClassImpl *) const;
    virtual int getNumDeclaredMembers() const;
    virtual void getDeclaredMemberInfo(int, hkDataClass_MemberInfo &) const;
    virtual int getDeclaredMemberIndexByName(const char *) const;
    virtual int getNumMembers() const;
    virtual void getMemberInfo(int, hkDataClass_MemberInfo &) const;
    virtual int getMemberIndexByName(const char *) const;
    virtual void getAllMemberInfo();
};   // 0x10
