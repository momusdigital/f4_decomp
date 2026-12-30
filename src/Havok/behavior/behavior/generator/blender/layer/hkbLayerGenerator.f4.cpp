// Functions of Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "havok_base.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "hkbContext.h"
#include "shared/hkbVariableBindingSet.h"
#include "types/hkClass.h"
#include "types/hkbBehaviorGraphData.h"
#include "types/hkbBindableCollector.h"

// @f4 0x141ee9fa0  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:26
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbLayerGenerator_ctor {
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
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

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
    HKB_NODE_TYPE_LAYER_GENERATOR = 0xa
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
// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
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
class hkbEventPayload : public hkReferencedObject {
};
class hkbEventSender;
// An event.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    enum SystemEventIds { EVENT_ID_NULL = -1 };
    HK_FORCE_INLINE hkbEventBase(int id) : m_id(id) {}
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
// An event with the object that sent it.  src: modding community (Buffout 4 PDB)
class hkbEvent : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEvent() : hkbEventBase(EVENT_ID_NULL), m_sender(0) {}
    hkbEventSender* m_sender;
};
class hkbCustomIdSelector : public hkReferencedObject {
};

class hkbLayer;

// Plays several layers of generators on top of each other.  src: PC_PDB_2019 (class name, field names and types of 0x141ee9fa0)
class hkbLayerGenerator : public hkbGenerator {
public:
    // src: reasoned
    enum LayerFlagBits { FLAG_SYNC = 1 };
    struct LayerInternalState;

    hkbLayerGenerator();

    hkArray<hkbLayer*, hkContainerHeapAllocator> m_layers;                                   // +88
    short m_indexOfSyncMasterChild;                                                          // +98
    hkFlags<LayerFlagBits, unsigned short> m_flags;                                          // +9A
    int m_numActiveLayers;                                                                   // +9C
    hkArray<LayerInternalState, hkContainerHeapAllocator> m_layerInternalStates;             // +A0
    hkBool m_initSync;                                                                       // +B0
};

// Makes a layer generator with no layers and no sync master.
// src: PC_PDB_2019 0x141ee9fa0
hkbLayerGenerator::hkbLayerGenerator() :
    hkbGenerator(HKB_NODE_TYPE_LAYER_GENERATOR), m_indexOfSyncMasterChild(-1), m_flags(0), m_numActiveLayers(0)
{
}
}   // namespace ns_hkbLayerGenerator_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141eea030  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:34
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbLayerGenerator_ctor_2 {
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
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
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
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
    }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &m_data, sizeof(T));
        m_data[m_size++] = t;
    }
    // Assigns the overlapping elements and copy-constructs the rest.  src: reasoned
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        const int numAssigned = n > m_size ? m_size : n;
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
        copy(m_data, a.m_data, numAssigned);
        copyConstruct(m_data + numAssigned, a.m_data + numAssigned, n - numAssigned);
        m_size = n;
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static HK_FORCE_INLINE void copyConstruct(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};
// One layer of a layer generator.  src: PC_PDB_2019 (class name)
class hkbLayer : public hkbBindable {
    friend class hkbLayerGenerator;
private:
    // src: PC_PDB_2019 (bound name)
    hkbLayer(const hkbLayer& layer);
public:
    uint8_t pad30[0x30];
};


// Plays layers of generators on top of each other.  src: PC_PDB_2019 (class name, field names and types of 0x141eea030)
class hkbLayerGenerator : public hkbGenerator {
public:
    // src: PC_PDB_2019 0x141eea030
    enum LayerFlagBits { FLAG_SYNC = 1 };
    // The state of one layer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct LayerInternalState {
        uint8_t pad00[0x10];
    };

    hkbLayerGenerator(const hkbLayerGenerator& layerGenerator);

    hkArray<hkbLayer*, hkContainerHeapAllocator> m_layers;                 // +88
    short m_indexOfSyncMasterChild;                                        // +98
    hkFlags<LayerFlagBits, unsigned short> m_flags;                        // +9A
    int m_numActiveLayers;                                                 // +9C
    hkArray<LayerInternalState, hkContainerHeapAllocator> m_layerInternalStates;  // +A0
    hkBool m_initSync;                                                     // +B0
};

// Copies the generator and makes its own copy of every layer.  src: PC_PDB_2019 0x141eea030
hkbLayerGenerator::hkbLayerGenerator(const hkbLayerGenerator& layerGenerator) :
    hkbGenerator(layerGenerator), m_indexOfSyncMasterChild(layerGenerator.m_indexOfSyncMasterChild), m_flags(layerGenerator.m_flags),
    m_numActiveLayers(0)
{
    const int numLayers = layerGenerator.m_layers.getSize();
    m_layers.reserve(numLayers);
    for (int i = 0; i < numLayers; i++)
        m_layers.pushBack(new hkbLayer(*layerGenerator.m_layers[i]));
}
}   // namespace ns_hkbLayerGenerator_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141eea1b0  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:56
namespace ns_hkbLayerGenerator_dtor {
// src: PC_PDB_2019 0x141eea1b0


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    uint8_t unk10[0x78];
};

class hkbLayer : public hkReferencedObject {
public:
    uint8_t unk10[0x20];
    hkReferencedObject* generator; // +0x30
};

struct LayerUnk16 {
    uint64_t a;
    uint64_t b;
};

class hkbLayerGenerator : public hkbGenerator {
public:
    virtual ~hkbLayerGenerator();
    hkPodArray<hkbLayer*> m_layers;  // +0x88
    uint64_t unk98;                  // +0x98
    hkPodArray<LayerUnk16> m_unkA0;  // +0xa0
};

hkbLayerGenerator::~hkbLayerGenerator() {
    if ((m_memSizeAndFlags & 0x7fff) != 0) {
        for (int32_t i = 0; i < m_layers.m_size; ++i) {
            hkbLayer* layer = m_layers.m_data[i];
            if (layer) {
                if (layer->generator) {
                    layer->generator->removeReference();
                }
                m_layers.m_data[i]->removeReference();
            }
        }
    }
}
}   // namespace ns_hkbLayerGenerator_dtor

// @f4 0x141eeba90  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:555
namespace ns_hkbLayerGenerator_setGenerator {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setGenerator@hkbLayerGenerator@@QEAAXHPEAVhkbGenerator@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/Blender/Layer/hkbLayerGenerator.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkbBehaviorGraph;
class hkbBindable;
class hkbBoneWeightArray;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorSyncInfo;
class hkbLayer;
class hkbLayerGenerator;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbVariableValueSet;
enum hkbNodeType {};
class hkbBindable : public hkReferencedObject
{
public:
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	enum CloneState {};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};
class hkbGenerator : public hkbNode
{
public:
	hkbGeneratorPartitionInfo m_partitionInfo;
	hkbGeneratorSyncInfo* m_syncInfo;
	char m_pad[4];
};
class hkbLayerGenerator : public hkbGenerator
{
public:
	struct LayerInternalState;
	enum LayerFlagBits {};
	void setGenerator(int index, hkbGenerator * generator);
	hkArray<hkbLayer *,hkContainerHeapAllocator> m_layers;
	short m_indexOfSyncMasterChild;
	hkFlags<hkbLayerGenerator::LayerFlagBits,unsigned short> m_flags;
	int m_numActiveLayers;
	hkArray<hkbLayerGenerator::LayerInternalState,hkContainerHeapAllocator> m_layerInternalStates;
	hkBool m_initSync;
};
class hkbLayer : public hkbBindable
{
public:
	hkbLayer();
	hkbGenerator* m_generator;
	float m_weight;
	hkRefPtr<hkbBoneWeightArray> m_boneWeights;
	float m_fadeInDuration;
	float m_fadeOutDuration;
	int m_onEventId;
	int m_offEventId;
	hkBool m_onByDefault;
	hkBool m_useMotion;
	hkBool m_forceFullFadeDurations;
};
void hkbLayerGenerator::setGenerator(int index, hkbGenerator* generator)
{
    if (generator)
    {
        generator->addReference();
    }
    if (m_layers.getSize() <= index)
    {
        hkArray<hkbLayer*>& layers = m_layers;
        layers.setSize(index + 1, 0);
        layers[index] = new hkbLayer();
    }
    else
    {
        hkbLayer* layer = m_layers[index];
        if (layer->m_generator)
        {
            layer->m_generator->removeReference();
        }
    }
    m_layers[index]->m_generator = generator;
}
}   // namespace ns_hkbLayerGenerator_setGenerator

// @f4 0x141eebe80  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:48
namespace ns_hkbLayerGenerator_ctor_hkFinishLoadedObjectFlag {

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    unsigned char m_storage[0x38];
};

class hkbLayer;
struct hkbLayerGenerator_LayerInternalState;

struct hkLayerInternalStates
{
    hkbLayerGenerator_LayerInternalState* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkLayerInternalStates()
    {
        m_capacityAndFlags = 0x80000000;
        m_data = nullptr;
        m_size = 0;
    }
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
};

class hkbLayerGenerator : public hkbGenerator
{
public:
    hkbLayerGenerator(hkFinishLoadedObjectFlag flag);

    hkArray<hkbLayer*> m_layers;
    short m_indexOfSyncMasterChild;
    unsigned short m_flags;
    int m_numActiveLayers;
    hkLayerInternalStates m_layerInternalStates;
    unsigned char m_initSync;
    unsigned char m_paddingB1_B8[0xb8 - 0xb1];
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

// src: PC_PDB_2019 0x141eebe80
hkbLayerGenerator::hkbLayerGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0xa;
    }
}
}   // namespace ns_hkbLayerGenerator_ctor_hkFinishLoadedObjectFlag
