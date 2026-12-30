// NiLookAtController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiTFlags.h"
#include "types/NiTimeController.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiLookAtController : public NiTimeController
{
public:
    virtual ~NiLookAtController();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiLookAtController *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    static NiObject *CreateObject();
    unsigned short GetField(unsigned short, unsigned short) const;
    bool GetBit(unsigned short) const;
    virtual void Update(NiUpdateData &);
    NiAVObject *GetLookAt() const;
    void SetFlip(bool);
    bool GetFlip() const;
    void SetAxis(int);
    int GetAxis() const;

    NiTFlags<unsigned short,NiLookAtController> m_uFlags;   // 0x48
    NiAVObject *m_pkLookAt;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetField(unsigned short, unsigned short, unsigned short);
    void SetLookAt(NiAVObject *);
};   // 0x58
