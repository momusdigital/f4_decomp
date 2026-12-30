#include "f4_common.h"
#include "hkbContext.h"

// src: PC_PDB_2019 0x14172b070
namespace BShkbUtils
{
    struct GraphInspectionConfiguration
    {
        float fOffsetTime;                // 0x00
        bool bCheckClips;                 // 0x04
        bool bCheckStateMachines;         // 0x05
        bool bUpdateBehavior;             // 0x06
        bool bRecurseAllBlenderChildren;   // 0x07
        bool bCheckModifiers;             // 0x08
        bool bInitiallyInactive;          // 0x09
        bool bCheckAllMSGChildren;        // 0x0a
        bool bActivateWhileRecursing;     // 0x0b
        bool bRestoring;                  // 0x0c
    };

    class GraphInspectionFunctor
    {
    public:
        void* m_vtable;                   // 0x00
    };

    struct RecursionParameters
    {
        float fBlendWeight;               // 0x00
        float fMotionWeight;              // 0x04
        unsigned __int16 usUserData;      // 0x08
        unsigned __int8 InactiveAndDepth;  // 0x0a
        bool bUseNodeMap;                 // 0x0b
    };
}

// src: PDB 1.10.155
class hkbNodeInfo
{
public:
    char m_base[0x3c];
    hkFlags<int, signed char> m_flags;     // 0x3c
};

// src: PDB 1.10.155
class hkbNode
{
public:
    char m_bindable[0x30];                // hkbBindable
    unsigned __int64 m_userData;          // 0x30
    void* m_name;                         // 0x38
    unsigned __int16 m_id;                // 0x40
    signed char m_cloneState;             // 0x42
    unsigned char m_type;                 // 0x43
    char m_pad[4];                        // 0x44
    hkbNodeInfo* m_nodeInfo;              // 0x48
};

// src: PDB 1.10.155
class hkbBehaviorGraph : public hkbNode
{
public:
    char m_base[0x1aa - 0x50];
    hkBool m_isActive;                    // 0x1aa

    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;

    // src: PC_PDB_2019 0x141720e20 (the game's kept copy of this inline body)
    bool isActive(const hkbNode* node) const
    {
        const hkbNode* nodeClone = getNodeClone(const_cast<hkbNode*>(node));
        return nodeClone != nullptr && nodeClone->m_nodeInfo != nullptr &&
            ((unsigned char)((unsigned int)nodeClone->m_nodeInfo->m_flags.get() >> 4) & 1) != 0;
    }
};

// src: PDB 1.10.155
class hkbCharacter
{
public:
    char m_base[0x80];
    hkbBehaviorGraph* m_behaviorGraph;    // 0x80
};

// BSTScrapSet<hkbNode*>: its inlined constructor and the B-tree policy it holds.
struct BSTScrapSetNode
{
    void* Entries[6];
    BSTScrapSetNode* pNodes[7];
    unsigned int uiUsedEntries;
};

struct BSTScrapSet
{
    void* pScrapHeap;                     // 0x00
    unsigned int uiActiveEntry;           // 0x08
    unsigned int uiAllocatedSize;         // 0x0c
    BSTScrapSetNode* pRoot;               // 0x10
    BSTScrapSetNode* pAvailNodes;         // 0x18

    BSTScrapSet();
    ~BSTScrapSet();
};

void BSTObjectArenaScrapAllocBase_ctor(BSTScrapSet* apAlloc) throw();                      // Q14: BSTObjectArenaScrapAllocBase::BSTObjectArenaScrapAllocBase
void* BSTObjectArenaScrapAlloc_Allocate(BSTScrapSet* apAlloc, unsigned int auiSize) throw(); // Q14: BSTObjectArenaScrapAlloc::Allocate
void BSTBTreePolicy_dtor_hkbNode(BSTScrapSet* apPolicy);                           // BSTBTreePolicy<...>::~BSTBTreePolicy
bool GraphInspectionHelper(hkbContext& arContext, const BShkbUtils::GraphInspectionConfiguration& arConfig,
                   BShkbUtils::GraphInspectionFunctor& arInspect, hkbNode& arNode,
                   BShkbUtils::RecursionParameters* apParams, BSTScrapSet* apNodeMap) throw(); // Q14: GraphInspectionHelper

BSTScrapSet::BSTScrapSet()
{
    BSTObjectArenaScrapAllocBase_ctor(this);
    uiActiveEntry = 0;
    uiAllocatedSize = 6;
    pRoot = nullptr;
    pAvailNodes = nullptr;
    BSTScrapSetNode* node = (BSTScrapSetNode*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
    node->uiUsedEntries = 0;
    node->pNodes[0] = nullptr;
    pRoot = node;
}

BSTScrapSet::~BSTScrapSet()
{
    BSTBTreePolicy_dtor_hkbNode(this);
}

namespace BShkbUtils
{
    bool GraphInspectionFromNode(const GraphInspectionConfiguration& arConfig,
                                 GraphInspectionFunctor& arInspect,
                                 hkbContext& arContext,
                                 hkbNode& arNode);
}

// src: PC_PDB_2019 0x14172b070
bool BShkbUtils::GraphInspectionFromNode(const BShkbUtils::GraphInspectionConfiguration& arConfig,
                                         BShkbUtils::GraphInspectionFunctor& arInspect,
                                         hkbContext& arContext,
                                         hkbNode& arNode)
{
    hkbBehaviorGraph* pRootBehavior = arContext.m_rootBehavior;
    if (pRootBehavior == nullptr)
        pRootBehavior = arContext.m_character->m_behaviorGraph;

    bool bResult = false;
    if (pRootBehavior != nullptr)
    {
        bool bShouldInspect = arConfig.bInitiallyInactive;
        if (!bShouldInspect)
        {
            if (pRootBehavior == &arNode ? (bool)pRootBehavior->m_isActive : pRootBehavior->isActive(&arNode))
                bShouldInspect = true;
        }
        if (bShouldInspect)
        {
            BShkbUtils::RecursionParameters params;
            params.fBlendWeight = 1.0f;
            params.fMotionWeight = 1.0f;
            params.usUserData = 0;
            params.bUseNodeMap = true;
            params.InactiveAndDepth = arConfig.bInitiallyInactive != 0;
            BSTScrapSet nodeMap;
            bResult = GraphInspectionHelper(arContext, arConfig, arInspect, arNode, &params, &nodeMap);
        }
    }
    return bResult;
}
