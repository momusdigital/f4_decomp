// Functions of Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <cstring>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x14171d6d0  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:39
struct LumHandle {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t fieldC;
    uint64_t field10;
};
LumHandle* BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator(LumHandle* handle) {
    memset(&handle->field0, 0, 4);
    handle->field10 = 0;
    handle->field8 = 0xffffffff;
    return handle;
}

// @f4 0x14171d6f0  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:45
// src: PC_PDB_2019 0x14171d6f0  BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger(float afTime, int aiEventID)
struct hkbEventBase { int m_iEventId; int m_pad; void* m_pEvent; };
struct hkbEventProperty : hkbEventBase { hkbEventProperty(int id) { m_iEventId = id; m_pEvent = 0; } };
struct BGSGamebryoSequenceTrigger {
    float m_fTime;
    hkbEventProperty m_Event;
    BGSGamebryoSequenceTrigger(float afTime, int aiEventID);
};
BGSGamebryoSequenceTrigger::BGSGamebryoSequenceTrigger(float afTime, int aiEventID)
    : m_fTime(afTime), m_Event(aiEventID) {}

// @f4 0x14171d840  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:61


struct RefSlot {
    uint32_t key;
    uint32_t pad04;
    uint32_t extra;
    uint32_t pad0c;
    hkReferencedObject* object;
};

RefSlot* BGSGamebryoSequenceTrigger_ctor_BGSGamebryoSequenceGenerator_2(RefSlot* self, const RefSlot* src)
{
    self->key = src->key;
    self->extra = src->extra;
    self->object = 0;
    hkReferencedObject* obj = src->object;
    if (obj) {
        obj->addReference();
    }
    hkReferencedObject* old = self->object;
    if (old) {
        old->removeReference();
    }
    self->object = obj;
    return self;
}

// @f4 0x14171d8e0  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:76
namespace ns_BGSGamebryoSequenceGenerator_ctor {
// src: RTTI (BGSGamebryoSequenceGenerator : hkbGenerator : hkbNode) and Havok's class shape. Constructor: the
// generator part for node type 0xf, the sequence part (+0x88, stored before the final vtable, so it is a base),
// then the playback defaults: not looping, rate 1, no events, an empty array, start time -FLT_MAX, and the node
// flags at +0x30 cleared.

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

struct SequenceData
{
    SequenceData() : sequence(0) {}

    char unk80[0x88 - 0x80];
    void* sequence;   // 88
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

struct Playback
{
    Playback() : looping(false), rate(1.0f), active(false), eventIndex(0) {}

    bool looping;                        // 00
    float rate;                          // 04
    bool active;                         // 08
    int32_t eventIndex;                  // 0c
};

struct Timing
{
    Timing() : startTime(-3.402823466e+38f), unkB4(false), unkB5(true) {}

    float startTime;                     // 00
    bool unkB4;                          // 04
    bool unkB5;                          // 05
};

// src: RTTI (BGSGamebryoSequenceGenerator)
class BGSGamebryoSequenceGenerator : public hkbGenerator, public SequenceData
{
public:
    BGSGamebryoSequenceGenerator();
    virtual ~BGSGamebryoSequenceGenerator();

    Playback playback;          // 90
    LocalHkArray<void*> events;      // a0
    Timing timing;              // b0
};

BGSGamebryoSequenceGenerator::BGSGamebryoSequenceGenerator()
    : hkbGenerator(0xf)
{
    flags = 0;
}
}   // namespace ns_BGSGamebryoSequenceGenerator_ctor

// @f4 0x14171db00  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:135
namespace ns_BGSGamebryoSequenceGenerator_generate {
extern hkVector4f g_vectorfConstants_2_m128_f32_0;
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

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  int getNumPoseLocal() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData;
    return 0;
  }
  int getNumBoneWeights() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData + 1;
    return 0;
  }
  const hkQsTransformf &getWorldFromModel() const {
    return *reinterpret_cast<const hkQsTransformf *>((&m_tracks->m_trackHeaders[0].m_dataOffset)[0] + reinterpret_cast<const char *>(m_tracks));
  }
  hkQsTransformf &accessWorldFromModel() {
    return *reinterpret_cast<hkQsTransformf *>((&m_tracks->m_trackHeaders[0].m_dataOffset)[0] + reinterpret_cast<char *>(m_tracks));
  }
  __forceinline void clearPoseData() {
    if (hasTrack(2)) {
      const int numPoseLocal = getNumPoseLocal();
      char *base = reinterpret_cast<char *>(m_tracks);
      hkQsTransformf *poseLocal = reinterpret_cast<hkQsTransformf *>(base + m_tracks->m_trackHeaders[2].m_dataOffset);
      hkString::memSet16(poseLocal, &g_vectorfConstants_2_m128_f32_0, (sizeof(hkQsTransformf) * numPoseLocal) >> 4);

      const int numBoneWeights = getNumBoneWeights();
      float *boneWeights = reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset
          + m_tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf));
      hkString::memSet4(boneWeights, 0, (sizeof(float) * numBoneWeights) >> 2);
    }
  }
};


class hkbCharacter {
public:
  char m_state[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  hkbGeneratorOutput *getGeneratorOutput() const { return m_generatorOutput; }
};

class hkbContext {
public:
  hkbCharacter *m_character;
};

class BGSGamebryoSequenceGenerator {
public:
  virtual void generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput, hkbGeneratorOutput &output,
                        hkReal timeOffset) const;
};

// src: PC_PDB_2019 0x14171db00
void BGSGamebryoSequenceGenerator::generate(const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput,
                                            hkbGeneratorOutput &output, hkReal timeOffset) const
{
  hkMonitorStream::getInstance().timer("TtBGSGamebryoSequenceGenerator::generate");
  output.accessWorldFromModel() = context.m_character->getGeneratorOutput()->getWorldFromModel();
  output.m_tracks->m_trackHeaders[0].m_onFraction = 1.0f;
  output.clearPoseData();
  hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_BGSGamebryoSequenceGenerator_generate

// @f4 0x14171dc80  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:170
namespace ns_BGSGamebryoSequenceGenerator_activate {
// src: reasoned layout: a counter at +0xb0 and a flag at +0xb4
struct BGSGamebryoSequenceGenerator {
    char unk000[0xb0];
    unsigned int m_fTime;  // b0
    bool m_bDelayedActivate;          // b4
};

// src: reasoned; clears the counter and marks the state dirty. Name unknown.
void BGSGamebryoSequenceGenerator_activate(BGSGamebryoSequenceGenerator* state)
{
    state->m_fTime = 0;
    state->m_bDelayedActivate = true;
}
}   // namespace ns_BGSGamebryoSequenceGenerator_activate

// @f4 0x14171df90  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:224
namespace ns_BGSGamebryoSequenceGenerator_deactivate {


struct BGSGamebryoSequenceTrigger
{
	uint64_t                     unk00;     // 00
	uint64_t                     unk08;     // 08
	hkRefPtr<hkReferencedObject> sequence;  // 10
};

template <class T>
inline void DestructArray(T* a_data, int a_count)
{
	for (int i = a_count - 1; i >= 0; --i)
		a_data[i].~T();
}

struct IGamebryoSequenceGeneratorHolderSingleton
{
	virtual void Unk00();
	virtual void ActivateSequenceImpl();
	virtual void OnReset(void* a_generator);  // 10
};

extern IGamebryoSequenceGeneratorHolderSingleton* IGamebryoSequenceGeneratorHolderSingleton_pInstance;

class BGSGamebryoSequenceGenerator
{
public:
	void BGSGamebryoSequenceGenerator_deactivate();

	uint8_t        unk00[0xA0];
	BGSGamebryoSequenceTrigger* m_events_m_data;           // A0
	int32_t        m_events_m_size;              // A8
	int32_t        m_events_m_capacityAndFlags;  // AC
	struct State
	{
		void Reset()
		{
			elapsed = -3.402823466e+38f;
			active = false;
		}

		float elapsed;  // 00
		bool  active;   // 04
	};
	State          state;             // B0
};

void BGSGamebryoSequenceGenerator::BGSGamebryoSequenceGenerator_deactivate()
{
	state.Reset();
	BGSGamebryoSequenceTrigger* data = m_events_m_data;
	int count = m_events_m_size;
	for (int i = count - 1; i >= 0; --i)
		data[i].~BGSGamebryoSequenceTrigger();
	m_events_m_size = 0;
	if (IGamebryoSequenceGeneratorHolderSingleton_pInstance)
		IGamebryoSequenceGeneratorHolderSingleton_pInstance->OnReset(this);
}
}   // namespace ns_BGSGamebryoSequenceGenerator_deactivate

// @f4 0x14171e070  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:156
void* hkStringPtr_operator_assign_char(void* text, const char* message);

struct Object {
    char unk00[0x88];
    void* sequence;  // 88
};

// src: a string in the executable ("m_pSequence is NULL (unset)."); validates the sequence, writing the error. Name unknown.
bool BGSGamebryoSequenceGenerator_isValid(const Object* object, void* unused, void* error)
{
    if (!object->sequence) {
        hkStringPtr_operator_assign_char(error, "m_pSequence is NULL (unset).");
        return false;
    }
    return true;
}

// @f4 0x14171e0b0  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:121
namespace ns_BGSGamebryoSequenceGenerator_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BGSGamebryoSequenceGenerator_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xb8);
    return mem ? BGSGamebryoSequenceGenerator_ctor(mem, arg) : 0;
}
}   // namespace ns_BGSGamebryoSequenceGenerator_cloneNode

// @f4 0x14171e100  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:235
struct FadeState {
    char pad[0x90];
    int8_t direction;
    char pad91[3];
    float progress;
};

inline float ClampFloat(float value, float lo, float hi)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&value), _mm_load_ss(&lo)), _mm_load_ss(&hi)));
}

// src: reasoned name (fade alpha from the direction and progress, clamped to [0,1])
float GetFadeAlpha(const FadeState* state)
{
    float alpha = 1.0f;
    switch (state->direction) {
    case 1:
        alpha = state->progress;
        break;
    case 2:
        alpha = 1.0f - state->progress;
        break;
    }
    return ClampFloat(alpha, 0.0f, 1.0f);
}

// @f4 0x14171e160  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:108
namespace ns_BGSGamebryoSequenceGenerator_ctor_2 {
extern "C" void* hkbGenerator_vftable;
extern "C" void* BGSGamebryoSequenceGenerator_vftable;
void hkbNode_ctor(void*, const void*);
void hkbGeneratorPartitionInfo_ctor(void*);

struct hkbNode {
    void* vftable;
    uint8_t pad8[0x28];
    void* m_userData;
    uint8_t pad38[0x18];

    hkbNode(const hkbNode& other)
    {
        hkbNode_ctor(this, &other);
    }
};

struct hkbGeneratorPartitionInfo {
    uint8_t data[0x28];

    hkbGeneratorPartitionInfo(int)
    {
        hkbGeneratorPartitionInfo_ctor(this);
    }
};

class hkbGeneratorSyncInfo;
struct hkbGenerator : hkbNode {
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    uint8_t pad80[0x8];

    hkbGenerator(const hkbGenerator& other)
        : hkbNode(other)
        , m_partitionInfo((vftable = &hkbGenerator_vftable, 0))
    {
        m_syncInfo = 0;
    }
};

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct BGSGamebryoSequenceGenerator : hkbGenerator {
    char* m_pSequence;
    int8_t m_eBlendModeFunction;
    float m_fPercent;
    int8_t m_eUseTimePercentage;
    float m_fTimePercent;
    hkArray m_events;
    float m_fTime;
    uint8_t m_bDelayedActivate;
    uint8_t m_bLooping;

    BGSGamebryoSequenceGenerator(const BGSGamebryoSequenceGenerator& arCopy);
};

BGSGamebryoSequenceGenerator::BGSGamebryoSequenceGenerator(const BGSGamebryoSequenceGenerator& arCopy)
    : hkbGenerator(arCopy)
    , m_pSequence((vftable = &BGSGamebryoSequenceGenerator_vftable, arCopy.m_pSequence))
    , m_eBlendModeFunction(arCopy.m_eBlendModeFunction)
    , m_fPercent(arCopy.m_fPercent)
    , m_eUseTimePercentage(arCopy.m_eUseTimePercentage)
    , m_fTimePercent(arCopy.m_fTimePercent)
    , m_events()
    , m_fTime(arCopy.m_fTime)
    , m_bDelayedActivate(0)
    , m_bLooping(1)
{
    m_userData = 0;
}
}   // namespace ns_BGSGamebryoSequenceGenerator_ctor_2

// @f4 0x14171e220  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_BGSGamebryoSequenceTrigger {




// class key unknown (no RTTI)
class BGSGamebryoSequenceTrigger {
public:
    uint8_t pad00[0x10];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = n - 1; i >= 0; i--) {
            t[i].~T();
        }
    }
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<BGSGamebryoSequenceTrigger>(BGSGamebryoSequenceTrigger* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].~BGSGamebryoSequenceTrigger();
    }
}
}   // namespace ns_hkArrayUtil_destruct_BGSGamebryoSequenceTrigger

// @f4 0x14171e340  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_BGSGamebryoSequenceTrigger_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x14171e340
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void getClassType();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem
{
	char m_head[16];
	hkReferencedObject* m_ref;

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

// src: PC_PDB_2019 0x14171e340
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
}   // namespace ns_hkArray_BGSGamebryoSequenceTrigger_hkContainerHeapAllocator_dtor

// @f4 0x14171e420  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.h:64
namespace ns_BGSGamebryoSequenceGenerator_operator_new {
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
void* BGSGamebryoSequenceGenerator_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BGSGamebryoSequenceGenerator_operator_new

// @f4 0x14171e450  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.h:64
namespace ns_BGSGamebryoSequenceGenerator_operator_delete {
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




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BGSGamebryoSequenceGenerator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BGSGamebryoSequenceGenerator_operator_delete

// @f4 0x14171e4a0  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.h:30
namespace ns_BGSGamebryoSequenceTrigger_operator_delete {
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




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void BGSGamebryoSequenceTrigger_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_BGSGamebryoSequenceTrigger_operator_delete

// @f4 0x14171e510
namespace ns_BGSGamebryoSequenceGenerator_scalar_deleting_dtor {
void BGSGamebryoSequenceGenerator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BGSGamebryoSequenceGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSGamebryoSequenceGenerator(void* object, uint32_t flags) {
    BGSGamebryoSequenceGenerator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 184 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BGSGamebryoSequenceGenerator_scalar_deleting_dtor

// @f4 0x14171e570
namespace ns_BGSGamebryoSequenceTrigger_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

union ReferenceState {
    long packed;
    struct {
        unsigned long references : 16;
        unsigned long sizeAndFlags : 16;
    };
};

struct CountedObject;
typedef void (*ReleaseMethod)(CountedObject*);
struct CountedObject {
    ReleaseMethod* methods;
    ReferenceState state;
};

struct ThreadAllocator;
typedef void (*FreeBlockMethod)(ThreadAllocator*, void*, int);
struct ThreadAllocator {
    FreeBlockMethod* methods;
};

// src: Reasoned from the reference release and optional 24-byte block deallocation.
void* DestroyCountedObjectHolder(void* holder, unsigned flags) {
    CountedObject*& object = *reinterpret_cast<CountedObject**>(
        static_cast<char*>(holder) + 16);
    CountedObject* target = object;
    if (target && target->state.sizeAndFlags) {
        long before;
        ReferenceState after;

        do {
            before = target->state.packed;
            after.packed = before;
            --after.references;
        } while (_InterlockedCompareExchange(&target->state.packed, after.packed, before) != before);
        if (after.references == 0)
            target->methods[3](target);
    }
    object = 0;
    if ((flags & 1) && holder) {
        char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        ThreadAllocator* allocator = *reinterpret_cast<ThreadAllocator**>(router + 0x58);
        allocator->methods[2](allocator, holder, 24);
    }
    return holder;
}
}   // namespace ns_BGSGamebryoSequenceTrigger_scalar_deleting_dtor

// @f4 0x14171e610  Havok/behavior/custom/generator/gamebryosequence/IGamebryoSequenceGeneratorHolderSingleton.h:41
namespace ns_IGamebryoSequenceGeneratorHolderSingleton_ActivateSequence {
class IGamebryoSequenceGeneratorHolderSingleton;

class IGamebryoSequenceGeneratorHolderSingleton
{

public:
	virtual void V0();
	virtual unsigned char ActivateSequenceImpl(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};

extern IGamebryoSequenceGeneratorHolderSingleton* IGamebryoSequenceGeneratorHolderSingleton_pInstance;

unsigned char IGamebryoSequenceGeneratorHolderSingleton_ActivateSequence(unsigned __int64 arRootGraphC, unsigned __int64 arGamebryoSequenceGenerator, unsigned __int64 arfSequenceLength, unsigned __int64 arEventA)
{
	IGamebryoSequenceGeneratorHolderSingleton* v0 = IGamebryoSequenceGeneratorHolderSingleton_pInstance;
	if (v0)
	{
	unsigned char r0 = v0->ActivateSequenceImpl(arRootGraphC, arGamebryoSequenceGenerator, arfSequenceLength, arEventA);
	return (unsigned char)r0;
	}
	return 0;
}
}   // namespace ns_IGamebryoSequenceGeneratorHolderSingleton_ActivateSequence

// @f4 0x14171e6b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_BGSGamebryoSequenceTrigger_clearAndDeallocate {
// src: PC_PDB_2019 0x14171e6b0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


class BGSGamebryoSequenceTrigger
{
public:
	char m_pad0[0x10];
	hkReferencedObject* m_pSequence;

	~BGSGamebryoSequenceTrigger()
	{
		if (m_pSequence != 0)
			m_pSequence->removeReference();
		m_pSequence = 0;
	}
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14171e6b0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<BGSGamebryoSequenceTrigger>;
}   // namespace ns_hkArrayBase_BGSGamebryoSequenceTrigger_clearAndDeallocate

// @f4 0x14171e790  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.h:115
class BGSGamebryoSequenceGenerator;

bool BGSGamebryoSequenceGenerator_canRecycleOutput(const BGSGamebryoSequenceGenerator*)
{
    return true;
}

// @f4 0x14171e7a0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_BGSGamebryoSequenceTrigger_clear {




// class key unknown (no RTTI)
class BGSGamebryoSequenceTrigger {
public:
    uint8_t pad00[0x10];  // src: reasoned (the pointer's offset)
    hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}



// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<BGSGamebryoSequenceTrigger>::clear()
{
    BGSGamebryoSequenceTrigger* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~BGSGamebryoSequenceTrigger();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_BGSGamebryoSequenceTrigger_clear

// @f4 0x14171e850  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_BGSGamebryoSequenceTrigger {
// src: PC_PDB_2019 0x14171e850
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
	char m_head[16];
	hkReferencedObject* m_ref;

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

// src: PC_PDB_2019 0x14171e850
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
}   // namespace ns_hkArray_clearAndDeallocate_BGSGamebryoSequenceTrigger

// @f4 0x14171e920  Havok/behavior/behavior/generator/hkbGeneratorOutput.inl:440
namespace ns_hkbGeneratorOutput_clearPoseData {
extern hkVector4f g_vectorfConstants_2_m128_f32_0;

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  int getNumPoseLocal() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData;
    return 0;
  }
  int getNumBoneWeights() const {
    if (hasTrack(2)) return m_tracks->m_trackHeaders[2].m_numData + 1;
    return 0;
  }
  void clearPoseData();
};

// src: PC_PDB_2019 0x14171e920
void hkbGeneratorOutput::clearPoseData()
{
  if (hasTrack(2)) {
    const int numPoseLocal = getNumPoseLocal();
    char *base = reinterpret_cast<char *>(m_tracks);
    hkQsTransformf *poseLocal = reinterpret_cast<hkQsTransformf *>(base + m_tracks->m_trackHeaders[2].m_dataOffset);
    hkString::memSet16(poseLocal, &g_vectorfConstants_2_m128_f32_0, (sizeof(hkQsTransformf) * numPoseLocal) >> 4);

    const int numBoneWeights = getNumBoneWeights();
    float *boneWeights = reinterpret_cast<float *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset
        + m_tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf));
    hkString::memSet4(boneWeights, 0, (sizeof(float) * numBoneWeights) >> 2);
  }
}
}   // namespace ns_hkbGeneratorOutput_clearPoseData

// @f4 0x14171ea10  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.h:120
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
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unka0;
    unsigned int unka4;
    unsigned int unka8;
    unsigned int unkac;
    float value;
};
void BGSGamebryoSequenceGenerator_setLocalTime(Record* record, unsigned int context, float value)
{
    record->value = value;
}
