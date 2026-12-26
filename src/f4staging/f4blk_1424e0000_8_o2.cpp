// src/f4staging/f4blk_1424e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <string.h>

// @f4 0x1424e80e0
namespace f4m_1424e80e0 {
class MovementHandlerArbiter;

void FUN_1424e8320(MovementHandlerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementHandlerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0x10 and +0xF0) on to FUN_1424e8320.
void FUN_1424e80e0(MovementHandlerArbiter* object, char* record)
{
    FUN_1424e8320(object, record + 0x10, record + 0xF0);
}
}   // namespace f4m_1424e80e0

// @f4 0x1424e8100
namespace f4m_1424e8100 {
class MovementHandlerArbiter;

void FUN_1424e8400(MovementHandlerArbiter* object, void* first, void* second);

// src: RTTI (slot 9 of MovementHandlerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0xC and +0x20) on to FUN_1424e8400.
void FUN_1424e8100(MovementHandlerArbiter* object, char* record)
{
    FUN_1424e8400(object, record + 0xC, record + 0x20);
}
}   // namespace f4m_1424e8100

// @f4 0x1424e8120
namespace f4m_1424e8120 {
class IMovementHandlerAgent;
class MovementInterfaceType;

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void* UnknownVirtual08();
    virtual void* UnknownVirtual10();
    virtual IMovementHandlerAgent* QueryInterface(const MovementInterfaceType& arType);   // slot 3 (name is a guess)
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount {};

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const MovementInterfaceType& GetAgentInterfaceType() const;   // slot 1 (name is a guess)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Push(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
};

class MovementHandlerArbiter : public MovementArbiter {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

    uint64_t uiUnknown18;   // 0x18, start of State (meaning unknown)
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint32_t uiUnknown40;
    uint32_t MyID;          // 0x44
    BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator> pAgentsA;   // 0x48
};

// src: PC_PDB_2019 0x1424e8120
bool MovementHandlerArbiter::AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool bAdded = false;
    if (aspAgent) {
        IMovementHandlerAgent* pHandler = aspAgent->QueryInterface(GetAgentInterfaceType());
        bAdded = pHandler != 0;
        if (bAdded)
            pAgentsA.Push(pHandler);
    }
    return bAdded;
}
}   // namespace f4m_1424e8120

// @f4 0x1424e81e0
namespace f4m_1424e81e0 {
struct Holder_1424e81e0 {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void* GetKey(void* id);
};

struct Obj_1424e81e0 {
    virtual void V0();
    virtual void* GetId();
    uint8_t unk08[0x40];
    void** data;
    uint32_t capacity;
    uint32_t unk54;
    BSTArrayBase base;
};

bool FUN_1424e81e0(Obj_1424e81e0* obj, Holder_1424e81e0** h) {
    bool ok = false;
    Holder_1424e81e0* p = *h;
    if (p) {
        void* key = p->GetKey(obj->GetId());
        ok = (key != 0);
        if (ok) {
            uint32_t size = obj->base.size;
            int32_t idx = -1;
            for (uint32_t i = 0; i < size && idx == -1; ++i) {
                if (obj->data[i] == key) {
                    idx = (int32_t)i;
                }
            }
            if (size == 1) {
                if (obj->data) {
                    obj->base.size = 0;
                }
            } else {
                obj->base.MoveItems(obj->data, (uint32_t)idx, (uint32_t)(idx + 1), size - (uint32_t)idx - 1, sizeof(void*));
                obj->base.size--;
            }
        }
    }
    return ok;
}
}   // namespace f4m_1424e81e0

// @f4 0x1424e82c0
namespace f4m_1424e82c0 {
class MovementHandlerArbiter;

// src: RTTI (slot 17 of MovementHandlerArbiter's vtable); the function's name is not known. Resets the 32-bit value at
// +0x58 when the pointer at +0x48 is set.
void FUN_1424e82c0(MovementHandlerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0x48)) {
        *reinterpret_cast<unsigned int*>(bytes + 0x58) = 0;
    }
}
}   // namespace f4m_1424e82c0

// @f4 0x1424e82e0
namespace f4m_1424e82e0 {
class MovementHandlerArbiter;

void FUN_1424e82e0(MovementHandlerArbiter*)
{
}
}   // namespace f4m_1424e82e0

// @f4 0x1424e82f0
namespace f4m_1424e82f0 {
class MovementHandlerArbiter;

void FUN_1424e82f0(MovementHandlerArbiter*)
{
}
}   // namespace f4m_1424e82f0

// @f4 0x1424e8300
namespace f4m_1424e8300 {
struct UnkObject {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void FUN_1424e8300(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace f4m_1424e8300

// @f4 0x1424e8310
namespace f4m_1424e8310 {
struct UnkObject {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void FUN_1424e8310(UnkObject* self, void* value) {
    self->unk78 = value;
}
}   // namespace f4m_1424e8310

// @f4 0x1424e8320
namespace f4m_1424e8320 {
struct MovementVector
{
	float data[8];
};

struct MovementHandlerUpdateDataSmallDelta
{
	char MovingSphereObstacles[0x40];
	char PolygonObstacles[0x40];
	MovementVector Translation;
	NiPoint3 Angle;
	bool bValidGoalData;
	float fPredictedGoalPathingDistance;
	float fPredictedGoalSpeedAtGoal;
	bool bPredictedGoalSoftGoalRadius;
	bool bValidActionData;
	float fDistanceUntilAction;
	float fRequestedSpeedAtAction;
	float fTimeDelta;
	float fMaxAcceleration;
	float fMaxDeceleration;
	NiPoint3 MaxRotationSpeed;
	float fAngleAcceleration;
};

struct MovementData
{
	NiPoint3 Rotation;
	float pad0c;
	NiPoint3 Translation;
	float pad1c;
	float fSpeed;
	float pad[3];
};

struct MovementHandlerOutputDataSmallDelta : MovementData
{
	float fTimeDelta;
	float pad34[3];
};

struct MovementHandlerAgentUpdateData
{
	MovementHandlerUpdateDataSmallDelta* pUpdateData;
	MovementHandlerOutputDataSmallDelta* pRetData;
};

class IMovementHandlerAgent
{
public:
	virtual ~IMovementHandlerAgent();
	virtual void Unk08();
	virtual void UpdateSmallDelta(MovementHandlerAgentUpdateData& arData) = 0;
};

template <class Agent, class Data>
class IMovementAgentDataTracker
{
public:
	virtual ~IMovementAgentDataTracker();
	virtual void TrackData(Agent* apAgent, Data* apData) = 0;
};

class MovementArbiter
{
public:
	virtual ~MovementArbiter();
	char pad08[0x10];
};

class MovementHandlerArbiter : public MovementArbiter
{
public:
	struct StateData
	{
		float fSpeed;
		float fTranslationY;
		float fAngleZ;
		float fTimeDelta;
		float fOutSpeed;
		NiPoint3 OutTranslation;
		NiPoint3 OutRotation;
	};

	void UpdateSmallDelta(MovementHandlerUpdateDataSmallDelta& arUpdateData, MovementHandlerOutputDataSmallDelta& arRetData);

	StateData State;
	unsigned int MyID;
	struct
	{
		IMovementHandlerAgent** data;
		uint32_t capacity;
		uint32_t pad;
		uint32_t size;
	} pAgentsA;
	void* pRegisterInterface;
	void* spDebugGeometry;
	IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>* pInDataTracker;
	IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>* pOutDataTracker;
};

// src: PC_PDB_2019 0x1424e8320
void MovementHandlerArbiter::UpdateSmallDelta(MovementHandlerUpdateDataSmallDelta& arUpdateData, MovementHandlerOutputDataSmallDelta& arRetData)
{
	State.fSpeed = arUpdateData.Translation.data[4];
	State.fTranslationY = arUpdateData.Translation.data[2];
	State.fAngleZ = arUpdateData.Angle.z;
	State.fTimeDelta = arUpdateData.fTimeDelta;

	MovementHandlerAgentUpdateData agentUpdateData;
	agentUpdateData.pUpdateData = &arUpdateData;
	agentUpdateData.pRetData = &arRetData;

	for (uint32_t i = 0; i < pAgentsA.size; ++i)
	{
		pAgentsA.data[i]->UpdateSmallDelta(agentUpdateData);
		pInDataTracker->TrackData(pAgentsA.data[i], agentUpdateData.pUpdateData);
		pOutDataTracker->TrackData(pAgentsA.data[i], agentUpdateData.pRetData);
	}

	State.fOutSpeed = arRetData.fSpeed;
	State.OutTranslation.x = arRetData.Translation.x;
	State.OutTranslation.y = arRetData.Translation.y;
	State.OutTranslation.z = arRetData.Translation.z;
	State.OutRotation.x = arRetData.Rotation.x;
	State.OutRotation.y = arRetData.Rotation.y;
	State.OutRotation.z = arRetData.Rotation.z;
}
}   // namespace f4m_1424e8320

// @f4 0x1424e8400
namespace f4m_1424e8400 {
// Four floats copied one by one (a user copy constructor).
struct MovementVector4
{
    MovementVector4(const MovementVector4& other) : x(other.x), y(other.y), z(other.z), w(other.w) {}

    float x;
    float y;
    float z;
    float w;
};

// Hands the arbiter's movement value to each handler.
struct MovementHandlerVisitor
{
    const MovementVector4* value;
};

class MovementHandlerAgent
{
public:
    virtual ~MovementHandlerAgent();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Visit(MovementHandlerVisitor& visitor);
};

// src: RTTI (MovementHandlerArbiter vtable; this helper is the target of one of its slots)
class MovementHandlerArbiter
{
public:
    void SendToHandlers(const MovementVector4& value);

    void* vtable;                     // +0x00
    char m_pad[0x40];
    BSTArrayHeapAllocator handlers;   // +0x48 (MovementHandlerAgent* items)
    BSTArrayBase handlerCount;        // +0x58
};

// src: reasoned name. Copies the value, then passes it to every movement handler of the arbiter.
void MovementHandlerArbiter::SendToHandlers(const MovementVector4& value)
{
    MovementVector4 copy(value);
    MovementHandlerVisitor visitor;
    visitor.value = &copy;
    for (uint32_t i = 0; i < handlerCount.size; ++i)
    {
        static_cast<MovementHandlerAgent**>(handlers.data)[i]->Visit(visitor);
    }
}
}   // namespace f4m_1424e8400

// @f4 0x1424e8480
namespace f4m_1424e8480 {
extern unsigned char DAT_14302ed50[];
void FUN_1424e6cc0(void* object);

struct MovementHandlerAgent
{
    virtual void unknown000() {}
    uint8_t unknown008[0x10];
    void* unknown018;

    MovementHandlerAgent() {}
};

MovementHandlerAgent* FUN_1424e8480(MovementHandlerAgent* object)
{
    FUN_1424e6cc0(object);
    object->MovementHandlerAgent::MovementHandlerAgent();
    object->unknown018 = DAT_14302ed50;
    return object;
}
}   // namespace f4m_1424e8480

// @f4 0x1424e84c0
namespace f4m_1424e84c0 {
// IMovementHandlerAgent subobject of MovementHandlerAgent: only its vtable is touched here
struct MovementHandlerAgent_IMovementHandlerAgent {
    const void* const* vtable;
};

// MovementHandlerAgent: a MovementAgent (vtable at +0) implementing IMovementHandlerAgent (vtable at +0x18).  src: RTTI
struct MovementHandlerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementHandlerAgent_IMovementHandlerAgent iface;
};

// vtables of MovementHandlerAgent and of its IMovementHandlerAgent subobject (src: RTTI)
extern const void* const DAT_14302ecd8[];
extern const void* const DAT_14302ed50[];
// IMovementHandlerAgent subobject destructor
void FUN_1424ef0f0(MovementHandlerAgent_IMovementHandlerAgent* iface);
// MovementAgent base destructor
void FUN_1424e6d00(MovementHandlerAgent* agent);

// src: RTTI: destructor of MovementHandlerAgent
void DestroyMovementHandlerAgent(MovementHandlerAgent* agent)
{
    agent->vtable = DAT_14302ecd8;
    agent->iface.vtable = DAT_14302ed50;
    FUN_1424ef0f0(&agent->iface);
    FUN_1424e6d00(agent);
}
}   // namespace f4m_1424e84c0

// @f4 0x1424e8500
namespace f4m_1424e8500 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void FUN_1424e8500(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_1424e8500

// @f4 0x1424e8520
namespace f4m_1424e8520 {
class MovementHandlerAgentAnimationDriven;

extern void* DAT_146594628;  // the interface id this handler answers to

// src: RTTI (slot 3 of the vtables of MovementHandlerAgentAnimationDriven and other movement handler agents); the
// function's name is not known. Returns the handler's interface at +0x18 when asked for the id DAT_146594628.
void* FUN_1424e8520(MovementHandlerAgentAnimationDriven* object, void* const* id)
{
    if (*id == DAT_146594628 && object) {
        return reinterpret_cast<char*>(object) + 0x18;
    }
    return 0;
}
}   // namespace f4m_1424e8520

// @f4 0x1424e8540
namespace f4m_1424e8540 {
// Interned engine string (BSFixedString: one pointer into the string pool); equal strings share the pointer.
struct FixedString
{
    const char* data;

    bool operator==(const FixedString& other) const { return data == other.data; }
};

// Object that reports its name through slot 1.
class NamedObject
{
public:
    virtual ~NamedObject();
    virtual const FixedString* GetName();
};

// True when the object exists and carries the given name.
bool FUN_1424e8540(NamedObject* object, const FixedString* name)
{
    if (object)
        return *object->GetName() == *name;
    return false;
}
}   // namespace f4m_1424e8540

// @f4 0x1424e85a0
namespace f4m_1424e85a0 {
struct IMovementHandlerAgent;
class BSFixedString;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

template<class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>&, const Value&, unsigned, Predicate&);

typedef bool AgentPredicate(IMovementHandlerAgent*, const BSFixedString&);

template<>
// src: PC_PDB_2019 0x1424e85a0
unsigned Find<IMovementHandlerAgent*, AgentPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>& arArray, const BSFixedString& arValue,
    unsigned aiStartIndex, AgentPredicate& arFunctor)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        IMovementHandlerAgent* const* entries = static_cast<IMovementHandlerAgent* const*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_1424e85a0

// @f4 0x1424e8630
namespace f4m_1424e8630 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1424e8630(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1424e8630

// @f4 0x1424e8680
namespace f4m_1424e8680 {
struct IMovementHandlerAgent;  // IMovementHandlerAgent

// BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>
struct IMovementHandlerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(IMovementHandlerAgentPtrArray& array, IMovementHandlerAgent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<IMovementHandlerAgent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1424e8680

// @f4 0x1424e86e0
namespace f4m_1424e86e0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1424e86e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1424e86e0* m_next;     // 10

	ScatterEntry_1424e86e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1424e86e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1424e91c0(ScatterEntry_1424e86e0* a_entry, ScatterEntry_1424e86e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1424e86e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1424e86e0* m_eolPtr;   // 10

	ScatterEntry_1424e86e0* FUN_1424e9290(ScatterEntry_1424e86e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1424e86e0* Find(ScatterEntry_1424e86e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1424e86e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1424e86e0(ScatterEntry_1424e86e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1424e86e0::FUN_1424e86e0(ScatterEntry_1424e86e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1424e86e0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1424e86e0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1424e86e0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1424e86e0* freeEntry = FUN_1424e9290(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1424e86e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1424e91c0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1424e86e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1424e86e0), entry, sizeof(ScatterEntry_1424e86e0));
						prev->m_next = freeEntry;
						FUN_1424e91c0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1424e86e0

// @f4 0x1424e8850
namespace f4m_1424e8850 {
extern "C" {
void FUN_141b10830(unsigned int* outSlot, void*, unsigned int);
unsigned char FUN_1424e86e0(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_1424e95b0(void* self);
}

struct EntryOwner_1424e8850
{
    char pad_0[0x318];
    void* entryList_318;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1424e8850(EntryOwner_1424e8850* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b10830(&slot, *item, 0);
    index = slot;
    result = FUN_1424e86e0(self, self->entryList_318, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_1424e95b0(self);
        result = FUN_1424e86e0(self, self->entryList_318, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1424e8850

// @f4 0x1424e88f0
namespace f4m_1424e88f0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementHandlerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1424e9820(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f950();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        FUN_140f2f950()->creators.FUN_1424e9820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace f4m_1424e88f0

// @f4 0x1424e8940
namespace f4m_1424e8940 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementHandlerArbiter;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_1424e9820(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f950();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    FUN_140f2f950()->creators.FUN_1424e9820(key, creator);
}
}   // namespace f4m_1424e8940

// @f4 0x1424e8990
namespace f4m_1424e8990 {
class MovementArbiter
{
};

class MovementHandlerArbiter
{
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

template <class Key, class Base, int Size>
class BSTCreateFactoryManager
{
public:
    void* unknown00;
    char factories[0x8];   // 0x08
};

typedef BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32> ArbiterFactories_1424e8990;

ArbiterFactories_1424e8990* FUN_140f2f950() throw();
void FUN_1424e9820(void* factories, const BSFixedString& key, void* const& factory) throw();
void FUN_14253a3d0(bool flag, const BSFixedString& key) throw();

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const BSFixedString& key)
    {
        FUN_1424e9820(FUN_140f2f950()->factories, key, this);
    }
    virtual ~AutoRegisterFactory();
};

template <class T>
class AutoRegisterMovementArbiterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, MovementArbiter>, ArbiterFactories_1424e8990>
{
public:
    AutoRegisterMovementArbiterCreator(const BSFixedString& key, bool flag);
    virtual ~AutoRegisterMovementArbiterCreator();
};

template <>
AutoRegisterMovementArbiterCreator<MovementHandlerArbiter>::AutoRegisterMovementArbiterCreator(const BSFixedString& key, bool flag)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>, ArbiterFactories_1424e8990>(key)
{
    FUN_14253a3d0(flag, key);
}
}   // namespace f4m_1424e8990

// @f4 0x1424e8a00
namespace f4m_1424e8a00 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1424e8a00: construct the array allocator and base, then return it.
void* FUN_1424e8a00(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1424e8a00

// @f4 0x1424e8a30
namespace f4m_1424e8a30 {
struct FixedString1424e8a30 {
    const char* data;
};
// BSFixedString constructor from a C string.
void FUN_141b41d70(FixedString1424e8a30* string, const char* text);

// A named value (BSTTuple<BSFixedString, T*>-style).
struct NamedValue1424e8a30 {
    FixedString1424e8a30 name;  // 00
    void* value;                // 08

    NamedValue1424e8a30* FUN_1424e8a30(const char* text, void* const& item);
};

// Constructor: the name from `text`, then the value.
NamedValue1424e8a30* NamedValue1424e8a30::FUN_1424e8a30(const char* text, void* const& item)
{
    FUN_141b41d70(&name, text);
    value = item;
    return this;
}
}   // namespace f4m_1424e8a30

// @f4 0x1424e8a60
namespace f4m_1424e8a60 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1424e8a60(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1424e8a60(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1424e8a60

// @f4 0x1424e8bb0
namespace f4m_1424e8bb0 {
struct IMovementHandlerAgent;  // IMovementHandlerAgent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator>
struct IMovementHandlerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1424e8bb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementHandlerAgentPtrArray::FUN_1424e8bb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1424e8bb0

// @f4 0x1424e8cd0
namespace f4m_1424e8cd0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424e8cd0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_1424e8cd0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424e8cd0

// @f4 0x1424e8d20
namespace f4m_1424e8d20 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424e8d20(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_1424e8d20(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424e8d20

// @f4 0x1424e8d70
namespace f4m_1424e8d70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1424e8d70(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_1424e8d70(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424e8d70

// @f4 0x1424e8dc0
namespace f4m_1424e8dc0 {
class MovementArbiter;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementHandlerArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424e8dc0

// @f4 0x1424e8e10
namespace f4m_1424e8e10 {
class MovementArbiter;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<MovementArbiter> vtable slot 0, the scalar deleting destructor)
IBSTCreator<MovementArbiter>* IBSTCreator_MovementArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424e8e10

// @f4 0x1424e8e60
namespace f4m_1424e8e60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302ee58[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424e8e60(void** self, uint32_t flags) {
    *self = DAT_14302ee58;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424e8e60

// @f4 0x1424e8eb0
namespace f4m_1424e8eb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302ee28[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424e8eb0(void** self, uint32_t flags) {
    *self = DAT_14302ee28;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424e8eb0

// @f4 0x1424e8f00
namespace f4m_1424e8f00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302ee58[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424e8f00(void** self, uint32_t flags) {
    *self = DAT_14302ee58;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424e8f00

// @f4 0x1424e8f50
namespace f4m_1424e8f50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_14302ee28[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424e8f50(void** self, uint32_t flags) {
    *self = DAT_14302ee28;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424e8f50

// @f4 0x1424e8fa0
namespace f4m_1424e8fa0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424ef0f0(void*, int);

void* FUN_1424e8fa0(void* apArg1, int apArg2)
{
    FUN_1424ef0f0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1424e8fa0
