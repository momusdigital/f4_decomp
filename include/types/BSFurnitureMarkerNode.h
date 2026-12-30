// BSFurnitureMarkerNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiExtraData.h"

class BSFurnitureMarker;
class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSFixedString;
class NiObjectNET;
class BSFurnitureMarkerNode : public NiExtraData
{
public:
    virtual ~BSFurnitureMarkerNode();
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(BSFurnitureMarkerNode *, NiCloningProcess &);
    static NiObject *CreateObject();

    BSTArray<BSFurnitureMarker,BSTArrayHeapAllocator> MarkersA;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QNumMarkers() const;
    static BSFurnitureMarkerNode *FindBSFurnitureMarkerNode(NiObjectNET *);
    static const BSFixedString &GetTag();
};   // 0x30
