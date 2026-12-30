// Functions of Havok/behavior/behavior/attachment/hkbAttachmentManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkbAttachmentSetup.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkCriticalSection.h"
#include "types/hkLocalFrame.h"

// @f4 0x1418c6a30  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:49
namespace ns_hkbAttachmentManager_attach {
// src: PC_PDB_2019 0x1418c6a30
// src: Havok Content Tools 2012.1.0 (ref-count and allocation patterns)

extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

union RefCountData {
    volatile long combined;
    struct {
        volatile int16_t refCount;
        uint16_t memSizeAndFlags;
    } part;
};

struct hkReferencedObject {
    void** vtable;
    RefCountData refCountData;
};

inline void addReference(hkReferencedObject* obj)
{
    if (obj->refCountData.part.memSizeAndFlags == 0)
        return;
    for (;;) {
        long old = obj->refCountData.combined;
        long value = old ^ (((old + 1) ^ old) & 0xFFFF);
        if (_InterlockedCompareExchange(&obj->refCountData.combined, value, old) == old)
            return;
    }
}

inline void removeReference(hkReferencedObject* obj)
{
    if (obj->refCountData.part.memSizeAndFlags == 0)
        return;
    for (;;) {
        long old = obj->refCountData.combined;
        long value = old ^ (((old - 1) ^ old) & 0xFFFF);
        if (_InterlockedCompareExchange(&obj->refCountData.combined, value, old) == old) {
            if ((uint16_t)value == 0)
                ((void (*)(hkReferencedObject*))obj->vtable[3])(obj);
            return;
        }
    }
}

struct hkbAttachmentTargets {
    uint8_t reserved[96];
    hkbAttachmentTargets();
    hkbAttachmentTargets& operator=(const hkbAttachmentTargets&);
};

struct hkbAttachmentSetup : hkReferencedObject {
    uint8_t reserved[0x30 - sizeof(hkReferencedObject)];
};

struct hkRefPtr {
    hkReferencedObject* ptr;
    hkRefPtr() : ptr(0) {}
    void clear() { hkReferencedObject* old = ptr; if (old) removeReference(old); ptr = 0; }
};

struct hkbAttachmentInstance {
    hkbAttachmentSetup* m_setup;
    hkbAttachmentTargets m_targets;
    float m_timeAttached;
    uint8_t reserved[4];
    hkRefPtr m_constraint;

    hkbAttachmentInstance();
    static void* operator new(size_t size) throw();
};

struct AllocatorVtable {
    void* reserved;
    void* (__fastcall* allocate)(void* self, size_t size);
};
struct Allocator {
    AllocatorVtable* vtable;
};

inline void* hkbAttachmentInstance::operator new(size_t size) throw()
{
    void* tls = TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = *(Allocator**)((char*)tls + 0x58);
    return allocator->vtable->allocate(allocator, size);
}

inline hkbAttachmentInstance::hkbAttachmentInstance()
{
}

class hkbAttachmentManager {
public:
    hkbAttachmentInstance* attach(hkbAttachmentSetup* setup, const hkbAttachmentTargets& targets);
private:
    void insert(hkbAttachmentInstance* instance);
    void addConstraint(hkbAttachmentInstance* instance);
};

hkbAttachmentInstance* hkbAttachmentManager::attach(hkbAttachmentSetup* setup, const hkbAttachmentTargets& targets)
{
    hkbAttachmentInstance* instance = new hkbAttachmentInstance;
    instance->m_setup = setup;
    instance->m_targets = targets;
    instance->m_timeAttached = 0.0f;
    instance->m_constraint.clear();
    addReference(setup);
    insert(instance);
    addConstraint(instance);
    return instance;
}
}   // namespace ns_hkbAttachmentManager_attach

// @f4 0x1418c6c80  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:91
namespace ns_hkbAttachmentManager_detachCharacter {
class hkbCharacter;
class hkbPhysicsInterface;

template <class T>
struct hkLocalArray : hkArray<T>
{
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        if (capacity)
        {
            this->m_data = hkAllocateStack<T>(capacity);
        }
        else
        {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkbAttachmentInstance {
  char m_pad[0x28];
  hkbCharacter *m_characterA;
  char m_pad2[0x28];
  hkbCharacter *m_characterB;
};

class hkbAttachmentManager {
public:
  void detachCharacter(hkbCharacter *character);
  unsigned int detach(hkbAttachmentInstance *attachment, bool deleteAttachment) throw();
  hkArray<hkbAttachmentInstance *> m_attachments;
  hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
};

// src: PC_PDB_2019 0x1418c6c80
void hkbAttachmentManager::detachCharacter(hkbCharacter *character)
{
  const int count = m_attachments.getSize();
  hkLocalArray<hkbAttachmentInstance *> detachments(count);
  for (int i = 0; i < count; i++) {
    hkbAttachmentInstance *attachment = m_attachments[i];
    if (attachment->m_characterA == character || attachment->m_characterB == character) {
      detachments.pushBack(attachment);
    }
  }
  const int num = detachments.getSize();
  for (int i = 0; i < num; i++) {
    detach(detachments[i], false);
  }
}
}   // namespace ns_hkbAttachmentManager_detachCharacter

// @f4 0x1418c6ff0  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:163
namespace ns_hkbAttachmentManager_insert {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};


class hkbCharacter;
struct hkbAttachmentInstance
{
    char pad00[0x28];
    hkbCharacter* m_key28;                      // 0x28
    char pad30[0x28];
    hkbCharacter* m_key58;                      // 0x58
    char pad60[0x18];
};

struct hkCriticalSectionLock
{
    explicit hkCriticalSectionLock(void*& section) throw() : m_section(section) { EnterCriticalSection(m_section); }
    ~hkCriticalSectionLock() throw() { LeaveCriticalSection(m_section); }
    void*& m_section;
};

class hkbAttachmentManager
{
public:
    void insert(hkbAttachmentInstance* attachment);

    hkbAttachmentInstance** m_data;     // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
    hkbPhysicsInterface* m_physicsInterface;           // 0x10
    void* m_criticalSection;            // 0x18
};

// src: PC_PDB_2019 0x1418c6ff0
void hkbAttachmentManager::insert(hkbAttachmentInstance* attachment)
{
    hkCriticalSectionLock lock(m_criticalSection);
    if (attachment->m_key58)
    {
        const int count = m_size;
        for (int i = 0; i < count; ++i)
        {
            hkbAttachmentInstance* existing = m_data[i];
            if (attachment->m_key58 == existing->m_key28)
            {
                m_data[i] = attachment;
                attachment = existing;
            }
        }
    }
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, 8);
    m_data[m_size++] = attachment;
}
}   // namespace ns_hkbAttachmentManager_insert

// @f4 0x1418c8590  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkbAttachmentInstance_ctor {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkbAttachmentInstance;

// src: PC_PDB_2019 0x1418c8590
template <>
hkLocalArray<hkbAttachmentInstance*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkbAttachmentInstance*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkbAttachmentInstance_ctor

// @f4 0x1418c8650  Havok/behavior/behavior/attachment/hkbAttachmentTargets.h:23
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbAttachmentTargets_ctor {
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
    HKB_NODE_TYPE_SENSE_HANDLE_MODIFIER = 0x61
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
class hkbCharacter;
class hkbRigidBody : public hkReferencedObject {
};
// Something a character can reach for: a local frame, a rigid body or a bone.  src: PC_PDB_2019 (class name)
class hkbHandle : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkbHandle() {}
    // Points at nothing.  src: reasoned
    HK_FORCE_INLINE void clear()
    {
        m_frame = 0;
        m_rigidBody = 0;
        m_animationBoneIndex = -1;
        m_character = 0;
    }
    hkLocalFrame* m_frame;                  // +10
    hkRefPtr<hkbRigidBody> m_rigidBody;     // +18  name and type src: reasoned
    hkbCharacter* m_character;              // +20
    short m_animationBoneIndex;             // +28
};

// The handles of an attachment: the object attached and what it is attached to.
// src: PC_PDB_2019 (class name, field names and types of 0x1418c8650)
struct hkbAttachmentTargets {
    hkbAttachmentTargets();

    hkbHandle m_attacherHandle;   // +00
    hkbHandle m_attacheeHandle;   // +30
};

// Makes targets with both handles pointing at nothing.
// src: PC_PDB_2019 0x1418c8650
hkbAttachmentTargets::hkbAttachmentTargets()
{
    m_attacherHandle.clear();
    m_attacheeHandle.clear();
}
}   // namespace ns_hkbAttachmentTargets_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418c87c0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkbAttachmentInstance_dtor {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkbAttachmentInstance;

// src: PC_PDB_2019 0x1418c87c0
template <>
hkLocalArray<hkbAttachmentInstance*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkbAttachmentInstance_dtor

// @f4 0x1418c88e0



class hkbCharacter;

// src: PC_PDB_2019 (class name)
class hkbHandle : public hkReferencedObject {
public:
    hkLocalFrame* m_frame;                       // src: reasoned name
    hkRefPtr<hkReferencedObject> m_rigidBody;    // src: reasoned name
    hkbCharacter* m_character;                   // src: reasoned name
    int16_t m_animationBoneIndex;                // src: reasoned name
};

// src: PC_PDB_2019 (class name)
struct hkbAttachmentTargets {
    ~hkbAttachmentTargets();

    hkbHandle m_attacherHandle;  // src: reasoned name
    hkbHandle m_attacheeHandle;  // src: reasoned name
};

// src: PC_PDB_2019 0x1418c88e0
hkbAttachmentTargets::~hkbAttachmentTargets()
{
}
