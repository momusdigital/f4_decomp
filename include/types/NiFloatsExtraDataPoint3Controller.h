// NiFloatsExtraDataPoint3Controller: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/NiExtraDataController.h"

class NiBlendInterpolator;
class NiCloningProcess;
class NiInterpolator;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiFloatsExtraDataPoint3Controller : public NiExtraDataController
{
public:
    virtual ~NiFloatsExtraDataPoint3Controller();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiFloatsExtraDataPoint3Controller *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    virtual void Update(NiUpdateData &);
    virtual NiInterpolator *CreatePoseInterpolator(unsigned short);
    virtual void SynchronizePoseInterpolator(NiInterpolator *, unsigned short);
    virtual NiBlendInterpolator *CreateBlendInterpolator(unsigned short, bool, bool, float, unsigned char) const;
    virtual const char *GetCtlrID();
    virtual bool InterpolatorIsCorrectType(NiInterpolator *, unsigned short) const;

    int m_iFloatsExtraDataIndex;   // 0x60
    BSFixedString m_kCtlrID;   // 0x68
};   // 0x70
