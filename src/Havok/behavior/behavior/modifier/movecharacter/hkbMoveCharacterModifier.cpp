// Functions of Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"

// @f4 0x141ef16b0  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifier.cpp:17
namespace ns_hkbMoveCharacterModifier_ctor {
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbContext;
struct hkbNodeInfo;
struct hkbSyncVariableSetup;

enum hkbNodeType
{
    HKB_NODE_TYPE_MOVE_CHARACTER_MODIFIER = 0x54,
};

class hkbVariableBindingSet;

class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();

    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph,
        bool reverse);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);

private:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    explicit hkbNode(hkbNodeType type);

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timeStep);

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
protected:
    explicit hkbModifier(hkbNodeType type) : hkbNode(type), m_enable(true) {}

private:
    hkBool m_enable;
};

class hkbMoveCharacterModifier : public hkbModifier
{
public:
    hkbMoveCharacterModifier();
    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timeStep);

private:
    hkVector4f m_offsetPerSecondMS;
    float m_timeSinceLastModify;
};

// src: PC_PDB_2019 0x141ef16b0
hkbMoveCharacterModifier::hkbMoveCharacterModifier()
    : hkbModifier(HKB_NODE_TYPE_MOVE_CHARACTER_MODIFIER),
      m_offsetPerSecondMS(0.0f, 0.0f, 0.0f),
      m_timeSinceLastModify(0.0f)
{
}
}   // namespace ns_hkbMoveCharacterModifier_ctor

// @f4 0x141ef16f0  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifier.cpp:24
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbMoveCharacterModifier_ctor_2 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<bool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkBool> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<signed char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };


// Moves the character by a fixed speed.  src: PC_PDB_2019 (class name)
class hkbMoveCharacterModifier : public hkbModifier {
public:
    // src: PC_PDB_2019 0x141ef16f0
    hkbMoveCharacterModifier(const hkbMoveCharacterModifier& mod);

    hkVector4f m_offsetPerSecondMS;   // +60
    float m_timeSinceLastModify;      // +70
};

// src: PC_PDB_2019 0x141ef16f0
hkbMoveCharacterModifier::hkbMoveCharacterModifier(const hkbMoveCharacterModifier& that) :
    hkbModifier(that), m_offsetPerSecondMS(that.m_offsetPerSecondMS), m_timeSinceLastModify(0.0f)
{
}
}   // namespace ns_hkbMoveCharacterModifier_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef1750  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifier.cpp:37
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    int m70; // +0x70
};


void hkbMoveCharacterModifier_activate(Object* apArg1)
{
    apArg1->m70 = 0;
}

// @f4 0x141ef1760  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifier.cpp:57
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    float value;
};
void hkbMoveCharacterModifier_update(Record* record, unsigned int context, float value)
{
    record->value = value;
}

// @f4 0x141ef1770  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifier.cpp:42
namespace ns_hkbMoveCharacterModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbMoveCharacterModifier_ctor(uint64_t, uint64_t);

void hkbMoveCharacterModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x80));
  if (value1 == 0) {
    return;
  }
  hkbMoveCharacterModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbMoveCharacterModifier_cloneNode

// @f4 0x141ef17c0  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifier.cpp:52
namespace ns_hkbMoveCharacterModifier_modify {
class hkbContext;
class hkbGeneratorOutput;

// A modifier that moves the character by an offset that integrates over time.
class hkbMoveCharacterModifier {
public:
    virtual void predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut, float timeOffset);
};

// The shared implementation the move-character modifiers delegate to.
class hkbMoveCharacterModifierUtils {
public:
    static void modifyInternal(hkbMoveCharacterModifier& modifier, hkbGeneratorOutput& inOut, float timeStep);
};

// src: PC_PDB_2019 0x141ef17c0
void hkbMoveCharacterModifier::predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut,
                                                float timeOffset)
{
    hkbMoveCharacterModifierUtils::modifyInternal(*this, inOut, 0.0f);
}
}   // namespace ns_hkbMoveCharacterModifier_modify

// @f4 0x141ef17e0  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifier.cpp:47
namespace ns_hkbMoveCharacterModifier_predictiveModify {
// src: PC_PDB_2019 0x141ef17e0



class hkbMoveCharacterModifier;

class hkbMoveCharacterModifierUtils
{
public:
    static void modifyInternal(hkbMoveCharacterModifier& modifier, hkbGeneratorOutput& inOut, float timeOffset);
};

class hkbMoveCharacterModifier
{
public:
    virtual void predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut, float timeOffset);
};

void hkbMoveCharacterModifier::predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut, float timeOffset)
{
    hkbMoveCharacterModifierUtils::modifyInternal(*this, inOut, timeOffset);
}
}   // namespace ns_hkbMoveCharacterModifier_predictiveModify

// @f4 0x141ef1800  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifier.cpp:29
// src: PC_PDB_2019 0x141ef1800
// hkbMoveCharacterModifier's load-finish constructor: it calls the hkbNode
// base constructor, installs the vtable, then marks the object during
// deserialization by writing 0x54 into a flag byte when the load is finishing.


void hkbNode_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag flag);
extern unsigned char hkbMoveCharacterModifier_vftable[8];

struct hkbMoveCharacterModifier {
    void* vtablePtr;
    long long unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    struct FlagBytes { unsigned char b0, b1, b2, b3, b4, b5, b6, b7; } m_flags40;
    hkbMoveCharacterModifier(hkFinishLoadedObjectFlag flag);
};

hkbMoveCharacterModifier::hkbMoveCharacterModifier(hkFinishLoadedObjectFlag flag) {
    hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag);
    this->vtablePtr = hkbMoveCharacterModifier_vftable;
    if (flag.m_finishing != 0)
        m_flags40.b3 = 0x54;
}

// @f4 0x141ef1840  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifier.h:21
namespace ns_hkbMoveCharacterModifier_operator_new {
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

void hkbMoveCharacterModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbMoveCharacterModifier_operator_new

// @f4 0x141ef1870  Havok/behavior/behavior/modifier/movecharacter/hkbMoveCharacterModifier.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbMoveCharacterModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef18c0
namespace ns_hkbMoveCharacterModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbMoveCharacterModifier_scalar_deleting_dtor
