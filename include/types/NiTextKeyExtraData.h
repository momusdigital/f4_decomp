// NiTextKeyExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiTextKey;

class NiTextKeyExtraData : public NiExtraData
{
public:
    virtual ~NiTextKeyExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiTextKeyExtraData *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    NiTextKey *GetKeys(unsigned int &) const;

    unsigned int m_uiNumKeys;   // 0x18
    NiTextKey *m_pKeys;   // 0x20
};   // 0x28
