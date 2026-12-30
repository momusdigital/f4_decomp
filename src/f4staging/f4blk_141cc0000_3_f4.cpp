// src/f4staging/f4blk_141cc0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiObject.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <windows.h>
#include <new>

// @f4 0x141cc3050
namespace f4m_141cc3050 {
extern "C" {
extern const unsigned int DAT_1436d8ca8, DAT_1436d8cac;

extern unsigned int DAT_145c08ea0;
extern const char DAT_1438488fc;
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
}

template <class T, class Allocator> class BSTArray {
public:
    Allocator allocator;
    BSTArrayBase count;
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&count); }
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
extern "C" const NiPoint3 DAT_1438487d0;

class NiCloningProcess {
public:
    CloneMap<NiObject*> cloneMap;
    CloneMap<bool> processMap;
    unsigned int copyType;
    char appendChar;
    NiPoint3 scale;

    NiCloningProcess() : cloneMap(&DAT_1436d8ca8), processMap(&DAT_1436d8cac),
        copyType(DAT_145c08ea0), appendChar(DAT_1438488fc), scale(DAT_1438487d0) {}
};

class BSGeometry;
extern "C" void FUN_141bb1600(BSGeometry*, uint64_t);

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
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
    uint64_t GetVertexDesc() const;
    void SetVertexDesc(uint64_t desc) { FUN_141bb1600(this, desc); }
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
extern "C" InstanceRenderer* DAT_145c08f08;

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
    uiMaxInstancesPerGroup = DAT_145c08f08->vtable->setupInstances(DAT_145c08f08, this, auiMaxInstances);
}
}   // namespace f4m_141cc3050

// @f4 0x141cc31d0
namespace f4m_141cc31d0 {
// src: PC_PDB_2019 0x141cc31d0
void FUN_141b10fd0(void* allocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(void* base);      // BSTArrayBase::BSTArrayBase

struct Renderer_145c08f08
{
    struct VTable
    {
        void* slots[45];
        unsigned int (*Slot45)(Renderer_145c08f08* self, void* shape, unsigned int maxInstances); // +0x168
    };
    VTable* vtbl;
};
extern Renderer_145c08f08* DAT_145c08f08;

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

struct Array_141cc31d0
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    Array_141cc31d0()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(&uiSize);
    }
};

class BSMultiStreamInstanceTriShape : public BSInstanceTriShape
{
public:
    BSMultiStreamInstanceTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount, unsigned int auiMaxInstances);
    virtual ~BSMultiStreamInstanceTriShape();
    Array_141cc31d0 kStreams;     // +0x170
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
    uiMaxInstances = DAT_145c08f08->vtbl->Slot45(DAT_145c08f08, this, auiMaxInstances);
}
}   // namespace f4m_141cc31d0

// @f4 0x141cc3270
namespace f4m_141cc3270 {
// Stand-ins for engine types whose full definitions live in other units.
// src: PC_PDB_2019 0x141cc3270

extern "C" void FUN_141b10fc0(void*);
extern "C" void FUN_141b11250(void*);
extern "C" void FUN_141bb6680(void*);
extern "C" void FUN_141b0f450(char*, unsigned int*);

extern "C" unsigned int DAT_1438cce00;
extern "C" volatile long DAT_145c08e70;

extern "C" MemoryManager DAT_1438cc980;

class NiRefObject {
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }
};

// The global attachment manager; its detach method sits at vtable slot 41.
struct AttachManager {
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
extern "C" AttachManager* DAT_145c08f08;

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
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

class BSTriShape {
public:
    virtual ~BSTriShape();
    char shapeData[0x168];
};

class BSInstanceTriShape : public BSTriShape {};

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
        DAT_145c08f08->DetachInstance(group->attachNode);
        group->NiRefObject::~NiRefObject();
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        DAT_1438cc980.Deallocate(group, false);
    }
}
}   // namespace f4m_141cc3270

// @f4 0x141cc3670
namespace f4m_141cc3670 {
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
extern "C" BSNonReentrantSpinLock DAT_146098d48;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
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

class BSMultiBoundShape : public NiObject {
public:
    unsigned int cullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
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
    DAT_146098d48.Lock();
    unsigned int index = GroupsA.Find(0);
    if (index == ~0u)
        index = GroupsA.Add(group);
    else
        GroupsA[index] = group;
    flags |= 0x800;
    worldBound.radius = 1.0f;
    DAT_146098d48.Unlock();
    ++uiActiveGroupCount;
    return index;
}
}   // namespace f4m_141cc3670

// @f4 0x141cc3bc0
namespace f4m_141cc3bc0 {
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
extern "C" BSNonReentrantSpinLock DAT_146098d48;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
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

class BSIOStreamTraits {
public:
    unsigned int Read(void* buffer, unsigned int bytes);
};
class BSIStream {
public:
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};

class BSMultiBoundShape : public NiObject {
public:
    unsigned int cullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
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
    DAT_146098d48.Lock();
    unsigned int index = GroupsA.Find(0);
    if (index == ~0u)
        index = GroupsA.Add(group);
    else
        GroupsA[index] = group;
    flags |= 0x800;
    worldBound.radius = 1.0f;
    DAT_146098d48.Unlock();
    ++uiActiveGroupCount;
    return index;
}
}   // namespace f4m_141cc3bc0

// @f4 0x141cc3d80
namespace f4m_141cc3d80 {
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
extern "C" BSNonReentrantSpinLock DAT_146098d48;
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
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

class BSMultiBoundShape : public NiObject {
public:
    unsigned int cullResult;
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    __declspec(align(16)) NiPoint3 center, halfExtents;
};

struct NiTransform {
    __declspec(align(16)) float rotation[3][4];
    float translation[3];
    float scale;
};
struct NiBound { float center[3], radius; };
class NiObjectNET : public NiObject {
public:
    const char* name;
    class NiTimeController* controllers;
    class NiExtraDataContainer* extra;
};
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

extern "C" BSTArray<BSMultiStreamInstanceTriShape::GroupAttachTask, BSTArrayHeapAllocator> DAT_146098d30;

// src: PC_PDB_2019 0x141cc3d80
void BSMultiStreamInstanceTriShape::AddGroupQueued(const GroupHeader& arGroupHeader, unsigned short* apfInstanceData, BSTArray<unsigned int, BSTArrayHeapAllocator>& arHandles)
{
    InstanceGroup* group = new InstanceGroup(arGroupHeader.BoundCenter, arGroupHeader.BoundExtent, true,
        uiNumTrianglesPerInstance * arGroupHeader.uiInstanceCount, arGroupHeader.uiInstanceCount,
        apfInstanceData, arGroupHeader.uiFloatsPerInstance);
    DAT_146098d48.Lock();
    DAT_146098d30.Add(this, group, &arHandles);
    flags |= 0x800;
    worldBound.radius = 1.0f;
    DAT_146098d48.Unlock();
}
}   // namespace f4m_141cc3d80
