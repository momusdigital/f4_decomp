// src/f4staging/f4blk_140850000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <float.h>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1408550f0
namespace f4m_1408550f0 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d0c058;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_1408550f0(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d0c058;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    FUN_141b41fc0(&owner->field_08, FUN_141b41d40(&string, name));
    FUN_141b41e60(&string);
    char buffer[0x104];
    FUN_1400431d0(buffer, 0x104, "ValueNode - %s", name);
    FUN_1410c95a0(result, buffer, node);
    return result;
}
}   // namespace f4m_1408550f0

// @f4 0x1408551e0
namespace f4m_1408551e0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_142d0bf80[];     // "ValueNode - %s"

// A temporary BSFixedString; the destructor is FUN_141b41e60.
class BSFixedString_FUN_141b41e60;
BSFixedString_FUN_141b41e60* FUN_141b41d40(BSFixedString_FUN_141b41e60* self, const char* s) throw();
class BSFixedString_FUN_141b41e60
{
public:
    const char* data;
    ~BSFixedString_FUN_141b41e60() throw();
};

class BSFixedString_FUN_141b41e60;
// A stored BSFixedString; its assignment is FUN_141b41fc0.
class StoredName_FUN_141b41fc0
{
public:
    StoredName_FUN_141b41fc0& operator=(const BSFixedString_FUN_141b41e60& other) throw();

    const char* data;
};

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is FUN_1410cb900.
class CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

class Actor;

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    };
}

template <class F, class C>
class CombatBehaviorFunc1
{
public:
    void* data[2];
};

template <class F>
class CombatBehaviorExpression
{
public:
    F func;
};

typedef CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker> > AttackerFloatExpression;

struct ValueContext_1410dc450
{
    void* pad00;
    StoredName_FUN_141b41fc0 name;      // 0x08
};

// src: RTTI (vtable ??_7?$CombatBehaviorTreeValueNodeT@IW4TYPE@CombatInventoryItem@@@@6B@)
template <class T, class Value>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900
{
public:
    CombatBehaviorTreeValueNodeT(ValueContext_1410dc450* context, const Value& value) throw() : context(context), value(value) {}
    virtual ~CombatBehaviorTreeValueNodeT();

    ValueContext_1410dc450* context;    // 0x28
    Value value;                        // 0x30
};

// The registration entry for a named node; its constructor is FUN_1410c95a0.
class NodeEntry_FUN_1410c95a0
{
public:
    NodeEntry_FUN_1410c95a0(const char* name, CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900* node);

    void* data[2];
};

NodeEntry_FUN_1410c95a0 FUN_1408551e0(const char* name, const AttackerFloatExpression* value, ValueContext_1410dc450* context)
{
    CombatBehaviorTreeCreateContextNodeBase_FUN_1410cb900* node =
        new CombatBehaviorTreeValueNodeT<float, AttackerFloatExpression>(context, *value);
    {
        BSFixedString_FUN_141b41e60 tmp;
        context->name = *FUN_141b41d40(&tmp, name);
    }
    char label[0x104];
    FormatTextBuffer(label, sizeof(label), DAT_142d0bf80, name);
    return NodeEntry_FUN_1410c95a0(label, node);
}
}   // namespace f4m_1408551e0

// @f4 0x1408552e0
namespace f4m_1408552e0 {
struct Elem8_1408552e0 {
    uint32_t unk00;
    uint32_t unk04;
};

struct Iter_1408552e0 {
    void* arr;
    uint32_t off;
    Iter_1408552e0(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_1408552e0 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void FUN_14086c050(uint32_t newSize);
    Iter_1408552e0 FUN_1408552e0();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_1408552e0 Arr_1408552e0::FUN_1408552e0() {
    uint32_t newSize = sizeBytes + 8;
    FUN_14086c050(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_1408552e0 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_1408552e0* p = reinterpret_cast<Elem8_1408552e0*>(data + oldSize);
    if (p) {
        p->unk04 = 0;
    }
    return it;
}
}   // namespace f4m_1408552e0

// @f4 0x140855330
namespace f4m_140855330 {
class CombatBehaviorThread;

class CombatBehaviorNode
{
public:
    char node;
};

class ConditionalChildSelector
{
public:
    char sel;
};

extern float DAT_145ac7a08;    // current AI timer time

class AITimer
{
public:
    AITimer() throw() : fLastUpdate(-3.402823466e+38f), fInterval(-3.402823466e+38f) {}
    float fLastUpdate;      // 0x00
    float fInterval;        // 0x04
};

template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector
{
public:
    CombatBehaviorDynamicSelector() throw()
        : pChildThread(0), uiCurrentChild(0xffffffff), fInterval(1.0f)
    {
        float fNow = DAT_145ac7a08;
        UpdateTimer.fInterval = 1.0f;
        UpdateTimer.fLastUpdate = fNow;
    }

    CombatBehaviorThread* pChildThread;     // 0x08
    unsigned int uiCurrentChild;            // 0x10
    float fInterval;                        // 0x14
    AITimer UpdateTimer;                    // 0x18
};

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* s, uint32_t p) throw() : pStack(s), uiPosition(p) {}
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t size);
    template <class T> ObjectPtr Allocate();

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// src: PC_PDB_2019 0x140855330
template <class T>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate()
{
    uint32_t newSize = uiSize + sizeof(T);
    CheckBuffer(newSize);
    uint32_t position = uiSize;
    ObjectPtr result(this, position);
    uiSize = newSize;
    new (pBuffer + position) T();
    return result;
}

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDynamicSelector<ConditionalChildSelector> >();
}   // namespace f4m_140855330

// @f4 0x1408553b0
namespace f4m_1408553b0 {
extern float DAT_145ac7a08;

struct TimedValue {
    TimedValue() : time(-FLT_MAX), value(-FLT_MAX) {}
    void Set(float newTime, float newValue) {
        value = newValue;
        time = newTime;
    }

    float time;
    float value;
};

struct TimedEntry {
    TimedEntry(float initialValue) : unk08(0), id(0xffffffff), initial(initialValue) {
        last.Set(DAT_145ac7a08, initialValue);
    }

    uint64_t unk00;
    uint64_t unk08;
    uint32_t id;
    float initial;
    TimedValue last;
};

struct EntryPool;

struct PoolHandle {
    EntryPool* pool;
    uint32_t offset;
};

struct EntryPool {
    PoolHandle FUN_1408553b0(const float& value);

    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
};

void FUN_14086c050(EntryPool* pool, uint32_t size);

// Allocates a timed entry in the pool and returns its handle.
PoolHandle EntryPool::FUN_1408553b0(const float& value) {
    uint32_t newUsed = used + sizeof(TimedEntry);
    FUN_14086c050(this, newUsed);
    PoolHandle handle;
    uint32_t offset = used;
    handle.pool = this;
    handle.offset = offset;
    used = newUsed;
    new (data + offset) TimedEntry(value);
    return handle;
}
}   // namespace f4m_1408553b0

// @f4 0x140855440
namespace f4m_140855440 {
struct Result_140855440;

struct Entry_140855440 {
	uint32_t first;
	int marker;
};

struct Buffer_140855440 {
	char* data;
	uint32_t pad8;
	uint32_t size;

	void FUN_14086c050(uint32_t newSize);
	Result_140855440 FUN_140855440();
};

struct Result_140855440 {
	Buffer_140855440* buffer;
	uint32_t offset;
};

Result_140855440 Buffer_140855440::FUN_140855440()
{
	Result_140855440 r;
	uint32_t newSize = size + 8;
	FUN_14086c050(newSize);
	r.buffer = this;
	r.offset = size;
	size = newSize;
	Entry_140855440* p = (Entry_140855440*)(data + r.offset);
	if (p)
		p->marker = -1;
	return r;
}
}   // namespace f4m_140855440

// @f4 0x140855490
namespace f4m_140855490 {
struct BehaviorState
{
    void* action;
    void* target;
    float lastUpdate;
    float nextUpdate;

    BehaviorState() : action(0), target(0), lastUpdate(-FLT_MAX), nextUpdate(-FLT_MAX) {}
};

struct BehaviorBuffer;

struct BehaviorStateHandle
{
    BehaviorBuffer* buffer;
    uint32_t offset;
};

struct BehaviorBuffer
{
    uint8_t* records;
    uint32_t capacity;
    uint32_t usedBytes;

    BehaviorStateHandle FUN_140855490();
};

void FUN_14086c050(BehaviorBuffer* buffer, uint32_t size);

BehaviorStateHandle BehaviorBuffer::FUN_140855490()
{
    const uint32_t newSize = usedBytes + sizeof(BehaviorState);
    FUN_14086c050(this, newSize);
    const uint32_t offset = usedBytes;
    BehaviorStateHandle handle = { this, offset };
    usedBytes = newSize;
    new (records + offset) BehaviorState;
    return handle;
}
}   // namespace f4m_140855490

// @f4 0x1408554f0
namespace f4m_1408554f0 {
struct ZeroBlock32_1408554f0 { uint64_t a, b, c, d; };
struct ByteStack_1408554f0;
void FUN_14086c050(ByteStack_1408554f0* self, uint32_t size);
struct StackSlot_1408554f0 { ByteStack_1408554f0* owner; uint32_t offset; };
struct ByteStack_1408554f0 { char* data; uint32_t capacity; uint32_t size; StackSlot_1408554f0 Push32(); };
StackSlot_1408554f0 ByteStack_1408554f0::Push32() { uint32_t n = size + 0x20; FUN_14086c050(this, n); StackSlot_1408554f0 r; r.owner = this; r.offset = size; size = n; ZeroBlock32_1408554f0* p = (ZeroBlock32_1408554f0*)(data + r.offset); if (p) { p->a = 0; p->b = 0; p->c = 0; p->d = 0; } return r; }
}   // namespace f4m_1408554f0

// @f4 0x140855550
namespace f4m_140855550 {
struct Object;
struct Arg1;
struct Blob2;

inline void* operator new(unsigned __int64, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

struct Arg1;

struct Object
{
	Arg1 FUN_140855550();
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

struct Inner
{
	Inner() { u10 = 0xff7fffff; u14 = 0xff7fffff; u0 = 0; u8 = 0; }
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Blob2
{
	Blob2() : u18(0x19), u20(1) {}
	Inner kInner;
	unsigned __int64 u18;
	unsigned char u20;
};

void FUN_14086c050(Object*, unsigned int);

Arg1 Object::FUN_140855550()
{
	unsigned int v0 = this->uc + 0x28;
	FUN_14086c050(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	new ((char*)this->u0 + v1) Blob2;
	return kResult;
}
}   // namespace f4m_140855550

// @f4 0x1408555c0
namespace f4m_1408555c0 {
// src: PC_PDB_2019 0x1408555c0
// CombatBehaviorStack::Allocate<CombatBehaviorAnimate, enum CombatAnimation::ANIM, int, bool>
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
};

// src: PC_PDB_2019 CombatDisableActionController  (game/ai/combat/combatbehaviormisc.h)
class CombatDisableActionController : public CombatObject
{
public:
    unsigned int hActor;
    unsigned int uiPad14;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) { }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 ActionInput::Data  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    struct Data
    {
        Data(int aiData) : iData(aiData) { }

        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 CombatAnimation::ANIM  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_NONE = 0
    };
};

class CombatBehaviorContextChargingMovement;
class CombatBehaviorAction;

// game/ai/combat/combatbehaviorcontext.h
template <class TContext, class TBase>
class CombatBehaviorContextChild
{
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorAnimate  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorAnimate
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>
{
public:
    CombatBehaviorAnimate(CombatAnimation::ANIM aeAnimation, ActionInput::Data aAnimData,
        bool abTurnTowardTarget)
        : eAnimation(aeAnimation), ActionData(aAnimData)
    {
        bTurnTowardTarget = abTurnTowardTarget;
    }

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    AITimer fAnimTimer;
    CombatAnimation::ANIM eAnimation;
    ActionInput::Data ActionData;
    bool bTurnTowardTarget;

private:
    CombatBehaviorAnimate(CombatBehaviorAnimate&);
    CombatBehaviorAnimate& operator=(CombatBehaviorAnimate&);
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* apStack, unsigned int auiPosition)
            : pStack(apStack), uiPosition(auiPosition)
        {
        }

        const CombatBehaviorStack* pStack;
        unsigned int uiPosition;
    };

    void CheckBuffer(unsigned int auiSize);

    template <class T, class TData1, class TData2, class TData3>
    ObjectPtr Allocate(const TData1& arData1, const TData2& arData2,
        const TData3& arData3);

    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

template <class T, class TData1, class TData2, class TData3>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const TData1& arData1,
    const TData2& arData2, const TData3& arData3)
{
    const unsigned int uiNewSize = uiSize + static_cast<unsigned int>(sizeof(T));
    CheckBuffer(uiNewSize);

    ObjectPtr kPtr(this, uiSize);
    uiSize = uiNewSize;

    new (pBuffer + kPtr.uiPosition) T(arData1, arData2, arData3);

    return kPtr;
}

template CombatBehaviorStack::ObjectPtr
CombatBehaviorStack::Allocate<CombatBehaviorAnimate, CombatAnimation::ANIM, int, bool>(
    const CombatAnimation::ANIM& arData1, const int& arData2, const bool& arData3);
}   // namespace f4m_1408555c0

// @f4 0x140855660
namespace f4m_140855660 {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void FUN_14086c050(uint32_t newSize);
    RangeStreamRef AppendEntry();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// The second copy of RangeStream::AppendEntry (0x1408557b0) in this unit. It is declared on a derived view so that
// RangeStream keeps the same definition in this unit.
struct RangeStream_140855660 : RangeStream {
    RangeStreamRef AppendEntry();
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it; byte copy of 0x1408557b0)
RangeStreamRef RangeStream_140855660::AppendEntry()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    FUN_14086c050(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace f4m_140855660

// @f4 0x1408557b0
namespace f4m_1408557b0 {
// An offset into a RangeStream.
struct RangeStreamRef {
    struct RangeStream* stream;
    uint32_t offset;
};

// A float range initialised to an empty (inverted) interval.
struct RangeStreamEntry {
    RangeStreamEntry() : link(0), min(-3.402823466e+38f), max(-3.402823466e+38f) {}

    void* link;
    float min;
    float max;
};

// A growable byte stream that hands out offsets into its storage.
struct RangeStream {
    void FUN_14086c050(uint32_t newSize);
    RangeStreamRef AppendEntry();

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// src: reasoned name (appends a 16-byte range entry to the stream and returns a reference to it)
RangeStreamRef RangeStream::AppendEntry()
{
    uint32_t newSize = size + sizeof(RangeStreamEntry);
    FUN_14086c050(newSize);
    RangeStreamRef ref;
    ref.stream = this;
    ref.offset = size;
    size = newSize;
    new (data + ref.offset) RangeStreamEntry;
    return ref;
}
}   // namespace f4m_1408557b0

// @f4 0x140855880
namespace f4m_140855880 {
struct Object;
struct Arg1;
struct Blob2;

struct Arg1;

struct Object
{
	Arg1 FUN_140855880();
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

struct Blob2
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
};

void FUN_14086c050(Object*, unsigned int);

Arg1 Object::FUN_140855880()
{
	unsigned int v0 = this->uc + 0x18;
	FUN_14086c050(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob2* v2 = (Blob2*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u8 = 0xff7fffff;
	v2->uc = 0xff7fffff;
	v2->u0 = 0;
	v2->u10 = 0xff7fffff;
	v2->u14 = 0xff7fffff;
	}
	return kResult;
}
}   // namespace f4m_140855880

// @f4 0x140855970
namespace f4m_140855970 {
struct Pool {
    uint8_t header[0xc];
    uint32_t count;
};

struct Range {
    Pool* pool;
    uint32_t first;
};

void FUN_14086c050(Pool* pool, uint32_t capacity);

Range* FUN_140855970(Pool* pool, Range* result) {
    uint32_t newCount = pool->count + 4;
    FUN_14086c050(pool, newCount);
    uint32_t firstIndex = pool->count;
    result->pool = pool;
    result->first = firstIndex;
    pool->count = newCount;
    return result;
}
}   // namespace f4m_140855970

// @f4 0x140855a80
namespace f4m_140855a80 {
struct Object;
struct Arg1;
struct Blob2;

struct Arg1;

struct Object
{
	Arg1 FUN_140855a80();
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
};

struct Arg1
{
	Arg1(Object* apStack, unsigned int auiOffset) : p0(apStack), u8(auiOffset) {}
	Object* p0;
	unsigned int u8;
};

struct Blob2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

void FUN_14086c050(Object*, unsigned int);

Arg1 Object::FUN_140855a80()
{
	unsigned int v0 = this->uc + 0x10;
	FUN_14086c050(this, v0);
	unsigned int v1 = this->uc;
	Arg1 kResult(this, v1);
	this->uc = (unsigned int)v0;
	Blob2* v2 = (Blob2*)((char*)this->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u0 = 3;
	v2->u4 = 0x3a83126f;
	v2->u8 = 0xff7fffff;
	v2->uc = 0xff7fffff;
	}
	return kResult;
}
}   // namespace f4m_140855a80

// @f4 0x140855af0
namespace f4m_140855af0 {
struct ZeroBlock32_140855af0 { uint64_t a, b, c, d; };
struct ByteStack_140855af0;
void FUN_14086c050(ByteStack_140855af0* self, uint32_t size);
struct StackSlot_140855af0 { ByteStack_140855af0* owner; uint32_t offset; };
struct ByteStack_140855af0 { char* data; uint32_t capacity; uint32_t size; StackSlot_140855af0 Push32(); };
StackSlot_140855af0 ByteStack_140855af0::Push32() { uint32_t n = size + 0x20; FUN_14086c050(this, n); StackSlot_140855af0 r; r.owner = this; r.offset = size; size = n; ZeroBlock32_140855af0* p = (ZeroBlock32_140855af0*)(data + r.offset); if (p) { p->a = 0; p->b = 0; p->c = 0; p->d = 0; } return r; }
}   // namespace f4m_140855af0

// @f4 0x140855b50
namespace f4m_140855b50 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7fd0(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7be0();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A behavior that runs its children in order.  src: RTTI (name); layout src: reasoned
class CombatBehaviorSequence {
public:
    CombatBehaviorSequence() : current(0) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    uint32_t current;
};

// Makes room for a CombatBehaviorSequence on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorSequence>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorSequence) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorSequence;
    return object;
}
}   // namespace f4m_140855b50

// @f4 0x140855ba0
namespace f4m_140855ba0 {
void FUN_14086c050(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

struct Record
{
    Object* object;
    int unknown008;
};

Record* FUN_140855ba0(Object* object, Record* record)
{
    int nextValue = object->unknown00c + 4;
    FUN_14086c050(object, nextValue);
    int oldValue = object->unknown00c;
    record->object = object;
    record->unknown008 = oldValue;
    object->unknown00c = nextValue;
    return record;
}
}   // namespace f4m_140855ba0

// @f4 0x140855c60
namespace f4m_140855c60 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_14085d680(uint64_t);

uint64_t FUN_140855c60(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 0x38));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x38);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    FUN_14085d680((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x30) = 0;
    return arg2;
}
}   // namespace f4m_140855c60

// @f4 0x140855cd0
namespace f4m_140855cd0 {
uint64_t FUN_14086c050(uint64_t, uint32_t);
uint64_t FUN_14085d700(uint64_t);

uint64_t FUN_140855cd0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    FUN_14086c050(arg1, (value1 + 0x18));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    FUN_14085d700((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x10) = static_cast<uint64_t>(0);
    return arg2;
}
}   // namespace f4m_140855cd0

// @f4 0x140855d30
namespace f4m_140855d30 {
struct Elem8_140855d30 { uint64_t unk00_64; };

struct Iter_140855d30 {
    void* arr;
    uint32_t off;
    Iter_140855d30(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_140855d30 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void FUN_14086c050(uint32_t newSize);
    Iter_140855d30 FUN_140855d30();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_140855d30 Arr_140855d30::FUN_140855d30() {
    uint32_t newSize = sizeBytes + 8;
    FUN_14086c050(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_140855d30 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_140855d30* p = reinterpret_cast<Elem8_140855d30*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_140855d30

// @f4 0x140855d80
namespace f4m_140855d80 {
void FUN_14086c050(void* pool, uint32_t size);
void FUN_14085d780(void* p);

struct Pool_FUN_140855d80 {
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
};

struct Handle {
    Pool_FUN_140855d80* pool;
    uint32_t offset;
};

struct Entry {
    uint32_t header;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    void* p[3];
    uint8_t flag;
};

Handle* FUN_140855d80(Pool_FUN_140855d80* pool, Handle* out) {
    uint32_t newUsed = pool->used + 0x30;
    FUN_14086c050(pool, newUsed);
    uint32_t old = pool->used;
    pool->used = newUsed;
    out->pool = pool;
    out->offset = old;
    Entry* e = (Entry*)(pool->data + old);
    if (e) {
        FUN_14085d780((uint8_t*)&e->header + 1);
        e->a = 5;
        e->b = 5;
        e->p[0] = 0;
        e->p[1] = 0;
        e->p[2] = 0;
        e->flag = 0;
    }
    return out;
}
}   // namespace f4m_140855d80

// @f4 0x140855df0
namespace f4m_140855df0 {
struct CombatPath
{
    enum SPEED { SPEED_WALK };
};

struct CombatBehaviorEventSink_FUN_14085d780
{
    CombatBehaviorEventSink_FUN_14085d780() throw();
};

struct Speeds_140855df0 { Speeds_140855df0(CombatPath::SPEED a, CombatPath::SPEED b) throw() : speed1(a), speed2(b) {} CombatPath::SPEED speed1; CombatPath::SPEED speed2; };
class CombatBehaviorWithdraw
{
public:
    CombatBehaviorWithdraw(CombatPath::SPEED aeSpeed1, CombatPath::SPEED aeSpeed2) throw()
        : speeds(aeSpeed1, aeSpeed2)
    {
        p10 = 0;
        p18 = 0;
        p20 = 0;
        flag28 = false;
    }

    char pad00;                                         // 0x00
    CombatBehaviorEventSink_FUN_14085d780 sink;         // 0x01
    Speeds_140855df0 speeds;                            // 0x04
    void* p10;
    void* p18;
    void* p20;
    bool flag28;
    char pad29[7];
};

class CombatBehaviorStack
{
public:
    struct ObjectPtr
    {
        ObjectPtr(const CombatBehaviorStack* s, uint32_t p) throw() : pStack(s), uiPosition(p) {}
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t size);
    template <class T, class A, class B> ObjectPtr Allocate(const A& arData1, const B& arData2);

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// src: PC_PDB_2019 0x140855df0
template <class T, class A, class B>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(const A& arData1, const B& arData2)
{
    uint32_t newSize = uiSize + sizeof(T);
    CheckBuffer(newSize);
    uint32_t position = uiSize;
    ObjectPtr result(this, position);
    uiSize = newSize;
    new (pBuffer + position) T(arData1, arData2);
    return result;
}

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorWithdraw, CombatPath::SPEED, CombatPath::SPEED>(const CombatPath::SPEED&, const CombatPath::SPEED&);
}   // namespace f4m_140855df0

// @f4 0x140855e80
namespace f4m_140855e80 {
// src: PC_PDB_2019 0x140855e80
namespace CombatPath { enum SPEED { SPEED_0=0, SPEED_1=1, SPEED_2=2, SPEED_3=3 }; }
class CombatBehaviorWithdraw;
class CombatNonSupportContactEvent;
template <class T, class U> class CombatBehaviorEventSink { public: CombatBehaviorEventSink() throw(); };
struct CombatBehaviorWithdrawImpl {
  unsigned char tag;
  CombatBehaviorEventSink<CombatBehaviorWithdraw, CombatNonSupportContactEvent const> sink;
  unsigned char pad2[2];
  CombatPath::SPEED e1;
  CombatPath::SPEED e2;
  unsigned char padC[4];
  unsigned long long z0,z1,z2;
  bool flag;
  CombatBehaviorWithdrawImpl(CombatPath::SPEED, CombatPath::SPEED, bool) throw();
};
class CombatBehaviorStack {
public:
  class ObjectPtr { public: const CombatBehaviorStack* pStack; unsigned int uiPosition; };
  unsigned char* pBuffer; unsigned int uiBufferSize; unsigned int uiSize;
  void CheckBuffer(unsigned int);
  template<class T,class S1,class S2,class B> ObjectPtr Allocate(S1 const& a, S2 const& b, B const& c) throw();
};
inline CombatBehaviorWithdrawImpl::CombatBehaviorWithdrawImpl(CombatPath::SPEED a, CombatPath::SPEED b, bool c) throw() {
  e1 = a; e2 = b; memset(&z0,0,24); flag = c;
}
template<class T,class S1,class S2,class B>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate(S1 const& a, S2 const& b, B const& c) throw() {
  unsigned int newSize = uiSize + 0x30;
  CheckBuffer(newSize);
  ObjectPtr result;
  unsigned int pos = uiSize;
  result.pStack = this;
  result.uiPosition = pos;
  uiSize = newSize;
  CombatBehaviorWithdrawImpl* obj = (CombatBehaviorWithdrawImpl*)(pBuffer + pos);
  if (obj) {
    ::new ((void*)obj) CombatBehaviorWithdrawImpl(a, b, (bool)c);
  }
  return result;

}

template CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<
  CombatBehaviorWithdraw,CombatPath::SPEED,CombatPath::SPEED,bool>(
  CombatPath::SPEED const&,CombatPath::SPEED const&,bool const&);
}   // namespace f4m_140855e80

// @f4 0x140855f20
namespace f4m_140855f20 {
struct BSTObjectArenaHeapAlloc {};

struct BSFastNavmeshEdgeHandle
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

struct BSNavmeshTriHandle_140855f20
{
    BSNavmeshTriHandle_140855f20(const BSNavmeshTriHandle_140855f20& o) throw() : pNavmesh(o.pNavmesh), usTriangle(o.usTriangle) {}
    void* pNavmesh;
    uint16_t usTriangle;
};

class BSFastNavmeshTriLocation
{
public:
    BSNavmeshTriHandle_140855f20 hTriangle;
    NiPoint3 kLocation;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    char Flags;
};

template <class N, class E>
class AStarNode
{
public:
    explicit AStarNode(const N& n) throw()
        : fCost(0), fHeuristic(0), NodeData(n), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
    static void* operator new(size_t, void* p) throw() { return p; }

    float fCost;
    float fHeuristic;
    N NodeData;
    E ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    template <class U>
    T* Allocate(const U& arU0) throw();

private:
    void* Reserve() throw();
};

typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> Node_140855f20;

// src: PC_PDB_2019 0x140855f20
template <>
template <>
Node_140855f20* BSTObjectArena<Node_140855f20, BSTObjectArenaHeapAlloc, 512>::Allocate<CombatNavmeshSearchNode>(const CombatNavmeshSearchNode& arU0) throw()
{
    void* memory = Reserve();
    return memory ? new (memory) Node_140855f20(arU0) : 0;
}
}   // namespace f4m_140855f20

// @f4 0x140855fb0
namespace f4m_140855fb0 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10f40(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Makes sure there is room for count more 0x28-byte
// items, asking 0x141b10f40 for the larger capacity only when needed.
void FUN_140855fb0(HeapArrayForResize* array, uint32_t count)
{
    uint32_t needed = array->size + count;
    uint32_t capacity = array->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        FUN_141b10f40(&static_cast<BSTArrayBase&>(*array), allocator, capacity, needed, 0x28);
    }
}
}   // namespace f4m_140855fb0

// @f4 0x140855ff0
namespace f4m_140855ff0 {
struct SortEntry_140855ff0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct SortEntryArray_140855ff0
{
    SortEntry_140855ff0* data;
};

void FUN_141b11260(SortEntry_140855ff0* destination, SortEntry_140855ff0* source, SortEntry_140855ff0* temp, uint32_t size);

void FUN_140855ff0(SortEntryArray_140855ff0* array, uint32_t startIndex, uint32_t endIndex)
{
    if (startIndex >= endIndex)
        return;

    uint32_t index = startIndex;
    uint32_t remaining = endIndex;
    do {
        SortEntry_140855ff0 temp;
        SortEntry_140855ff0* base = array->data;
        FUN_141b11260(&base[index], &base[remaining], &temp, sizeof(SortEntry_140855ff0));
        ++index;
        --remaining;
    } while (index < remaining);
}
}   // namespace f4m_140855ff0
