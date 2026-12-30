// BSDynamicLines: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "types/BSLines.h"

class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiStream;

class NiColorA;
class BSDynamicLines : public BSLines
{
public:
    virtual ~BSDynamicLines();
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSDynamicLines *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    static NiObject *CreateObject();
    void *LockDynamicData();
    void UnlockDynamicData();
    void SetDynamicDataSize(unsigned int);
    void UpdateDynamicPositions(NiPoint3 *, bool);

    unsigned int uiDynamicDataSize;   // 0x170
    BSSpinLock DynamicDataAccessSpinLock;   // 0x174
    void *pDynamicData;   // 0x180

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UpdateDynamicColors(NiColorA *);
};   // 0x190
