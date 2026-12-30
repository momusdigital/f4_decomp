// NiPSysModifierFloatCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifierCtlr.h"

class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiCloningProcess;
class NiPSysModifierFloatCtlr : public NiPSysModifierCtlr
{
public:
    virtual ~NiPSysModifierFloatCtlr();
    virtual void GetTargetFloatValue(float &);
    virtual void SetTargetFloatValue(float);
    virtual const NiRTTI *GetRTTI() const;
    virtual bool RegisterStreamables(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void Update(NiUpdateData &);
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPSysModifierFloatCtlr *, NiCloningProcess &);
};   // 0x60
