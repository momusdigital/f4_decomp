// Functions of Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbRagdollInterface.h"

// @f4 0x141ed7a00  Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier.cpp:64
namespace ns_hkbFootIkControlsModifier_activate {
class hkbFootIkControlsModifier;
struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

struct Result
{
    void* data;
    uint32_t count;
};

Result* hkbFootIkDriver_getInternalLegData(void* object);
void hkbFootIkControlsModifierUtils_setLegOutputProperties(void* dest, void* data, uint32_t count);

void hkbFootIkControlsModifier_activate(hkbFootIkControlsModifier* dest, Source** context)
{
    void* object = (*context)->unk58;
    if (object)
    {
        Result* result = hkbFootIkDriver_getInternalLegData(object);
        hkbFootIkControlsModifierUtils_setLegOutputProperties(dest, result->data, result->count);
    }
}
}   // namespace ns_hkbFootIkControlsModifier_activate

// @f4 0x141ed7a40  Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier.cpp:95
namespace ns_hkbFootIkControlsModifier_update {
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
  char m_runtimeData[191];
  hkbNode *getNodeTemplate(const hkbNode *) const;
};
class hkbEventPayload : public hkReferencedObject {};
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
class hkbFootIkDriver;
struct LegArray {
  void *m_data;
  int m_size;
};
extern const LegArray &hkbFootIkDriver_getInternalLegData(hkbFootIkDriver *self);
class hkbCharacter {
public:
  char m_characterData[0x58];
  hkbFootIkDriver *m_footIkDriver;
  char m_pad[0x20];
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
  __forceinline hkbBehaviorGraph *root() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  __forceinline hkbEventQueue *events() const {
    return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
  }
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  char pad[7];
};
class hkbFootIkControlsModifier : public hkbModifier {
public:
  struct Leg {
    char pad[0x10];
    hkbEventProperty m_ungroundedEvent;
    float m_verticalError;
    hkBool m_hitSomething;
    hkBool m_isPlantedMS;
    char pad2[10];
    __forceinline bool shouldSend() const { return m_isPlantedMS && !m_hitSomething && m_ungroundedEvent.m_id != -1; }
  };
  char m_controlPad[8];
  char m_controlData[0x50];
  hkArray<Leg> m_legs;
  virtual void update(const hkbContext &, float);
};
extern void hkbFootIkControlsModifierUtils_setLegOutputProperties(hkbFootIkControlsModifier &mod, void *internalLegData, int numInternalLegData);

static __forceinline void sendEventProperty(const hkbContext &context, hkbEventQueue *queue, const hkbNode *node, const hkbEventProperty &prop)
{
  hkbSymbolIdMap *map = context.m_behavior->m_eventIdMap;
  hkbBehaviorGraph *root = context.root();
  hkbNode *sender = root->getNodeTemplate(node);
  hkbEvent event = {prop.m_id, prop.m_payload, sender};
  if (map)
    event.m_id = map->getExternalId(prop.m_id);
  hkQueue_hkbEvent_enqueue(queue, event);
}

// src: PC_PDB_2019 0x141ed7a40
void hkbFootIkControlsModifier::update(const hkbContext &context, float timestep)
{
  hkbFootIkDriver *driver = context.m_character->m_footIkDriver;
  if (driver) {
    const LegArray &legs = hkbFootIkDriver_getInternalLegData(driver);
    hkbFootIkControlsModifierUtils_setLegOutputProperties(*this, legs.m_data, legs.m_size);
  }
  hkbEventQueue *queue = context.events();
  const int numLegs = m_legs.getSize();
  for (int i = 0; i < numLegs; ++i) {
    Leg *leg = &m_legs[i];
    if (leg->shouldSend())
      sendEventProperty(context, queue, this, leg->m_ungroundedEvent);
  }
}
}   // namespace ns_hkbFootIkControlsModifier_update

// @f4 0x141ed7b60  Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier.cpp:76
namespace ns_hkbFootIkControlsModifier_modify {
extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_name;
        hkUint32 m_time;
        hkUint32 m_time1;

        void setTime() { m_time = static_cast<hkUint32>(__rdtsc()); }
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_capacityMinusCommandSize) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_name = name;
            command->setTime();
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

private:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusCommandSize;
};

class hkbRagdollDriver;
class hkbCharacterControllerDriver;

class hkbFootIkDriver {
public:
    struct InternalLegData;
};

// hkbFootIkDriver's internal leg data accessor.
const hkArray<hkbFootIkDriver::InternalLegData>& hkbFootIkDriver_getInternalLegData(const hkbFootIkDriver* driver);

class hkbCharacter : public hkReferencedObject {
public:
    const hkbFootIkDriver* getFootIkDriver() const { return m_footIkDriver; }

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
};

class hkbContext {
public:
    const hkbCharacter& getCharacter() const { return *m_character; }

private:
    hkbCharacter* m_character;
};

class hkbFootIkControlsModifier {
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& output);
};

class hkbFootIkControlsModifierUtils {
public:
    static void modifyInternal(hkbFootIkControlsModifier& modifier, hkbGeneratorOutput& output,
                               const hkbFootIkDriver::InternalLegData* legData, int numLegs);
};

// src: PC_PDB_2019 0x141ed7b60
void hkbFootIkControlsModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkMonitorStream::getInstance().addTimerCommand("TtFootIkControlsModifier");

    const hkbFootIkDriver::InternalLegData* legData = nullptr;
    int numLegs = 0;
    if (const hkbFootIkDriver* driver = context.getCharacter().getFootIkDriver()) {
        legData = hkbFootIkDriver_getInternalLegData(driver).begin();
        numLegs = hkbFootIkDriver_getInternalLegData(driver).getSize();
    }
    hkbFootIkControlsModifierUtils::modifyInternal(*this, inOut, legData, numLegs);

    hkMonitorStream::getInstance().addTimerCommand("Et");
}
}   // namespace ns_hkbFootIkControlsModifier_modify

// @f4 0x141ed7c40  Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier.cpp:51
namespace ns_hkbFootIkControlsModifier_ctor_hkFinishLoadedObjectFlag {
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
extern const __declspec(align(16)) hkQuaternionf g_vectorfConstants_32_m128_f32_0;
class __declspec(align(16)) hkbFootIkControlsModifier : public hkbModifier {
public:
  virtual ~hkbFootIkControlsModifier();
  char pad3[0x78];        // 0x58..0xd0
  hkQuaternionf m_alignWithGroundRotation; // 0xd0
  hkbFootIkControlsModifier(hkFinishLoadedObjectFlag f);
};
hkbFootIkControlsModifier::hkbFootIkControlsModifier(hkFinishLoadedObjectFlag flag)
  : hkbModifier(flag)
{
  _mm_store_ps((float*)&m_alignWithGroundRotation, _mm_load_ps((const float*)&g_vectorfConstants_32_m128_f32_0));
  if (flag.m_finishing) m_flagByte = 0x4c;
}
}   // namespace ns_hkbFootIkControlsModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ed7cd0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkbFootIkControlsModifier_Leg {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;



namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141ed7cd0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	char m_pad[0x18];
	RefHolder m_ref;
	char m_tail[0x10];
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbFootIkControlsModifier_Leg

// @f4 0x141ed7e40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbFootIkControlsModifier_Leg_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141ed7e40
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct Elem
{
	char m_head[24];
	hkReferencedObject* m_ref;
	char m_tail[16];

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ed7e40
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbFootIkControlsModifier_Leg_hkContainerHeapAllocator_dtor

// @f4 0x141ed8020  Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier.h:29
namespace ns_hkbFootIkControlsModifier_operator_new {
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

void hkbFootIkControlsModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbFootIkControlsModifier_operator_new

// @f4 0x141ed8050  Havok/behavior/behavior/modifier/footik/hkbFootIkControlsModifier.h:29
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbFootIkControlsModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ed80c0
namespace ns_hkbFootIkControlsModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbFootIkControlsModifier_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbFootIkControlsModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbFootIkControlsModifier_scalar_deleting_dtor

// @f4 0x141ed8120  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkbFootIkControlsModifier_Leg_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x141ed8120
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkbFootIkControlsModifier
{
public:
    struct Leg
    {
        hkVector4f       m_groundPosition;
        hkbEventProperty m_ungroundedEvent;
        float            m_verticalError;
        hkBool           m_hitSomething;
        hkBool           m_isPlantedMS;
    };
};

template void hkArrayBase<hkbFootIkControlsModifier::Leg>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkbFootIkControlsModifier_Leg_clearAndDeallocate

// @f4 0x141ed8200  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbFootIkControlsModifier_Leg_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ed8200
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbFootIkControlsModifier_Leg_reserve

// @f4 0x141ed8250  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkbFootIkControlsModifier_Leg_setSize {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141ed8250
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


// An hkVector4f constant in the game's data (the default ground position).
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    hkbEventBase() : m_id(-1) {}

    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkbFootIkControlsModifier
{
public:
    struct Leg
    {
        Leg() : m_groundPosition(g_vectorfConstants_2_m128_f32_0), m_verticalError(0.0f)
        {
            m_hitSomething.m_bool = false;
            m_isPlantedMS.m_bool = false;
            unk26.m_bool = true;
        }

        hkVector4f       m_groundPosition;
        hkbEventProperty m_ungroundedEvent;
        float            m_verticalError;
        hkBool           m_hitSomething;
        hkBool           m_isPlantedMS;
        hkBool           unk26;
    };
};

template void hkArrayBase<hkbFootIkControlsModifier::Leg>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkbFootIkControlsModifier_Leg_setSize

// @f4 0x141ed8390  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbFootIkControlsModifier_Leg_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141ed8390
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkbFootIkControlsModifier
{
public:
    struct Leg
    {
        hkVector4f       m_groundPosition;
        hkbEventProperty m_ungroundedEvent;
        float            m_verticalError;
        hkBool           m_hitSomething;
        hkBool           m_isPlantedMS;
    };
};

template void hkArrayBase<hkbFootIkControlsModifier::Leg>::clear();
}   // namespace ns_hkArrayBase_hkbFootIkControlsModifier_Leg_clear

// @f4 0x141ed8440  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbFootIkControlsModifier {
// src: PC_PDB_2019 0x141ed8440
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct Elem
{
	char m_head[24];
	hkReferencedObject* m_ref;
	char m_tail[16];

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141ed8440
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hkbFootIkControlsModifier
