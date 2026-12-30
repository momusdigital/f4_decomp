// BSLookIKNote: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSAnimNote.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiTextKey;

class BSLookIKNote : public BSAnimNote
{
public:
    virtual ~BSLookIKNote();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LinkObject(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual bool ParseTextKey(const NiTextKey *);

    float fGain;   // 0x18
    int eState;   // 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSLookIKNote *, NiCloningProcess &);
};   // 0x20
