// hknpTyremarksWheel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hknpTyremarkPoint;

class hkClass;
class hknpTyremarksWheel : public hkReferencedObject
{
public:
    virtual ~hknpTyremarksWheel();
    void setNumPoints(int);
    const hknpTyremarkPoint &getTyremarkPoint(int) const;

    int m_currentPosition;   // 0x10
    int m_numPoints;   // 0x14
    __declspec(align(8)) uint8_t m_tyremarkPoints[0x10];   // hkArray<hknpTyremarkPoint,hkContainerHeapAllocator>, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    void addTyremarkPoint(hknpTyremarkPoint &);
};   // 0x28
