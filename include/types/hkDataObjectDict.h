// hkDataObjectDict: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDataObjectImpl.h"

struct _hkDataObject_MemberHandle;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataObject_Value;
class hkHalf;
class hkMemoryAllocator;

class hkDataWorldDict;
class hkDataObjectDict : public hkDataObjectImpl
{
public:
    virtual ~hkDataObjectDict();
    hkMemoryAllocator &getAllocator();
    virtual unsigned int createdDuringPatching() const;
    virtual const hkDataClassImpl *getClass() const;
    void selfDestruct();
    virtual void destroy();
    virtual int getMemberIterator() const;
    virtual unsigned int isValid(int) const;
    void clear(int, unsigned int);
    virtual unsigned int isSet(const _hkDataObject_MemberHandle *);
    virtual __int64 asInt(const _hkDataObject_MemberHandle *);
    virtual void assign(const _hkDataObject_MemberHandle *, int);
    virtual void assign(const _hkDataObject_MemberHandle *, __int64);
    virtual void assign(const _hkDataObject_MemberHandle *, const float *, int);
    virtual void assign(const _hkDataObject_MemberHandle *, hkHalf);
    virtual void assign(const _hkDataObject_MemberHandle *, float);
    virtual void assign(const _hkDataObject_MemberHandle *, const char *);
    virtual void assign(const _hkDataObject_MemberHandle *, hkDataArrayImpl *);
    virtual void assign(const _hkDataObject_MemberHandle *, hkDataObjectImpl *);
    virtual void assign(const _hkDataObject_MemberHandle *, const hkDataObject_Value &);

    __declspec(align(8)) uint8_t m_class[0x8];   // hkRefPtr<hkDataClassDict const >, 0x10
    __declspec(align(8)) uint8_t m_memberData[0x10];   // hkArrayBase<hkDataObjectDict::MemberData>, 0x18
    unsigned int m_createdDuringPatching;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkDataWorldDict *getInnerWorld() const;
};   // 0x30
