// Functions of bsanimation/BShkbGraphInspection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbContext.h"

// @f4 0x14172b3e0  bsanimation/BShkbGraphInspection.cpp:119
// src: PC_PDB_2019 0x14172b3e0

enum hkbNodeType { HKB_NODE_TYPE_DUMMY };

class hkbNodeChildInfo
{
public:
    class hkbNode* m_node;
    void* m_pad[2];
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>* m_children;
    };

    virtual ~hkbNode();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual int getMaxNumChildren(int flags);                       // 0x58
    virtual void getChildren(int flags, ChildrenInfo& childInfo);   // 0x60

    char m_pad[0x48];
};

class hkbNodeWithGenerator : public hkbNode
{
public:
    char m_pad2[0x40];
    hkbNode* m_generator;   // 0x90
};

class hkbNodeWithRoot : public hkbNode
{
public:
    char m_pad2[0x70];
    hkbNode* m_root;        // 0xc0
};

class hkbNodeWithList : public hkbNode
{
public:
    char m_pad2[0x38];
    hkbNode** m_items;      // 0x88
    int m_numItems;         // 0x90
    char m_pad3[4];
    short m_selected;       // 0x98
};

namespace BShkbUtils {
    void CopyVariablesToMembersToNode(hkbNode& arNode, hkbContext const& arContext);
}
extern "C" hkbNode* FindClipInStateMachine(hkbNode& arNode, const hkbContext& arContext, bool abInitiallyInactive, int a);

// src: Havok 2014.1 hkLocalArray.h (Source/Common/Base/Container/LocalArray), lines 21-64
// Note: __forceinline only where the Havok 2014 SDK declares HK_FORCE_INLINE: hkLocalArray(int) hkLocalArray.h:33, wasReallocated hkLocalArray.h:47, ~hkLocalArray hkLocalArray.h:53 (HK_FORCE_INLINE = __forceinline, hkBaseDefs.h:464).
template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline bool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T, hkContainerHeapAllocator>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};

hkbNode* GraphInspectionInactiveHelper(const hkbContext& arContext, hkbNode& arNode, const hkbNodeType& arNodeType, bool abInitiallyInactive)
{
    hkbNode* result = 0;
    int type = arNodeType;
    if (type == 1) {
        result = static_cast<hkbNodeWithRoot&>(arNode).m_root;
    } else if (type == 6) {
        result = static_cast<hkbNodeWithGenerator&>(arNode).m_generator;
    } else if (type == 8) {
        result = FindClipInStateMachine(arNode, arContext, abInitiallyInactive, -1);
    } else if (type == 5) {
        if (!abInitiallyInactive) BShkbUtils::CopyVariablesToMembersToNode(arNode, arContext);
        hkbNodeWithList& l = static_cast<hkbNodeWithList&>(arNode);
        int idx = l.m_selected;
        int last = l.m_numItems - 1;
        if (idx > last) idx = last; else if (idx < 0) idx = 0;
        result = l.m_items[idx];
    } else if (type == 2) {
        result = static_cast<hkbNodeWithGenerator&>(arNode).m_generator;
        if (!abInitiallyInactive && result) BShkbUtils::CopyVariablesToMembersToNode(*result, arContext);
    } else if (type == 0x10) {
        result = static_cast<hkbNodeWithGenerator&>(arNode).m_generator;
    } else if (type == 0x12) {
        result = static_cast<hkbNodeWithGenerator&>(arNode).m_generator;
    } else if (type == 0x14) {
        result = static_cast<hkbNodeWithGenerator&>(arNode).m_generator;
    } else if (type == 0x16) {
        result = static_cast<hkbNodeWithGenerator&>(arNode).m_generator;
    } else if (arNode.getMaxNumChildren(0) == 1) {
        hkLocalArray<hkbNodeChildInfo> childInfos(1);
        hkbNode::ChildrenInfo childInfo;
        childInfo.m_children = &childInfos;
        arNode.getChildren(0, childInfo);
        if (childInfo.m_children->getSize() > 0) result = (*childInfo.m_children)[0].m_node;
    }
    return result;
}
