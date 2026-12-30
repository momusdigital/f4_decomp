// NiFloatExtraDataController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiExtraDataController.h"

class NiBlendInterpolator;
class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiFloatExtraDataController : public NiExtraDataController
{
public:
    virtual ~NiFloatExtraDataController();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void Update(NiUpdateData &);
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short, bool, bool, float, unsigned char) const;
    virtual bool InterpolatorIsCorrectType(NiInterpolator *, unsigned short) const;
};   // 0x60
