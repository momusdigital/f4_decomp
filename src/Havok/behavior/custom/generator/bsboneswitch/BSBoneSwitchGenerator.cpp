// Functions of Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x141f5e640  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:31
namespace ns_BSBoneSwitchGenerator_ctor {
class hkbNode_ctor_hkbNodeType_ {
public:
    explicit hkbNode_ctor_hkbNodeType_(int nodeType) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x28];
    uint64_t flags;                 // 0x30
    unsigned char nodeTail[0x18];
};


// src: RTTI.
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode_ctor_hkbNodeType_ {
protected:
    explicit hkbGenerator(int nodeType) throw() : hkbNode_ctor_hkbNodeType_(nodeType), output(0) {}
private:
    hkbGeneratorPartitionInfo generatorState;
    hkbGeneratorSyncInfo* output;
    unsigned char generatorPadding[0x10];
};

struct BoneArray {
    BoneArray() throw() : data(0), size(0), capacityFlags(0x80000000u) {}
    void* data;
    uint32_t size;
    uint32_t capacityFlags;
};

// src: RTTI.
class BSBoneSwitchGenerator : public hkbGenerator {
public:
    BSBoneSwitchGenerator();
private:
    hkbGenerator* defaultGenerator;
    BoneArray children;
};

BSBoneSwitchGenerator::BSBoneSwitchGenerator()
    : hkbGenerator(0x11), defaultGenerator(0)
{
    flags |= 1;
}
}   // namespace ns_BSBoneSwitchGenerator_ctor

// @f4 0x141f5e6b0  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:39
namespace ns_BSBoneSwitchGenerator_ctor_hkFinishLoadedObjectFlag {
struct hkbGeneratorPartitionInfo
{
    uint8_t data[0x30];
};

struct hkbGenerator
{
    const void** vtable;
    uint8_t data[0x4f];
    uint8_t flags;
};

struct BSBoneSwitchGenerator : hkbGenerator
{
    uint8_t data90[0x10];
    hkbGeneratorPartitionInfo partitionInfo;
    uint8_t data80[0x10];
    hkbGenerator* m_pDefaultGenerator;
    uint8_t children[0x18];

    BSBoneSwitchGenerator(hkFinishLoadedObjectFlag aFlag);
};

extern const void* hkbGenerator_vftable[];
extern const void* BSBoneSwitchGenerator_vftable[];

void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbGenerator* obj, hkFinishLoadedObjectFlag aFlag);
void hkbGeneratorPartitionInfo_ctor(hkbGeneratorPartitionInfo* obj);

// src: PC_PDB_2019 0x141f5e6b0
BSBoneSwitchGenerator::BSBoneSwitchGenerator(hkFinishLoadedObjectFlag aFlag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(this, aFlag);
    this->vtable = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(reinterpret_cast<hkbGeneratorPartitionInfo*>(reinterpret_cast<uint8_t*>(this) + 0x50));
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(this) + 0x30) |= 1;
    bool finishing = aFlag.m_finishing != 0;
    this->vtable = BSBoneSwitchGenerator_vftable;
    if (finishing)
        reinterpret_cast<uint8_t*>(this)[0x43] = 0x11;
}
}   // namespace ns_BSBoneSwitchGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f5e860  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:89
namespace ns_BSBoneSwitchGenerator_collectBindables {
class BSBoneSwitchGenerator;

// src: reasoned. The node visitor handed down the behavior graph; vtable slot 0 visits one node.
class hkbBindableCollector {
public:
    virtual void Visit(BSBoneSwitchGenerator* node);
};

// src: reasoned. A child generator; vtable slot 4 passes a visitor through it.
class BSBoneSwitchGeneratorBoneData {
public:
    virtual ~BSBoneSwitchGeneratorBoneData();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void Accept(hkbBindableCollector& visitor);
};

// src: RTTI (.?AVBSBoneSwitchGenerator@@); fields from this function
class hkbVariableBindingSet;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbGenerator;
class BSBoneSwitchGenerator {
public:
    virtual ~BSBoneSwitchGenerator();

    void* unk08;
    hkbVariableBindingSet* m_variableBindingSet_m_pntr;
    void* m_cachedBindables_m_data;
    void* unk20;
    void* unk28;
    void* m_userData;
    void* m_name_m_stringAndFlag;
    void* unk40;
    hkbNodeInfo* m_nodeInfo;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    hkbGeneratorSyncInfo* m_syncInfo;
    void* unk80;
    void* unk88;
    hkbGenerator* m_pDefaultGenerator;
    BSBoneSwitchGeneratorBoneData** children;  // 98 (array storage)
    int32_t childCount;         // A0
};

// src: RTTI (slot 4 of BSBoneSwitchGenerator's vtable) and a reasoned name. Visits the generator, then passes the
// visitor through each of its child generators.
void Accept(BSBoneSwitchGenerator* generator, hkbBindableCollector& arCollector)
{
    arCollector.Visit(generator);
    int64_t count = generator->childCount;
    for (int64_t i = 0; i < count; ++i) {
        generator->children[i]->Accept(arCollector);
    }
}
}   // namespace ns_BSBoneSwitchGenerator_collectBindables

// @f4 0x141f5e8e0  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:104
struct Local8;
class Object;
struct Arg1;

struct Local8
{
	char pad00[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned __int64, void*);
};

struct Arg1
{
	unsigned __int64 u0;
};

void hkStringPtr_ctor(void*);
void hkStringPtr_dtor(void*);

void BSBoneSwitchGenerator_activate(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	hkStringPtr_ctor(&kLocal8);
	apThis->V13(apArg1->u0, &kLocal8);
	hkStringPtr_dtor(&kLocal8);
}

// @f4 0x141f5e930  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:112
class BSBoneSwitchGenerator;

// src: RTTI (slot 11 of BSBoneSwitchGenerator's vtable); the function's name is not known. Returns the child count at
// +0xA0, plus one when the default generator (+0x90) is set.
int BSBoneSwitchGenerator_getMaxNumChildren(BSBoneSwitchGenerator* object)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    return (*reinterpret_cast<void* const*>(bytes + 0x90) != 0) + *reinterpret_cast<const int*>(bytes + 0xA0);
}

// @f4 0x141f5e950  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:119
namespace ns_BSBoneSwitchGenerator_getChildren {
class hkbBindable : public hkReferencedObject {
  hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};
struct hkbNodeInfo;
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
};
class hkbNode : public hkbBindable {
public:
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  virtual void collectBindables();
  virtual void copyVariablesToMembers();
  virtual void copyVariableToEnable();
  virtual void activate();
  virtual void update();
  virtual void handleEvent();
  virtual void deactivate();
  virtual int getMaxNumChildren(int flags);
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};
struct hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
public:
  hkbGeneratorPartitionInfo m_partitionInfo;
  hkbGeneratorSyncInfo *m_syncInfo;
  char m_pad[4];
};
struct hkbBoneWeightArray;
struct BSBoneSwitchGeneratorBoneData : hkbBindable {
  hkbGenerator *m_pGenerator;
  hkRefPtr<hkbBoneWeightArray> m_spBoneWeight;
};
class BSBoneSwitchGenerator : public hkbGenerator {
  unsigned char unknown88[8];
  hkbGenerator *m_pDefaultGenerator;
  hkArray<BSBoneSwitchGeneratorBoneData *> m_ChildrenA;

public:
  virtual void getChildren(int flags, ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141f5e950
void BSBoneSwitchGenerator::getChildren(int aFlags, ChildrenInfo &arChildrenInfo) {
  int numChildren = getMaxNumChildren(aFlags);
  arChildrenInfo.m_childInfos.setSize(numChildren);
  int index = 0;
  if (m_pDefaultGenerator) {
    hkbNodeChildInfo &info = arChildrenInfo.m_childInfos[index];
    info.m_node = m_pDefaultGenerator;
    info.m_syncToParent = false;
    ++index;
  }
  const long long n = m_ChildrenA.getSize();
  for (long long i = 0; i < n; ++i) {
    hkbNodeChildInfo &info = arChildrenInfo.m_childInfos[index];
    info.m_node = m_ChildrenA.begin()[i]->m_pGenerator;
    info.m_syncToParent = false;
    ++index;
  }
}
}   // namespace ns_BSBoneSwitchGenerator_getChildren

// @f4 0x141f5ed10  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:191
namespace ns_BSBoneSwitchGenerator_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router

struct hkMemoryAllocator {
    virtual void Unused0();
    virtual void* BlockAlloc(int size);
};

struct LocalBSBoneSwitchGenerator;

void* BSBoneSwitchGenerator_ctor(void* memory, const LocalBSBoneSwitchGenerator* source);

// src: RTTI (slot 15 of BSBoneSwitchGenerator's vtable); the function's name is not known. Clones the generator: a
// 0xB0-byte block from the thread's heap, copy-constructed with BSBoneSwitchGenerator_ctor (null when out of memory).
void* BSBoneSwitchGenerator_cloneNode(const LocalBSBoneSwitchGenerator* object)
{
    char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* memory = (*reinterpret_cast<hkMemoryAllocator**>(router + 0x58))->BlockAlloc(0xB0);
    if (memory) {
        return BSBoneSwitchGenerator_ctor(memory, object);
    }
    return 0;
}
}   // namespace ns_BSBoneSwitchGenerator_cloneNode

// @f4 0x141f5ed60  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:204
struct Arg2;

struct Arg2
{
	unsigned __int64 u0;
};

void hkbGeneratorOutputUtils_copyGeneratorOutput(unsigned __int64, unsigned __int64);
void BSBoneSwitchGeneratorUtils_generateInternal(unsigned __int64, Arg2*, unsigned __int64);

void BSBoneSwitchGenerator_generate(unsigned __int64 auiArg0, void*, Arg2* apArg2, unsigned __int64 auiArg3)
{
	hkbGeneratorOutputUtils_copyGeneratorOutput(apArg2->u0, auiArg3);
	BSBoneSwitchGeneratorUtils_generateInternal(auiArg0, apArg2, auiArg3);
}

// @f4 0x141f5edb0  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:213
class BSBoneSwitchGenerator;

bool BSBoneSwitchGenerator_canRecycleOutput(const BSBoneSwitchGenerator*)
{
    return false;
}

// @f4 0x141f5edc0  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:219
namespace ns_BSBoneSwitchGenerator_updateSync {
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern void* hkbBehaviorGraph_getNodeClone(void* graph, void* generator);
extern void* hkbGeneratorSyncInfo_ctor(void* info);
extern void hkString_memCpy(void* destination, const void* source, size_t size);
struct GeneratorSyncContext { void* character; void* rootBehavior; };
// src: reasoned name; copies a selected generator's sync state and clears its mirrored flag.
void UpdateBoneSwitchGeneratorSync(void* generator, const GeneratorSyncContext* arContext)
{
    void* root = arContext->rootBehavior;
    void* graph;
    if (root)
        graph = root;
    else
        graph = *reinterpret_cast<void**>(static_cast<char*>(arContext->character) + 0x80);
    if (graph) {
        if (!root)
            root = *reinterpret_cast<void**>(static_cast<char*>(arContext->character) + 0x80);
        char* state = static_cast<char*>(generator);
        void* clone = hkbBehaviorGraph_getNodeClone(root, *reinterpret_cast<void**>(state + 0x90));
        const void* source = *reinterpret_cast<void**>(static_cast<char*>(clone) + 0x78);
        if (!*reinterpret_cast<void**>(state + 0x78)) {
            void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* allocator = *reinterpret_cast<void**>(static_cast<char*>(router) + 0x58);
            typedef void* (*Allocate)(void*, size_t);
            void* info = reinterpret_cast<hkMemoryAllocator*>(allocator)->blockAlloc(0xa8);
            if (info)
                info = hkbGeneratorSyncInfo_ctor(info);
            *reinterpret_cast<void**>(state + 0x78) = info;
        }
        void* info = *reinterpret_cast<void**>(state + 0x78);
        hkString_memCpy(info, source, 0xa8);
        *(static_cast<char*>(info) + 0x8e) = 0;
    }
}
}   // namespace ns_BSBoneSwitchGenerator_updateSync

// @f4 0x141f5f060  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_BSBoneSwitchGeneratorBoneData_hkContainerHeapAllocator_dtor {
// Havok heap interface; slot 4 returns a buffer to the heap.
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& requestedBytes);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator object.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Havok array of 8-byte elements on the container heap.
struct PointerArray {
    void hkArray_BSBoneSwitchGeneratorBoneData_hkContainerHeapAllocator_dtor();

    void** data;
    int size;
    int capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not owned.
void PointerArray::hkArray_BSBoneSwitchGeneratorBoneData_hkContainerHeapAllocator_dtor()
{
    size = 0;
    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(void*)));
    }
    data = 0;
    capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace ns_hkArray_BSBoneSwitchGeneratorBoneData_hkContainerHeapAllocator_dtor

// @f4 0x141f5f0d0  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.h:30
namespace ns_BSBoneSwitchGenerator_operator_new {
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
void* BSBoneSwitchGenerator_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSBoneSwitchGenerator_operator_new

// @f4 0x141f5f100  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGeneratorBoneData.h:31
namespace ns_BSBoneSwitchGeneratorBoneData_operator_new {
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
void* BSBoneSwitchGeneratorBoneData_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSBoneSwitchGeneratorBoneData_operator_new

// @f4 0x141f5f130  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.h:30
namespace ns_BSBoneSwitchGenerator_operator_delete {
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
void BSBoneSwitchGenerator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSBoneSwitchGenerator_operator_delete

// @f4 0x141f5f190
namespace ns_BSBoneSwitchGenerator_scalar_deleting_dtor {
// BSBoneSwitchGenerator_scalar_deleting_dtor: BSBoneSwitchGenerator, virtual function slot 0 (the deleting destructor).
// Runs the destructor body, then frees the object to the thread's Havok heap, using the stored
// allocation size unless it is the 0xffff marker (then the class size, 0xb0).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void Unk_00();
    virtual void blockAlloc();
    virtual void BlockFree(void* a_block, int a_bytes);
};

struct HavokMemoryRouter
{
    unsigned char pad00[0x58];
    hkMemoryAllocator* heap;
};

class BSBoneSwitchGenerator
{
public:
    virtual void Unk_00();

    BSBoneSwitchGenerator* BSBoneSwitchGenerator_scalar_deleting_dtor(unsigned int a_flags);
    void BSBoneSwitchGenerator_dtor();

    uint16_t pad08;
    uint16_t memSizeAndFlags;
};

BSBoneSwitchGenerator* BSBoneSwitchGenerator::BSBoneSwitchGenerator_scalar_deleting_dtor(unsigned int a_flags)
{
    BSBoneSwitchGenerator_dtor();
    if (a_flags & 1) {
        int size = 0xb0;
        if (memSizeAndFlags != 0xffff) {
            size = memSizeAndFlags;
        }
        static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace ns_BSBoneSwitchGenerator_scalar_deleting_dtor

// @f4 0x141f5f1f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_BSBoneSwitchGeneratorBoneData_clearAndDeallocate {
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
    void hkArrayBase_BSBoneSwitchGeneratorBoneData_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_BSBoneSwitchGeneratorBoneData_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_BSBoneSwitchGeneratorBoneData_clearAndDeallocate

// @f4 0x141f5f250  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_BSBoneSwitchGeneratorBoneData_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_BSBoneSwitchGeneratorBoneData_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_BSBoneSwitchGeneratorBoneData_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_BSBoneSwitchGeneratorBoneData_pushBack

// @f4 0x141f5f2a0  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_BSBoneSwitchGeneratorBoneData_reserveExactly {
struct ArrayAllocator;
struct ArrayStorage;
struct ReserveResult
{
    int32_t status;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator, ArrayStorage* array,
                   int32_t requestedCapacity, uint32_t elementSize);

struct ArrayStorage
{
    void* elements;
    int32_t size;
    int32_t capacityAndFlags;

    ReserveResult* hkArrayBase_BSBoneSwitchGeneratorBoneData_reserveExactly(ReserveResult* result, ArrayAllocator* allocator, int32_t requestedCapacity);
};

ReserveResult* ArrayStorage::hkArrayBase_BSBoneSwitchGeneratorBoneData_reserveExactly(ReserveResult* result, ArrayAllocator* alloc, int32_t n)
{
    if ((capacityAndFlags & 0x3fffffff) < n)
    {
        hkArrayUtil_reserve(result, alloc, this, n, sizeof(void*));
    }
    else
    {
        result->status = 0;
    }
    return result;
}
}   // namespace ns_hkArrayBase_BSBoneSwitchGeneratorBoneData_reserveExactly

// @f4 0x141f5f2f0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_bool_setSize_BSBoneSwitchGenerator {


// Havok array of bytes (hkArray<hkUint8>).
struct hkByteArray
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    uint8_t* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArrayBase_bool_setSize(hkMemoryAllocator& allocator, int size);
};

void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& allocator, void* array, int requestedCapacity, int sizeOfT);

// Resizes the array, growing the buffer to at least double its capacity when it is too small.
void hkByteArray::hkArrayBase_bool_setSize(hkMemoryAllocator& alloc, int size)
{
    if (getCapacity() < size)
    {
        int doubled = 2 * getCapacity();
        int newCapacity = size < doubled ? doubled : size;
        hkResult result;
        hkArrayUtil_reserve(&result, alloc, this, newCapacity, 1);
    }
    m_size = size;
}
}   // namespace ns_hkArrayBase_bool_setSize_BSBoneSwitchGenerator

// @f4 0x141f5f360  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_BSBoneSwitchGeneratorBoneData {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_BSBoneSwitchGeneratorBoneData(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_BSBoneSwitchGeneratorBoneData

// @f4 0x141f5f3d0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_BSBoneSwitchGeneratorBoneData_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_BSBoneSwitchGeneratorBoneData_hkContainerHeapAllocator_pushBack

// @f4 0x141f5f430  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_BSBoneSwitchGeneratorBoneData {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;



// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// src: RTTI (class key)
class BSBoneSwitchGeneratorBoneData;


// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for exactly n items.  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<BSBoneSwitchGeneratorBoneData*, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if (getCapacity() < size) {
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, size, sizeof(BSBoneSwitchGeneratorBoneData*));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_reserveExactly_BSBoneSwitchGeneratorBoneData

// @f4 0x141f5f480  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_bool_hkContainerHeapAllocator_setSize_BSBoneSwitchGenerator {
// src: PDB 1.10.155
struct hkArrayBase_bool {
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};


extern unsigned char hkContainerHeapAllocator_s_alloc[];

// hkArrayUtil::_reserve  // src: PDB 1.10.155
void hkArrayUtil_reserve(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);

// hkArray<bool,hkContainerHeapAllocator>::setSize  // src: PDB 1.10.155
void hkArray_bool_hkContainerHeapAllocator_setSize(hkArrayBase_bool* thisPtr, int size)
{
    int capacity = thisPtr->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size;
        if (size < doubled)
            newCapacity = doubled;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, &thisPtr->m_data, newCapacity, 1);
        thisPtr->m_size = size;
    } else {
        thisPtr->m_size = size;
    }
}
}   // namespace ns_hkArray_bool_hkContainerHeapAllocator_setSize_BSBoneSwitchGenerator
