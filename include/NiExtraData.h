// NiExtraData.h: NiExtraData, a named piece of data an NiObjectNET carries (standards Q5: use it, do not redefine it).
// src: PC_PDB_2019 (class NiExtraData, 0x18 bytes: BSFixedString m_kName at 0x10, and the six functions of NiObject it
// overrides) and CommonLibF4 (RE::NiExtraData, MIT) for the four virtual functions it adds and their order, which is
// the 1.10.163 one. The member keeps the PDB's name: about 50 of the tree's private copies write m_kName, against 22
// that write name.
// The PDB has m_kName protected, behind public GetName() and SetName(). It is public here until those two are
// written, because the units that have it read the field directly.
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"

// gamebryo/corelibs/nimain/niextradata.h  (size 0x18)
class BSFixedString;
class NiCloningProcess;
class NiObject;
class NiExtraData : public NiObject
{
public:
    // the slots of NiObject this class overrides: the same slots, so the table does not change. They are declared so
    // that a qualified call, NiExtraData::LoadBinary(...), reaches this class and not NiObject.
    virtual ~NiExtraData();                                  // slot 0  (+0x0)
    virtual const NiRTTI* GetRTTI() const;                   // slot 2  (+0x10)
    virtual void LoadBinary(NiStream& arStream);             // slot 27 (+0xd8)
    virtual void LinkObject(NiStream& arStream);             // slot 28 (+0xe0)
    virtual bool RegisterStreamables(NiStream& arStream);    // slot 29 (+0xe8)
    virtual void SaveBinary(NiStream& arStream);             // slot 30 (+0xf0)
    virtual bool IsEqual(NiObject* apObject);                // slot 31 (+0xf8)

    // virtual functions in vftable order (the slots this class adds to NiObject's)
    virtual bool KeepForExport() const;        // slot 40 (+0x140)
    virtual bool KeepForExporterOnly() const;  // slot 41 (+0x148)
    virtual bool IsStreamable() const;         // slot 42 (+0x150)
    virtual bool IsCloneable() const;          // slot 43 (+0x158)

    BSFixedString m_kName;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiExtraData *, NiCloningProcess &);
    static NiObject *CreateObject();
    const BSFixedString &GetName() const;
    void SetName(const BSFixedString &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearName();
};
