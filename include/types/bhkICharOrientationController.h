// bhkICharOrientationController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class bhkCharacterController;
class bhkWorld;
class hkContactPoint;
class hkVector4f;

class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController();
    virtual void SetSizeImpl(bhkCharacterController &, float);
    virtual void UpdateSupportQueryLocationsImpl(bhkCharacterController &);
    virtual void AddToClosestSupportImpl(const hkVector4f &);
    virtual int AdjustCastBasedOnSupportImpl(bhkCharacterController &, const hkVector4f &, hkVector4f &);
    virtual void AdjustMovingBumpedObjectImpl(bhkCharacterController &, const hkVector4f &, float, hkVector4f &);
    virtual void ApplyRotationForBumpedCharacterImpl(bhkCharacterController &, const hkContactPoint &, bhkCharacterController &);
    virtual bool IsContactPointTooHighImpl(bhkCharacterController &, float, float, int, bool &);
    virtual void CalculatePitchAndRollImpl(bhkCharacterController &);
    virtual void ResetSupportImpl();
    virtual bool IsReleasableImpl();
    virtual void UpdateSupportedImpl(bool &);
    virtual void SetWorldImpl(bhkWorld *);
    virtual void UpdateNoSimImpl();
    virtual void EnableNoSimImpl(bool);
    void SetWorld(bhkWorld *);
};   // 0x8
