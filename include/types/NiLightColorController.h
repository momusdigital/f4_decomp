// NiLightColorController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiTFlags.h"
#include "types/NiPoint3InterpController.h"

class NiCloningProcess;
class NiObject;
class NiPoint3;
class NiRTTI;

class NiLightColorController : public NiPoint3InterpController
{
public:
    virtual ~NiLightColorController();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    bool GetAmbient() const;
    virtual void GetTargetPoint3Value(NiPoint3 &);

    NiTFlags<unsigned short,NiLightColorController> m_uFlags;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiLightColorController *, NiCloningProcess &);
    void SetAmbient(bool);
};   // 0x58
