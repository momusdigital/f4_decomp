// Functions of Havok/behavior/behavior/modifier/hkbModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbEvent.h"
#include "types/hkbNodeInfo.h"

// @f4 0x1418e0c40  Havok/behavior/behavior/modifier/hkbModifierUtils.cpp:120
namespace ns_hkbModifierUtils_handleEvent {

class hkbNode;
class hkbBehaviorGraph
{
public:
    char pad[0x1ae];
    bool m_flag;
};

class hkbCharacter
{
public:
    char pad[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
};

class hkbEventPayload;
class hkbEventBase
{
public:
    hkbEventBase() {}
    hkbEventBase(const hkbEventBase& o) : m_id(o.m_id), m_payload(o.m_payload) {}
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEvent : public hkbEventBase
{
public:
    hkbEvent() {}
    hkbEvent(const hkbEvent& o) : hkbEventBase(o), m_sender(o.m_sender) {}
    hkbNode* m_sender;
};

class hkbNode
{
public:
    virtual ~hkbNode();
    virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void collectBindables();
    virtual void copyVariablesToMembers(); virtual void copyVariableToEnable(); virtual void activate(); virtual void update();
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
    virtual void deactivate(); virtual void getMaxNumChildren(); virtual void getChildren();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    char pad08[0x48];
};

class hkbModifier : public hkbNode
{
public:
    bool m_enable;
};

class hkbModifierUtils
{
public:
    static void handleEvent(const hkbContext& context, hkbModifier& modifier, hkbEvent e);
private:
    static void enableModifier(const hkbContext& context, hkbModifier& modifier);
    static bool disableModifier(const hkbContext& context, hkbModifier& modifier);
};

// src: PC_PDB_2019 0x1418e0c40
void hkbModifierUtils::handleEvent(const hkbContext& context, hkbModifier& modifier, hkbEvent e)
{
    hkStringPtr errorString;
    hkbBehaviorGraph* root = context.m_rootBehavior;
    if (!root)
        root = context.m_character->m_behaviorGraph;
    if (!root->m_flag || modifier.isValid(context.m_character, errorString))
    {
        if (modifier.m_enable)
        {
            enableModifier(context, modifier);
            modifier.handleEvent(context, e);
        }
        else
        {
            disableModifier(context, modifier);
        }
    }
}
}   // namespace ns_hkbModifierUtils_handleEvent

// @f4 0x1418e0d00  Havok/behavior/behavior/modifier/hkbModifierUtils.cpp:142
namespace ns_hkbModifierUtils_update {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_lt[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  void beginList(const char *label, const char *first) {
    struct ListCommand : TimerCommand {
      const char *m_first;
    };
    if (m_end < m_capacityMinus16) {
      ListCommand *command = reinterpret_cast<ListCommand *>(m_end);
      command->m_command = label;
      command->m_first = first;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

struct hkbSyncVariableSetup;
class hkbBehaviorGraph {
public:
  char m_graphState[430];
  bool m_checkNodeValidity;
};
class hkbCharacter {
public:
  char m_drivers[128];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};
class hkbBindableCollector;
class hkbModifier : public hkReferencedObject {
public:
  virtual void collectBindables(hkbBindableCollector &);
  virtual unsigned copyVariablesToMembers(hkbSyncVariableSetup &,
                                          hkbBehaviorGraph &, bool);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &, hkbBehaviorGraph &);
  virtual void activate(const hkbContext &);
  virtual void update(const hkbContext &, float);
  virtual void handleEvent(const hkbContext &, hkbEvent);
  virtual void deactivate(const hkbContext &);
  virtual int getMaxNumChildren(int);
  struct ChildrenInfo;
  virtual void getChildren(int, ChildrenInfo &);
  virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
  char m_nodeData[64];
  bool m_enable;
};
class hkbModifierUtils {
  static void enableModifier(const hkbContext &, hkbModifier &);
  static bool disableModifier(const hkbContext &, hkbModifier &);

public:
  static void update(const hkbContext &, hkbModifier &, float,
                     hkbSyncVariableSetup &);
};

// src: PC_PDB_2019 0x1418e0d00
void hkbModifierUtils::update(const hkbContext &context, hkbModifier &modifier,
                              float timestep,
                              hkbSyncVariableSetup &syncVariableSetup) {
  hkMonitorStream::getInstance().beginList("LthkbModifierUtils::update",
                                           "StcopyVariablesToMembers");
  unsigned bindings = modifier.copyVariablesToMembers(syncVariableSetup,
                                                      *context.root(), false);
  hkStringPtr errorString;
  if (!context.root()->m_checkNodeValidity ||
      modifier.isValid(context.m_character, errorString)) {
    if (modifier.m_enable) {
      hkMonitorStream::getInstance().timer("StactivateModifier");
      enableModifier(context, modifier);
      hkMonitorStream::getInstance().timer("Stmodifier.update");
      modifier.update(context, timestep);
    } else {
      hkMonitorStream::getInstance().timer("StdeactivateModifier");
      bindings = bindings && disableModifier(context, modifier);
    }
    if (bindings) {
      hkMonitorStream::getInstance().timer("StcopyVariablesToMembers OUTPUT");
      modifier.copyVariablesToMembers(syncVariableSetup, *context.root(), true);
    }
  }
  hkMonitorStream::getInstance().timer(str_lt);
}
}   // namespace ns_hkbModifierUtils_update
