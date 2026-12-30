// hkDataArrayNative: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDataArrayImpl.h"

class hkBool;
class hkClass;
class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataWorldNative;
class hkHalf;
struct hkResult;
struct hkStridedBasicArray;

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    virtual ~hkDataArrayNative();
    virtual const hkDataClassImpl *getClass() const;
    virtual hkDataArrayImpl *asArray(int) const;
    virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    virtual void setAll(const hkHalf *, int);
    virtual void setAll(const float *, int);
    virtual void setAll(const unsigned __int64 *, int);
    virtual void setAll(const __int64 *, int);
    virtual void setAll(const unsigned int *, int);
    virtual void setAll(const int *, int);
    virtual void setAll(const unsigned short *, int);
    virtual void setAll(const short *, int);
    virtual void setAll(const unsigned char *, int);
    virtual void setAll(const signed char *, int);
    virtual void setAll(const char *, int);
    virtual void setAll(const hkBool *, int);
    virtual void setVec(int, const float *);
    virtual void setHalf(int, hkHalf);
    virtual void setArray(int, hkDataArrayImpl *);
    virtual void setObject(int, hkDataObjectImpl *);

    hkDataWorldNative *m_world;   // 0x10
    void *m_address;   // 0x18
    int m_arraySize;   // 0x20
    int m_elementStride;   // 0x24
    int m_nativeType;   // 0x28
    int m_nativeSubType;   // 0x2c
    const hkClass *m_class;   // 0x30
    void *m_dataType;   // hkTypeManager::Type *, 0x38
    int m_tupleCount;   // 0x40
    void *m_arrayObject;   // 0x48
};   // 0x50
