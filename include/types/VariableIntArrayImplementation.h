// VariableIntArrayImplementation: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkDataArrayImpl.h"

class hkDataWorldDict;
class hkHalf;

struct VariableIntArrayImplementation : public hkDataArrayImpl
{
public:
    virtual ~VariableIntArrayImplementation();
    virtual int getIntType();
    virtual void reserve(int);
    virtual void setHalf(int, hkHalf);
    void _reallocateArray();
    virtual void setAll(const unsigned short *, int);
    virtual void setAll(const short *, int);
    virtual void setAll(const unsigned int *, int);
    virtual void setAll(const int *, int);
    virtual void setAll(const unsigned __int64 *, int);
    virtual void setAll(const __int64 *, int);

    hkDataWorldDict *m_world;   // 0x10
    int m_arrayType;   // 0x18
    __declspec(align(8)) uint8_t m_int32Array[0x10];   // hkArrayBase<int>, 0x20
    __declspec(align(8)) uint8_t m_int64Array[0x10];   // hkArrayBase<__int64>, 0x30
    hkBool m_assigned;   // 0x40
};   // 0x48
