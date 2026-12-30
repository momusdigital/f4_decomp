// BSDynamicTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPointer.h"
#include "types/BSTriShape.h"

class BSGeometrySegmentData;
class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiColorA;
class BSDynamicTriShape : public BSTriShape
{
public:
    virtual ~BSDynamicTriShape();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSDynamicTriShape *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    static NiObject *CreateObject();
    void *LockDynamicData();
    const void *LockDynamicDataForRead();
    void UnlockDynamicData();
    void SetDynamicDataSize(unsigned int);
    void UpdateDynamicPositions(NiPoint3 *, bool);
    void UpdateDynamicPositionsEyeData(NiPoint3 *, float *, bool);

    unsigned int uiDynamicDataSize;   // 0x170
    unsigned int uiFrameCount;   // 0x174
    BSSpinLock DynamicDataAccessSpinLock;   // 0x178
    void *pDynamicData;   // 0x180
    NiPointer<BSGeometrySegmentData> spSegments;   // 0x188
    __declspec(align(8)) uint8_t DynamicData[0x10];   // BSGraphics::DynamicTriShapeData, 0x190
    __declspec(align(8)) uint8_t DynamicDrawData[0x10];   // BSGraphics::DynamicTriShapeDrawData, 0x1a0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QDynamicDataSize() const;
    void UpdateDynamicLandPositionsNormalsColors(NiPoint3 *, NiPoint3 *, NiPoint3 *, NiPoint3 *, NiColorA *, bool);
    void UpdateDynamicLandTextureWeights(NiColorA *, NiColorA *);
};   // 0x1b0
