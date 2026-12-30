// BSPortal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSOcclusionPlane.h"

class BSMultiBoundRoom;
class BSPortalSharedNode;
class NiRTTI;

class BSPortal : public BSOcclusionPlane
{
public:
    virtual ~BSPortal();
    virtual const NiRTTI *GetRTTI() const;

    BSMultiBoundRoom *pMultiBoundRoom[2];   // 0x130
    NiPointer<BSPortalSharedNode> spSharedGeometry;   // 0x140
};   // 0x150
