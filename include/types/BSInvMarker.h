// BSInvMarker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"
#include "types/InvMarkerData.h"

class BSFixedString;
class InvMarkerData;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSInvMarker : public NiExtraData
{
public:
    virtual ~BSInvMarker();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSInvMarker *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    static const BSFixedString &Tag();
    void SetMark(const InvMarkerData &);

    InvMarkerData Mark;   // 0x18
};   // 0x28
