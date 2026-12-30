// BSNiNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiNode.h"

class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;

class BSNiNode : public NiNode
{
public:
    virtual ~BSNiNode();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSNiNode *, NiCloningProcess &);
    static void SetNewName(NiNode *, const char *);
};   // 0x140
