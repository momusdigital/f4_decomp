// Functions of Havok/behavior/behavior/utils/hkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141881fa0  Havok/behavior/behavior/utils/hkbUtils.cpp:25
namespace ns_hkbUtils_computeAllNodeValidities {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;




template <typename T>
inline void hkConstructWithCopy(T* p, int n, const T& t)
{
    for (int i = 0; i < n; ++i) {
        new (p + i) T(t);
    }
}

template <typename T>
inline void hkConstructWithCopy(T** p, int n, T* const& t)
{
    for (int i = 0; i < n; ++i) {
        p[i] = t;
    }
}



class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;

class hkbNode {
public:
    virtual void virtual00();
    virtual void virtual01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
};

class hkbBehaviorGraph {
public:
    char pad0[0xc0];
    hkbNode* m_rootGenerator;
};

class hkbCharacter {
public:
    char pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext {
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface, hkbAttachmentManager* attachmentManager);
    ~hkbContext();

    char pad0[0x60];
};

class hkbUtils {
public:
    struct NodeBehaviorPair {
        hkbNode* m_node;
        const hkbBehaviorGraph* m_behavior;
    };

    static void collectNodesLeafFirst(hkbNode* node, const hkbBehaviorGraph* behavior, int depth,
                                      hkArray<NodeBehaviorPair, hkContainerTempAllocator>& nodesOut);
    static int computeAllNodeValidities(hkbCharacter* character, hkArray<hkbNode*>& validNodesOut,
                                        hkArray<hkbNode*>& invalidNodesOut, hkArray<hkStringPtr>& errorStringsOut);
};

// src: PC_PDB_2019 0x141881fa0
int hkbUtils::computeAllNodeValidities(hkbCharacter* character, hkArray<hkbNode*>& validNodes,
                                       hkArray<hkbNode*>& invalidNodes, hkArray<hkStringPtr>& errorStrings)
{
    hkArray<NodeBehaviorPair, hkContainerTempAllocator> nodeInfos;
    collectNodesLeafFirst(character->m_behaviorGraph->m_rootGenerator, character->m_behaviorGraph, 0, nodeInfos);

    int numInvalid = 0;
    hkbContext context(character, 0, 0);
    const int numNodes = nodeInfos.getSize();
    for (int i = 0; i < numNodes; i++) {
        hkStringPtr errorString;
        if (!nodeInfos[i].m_node->isValid(character, errorString)) {
            invalidNodes.pushBack(nodeInfos[i].m_node);
            errorStrings.pushBack(errorString);
            numInvalid++;
        } else {
            validNodes.pushBack(nodeInfos[i].m_node);
        }
    }
    return numInvalid;
}
}   // namespace ns_hkbUtils_computeAllNodeValidities

// @f4 0x141882320  Havok/behavior/behavior/utils/hkbUtils.cpp:218
#pragma push_macro("s_alloc")
namespace ns_hkbUtils_collectNodesByClass {
#define s_alloc hkContainerTempAllocator_s_alloc

class hkClass {
public:
  hkBool isSuperClass(const hkClass &k) const throw();
};
class hkbBehaviorGraph;
class hkbNode;

struct hkVtableClassRegistry {
  virtual void slot0();
  virtual void slot1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void registerVtable();
  virtual void getClassFromVtable();
  virtual const hkClass *getClassFromVirtualInstance(const void *obj) const;
};
struct hkBuiltinTypeRegistry {
  virtual void slot0();
  virtual void slot1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void getTypeInfoRegistry();
  virtual void getClassNameRegistry();
  virtual hkVtableClassRegistry *getVtableClassRegistry();
};
extern hkBuiltinTypeRegistry *hkSingleton_hkBuiltinTypeRegistry_s_instance;

extern void hkbUtils_collectNodesLeafFirst(hkbNode *rootNode, const hkbBehaviorGraph *behavior, int flags, void *nodeInfo) throw();

struct NodeBehaviorPair {
  hkbNode *m_nodeTemplate;
  hkbBehaviorGraph *m_behavior;
};

class hkbNode {
public:
  virtual void slot0();
};
struct hkbNodeInfo {
  hkbNode *m_nodeTemplate;
};

class hkbBehaviorGraph {
public:
  char m_pad[0xc0];
  hkbNode *m_rootGenerator;
  char m_pad2[0x18];
  hkArray<hkbNodeInfo *> *m_templates;
};

static __forceinline hkVtableClassRegistry *vtableRegistry() throw() {
  return hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry();
}
static __forceinline const hkClass *getClass(hkVtableClassRegistry *r, hkbNode *n) throw() {
  return r->getClassFromVirtualInstance(n);
}
static __forceinline const hkClass *classOf(hkbNode *n) throw() {
  return getClass(vtableRegistry(), n);
}

// src: PC_PDB_2019 0x141882320
void hkbUtils_collectNodesByClass(const hkClass &klass, hkbNode *rootNode, const hkbBehaviorGraph *rootBehavior, int flags,
                   hkArray<hkbNode *, hkContainerTempAllocator> &nodeTemplates)
{
  if ((flags & 1) && rootBehavior && (!rootNode || rootNode == rootBehavior->m_rootGenerator)) {
    hkArray<hkbNodeInfo *> *all = rootBehavior->m_templates;
    const int numNodes = all->getSize();
    for (int i = 0; i < numNodes; i++) {
      hkbNode *n = (*all)[i]->m_nodeTemplate;
      if (klass.isSuperClass(*classOf(n))) {
        nodeTemplates.pushBack(n);
      }
    }
  } else {
    hkArray<NodeBehaviorPair, hkContainerTempAllocator> nodeInfo;
    hkbUtils_collectNodesLeafFirst(rootNode, rootBehavior, flags, &nodeInfo);
    const int numInfo = nodeInfo.getSize();
    for (int i = 0; i < numInfo; i++) {
      if (klass.isSuperClass(*hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry()->getClassFromVirtualInstance(nodeInfo[i].m_nodeTemplate))) {
        nodeTemplates.pushBack(nodeInfo[i].m_nodeTemplate);
      }
    }
  }
}
}   // namespace ns_hkbUtils_collectNodesByClass
#pragma pop_macro("s_alloc")

// @f4 0x141882ca0  Havok/behavior/behavior/utils/hkbUtils.cpp:715
namespace ns_hkbUtils_removeDuplicateEvents {
class hkbEventPayload;
class hkbNode;

class hkbEventBase {
public:
  __forceinline hkbEventBase() : m_id(-1), m_payload(0) {}
  __forceinline hkbEventBase(const hkbEventBase &e) : m_id(e.m_id), m_payload(e.m_payload) {}
  int m_id;
  hkbEventPayload *m_payload;
};

class hkbEvent : public hkbEventBase {
public:
  __forceinline hkbEvent() : m_sender(0) {}
  __forceinline hkbEvent(const hkbEvent &e) : hkbEventBase(e), m_sender(e.m_sender) {}
  hkbNode *m_sender;
};

template <class T>
class hkQueue {
public:
  void hkQueue_hkbEvent_setCapacity(int n);
  __forceinline void setCapacity(int n) { hkQueue_hkbEvent_setCapacity(n); }
  __forceinline void increaseCapacity() {
    if (m_capacity == 0)
      setCapacity(8);
    else
      setCapacity(m_capacity * 2);
  }
  __forceinline void enqueue(const T &element) {
    if (m_elementsInUse >= m_capacity)
      increaseCapacity();
    if (m_tail == m_capacity)
      m_tail = 0;
    m_data[m_tail++] = element;
    m_elementsInUse++;
  }
  __forceinline void dequeue(T &data) {
    data = m_data[m_head];
    if (++m_head == m_capacity)
      m_head = 0;
    m_elementsInUse--;
  }
  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

class hkbEventQueue {
public:
  __forceinline const hkbEvent dequeue() {
    hkbEvent e;
    m_queue.dequeue(e);
    return e;
  }
  __forceinline void enqueueWithExternalId(hkbEvent event) { m_queue.enqueue(event); }
  hkQueue<hkbEvent> m_queue;
};

template <class K, class V>
class hkLocalPointerMap : public hkPointerMap<K, V> {
  char *m_data;
  int m_numData;

public:
  __forceinline hkLocalPointerMap(int count)
      : hkPointerMap<K, V>(hkPointerMap<K, V>::UNINITIALIZED) {
    m_numData = this->m_map.getSizeInBytesFor(count);
    m_data = hkAllocateStack<char>(m_numData);
    this->m_map.init(m_data, m_numData);
  }
  __forceinline ~hkLocalPointerMap() {
    this->m_map.clearAndDeallocate(hkContainerHeapAllocator().get(this));
    hkDeallocateStack(m_data, m_numData);
  }
};

class hkbUtils {
public:
  static void removeDuplicateEvents(hkbEventQueue &queue);
};

// src: PC_PDB_2019 0x141882ca0
void hkbUtils::removeDuplicateEvents(hkbEventQueue &queue) {
  int numEvents = queue.m_queue.m_elementsInUse;
  hkLocalPointerMap<int, hkbEventPayload *> idToPayloadMap(numEvents);
  hkbEvent *withPayload = hkAllocateStack<hkbEvent>(numEvents);
  int numWithPayload = 0;
  for (int i = 0; i < numEvents; i++) {
    hkbEvent event = queue.dequeue();
    hkbEventPayload *payload = event.m_payload;
    hkPointerMap<int, hkbEventPayload *>::Iterator it = idToPayloadMap.findKey(event.m_id);
    if (idToPayloadMap.isValid(it)) {
      if (idToPayloadMap.getValue(it) == payload)
        continue;
      if (payload == 0) {
        idToPayloadMap.insert(event.m_id, payload);
      } else {
        bool dup = false;
        for (int j = 0; j < numWithPayload; j++) {
          if (withPayload[j].m_id == event.m_id && withPayload[j].m_payload == payload) {
            dup = true;
            break;
          }
        }
        if (dup)
          continue;
      }
    } else {
      idToPayloadMap.insert(event.m_id, payload);
    }
    queue.enqueueWithExternalId(event);
    if (payload != 0)
      withPayload[numWithPayload++] = event;
  }
  hkDeallocateStack(withPayload, numEvents);
}
}   // namespace ns_hkbUtils_removeDuplicateEvents

// @f4 0x141883230  Havok/behavior/behavior/utils/hkbUtils.cpp:274
namespace ns_hkbUtils_collectNodesLeafFirstInternal {
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	__forceinline hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}
	__forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
	__forceinline ~hkLocalArray()
	{
		if (!wasReallocated())
		{
			this->clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

class hkbNode;
class hkbBehaviorGraph;

struct hkbNodeChildInfo
{
	hkbNode* m_node;
	hkbNode* m_childPtr;
	void* m_pad;
};

class hkbNode
{
public:
	enum GetChildrenFlagBits { FLAG_NONE = 0 };
	struct ChildrenInfo
	{
		__forceinline ChildrenInfo(hkArray<hkbNodeChildInfo>& childInfos) : m_childInfos(childInfos) {}
		hkArray<hkbNodeChildInfo>& m_childInfos;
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
	virtual int getMaxNumChildren(GetChildrenFlagBits flags);
	virtual void getChildren(GetChildrenFlagBits flags, ChildrenInfo& childrenInfo);

	char m_pad8[0x43 - 8];
	unsigned char m_type;
};

class hkbBehaviorGraph : public hkbNode
{
};

class hkbUtils
{
public:
	struct NodeBehaviorPair
	{
		__forceinline NodeBehaviorPair(hkbNode* node, const hkbBehaviorGraph* behavior) : m_node(node), m_behavior(behavior) {}
		hkbNode* m_node;
		const hkbBehaviorGraph* m_behavior;
	};
private:
	static void collectNodesLeafFirstInternal(hkbNode* rootNodeTemplate, hkbBehaviorGraph const* behavior, int flags, hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>& nodeInfo, hkPointerMap<hkbNode const*, int, hkContainerHeapAllocator>& nodeToIndexMap);
};

// src: PC_PDB_2019 0x141883230
void hkbUtils::collectNodesLeafFirstInternal(hkbNode* rootNodeTemplate, hkbBehaviorGraph const* behavior, int flags, hkArray<hkbUtils::NodeBehaviorPair, hkContainerTempAllocator>& nodeInfo, hkPointerMap<hkbNode const*, int, hkContainerHeapAllocator>& nodeToIndexMap)
{
	if (behavior && rootNodeTemplate->m_type == 1)
	{
		behavior = static_cast<const hkbBehaviorGraph*>(rootNodeTemplate);
	}

	hkLocalArray<hkbNodeChildInfo> childInfos(rootNodeTemplate->getMaxNumChildren((hkbNode::GetChildrenFlagBits)flags));
	hkbNode::ChildrenInfo childrenInfo(childInfos);
	rootNodeTemplate->getChildren((hkbNode::GetChildrenFlagBits)flags, childrenInfo);

	int numChildren = childInfos.getSize();
	if (numChildren > 0)
	for (int i = 0; i < numChildren; i++)
	{
		hkbNode* child = childInfos[i].m_node;
		if (child && !nodeToIndexMap.isValid(nodeToIndexMap.findKey(child)))
		{
			collectNodesLeafFirstInternal(child, behavior, flags, nodeInfo, nodeToIndexMap);
		}
	}

	nodeToIndexMap.insert(rootNodeTemplate, nodeInfo.getSize());
	nodeInfo.pushBack(NodeBehaviorPair(rootNodeTemplate, behavior));
}
}   // namespace ns_hkbUtils_collectNodesLeafFirstInternal

// @f4 0x141883990  Havok/common/base/container/pointermap/hklocalpointermap.h:28
namespace ns_hkLocalPointerMap_int_hkbEventPayload_hkContainerHeapAllocator_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141883990
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};


template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc);
	~hkMapBase();

	char m_pad[0x10];
};

template <typename K, typename V, typename OPS>
class hkLocalPointerMap : public hkMapBase<K, V, OPS>
{
public:
	void* m_pStorage;
	int m_iNumBytes;

	~hkLocalPointerMap()
	{
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
		hkLifoAllocator::free(m_pStorage, m_iNumBytes);
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
	}
};

template class hkLocalPointerMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >;
}   // namespace ns_hkLocalPointerMap_int_hkbEventPayload_hkContainerHeapAllocator_dtor
