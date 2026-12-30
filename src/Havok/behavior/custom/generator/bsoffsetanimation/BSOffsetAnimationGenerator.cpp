// Functions of Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkaAnimation.h"

// @f4 0x141f6fd90  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:37
namespace ns_BSOffsetAnimationGenerator_ctor {
// src: RTTI (BSOffsetAnimationGenerator : hkbGenerator : hkbNode) and Havok's class shape. Constructor: the
// generator part for node type 0x12, the offset-animation data part (stored before the final vtable, so it is a
// base), two empty arrays, an empty frame range, flag word 1, and the node flags at +0x30 cleared.

class hkbNode;
void hkbNode_ctor_hkbNodeType(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor_hkbNodeType(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

struct hkbGeneratorPartitionInfo
{
    hkbGeneratorPartitionInfo() { hkbGeneratorPartitionInfo_ctor(); }
    void hkbGeneratorPartitionInfo_ctor() throw();

    char unk00[0x28];
};

// src: Havok (hkbGenerator)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(int nodeType) : hkbNode(nodeType), m_syncInfo(0) { flags |= 1; }
    virtual ~hkbGenerator();

    hkbGeneratorPartitionInfo unk50;          // 50
    hkbGeneratorSyncInfo* m_syncInfo;                    // 78
};

// The offset data part of the generator: the animation generator, the offset clip and the playback rate.
struct OffsetData
{
    OffsetData() : animationGenerator(0), offsetClip(0), unkA8(0), rate(1.0f) {}

    char unk80[0x90 - 0x80];
    void* animationGenerator;   // 90
    char unk98[0xa0 - 0x98];
    void* offsetClip;           // a0
    void* unkA8;                // a8
    float rate;                 // b0
};

// src: Havok (hkArray<T>)
template <class T>
struct LocalHkArray
{
    LocalHkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct State
{
    State() : active(true), unkE1(false) {}

    bool active;                         // 00
    bool unkE1;                          // 01
};

// src: RTTI (BSOffsetAnimationGenerator)
class BSOffsetAnimationGenerator : public hkbGenerator, public OffsetData
{
public:
    BSOffsetAnimationGenerator();
    virtual ~BSOffsetAnimationGenerator();

    LocalHkArray<float> offsets;     // b8
    LocalHkArray<float> times;       // c8
    int32_t currentFrame;                // d8
    int32_t lastFrame;                   // dc
    State state;                // e0
};

BSOffsetAnimationGenerator::BSOffsetAnimationGenerator()
    : hkbGenerator(0x12), currentFrame(0), lastFrame(-1)
{
    flags = 0;
}
}   // namespace ns_BSOffsetAnimationGenerator_ctor

// @f4 0x141f6fe40  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:50
namespace ns_BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag {
extern const void* hkbGenerator_vftable[];
extern const void* BSOffsetAnimationGenerator_vftable[];

struct hkFinishLoadedObjectFlag
{
    int finishing;
};

struct BSOffsetAnimationGenerator;
void hkbNode_ctor_hkFinishLoadedObjectFlag(BSOffsetAnimationGenerator* generator, hkFinishLoadedObjectFlag flag);
void hkbGeneratorPartitionInfo_ctor(void* object);

struct GeneratorArray
{
    void* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void Init()
    {
        data = 0;
        size = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct BSOffsetAnimationGenerator
{
    const void* const* vtable;
    uint8_t unk08[0x28];
    void* m_userData;
    uint8_t unk38[0xb];
    uint8_t m_type;
    uint8_t unk44[0xc];
    void* unk50;
    uint8_t unk58[0x60];
    GeneratorArray unkB8;
    GeneratorArray unkC8;
    uint32_t m_fCurrentPercentage;
    uint32_t m_iCurrentFrame;
    bool m_bZeroOffset;
    bool m_bOffsetValid;

    BSOffsetAnimationGenerator* BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag);
};

BSOffsetAnimationGenerator* BSOffsetAnimationGenerator::BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag aFlag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(this, aFlag);
    vtable = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&unk50);
    vtable = BSOffsetAnimationGenerator_vftable;
    unkB8.Init();
    unkC8.Init();
    m_fCurrentPercentage = 0;
    m_iCurrentFrame = 0xffffffff;
    m_bZeroOffset = true;
    m_bOffsetValid = false;
    void** slot = &m_userData;
    *slot = 0;
    if (aFlag.finishing)
        m_type = 0x12;
    return this;
}
}   // namespace ns_BSOffsetAnimationGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f6fee0  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:80
void BSOffsetAnimationGenerator_SetupOffset();

void BSOffsetAnimationGenerator_activate(void)
{
    BSOffsetAnimationGenerator_SetupOffset();
    return;
}

// @f4 0x141f6fef0  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:88
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFieldsD0AndC0AndE1(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 208) = 0;
    *reinterpret_cast<uint32_t*>(fields + 192) = 0;
    fields[225] = 0;
}

// @f4 0x141f6ff10  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:99
namespace ns_BSOffsetAnimationGenerator_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSOffsetAnimationGenerator_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xf0);
    return mem ? BSOffsetAnimationGenerator_ctor(mem, arg) : 0;
}
}   // namespace ns_BSOffsetAnimationGenerator_cloneNode

// @f4 0x141f6ff60  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:117
void GetNumberOfChildren();

void BSOffsetAnimationGenerator_getMaxNumChildren(void)
{
    GetNumberOfChildren();
    return;
}

// @f4 0x141f6ff70  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:126
namespace ns_BSOffsetAnimationGenerator_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
struct ChildrenInfo {
  hkArray<hkbNodeChildInfo> &m_childInfos;
};
class BSOffsetAnimationGenerator {
public:
  char m_pad0[0x90];
  hkbNode *m_generator;
  char m_pad1[0xa0 - 0x98];
  hkbNode *m_offsetGenerator;
};
extern int GetNumberOfChildren(BSOffsetAnimationGenerator &arOffsetGen, int aFlags);
// src: PC_PDB_2019 0x141f6ff70
void BSOffsetAnimationGenerator_getChildren(BSOffsetAnimationGenerator *self, int aFlags, ChildrenInfo &arChildrenInfo) {
  int numChildren = GetNumberOfChildren(*self, aFlags);
  arChildrenInfo.m_childInfos.setSize(numChildren);
  arChildrenInfo.m_childInfos[0].m_node = self->m_generator;
  arChildrenInfo.m_childInfos[0].m_syncToParent = true;
  if (numChildren > 1) {
    arChildrenInfo.m_childInfos[1].m_node = self->m_offsetGenerator;
    arChildrenInfo.m_childInfos[1].m_syncToParent = false;
  }
}
}   // namespace ns_BSOffsetAnimationGenerator_getChildren

// @f4 0x141f70070  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:144
// src: modding community (Havok hkStringPtr, the error text the check fills)
struct OffsetGeneratorError {
    const char* text;
};

void hkStringPtr_operator_assign_char(OffsetGeneratorError* error, const char* text);  // hkStringPtr::operator=(const char*)
int hkStringPtr_getLength(const OffsetGeneratorError* error);              // hkStringPtr::getLength

// src: reasoned layout from this function: a behavior generator (its type byte at +0x43; 4 is a clip generator)
struct OffsetGeneratorNode {
    uint8_t unk00[0x43];
    uint8_t type;  // 43
};

// src: RTTI (.?AVBSOffsetAnimationGenerator@@, an hkbGenerator); fields from this function and its error strings
struct OffsetAnimationGeneratorView {
    void* vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    OffsetGeneratorNode* defaultGenerator;     // 90
    void* unk98;
    OffsetGeneratorNode* offsetClipGenerator;  // A0
    uint32_t unkA8;
    float offsetRangeStart;                    // AC
    float offsetRangeEnd;                      // B0
};

// src: RTTI (slot 13 of BSOffsetAnimationGenerator's vtable) and the strings it reports; the function's name is not
// known. Checks the generator's setup, puts the first problem into the error text, and reports whether there is none.
bool BSOffsetAnimationGenerator_isValid(OffsetAnimationGeneratorView* generator, void* context, OffsetGeneratorError& error)
{
    if (!generator->defaultGenerator) {
        hkStringPtr_operator_assign_char(&error, "Default Generator not set.");
    } else if (!generator->offsetClipGenerator) {
        hkStringPtr_operator_assign_char(&error, "BSOffsetAnimationGenerator requires an offset to function.");
    } else if (generator->offsetClipGenerator->type != 4) {
        hkStringPtr_operator_assign_char(&error, "Offset clip generator not of clip generator type.");
    } else if (generator->offsetRangeStart >= generator->offsetRangeEnd) {
        hkStringPtr_operator_assign_char(&error, "The range is not setup so that the end is greater than the start.");
    }
    return hkStringPtr_getLength(&error) == 0;
}

// @f4 0x141f700f0  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:159
namespace ns_BSOffsetAnimationGenerator_update {
extern DWORD hkMonitorStream_m_instance;
extern const char str_Et[];
extern const char str_TtBSOffsetAnimationGenerator_update[];

struct ProfilerEntry {
    const char* name;
    uint32_t unk08;
    uint32_t timestamp;
};

struct ProfilerContext {
    uint64_t unk00;
    ProfilerEntry* cursor;
    uint64_t unk10;
    ProfilerEntry* end;
};

void BSOffsetAnimationGenerator_SetupOffset(void* self, void* arg);

void BSOffsetAnimationGenerator_update(void* self, void* arContext)
{
    ProfilerContext* ctx = (ProfilerContext*)TlsGetValue(hkMonitorStream_m_instance);
    ProfilerEntry* entry = ctx->cursor;
    if (entry < ctx->end)
    {
        entry->name = str_TtBSOffsetAnimationGenerator_update;
        uint64_t stamp = __rdtsc();
        entry->unk08 = (uint32_t)stamp;
        ctx->cursor = entry + 1;
    }

    BSOffsetAnimationGenerator_SetupOffset(self, arContext);

    ctx = (ProfilerContext*)TlsGetValue(hkMonitorStream_m_instance);
    entry = ctx->cursor;
    if (entry < ctx->end)
    {
        entry->name = str_Et;
        uint64_t stamp = __rdtsc();
        entry->unk08 = (uint32_t)stamp;
        ctx->cursor = entry + 1;
    }
}
}   // namespace ns_BSOffsetAnimationGenerator_update

// @f4 0x141f70190  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:176
namespace ns_BSOffsetAnimationGenerator_generate {
struct Object;
struct Object2;
struct Object3;
struct BSOffsetAnimationGenerator;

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

struct Object3
{
    void* m0; // +0x0
};

struct BSOffsetAnimationGenerator
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0xf];
    unsigned char mc8; // +0xc8
};


extern int hkMonitorStream_m_instance;
void* hkbGeneratorOutputUtils_copyGeneratorOutput(void*, void*, Object*);
void* BSOffsetAnimationGeneratorUtils_generateInternal(void*, void*, void*, void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void BSOffsetAnimationGenerator_generate(BSOffsetAnimationGenerator* apArg1, void* apArg2, Object3* apActiveChildrenOutput, void* arOutput)
{
    Object* result = TlsGetValue(hkMonitorStream_m_instance);
    if (result->m8 < result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtBSOffsetAnimationGenerator::generate";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    if (arOutput != apActiveChildrenOutput->m0 && apActiveChildrenOutput->m0 != 0)
    {
        hkbGeneratorOutputUtils_copyGeneratorOutput(apActiveChildrenOutput->m0, arOutput, result);
    }
    BSOffsetAnimationGeneratorUtils_generateInternal(apArg1, &apArg1->mb8, &apArg1->mc8, apActiveChildrenOutput, arOutput);
    Object* result4 = TlsGetValue(hkMonitorStream_m_instance);
    if (result4->m8 < result4->m18)
    {
        Object2* value6 = result4->m8;
        result4->m8->m0 = "Et";
        value6->m8 = (int)__rdtsc();
        result4->m8 = (Object2*)&value6->m10;
    }
}
}   // namespace ns_BSOffsetAnimationGenerator_generate

// @f4 0x141f70260  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:192
class BSOffsetAnimationGenerator;

bool BSOffsetAnimationGenerator_canRecycleOutput(const BSOffsetAnimationGenerator*)
{
    return true;
}

// @f4 0x141f70270  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:199
namespace ns_BSOffsetAnimationGenerator_updateSync {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

struct hkbGeneratorSyncInfo {
    uint64_t unk00[15];
    void* unk78;
    uint64_t unk80;
    uint32_t m_playbackSpeed;
    uint16_t unk8c;
    uint8_t m_isMirrored;
};

class hkbBehaviorGraph;
struct hkbCharacter {
    void* fn[16];
    hkbBehaviorGraph* m_behaviorGraph;
};

struct hkbContext {
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

class hkbGenerator;
struct BSOffsetAnimationGenerator {
    uint64_t unk00[15];
    hkbGeneratorSyncInfo* m_syncInfo;
    uint64_t unk80[2];
    hkbGenerator* m_pDefaultGenerator;
};

extern "C" hkbGeneratorSyncInfo* hkbBehaviorGraph_getNodeClone(void* a, void* b);
extern "C" hkbGeneratorSyncInfo* hkbGeneratorSyncInfo_ctor(void* mem);
extern "C" void hkString_memCpy(hkbGeneratorSyncInfo* dst, void* src, uint32_t sz);
extern "C" void hkbGenerator_updateSync(BSOffsetAnimationGenerator* self);

void BSOffsetAnimationGenerator_updateSync(BSOffsetAnimationGenerator* self, const hkbContext& arContext) {
    void* p90 = self->m_pDefaultGenerator;
    if (p90) {
        void* key = arContext.m_rootBehavior;
        if (!key) {
            key = arContext.m_character->m_behaviorGraph;
        }
        void* src = hkbBehaviorGraph_getNodeClone(key, p90)->unk78;
        if (!self->m_syncInfo) {
            hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = r->m_heap->blockAlloc(0xa8);
            self->m_syncInfo = mem ? hkbGeneratorSyncInfo_ctor(mem) : 0;
        }
        hkbGeneratorSyncInfo* dst = self->m_syncInfo;
        hkString_memCpy(dst, src, 0xa8);
        dst->m_isMirrored = 0;
    } else {
        hkbGenerator_updateSync(self);
    }
}
}   // namespace ns_BSOffsetAnimationGenerator_updateSync

// @f4 0x141f70930  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:277
#pragma push_macro("g_vectorfConstants")
namespace ns_BSOffsetAnimationGenerator_SampleOffsetData {
#define g_vectorfConstants g_vectorfConstants_2


class hkaAnimationBinding
{
    unsigned char bindingPrefix[0x20];

public:
    hkArray<short> m_transformTrackToBoneIndices;
};

class BSOffsetAnimationGenerator
{
    unsigned char generatorFields[0xb8];
    hkArray<hkQsTransformf> m_offsetTransforms;
    hkArray<short> m_offsetBoneIndices;

    hkBool SampleOffsetData(const hkaAnimationBinding& binding, const hkaAnimation& animation, float time);
};

// src: PC_PDB_2019 0x141f70930
hkBool BSOffsetAnimationGenerator::SampleOffsetData(const hkaAnimationBinding& arBinding,
                                                    const hkaAnimation& arAnimation, float afSampleTime)
{
    arAnimation.samplePartialTracks(afSampleTime, m_offsetTransforms.getSize(), m_offsetTransforms.begin(), 0, 0);

    hkBool hasOffset(false);
    const hkBool useTrackIndices = arBinding.m_transformTrackToBoneIndices.isEmpty();
    for (int track = 0; track < m_offsetBoneIndices.getSize(); ++track) {
        if (m_offsetTransforms[track].isApproximatelyEqual(hkQsTransformf(hkQsTransformf::IDENTITY))) {
            m_offsetBoneIndices[track] = -1;
        } else {
            hasOffset = true;
            m_offsetBoneIndices[track] = useTrackIndices ? static_cast<short>(track)
                                                       : arBinding.m_transformTrackToBoneIndices[track];
        }
    }
    return hasOffset;
}
}   // namespace ns_BSOffsetAnimationGenerator_SampleOffsetData
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f70a80  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:73
namespace ns_BSOffsetAnimationGenerator_ctor_2 {

class hkbNode {
public:
    virtual void v0();

protected:
    hkbNode(const hkbNode& other);

public:
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    void* m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
};

class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
public:
    virtual void v0();

protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_partitionInfo(), m_syncInfo(0) {}

public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}
};


class BSOffsetAnimationGenerator : public hkbGenerator {
public:
    virtual void v0();

private:
    BSOffsetAnimationGenerator(const BSOffsetAnimationGenerator& arToCopy);

    hkbGenerator* m_pDefaultGenerator;
    uint64_t unk98;
    hkbGenerator* m_pOffsetClipGenerator;
    float m_fOffsetVariable;
    float m_fOffsetRangeStart;
    float m_fOffsetRangeEnd;
    hkArray<void> m_BoneOffsetA;
    hkArray<int16_t> m_BoneIndexA;
    float m_fCurrentPercentage;
    uint32_t m_iCurrentFrame;
    hkBool m_bZeroOffset;
    hkBool m_bOffsetValid;
};

// src: PC_PDB_2019 0x141f70a80
BSOffsetAnimationGenerator::BSOffsetAnimationGenerator(const BSOffsetAnimationGenerator& arToCopy)
    : hkbGenerator(arToCopy)
    , m_pDefaultGenerator(arToCopy.m_pDefaultGenerator)
    , m_pOffsetClipGenerator(arToCopy.m_pOffsetClipGenerator)
    , m_fOffsetVariable(arToCopy.m_fOffsetVariable)
    , m_fOffsetRangeStart(arToCopy.m_fOffsetRangeStart)
    , m_fOffsetRangeEnd(arToCopy.m_fOffsetRangeEnd)
    , m_BoneOffsetA()
    , m_BoneIndexA()
    , m_fCurrentPercentage(0.0f)
    , m_iCurrentFrame(0xFFFFFFFFu)
    , m_bZeroOffset(true)
    , m_bOffsetValid(false)
{
    m_userData = 0;
}
}   // namespace ns_BSOffsetAnimationGenerator_ctor_2

// @f4 0x141f70b60  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.cpp:108
// Returns 1 when the modifier's state (+0x42) is 2 or bit 0 of the flags is set, otherwise 2.
int GetNumberOfChildren(const char* object, uint8_t flags)
{
    if (object[0x42] != 2) {
        int result = 2;
        if (!(flags & 1)) {
            return result;
        }
    }
    return 1;
}

// @f4 0x141f70b80
namespace ns_BSOffsetAnimationGenerator_dtor {
// Reference: saved FNV hkxattributeholder.cpp two-array cleanup; x64 target strides 2/48 and global allocator.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void ReturnMemory(void*,unsigned);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* data;int count;unsigned capacity;void Clear(hkMemoryAllocator* allocator){count=0;if((capacity&0x80000000)==0)allocator->ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28;};
struct BSOffsetAnimationGenerator {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 m_variableBindingSet;
unsigned __int64 m_cachedBindables_m_data;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 m_userData;
unsigned __int64 m_name;
unsigned __int64 field40;
unsigned __int64 m_nodeInfo;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 m_syncInfo;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 m_pDefaultGenerator;
unsigned __int64 field98;
unsigned __int64 m_pOffsetClipGenerator;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
Array<Entry> entries;Array<unsigned short> indices;void hkbGenerator_dtor();void BSOffsetAnimationGenerator_dtor();};
void BSOffsetAnimationGenerator::BSOffsetAnimationGenerator_dtor(){indices.Clear(&hkContainerHeapAllocator_s_alloc);entries.Clear(&hkContainerHeapAllocator_s_alloc);hkbGenerator_dtor();}
}   // namespace ns_BSOffsetAnimationGenerator_dtor

// @f4 0x141f70c30  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.h:33
namespace ns_BSOffsetAnimationGenerator_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSOffsetAnimationGenerator_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSOffsetAnimationGenerator_operator_new

// @f4 0x141f70c60  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGenerator.h:33
namespace ns_BSOffsetAnimationGenerator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

// Per-thread block allocator interface.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* Allocate(int size);
    virtual void Free(void* memory, int size);
};

// Per-thread state; the heap allocator is at 0x58.
struct ThreadState
{
    uint8_t unknown00[0x58];
    hkMemoryAllocator* heap;  // 0x58
};

// Counted object header: the allocation size is recorded at 0x0a (0xffff means unknown).
struct CountedHeader
{
    void* vtable;
    uint16_t refCount;  // 0x08
    uint16_t memSize;   // 0x0a
};

// Returns a counted object's block to the thread's heap, using the recorded size when there is one.
void BSOffsetAnimationGenerator_operator_delete(void* p, size_t nbytes)
{
    CountedHeader* header = static_cast<CountedHeader*>(p);
    int blockSize = static_cast<int>(header->memSize == 0xFFFF ? nbytes : header->memSize);
    ThreadState* state = static_cast<ThreadState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    state->heap->Free(p, blockSize);
}
}   // namespace ns_BSOffsetAnimationGenerator_operator_delete

// @f4 0x141f70cb0
namespace ns_BSOffsetAnimationGenerator_scalar_deleting_dtor {
void BSOffsetAnimationGenerator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSOffsetAnimationGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSOffsetAnimationGenerator(void* object, uint32_t flags) {
    BSOffsetAnimationGenerator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 240 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSOffsetAnimationGenerator_scalar_deleting_dtor
