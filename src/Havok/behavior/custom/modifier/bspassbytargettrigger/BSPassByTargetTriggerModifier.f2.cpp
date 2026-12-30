// Functions of Havok/behavior/custom/modifier/bspassbytargettrigger/BSPassByTargetTriggerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbGeneratorOutput.h"

// @f4 0x141f71770  Havok/behavior/custom/modifier/bspassbytargettrigger/BSPassByTargetTriggerModifier.cpp:80
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) {
    TimerCommand *entry = m_end;
    if (entry < m_capacityMinus16) {
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};

class hkbNode;
class hkbEventPayload : public hkReferencedObject {};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
struct hkbEvent {
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventQueue {};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
};
class hkbCharacter {
public:
  char m_characterData[128];
  hkbBehaviorGraph *m_behaviorGraph;
  char m_runtimeData[48];
  hkbEventQueue *m_eventQueue;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior, *m_behavior;
  void *m_nodeToIndexMap;
  hkbEventQueue *m_eventQueue;
  __forceinline hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};

extern void hkQueue_hkbEvent_enqueue(void *self, const hkbEvent &element) throw();
class hkbNode { char m_nodeState[0x50]; };
class hkbModifier : public hkbNode { char m_modifierState[0x10]; };
struct hkbEventProperty {
    int m_id;
    hkbEventPayload *m_payload;
};
class BSIPassByTargetTriggerModifierSingleton {
public:
    virtual ~BSIPassByTargetTriggerModifierSingleton();
    virtual bool isActive(const hkbContext &);
    virtual void getActorPosition(const hkbContext &, hkVector4f &, const hkVector4f &);
    virtual void getMovementDirection(const hkbContext &, hkVector4f &);
};
extern BSIPassByTargetTriggerModifierSingleton *BSIPassByTargetTriggerModifierSingleton_pInstanceS;

class BSPassByTargetTriggerModifier : public hkbModifier {
    hkVector4f m_targetPosition;
    float m_radius;
    hkVector4f m_movementDirection;
    hkbEventProperty m_triggerEvent;
    bool m_targetPassed;
public:
    void modify(const hkbContext &context, hkbGeneratorOutput &inOut);
};

// src: PC_PDB_2019 0x141f71770
void BSPassByTargetTriggerModifier::modify(const hkbContext &context, hkbGeneratorOutput &inOut) {
    hkMonitorStream::getInstance().timer("TtBSPassByTargetTriggerModifier");
    if (BSIPassByTargetTriggerModifierSingleton_pInstanceS && BSIPassByTargetTriggerModifierSingleton_pInstanceS->isActive(context)) {
        hkVector4f actorPosition;
        if (BSIPassByTargetTriggerModifierSingleton_pInstanceS)
            BSIPassByTargetTriggerModifierSingleton_pInstanceS->getActorPosition(context, actorPosition, m_targetPosition);
        hkVector4f toTarget;
        toTarget.setSub(m_targetPosition, actorPosition);
        if (toTarget.normalizeWithLength<3>().getReal() < m_radius) {
            if (BSIPassByTargetTriggerModifierSingleton_pInstanceS)
                BSIPassByTargetTriggerModifierSingleton_pInstanceS->getMovementDirection(context, m_movementDirection);
            m_movementDirection.normalize<3>();
            hkBool passed = m_movementDirection.dot<3>(toTarget).getReal() < 0.0f;
            if (passed && !m_targetPassed && m_triggerEvent.m_id != -1) {
                hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
                hkbEventQueue *queue = context.events();
                hkbEvent event = {m_triggerEvent.m_id, m_triggerEvent.m_payload, this};
                if (map)
                    event.m_id = map->getExternalId(event.m_id);
                hkQueue_hkbEvent_enqueue(queue, event);
            }
            m_targetPassed = passed;
        } else {
            m_targetPassed = false;
        }
    } else {
        m_targetPassed = false;
    }
    hkMonitorStream::getInstance().timer(str_Et);
}
