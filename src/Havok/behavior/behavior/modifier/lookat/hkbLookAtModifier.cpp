// Functions of Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkbContext.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "havok_base.h"
#include "hkPlanarPrelude.h"
#include "types/hkbNodeInfo.h"

// @f4 0x141eec710  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier.cpp:44
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbLookAtModifier_ctor {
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
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_LOOK_AT_MODIFIER = 0x50
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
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
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};
// hkVector4f zero constant (g_vectorfConstants[HK_QUADREAL_0])  // src: reasoned (four zeros)
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

// Turns the head and neck toward a target.  src: PC_PDB_2019 (class name, field names and types of 0x141eec710)
class hkbLookAtModifier : public hkbModifier {
public:
    hkbLookAtModifier();

    hkVector4f m_targetWS;                 // +60
    hkVector4f m_headForwardLS;            // +70
    hkVector4f m_neckForwardLS;            // +80
    hkVector4f m_neckRightLS;              // +90
    hkVector4f m_eyePositionHS;            // +A0
    float m_newTargetGain;                 // +B0
    float m_onGain;                        // +B4
    float m_offGain;                       // +B8
    float m_limitAngleDegrees;             // +BC
    float m_limitAngleLeft;                // +C0
    float m_limitAngleRight;               // +C4
    float m_limitAngleUp;                  // +C8
    float m_limitAngleDown;                // +CC
    short m_headIndex;                     // +D0
    short m_neckIndex;                     // +D2
    hkBool m_isOn;                         // +D4
    hkBool m_individualLimitsOn;           // +D5
    hkBool m_isTargetInsideLimitCone;      // +D6
    hkVector4f m_lookAtLastTargetWS;       // +E0
    float m_lookAtWeight;                  // +F0
};

// Sets the default look-at: head and neck forward along +Y, neck right along +X, limits of 45 degrees.
// src: PC_PDB_2019 0x141eec710
hkbLookAtModifier::hkbLookAtModifier() :
    hkbModifier(HKB_NODE_TYPE_LOOK_AT_MODIFIER), m_targetWS(g_vectorfConstants_2_m128_f32_0), m_headForwardLS(0.0f, 1.0f, 0.0f, 0.0f),
    m_neckForwardLS(0.0f, 1.0f, 0.0f, 0.0f), m_neckRightLS(1.0f, 0.0f, 0.0f, 0.0f), m_eyePositionHS(0.0f, 0.0f, 0.0f, 0.0f),
    m_newTargetGain(0.2f), m_onGain(0.05f), m_offGain(0.05f), m_limitAngleDegrees(45.0f), m_limitAngleLeft(90.0f),
    m_limitAngleRight(-90.0f), m_limitAngleUp(30.0f), m_limitAngleDown(-30.0f), m_headIndex(-1), m_neckIndex(-1),
    m_isOn(true), m_individualLimitsOn(false), m_isTargetInsideLimitCone(false), m_lookAtLastTargetWS(g_vectorfConstants_2_m128_f32_0),
    m_lookAtWeight(0.0f)
{
}
}   // namespace ns_hkbLookAtModifier_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141eec800  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier.cpp:52
namespace ns_hkbLookAtModifier_ctor_2 {
struct hkbLookAtModifier;
struct Object2;

struct hkbLookAtModifier
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
    uint8_t pad61[0x75];
    unsigned char md6; // +0xd6
    uint8_t padd7[0x9];
    __m128 me0; // +0xe0
    int mf0; // +0xf0
};


extern __m128 g_vectorfConstants_2_m128_f32_0;
extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbLookAtModifier_vftable[];
void hkString_memCpy(void*, void*, int);
void hkbNode_ctor(void*, void*);

void* hkbLookAtModifier_ctor(Object2* apArg1, hkbLookAtModifier* mod)
{
    hkbNode_ctor(apArg1, mod);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = mod->m50;
    apArg1->m0 = hkbLookAtModifier_vftable;
    (&apArg1->md6)[0] = 0;
    apArg1->me0 = g_vectorfConstants_2_m128_f32_0;
    (&apArg1->mf0)[0] = 0;
    hkString_memCpy(&apArg1->m60, &mod->m60, 0x76);
    return apArg1;
}
}   // namespace ns_hkbLookAtModifier_ctor_2

// @f4 0x141eec880  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier.cpp:66
// Havok behavior types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141eec880



class hkbModifier
{
public:
    virtual ~hkbModifier();

private:
    char m_modifierData[0x58]; // 0x08
};

class hkbLookAtModifier : public hkbModifier
{
public:
    virtual void activate(const hkbContext& context);

private:
    hkVector4f m_targetWS;            // 0x60
    hkVector4f m_headForwardLS;       // 0x70
    hkVector4f m_neckForwardLS;       // 0x80
    hkVector4f m_neckRightLS;         // 0x90
    hkVector4f m_eyePositionHS;       // 0xa0
    float m_newTargetGain;            // 0xb0
    float m_onGain;                   // 0xb4
    float m_offGain;                  // 0xb8
    float m_limitAngleDegrees;        // 0xbc
    float m_limitAngleLeft;           // 0xc0
    float m_limitAngleRight;          // 0xc4
    float m_limitAngleUp;             // 0xc8
    float m_limitAngleDown;           // 0xcc
    short m_headIndex;                // 0xd0
    short m_neckIndex;                // 0xd2
    hkBool m_isOn;                    // 0xd4
    hkBool m_individualLimitsOn;      // 0xd5
    hkBool m_isTargetInsideLimitCone; // 0xd6
    hkVector4f m_lookAtLastTargetWS;  // 0xe0
    float m_lookAtWeight;             // 0xf0
};

void hkbLookAtModifier::activate(const hkbContext& context)
{
    m_lookAtWeight = 0.0f;
    m_lookAtLastTargetWS.m_quad = _mm_setzero_ps();
    m_isTargetInsideLimitCone = false;
}

// @f4 0x141eec8b0  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier.cpp:96
namespace ns_hkbLookAtModifier_isValid {
class hkbCharacter;
class hkbVariableBindingSet;
struct hkbLookAtModifier
{
    uint8_t unk00[0x10];
    hkbVariableBindingSet* m_variableBindingSet;
    uint8_t unk18[0xb8];
    int16_t m_headIndex;
    int16_t m_neckIndex;
};

extern char str_headIndex[];
extern char str_neckIndex[];
extern char str_You_must_specify_both_the_head_and_the_n;

void* hkbVariableBindingSet_findBindingByMemberPath(void* object, const char* name);
void hkStringPtr_operator_assign_char(void* target, void* data);

bool hkbLookAtModifier_isValid(const hkbLookAtModifier* object, const hkbCharacter* character, void* errorString)
{
    void* lookup = object->m_variableBindingSet;

    bool head = (object->m_headIndex >= 0) ||
                (lookup != 0 && hkbVariableBindingSet_findBindingByMemberPath(lookup, str_headIndex) != 0);

    bool neck = (object->m_neckIndex >= 0) ||
                (lookup != 0 && hkbVariableBindingSet_findBindingByMemberPath(lookup, str_neckIndex) != 0);

    if (head + neck < 2)
    {
        hkStringPtr_operator_assign_char(errorString, &str_You_must_specify_both_the_head_and_the_n);
        return false;
    }
    return true;
}
}   // namespace ns_hkbLookAtModifier_isValid

// @f4 0x141eec960  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier.cpp:73
namespace ns_hkbLookAtModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbLookAtModifier_ctor(uint64_t, uint64_t);

void hkbLookAtModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x100));
  if (value1 == 0) {
    return;
  }
  hkbLookAtModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbLookAtModifier_cloneNode

// @f4 0x141eec9b0  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier.cpp:78
namespace ns_hkbLookAtModifier_modify {
class hkbLookAtModifier;
extern uint32_t hkMonitorStream_m_instance;
extern uint8_t str_Et;

void hkbLookAtModifierUtils_modifyInternal(void* first, void* second, void* third, float factor);

struct ProfileEntry {
    const void* name;
    uint32_t time;
    uint32_t unk0c;
};

struct ProfileBuffer {
    uint64_t unk00;
    ProfileEntry* cursor;
    uint64_t unk10;
    ProfileEntry* end;
};

static inline void PushProfile(ProfileBuffer* buffer, const void* name)
{
    ProfileEntry* cursor = buffer->cursor;
    if (cursor < buffer->end) {
        cursor->name = name;
        cursor->time = (uint32_t)__rdtsc();
        buffer->cursor = cursor + 1;
    }
}

class hkaSkeleton;
struct hkbCharacterSetup {
    uint8_t unk00[0x20];
    hkaSkeleton* m_animationSkeleton_m_pntr;
};

struct hkbCharacter {
    uint8_t unk00[0x78];
    hkbCharacterSetup* m_setup_m_pntr;
};

struct hkbContext {
    hkbCharacter* m_character;
};

void hkbLookAtModifier_modify(hkbLookAtModifier* first, const hkbContext& context, void* inOut)
{
    ProfileBuffer* buffer = (ProfileBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    PushProfile(buffer, "TtLookAtModifier");

    hkbLookAtModifierUtils_modifyInternal(first, context.m_character->m_setup_m_pntr->m_animationSkeleton_m_pntr, inOut, 0.0f);

    buffer = (ProfileBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    PushProfile(buffer, &str_Et);
}
}   // namespace ns_hkbLookAtModifier_modify

// @f4 0x141eeca70  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier.cpp:87
namespace ns_hkbLookAtModifier_predictiveModify {
class hkbLookAtModifier;
struct Object;
struct Object2;
struct hkbContext;
struct hkbCharacter;
struct hkbCharacterSetup;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct hkbContext
{
    hkbCharacter* m_character; // +0x0
};

struct hkbCharacter
{
    uint8_t pad0[0x78];
    hkbCharacterSetup* m_setup_m_pntr; // +0x78
};

class hkaSkeleton;
struct hkbCharacterSetup
{
    uint8_t pad0[0x20];
    hkaSkeleton* m_animationSkeleton_m_pntr; // +0x20
};


extern int hkMonitorStream_m_instance;
void* hkbLookAtModifierUtils_modifyInternal(void*, void*, void*, float);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkbLookAtModifier_predictiveModify(hkbLookAtModifier* apArg1, const hkbContext& context, void* inOut, float timeOffset)
{
    Object* result = TlsGetValue(hkMonitorStream_m_instance);
    if (result->m8 < result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtLookAtModifier";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    hkbLookAtModifierUtils_modifyInternal(apArg1, context.m_character->m_setup_m_pntr->m_animationSkeleton_m_pntr, inOut, timeOffset);
    Object* result3 = TlsGetValue(hkMonitorStream_m_instance);
    if (result3->m8 < result3->m18)
    {
        Object2* value5 = result3->m8;
        result3->m8->m0 = "Et";
        value5->m8 = (int)__rdtsc();
        result3->m8 = (Object2*)&value5->m10;
    }
}
}   // namespace ns_hkbLookAtModifier_predictiveModify

// @f4 0x141eecb40  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier.cpp:58
namespace ns_hkbLookAtModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141eecb40


// Tells the behavior graph which kind of node this is.
enum hkbNodeType : unsigned char
{
    HKB_NODE_TYPE_LOOK_AT_MODIFIER = 0x50
};



class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject
{
public:
    hkbVariableBindingSet* m_variableBindingSet;        // 0x10
    void* m_bindingData;               // 0x18
    int m_numBindings;                 // 0x20
    int m_bindingCapacityAndFlags;     // 0x24
    bool m_areBindingsFinalized;       // 0x28
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);

    unsigned __int64 m_userData;       // 0x30
    hkStringPtr m_name;                // 0x38
    unsigned short m_id;               // 0x40
    signed char m_cloneState;          // 0x42
    hkbNodeType m_type;                // 0x43
    hkbNodeInfo* m_nodeInfo;                  // 0x48
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}
};

class hkbLookAtModifier : public hkbModifier
{
public:
    hkbLookAtModifier(hkFinishLoadedObjectFlag flag);
};

hkbLookAtModifier::hkbLookAtModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    // A loaded modifier has to be tagged with its type again.
    if (flag.m_finishing)
        m_type = HKB_NODE_TYPE_LOOK_AT_MODIFIER;
}
}   // namespace ns_hkbLookAtModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141eecb80  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier.h:22
namespace ns_hkbLookAtModifier_operator_new {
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

void hkbLookAtModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbLookAtModifier_operator_new

// @f4 0x141eecbb0  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifier.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbLookAtModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141eecc00
namespace ns_hkbLookAtModifier_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x100 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbLookAtModifier_scalar_deleting_dtor
