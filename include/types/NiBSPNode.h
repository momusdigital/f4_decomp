// NiBSPNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiNode.h"
#include "types/NiPlane.h"

class NiObject;
class NiRTTI;

class NiCloningProcess;
class NiBSPNode : public NiNode
{
public:
    virtual ~NiBSPNode();
    virtual const NiRTTI *GetRTTI() const;
    static NiObject *CreateObject();

    NiPlane m_kModelPlane;   // 0x140
    NiPlane m_kWorldPlane;   // 0x150

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiBSPNode *, NiCloningProcess &);
    void UpdateWorldPlane();
};   // 0x160
