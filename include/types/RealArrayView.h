// RealArrayView: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDataArrayImpl.h"

class hkDataClassImpl;
class hkDataWorld;
class hkDataWorldDict;
struct hkResult;
struct hkStridedBasicArray;

struct RealArrayView : public hkDataArrayImpl
{
public:
    virtual ~RealArrayView();
    virtual float asReal(int) const;
    virtual void setReal(int, float);
    virtual void *getType() const;
    virtual hkDataWorld *getWorld() const;
    virtual int getSize() const;
    virtual const hkDataClassImpl *getClass() const;
    virtual void reserve(int);
    virtual void setSize(int);
    virtual void clear();
    virtual hkResult asStridedBasicArray(hkStridedBasicArray &);
    virtual void setAll(const float *, int);

    hkDataWorldDict *m_world;   // 0x10
    float *m_data;   // 0x18
    int m_size;   // 0x20
};   // 0x28
