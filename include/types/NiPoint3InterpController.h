// NiPoint3InterpController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiSingleInterpController.h"

class NiInterpolator;
class NiObject;
class NiPoint3;
class NiRTTI;

class NiCloningProcess;
class NiPoint3InterpController : public NiSingleInterpController
{
public:
    virtual ~NiPoint3InterpController();
    virtual void GetTargetPoint3Value(NiPoint3 &);
    virtual const NiRTTI *GetRTTI() const;
    virtual bool IsEqual(NiObject *);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiPoint3InterpController *, NiCloningProcess &);
};   // 0x50
