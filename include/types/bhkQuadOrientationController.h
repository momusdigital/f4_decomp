// bhkQuadOrientationController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/bhkICharOrientationController.h"
#include "types/hkVector4f.h"

class bhkCharacterController;
class hkContactPoint;
class hkVector4f;

class bhkQuadOrientationController : public bhkICharOrientationController
{
public:
    virtual ~bhkQuadOrientationController();
    virtual void AddToClosestSupportImpl(const hkVector4f &);
    virtual int AdjustCastBasedOnSupportImpl(bhkCharacterController &, const hkVector4f &, hkVector4f &);
    virtual void ApplyRotationForBumpedCharacterImpl(bhkCharacterController &, const hkContactPoint &, bhkCharacterController &);
    virtual void CalculatePitchAndRollImpl(bhkCharacterController &);
    virtual void ResetSupportImpl();
    void ClearSupportHeight();
    void AddSupportHeight(unsigned int, const hkVector4f &);
    float ComputeTiltUsingSupport(bhkCharacterController &, int, int, float, float, float);
    bool FindSupportPoint(bhkCharacterController &, unsigned int, const hkVector4f &, hkVector4f &);

    hkVector4f SupportQueryPosA_WS[4];   // 0x10
    hkVector4f SupportQueryPosA_BS[4];   // 0x50
    hkVector4f SupportHeight[4];   // 0x90
    unsigned int SupportHeightCount[4];   // 0xd0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetCachedSupportPointAvg(unsigned int, hkVector4f &) const;
};   // 0xe0
