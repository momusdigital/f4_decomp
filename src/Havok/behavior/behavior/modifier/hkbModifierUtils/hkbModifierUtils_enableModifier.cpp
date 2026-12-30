#include "hkPlanarPrelude.h"
#include "havok_base.h"

class hkbNode;
class hkbBehaviorGraph {
public:
    hkbNode *getNodeTemplate(const hkbNode *nodeClone) const;
};
class hkbCharacter {
public:
    char m_pad[0x80];
    hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
    hkbCharacter *m_character;
    hkbBehaviorGraph *m_rootBehavior;
    hkbBehaviorGraph *m_behavior;
    hkbBehaviorGraph *getRootBehavior() const {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
    }
};

struct hkbNodeChildInfo {
    hkbNode *m_node;
    hkbNode *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
    __forceinline void *operator new(hk_size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    hkbNodeInfo(hkbNode *nodeClone) {
        m_nodeTemplate = 0;
        m_nodeClone = nodeClone;
        m_behavior = 0;
        m_rootwardmostParentClone = 0;
        m_parentClone = 0;
        m_index = -1;
        m_numParents = 0;
        m_countParents = 0;
        m_flags = FLAG_NONE;
    }
    hkbNode *m_nodeTemplate;
    hkbNode *m_nodeClone;
    hkbBehaviorGraph *m_behavior;
    hkbNode *m_rootwardmostParentClone;
    hkbNode *m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    hkInt16 m_index;
    hkUint8 m_numParents;
    hkUint8 m_countParents;
    enum Flags { FLAG_NONE = 0, FLAG_IS_MODIFIER_ENABLED = 1 << 6 };
    hkFlags<Flags, hkInt8> m_flags;
    bool isModifierEnabled() const { return m_flags.anyIsSet(FLAG_IS_MODIFIER_ENABLED); }
    void setIsModifierEnabled() { m_flags.orWith(FLAG_IS_MODIFIER_ENABLED); }
};

class hkbBindable : public hkReferencedObject {
    class hkbVariableBindingSet *m_variableBindingSet;
    hkArray<hkbBindable *> m_cachedBindables;
    hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
public:
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo *m_nodeInfo;
};
class hkbModifier : public hkbNode {
public:
    hkBool m_enable, m_padModifier[3];
};

class hkbModifierUtils {
public:
    static void enableModifier(const hkbContext &context, hkbModifier &modifier);
};

// src: PC_PDB_2019 0x1418e0f60
void hkbModifierUtils::enableModifier(const hkbContext &context, hkbModifier &modifier) {
    if (modifier.m_nodeInfo == 0) {
        modifier.m_nodeInfo = new hkbNodeInfo(&modifier);
    }
    hkbNodeInfo *nodeInfo = modifier.m_nodeInfo;
    nodeInfo->m_behavior = context.m_behavior;
    nodeInfo->m_nodeTemplate = context.getRootBehavior()->getNodeTemplate(&modifier);
    if (!nodeInfo->isModifierEnabled()) {
        nodeInfo->setIsModifierEnabled();
    }
}
