// BSPSysSubTexModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPSysModifier.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSPSysSubTexModifier : public NiPSysModifier
{
public:
    virtual ~BSPSysSubTexModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);

    float fStartFrame;   // 0x30
    float fStartFrameFudge;   // 0x34
    float fEndFrame;   // 0x38
    float fLoopStartFrame;   // 0x3c
    float fLoopStartFrameFudge;   // 0x40
    float fFrameCount;   // 0x44
    float fFrameCountFudge;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSPSysSubTexModifier *, NiCloningProcess &);
};   // 0x50
