// NiPSysModifierCtlr: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/NiSingleInterpController.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiPSysModifier;
class NiRTTI;
class NiStream;

class BSFixedString;
class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    virtual ~NiPSysModifierCtlr();
    virtual void HandleReset();
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiPSysModifierCtlr *, NiCloningProcess &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void SetTarget(NiObjectNET *);
    virtual void ProcessClone(NiCloningProcess &);
    virtual void PostLinkObject(NiStream &);
    virtual bool InterpTargetIsCorrectType(NiObjectNET *) const;
    void GetModifierPointerFromName();

    BSFixedString m_kModifierName;   // 0x50
    NiPSysModifier *m_pkModifier;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetModifierName(const BSFixedString &);
};   // 0x60
