// bhkRagdollPenetrationUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/hkaNpRagdollRaycastInterface.h"

class NiAVObject;
class hkBool;
class hkVector4f;
class hknpBSWorld;

class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface, public BSIntrusiveRefCounted
{
public:
    virtual ~bhkRagdollPenetrationUtil();
    bool Initialize(NiAVObject *, int);
    void Update();
    void ResetSystems();
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, hkVector4f &, hkVector4f &);
    void Clear();

    __declspec(align(8)) uint8_t ActiveSystems[0x18];   // BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *,BSTArrayHeapAllocator>, 0x10
    const hknpBSWorld *pWorld;   // 0x28
    BSPrecisionTimer DetectionTimer;   // 0x30
    int iGroup;   // 0x40
    unsigned int uiInitAttempts;   // 0x44
    bool bAttemptToInitializeNextUpdate;   // 0x48
};   // 0x50
