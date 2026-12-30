// Functions of Havok/cloth/cloth/world/hclWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "shared/MessageObject.h"
#include "havok_base.h"
#include "shared/hclCollidable.h"
#include "types/hclAction.h"
#include "types/hclTransformSet.h"
#include "shared/hclOperator.h"
#include "types/hclClothInstance.h"
#include "enums/hkJobType.h"

// @f4 0x141dced60  Havok/cloth/cloth/world/hclWorld.cpp:54
// A small object whose first byte is a flag.
struct FlagByte
{
    unsigned char flag;
};

// src: reasoned name (sets the flag and returns the object).
FlagByte* hclWorld_Options_ctor(FlagByte* self)
{
    self->flag = 1;
    return self;
}

// @f4 0x141dcf0e0  Havok/cloth/cloth/world/hclWorld.cpp:118
namespace ns_hclWorld_registerWithJobQueue {
class hkJobQueue;

struct hkJobHandlerFuncs {
    void* m_processJobFuncs;
    uint32_t m_numProcessJobFuncs;
    void* m_popJobFunc;
    void* m_finishJobFunc;
};

union Storage {
    MessageObject object;
    hkJobHandlerFuncs state;
};

extern uint32_t str_Passing_NULL_job_queue_to_hclWorld_regis;
extern void* s_clothProcessFuncs;
extern void* s_clothProcessFuncs_1;
extern uint8_t finishClothJob;

void hkErrStream_ctor(MessageObject* obj, char* buffer, uint32_t size);
void hkOstream_operator_shl_char_2(MessageObject* obj, uint32_t* data);
void hkError_messageWarning(uint32_t code, char* buffer, const char* file, uint32_t line);
void hkErrStream_dtor(MessageObject* obj);
void popClothJob();
void hclFullClothJobCpu();
void hclOperatorSequenceJobCpu();
void hkJobQueue_registerJobHandler(void* arg, uint32_t size, hkJobHandlerFuncs state);

void hclWorld_registerWithJobQueue(hkJobQueue* jobQueue)
{
    Storage storage;

    if (jobQueue == 0) {
        char assertBuf[512];
        hkErrStream_ctor(&storage.object, assertBuf, 512);
        hkOstream_operator_shl_char_2(&storage.object, &str_Passing_NULL_job_queue_to_hclWorld_regis);
        hkError_messageWarning(0x7ffecf64, assertBuf, "World\\hclWorld.cpp", 0x79);
        hkErrStream_dtor(&storage.object);
    } else {
        storage.state.m_numProcessJobFuncs = 2;
        storage.state.m_finishJobFunc = &finishClothJob;
        storage.state.m_popJobFunc = popClothJob;
        storage.state.m_processJobFuncs = &s_clothProcessFuncs;

        s_clothProcessFuncs = hclFullClothJobCpu;
        s_clothProcessFuncs_1 = hclOperatorSequenceJobCpu;

        hkJobQueue_registerJobHandler(jobQueue, HK_JOB_TYPE_CLOTH, storage.state);
    }
}
}   // namespace ns_hclWorld_registerWithJobQueue

// @f4 0x141dcf1c0  Havok/cloth/cloth/world/hclWorld.cpp:587
namespace ns_hclWorld_addClothInstance {
class hclCollidable;
class hclAction;
class hclSimClothInstance { public: const hkArray<hclCollidable*>& getCollidables() const { return *reinterpret_cast<const hkArray<hclCollidable*>*>(this+0xd0); } };
class hclClothInstance : public hkReferencedObject { public: const void* m_clothData; unsigned m_currentState; float m_stateTiming; hkArray<hclSimClothInstance*> m_simClothInstances; };
class hclWorldListener { public: virtual ~hclWorldListener(); virtual void clothInstanceAdded(hclClothInstance*)=0; virtual void clothInstanceRemoved(hclClothInstance*)=0; virtual void collidableAdded(hclCollidable*)=0; };
class hclWorld : public hkReferencedObject {
    hkArray<hclClothInstance*> m_clothInstances;
    hkArray<const hclCollidable*> m_worldCollidables;
    hkArray<const hclAction*> m_actions;
    hkArray<hclWorldListener*> m_worldListeners;
public: void addClothInstance(hclClothInstance*);
};
// src: PC_PDB_2019 0x141dcf1c0
void hclWorld::addClothInstance(hclClothInstance* clothInstance) {
    clothInstance->addReference();
    m_clothInstances.pushBack(clothInstance);
    for (int i=0;i<clothInstance->m_simClothInstances.getSize();++i) {
        const hclSimClothInstance* sim=clothInstance->m_simClothInstances[i];
        for (int j=0;j<sim->getCollidables().getSize();++j)
            for (int k=0;k<m_worldListeners.getSize();++k)
                m_worldListeners[k]->collidableAdded(sim->getCollidables()[j]);
    }
    for (int i=0;i<m_worldListeners.getSize();++i)
        m_worldListeners[i]->clothInstanceAdded(clothInstance);
}
}   // namespace ns_hclWorld_addClothInstance

// @f4 0x141dcf340  Havok/cloth/cloth/world/hclWorld.cpp:612
namespace ns_hclWorld_removeClothInstance {
class hclClothData;
class hclBuffer;

class hclSimClothInstance : public hkReferencedObject
{
public:
    uint64_t m_simClothData;
    uint64_t m_particlePositions_m_data;
    uint64_t unk20;
    uint64_t m_particlePositionsPrevious_m_data;
    uint64_t unk30;
    uint64_t m_particleNormals_m_data;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t m_constraintInstanceDatas_m_data;
    uint64_t unkb8;
    uint64_t m_antiPinchConstraintInstanceDatas_m_data;
    uint64_t unkc8;
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_collidables;  // +0xd0
};

class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;
    hkUint32 m_currentState;
    hkReal m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
};

class hclWorldListener
{
public:
    virtual ~hclWorldListener();
    virtual void clothInstanceAddedCallback(hclClothInstance* clothInstance);
    virtual void clothInstanceRemovedCallback(hclClothInstance* clothInstance);
    virtual void collidableAddedCallback(const hclCollidable* collidable);
    virtual void collidableRemovedCallback(const hclCollidable* collidable);
};

class hclWorld : public hkReferencedObject
{
public:
    void removeClothInstance(hclClothInstance* clothInstance);

    hkArray<hclClothInstance*, hkContainerHeapAllocator> m_clothInstances;
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_worldCollidables;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
    hkArray<hclWorldListener*, hkContainerHeapAllocator> m_worldListeners;
};

// src: PC_PDB_2019 0x141dcf340
void hclWorld::removeClothInstance(hclClothInstance* clothInstance)
{
    const int index = m_clothInstances.indexOf(clothInstance);
    m_clothInstances.removeAt(index);

    for (int i = 0; i < m_worldListeners.getSize(); i++)
    {
        m_worldListeners[i]->clothInstanceRemovedCallback(clothInstance);
    }

    for (int s = 0; s < clothInstance->m_simClothInstances.getSize(); s++)
    {
        hclSimClothInstance* simClothInstance = clothInstance->m_simClothInstances[s];
        for (int c = 0; c < simClothInstance->m_collidables.getSize(); c++)
        {
            for (int i = 0; i < m_worldListeners.getSize(); i++)
            {
                m_worldListeners[i]->collidableRemovedCallback(simClothInstance->m_collidables[c]);
            }
        }
    }

    clothInstance->removeReference();
}
}   // namespace ns_hclWorld_removeClothInstance

// @f4 0x141dcf4f0  Havok/cloth/cloth/world/hclWorld.cpp:639
namespace ns_hclWorld_registerWorldCollidable {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(hkContainerHeapAllocator* a_allocator, void* a_array, int a_elementSize);

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum { CAPACITY_MASK = 0x3FFFFFFF };

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	int indexOf(const T& a_value) const
	{
		for (int i = 0; i < m_size; ++i) {
			if (m_data[i] == a_value) {
				return i;
			}
		}
		return -1;
	}

	void pushBack(const T& a_value)
	{
		if (m_size == getCapacity()) {
			hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(T));
		}
		m_data[m_size] = a_value;
		m_size++;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

class hclWorldListener
{
public:
	virtual ~hclWorldListener();
	virtual void clothAddedCallback();
	virtual void clothRemovedCallback();
	virtual void objectAdded(hkReferencedObject* a_object);
};

class hclWorld
{
public:
	virtual ~hclWorld();

	void hclWorld_registerWorldCollidable(hkReferencedObject* a_object);

	uint64_t unk08;                         // 08
	uint64_t unk10;                         // 10
	uint64_t unk18;                         // 18
	hkArray<hkReferencedObject*> m_objects;  // 20
	uint64_t unk30;                         // 30
	uint64_t unk38;                         // 38
	hkArray<hclWorldListener*> m_listeners;  // 40
};

void hclWorld::hclWorld_registerWorldCollidable(hkReferencedObject* collidable)
{
	if (m_objects.indexOf(collidable) >= 0) {
		return;
	}
	collidable->addReference();
	m_objects.pushBack(collidable);
	for (int i = 0; i < m_listeners.m_size; ++i) {
		m_listeners.m_data[i]->objectAdded(collidable);
	}
}
}   // namespace ns_hclWorld_registerWorldCollidable

// @f4 0x141dcf5e0  Havok/cloth/cloth/world/hclWorld.cpp:653
namespace ns_hclWorld_unregisterWorldCollidable {
// A reference-counted object: the word at 08 holds the reference count (low half) and the memory size (high half);
// objects with no memory size are not counted.
struct hclCollidable {
    virtual ~hclCollidable();
    virtual void unk08();
    virtual void getClassType();
    virtual void DeleteThis();  // 18

    union RefWord {
        uint32_t raw;
        struct {
            uint32_t referenceCount : 16;
            uint32_t memSize : 16;
        } bits;
    };

    void RemoveReference()
    {
        if (refWord.bits.memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = static_cast<long>(refWord.raw);
                RefWord word;
                word.raw = static_cast<uint32_t>(oldValue);
                word.bits.referenceCount = word.bits.referenceCount - 1;
                newValue = static_cast<long>(word.raw);
            } while (_InterlockedCompareExchange(&refWord.raw, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                DeleteThis();
            }
        }
    }

    RefWord refWord;  // 08
};

// Told about every entry its owner drops.
struct hclWorldListener {
    virtual ~hclWorldListener();
    virtual void clothAddedCallback();
    virtual void clothRemovedCallback();
    virtual void OnEntryAdded(hclCollidable* entry);    // 18
    virtual void OnEntryRemoved(hclCollidable* entry);  // 20
};

// A growable array: data, size, and the capacity with two flag bits on top.
template <typename T>
struct PointerArray {
    T* data;                   // 00
    int32_t size;              // 08
    int32_t capacityAndFlags;  // 0C

    int32_t IndexOf(const T& item, int32_t start = 0, int32_t end = -1) const
    {
        if (end < 0) {
            end = size;
        }
        for (int32_t i = start; i < end; ++i) {
            if (data[i] == item) {
                return i;
            }
        }
        return -1;
    }

    // Removes the element at index; the last element takes its place.
    void RemoveAt(int32_t index)
    {
        --size;
        if (size != index) {
            CopyOne(data + index, data + size);
        }
    }

    static void CopyOne(void* dst, const void* src)
    {
        const uint64_t* from = static_cast<const uint64_t*>(src);
        uint64_t* to = static_cast<uint64_t*>(dst);
        for (int32_t i = 0; i < 1; ++i) {
            to[i] = from[i];
        }
    }
};

struct hclWorld {
    void* unk00;                            // 00
    void* unk08;                            // 08
    void* unk10;                            // 10
    void* unk18;                            // 18
    PointerArray<hclCollidable*> entries;    // 20
    void* unk30;                            // 30
    void* unk38;                            // 38
    PointerArray<hclWorldListener*> listeners; // 40

    void hclWorld_unregisterWorldCollidable(hclCollidable* entry);
};

// Drops the entry (the last one takes its slot), tells every listener, then releases the owner's reference.
void hclWorld::hclWorld_unregisterWorldCollidable(hclCollidable* collidable)
{
    int32_t index = entries.IndexOf(collidable);
    if (index >= 0) {
        entries.RemoveAt(index);
        for (int32_t i = 0; i < listeners.size; ++i) {
            listeners.data[i]->OnEntryRemoved(collidable);
        }
        collidable->RemoveReference();
    }
}
}   // namespace ns_hclWorld_unregisterWorldCollidable

// @f4 0x141dcf6e0  Havok/cloth/cloth/world/hclWorld.cpp:518
namespace ns_hclWorld_addClothJobs {
class hkJobQueue;
struct Object;
struct Object2;
struct hclWorld;
struct hclWorldListener;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    const char* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct hclWorld
{
    uint8_t pad0[0x40];
    void* m40;
    int m48;
    void addClothJobs(hkJobQueue* apArg2, int apArg3, float apArg4, void* apArg5, void* apArg6);
};

struct hclWorldListener
{
    virtual void vf0();
    virtual void clothAddedCallback();
    virtual void clothRemovedCallback();
    virtual void collidableAddedCallback();
    virtual void collidableRemovedCallback();
    virtual void* preSimulationCallback(void*, float);
};

extern int hkMonitorStream_m_instance;
extern unsigned char str_Et[];
extern unsigned char str_TtAdd_Cloth_Jobs[];
extern unsigned char str_TtPre_Simulation_Callbacks[];
extern unsigned char str_TtInitialize_Step[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

void hclWorld_allocateBuffers(hclWorld*, void*, int);
void hclWorld_fullClothInitStep(hclWorld*, void*, float, bool, void*, void*);

void hclWorld::addClothJobs(hkJobQueue* jobQueue, int maxNumThreads, float timestep, void* buffer, void* apOUTJobA)
{
    Object* result = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if (result->m8 < result->m18)
    {
        Object2* value2 = result->m8;
        (&value2->m0)[0] = (const char*)str_TtAdd_Cloth_Jobs;
        (&value2->m8)[0] = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    hclWorld_allocateBuffers(this, buffer, maxNumThreads);
    Object* result3 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if (result3->m8 < result3->m18)
    {
        Object2* value5 = result3->m8;
        (&value5->m0)[0] = (const char*)str_TtPre_Simulation_Callbacks;
        (&value5->m8)[0] = (int)__rdtsc();
        result3->m8 = (Object2*)&value5->m10;
    }
    int i = 0;
    if (m48 > i)
    {
        uint8_t* offset = 0;
        do
        {
            hclWorldListener* sub = (hclWorldListener*)(*(void**)((uint8_t*)m40 + (uint64_t)(intptr_t)offset));
            sub->preSimulationCallback(this, timestep);
            offset = offset + 8;
            i = i + 1;
        } while (i < m48);
    }
    Object* result5 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    const char* et = (const char*)str_Et;
    if (result5->m8 < result5->m18)
    {
        Object2* value12 = result5->m8;
        (&value12->m0)[0] = et;
        (&value12->m8)[0] = (int)__rdtsc();
        result5->m8 = (Object2*)&value12->m10;
    }
    Object* result6 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if (result6->m8 < result6->m18)
    {
        Object2* value14 = result6->m8;
        (&value14->m0)[0] = (const char*)str_TtInitialize_Step;
        (&value14->m8)[0] = (int)__rdtsc();
        result6->m8 = (Object2*)&value14->m10;
    }
    hclWorld_fullClothInitStep(this, jobQueue, timestep, false, buffer, apOUTJobA);
    Object* result7 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if (result7->m8 < result7->m18)
    {
        Object2* value16 = result7->m8;
        (&value16->m0)[0] = et;
        (&value16->m8)[0] = (int)__rdtsc();
        result7->m8 = (Object2*)&value16->m10;
    }
    Object* result8 = (Object*)TlsGetValue((unsigned long)hkMonitorStream_m_instance);
    if (result8->m8 < result8->m18)
    {
        Object2* value18 = result8->m8;
        (&value18->m0)[0] = et;
        (&value18->m8)[0] = (int)__rdtsc();
        result8->m8 = (Object2*)&value18->m10;
    }
}
}   // namespace ns_hclWorld_addClothJobs

// @f4 0x141dcf8e0  Havok/cloth/cloth/world/hclWorld.cpp:552
namespace ns_hclWorld_addValidClothJobs {
class hkJobQueue;
extern "C" {
extern uint32_t hkMonitorStream_m_instance;
extern const char str_Et[];
extern const char str_TtAdd_Cloth_Jobs[];
extern const char str_TtPre_Simulation_Callbacks[];
extern const char str_TtInitialize_Step[];
extern void* (*imp_TlsGetValue)(uint32_t index);
}

struct TraceEntry
{
    const char* name;
    uint32_t stamp;
};

struct TraceBuffer
{
    void* unk00;
    TraceEntry* cursor;
    void* unk10;
    TraceEntry* limit;
};

static inline void AddTrace(const char* name)
{
    TraceBuffer* buffer = (TraceBuffer*)imp_TlsGetValue(hkMonitorStream_m_instance);
    TraceEntry* entry = buffer->cursor;
    if (entry < buffer->limit)
    {
        entry->name = name;
        entry->stamp = (uint32_t)__rdtsc();
        buffer->cursor = entry + 1;
    }
}

static inline void AddTraceMid(const char* name)
{
    TraceBuffer* buffer = (TraceBuffer*)imp_TlsGetValue(hkMonitorStream_m_instance);
    TraceEntry* entry = buffer->cursor;
    if (entry < buffer->limit)
    {
        entry->name = name;
        uint32_t stamp = (uint32_t)__rdtsc();
        entry->stamp = stamp;
        buffer->cursor = entry + 1;
    }
}

struct hclWorld;

struct hclWorldListener
{
    virtual void unk00();
    virtual void clothAddedCallback();
    virtual void clothRemovedCallback();
    virtual void collidableAddedCallback();
    virtual void collidableRemovedCallback();
    virtual void preSimulationCallback(hclWorld* world, float value);
};

struct hclWorld
{
    uint8_t unk00[0x40];
    hclWorldListener** jobs;
    int32_t jobCount;
    void addValidClothJobs(hkJobQueue* queue, int32_t count, float value, void* context);
};

extern "C" void hclWorld_allocateBuffers(hclWorld* world, void* context, int32_t count);
extern "C" void hclWorld_fullClothInitStep(hclWorld* world, void* queue, float value, bool flag, void* context, void* array);

void hclWorld::addValidClothJobs(hkJobQueue* jobQueue, int32_t maxNumThreads, float timestep, void* buffer)
{
    AddTrace(str_TtAdd_Cloth_Jobs);
    hclWorld_allocateBuffers(this, buffer, maxNumThreads);
    AddTrace(str_TtPre_Simulation_Callbacks);

    for (int32_t i = 0; i < jobCount; ++i)
        jobs[i]->preSimulationCallback(this, timestep);

    const char* repeatedName = str_Et;
    AddTraceMid(repeatedName);
    AddTrace(str_TtInitialize_Step);
    hclWorld_fullClothInitStep(this, jobQueue, timestep, true, buffer, 0);
    AddTrace(repeatedName);
    AddTrace(repeatedName);
}
}   // namespace ns_hclWorld_addValidClothJobs

// @f4 0x141dcfae0  Havok/cloth/cloth/world/hclWorld.cpp:443
namespace ns_hclWorld_stepSingleThreaded {
// Steps every cloth instance of the world on the calling thread: pre-simulate callbacks, then for each instance
// whose current state has operators, run the pre-execute step, every operator and the post-execute step, with
// Havok timer marks around each phase; finishes with the post-simulate callback.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMonitorStream_m_instance;     // thread slot of the monitor stream
extern const char str_Ot[];      // timer label of the per-instance begin mark
extern const char str_Et[];      // timer end label

struct TimerEvent
{
    const char* label;
    uint32_t cycle;

    void SetTime() { cycle = static_cast<uint32_t>(__rdtsc()); }
};

struct ObjectTimerEvent : TimerEvent
{
    uintptr_t object;
};

struct MonitorStream
{
    char* start;
    char* next;
    char* end;
    char* limit;

    bool MemoryAvailable() const { return next < limit; }
    char* GetEnd() const { return next; }
    void SetEnd(char* position) { next = position; }

    static MonitorStream* Get() { return static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void Mark(const char* label)
    {
        if (MemoryAvailable()) {
            TimerEvent* event = reinterpret_cast<TimerEvent*>(GetEnd());
            event->label = label;
            event->SetTime();
            SetEnd(reinterpret_cast<char*>(event + 1));
        }
    }
};

struct hclWorld;
struct hclClothInstance;

struct hclClothState
{
    char data00[0x18];
    int32_t* operatorIndices;   // 0x18
    int32_t operatorCount;      // 0x20
};

struct hclClothData
{
    char data00[0x10];
    uintptr_t name;             // 0x10 string pointer, low bit flags ownership
    char data18[0x30];
    hclOperator** operators;    // 0x48
    int32_t operatorCount;      // 0x50
    hclClothState** states;     // 0x58
};

struct hclOperatorExecutionData
{
    float timestep;                 // 0x00
    hclWorld* world;                // 0x08
    hclClothInstance* instance;     // 0x10
    void* buffer;                   // 0x18
    bool simulateOnly;              // 0x20
    int32_t operatorOffset;         // 0x24
};

struct hclOperatorDispatcher
{
    static void _dispatchCpu(const hclOperator* op, const hclOperatorExecutionData& data);
};

struct hclClothInstance
{
    void* vtable;                   // 0x00
    uint64_t data08;                // 0x08
    hclClothData* clothData;        // 0x10
    int32_t currentState;           // 0x18

    void _preExecuteCloth(hclOperatorExecutionData& data);   // pre-execute
    void _postExecuteCloth(hclOperatorExecutionData& data);   // post-execute
};

struct hclWorldListener
{
    virtual ~hclWorldListener();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void PreSimulate(hclWorld* world, float timestep);
};

struct hclWorld
{
    void* vtable;                           // 0x00
    uint64_t data08;                        // 0x08
    hclClothInstance** instances;           // 0x10
    int32_t instanceCount;                  // 0x18
    char data1c[0x24];
    hclWorldListener** listeners;       // 0x40
    int32_t listenerCount;                  // 0x48
    char data4c[0x4d];
    bool simulateOnly;                      // 0x99

    void hclWorld_allocateBuffers(void* buffer, int32_t threadCount);   // allocate buffers
    void* _getNextAvailableBuffer();                                  // next available buffer
    void hclWorld_firePostSimulateCallback(float timestep);                     // fire post-simulate callback
    void stepSingleThreaded(float timestep, void* buffer);
};

void hclWorld::stepSingleThreaded(float timestep, void* buffer)
{
    hclWorld_allocateBuffers(buffer, 1);
    for (int32_t i = 0; i < listenerCount; ++i)
        listeners[i]->PreSimulate(this, timestep);

    const int32_t count = instanceCount;
    for (int64_t index = 0; index < count; ++index) {
        hclClothInstance* instance = instances[index];
        if (instance->clothData->states[instance->currentState]->operatorCount == 0)
            continue;

        hclOperatorExecutionData runtimeData;
        runtimeData.timestep = timestep;
        runtimeData.operatorOffset = 0;
        runtimeData.instance = instance;
        runtimeData.world = this;
        runtimeData.buffer = _getNextAvailableBuffer();
        runtimeData.simulateOnly = simulateOnly;

        hclClothData* cloth = instance->clothData;
        const hclClothState* state = cloth->states[instance->currentState];
        if (MonitorStream::Get()->MemoryAvailable()) {
            ObjectTimerEvent* event = reinterpret_cast<ObjectTimerEvent*>(MonitorStream::Get()->GetEnd());
            event->label = str_Ot;
            event->object = instance->clothData->name & ~static_cast<uintptr_t>(1);
            const uint64_t ticks = __rdtsc();
            const unsigned long slot = hkMonitorStream_m_instance;
            event->cycle = static_cast<uint32_t>(ticks);
            static_cast<MonitorStream*>(TlsGetValue(slot))->SetEnd(reinterpret_cast<char*>(event + 1));
        }
        instance->_preExecuteCloth(runtimeData);

        MonitorStream::Get()->Mark("TtExecute Operators");
        for (int32_t op = 0; op < state->operatorCount; ++op)
            hclOperatorDispatcher::_dispatchCpu(cloth->operators[state->operatorIndices[op]], runtimeData);
        MonitorStream* stream = MonitorStream::Get();
        if (stream->MemoryAvailable()) {
            TimerEvent* event = reinterpret_cast<TimerEvent*>(stream->GetEnd());
            event->label = str_Et;
            const uint32_t cycle = static_cast<uint32_t>(__rdtsc());
            stream->SetEnd(reinterpret_cast<char*>(event + 1));
            event->cycle = cycle;
        }

        instance->_postExecuteCloth(runtimeData);
        MonitorStream::Get()->Mark(str_Et);
    }
    return hclWorld_firePostSimulateCallback(timestep);
}
}   // namespace ns_hclWorld_stepSingleThreaded

// @f4 0x141dcfd70  Havok/cloth/cloth/world/hclWorld.cpp:504
void hclWorld_addClothJobs();

void hclWorld_startStepMultiThreaded(void)
{
    hclWorld_addClothJobs();
    return;
}

// @f4 0x141dcfd80  Havok/cloth/cloth/world/hclWorld.cpp:511
void hclWorld_firePostSimulateCallback();

void hclWorld_finishStepMultiThreaded(void)
{
    hclWorld_firePostSimulateCallback();
    return;
}

// @f4 0x141dcfd90  Havok/cloth/cloth/world/hclWorld.cpp:221
namespace ns_hclWorld_calcStepBufferSize {
// The cloth world.  src: Havok (hclWorld)
class hclWorld {
public:
    int calcStepBufferSize(int numThreads);

    // hclWorld::_calcBufferStrategy  // src: modding community (Buffout 4 PDB)
    void _calcBufferStrategy(int numThreads, bool& singleBuffer, uint32_t& bufferSize);
};

// The buffer size a step needs.  src: modding community (Buffout 4 PDB, name); body src: reasoned
int hclWorld::calcStepBufferSize(int maxNumberThreads)
{
    bool dummy;
    uint32_t totalBufferSize;
    _calcBufferStrategy(maxNumberThreads, dummy, totalBufferSize);
    return totalBufferSize;
}
}   // namespace ns_hclWorld_calcStepBufferSize

// @f4 0x141dcfdc0  Havok/cloth/cloth/world/hclWorld.cpp:669
namespace ns_hclWorld_addWorldListener {
class hclWorldListener;
struct PushArray {
    void** data;
    int32_t count;
    uint32_t capacity;
};

struct hclWorld {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    PushArray arr;
    void addWorldListener(hclWorldListener* value);
};

extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" char hkContainerHeapAllocator_s_alloc;

void hclWorld::addWorldListener(hclWorldListener* worldListener) {
    PushArray* arr = &this->arr;
    if (arr->count == (int32_t)(arr->capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, arr, 8);
    }
    arr->data[arr->count] = worldListener;
    ++arr->count;
}
}   // namespace ns_hclWorld_addWorldListener

// @f4 0x141dcfec0  Havok/cloth/cloth/world/hclWorld.cpp:688
namespace ns_hclWorld_addAction {
extern "C" void hkArrayUtil_reserveMore(void* aTable, void* aSelf, unsigned int aStride);
extern "C" char hkContainerHeapAllocator_s_alloc[];

// A key object with a 16-bit reference count beside a flag word.
// src: reasoned name
struct hclAction
{
    char pad0[8];
    volatile long m_uiRefAndFlags;  // +0x08 (low 16 bits are the count)
};

// A counted array of entries.  src: reasoned name
struct EntryArray
{
    hclAction** m_pData;            // +0x00
    int m_iCount;               // +0x08
    unsigned int m_uiCapacity;  // +0x0C (low 30 bits are the capacity)
};

// The owner of the array.  src: reasoned name
struct hclWorld
{
    char pad0[0x30];
    EntryArray m_array;  // +0x30
    void addAction(hclAction* aEntry);
};

// Raises the low 16-bit count without touching the flag half.
// src: reasoned name
static __forceinline void AddRef16(volatile long* aValue)
{
    long oldValue;
    long newValue;
    do {
        oldValue = *aValue;
        newValue = (oldValue + 1) ^ oldValue;
        newValue = (newValue & 0xFFFF) ^ oldValue;
    } while (_InterlockedCompareExchange(aValue, newValue, oldValue) != oldValue);
}

// Keeps the entry alive and appends it to the owner's array.
// src: reasoned name
void hclWorld::addAction(hclAction* action)
{
    if (*(unsigned short*)((char*)action + 0x0A) != 0)
        AddRef16(&action->m_uiRefAndFlags);

    EntryArray* array = &m_array;
    if (array->m_iCount == (int)(array->m_uiCapacity & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, 8);
    array->m_pData[array->m_iCount] = action;
    ++array->m_iCount;
}
}   // namespace ns_hclWorld_addAction

// @f4 0x141dd0000  Havok/cloth/cloth/world/hclWorld.cpp:715
namespace ns_hclWorld_triggerPreStepNotifications {
// src: PC_PDB_2019 0x141dd0000
class hclListener {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void notifyA(void* out, const void* in);
    virtual void v5();
    virtual void notifyB(void* out, const void* in);
};

struct ItemA { int key; char v[12]; };
struct ItemB { int key; char pad[4]; char v[24]; };
struct hclEntry {
    char pad0[0x28];
    ItemA* dataA;
    int countA;
    char pad1[4];
    ItemB* dataB;
    int countB;
};

struct hclTable {
    char pad[0x58];
    hclEntry** entries;
};

struct hclInstance {
    char pad0[0x10];
    hclTable* table;
    int index;
    char pad1[0x30 - 0x1c];
    hclListener** listenersA;
    char pad2[8];
    hclListener** listenersB;
};

class hclWorld {
public:
    char pad0[0x10];
    hclInstance** instances;
    int numInstances;
    void triggerPreStepNotifications() const;
};

void hclWorld::triggerPreStepNotifications() const
{
    char outA[8];
    char outB[8];
    for (int i = 0; i < numInstances; i++) {
        hclInstance* inst = instances[i];
        hclEntry* e = inst->table->entries[inst->index];
        for (int j = 0; j < e->countA; j++) {
            inst->listenersA[e->dataA[j].key]->notifyB(outA, e->dataA[j].v);
        }
        for (int j = 0; j < e->countB; j++) {
            inst->listenersB[e->dataB[j].key]->notifyA(outB, e->dataB[j].v);
        }
    }
}
}   // namespace ns_hclWorld_triggerPreStepNotifications

// @f4 0x141dd0120  Havok/cloth/cloth/world/hclWorld.cpp:742
namespace ns_hclWorld_triggerPostStepNotifications {
// src: PC_PDB_2019 0x141dd0120
// hclWorld::triggerPostStepNotifications
// Forwards a post-step notification from the active state of every cloth instance
// to that instance's actions and to its world listeners.


struct hclAction;
struct hclWorldListener;
struct hclClothState;

// The table that owns the cloth states of one instance.
struct hclClothData {
    char m_padding[0x58];
    hclClothState* const* m_clothStateDatas_m_data;
};

struct hclClothInstance : hkReferencedObject {
    hclClothData* m_stateTable;          // 0x10
    int m_stateIndex;                          // 0x18
    int m_padding0;                            // 0x1c
    char m_padding1[0x10];                     // 0x20
    hclAction* const* m_actions;               // 0x30
    char m_padding2[0x8];                      // 0x38
    hclWorldListener* const* m_listeners;      // 0x40
};

struct hclClothInstanceArray {
    hclClothInstance* const* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclWorld : hkReferencedObject {
    hclClothInstanceArray m_clothInstances;    // 0x10

    void triggerPostStepNotifications() const;
};

// One entry of a state's action list: an index into the instance's action array.
struct BufferAccess {
    int m_index;
    int m_padding[3];
};

// One entry of a state's listener list: an index into the instance's listener array.
struct TransformSetAccess {
    int m_index;
    int m_padding[7];
};

struct hclClothState {
    char m_padding0[0x28];
    BufferAccess const* m_actionIndices;     // 0x28
    int m_numActionIndices;                    // 0x30
    int m_padding1;                            // 0x34
    TransformSetAccess const* m_listenerIndices; // 0x38
    int m_numListenerIndices;                  // 0x40
    int m_padding2;                            // 0x44
};

struct hclAction {
    virtual void reserved0();
    virtual void reserved1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void _getRuntimeBufferSize();
    virtual void _prepareRuntimeBuffers();
    virtual void notifyBeginAccess();
    virtual void postStep(void* result);       // vtable slot 7, 0x38
    virtual ~hclAction();
};

struct hclWorldListener {
    virtual void reserved0();
    virtual void reserved1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void notifyBeginAccess();
    virtual void postStep(void* result);       // vtable slot 5, 0x28
    virtual ~hclWorldListener();
};

void hclWorld::triggerPostStepNotifications() const
{
    for (int i = 0; i < m_clothInstances.m_size; ++i)
    {
        const hclClothInstance* instance = m_clothInstances.m_data[i];
        const hclClothState* state = instance->m_stateTable->m_clothStateDatas_m_data[instance->m_stateIndex];
        for (int a = 0; a < state->m_numActionIndices; ++a)
        {
            char result;
            instance->m_actions[state->m_actionIndices[a].m_index]->postStep(&result);
        }
        for (int b = 0; b < state->m_numListenerIndices; ++b)
        {
            char result;
            instance->m_listeners[state->m_listenerIndices[b].m_index]->postStep(&result);
        }
    }
}
}   // namespace ns_hclWorld_triggerPostStepNotifications

// @f4 0x141dd0240  Havok/cloth/cloth/world/hclWorld.cpp:345
namespace ns_hclWorld_firePostSimulateCallback {
struct hclWorldListener {
    virtual void unk00();
    virtual void clothAddedCallback();
    virtual void clothRemovedCallback();
    virtual void collidableAddedCallback();
    virtual void collidableRemovedCallback();
    virtual void preSimulationCallback();
    virtual void postSimulationCallback(void* sender, float value);
};

struct hclWorld {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t field30;
    uint64_t unk38;
    hclWorldListener** listeners;
    int32_t listenerCount;
    void firePostSimulateCallback(float value);
};

void hclWorld::firePostSimulateCallback(float timestep)
{
    for (int32_t i = 0; i < listenerCount; ++i) {
        hclWorldListener* listener = listeners[i];
        listener->postSimulationCallback(this, timestep);
    }
}
}   // namespace ns_hclWorld_firePostSimulateCallback

// @f4 0x141dd02c0  Havok/cloth/cloth/world/hclWorld.cpp:264
namespace ns_hclWorld_getNextAvailableBuffer {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

struct hclWorld
{
    char pad00[0x50];
    void** items;               // 0x50
    int count;                  // 0x58
    char pad5c[4];
    char* used;                 // 0x60
    char pad68[8];
    char lock[0x28];            // 0x70
};

void* hclWorld_getNextAvailableBuffer(hclWorld* pool)
{
    EnterCriticalSection(pool->lock);
    int i = 0;
    for (int64_t n = 0; n < pool->count; ++n, ++i)
    {
        if (!pool->used[n])
        {
            int64_t slot = i;
            pool->used[slot] = 1;
            LeaveCriticalSection(pool->lock);
            return pool->items[slot];
        }
    }
    LeaveCriticalSection(pool->lock);
    return 0;
}
}   // namespace ns_hclWorld_getNextAvailableBuffer

// @f4 0x141dd0350  Havok/cloth/cloth/world/hclWorld.cpp:287
struct SubscriberList {
    uint8_t unk00[0x50];
    void** entries;
    int count;
    uint8_t unk5c[4];
    uint8_t* flags;
    uint8_t unk68[8];
    CRITICAL_SECTION lock;
};

void hclWorld_returnBuffer(SubscriberList* list, void* target)
{
    EnterCriticalSection(&list->lock);
    int64_t count = list->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        void** entry = list->entries;
        do {
            if (*entry == target) {
                list->flags[(int64_t)index] = 0;
                break;
            }
            ++i;
            ++index;
            entry = entry + 1;
        } while (i < count);
    }
    LeaveCriticalSection(&list->lock);
}

// @f4 0x141dd03d0  Havok/cloth/cloth/world/hclWorld.cpp:307
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    int value;
};
unsigned int hclWorld_reusingBuffers(const Record* record)
{
    return record->value > 0;
}

// @f4 0x141dd03e0  Havok/cloth/cloth/world/hclWorld.cpp:888
// Answers whether the flag at offset 0x98 is set.
bool hclWorld_useLockedCache(const char* object)
{
    return object[0x98] != 0;
}

// @f4 0x141dd0400  Havok/cloth/cloth/world/hclWorld.cpp:230
class hclWorldListener;

class hclWorld : public hkReferencedObject
{
public:
    hkArray<hclClothInstance*, hkContainerHeapAllocator> m_clothInstances;
    hkArray<const hclCollidable*, hkContainerHeapAllocator> m_worldCollidables;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
    hkArray<hclWorldListener*, hkContainerHeapAllocator> m_worldListeners;
    hkArray<void*, hkContainerHeapAllocator> m_buffers;
    hkArray<bool, hkContainerHeapAllocator> m_bufferInUse;

private:
    void _calcBufferStrategy(int maxNumThreads, bool& reuseBuffers, hkUint32& totalBufferSize) const;
    void allocateBuffers(void* runtimeBuffer, int maxNumThreads);
};


// src: PC_PDB_2019 0x141dd0400
void hclWorld::allocateBuffers(void* runtimeBuffer, int maxNumThreads)
{
    hkUint32 totalBufferSize;
    {
        bool reuseBuffers;
        _calcBufferStrategy(maxNumThreads, reuseBuffers, totalBufferSize);

        if (!reuseBuffers)
        {
            m_buffers.clear();
            for (int i = 0; i < m_clothInstances.getSize(); i++)
            {
                runtimeBuffer = m_clothInstances[i]->_prepareTempBuffers(this, runtimeBuffer);
            }
            return;
        }
    }

    m_buffers.setSize(maxNumThreads, nullptr);
    m_bufferInUse.setSize(maxNumThreads, false);

    const hkUint32 bufferSize = totalBufferSize;
    for (int i = 0; i < maxNumThreads; i++)
    {
        m_buffers[i] = static_cast<char*>(runtimeBuffer) + (i * bufferSize) / maxNumThreads;
    }
}

// @f4 0x141dd0700  Havok/cloth/cloth/world/hclWorld.cpp:355
#pragma push_macro("HK_NULL")
namespace ns_hclWorld_fullClothInitStep {
// Havok Cloth world step: queues one full-cloth job per cloth instance.

class hkJobQueue;
class hclWorld;
class hclClothInstance;
class hclClothData;
class hclClothState;
class hclSimClothData;
class hclBufferDefinition;
class hclTransformSetDefinition;
class hclOperator;
class hclCollidable;
class hclWorldListener;
struct hclFullClothJob;

#ifndef HK_NULL
#  define HK_NULL 0
#endif

// src: Havok 2013 hkCriticalSection.h (the Win32 critical section, 40 bytes)
__declspec(align(8)) class hkCriticalSection
{
public:
    void* m_criticalSection[5];
};

// src: Havok 2013 hkJobQueue.h
enum hkJobType
{
    HK_JOB_TYPE_DYNAMICS,
    HK_JOB_TYPE_COLLIDE,
    HK_JOB_TYPE_COLLISION_QUERY,
    HK_JOB_TYPE_RAYCAST_QUERY,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_COMBINE,
    HK_JOB_TYPE_ANIMATION_SAMPLE_AND_BLEND,
    HK_JOB_TYPE_ANIMATION_MAPPING,
    HK_JOB_TYPE_BEHAVIOR,
    HK_JOB_TYPE_CLOTH,
};

// src: Havok 2013 hkJobQueue.h
enum hkJobSpuType
{
    HK_JOB_SPU_TYPE_INVALID,
    HK_JOB_SPU_TYPE_ENABLED,
    HK_JOB_SPU_TYPE_DISABLED,
};

// src: PC_PDB_2019 0x141dd0700
enum hclJobSubType
{
    CLOTH_JOB_FULLCLOTH,
    CLOTH_JOB_OPERATOR_SEQUENCE,
    CLOTH_JOB_END,
};

// src: PDB 1.10.155
class hclOperatorExecutionData
{
public:
    float m_timeStep;                    // 0x00
    hclWorld* m_world;                   // 0x08
    hclClothInstance* m_clothInstance;   // 0x10
    void* m_runtimeBuffer;               // 0x18
    hkBool m_onTheFlyNotifications;      // 0x20
    float m_stateTiming;                 // 0x24
};

// src: PDB 1.10.155
struct hkJob
{
    hkJob(hkJobType jobType, unsigned int jobSubType, unsigned short size, hkJobSpuType jobSpuType)
        : m_jobSubType((unsigned char)jobSubType),
          m_jobType((unsigned char)jobType),
          m_jobSpuType((unsigned char)jobSpuType),
          m_size(size),
          m_threadAffinity(-1)
    {
    }

    __declspec(align(16)) unsigned char m_jobSubType;   // 0x00
    unsigned char m_jobType;      // 0x01
    unsigned char m_jobSpuType;   // 0x02
    unsigned short m_size;        // 0x04
    short m_threadAffinity;       // 0x06
};

// src: PDB 1.10.155
struct hclJob : hkJob
{
    hclJob(hkJobType jobType, unsigned int jobSubType, unsigned short size, hkJobSpuType jobSpuType)
        : hkJob(jobType, jobSubType, size, jobSpuType)
    {
    }

    hclOperatorExecutionData m_executionData;   // 0x10
};

struct hclFullClothJob : hclJob
{
    hclFullClothJob(hkJobType jobType, unsigned int jobSubType, unsigned short size, hkJobSpuType jobSpuType)
        : hclJob(jobType, jobSubType, size, jobSpuType)
    {
    }
};

// src: PDB 1.10.155
class hclClothState : public hkReferencedObject
{
public:
    hkStringPtr m_name;                                                    // 0x10
    hkArray<unsigned int, hkContainerHeapAllocator> m_operators;            // 0x18
};

// src: PDB 1.10.155
class hclClothData : public hkReferencedObject
{
public:
    hkStringPtr m_name;                                                                         // 0x10
    hkArray<hclSimClothData const*, hkContainerHeapAllocator> m_simClothDatas;                   // 0x18
    hkArray<hclBufferDefinition const*, hkContainerHeapAllocator> m_bufferDefinitions;           // 0x28
    hkArray<hclTransformSetDefinition const*, hkContainerHeapAllocator> m_transformSetDefinitions; // 0x38
    hkArray<hclOperator const*, hkContainerHeapAllocator> m_operators;                          // 0x48
    hkArray<hclClothState const*, hkContainerHeapAllocator> m_clothStateDatas;                   // 0x58
};

// src: PDB 1.10.155
class hclClothInstance : public hkReferencedObject
{
public:
    hkBool _checkInstanceValidity() const;   // 0x141ddcbf0

    const hclClothData* m_clothData;   // 0x10
    unsigned int m_currentState;       // 0x18
    float m_stateTiming;               // 0x1c
};

// src: PDB 1.10.155
__declspec(align(8)) class hclWorld : public hkReferencedObject
{
public:
    hkArray<hclClothInstance*, hkContainerHeapAllocator> m_clothInstances;                  // 0x10
    hkArray<hclCollidable const*, hkContainerHeapAllocator> m_worldCollidables;             // 0x20
    hkArray<hclAction const*, hkContainerHeapAllocator> m_actions;                          // 0x30
    hkArray<hclWorldListener*, hkContainerHeapAllocator> m_worldListeners;                  // 0x40
    hkArray<void*, hkContainerHeapAllocator> m_buffers;                                     // 0x50
    hkArray<bool, hkContainerHeapAllocator> m_bufferInUse;                                  // 0x60
    hkCriticalSection m_buffersCriticalSection;                                             // 0x70
    hkBool m_useLockedCache;                                                                // 0x98
    hkBool m_onTheFlyNotifications;                                                         // 0x99

private:
    void _fullClothInitStep(hkJobQueue* jobQueue, hkReal timestep, bool onlyValid, void* buffer,
                            hkArray<hclFullClothJob, hkContainerHeapAllocator>* apOUTJobA);
};

extern const char str_World_hclWorld_cpp[];   // "World\\hclWorld.cpp"
extern const char str_Invalid[];   // "Invalid \""
extern const char str_cloth_instance_Ignoring[];   // "\" cloth instance. Ignoring."

extern "C" int hkError_messageWarning(int id, const char* description, const char* file, int line);   // hkError::messageWarning
extern "C" void hkErrStream_ctor(void* stream, void* buffer, int bufferSize);                   // hkErrStream::hkErrStream
extern "C" void hkErrStream_dtor(void* stream);                                                 // hkErrStream::~hkErrStream
extern "C" void hkJobQueue_addJob_JobQueueEntry(void* queue, const void* job, int priority);                   // hkJobQueue::addJob

void hclWorld::_fullClothInitStep(hkJobQueue* jobQueue, hkReal timestep, bool onlyValid, void* buffer,
                                  hkArray<hclFullClothJob, hkContainerHeapAllocator>* apOUTJobA)
{
    const int numInstances = m_clothInstances.getSize();

    for (int i = 0; i < numInstances; i++)
    {
        hclClothInstance* instance = m_clothInstances[i];

        if (onlyValid && !instance->_checkInstanceValidity())
        {
            char assertBuf[512];
            // The stream object is built and torn down by hand, so the block needs no unwinding.
            __declspec(align(8)) char streamStorage[sizeof(hkErrStream)];
            hkErrStream& ostr = *(hkErrStream*)streamStorage;
            hkErrStream_ctor(streamStorage, assertBuf, 512);
            ostr << str_Invalid << instance->m_clothData->m_name.cString() << str_cloth_instance_Ignoring;
            hkError_messageWarning(0xabba7812, assertBuf, str_World_hclWorld_cpp, 367);
            hkErrStream_dtor(streamStorage);
            continue;
        }

        const hclClothState* state = instance->m_clothData->m_clothStateDatas[instance->m_currentState];
        if (state->m_operators.getSize() == 0)
        {
            instance->m_stateTiming = 0.0f;
            continue;
        }

        hclOperatorExecutionData runtimeData;
        runtimeData.m_timeStep = timestep;
        runtimeData.m_world = this;
        runtimeData.m_clothInstance = instance;
        runtimeData.m_runtimeBuffer = HK_NULL;
        runtimeData.m_stateTiming = 0.0f;
        runtimeData.m_onTheFlyNotifications = m_onTheFlyNotifications;

        hclFullClothJob fullClothJob(HK_JOB_TYPE_CLOTH, CLOTH_JOB_FULLCLOTH, sizeof(hclFullClothJob),
                                     HK_JOB_SPU_TYPE_DISABLED);
        fullClothJob.m_executionData = runtimeData;

        if (apOUTJobA != HK_NULL)
        {
            apOUTJobA->pushBack(fullClothJob);
        }
        else if (jobQueue != HK_NULL)
        {
            hkJobQueue_addJob_JobQueueEntry(jobQueue, &fullClothJob, 1);
        }
    }
}
}   // namespace ns_hclWorld_fullClothInitStep
#pragma pop_macro("HK_NULL")

// @f4 0x141dd0940  Havok/cloth/cloth/world/hclWorld.cpp:148
namespace ns_hclWorld_calcBufferStrategy {
struct hclClothInstance;
struct hclWorld;
struct hclClothState;
struct hclClothData;

struct hclBuffer
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual uint32_t _getRuntimeBufferSize();
};

struct hclClothInstance
{
    uint8_t unk00[0x10];
    hclClothData* m_clothData;
    int32_t m_currentState;
    uint8_t unk1c[0x14];
    hclBuffer** m_buffers_m_data;
};

struct BufferAccess
{
    int32_t m_bufferIndex;
    uint8_t unk04[0xc];
};

struct hclClothState
{
    uint8_t unk00[0x18];
    int32_t* m_operators_m_data;
    int32_t m_operators_m_size;
    BufferAccess* m_usedBuffers_m_data;
    int32_t m_usedBuffers_m_size;
};

struct hclOperator
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void spuSupported();
    virtual void spuElfsSupported();
    virtual void notifyPreExecution();
    virtual void getBufferUsage();
    virtual void getTransformSetUsage();
    virtual uint32_t _getStepTempMemorySize(const hclWorld* world, hclClothInstance* element);
    virtual void _prepareStepTempMemory();
    virtual uint32_t _getOperatorTempMemorySize(hclClothInstance* element);
};

struct hclClothData
{
    uint8_t unk00[0x48];
    hclOperator** m_operators_m_data;
    uint8_t _prepareStepTempMemory[0x8];
    hclClothState** m_clothStateDatas_m_data;
};

struct hclWorld
{
    uint8_t unk00[0x10];
    hclClothInstance** m_clothInstances_m_data;
    int32_t m_clothInstances_m_size;
};

void hclWorld_calcBufferStrategy(const hclWorld* world, int maxNumThreads, bool& reuseBuffers, uint32_t& totalBufferSize)
{
    uint32_t maxValue = 0;
    uint32_t* totalPtr = &totalBufferSize;
    bool* overflowPtr = &reuseBuffers;
    *totalPtr = maxValue;
    for (int32_t i = 0; i < world->m_clothInstances_m_size; ++i)
    {
        uint32_t maxItem = 0;
        uint32_t sum = 0;
        hclClothInstance* element = world->m_clothInstances_m_data[i];
        hclClothState* group = element->m_clothData->m_clothStateDatas_m_data[element->m_currentState];
        for (int32_t j = 0; j < group->m_operators_m_size; ++j)
        {
            hclOperator* item = element->m_clothData->m_operators_m_data[group->m_operators_m_data[j]];
            uint32_t value = item->_getOperatorTempMemorySize(element);
            if (value > maxItem)
                maxItem = value;
            sum += item->_getStepTempMemorySize(world, element);
        }
        sum += maxItem;
        for (int32_t k = 0; k < group->m_usedBuffers_m_size; ++k)
        {
            hclBuffer* item2 = element->m_buffers_m_data[group->m_usedBuffers_m_data[k].m_bufferIndex];
            if (item2)
                sum += item2->_getRuntimeBufferSize();
        }
        *totalPtr += sum;
        if (sum > maxValue)
            maxValue = sum;
    }
    uint32_t limit = maxValue * maxNumThreads;
    if (*totalPtr > limit)
    {
        *totalPtr = limit;
        *overflowPtr = true;
    }
    else
    {
        *overflowPtr = false;
    }
}
}   // namespace ns_hclWorld_calcBufferStrategy

// @f4 0x141dd0b20  Havok/cloth/cloth/world/hclWorld.cpp:49
namespace ns_hclWorldListener_dtor {
// src: RTTI
class hclWorldListener
{
public:
    hclWorldListener() {}
    virtual ~hclWorldListener();

    void hclWorldListener_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void hclWorldListener::hclWorldListener_dtor()
{
    this->hclWorldListener::hclWorldListener();
}
}   // namespace ns_hclWorldListener_dtor

// @f4 0x141dd0b40  Havok/cloth/cloth/world/hclWorld.cpp:38
int popClothJob(void* unused1, void* unused2, const void* source, void* destination)
{
    memcpy(destination, source, 0x100);
    return 0;
}

// @f4 0x141dd0be0  Havok/cloth/cloth/world/hclWorld.cpp:44
// Same code as 0x142302720 (matched). Original name unknown.
int finishClothJob(void* self) { return 1; }

// @f4 0x141dd0d70  Havok/common/base/algorithm/sort/hkSort.inl:92
// src: PDB 1.10.155

void quickSortRecursive(
    void** pArr,
    int d,
    int h,
    bool (*cmpLess)(void*, void*))
{
    int i, j;
    __declspec(align(16)) void* str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                void* zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

// @f4 0x141dd10c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclClothInstance_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_dtor

// @f4 0x141dd1120  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclWorldListener_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_dtor

// @f4 0x141dd1180  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclAction_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclAction_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclAction_hkContainerHeapAllocator_dtor

// @f4 0x141dd11e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_dtor_hclWorld {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclCollidable_hkContainerHeapAllocator_dtor_hclWorld(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_dtor_hclWorld

// @f4 0x141dd1310
namespace ns_hclWorld_scalar_deleting_dtor {
void hclWorld_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclWorld; REASONED destroys the object and conditionally releases its storage.
void* DeletehclWorld(void* object, uint32_t flags) {
    hclWorld_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclWorld_scalar_deleting_dtor

// @f4 0x141dd1370
void hclWorldListener_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* hclWorldListener_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hclWorldListener_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x141dd13a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclClothInstance_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclClothInstance_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclClothInstance_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclClothInstance_clearAndDeallocate

// @f4 0x141dd1400  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclWorldListener_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual void Method0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *memory, int size);
};

struct ArrayStorage
{
    void *data;
    int size;
    int capacity;
};

void hkArrayBase_hclWorldListener_clearAndDeallocate(ArrayStorage *array, hkMemoryAllocator *alloc)
{
    int capacity = array->capacity;
    array->size = 0;
    if (capacity >= 0) {
        alloc->Free(array->data, (capacity & 0x3fffffff) * 8);
    }
    array->data = 0;
    array->capacity = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hclWorldListener_clearAndDeallocate

// @f4 0x141dd1460  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclAction_clearAndDeallocate {
typedef void* Element;

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclAction_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclAction_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclAction_clearAndDeallocate

// @f4 0x141dd14c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclCollidable_clearAndDeallocate_hclWorld {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclCollidable_clearAndDeallocate_hclWorld(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclCollidable_clearAndDeallocate_hclWorld(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclCollidable_clearAndDeallocate_hclWorld

// @f4 0x141dd1520  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hclClothInstance_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hclClothInstance_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hclClothInstance_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hclClothInstance_pushBack

// @f4 0x141dd1570  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hclWorldListener_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hclWorldListener_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hclWorldListener_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hclWorldListener_pushBack

// @f4 0x141dd15c0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hclAction_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hclAction_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hclAction_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hclAction_pushBack

// @f4 0x141dd1610  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hclCollidable_pushBack_hclWorld {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hclCollidable_pushBack_hclWorld(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hclCollidable_pushBack_hclWorld(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hclCollidable_pushBack_hclWorld

// @f4 0x141dd1660  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hclFullClothJob_pushBack {
// Havok's memory allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// A 64-byte item of four SIMD vectors (a 4x4 matrix or transform).
struct hclFullClothJob {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
    __m128 m_col3;
};

// Havok's dynamic array base with the allocator passed in.
struct Matrix4Array {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArrayBase_hclFullClothJob_pushBack(hkMemoryAllocator& a_allocator, const hclFullClothJob& a_item);

    hclFullClothJob* m_data;  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// Appends a copy of a_item, growing the storage through the allocator first when the array is full.
void Matrix4Array::hkArrayBase_hclFullClothJob_pushBack(hkMemoryAllocator& alloc, const hclFullClothJob& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(&alloc, this, sizeof(hclFullClothJob));
    new (m_data + m_size) hclFullClothJob(t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hclFullClothJob_pushBack

// @f4 0x141dd16d0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_void_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_void_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_void_reserve

// @f4 0x141dd1720  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_void_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_void_setSize(hkArray8* self, void* alloc, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_void_setSize

// @f4 0x141dd17f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclClothInstance_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dd1850  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclWorldListener_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dd18b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclAction_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclAction_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclAction_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141dd1910  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_clearAndDeallocate_hclWorld {
struct hkMemoryAllocator
{
    virtual void Reserved0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* memory, uint32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline void ReleaseMemory(void* memory, uint32_t size)
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Free(memory, size);
}

struct PointerArray
{
    void** entries;
    uint32_t count;
    int32_t capacityAndFlags;

    void hkArray_hclCollidable_hkContainerHeapAllocator_clearAndDeallocate_hclWorld();
};

void PointerArray::hkArray_hclCollidable_hkContainerHeapAllocator_clearAndDeallocate_hclWorld()
{
    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        ReleaseMemory(entries, (capacity & 0x3fffffff) * sizeof(*entries));
        entries = 0;
        capacityAndFlags = INT32_MIN;
        return;
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_clearAndDeallocate_hclWorld

// @f4 0x141dd1970  Havok/cloth/cloth/world/hclWorldListener.h:27
class hclWorldListener;

// src: RTTI (slot 1 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_clothAddedCallback(hclWorldListener* object)
{
}

// @f4 0x141dd1980  Havok/cloth/cloth/world/hclWorldListener.h:30
class hclWorldListener;

// src: RTTI (slot 2 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_clothRemovedCallback(hclWorldListener* object)
{
}

// @f4 0x141dd1990  Havok/cloth/cloth/world/hclWorldListener.h:33
class hclWorldListener;

// src: RTTI (slot 3 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_collidableAddedCallback(hclWorldListener* object)
{
}

// @f4 0x141dd19a0  Havok/cloth/cloth/world/hclWorldListener.h:36
class hclWorldListener;

// src: RTTI (slot 4 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_collidableRemovedCallback(hclWorldListener* object)
{
}

// @f4 0x141dd19b0  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hclClothInstance_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hclClothInstance_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hclClothInstance_getCapacity

// @f4 0x141dd19c0  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hclWorldListener_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hclWorldListener_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hclWorldListener_getCapacity

// @f4 0x141dd19d0  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hclAction_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hclAction_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hclAction_getCapacity

// @f4 0x141dd19e0  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hclCollidable_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hclCollidable_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hclCollidable_getCapacity

// @f4 0x141dd19f0  Havok/cloth/cloth/cloth/hclClothData.inl:11
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt10ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[2]) & 0xfffffffffffffffe;
}

// @f4 0x141dd1a00  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hclCollidable_getSize_hclWorld {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclCollidable_getSize_hclWorld(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclCollidable_getSize_hclWorld

// @f4 0x141dd1a10  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hclWorldListener_getSize {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t hkArrayBase_hclWorldListener_getSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkArrayBase_hclWorldListener_getSize

// @f4 0x141dd1a20  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hclAction_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclAction_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclAction_getSize

// @f4 0x141dd1a30  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hclCollidable_getSize_hclWorld_2 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclCollidable_getSize_hclWorld_2(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclCollidable_getSize_hclWorld_2

// @f4 0x141dd1a40  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hclClothState_BufferAccess_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclClothState_BufferAccess_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclClothState_BufferAccess_getSize

// @f4 0x141dd1a50  Havok/common/base/container/array/hkarray.inl:236
namespace ns_hkArrayBase_hclWorldListener_indexOf {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int hkArrayBase_hclWorldListener_indexOf(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::hkArrayBase_hclWorldListener_indexOf(Body* const& t, int startIdx, int endIdx) const
{
    if (endIdx < 0)
        endIdx = size;
    for (int i = startIdx; i < endIdx; ++i)
        if (data[i] == t)
            return i;
    return -1;
}
}   // namespace ns_hkArrayBase_hclWorldListener_indexOf

// @f4 0x141dd1a90  Havok/common/base/container/array/hkarray.inl:236
namespace ns_hkArrayBase_hclAction_indexOf {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int hkArrayBase_hclAction_indexOf(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::hkArrayBase_hclAction_indexOf(Body* const& t, int startIdx, int endIdx) const
{
    if (endIdx < 0)
        endIdx = size;
    for (int i = startIdx; i < endIdx; ++i)
        if (data[i] == t)
            return i;
    return -1;
}
}   // namespace ns_hkArrayBase_hclAction_indexOf

// @f4 0x141dd1ad0  Havok/common/base/container/array/hkarray.inl:236
namespace ns_hkArrayBase_hclCollidable_indexOf {
struct Body;
struct BodyArray
{
    Body** data;
    int size;
    int capacity;
    int hkArrayBase_hclCollidable_indexOf(Body* const& value, int first, int last) const;
};

// src: New Vegas Havok array search reference.
int BodyArray::hkArrayBase_hclCollidable_indexOf(Body* const& t, int startIdx, int endIdx) const
{
    if (endIdx < 0)
        endIdx = size;
    for (int i = startIdx; i < endIdx; ++i)
        if (data[i] == t)
            return i;
    return -1;
}
}   // namespace ns_hkArrayBase_hclCollidable_indexOf

// @f4 0x141dd1b10  Havok/common/base/thread/jobqueue/hkJobQueue.h:296
// src: unknown (stand-in type; address 0x141dd1b10)

// A two-field record: a 64-bit value followed by a 32-bit value.
struct UnkClass {
    uint64_t unk00;
    uint32_t unk08;

    void hkJobQueue_hkJobHandlerFuncs_initProcessJobFuncs(uint64_t value, uint32_t flags);
};

static_assert(offsetof(UnkClass, unk08) == 0x8, "");

// Sets the record's two fields.
void UnkClass::hkJobQueue_hkJobHandlerFuncs_initProcessJobFuncs(uint64_t value, uint32_t flags) {
    unk00 = value;
    unk08 = flags;
}

// @f4 0x141dd1b20  Havok/cloth/cloth/world/hclWorldListener.h:42
class hclWorldListener;

// src: RTTI (slot 6 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_postSimulationCallback(hclWorldListener* object)
{
}

// @f4 0x141dd1b30  Havok/cloth/cloth/world/hclWorldListener.h:39
class hclWorldListener;

// src: RTTI (slot 5 of hclWorldListener's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclWorldListener_preSimulationCallback(hclWorldListener* object)
{
}

// @f4 0x141dd1b40  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hclClothInstance_hkContainerHeapAllocator_pushBack

// @f4 0x141dd1ba0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hclWorldListener_hkContainerHeapAllocator_pushBack

// @f4 0x141dd1c00  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hclAction_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hclAction_hkContainerHeapAllocator_pushBack

// @f4 0x141dd1c60  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_pushBack_hclWorld {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hclCollidable_hkContainerHeapAllocator_pushBack_hclWorld

// @f4 0x141dd1cc0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_pushBack {
// hkArray<hclFullClothJob, hkContainerHeapAllocator>::pushBack
// src: PDB 1.10.155

extern unsigned char hkContainerHeapAllocator_s_alloc[]; // hkContainerHeapAllocator::s_alloc
void hkArrayUtil_reserveMore(const void* allocator, const void** data, int elementSize); // hkArrayUtil::_reserveMore

struct __declspec(align(16)) hclFullClothJob
{
    unsigned __int64 m_hkJob;
    unsigned __int64 m_executionData[7];
};

struct hkArrayJob
{
    hclFullClothJob* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_hclFullClothJob_hkContainerHeapAllocator_pushBack(hkArrayJob* self, const hclFullClothJob* e)
{
    if (self->m_size == (self->m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, (const void**)&self->m_data, sizeof(hclFullClothJob));
    hclFullClothJob* slot = &self->m_data[self->m_size];
    if (slot != nullptr)
        *slot = *e;
    ++self->m_size;
}
}   // namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_pushBack

// @f4 0x141dd1e00  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_void_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_void_hkContainerHeapAllocator_setSize(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_void_hkContainerHeapAllocator_setSize
