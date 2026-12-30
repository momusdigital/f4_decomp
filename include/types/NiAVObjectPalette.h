// NiAVObjectPalette: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class BSFixedString;
class NiAVObject;
class NiObject;
class NiRTTI;
class NiStream;

class NiCloningProcess;
class NiAVObjectPalette : public NiObject
{
public:
    virtual ~NiAVObjectPalette();
    virtual NiAVObject *GetAVObject(const BSFixedString &);
    virtual void SetAVObject(const BSFixedString &, NiAVObject *);
    virtual void ResetAndFillFromScenegraph();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiAVObjectPalette *, NiCloningProcess &);
};   // 0x10
