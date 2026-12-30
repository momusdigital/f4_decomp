// BSMeshCombiner: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class BSLeafAnimNode;
class BSMeshLODTriShape;
class BSTriShape;
class NiNode;

class NiAVObject;
class BSMeshCombiner
{
public:
    void AddTriShape(BSTriShape *, bool, unsigned short, unsigned int, unsigned int, BSLeafAnimNode *, unsigned int *);
    void AddLODTriShape(BSMeshLODTriShape *, bool, BSLeafAnimNode *);
    NiNode *DoCombine(const char *);
    static bool MaterialsCompatible(const BSTriShape *, const BSTriShape *);

    __declspec(align(8)) uint8_t entries[0x18];   // BSTArray<BSMeshCombiner::DescEntry,BSTArrayHeapAllocator>, 0x0
    BSTArray<NiPointer<BSTriShape>,BSTArrayHeapAllocator> markers;   // 0x18
    bool bGenerateExtra;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int AddAllMeshes(NiAVObject *, bool);
    static bool CanCombine(BSLeafAnimNode *, float, float);
    static bool CanCombine(BSTriShape *, BSTriShape *);
};   // 0x38
