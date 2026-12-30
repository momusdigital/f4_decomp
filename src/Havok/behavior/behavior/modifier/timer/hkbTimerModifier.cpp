// Functions of Havok/behavior/behavior/modifier/timer/hkbTimerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "types/hkbEventPayload.h"
#include "enums/hkbNodeType.h"

// @f4 0x141ef5fb0  Havok/behavior/behavior/modifier/timer/hkbTimerModifier.cpp:20
namespace ns_hkbTimerModifier_ctor {
struct hkbTimerModifier;

struct hkbTimerModifier
{
    void* __restrict m0;
    uint8_t pad8[0x48];
    unsigned char m50;
    uint8_t pad51[0x7];
    int m58;
    uint8_t pad5c[0x4];
    unsigned int m60;
    uint8_t pad64[0x4];
    void* m68;
    int32_t m_secondsElapsed;
};

extern unsigned char hkbTimerModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int) throw();
void* hkbTimerModifier_ctor(hkbTimerModifier* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_TIMER_MODIFIER);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = hkbTimerModifier_vftable;
    (&apArg1->m58)[0] = 0;
    apArg1->m68 = 0;
    (&apArg1->m60)[0] = 0xffffffff;
    apArg1->m_secondsElapsed = 0;
    return apArg1;
}
}   // namespace ns_hkbTimerModifier_ctor

// @f4 0x141ef60e0  Havok/behavior/behavior/modifier/timer/hkbTimerModifier.cpp:43
namespace ns_hkbTimerModifier_activate {
struct hkbTimerModifier;

struct hkbTimerModifier
{
    uint8_t pad0[0x70];
    int m70; // +0x70
};


void hkbTimerModifier_activate(hkbTimerModifier* apArg1)
{
    apArg1->m70 = 0;
}
}   // namespace ns_hkbTimerModifier_activate

// @f4 0x141ef60f0  Havok/behavior/behavior/modifier/timer/hkbTimerModifier.cpp:53
namespace ns_hkbTimerModifier_update {
class hkbNode {
public:
  virtual ~hkbNode();
  char m_nodeState[0x48];
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
  virtual int getExternalId(int) const;
};
class hkbBehaviorGraph {
public:
  char m_graphData[240];
  hkbSymbolIdMap *m_eventIdMap;
  char m_runtimeData[183];
  hkBool m_stateOrTransitionChanged;
  hkbNode *getNodeTemplate(const hkbNode *) const;
};
class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
};
class hkbEventProperty {
public:
  int m_id;
  hkbEventPayload *m_payload;
};
class hkbEventQueue {
public:
  void enqueue(const hkbEvent &);
};
extern void hkQueue_hkbEvent_enqueue(void *, const hkbEvent &);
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
  hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};
class hkbTimerModifier : public hkbNode {
public:
  hkBool m_enable;
  char pad[7];
  float m_alarmTimeSeconds;
  hkbEventProperty m_alarmEvent;
  float m_secondsElapsed;
  virtual void update(const hkbContext &, float);
};

// src: PC_PDB_2019 0x141ef60f0
void hkbTimerModifier::update(const hkbContext &context, float timestep)
{
  const float newElapsed = m_secondsElapsed + timestep;
  if (m_alarmTimeSeconds >= m_secondsElapsed && !(m_alarmTimeSeconds >= newElapsed) && m_alarmEvent.m_id != -1) {
    hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
    hkbBehaviorGraph *root = context.root();
    hkbEventQueue *queue = context.events();
    hkbNode *sender = root->getNodeTemplate(this);
    hkbEvent event = {m_alarmEvent.m_id, m_alarmEvent.m_payload, sender};
    if (map)
      event.m_id = map->getExternalId(m_alarmEvent.m_id);
    hkQueue_hkbEvent_enqueue(queue, event);
  }
  m_secondsElapsed = newElapsed;
}
}   // namespace ns_hkbTimerModifier_update

// @f4 0x141ef61e0  Havok/behavior/behavior/modifier/timer/hkbTimerModifier.cpp:48
namespace ns_hkbTimerModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbTimerModifier_ctor_2(uint64_t, uint64_t);

void hkbTimerModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x78));
  if (value1 == 0) {
    return;
  }
  hkbTimerModifier_ctor_2((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbTimerModifier_cloneNode

// @f4 0x141ef6230  Havok/behavior/behavior/modifier/timer/hkbTimerModifier.cpp:34
class hkbNode {
public:
  virtual ~hkbNode();
  char pad[0x3b];
  char m_flagByte; // 0x43
  char pad2[0xc];
  hkbNode(hkFinishLoadedObjectFlag f);
};
class hkbModifier : public hkbNode {
public:
  virtual ~hkbModifier();
  char m_enable; // 0x50
  hkbModifier(hkFinishLoadedObjectFlag f) : hkbNode(f) { }
};
class hkbTimerModifier : public hkbModifier {
public:
  virtual ~hkbTimerModifier();
  hkbTimerModifier(hkFinishLoadedObjectFlag f);
};
hkbTimerModifier::hkbTimerModifier(hkFinishLoadedObjectFlag f)
  : hkbModifier(f)
{
  if (f.m_finishing) m_flagByte = 0x59;
}

// @f4 0x141ef62c0  Havok/behavior/behavior/modifier/timer/hkbTimerModifier.h:22
namespace ns_hkbTimerModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbTimerModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbTimerModifier_operator_new

// @f4 0x141ef62f0  Havok/behavior/behavior/modifier/timer/hkbTimerModifier.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbTimerModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef6340
namespace ns_hkbTimerModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



class hkbEventPayload
{
public:
	virtual void v0();
	virtual void v1();
	virtual void getClassType();
	virtual void Destroy();

	uint16_t count;               // 0x08
	uint16_t extra;               // 0x0A

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = *(long*)&count;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange((long*)&count, desired, old) != old);
			if ((desired & 0xffff) == 0)
				Destroy();
		}
	}
};


class hkbTimerModifier : public hkReferencedObject
{
public:
	void* hkbTimerModifier_scalar_deleting_dtor(uint32_t flags);

	char pad10[0x58];
	hkbEventPayload* shared;       // 0x68
	char pad70[8];
};

void hkbNode_dtor(hkbTimerModifier* self) throw();

void* hkbTimerModifier::hkbTimerModifier_scalar_deleting_dtor(uint32_t flags)
{
	hkbEventPayload* s = shared;
	if (s)
		s->Release();
	shared = 0;
	hkbNode_dtor(this);
	if (flags & 1)
		operator delete(this, sizeof(*this));
	return this;
}
}   // namespace ns_hkbTimerModifier_scalar_deleting_dtor
