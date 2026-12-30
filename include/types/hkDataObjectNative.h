// hkDataObjectNative: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkClassAccessor.h"
#include "types/hkDataObjectImpl.h"

struct _hkDataObject_MemberHandle;
class hkDataArrayImpl;
class hkDataObjectImpl;
class hkDataObject_Value;
class hkDataWorldNative;

class hkDataObjectNative : public hkDataObjectImpl
{
public:
    virtual ~hkDataObjectNative();
    virtual hkDataObject_Value accessByName(const char *);
    virtual int getMemberIterator() const;
    virtual unsigned int isValid(int) const;
    virtual int getNextMember(int) const;
    virtual hkDataArrayImpl *asArray(const _hkDataObject_MemberHandle *);
    virtual hkDataObjectImpl *asObject(const _hkDataObject_MemberHandle *);

    hkClassAccessor m_object;   // 0x10
    hkDataWorldNative *m_world;   // 0x20
    hkBool m_hasOwnedRef;   // 0x28
};   // 0x30
