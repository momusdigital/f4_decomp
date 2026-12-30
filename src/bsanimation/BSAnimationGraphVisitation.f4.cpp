// Functions of bsanimation/BSAnimationGraphVisitation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a5780  bsanimation/BSAnimationGraphVisitation.cpp:21
// src: Havok 2014.1.0 SDK Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : nullptr;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
            hkArray<T>::clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbContext;
class hkbEvent;
class hkbNode;
class hkbVariableBindingSet;
struct hkbSyncVariableSetup;

// src: Havok 2013 Project Anarchy Behavior/Behavior/Node/hkbNodeInfo.h
struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
};

// src: Havok 2013 Project Anarchy Behavior/Behavior/Node/hkbBindable.h
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup,
                                          hkbBehaviorGraph& rootBehavior, bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup,
                                      hkbBehaviorGraph& rootBehavior);

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// src: Havok 2013 Project Anarchy Behavior/Behavior/Node/hkbNode.h and hkbNode.inl
class hkbNode : public hkbBindable
{
public:
    typedef int GetChildrenFlags;

    struct ChildrenInfo
    {
        __forceinline ChildrenInfo(hkArray<hkbNodeChildInfo>& childInfos)
            : m_childInfos(childInfos)
        {
        }

        hkArray<hkbNodeChildInfo>& m_childInfos;
    };

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, hkReal timestep);
    virtual void handleEvent(const hkbContext& context, const hkbEvent event);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(GetChildrenFlags flags);
    virtual void getChildren(GetChildrenFlags flags, ChildrenInfo& childrenInfo);
};

// src: PC_PDB_2019 0x14173d880
class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
};

class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;

// src: PC_PDB_2019 hkbCharacter layout
class hkbCharacter : public hkReferencedObject
{
public:
    // src: Havok 2013 Project Anarchy Behavior/Behavior/Character/hkbCharacter.inl
    hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph; }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

// src: PC_PDB_2019 0x1416a5780
namespace BSAnimGraphVisit
{
    enum BSVisitControl
    {
        Continue,
        Stop
    };

    class BShkbVisitor
    {
    public:
        virtual ~BShkbVisitor();
        virtual BSVisitControl TraverseAnimationGraphNodes(hkbNode* apNode);
        virtual BSVisitControl Visit(hkbNode* apNode) = 0;

        // src: PC_PDB_2019 0x141643150 (BSAnimation/BSAnimationGraphVisitation.h:49)
        // Q14: The inlined accessor preserves the original field-load scheduling.
        int QChildFlags() const { return ChildFlags; }

    private:
        hkbCharacter* pCharacter;
        hkbNode::GetChildrenFlags ChildFlags;
    };

    BSVisitControl BShkbVisitor::TraverseAnimationGraphNodes(hkbNode* apNode)
    {
        BSVisitControl control = Continue;
        const hkbBehaviorGraph* rootBehavior = pCharacter ? pCharacter->getBehavior() : nullptr;

        if (apNode && rootBehavior)
        {
            control = Visit(apNode);
            const int maxChildren = apNode->getMaxNumChildren(QChildFlags());
            hkLocalArray<hkbNodeChildInfo> childInfoA(maxChildren);
            hkbNode::ChildrenInfo childrenInfo(childInfoA);
            apNode->getChildren(QChildFlags(), childrenInfo);

            for (int i = 0; i < childrenInfo.m_childInfos.getSize() && control != Stop; ++i)
            {
                hkbNode* clone = rootBehavior->getNodeClone(childrenInfo.m_childInfos[i].m_node);
                if (!clone)
                    clone = childrenInfo.m_childInfos[i].m_node;
                control = TraverseAnimationGraphNodes(clone);
            }
        }
        return control;
    }
}
