// BSXFlags: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiIntegerExtraData.h"

class NiObjectNET;
class NiRTTI;

class NiCloningProcess;
class NiObject;
class BSXFlags : public NiIntegerExtraData
{
public:
    virtual ~BSXFlags();
    virtual const NiRTTI *GetRTTI() const;
    static unsigned int GetFlags(NiObjectNET *, unsigned int);
    unsigned int GetFlags(unsigned int) const;
    bool QFlags(unsigned int) const;
    bool QSearchedBreakable() const;
    bool QSearchedConveyor() const;
    static BSXFlags *Find(NiObjectNET *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSXFlags *, NiCloningProcess &);
    static NiObject *CreateObject();
    bool QEditorMarker() const;
    void Init();
};   // 0x20
