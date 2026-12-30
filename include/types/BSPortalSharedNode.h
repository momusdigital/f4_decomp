// BSPortalSharedNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/NiNode.h"

class BSLight;
class BSPortal;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;

class BSPortalSharedNode : public NiNode
{
public:
    virtual ~BSPortalSharedNode();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void OnVisible(NiCullingProcess &);

    BSTArray<BSLight *,BSTArrayHeapAllocator> kLights;   // 0x140
    BSPortal *pPortal;   // 0x158

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BSPortal *QPortal();
};   // 0x160
