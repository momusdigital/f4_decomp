// hkDataObjectImpl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDataRefCounted.h"

struct _hkDataObject_MemberHandle;
class hkDataArrayImpl;
class hkDataClassImpl;
struct hkDataClass_MemberInfo;
struct hkDataObject_Handle;
class hkDataObject_Value;
class hkHalf;

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataObjectImpl();
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl *getClass() const;
    virtual hkDataObject_Value accessByName(const char *);
    virtual unsigned int hasMember(const char *) const;
    virtual int getMemberIterator() const;
    virtual unsigned int isValid(int) const;
    virtual int getNextMember(int) const;
    virtual const char *getMemberName(int) const;
    virtual const hkDataObject_Value getMemberValue(int) const;
    virtual hkDataArrayImpl *asArray(const _hkDataObject_MemberHandle *);
    virtual const char *asString(const _hkDataObject_MemberHandle *);
    virtual __int64 asInt(const _hkDataObject_MemberHandle *);
    virtual hkDataObjectImpl *asObject(const _hkDataObject_MemberHandle *);
    virtual const float *asVec(const _hkDataObject_MemberHandle *, int);
    virtual float asReal(const _hkDataObject_MemberHandle *);
    virtual void assign(const _hkDataObject_MemberHandle *, const hkDataObject_Value &);
    virtual void assign(const _hkDataObject_MemberHandle *, hkDataObjectImpl *);
    virtual void assign(const _hkDataObject_MemberHandle *, hkDataArrayImpl *);
    virtual void assign(const _hkDataObject_MemberHandle *, const char *);
    virtual void assign(const _hkDataObject_MemberHandle *, float);
    virtual void assign(const _hkDataObject_MemberHandle *, hkHalf);
    virtual void assign(const _hkDataObject_MemberHandle *, const float *, int);
    virtual void assign(const _hkDataObject_MemberHandle *, int);
    virtual void assign(const _hkDataObject_MemberHandle *, __int64);
    virtual void getMemberInfo(const _hkDataObject_MemberHandle *, hkDataClass_MemberInfo &);
    virtual unsigned int isSet(const _hkDataObject_MemberHandle *);
    virtual unsigned int createdDuringPatching() const;
    virtual void destroy();
    virtual void destroyMember(const char *);
    virtual void getAllMemberHandles();
    static void assignValueImpl(hkDataObjectImpl *, const _hkDataObject_MemberHandle *, const hkDataObject_Value &);
};   // 0x10
