// BSAnimNote: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiTextKey;

class BSAnimNote : public NiObject
{
public:
    // src: PC_PDB_2019
    enum AnimNoteType
    {
        BS_ANT_INVALID,
        BS_ANT_GRABIK,
        BS_ANT_LOOKIK,
    };

    virtual ~BSAnimNote();
    virtual bool ParseTextKey(const NiTextKey *);
    virtual const NiRTTI *GetRTTI() const;
    virtual void LinkObject(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSAnimNote *, NiCloningProcess &);

    int eType;   // 0x10
    float fTime;   // 0x14
};   // 0x18
