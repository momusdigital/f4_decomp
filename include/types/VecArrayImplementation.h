// VecArrayImplementation: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDataArrayImpl.h"

class hkBool;
class hkDataWorldDict;
class hkHalf;
class hkMemoryAllocator;

struct VecArrayImplementation : public hkDataArrayImpl
{
public:
    virtual ~VecArrayImplementation();
    hkMemoryAllocator &getAllocator() const;
    virtual const float *asVec(int) const;
    virtual void *getType() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int);
    virtual void setAll(const hkHalf *, int);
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
    virtual void setAll(const float *, int);
    int _getNumReal() const;

    __declspec(align(8)) uint8_t m_data[0x10];   // hkArrayBase<float>, 0x10
    hkDataWorldDict *m_world;   // 0x20
    void *m_type;   // hkTypeManager::Type *, 0x28
};   // 0x30
