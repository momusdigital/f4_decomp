// hkDataArrayImpl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDataRefCounted.h"

class hkBool;
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataObject_Value;
class hkDataWorld;
class hkHalf;
struct hkResult;
struct hkStridedBasicArray;

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual ~hkDataArrayImpl();
    virtual void *getType() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual int getSize() const;
    virtual const hkDataClassImpl *getClass() const;
    virtual hkDataWorld *getWorld() const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    virtual int getUnderlyingIntegerSize() const;
    virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
    virtual const float *asVec(int) const;
    virtual void setVec(int, const float *);
    virtual const char *asString(int) const;
    virtual void setString(int, const char *);
    virtual float asReal(int) const;
    virtual void setReal(int, float);
    virtual int asInt(int) const;
    virtual void setInt(int, int);
    virtual __int64 asInt64(int) const;
    virtual void setInt64(int, __int64);
    virtual hkDataObjectImpl *asObject(int) const;
    virtual void setObject(int, hkDataObjectImpl *);
    virtual hkDataArrayImpl *asArray(int) const;
    virtual void setArray(int, hkDataArrayImpl *);
    virtual hkHalf asHalf(int) const;
    virtual void setHalf(int, hkHalf);
    virtual void setAll(const hkBool *, int);
    virtual void setAll(const char *, int);
    virtual void setAll(const signed char *, int);
    virtual void setAll(const unsigned char *, int);
    virtual void setAll(const short *, int);
    virtual void setAll(const unsigned short *, int);
    virtual void setAll(const int *, int);
    virtual void setAll(const unsigned int *, int);
    virtual void setAll(const __int64 *, int);
    virtual void setAll(const unsigned __int64 *, int);
    virtual void setAll(const float *, int);
    virtual void setAll(const hkHalf *, int);
    void set(int, const hkDataObject_Value &);
};   // 0x10
