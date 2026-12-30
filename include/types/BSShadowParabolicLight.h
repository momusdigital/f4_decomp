// BSShadowParabolicLight: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSShadowLight.h"

class BSCullingGroup;
class NiCamera;

class BSShadowParabolicLight : public BSShadowLight
{
public:
    virtual ~BSShadowParabolicLight();
    virtual bool UpdateCamerasI(const NiCamera *);
    virtual void Accumulate(BSCullingGroup *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetIsOmniLight() const;
};   // 0x200
