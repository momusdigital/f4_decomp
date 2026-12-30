// Functions of Havok/behavior/behavior/modifier/twist/hkbTwistModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x141ef66a0  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.cpp:30
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbTwistModifier_ctor {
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
    HKB_NODE_TYPE_TWIST_MODIFIER = 0x5b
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
// Twists a chain of bones about an axis.  src: PC_PDB_2019 (class name, field names and types of 0x141ef66a0)
class hkbTwistModifier : public hkbModifier {
public:
    // src: reasoned
    enum SetAngleMethod { LINEAR = 0, RAMPED = 1 };
    // src: reasoned
    enum RotationAxisCoordinates { ROTATION_AXIS_IN_MODEL_COORDINATES = 0, ROTATION_AXIS_IN_PARENT_COORDINATES = 1, ROTATION_AXIS_IN_LOCAL_COORDINATES = 2 };

    hkbTwistModifier();

    hkVector4f m_axisOfRotation;                                          // +60
    float m_twistAngle;                                                   // +70
    short m_startBoneIndex;                                               // +74
    short m_endBoneIndex;                                                 // +76
    hkEnum<SetAngleMethod, signed char> m_setAngleMethod;                 // +78
    hkEnum<RotationAxisCoordinates, signed char> m_rotationAxisCoordinates;  // +79
    hkBool m_isAdditive;                                                  // +7A
    hkArray<short, hkContainerHeapAllocator> m_boneChainIndices;          // +80
    hkArray<short, hkContainerHeapAllocator> m_parentBoneIndices;         // +90
};

// Sets a twist about +X with no bones chosen yet; the modifier is marked as one that keeps internal state.
// src: PC_PDB_2019 0x141ef66a0
hkbTwistModifier::hkbTwistModifier() :
    hkbModifier(HKB_NODE_TYPE_TWIST_MODIFIER), m_axisOfRotation(1.0f, 0.0f, 0.0f, 0.0f), m_twistAngle(0.0f),
    m_startBoneIndex(-1), m_endBoneIndex(-1), m_setAngleMethod(LINEAR),
    m_rotationAxisCoordinates(ROTATION_AXIS_IN_MODEL_COORDINATES), m_isAdditive(true)
{
    m_userData |= 1;
}
}   // namespace ns_hkbTwistModifier_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef6730  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.cpp:38
namespace ns_hkbTwistModifier_ctor_2 {
struct hkbTwistModifier;
struct Object2;

struct hkbTwistModifier
{
    uint8_t pad0[0x50];
    unsigned char m_enable_m_bool; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0xf];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
    void* m90; // +0x90
    int m98; // +0x98
    unsigned int m9c; // +0x9c
};

extern unsigned char hkbModifier_vftable[];
extern unsigned char hkbTwistModifier_vftable[];
void hkString_memCpy(void*, void*, int);
void hkbNode_ctor(void*, void*);

void* hkbTwistModifier_ctor(Object2* apArg1, hkbTwistModifier* mod)
{
    hkbNode_ctor(apArg1, mod);
    apArg1->m0 = hkbModifier_vftable;
    apArg1->m50 = mod->m_enable_m_bool;
    apArg1->m0 = hkbTwistModifier_vftable;
    (&apArg1->m8c)[0] = 0x80000000;
    apArg1->m80 = 0;
    (&apArg1->m88)[0] = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->m9c = 0x80000000;
    hkString_memCpy(&apArg1->m60, &mod->m60, 0 + 0x1b);
    apArg1->m30 |= 1;
    return apArg1;
}
}   // namespace ns_hkbTwistModifier_ctor_2

// @f4 0x141ef67c0  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.cpp:60
namespace ns_hkbTwistModifier_activate {
class hkaSkeleton
{
public:
    const short* parents() const { return *reinterpret_cast<const short* const*>(reinterpret_cast<const char*>(this) + 24); }
};
class hkbCharacter
{
public:
    const hkaSkeleton* skeleton() const
    {
        const char* setup = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(this) + 120);
        return *reinterpret_cast<const hkaSkeleton* const*>(setup + 32);
    }
};
class hkbContext
{
public:
    hkbCharacter* m_character;
};
class hkaSkeletonUtils
{
public:
    static hkBool getBoneChain(const hkaSkeleton& skeleton, short startBone, short endBone, hkArray<short>& chain);
};
class hkbTwistModifier
{
protected:
    void getBonesForChain(short& startBoneIndex, short& endBoneIndex) const;
public:
    virtual void activate(const hkbContext& context);
};

// src: PC_PDB_2019 0x141ef67c0
void hkbTwistModifier::activate(const hkbContext& context)
{
    if (*reinterpret_cast<const short*>(reinterpret_cast<const char*>(this) + 116) >= 0 &&
        *reinterpret_cast<const short*>(reinterpret_cast<const char*>(this) + 118) >= 0)
    {
        unsigned short startBoneIndex, endBoneIndex;
        {
            short start, end;
            getBonesForChain(start, end);
            startBoneIndex = static_cast<unsigned short>(start);
            endBoneIndex = static_cast<unsigned short>(end);
        }
        const hkaSkeleton* skeleton = context.m_character->skeleton();
        hkArray<short>& chain = *reinterpret_cast<hkArray<short>*>(reinterpret_cast<char*>(this) + 128);
        if (hkaSkeletonUtils::getBoneChain(*skeleton, static_cast<short>(startBoneIndex), static_cast<short>(endBoneIndex), chain))
        {
            int parent = skeleton->parents()[static_cast<short>(startBoneIndex)];
            while (parent > -1)
            {
                hkArray<short>& ancestors = *reinterpret_cast<hkArray<short>*>(reinterpret_cast<char*>(this) + 144);
                ancestors.pushBack(static_cast<short>(parent));
                parent = skeleton->parents()[parent];
            }
        }
    }
}
}   // namespace ns_hkbTwistModifier_activate

// @f4 0x141ef68b0  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.cpp:89
namespace ns_hkbTwistModifier_deactivate {
struct hkbTwistModifier;

struct hkbTwistModifier
{
    uint8_t pad0[0x88];
    int m_boneChainIndices_m_size; // +0x88
    uint8_t pad8c[0xc];
    int m_parentBoneIndices_m_size; // +0x98
};


int hkbTwistModifier_deactivate(hkbTwistModifier* apArg1)
{
    apArg1->m_boneChainIndices_m_size = 0;
    apArg1->m_parentBoneIndices_m_size = 0;
    return 0;
}
}   // namespace ns_hkbTwistModifier_deactivate

// @f4 0x141ef6a90  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.cpp:139
namespace ns_hkbTwistModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbTwistModifier_ctor(uint64_t, uint64_t);

void hkbTwistModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xa0));
  if (value1 == 0) {
    return;
  }
  hkbTwistModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbTwistModifier_cloneNode

// @f4 0x141ef6ae0  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.cpp:144
namespace ns_hkbTwistModifier_modify {
struct hkbContext;
struct hkbCharacter;
struct hkbCharacterSetup;

struct hkbContext
{
    hkbCharacter* m_character; // +0x0
};

struct hkbCharacter
{
    uint8_t pad0[0x78];
    hkbCharacterSetup* m_setup; // +0x78
};

class hkaSkeleton;
struct hkbCharacterSetup
{
    uint8_t pad0[0x20];
    hkaSkeleton* m_animationSkeleton; // +0x20
};

void hkbTwistModifierUtils_modifyInternal(void*, void*);

void hkbTwistModifier_modify(void* apArg1, hkbContext* context)
{
    hkbTwistModifierUtils_modifyInternal(apArg1, context->m_character->m_setup->m_animationSkeleton);
}
}   // namespace ns_hkbTwistModifier_modify

// @f4 0x141ef6b00  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.cpp:149
namespace ns_hkbTwistModifier_predictiveModify {
struct hkbTwistModifier;

struct hkbTwistModifier
{
    virtual void vf0();
    virtual void vf1();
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
    virtual void isValid();
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    virtual void modify();
};


void hkbTwistModifier_predictiveModify(hkbTwistModifier* apArg1)
{
    apArg1->modify();
}
}   // namespace ns_hkbTwistModifier_predictiveModify

// @f4 0x141ef6b10  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.cpp:155
struct RangeSource
{
    char pad00[0x74];
    uint16_t low;
    uint16_t high;
};

void hkbTwistModifier_getBonesForChain(RangeSource* source, uint16_t* outLow, uint16_t* outHigh)
{
    *outLow = source->low;
    *outHigh = source->high;
    if ((int16_t)*outLow > (int16_t)*outHigh)
    {
        *outLow = source->high;
        *outHigh = source->low;
    }
}

// @f4 0x141ef6b40  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.cpp:48
namespace ns_hkbTwistModifier_ctor_hkFinishLoadedObjectFlag {

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_30[0x30 - 0x08];
    unsigned __int64 m_flags;
    unsigned char m_padding38_43[0x43 - 0x38];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag);
    unsigned char m_padding50_60[0x60 - 0x50];
};

inline hkbModifier::hkbModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray(hkFinishLoadedObjectFlag flag)
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

class hkbTwistModifier : public hkbModifier
{
public:
    hkbTwistModifier(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding60_80[0x80 - 0x60];
    hkArray<short> m_boneChainIndices;
    hkArray<short> m_parentBoneIndices;
};

// src: PC_PDB_2019 0x141ef6b40
hkbTwistModifier::hkbTwistModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
    , m_boneChainIndices(flag)
    , m_parentBoneIndices(flag)
{
    if (flag.m_finishing)
        m_flagsByte = 0x5b;
    m_flags |= 1;
}
}   // namespace ns_hkbTwistModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef6bf0
namespace ns_hkbTwistModifier_dtor {
struct Object;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkbNode_dtor(Object*);

struct hkbTwistModifier {
    uint8_t unk000[0x80];
    void* m_boneChainIndices_m_data;
    uint32_t m_boneChainIndices_m_size;
    int32_t m_boneChainIndices_m_capacityAndFlags;
    void* m_parentBoneIndices_m_data;
    uint32_t m_parentBoneIndices_m_size;
    int32_t m_parentBoneIndices_m_capacityAndFlags;
};

void hkbTwistModifier_dtor(hkbTwistModifier* object)
{
    int32_t highCount = object->m_parentBoneIndices_m_capacityAndFlags;
    object->m_parentBoneIndices_m_size = 0;
    if (highCount >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(highCount & 0x3fffffff) * 2;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(object->m_parentBoneIndices_m_data, bytes);
    }
    object->m_parentBoneIndices_m_data = 0;
    int32_t* highCountSlot = &object->m_parentBoneIndices_m_capacityAndFlags;
    *highCountSlot = static_cast<int32_t>(0x80000000u);
    int32_t lowCount = highCountSlot[-4];
    object->m_boneChainIndices_m_size = 0;
    if (lowCount >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(lowCount & 0x3fffffff) * 2;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(object->m_boneChainIndices_m_data, bytes);
    }
    object->m_boneChainIndices_m_data = 0;
    object->m_boneChainIndices_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    hkbNode_dtor(reinterpret_cast<Object*>(object));
}
}   // namespace ns_hkbTwistModifier_dtor

// @f4 0x141ef6ca0  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.h:25
namespace ns_hkbTwistModifier_operator_new {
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

void hkbTwistModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbTwistModifier_operator_new

// @f4 0x141ef6cd0  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbTwistModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef6d20
namespace ns_hkbTwistModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbTwistModifier_dtor(void* self);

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
    hkbTwistModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbTwistModifier_scalar_deleting_dtor
