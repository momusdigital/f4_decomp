// NiObjectNET.h: NiObjectNET, an NiObject with a name, its time controllers and its extra data (standards Q5: use it,
// do not redefine it).
// src: PC_PDB_2019 (class NiObjectNET, 0x28 bytes, and the eight functions of NiObject it overrides) and CommonLibF4
// (RE::NiObjectNET, MIT) for the layout; the field names are the ones the tree's own copies agree on: m_kName in 209
// of them, m_spControllers in 185, pExtra in 102.
// It adds no virtual function to NiObject's table. The overrides below are the slots and signatures the symbols give
// it; they are the same slots, so the table does not change.
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPointer.h"

class NiExtraDataContainer;
class NiTimeController;

// gamebryo/corelibs/nimain/niobjectnet.h  (size 0x28)
class BSFixedString;
class NiCloningProcess;
class NiExtraData;
class NiRTTI;
class NiObjectNET : public NiObject
{
public:
    // src: PC_PDB_2019
    enum CopyType
    {
        COPY_NONE,
        COPY_EXACT,
        COPY_UNIQUE,
    };

    // the slots of NiObject this class overrides: the same slots, so the table does not change. They are declared so
    // that a qualified call, NiObjectNET::LoadBinary(...), reaches this class and not NiObject.
    virtual ~NiObjectNET();                                  // slot 0  (+0x0)
    virtual const NiRTTI* GetRTTI() const;                   // slot 2  (+0x10)
    virtual void LoadBinary(NiStream& arStream);             // slot 27 (+0xd8)
    virtual void LinkObject(NiStream& arStream);             // slot 28 (+0xe0)
    virtual bool RegisterStreamables(NiStream& arStream);    // slot 29 (+0xe8)
    virtual void SaveBinary(NiStream& arStream);             // slot 30 (+0xf0)
    virtual bool IsEqual(NiObject* apObject);                // slot 31 (+0xf8)
    virtual void ProcessClone(NiCloningProcess& arCloning);  // slot 32 (+0x100)
    virtual void PostLinkObject(NiStream& arStream);         // slot 33 (+0x108)

    BSFixedString m_kName;                          // 0x10
    NiPointer<NiTimeController> m_spControllers;    // 0x18
    NiExtraDataContainer* pExtra;                   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiObjectNET *, NiCloningProcess &);
    void SetName(BSFixedString &&);
    void SetName(const BSFixedString &);
    const BSFixedString &GetName() const;
    unsigned short GetExtraDataSize() const;
    bool AddExtraData(NiExtraData *);
    bool AddExtraData(const BSFixedString &, NiExtraData *);
    NiExtraData *GetExtraData(const BSFixedString &) const;
    NiExtraData *GetExtraDataAt(unsigned short) const;
    bool RemoveExtraData(const BSFixedString &);
    void RemoveAllExtraData();
    void PrependController(NiTimeController *);
    void SetControllers(NiTimeController *);
    NiTimeController *GetControllers() const;
    void RemoveController(NiTimeController *);
    void RemoveAllControllers();
    bool InsertExtraData(NiExtraData *);
    NiTimeController *GetController(const NiRTTI *) const;
    void MoveExtraDataFrom(NiObjectNET &);
};

// Layout verification (4 PC_PDB_2019 sizeof/offsetof static_asserts; offsetof comes from f4_common.h)
static_assert(sizeof(NiObjectNET) == 0x28, "sizeof(NiObjectNET)");
static_assert(offsetof(NiObjectNET, m_kName) == 0x10, "offsetof(NiObjectNET, m_kName)");
static_assert(offsetof(NiObjectNET, m_spControllers) == 0x18, "offsetof(NiObjectNET, m_spControllers)");
static_assert(offsetof(NiObjectNET, pExtra) == 0x20, "offsetof(NiObjectNET, pExtra)");
