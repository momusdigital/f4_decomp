#include "f4_common.h"
#include "hkPlanarPrelude.h"

class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbNode;
class hkbVariableBindingSet;
struct hkbSyncVariableSetup;

// src: reasoned names for the child template, active clone, and activation flags.
struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    bool m_reset;
};

// src: reasoned layout for the active child list and its owning node's runtime information.
struct hkbNodeInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeTemplate;
    hkbBehaviorGraph* m_behavior;
    hkReferencedObject* m_internalState;
    hkUint64 m_activationState;
    hkArray<hkbNodeChildInfo> m_activeChildren;
};

// src: PC_PDB_2019
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior);

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
};

enum hkbNodeType : int;

// src: PC_PDB_2019
class hkbNode : public hkbBindable
{
public:
    // src: reasoned name for the output array in getChildren.
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>* m_children;
    };

    enum GetChildrenFlags
    {
        GET_ACTIVE_CHILDREN = 1
    };

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void deactivate(const hkbContext& context);
    virtual void handleEvent(const hkbContext& context, hkbEvent event);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);

    enum CloneState : int;

    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    hkbNodeInfo* m_nodeInfo;
};

// src: PC_PDB_2019
template <typename T>
class hkLocalArray : public hkArrayBase<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity)
        : m_localCapacity(capacity)
    {
        m_localMemory = this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline void append(const T* children, int count)
    {
        this->_append(hkContainerHeapAllocator().get(this), children, count);
    }

    __forceinline void release()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_localCapacity);
        this->_clearAndDeallocate(hkContainerHeapAllocator().get(this));
    }

private:
    T* m_localMemory;
    int m_localCapacity;
};

template <>
void hkArrayBase<hkbNodeChildInfo>::_append(hkMemoryAllocator& allocator, const hkbNodeChildInfo* children, int count);

// src: PC_PDB_2019
class hkbBehaviorGraph
{
private:
    hkbNode* addNodeReference(const hkbContext& context, hkbNode* node, bool reset);
    void removeNodeReference(const hkbContext& context, hkbNode* node);
    void requestUpdateActiveNodesInternal(const hkbContext& context, hkbNode* nodeClone, bool reset);
};

// src: PC_PDB_2019 0x141743060
void hkbBehaviorGraph::requestUpdateActiveNodesInternal(const hkbContext& context, hkbNode* nodeClone, bool reset)
{
    hkArray<hkbNodeChildInfo>& activeChildren = nodeClone->m_nodeInfo->m_activeChildren;
    const int numOldChildren = activeChildren.getSize();
    hkLocalArray<hkbNodeChildInfo> oldActiveChildren(numOldChildren);
    oldActiveChildren.append(activeChildren.begin(), numOldChildren);

    activeChildren.clear();
    hkbNode::ChildrenInfo childrenInfo = { &activeChildren };
    nodeClone->getChildren(hkbNode::GET_ACTIVE_CHILDREN, childrenInfo);

    const int numChildren = activeChildren.getSize();
    for (int i = 0; i < numChildren; ++i) {
        hkbNodeChildInfo& child = activeChildren[i];
        child.m_nodeClone = addNodeReference(context, child.m_node, reset || child.m_reset);
    }

    hkLong remainingOldChildren = numOldChildren;
    if (numOldChildren > 0) {
        int i = 0;
        do {
            removeNodeReference(context, oldActiveChildren[i].m_nodeClone);
            ++i;
        } while (--remainingOldChildren != 0);
    }
    // Q14: Release the temporary explicitly after the graph references are updated.
    oldActiveChildren.release();
}
