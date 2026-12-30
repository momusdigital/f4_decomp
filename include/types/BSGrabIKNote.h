// BSGrabIKNote: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSAnimNote.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiTextKey;

class BSGrabIKNote : public BSAnimNote
{
public:
    // src: PC_PDB_2019
    enum GRABIK_STATE
    {
        BS_GIK_NONE,
        BS_GIK_START,
        BS_GIK_STOP,
    };

    virtual ~BSGrabIKNote();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSGrabIKNote *, NiCloningProcess &);
    virtual bool ParseTextKey(const NiTextKey *);

    int eArm;   // 0x18
    float fGain;   // 0x1c
    int eState;   // 0x20
};   // 0x28
