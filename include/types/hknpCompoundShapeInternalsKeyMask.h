// hknpCompoundShapeInternalsKeyMask: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCompoundShapeKeyMask.h"

class hknpCompoundShape;
struct hknpShapeKeyMask;

struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask
{
public:
    virtual ~hknpCompoundShapeInternalsKeyMask();
    const hknpShapeKeyMask *getInstanceMask(int) const;
    virtual void setShapeKeyEnabled(unsigned int, bool);
    virtual bool commitChanges();
    virtual bool isShapeKeyEnabled(unsigned int) const;

    const hknpCompoundShape *m_shape;   // 0x8
    __declspec(align(8)) uint8_t m_instanceMasks[0x10];   // hkArray<hknpShapeKeyMask *,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_filter[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x20
};   // 0x30
