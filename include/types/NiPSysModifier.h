// NiPSysModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"

class BSFixedString;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiParticleSystem;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysModifier : public NiObject
{
public:
    virtual ~NiPSysModifier();
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
    virtual void HandleReset();
    virtual void SetActive(bool);
    virtual void SetSystemPointer(NiParticleSystem *);
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiPSysModifier *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    const BSFixedString &GetName() const;
    virtual void ProcessClone(NiCloningProcess &);

    BSFixedString m_kName;   // 0x10
    unsigned int m_uiOrder;   // 0x18
    NiParticleSystem *m_pkTarget;   // 0x20
    bool m_bActive;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetName(const BSFixedString &);
    NiParticleSystem *GetSystemPointer() const;
};   // 0x30
