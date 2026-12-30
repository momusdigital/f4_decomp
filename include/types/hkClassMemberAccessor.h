// hkClassMemberAccessor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkClassAccessor;
class hkClassMember;
class hkHalf;

class hkClass;
class hkStringPtr;
struct hkVariant;
class hkClassMemberAccessor
{
public:
    const hkClassMember &getClassMember() const;
    void *getAddress() const;
    void *&asPointer(int) const;
    hkBool &asBool(int) const;
    hkHalf &asHalf(int) const;
    unsigned int &asUint32(int) const;
    short &asInt16(int) const;
    hkClassMemberAccessor member(const char *) const;
    hkClassAccessor object() const;

    void *m_address;   // 0x0
    const hkClassMember *m_member;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkBool isOk() const;
    char *&asCstring(int) const;
    hkStringPtr &asStringPtr(int) const;
    float &asReal(int) const;
    __int64 &asInt64(int) const;
    unsigned __int64 &asUint64(int) const;
    unsigned __int64 &asUlong(int) const;
    unsigned short &asUint16(int) const;
    signed char &asInt8(int) const;
    unsigned char &asUint8(int) const;
    hkVariant &asVariant(int) const;
    void connect(void *, const hkClass &, const char *);
    void connect(void *, const hkClassMember *);
};   // 0x10
