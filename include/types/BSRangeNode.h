// BSRangeNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSNiNode.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSRangeNode : public BSNiNode
{
public:
    virtual ~BSRangeNode();
    virtual void ParseNameForRanges();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual bool RegisterStreamables(NiStream &);
    virtual bool IsEqual(NiObject *);
    bool SetCurrent(unsigned char);

    bool bEnabled;   // 0x140
    unsigned char cCurrent;   // 0x141
    unsigned char cMin;   // 0x142
    unsigned char cMax;   // 0x143

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSRangeNode *, NiCloningProcess &);
    static NiObject *CreateObject();
    unsigned char QCurrent();
    void SetMin(unsigned char);
    void SetMax(unsigned char);
    static void SetVisibilityChangedCB(void *);
};   // 0x150
