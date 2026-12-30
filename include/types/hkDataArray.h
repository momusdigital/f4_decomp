// hkDataArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkDataArrayImpl;
class hkDataClass;
class hkHalf;
struct hkResult;
struct hkStridedBasicArray;

class hkDataArray
{
public:
    hkResult asStridedBasicArray(hkStridedBasicArray &) const;
    int getSize() const;
    void setSize(int);
    int getUnderlyingIntegerSize() const;
    void *getType() const;
    hkDataClass getClass() const;
    hkDataArray swizzleObjectMember(const char *) const;
    void setAll(const hkHalf *, int);
    void setAll(const float *, int);
    void setAll(const unsigned __int64 *, int);
    void setAll(const __int64 *, int);
    void setAll(const unsigned int *, int);
    void setAll(const int *, int);
    void setAll(const unsigned short *, int);
    void setAll(const short *, int);
    void setAll(const unsigned char *, int);
    void setAll(const signed char *, int);
    void setAll(const char *, int);
    void setAll(const hkBool *, int);
    const hkDataArrayImpl *getImplementation() const;
    hkDataArrayImpl *getImplementation();

    hkDataArrayImpl *m_impl;   // 0x0
};   // 0x8
