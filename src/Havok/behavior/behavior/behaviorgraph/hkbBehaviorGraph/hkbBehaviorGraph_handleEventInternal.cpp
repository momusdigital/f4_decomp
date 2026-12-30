#include "hkbContext.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"
#include "types/hkbSymbolIdMap.h"

class hkbCharacterSetup;

extern const unsigned char hkbContextConstants_cEventTriggeredTransitionFlagC;
extern const unsigned char hkbContextConstants_cEventCausedStateMachineEchoFlagC;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
  hkbEvent(int id = -1, hkbEventPayload *payload = 0) : m_id(id), m_payload(payload), m_sender(0) {}
  hkbEvent(const hkbEvent &o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

struct __declspec(align(16)) hkbSyncVariableSetup {
  class hkbVariableValueSet *m_variableValues;
  hkbVariableValueSet *m_characterPropertyValues;
  const hkInt32 *m_variableIdMap, *m_characterPropertyIdMap;
  class hkbVariableInfo *m_variableInfos, *m_characterPropertyInfos;
  class hkbVariableBounds *m_variableBounds;
  int m_numVariableInfos, m_numCharacterPropertyInfos, m_numMinMaxVariableValues;
  bool m_hasEnableChanged;
  void setRootBehavior(hkbBehaviorGraph &rootBehavior);
  void setCharacterSetup(const hkbCharacterSetup &characterSetup);
  void setCurrentBehavior(hkbBehaviorGraph &currentBehavior);
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};


class hkbNode : public hkReferencedObject {
public:
  struct ChildrenInfo;
  virtual void collectBindables(class hkbBindableCollector &collector);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &sync, hkbBehaviorGraph &root, bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &sync, hkbBehaviorGraph &root);
  virtual void activate(const hkbContext& context);
  virtual void update(const hkbContext& context, hkReal timestep);
  virtual void handleEvent(const hkbContext &context, const hkbEvent e);
  virtual void deactivate(const hkbContext& context);
  virtual int getMaxNumChildren(int flags);
  virtual void getChildren(int flags, ChildrenInfo &children);
  virtual bool isValid(const hkbCharacter *character, hkStringPtr &errorString) const;
  char m_pad[0x43 - sizeof(hkReferencedObject)];
  enum { STATE_MACHINE = 8 };
  hkUint8 m_type;
  bool canHandleEvent(bool checkValidity, const hkbCharacter *character, hkStringPtr &error) const {
    return !checkValidity || isValid(character, error);
  }
};

struct hkbNodeInfo {
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<struct hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents, m_countParents;
  enum Flag { IGNORE_EVENTS = 1, IS_GENERATOR = 2 };
  hkFlags<Flag, hkInt8> m_flags;
  static bool bitSet(unsigned v, int bit) { return ((v >> bit) & 1) != 0; }
  bool isGenerator() const { return bitSet(m_flags.get(), 1); }
};

class hkbModifier : public hkbNode {};

class hkbModifierUtils {
public:
  static void handleEvent(const hkbContext &context, hkbModifier &modifier, const hkbEvent e);
};

class hkbBehaviorGraph {
public:
  char m_pad[0xe0];
  hkArray<hkbNodeInfo *> *m_activeNodes;
  class GlobalTransitionData;
  hkRefPtr<GlobalTransitionData> m_globalTransitionData;
  hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
  char m_pad3[0x1ac - 0xf8];
  hkBool m_updateActiveNodes;
  hkBool m_updateActiveNodesForEnable;
  hkBool m_checkNodeValidity;
private:
  void handleEventInternal(const hkbContext &context, const hkbEvent e);
  void processGlobalTransitions(const hkbContext &context, const hkbEvent e);
  void updateActiveNodes(const hkbContext &context, hkPointerMap<hkInt16, const hkbNodeInternalStateInfo *, hkContainerHeapAllocator> *nodeIdToInternalState);
  void updateSyncOnActiveNodes(const hkbContext &context);
};

// src: PC_PDB_2019 0x141740140
void hkbBehaviorGraph::handleEventInternal(const hkbContext &context, const hkbEvent e) {
  // The graph updates these two mutable fields through a const context.
  hkbContext& state = const_cast<hkbContext&>(context);
  const hkBool wasSet = state.m_eventTriggeredTransition;
  state.m_eventTriggeredTransition = false;
  const hkbEvent& event = e;
  const int numNodes = m_activeNodes->getSize();
  for (ptrdiff_t i = 0; i < numNodes; i++) {
    hkbNodeInfo *nodeInfo = m_activeNodes->begin()[i];
    if (nodeInfo && !nodeInfo->m_flags.anyIsSet(hkbNodeInfo::IGNORE_EVENTS)) {
      hkbNode *nodeClone = nodeInfo->m_nodeClone;
      hkbBehaviorGraph *behavior = nodeInfo->m_behavior;
      int eventId = event.m_id;
      const hkbSymbolIdMap* map = behavior->m_eventIdMap;
      if (map) eventId = map->getInternal(event.m_id);
      if (eventId != -1) {
        hkbEventPayload *payload = event.m_payload;
        state.m_behavior = behavior;
        hkbEvent internalEvent(eventId, payload);
        if (nodeInfo->isGenerator()) {
          hkStringPtr errorString;
          if (nodeClone->canHandleEvent(m_checkNodeValidity, context.m_character, errorString)) {
            nodeClone->handleEvent(context, internalEvent);
          }
        } else {
          hkbModifierUtils::handleEvent(context, static_cast<hkbModifier&>(*nodeClone), internalEvent);
        }
      }
    }
  }
  state.m_behavior = 0;
  // The graph tests and clears individual bits in the transition byte.
  if (!(reinterpret_cast<const char&>(context.m_eventTriggeredTransition) & hkbContextConstants_cEventTriggeredTransitionFlagC)) {
    processGlobalTransitions(context, e);
  }
  if (m_updateActiveNodes) {
    updateActiveNodes(context, 0);
    updateSyncOnActiveNodes(context);
  }
  hkUint8& flags = reinterpret_cast<hkUint8&>(state.m_eventTriggeredTransition);
  if (flags & hkbContextConstants_cEventCausedStateMachineEchoFlagC) {
    reinterpret_cast<hkUint8&>(state.m_eventTriggeredTransition) &= ~hkbContextConstants_cEventCausedStateMachineEchoFlagC;
    hkbSyncVariableSetup syncVariableSetup;
    syncVariableSetup.setRootBehavior(*this);
    syncVariableSetup.setCharacterSetup(*context.m_character->m_setup);
    hkbBehaviorGraph *currentBehavior = 0;
    const int numNodes2 = m_activeNodes->getSize();
    for (ptrdiff_t i = 0; i < numNodes2; i++) {
      hkbNodeInfo *nodeInfo = m_activeNodes->begin()[i];
      if (nodeInfo && nodeInfo->m_nodeClone) {
        hkbNode *nodeClone = nodeInfo->m_nodeClone;
        hkbBehaviorGraph *behavior = nodeInfo->m_behavior;
        state.m_behavior = behavior;
        if (nodeClone->m_type == hkbNode::STATE_MACHINE) {
          hkStringPtr errorString;
          if (nodeClone->canHandleEvent(m_checkNodeValidity, context.m_character, errorString)) {
            if (behavior != currentBehavior) {
              currentBehavior = behavior;
              syncVariableSetup.setCurrentBehavior(*behavior);
            }
            nodeClone->copyVariablesToMembers(syncVariableSetup, *this, false);
            hkbEvent nullEvent;
            nodeClone->handleEvent(context, nullEvent);
          }
        }
      }
    }
    state.m_behavior = 0;
    if (m_updateActiveNodes) {
      updateActiveNodes(context, 0);
      updateSyncOnActiveNodes(context);
    }
  }
  flags = wasSet || flags;
}
