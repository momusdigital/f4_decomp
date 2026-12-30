// hclTransformSetUsageTracker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hclClothData;
struct hclTransformSetUsage;
class hkBool;

class hclTransformSetUsageTracker
{
public:
    static void trackClothDataTransformSetUsage(hclClothData *);
    void flagAllTransformsRead(unsigned int, int);
    void flagTransformRead(unsigned int, unsigned int, int);
    void flagTransformWritten(unsigned int, unsigned int, int);
    void getTransformSetUsageResult(unsigned int, hclTransformSetUsage &) const;
    hkBool isRead(unsigned int, int) const;
    hkBool isReadBeforeWrite(unsigned int, int) const;
    hkBool isWritten(unsigned int, int) const;

    const hclClothData *m_clothData;   // 0x0
    __declspec(align(8)) uint8_t m_transformSetTransformUsage[0x10];   // hkArray<hclTransformSetUsageTracker::ComponentTransformTrackers,hkContainerHeapAllocator>, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void flagAllTransformsWritten(unsigned int, int);
    const hclClothData *getClothData() const;
    hkBool isFullyWritten(unsigned int, int) const;
};   // 0x18
