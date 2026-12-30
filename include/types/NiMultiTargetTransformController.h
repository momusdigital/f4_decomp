// NiMultiTargetTransformController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiInterpController.h"

class NiAVObject;
class NiBlendTransformInterpolator;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiMultiTargetTransformController : public NiInterpController
{
public:
    virtual ~NiMultiTargetTransformController();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiMultiTargetTransformController *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    static NiObject *CreateObject();
    virtual void Update(NiUpdateData &);
    virtual void ResetTimeExtrema();
    void ClearInterpolators();
    virtual void ProcessClone(NiCloningProcess &);
    void AllocateStorage(unsigned short);

    NiBlendTransformInterpolator *m_pkBlendInterps;   // 0x48
    NiAVObject **m_ppkTargets;   // 0x50
    unsigned short m_usNumInterps;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ReAllocateStorage(unsigned short);
};   // 0x60
