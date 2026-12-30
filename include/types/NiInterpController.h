// NiInterpController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiTimeController.h"

class BSFixedString;
class NiAVObject;
class NiBlendInterpolator;
class NiCloningProcess;
class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiInterpController : public NiTimeController
{
public:
    virtual ~NiInterpController();
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char *GetInterpolatorID(unsigned short);
    virtual unsigned short GetInterpolatorIndex(const char *) const;
    virtual unsigned short GetInterpolatorIndexFx(const BSFixedString &) const;
    virtual NiInterpolator *GetInterpolator(unsigned short) const;
    virtual void SetInterpolator(NiInterpolator *, unsigned short);
    virtual void ResetTimeExtrema();
    virtual const char *GetCtlrID();
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short, bool, bool, float, unsigned char) const;
    virtual void GuaranteeTimeRange(float, float);
    virtual bool InterpolatorIsCorrectType(NiInterpolator *, unsigned short) const;
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiInterpController *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void Update(NiUpdateData &);
    void SetManagerControlled(bool);
    static void GuaranteeTimeRange(NiAVObject *, float, float);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetManagerControlled() const;
};   // 0x48
