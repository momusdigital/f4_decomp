// BSClearZNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiNode.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSClearZNode : public NiNode
{
public:
    virtual ~BSClearZNode();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);

    bool bChangeFarClip;   // 0x140
    bool bChangeNearClip;   // 0x141
    float fFarClip;   // 0x144
    float fNearClip;   // 0x148
};   // 0x150
