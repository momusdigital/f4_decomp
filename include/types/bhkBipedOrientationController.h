// bhkBipedOrientationController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/bhkICharOrientationController.h"

class bhkCharacterController;
class hkVector4f;

class bhkBipedOrientationController : public bhkICharOrientationController, public BSTSingletonSDM<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~bhkBipedOrientationController();
    virtual void SetSizeImpl(bhkCharacterController &, float);
    virtual void AdjustMovingBumpedObjectImpl(bhkCharacterController &, const hkVector4f &, float, hkVector4f &);
};   // 0x10
