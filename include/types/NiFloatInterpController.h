// NiFloatInterpController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiSingleInterpController.h"

class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;

class NiCloningProcess;
class NiFloatInterpController : public NiSingleInterpController
{
public:
    virtual ~NiFloatInterpController();
    virtual void GetTargetFloatValue(float &);
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiFloatInterpController *, NiCloningProcess &);
};   // 0x50
