// Functions of Havok/behavior/custom/modifier/bsistatemanager/BSiStateManagerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"

// @f4 0x141f67cf0  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.cpp:25
namespace ns_BSIStateManagerModifier_ctor {
// src: RTTI (BSIStateManagerModifier : hkbModifier, BSIStateManagerModifier::BSIStateManagerStateListener) and
// Havok's class shape. Constructor: the node part for node type 0x72, modifier enabled, state 0, an empty state
// array, the embedded state listener pointing back at this modifier, and bits 0-1 of the node flags at +0x30 set.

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

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// The state-manager interface part (no virtual functions of its own in this layout).
struct BSIStateManagerData
{
    BSIStateManagerData() : stateID(0) {}

    int32_t stateID;   // 00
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

// src: Havok (hkReferencedObject)
class __declspec(novtable) LocalHkReferencedObject
{
public:
    LocalHkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~LocalHkReferencedObject();

    uint32_t m_memSizeAndRefCount;   // 08
};

class BSIStateManagerModifier;

// src: RTTI (BSIStateManagerModifier)
class BSIStateManagerModifier : public hkbModifier, public BSIStateManagerData
{
public:
    // src: RTTI (BSIStateManagerModifier::BSIStateManagerStateListener)
    class BSIStateManagerStateListener : public LocalHkReferencedObject
    {
    public:
        BSIStateManagerStateListener() {}
        virtual ~BSIStateManagerStateListener();

        BSIStateManagerModifier* modifier;   // 10
    };

    BSIStateManagerModifier();
    virtual ~BSIStateManagerModifier();

    LocalHkArray<void*> states;              // 60
    BSIStateManagerStateListener listener;       // 70
};

BSIStateManagerModifier::BSIStateManagerModifier() : hkbModifier(0x72)
{
    flags |= 3;
    listener.modifier = this;
}
}   // namespace ns_BSIStateManagerModifier_ctor

// @f4 0x141f67d60  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.cpp:35
namespace ns_BSIStateManagerModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (BSIStateManagerModifier, BSIStateManagerModifier::BSIStateManagerStateListener) and Havok's
// serialization shape: the hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor_hkFinishLoadedObjectFlag), the
// embedded state listener pointing back at this modifier, sets bits 0-1 of the node flags (+0x30), and when the
// object is being finished, the node type 0x72 (+0x43).


class hkbNode;
void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x43 - 0x38];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;   // 50
};

// The state-manager interface part (no virtual functions of its own in this layout).
struct BSIStateManagerData
{
    BSIStateManagerData(hkFinishLoadedObjectFlag flag) {}

    int32_t stateID;   // 00
};

// src: Havok (hkArray<T>; the finish constructor leaves it as loaded)
template <class T>
struct LocalHkArray
{
    LocalHkArray(hkFinishLoadedObjectFlag flag) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkReferencedObject)
class __declspec(novtable) LocalHkReferencedObject
{
public:
    LocalHkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~LocalHkReferencedObject();

    uint32_t m_memSizeAndRefCount;   // 08
};

class BSIStateManagerModifier;

// src: RTTI (BSIStateManagerModifier)
class BSIStateManagerModifier : public hkbModifier, public BSIStateManagerData
{
public:
    // src: RTTI (BSIStateManagerModifier::BSIStateManagerStateListener)
    class BSIStateManagerStateListener : public LocalHkReferencedObject
    {
    public:
        BSIStateManagerStateListener() : modifier(0) {}
        virtual ~BSIStateManagerStateListener();

        BSIStateManagerModifier* modifier;   // 10
    };

    BSIStateManagerModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSIStateManagerModifier();

    LocalHkArray<void*> states;              // 60
    BSIStateManagerStateListener listener;       // 70
};

BSIStateManagerModifier::BSIStateManagerModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), BSIStateManagerData(flag), states(flag)
{
    flags |= 3;
    listener.modifier = this;
    if (flag.m_finishing)
        m_type = 0x72;
}
}   // namespace ns_BSIStateManagerModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f67e30  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.cpp:64
namespace ns_BSIStateManagerModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSIStateManagerModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x88);
    return mem ? BSIStateManagerModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSIStateManagerModifier_cloneNode

// @f4 0x141f67fe0  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.cpp:133
void* BSIStateManagerModifier_BSIStateManagerStateListener_clone(void* value)
{
    return value;
}

// @f4 0x141f67ff0  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.cpp:141
extern "C" void* hkbBehaviorGraph_getNodeClone(void* a, void* b);
extern "C" void BSIStateManagerModifier_OnStateEntry(void* self, void* a, void* b);

struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
};

struct Cls_b {
    void* ptr00;
    void* ptr08;
};

extern "C" void BSIStateManagerModifier_BSIStateManagerStateListener_onEnterImplementation(Cls* self, Cls_b* b, void* d)
{
    void* rcx = b->ptr08;
    if (rcx == nullptr) {
        rcx = *reinterpret_cast<void**>(static_cast<uint8_t*>(b->ptr00) + 0x80);
    }
    void* rdx = self->ptr10;
    if (rdx != nullptr && rcx != nullptr) {
        void* rax = hkbBehaviorGraph_getNodeClone(rcx, rdx);
        if (rax != nullptr && *(static_cast<uint8_t*>(rax) + 0x42) == 2) {
            BSIStateManagerModifier_OnStateEntry(rax, b, d);
        }
    }
}

// @f4 0x141f68060  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.cpp:112
namespace ns_BSIStateManagerModifier_OnStateEntry {
class hkbNode;
class hkbBehaviorGraph
{
public:
    hkbNode* getNodeTemplate(const hkbNode* apNode) const;
};

class hkbCharacter
{
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;      // 80
};

class hkbContext
{
public:
    hkbCharacter* m_character;              // 00
    hkbBehaviorGraph* m_rootBehavior;       // 08
};

class hkbStateMachine
{
public:
    struct ActiveTransitionInfo
    {
        char pad00[0x20];
        int m_toStateId;                    // 20
        int pad24;
    };
    char pad00[0xc0];
    int m_currentStateId;                   // c0
    char padc4[0xf0 - 0xc4];
    hkArray<ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;   // f0
};

class BSIStateManagerModifier
{
public:
    struct BSiStateData
    {
        hkbNode* m_pStateMachine;           // 00
        int m_iStateID;                     // 08
        int m_iStateManagerIndex;           // 0c
    };
    char pad00[0x30];
    unsigned __int64 m_flags;               // 30
    char pad38[0x58 - 0x38];
    int m_iStateVar;                        // 58
    hkArray<BSiStateData, hkContainerHeapAllocator> m_stateData;  // 60
protected:
    void OnStateEntry(const hkbContext& arContext, hkbStateMachine& arStateMachine);
};

// src: PC_PDB_2019 0x141f68060
void BSIStateManagerModifier::OnStateEntry(const hkbContext& arContext, hkbStateMachine& arStateMachine)
{
    hkbBehaviorGraph* pGraph = arContext.m_rootBehavior;
    if (!pGraph)
        pGraph = arContext.m_character->m_behaviorGraph;

    int iStateID;
    if (arStateMachine.m_activeTransitions.getSize() > 0)
        iStateID = arStateMachine.m_activeTransitions[(int)((unsigned)arStateMachine.m_activeTransitions.getSize() - 1)].m_toStateId;
    else
        iStateID = arStateMachine.m_currentStateId;

    m_flags &= ~1ull;

    hkBool bFound = false;
    for (int i = 0; !bFound && pGraph && i < m_stateData.getSize(); ++i)
    {
        hkbNode* pTemplate = pGraph->getNodeTemplate((const hkbNode*)&arStateMachine);
        if (pTemplate == m_stateData[i].m_pStateMachine && iStateID == m_stateData[i].m_iStateID)
        {
            m_iStateVar = m_stateData[i].m_iStateManagerIndex;
            bFound = true;
        }
    }
}
}   // namespace ns_BSIStateManagerModifier_OnStateEntry

// @f4 0x141f68330  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_BSIStateManagerModifier {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct BSiStateData {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    BSiStateData* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor_BSIStateManagerModifier();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_dtor_BSIStateManagerModifier()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(BSiStateData)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_dtor_BSIStateManagerModifier

// @f4 0x141f683a0  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.h:35
namespace ns_BSIStateManagerModifier_operator_new {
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
void* BSIStateManagerModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSIStateManagerModifier_operator_new

// @f4 0x141f683d0  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.h:35
namespace ns_BSIStateManagerModifier_operator_delete {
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
void BSIStateManagerModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSIStateManagerModifier_operator_delete

// @f4 0x141f68420  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_BSIStateManagerModifier {
struct Entry{void* first;void* second;Entry(const Entry& e):first(e.first),second(e.second){}};
struct Array;struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int*,Allocator*,Array*,int,int);
struct Array{Entry* data;int count,capacity;Array& hkArray_operator_assign_BSIStateManagerModifier(const Array&);};
Array& Array::hkArray_operator_assign_BSIStateManagerModifier(const Array& a){int total=a.count;int common=total>count?count:total;int cap=capacity&0x3fffffff;if(cap<total){int result;int doubled=cap*2;hkArrayUtil_reserve(&result,&hkContainerHeapAllocator_s_alloc,this,total<doubled?doubled:total,sizeof(Entry));}
 const Entry* sourceExisting=a.data;Entry* existing=data;for(int i=0;i<common;++i)existing[i]=sourceExisting[i];
 const Entry* input=a.data+common;Entry* destination=data+common;int remaining=total-common;for(int i=0;i<remaining;++i)new(destination+i) Entry(input[i]);count=total;return *this;}
}   // namespace ns_hkArray_operator_assign_BSIStateManagerModifier

// @f4 0x141f68530
namespace ns_BSIStateManagerModifier_scalar_deleting_dtor {
void BSIStateManagerModifier_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSIStateManagerModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSIStateManagerModifier(void* object, uint32_t flags) {
    BSIStateManagerModifier_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 136 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSIStateManagerModifier_scalar_deleting_dtor

// @f4 0x141f685a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_BSIStateManagerModifier_BSiStateData_clearAndDeallocate {
struct BSiStateData { void* agent; void* collidable; };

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
    BSiStateData* data;
    int count;
    int capacity;
    void hkArrayBase_BSIStateManagerModifier_BSiStateData_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_BSIStateManagerModifier_BSiStateData_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(BSiStateData));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_BSIStateManagerModifier_BSiStateData_clearAndDeallocate

// @f4 0x141f68600  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_BSIStateManagerModifier_BSiStateData_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_BSIStateManagerModifier_BSiStateData_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_BSIStateManagerModifier_BSiStateData_reserve

// @f4 0x141f68660  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_BSIStateManagerModifier {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_BSIStateManagerModifier(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_BSIStateManagerModifier

// @f4 0x141f686f0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_BSIStateManagerModifier_BSiStateData_copyFromArray {
// Reference: FNV Havok array assignment; explicit allocator and result-out ABI from target.
struct BSiStateData {void* first;void* second;};
inline void Copy(BSiStateData* d,const BSiStateData* p,int n){for(int i=0;i<n;++i)d[i]=p[i];}
inline void Construct(BSiStateData* d,int n,const BSiStateData* p){for(int i=0;i<n;++i)::new(d+i) BSiStateData(p[i]);}
struct Heap;
struct Array;
extern void hkArrayUtil_reserve(int*,Heap&,Array*,int,int);
struct Array {BSiStateData* data;int count,capacity;Array& hkArrayBase_BSIStateManagerModifier_BSiStateData_copyFromArray(Heap&,const Array&);};
Array& Array::hkArrayBase_BSIStateManagerModifier_BSiStateData_copyFromArray(Heap& alloc,const Array& a){int old=count;int total=a.count;int common=total>old?old:total;int available=capacity&0x3fffffff;if(available<total){int twice=2*available;int target=total<twice?twice:total;int result;hkArrayUtil_reserve(&result,alloc,this,target,sizeof(BSiStateData));}Copy(data,a.data,common);Construct(data+common,total-common,a.data+common);count=total;return *this;}
}   // namespace ns_hkArrayBase_BSIStateManagerModifier_BSiStateData_copyFromArray
