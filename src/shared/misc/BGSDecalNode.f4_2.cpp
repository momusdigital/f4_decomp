// Functions of shared/misc/BGSDecalNode in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "types/BSTempEffect.h"

// @f4 0x14018a600  shared/misc/BGSDecalNode.cpp:34
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS



// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: Gamebryo (NiObjectNET: SetName)
class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    void SetName(const BSFixedString& arName) throw();   // NiObjectNET::SetName
};

// src: Gamebryo (NiNode, 0x140 bytes)
class NiNode : public NiObjectNET
{
public:
    explicit NiNode(unsigned int auiChildren) throw();

    char cNodeData[0x140 - 0x08];
};

extern const BSFixedString FixedStrings_strSkinnedDecalNode;   // the skinned decal node's name
extern const BSFixedString FixedStrings_strDecalNode;   // the decal node's name

// src: PC_PDB_2019 (BGSDecalNode, 384 bytes)
class BGSDecalNode : public NiNode
{
public:
    BGSDecalNode();

    BSTArray<NiPointer<BSTempEffect> > DecalA;          // 0x140
    BSTArray<unsigned int> DecalCreationFrameA;         // 0x158
    bool bSkinnedNode;                                  // 0x170
    char cPad171[0x180 - 0x171];
};

// A node holding decals, named for the kind of decals it holds (the skinned flag is read as it stands).
// src: PC_PDB_2019 0x14018a600
BGSDecalNode::BGSDecalNode() : NiNode(0)
{
    if (bSkinnedNode)
        SetName(FixedStrings_strSkinnedDecalNode);
    else
        SetName(FixedStrings_strDecalNode);
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
