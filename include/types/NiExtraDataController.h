// NiExtraDataController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiPointer.h"
#include "types/NiSingleInterpController.h"

class NiCloningProcess;
class NiObjectNET;
class NiRTTI;
class NiStream;

class BSFixedString;
class NiExtraDataController : public NiSingleInterpController
{
public:
    virtual ~NiExtraDataController();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void ProcessClone(NiCloningProcess &);
    virtual const char *GetCtlrID();
    virtual bool InterpTargetIsCorrectType(NiObjectNET *) const;

    BSFixedString m_kExtraDataName;   // 0x50
    NiPointer<NiExtraData> m_spExtraData;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiExtraDataController *, NiCloningProcess &);
    void GetExtraDataPointerFromName();
    void SetExtraDataName(const BSFixedString &);
};   // 0x60
