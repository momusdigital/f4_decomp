// BSOrderedNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiBound.h"
#include "types/BSNiNode.h"

class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSOrderedNode : public BSNiNode
{
public:
    virtual ~BSOrderedNode();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    virtual void OnVisible(NiCullingProcess &);
    void UpdateOrderedBound();

    NiBound StaticBound;   // 0x140
    bool bHasStaticBound;   // 0x150

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSOrderedNode *, NiCloningProcess &);
};   // 0x160
