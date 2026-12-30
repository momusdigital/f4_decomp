// Functions of bsmain/BSMultiStreamInstanceTriShape in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiObject.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <windows.h>
#include <new>
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/NiCloningProcess.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSInstanceTriShape.h"
#include "types/BSMultiBoundShape.h"
#include "types/BSIOStreamTraits.h"
#include "types/ScrapHeap.h"

// @f4 0x141cc2e90  bsmain/BSMultiStreamInstanceTriShape.cpp:34
namespace ns_BSMultiStreamInstanceTriShape_CreateClone {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int etMemContextS;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};





static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct InstanceGroup;
    BSMultiStreamInstanceTriShape();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 16, true); }
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

// src: PC_PDB_2019 0x141cc2e90
NiObject* BSMultiStreamInstanceTriShape::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(0x3B);
    BSMultiStreamInstanceTriShape* clone = new BSMultiStreamInstanceTriShape();
    CopyMembers(clone, kCloning);
    clone->uiNumTrianglesPerInstance = uiNumTrianglesPerInstance;
    clone->uiMaxInstancesPerGroup = uiMaxInstancesPerGroup;
    clone->fMaxFar = fMaxFar;
    return clone;
}
}   // namespace ns_BSMultiStreamInstanceTriShape_CreateClone

// @f4 0x141cc3050  bsmain/BSMultiStreamInstanceTriShape.cpp:101
namespace ns_BSMultiStreamInstanceTriShape_ctor_BSTriShape {
extern "C" {
extern const unsigned int BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256, BSTScatterTableKernel_deadbeef_NiObject_bool_256;

extern unsigned int NiObjectNET_ms_eCopyType;
extern const char NiObjectNET_ms_cAppendCharacter;
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
}

template <class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&count); }
};

struct CloneTableStorage {
    unsigned int reserved;
    unsigned int capacity, freeSlots, lastFree;
    const unsigned int* sentinel;
    void* allocatorState;
    void* entries;

    CloneTableStorage(const unsigned int* stop) : capacity(0), freeSlots(0), lastFree(0),
        sentinel(stop), entries(0) {}
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, template <class, class> class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class K, class V, template <class, class> class Storage, class Hash, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits;

template <class Traits> class BSTScatterTableBase : public CloneTableStorage {
protected:
    BSTScatterTableBase(const unsigned int* sentinel) : CloneTableStorage(sentinel) {}
    ~BSTScatterTableBase();
};

template <class V> struct CloneMapTraits {
    typedef BSTScatterTableTraits<NiObject*, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<NiObject*>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, V, BSTScatterTableDefaultKVStorage> >,
        256> Type;
};
struct CloneMapPolicy { void* storagePolicy; };
template <class V> class CloneMap : public CloneMapPolicy, public BSTScatterTableBase<typename CloneMapTraits<V>::Type> {
public:
    CloneMap(const unsigned int* sentinel) : BSTScatterTableBase<typename CloneMapTraits<V>::Type>(sentinel) {}
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern "C" const NiPoint3 NiPoint3_UNIT_ALL;

class NiCloningProcess {
public:
    CloneMap<NiObject*> cloneMap;
    CloneMap<bool> processMap;
    unsigned int copyType;
    char appendChar;
    NiPoint3 scale;

    NiCloningProcess() : cloneMap(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), processMap(&BSTScatterTableKernel_deadbeef_NiObject_bool_256),
        copyType(NiObjectNET_ms_eCopyType), appendChar(NiObjectNET_ms_cAppendCharacter), scale(NiPoint3_UNIT_ALL) {}
};

class BSGeometry;
extern "C" void BSGeometry_SetVertexDesc(BSGeometry*, uint64_t);

class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};

class BSGeometry : public NiAVObject {
public:
    uint64_t GetVertexDesc() const;
    void SetVertexDesc(uint64_t desc) { BSGeometry_SetVertexDesc(this, desc); }
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    void CopyMembers(BSTriShape*, NiCloningProcess&);
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct InstanceGroup;
    BSMultiStreamInstanceTriShape(BSTriShape* apTriShape, unsigned int auiMaxInstances);
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

struct InstanceRenderer;
struct InstanceRendererVTable {
    void* earlierMethods[45];
    unsigned int (*setupInstances)(InstanceRenderer*, BSMultiStreamInstanceTriShape*, unsigned int);
};
struct InstanceRenderer { InstanceRendererVTable* vtable; };
extern "C" InstanceRenderer* IRendererResourceManager_pInstance;

// src: PC_PDB_2019 0x141cc3050
BSMultiStreamInstanceTriShape::BSMultiStreamInstanceTriShape(BSTriShape* apTriShape, unsigned int auiMaxInstances) :
    uiNumTrianglesPerInstance(0), uiMaxInstancesPerGroup(0), fMaxFar(0),
    pfInstanceDataBuffer(0), uiCurrentGroupInstanceCount(0),
    uiCurrentGroupFloatsPerInstance(0), uiActiveGroupCount(0)
{
    NiCloningProcess kclone;
    apTriShape->CopyMembers(this, kclone);
    SetVertexDesc(GetVertexDesc() | 0x8000000000000080ull);
    type = 10;
    uiMaxInstancesPerGroup = IRendererResourceManager_pInstance->vtable->setupInstances(IRendererResourceManager_pInstance, this, auiMaxInstances);
}
}   // namespace ns_BSMultiStreamInstanceTriShape_ctor_BSTriShape

// @f4 0x141cc31d0  bsmain/BSMultiStreamInstanceTriShape.cpp:120
namespace ns_BSMultiStreamInstanceTriShape_ctor_uint64 {
// src: PC_PDB_2019 0x141cc31d0
void BSTArrayHeapAllocator_ctor(void* allocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* base);      // BSTArrayBase::BSTArrayBase

struct Renderer
{
    struct VTable
    {
        void* slots[45];
        unsigned int (*Slot45)(Renderer* self, void* shape, unsigned int maxInstances); // +0x168
    };
    VTable* vtbl;
};
extern Renderer* IRendererResourceManager_pInstance;

class BSTriShape
{
public:
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);
    virtual ~BSTriShape();
    char pad08[0x150];
    unsigned char ucType; // +0x158
    char pad159[0x17];
};

class BSInstanceTriShape : public BSTriShape
{
public:
    BSInstanceTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount)
        : BSTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount) {}
};

struct Array
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    Array()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&uiSize);
    }
};

class BSMultiStreamInstanceTriShape : public BSInstanceTriShape
{
public:
    BSMultiStreamInstanceTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiMaxInstances);
    virtual ~BSMultiStreamInstanceTriShape();
    Array kStreams;     // +0x170
    unsigned int uiField188;
    unsigned int uiMaxInstances;  // +0x18c
    unsigned int uiField190;
    void* pField198;
    void* pField1a0;
    unsigned int uiField1a8;
};

BSMultiStreamInstanceTriShape::BSMultiStreamInstanceTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiMaxInstances)
    : BSInstanceTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount),
      uiField188(0), uiMaxInstances(0), uiField190(0), pField198(0), pField1a0(0), uiField1a8(0)
{
    ucType = 10;
    uiMaxInstances = IRendererResourceManager_pInstance->vtbl->Slot45(IRendererResourceManager_pInstance, this, auiMaxInstances);
}
}   // namespace ns_BSMultiStreamInstanceTriShape_ctor_uint64

// @f4 0x141cc3270  bsmain/BSMultiStreamInstanceTriShape.cpp:166
namespace ns_BSMultiStreamInstanceTriShape_dtor {
// Stand-ins for engine types whose full definitions live in other units.
// src: PC_PDB_2019 0x141cc3270

extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" void MemoryManager_UpdateInitState(char*, unsigned int*);

extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" volatile long NiRefObject_ms_uiObjects;

extern "C" MemoryManager MemoryManager_Instance_cbuffer;

class NiRefObject {
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
};

// The global attachment manager; its detach method sits at vtable slot 41.
struct IRendererResourceManager {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40();
    virtual void DetachInstance(void*);
};
extern "C" IRendererResourceManager* IRendererResourceManager_pInstance;

struct InstanceGroup : NiRefObject {
    char reserved[0x38];
    void* attachNode;
};

struct InstanceGroupArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~InstanceGroupArray() {
        if (allocator.data) {
            allocator.Deallocate();
            uint32_t& count = base.size; count = 0;
        }
        if (allocator.data) {
            allocator.Deallocate();
            uint32_t& count = base.size; count = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};



class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    virtual ~BSMultiStreamInstanceTriShape();

private:
    InstanceGroupArray groups;
    char rest[0x28];
};

// src: PC_PDB_2019 0x141cc3270
BSMultiStreamInstanceTriShape::~BSMultiStreamInstanceTriShape() {
    for (uint32_t i = 0; i < groups.base.size; ++i) {
        InstanceGroup* group = static_cast<InstanceGroup**>(groups.allocator.data)[i];
        if (!group)
            continue;
        IRendererResourceManager_pInstance->DetachInstance(group->attachNode);
        typedef ns_BSMultiStreamInstanceTriShape_dtor::NiRefObject Base;
        group->Base::~Base();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(group, false);
    }
}
}   // namespace ns_BSMultiStreamInstanceTriShape_dtor

// @f4 0x141cc3670  bsmain/BSMultiStreamInstanceTriShape.cpp:390
namespace ns_BSMultiStreamInstanceTriShape_AddGroup_GroupHeader {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};
extern "C" BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


template<class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    T& operator[](unsigned int i) { return static_cast<T*>(allocator.data)[i]; }

    unsigned int Find(const T& target) const {
        unsigned int found = ~0u;
        for (unsigned int i = 0; i < count.size && found == ~0u; ++i) {
            if (static_cast<T*>(allocator.data)[i] == target)
                found = i;
        }
        return found;
    }

    unsigned int Add(const T& value) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (&(*this)[index]) T(value);
        return index;
    }
};

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiBound { float center[3], radius; };
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct GroupHeader {
        NiPoint3 BoundCenter, BoundExtent;
        unsigned int uiTriangleCount, uiInstanceCount, uiFloatsPerInstance;
    };
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        InstanceGroup(const NiPoint3&, const NiPoint3&, bool, unsigned int, unsigned int, unsigned short*, unsigned int);
        static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 0, false); }
    };
    unsigned int AddGroup(const GroupHeader& arGroupHeader, unsigned short* apfInstanceData);
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup size");

// src: PC_PDB_2019 0x141cc3670
unsigned int BSMultiStreamInstanceTriShape::AddGroup(const GroupHeader& arGroupHeader, unsigned short* apfInstanceData)
{
    InstanceGroup* group = new InstanceGroup(arGroupHeader.BoundCenter, arGroupHeader.BoundExtent, true,
        uiNumTrianglesPerInstance * arGroupHeader.uiInstanceCount, arGroupHeader.uiInstanceCount,
        apfInstanceData, arGroupHeader.uiFloatsPerInstance);
    BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
    unsigned int index = GroupsA.Find(0);
    if (index == ~0u)
        index = GroupsA.Add(group);
    else
        GroupsA[index] = group;
    flags |= 0x800;
    worldBound.radius = 1.0f;
    BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
    ++uiActiveGroupCount;
    return index;
}
}   // namespace ns_BSMultiStreamInstanceTriShape_AddGroup_GroupHeader

// @f4 0x141cc3bc0  bsmain/BSMultiStreamInstanceTriShape.cpp:296
namespace ns_BSMultiStreamInstanceTriShape_AddGroup_BSIStream {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};
extern "C" BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


template<class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    T& operator[](unsigned int i) { return static_cast<T*>(allocator.data)[i]; }

    unsigned int Find(const T& target) const {
        unsigned int found = ~0u;
        for (unsigned int i = 0; i < count.size && found == ~0u; ++i) {
            if (static_cast<T*>(allocator.data)[i] == target)
                found = i;
        }
        return found;
    }

    unsigned int Add(const T& value) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (&(*this)[index]) T(value);
        return index;
    }
};

class BSIStream {
public:
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiBound { float center[3], radius; };
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct GroupHeader {
        NiPoint3 BoundCenter, BoundExtent;
        unsigned int uiTriangleCount, uiInstanceCount, uiFloatsPerInstance;
    };
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        InstanceGroup(const NiPoint3&, const NiPoint3&, bool, unsigned int, unsigned int, BSIStream*, unsigned int);
        static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 0, false); }
    };
    unsigned int AddGroup(BSIStream* apIStream);
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup size");

// src: PC_PDB_2019 0x141cc3bc0
unsigned int BSMultiStreamInstanceTriShape::AddGroup(BSIStream* apIStream)
{
    GroupHeader gh;
    apIStream->traits.Read(&gh, sizeof(gh));
    InstanceGroup* group = new InstanceGroup(gh.BoundCenter, gh.BoundExtent, true, gh.uiTriangleCount,
        gh.uiInstanceCount, apIStream, gh.uiFloatsPerInstance);
    BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
    unsigned int index = GroupsA.Find(0);
    if (index == ~0u)
        index = GroupsA.Add(group);
    else
        GroupsA[index] = group;
    flags |= 0x800;
    worldBound.radius = 1.0f;
    BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
    ++uiActiveGroupCount;
    return index;
}
}   // namespace ns_BSMultiStreamInstanceTriShape_AddGroup_BSIStream

// @f4 0x141cc3d80  bsmain/BSMultiStreamInstanceTriShape.cpp:448
namespace ns_BSMultiStreamInstanceTriShape_AddGroupQueued_GroupHeader {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};
extern "C" BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


template<class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    T& operator[](unsigned int i) { return static_cast<T*>(allocator.data)[i]; }

    template<class A, class B, class C> void Add(A first, B second, C third) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (&(*this)[index]) T(first, second, third);
    }
};

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiBound { float center[3], radius; };
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct GroupHeader {
        NiPoint3 BoundCenter, BoundExtent;
        unsigned int uiTriangleCount, uiInstanceCount, uiFloatsPerInstance;
    };
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        InstanceGroup(const NiPoint3&, const NiPoint3&, bool, unsigned int, unsigned int, unsigned short*, unsigned int);
        static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 0, false); }
    };
    struct GroupAttachTask {
        BSMultiStreamInstanceTriShape* shape;
        InstanceGroup* group;
        BSTArray<unsigned int, BSTArrayHeapAllocator>* handles;

        GroupAttachTask(BSMultiStreamInstanceTriShape* s, InstanceGroup* g, BSTArray<unsigned int, BSTArrayHeapAllocator>* h) :
            shape(s), group(g), handles(h) {}
    };
    void AddGroupQueued(const GroupHeader& arGroupHeader, unsigned short* apfInstanceData, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles);
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup size");

extern "C" BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> BSMultiStreamInstanceTriShape_GroupAttachQueue;

// src: PC_PDB_2019 0x141cc3d80
void BSMultiStreamInstanceTriShape::AddGroupQueued(const GroupHeader& arGroupHeader, unsigned short* apfInstanceData, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles)
{
    InstanceGroup* group = new InstanceGroup(arGroupHeader.BoundCenter, arGroupHeader.BoundExtent, true,
        uiNumTrianglesPerInstance * arGroupHeader.uiInstanceCount, arGroupHeader.uiInstanceCount,
        apfInstanceData, arGroupHeader.uiFloatsPerInstance);
    BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
    BSMultiStreamInstanceTriShape_GroupAttachQueue.Add(this, group, &arHandles);
    flags |= 0x800;
    worldBound.radius = 1.0f;
    BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
}
}   // namespace ns_BSMultiStreamInstanceTriShape_AddGroupQueued_GroupHeader

// @f4 0x141cc3f00  bsmain/BSMultiStreamInstanceTriShape.cpp:474
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSMultiStreamInstanceTriShape_AddGroupQueued_float {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Gamebryo's NiMath helpers (NiMath.h).
inline float NiMin(float a, float b) { return a >= b ? b : a; }
inline float NiMax(float a, float b) { return a > b ? a : b; }

float BSUtilities_ConvertHalfToFloat(unsigned short ausHalf);   // BSUtilities::ConvertHalfToFloat (PC_PDB_2019; not bound in the symbol map)

// The renderer's resource interface; only the slot used here is named.
class IRendererResourceManager
{
public:
    virtual ~IRendererResourceManager();
    virtual void UnknownVirtual08() = 0; virtual void UnknownVirtual10() = 0; virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0; virtual void UnknownVirtual28() = 0; virtual void UnknownVirtual30() = 0;
    virtual void UnknownVirtual38() = 0; virtual void UnknownVirtual40() = 0; virtual void UnknownVirtual48() = 0;
    virtual void UnknownVirtual50() = 0; virtual void UnknownVirtual58() = 0; virtual void UnknownVirtual60() = 0;
    virtual void UnknownVirtual68() = 0; virtual void UnknownVirtual70() = 0; virtual void UnknownVirtual78() = 0;
    virtual void UnknownVirtual80() = 0; virtual void UnknownVirtual88() = 0; virtual void UnknownVirtual90() = 0;
    virtual void UnknownVirtual98() = 0; virtual void UnknownVirtualA0() = 0; virtual void UnknownVirtualA8() = 0;
    virtual void UnknownVirtualB0() = 0; virtual void UnknownVirtualB8() = 0; virtual void UnknownVirtualC0() = 0;
    virtual void UnknownVirtualC8() = 0; virtual void UnknownVirtualD0() = 0; virtual void UnknownVirtualD8() = 0;
    virtual void UnknownVirtualE0() = 0; virtual void UnknownVirtualE8() = 0; virtual void UnknownVirtualF0() = 0;
    virtual void UnknownVirtualF8() = 0; virtual void UnknownVirtual100() = 0; virtual void UnknownVirtual108() = 0;
    virtual void UnknownVirtual110() = 0; virtual void UnknownVirtual118() = 0; virtual void UnknownVirtual120() = 0;
    virtual void UnknownVirtual128() = 0; virtual void UnknownVirtual130() = 0; virtual void UnknownVirtual138() = 0;
    // Creates the buffer of the instance data (reasoned name; 0x148 releases it).
    virtual void* CreateInstanceBuffer(const unsigned int& auiSize, void* apData, unsigned int auiFlags, void* apInitData) = 0;
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;
extern const float real_7f7fffff;   // FLT_MAX
extern const float real_ff7fffff;   // -FLT_MAX

// src: PC_PDB_2019 (NiPoint3A: an aligned NiPoint3, 16 bytes)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class BSMultiBoundShape : public NiObject
{
public:
    BSMultiBoundShape();

    unsigned int uiCullResult;   // 0x10 (name is a guess)
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    // @f4-second-body 0x140185860
    BSMultiBoundAABB(const NiPoint3& arCenter, const NiPoint3& arHalfExtents)
    {
        kCenter.x = arCenter.x;
        kCenter.y = arCenter.y;
        kCenter.z = arCenter.z;
        kHalfExtents.x = arHalfExtents.x;
        kHalfExtents.y = arHalfExtents.y;
        kHalfExtents.z = arHalfExtents.z;
    }
    virtual ~BSMultiBoundAABB();

    NiPoint3A kCenter;        // 0x20
    NiPoint3A kHalfExtents;   // 0x30
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes); the game inlines Lock and Unlock (kept copy of Lock: 0x140004c90)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
            if (uiSpins < 10000)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;   // PDB: unsigned int
};

namespace GroupAttachQueue
{
    // The engine's array template, cut down to the member used here.
    template <class T, class Allocator>
    class BSTArray : public Allocator, public BSTArrayBase
    {
    public:
        // src: PC_PDB_2019 0x141cc4e90 (Add<BSMultiStreamInstanceTriShape*, InstanceGroup*, BSTArray<unsigned int>*>)
        template <class A1, class A2, class A3>
        uint32_t Add(A1 a1, A2 a2, A3 a3)
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
            if (uiIndex != 0xFFFFFFFF)
                new (static_cast<T*>(this->data) + uiIndex) T(a1, a2, a3);
            return uiIndex;
        }
    };
}

class BSMultiStreamInstanceTriShape
{
public:
    // One group of instances and its bound.  src: PC_PDB_2019 (type and constructor)
    struct InstanceGroup
    {
        static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

        // @f4-second-body 0x141cc5110
        InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, bool abVisible, unsigned int auiNumTriangles,
            unsigned int auiNumInstances, unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance)
            : kBound(arCenter, arHalfExtents), uiNumTriangles(auiNumTriangles), uiNumInstances(auiNumInstances),
              bVisible(abVisible), bCulled(false)
        {
            unsigned int uiSize = auiNumInstances * auiFloatsPerInstance * 2;
            pInstanceBuffer = IRendererResourceManager_pInstance->CreateInstanceBuffer(uiSize, apfInstanceData, 0, 0);
        }

        BSMultiBoundAABB kBound;     // 0x00
        void* pInstanceBuffer;       // 0x40
        unsigned int uiNumTriangles; // 0x48
        unsigned int uiNumInstances; // 0x4C
        bool bVisible;               // 0x50 (names of 0x50 and 0x51 are guesses)
        bool bCulled;                // 0x51
    };

    // A group waiting to be attached to its shape.  src: PC_PDB_2019 (type name)
    struct GroupAttachTask
    {
        GroupAttachTask(BSMultiStreamInstanceTriShape* apShape, InstanceGroup* apGroup, BSTArray<unsigned int, BSTArrayHeapAllocator>* apHandles)
            : pShape(apShape), pGroup(apGroup), pHandles(apHandles)
        {
        }

        BSMultiStreamInstanceTriShape* pShape;
        InstanceGroup* pGroup;
        BSTArray<unsigned int, BSTArrayHeapAllocator>* pHandles;
    };

    void AddGroupQueued(unsigned int auiInstanceCount, unsigned short* apfInstanceData, unsigned int auiFloatsPerInstance,
        BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles, float afBoundRadius);

    void* vtable;                           // 0x000 (fields up to 0x170 belong to the bases)
    unsigned int m_uiRefCount;              // 0x008
    unsigned char ucUnknown0C[0x54];        // 0x00C
    NiPoint3 kLocalTranslate;               // 0x060
    unsigned char ucUnknown6C[0x50];        // 0x06C
    float fWorldBoundRadius;                // 0x0BC
    unsigned char ucUnknownC0[0x48];        // 0x0C0
    uint64_t uiFlags;                       // 0x108
    unsigned char ucUnknown110[0x60];       // 0x110
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;   // 0x170
    unsigned int uiNumTrianglesPerInstance; // 0x188
    unsigned int uiMaxInstancesPerGroup;    // 0x18C
    float fMaxFar;                          // 0x190
    unsigned short* pfInstanceDataBuffer;   // 0x198
    unsigned int uiCurrentGroupInstanceCount;     // 0x1A0
    unsigned int uiCurrentGroupFloatsPerInstance; // 0x1A4
    unsigned int uiActiveGroupCount;        // 0x1A8
};

extern GroupAttachQueue::BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> BSMultiStreamInstanceTriShape_GroupAttachQueue;   // the group attach queue
extern BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;   // its lock

// src: PC_PDB_2019 0x141cc3f00
void BSMultiStreamInstanceTriShape::AddGroupQueued(unsigned int auiInstanceCount, unsigned short* apfInstanceData,
    unsigned int auiFloatsPerInstance, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles, float afBoundRadius)
{
    NiPoint3 kMin(real_7f7fffff, real_7f7fffff, real_7f7fffff);
    NiPoint3 kMax(real_ff7fffff, real_ff7fffff, real_ff7fffff);

    unsigned short* pfData = apfInstanceData;
    for (unsigned int i = 0; i < auiInstanceCount; ++i)
    {
        kMin.x = NiMin(kMin.x, BSUtilities_ConvertHalfToFloat(*pfData) + kLocalTranslate.x);
        kMax.x = NiMax(kMax.x, BSUtilities_ConvertHalfToFloat(*pfData++) + kLocalTranslate.x);
        kMin.y = NiMin(kMin.y, BSUtilities_ConvertHalfToFloat(*pfData) + kLocalTranslate.y);
        kMax.y = NiMax(kMax.y, BSUtilities_ConvertHalfToFloat(*pfData++) + kLocalTranslate.y);
        kMin.z = NiMin(kMin.z, BSUtilities_ConvertHalfToFloat(*pfData));
        kMax.z = NiMax(kMax.z, BSUtilities_ConvertHalfToFloat(*pfData++));
        pfData += auiFloatsPerInstance - 3;
    }

    kMin.x -= afBoundRadius;
    kMin.y -= afBoundRadius;
    kMax.x += afBoundRadius;
    kMax.y += afBoundRadius;

    NiPoint3 kCenter = (kMax - kMin) * 0.5f + kMin;
    InstanceGroup* pGroup = new InstanceGroup(kCenter, kMax - kCenter, true, uiNumTrianglesPerInstance * auiInstanceCount,
        auiInstanceCount, apfInstanceData, auiFloatsPerInstance);

    BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
    BSMultiStreamInstanceTriShape_GroupAttachQueue.Add(this, pGroup, &arHandles);
    uiFlags |= 0x800;
    fWorldBoundRadius = 1.0f;
    BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
}
}   // namespace ns_BSMultiStreamInstanceTriShape_AddGroupQueued_float
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141cc4270  bsmain/BSMultiStreamInstanceTriShape.cpp:421
namespace ns_BSMultiStreamInstanceTriShape_AddGroupQueued_BSIStream {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};
extern "C" BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


template<class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;

    T& operator[](unsigned int i) { return static_cast<T*>(allocator.data)[i]; }

    template<class A, class B, class C> void Add(A first, B second, C third) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int index = count.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != ~0u)
            new (&(*this)[index]) T(first, second, third);
    }
};

class BSIStream {
public:
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiBound { float center[3], radius; };
class NiAVObject : public NiObjectNET {
public:
    class NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    class NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound modelBound;
    class NiProperty* properties[2];
    void* skinInstance;
    void* rendererData;
    uint64_t vertexDesc;
    unsigned char type;
    bool registered;
};

class BSTriShape : public BSGeometry {
public:
    BSTriShape();
    unsigned int TriangleCount;
    unsigned short VertexCount;

};

static_assert(sizeof(BSTriShape) == 0x170, "BSTriShape layout");
class BSInstanceTriShape : public BSTriShape {};
class BSMultiStreamInstanceTriShape : public BSInstanceTriShape {
public:
    struct GroupHeader {
        NiPoint3 BoundCenter, BoundExtent;
        unsigned int uiTriangleCount, uiInstanceCount, uiFloatsPerInstance;
    };
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        InstanceGroup(const NiPoint3&, const NiPoint3&, bool, unsigned int, unsigned int, BSIStream*, unsigned int);
        static void* operator new(size_t size) { return MemoryManager::GetSingleton()->Allocate(size, 0, false); }
    };
    struct GroupAttachTask {
        BSMultiStreamInstanceTriShape* shape;
        InstanceGroup* group;
        BSTArray<unsigned int, BSTArrayHeapAllocator>* handles;

        GroupAttachTask(BSMultiStreamInstanceTriShape* s, InstanceGroup* g, BSTArray<unsigned int, BSTArrayHeapAllocator>* h) :
            shape(s), group(g), handles(h) {}
    };
    void AddGroupQueued(BSIStream* apIStream, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles);
    virtual ~BSMultiStreamInstanceTriShape();
    BSTArray<InstanceGroup*, BSTArrayHeapAllocator> GroupsA;
    unsigned int uiNumTrianglesPerInstance, uiMaxInstancesPerGroup;
    float fMaxFar;
    unsigned short* pfInstanceDataBuffer;
    unsigned int uiCurrentGroupInstanceCount, uiCurrentGroupFloatsPerInstance, uiActiveGroupCount;
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup size");

extern "C" BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> BSMultiStreamInstanceTriShape_GroupAttachQueue;

// src: PC_PDB_2019 0x141cc4270
void BSMultiStreamInstanceTriShape::AddGroupQueued(BSIStream* apIStream, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles)
{
    GroupHeader gh;
    apIStream->traits.Read(&gh, sizeof(gh));
    InstanceGroup* group = new InstanceGroup(gh.BoundCenter, gh.BoundExtent, true, gh.uiTriangleCount,
        gh.uiInstanceCount, apIStream, gh.uiFloatsPerInstance);
    BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
    BSMultiStreamInstanceTriShape_GroupAttachQueue.Add(this, group, &arHandles);
    flags |= 0x800;
    worldBound.radius = 1.0f;
    BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
}
}   // namespace ns_BSMultiStreamInstanceTriShape_AddGroupQueued_BSIStream

// @f4 0x141cc4d30  bsmain/BSMultiStreamInstanceTriShape.cpp:276
namespace ns_BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue_BSTArray {
class BSNonReentrantSpinLock {
public:
    void Lock() {
        unsigned int attempts = 0;
        while (InterlockedCompareExchange(&owner, 1, 0)) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        InterlockedExchange(&owner, 0);
    }
private:
    LONG owner;
};

extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" LONG NiRefObject_ms_uiObjects;
class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class NiRefObject {
public:
    virtual ~NiRefObject() { InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis();
    unsigned int refCount;
};
class BSMultiBoundShape : public NiRefObject {
public:
    unsigned int cullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) float center[3];
    __declspec(align(16)) float halfExtents[3];
};

struct InstanceRenderer;
struct InstanceRendererVTable {
    void* earlierMethods[41];
    void (*releaseVertexStream)(InstanceRenderer*, void*);
};
struct InstanceRenderer { InstanceRendererVTable* vtable; };
extern "C" InstanceRenderer* IRendererResourceManager_pInstance;

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
    void RemoveAt(unsigned int i) {
        unsigned int tail = this->size - i - 1;
        unsigned int moveCount = tail < 1 ? tail : 1;
        this->MoveItems(this->data, i, this->size - moveCount, moveCount, sizeof(T));
        --this->size;
    }
};

class BSMultiStreamInstanceTriShape {
public:
    struct InstanceGroup {
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;

        ~InstanceGroup() { IRendererResourceManager_pInstance->vtable->releaseVertexStream(IRendererResourceManager_pInstance, pVertexStream); }
        static void operator delete(void* p) { MemoryManager::GetSingleton()->Deallocate(p, false); }
    };
    struct GroupAttachTask {
        BSMultiStreamInstanceTriShape* shape;
        InstanceGroup* group;
        BSTArray<unsigned int>* handles;
    };
    static void RemoveFromGroupAttachQueue(BSTArray<unsigned int>* apHandles);
};
extern "C" BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask> BSMultiStreamInstanceTriShape_GroupAttachQueue;
extern "C" BSNonReentrantSpinLock BSMultiStreamInstanceTriShape_AddGroupLock;

// src: PC_PDB_2019 0x141cc4d30
void BSMultiStreamInstanceTriShape::RemoveFromGroupAttachQueue(BSTArray<unsigned int>* apHandles)
{
    BSMultiStreamInstanceTriShape_AddGroupLock.Lock();
    for (unsigned int i = 0; i < BSMultiStreamInstanceTriShape_GroupAttachQueue.size; ++i) {
        GroupAttachTask& task = BSMultiStreamInstanceTriShape_GroupAttachQueue[i];
        if (apHandles == task.handles) {
            delete task.group;
            BSMultiStreamInstanceTriShape_GroupAttachQueue.RemoveAt(i);
            --i;
        }
    }
    BSMultiStreamInstanceTriShape_AddGroupLock.Unlock();
}
}   // namespace ns_BSMultiStreamInstanceTriShape_RemoveFromGroupAttachQueue_BSTArray

// @f4 0x141cc51d0  bsmain/BSMultiStreamInstanceTriShape.cpp:68
namespace ns_BSMultiStreamInstanceTriShape_InstanceGroup_ctor_BSIStream {
class BSMultiBoundShape : public NiObject {
public:
    BSMultiBoundShape();
    virtual ~BSMultiBoundShape();
    unsigned int cullResult;
};

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    BSMultiBoundAABB(const NiPoint3& c, const NiPoint3& h) : center(c), halfExtents(h) {}
    virtual ~BSMultiBoundAABB();
    __declspec(align(16)) NiPoint3 center;
    __declspec(align(16)) NiPoint3 halfExtents;
};

class BSIStream {
public:
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};


extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap();

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};

struct InstanceRenderer;
struct InstanceRendererVTable {
    void* earlierMethods[40];
    void* (*createVertexStream)(InstanceRenderer*, unsigned int*, const void*, unsigned int, void*);
};
struct InstanceRenderer { InstanceRendererVTable* vtable; };
extern "C" InstanceRenderer* IRendererResourceManager_pInstance;

class BSMultiStreamInstanceTriShape {
public:
    struct InstanceGroup {
        InstanceGroup(const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible,
            unsigned int auiNumTriangles, unsigned int auiInstanceCount, BSIStream* apIStream,
            unsigned int auiFloatsPerInstance);
        BSMultiBoundAABB Bound;
        void* pVertexStream;
        unsigned int uiNumTriangles, uiInstanceCount;
        bool bVisible, bHidden;
    };
};

static_assert(sizeof(BSMultiStreamInstanceTriShape::InstanceGroup) == 0x60, "InstanceGroup layout");

// src: PC_PDB_2019 0x141cc51d0
BSMultiStreamInstanceTriShape::InstanceGroup::InstanceGroup(
    const NiPoint3& arCenter, const NiPoint3& arHalfExtends, bool abVisible, unsigned int auiNumTriangles,
    unsigned int auiInstanceCount, BSIStream* apIStream, unsigned int auiFloatsPerInstance) :
    Bound(arCenter, arHalfExtends), uiNumTriangles(auiNumTriangles), uiInstanceCount(auiInstanceCount),
    bVisible(abVisible), bHidden(false)
{
    unsigned int uisize = auiInstanceCount * auiFloatsPerInstance * sizeof(unsigned short);
    void* buffer = MemoryManager::GetSingleton()->GetThreadScrapHeap()->Allocate(0x40000, 8);
    apIStream->traits.Read(buffer, uisize);
    pVertexStream = IRendererResourceManager_pInstance->vtable->createVertexStream(IRendererResourceManager_pInstance, &uisize, buffer, 0, 0);
    MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(buffer);
}
}   // namespace ns_BSMultiStreamInstanceTriShape_InstanceGroup_ctor_BSIStream
