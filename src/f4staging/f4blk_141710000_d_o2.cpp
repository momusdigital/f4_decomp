// src/f4staging/f4blk_141710000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <cstring>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14171d020
namespace f4m_14171d020 {
struct Object;

struct Object
{
	char pad00[0x8e];
	unsigned char u8e;
};

unsigned __int64 FUN_1416550a0(Object*, unsigned __int64, unsigned int);

void FUN_14171d020(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_1416550a0(apThis, auiArg1, 0xa8);
	unsigned __int64 v0 = r0;
	apThis->u8e = 0;
}
}   // namespace f4m_14171d020

// @f4 0x14171d060
namespace f4m_14171d060 {
void FUN_1418a4df0(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSiStateTaggingGenerator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSiStateTaggingGenerator(void* object, uint32_t flags) {
    FUN_1418a4df0(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14171d060

// @f4 0x14171d0c0
namespace f4m_14171d0c0 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSiStateTaggingStateListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSiStateTaggingStateListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_14171d0c0

// @f4 0x14171d120
namespace f4m_14171d120 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418a4df0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14171d120(hkObj* self, uint32_t flags) {
    FUN_1418a4df0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x88 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14171d120

// @f4 0x14171d180
namespace f4m_14171d180 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_14171ccb0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14171d180(hkObj* self, uint32_t flags) {
    FUN_14171ccb0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14171d180

// @f4 0x14171d1e0
namespace f4m_14171d1e0 {
class Allocator_14171d1e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_14171d1e0 DAT_14382a4d0;
extern uint32_t DAT_145b02960;

struct WorkDispatcher_14171d1e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadLocalData_14171d1e0 {
    uint64_t unk00;                        
    uint64_t unk08;                        
    uint64_t unk10;                        
    uint64_t unk18;                        
    uint64_t unk20;                        
    uint64_t unk28;                        
    uint64_t unk30;                        
    uint64_t unk38;                        
    uint64_t unk40;                        
    uint64_t unk48;                        
    uint64_t unk50;                        
    WorkDispatcher_14171d1e0* dispatcher;  
};

struct BufferObject_14171d1e0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint64_t unk20;    
    void* data;        
    uint32_t field30;  
    int32_t count;     
};

BufferObject_14171d1e0* FUN_14171d1e0(BufferObject_14171d1e0* buffer, uint32_t flags)
{
    int32_t count = buffer->count;
    buffer->field30 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 24;
        Allocator_14171d1e0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        ThreadLocalData_14171d1e0* tls = (ThreadLocalData_14171d1e0*)TlsGetValue(DAT_145b02960);
        tls->dispatcher->unk10(buffer, 0x40);
    }

    return buffer;
}
}   // namespace f4m_14171d1e0

// @f4 0x14171d270
namespace f4m_14171d270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_14171d270(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_14171d270

// @f4 0x14171d2d0
namespace f4m_14171d2d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkbContext;
class hkbStateMachine;

class IiStateTaggingListenerSingleton
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008(const hkbContext& context, const hkbStateMachine& machine, int state, int priority) = 0;
    virtual void unknown010(const hkbContext& context, const hkbStateMachine& machine, int state, int priority) = 0;
};

extern IiStateTaggingListenerSingleton* DAT_145b06788;

void FUN_14171d2d0(const hkbContext& arContext, const hkbStateMachine& arStateMachine, int aiState, int aiPriority)
{
    IiStateTaggingListenerSingleton* instance = DAT_145b06788;
    if (instance != nullptr)
    {
        instance->unknown008(arContext, arStateMachine, aiState, aiPriority);
    }
}
}   // namespace f4m_14171d2d0

// @f4 0x14171d300
namespace f4m_14171d300 {
struct Service
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010(void* object, void* data, uint32_t first, uint32_t second) = 0;
};

extern Service* DAT_145b06788;

void FUN_14171d300(void* object, void* data, uint32_t first, uint32_t second)
{
    Service* service = DAT_145b06788;
    if (service != NULL)
    {
        service->unknown010(object, data, first, second);
    }
}
}   // namespace f4m_14171d300

// @f4 0x14171d330
namespace f4m_14171d330 {
struct HashSlot_14171d330
{
    uint32_t value;
};

struct HashTable_14171d330
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_14171d330* slot, void* key, HashTable_14171d330* table, int capacity, int mode);

HashSlot_14171d330* FUN_14171d330(HashTable_14171d330* table, HashSlot_14171d330* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14171d330

// @f4 0x14171d410
namespace f4m_14171d410 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkbGeneratorSyncInfo
{
public:
    hkbGeneratorSyncInfo() throw();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0xa8);
    }

    char pad00[0xa8];
};

class hkbGenerator
{
public:
    hkbGeneratorSyncInfo& accessSyncInfo();

    char pad00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
};

// src: PC_PDB_2019 0x14171d410
hkbGeneratorSyncInfo& hkbGenerator::accessSyncInfo()
{
    if (!m_syncInfo)
        m_syncInfo = new hkbGeneratorSyncInfo();
    return *m_syncInfo;
}
}   // namespace f4m_14171d410

// @f4 0x14171d470
namespace f4m_14171d470 {
class hkbContext;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void activate(const hkbContext& context);
};

// src: PC_PDB_2019 0x14171d470
void hkbNode::activate(const hkbContext& context)
{
}
}   // namespace f4m_14171d470

// @f4 0x14171d480
namespace f4m_14171d480 {
class hkbContext;

class hkbNode
{
public:
    virtual void deactivate(hkbContext const& context);
};

// src: PC_PDB_2019 0x14171d480
void hkbNode::deactivate(hkbContext const& context)
{
}
}   // namespace f4m_14171d480

// @f4 0x14171d490
namespace f4m_14171d490 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    int m30; // +0x30
    int m34; // +0x34
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void FUN_14171d490(Object* apArg1)
{
    if (apArg1->m48 != 0)
    {
        Object2* value = apArg1->m48;
        int value2 = apArg1->m48->m34;
        apArg1->m48->m30 = 0;
        if (value2 >= 0)
        {
            ((Object3*)DAT_14382a4d0)->vf4(value->m28, ((value2 & 0x3fffffff) + (value2 & 0x3fffffff) * 2) * 8);
        }
        value->m28 = 0;
        value->m34 = 0x80000000;
        Object4* result2 = (Object4*)TlsGetValue(DAT_145b02960);
        result2->m58->vf2(value, 0x40);
        apArg1->m48 = 0;
        return;
    }
    apArg1->m48 = 0;
}
}   // namespace f4m_14171d490

// @f4 0x14171d530
namespace f4m_14171d530 {
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const;
};

// src: PC_PDB_2019 0x14171d530
void hkbNode::getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeEvents) const
{
}
}   // namespace f4m_14171d530

// @f4 0x14171d540
namespace f4m_14171d540 {
struct hkbContext;
struct hkbEvent { void* m_payload; int m_id; void* m_sender; };
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void deactivate(const hkbContext& context);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x14171d540
void hkbNode::getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const
{
}
}   // namespace f4m_14171d540

// @f4 0x14171d550
namespace f4m_14171d550 {
// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// src: PC_PDB_2019 0x14171d550
void hkbNode::getChildren(int flags, ChildrenInfo& childrenInfo)
{
}
}   // namespace f4m_14171d550

// @f4 0x14171d560
namespace f4m_14171d560 {
struct hkbContext;
struct hkbEvent { void* m_payload; int m_id; void* m_sender; };
class hkReferencedObject;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

class hkbNode
{
public:
    struct ChildrenInfo;
    virtual void deactivate(const hkbContext& context);
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& activeVariables) const;
    virtual void getInternalState(hkReferencedObject& internalState) const;
    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x14171d560
void hkbNode::getInternalState(hkReferencedObject& internalState) const
{
}
}   // namespace f4m_14171d560

// @f4 0x14171d570
namespace f4m_14171d570 {
class hkbBehaviorGraph;
class hkReferencedObject;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const;
};

// src: PC_PDB_2019 0x14171d570
void hkbNode::getInternalStateUser(const hkbBehaviorGraph& rootBehavior, hkReferencedObject& internalState) const
{
}
}   // namespace f4m_14171d570

// @f4 0x14171d580
namespace f4m_14171d580 {
// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual int getMaxNumChildren(int flags);
};

// src: PC_PDB_2019 0x14171d580
int hkbNode::getMaxNumChildren(int flags)
{
    return 2;
}
}   // namespace f4m_14171d580

// @f4 0x14171d590
namespace f4m_14171d590 {
class hkbContext;
class hkbEventPayload;
class hkbNode;

// src: PC_PDB_2019 (hkbEventBase), 16 bytes
class hkbEventBase
{
public:
    int m_id;
    hkbEventPayload* m_payload;
};

// src: PC_PDB_2019 (hkbEvent), 24 bytes
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;
};

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void handleEvent(const hkbContext& context, const hkbEvent e);
};

// src: PC_PDB_2019 0x14171d590
void hkbNode::handleEvent(const hkbContext& context, const hkbEvent e)
{
}
}   // namespace f4m_14171d590

// @f4 0x14171d5a0
namespace f4m_14171d5a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};


bool FUN_14171d5a0(Object* apArg1)
{
    return (apArg1->m48 != 0);
}
}   // namespace f4m_14171d5a0

// @f4 0x14171d5b0
namespace f4m_14171d5b0 {
class hkbContext;
class hkbStateMachine;

// src: PC_PDB_2019 (hkbStateListener), 16 bytes
class hkbStateListener
{
public:
    virtual void onEnterImplementation(const hkbContext& context, hkbStateMachine& sm);
};

// src: PC_PDB_2019 0x14171d5b0
void hkbStateListener::onEnterImplementation(const hkbContext& context, hkbStateMachine& sm)
{
}
}   // namespace f4m_14171d5b0

// @f4 0x14171d5c0
namespace f4m_14171d5c0 {
class hkbContext;
class hkbStateMachine;

class hkbStateListener
{
public:
    virtual void onExitImplementation(hkbContext const& context, hkbStateMachine& sm);
};

// src: PC_PDB_2019 0x14171d5c0
void hkbStateListener::onExitImplementation(hkbContext const& context, hkbStateMachine& sm)
{
}
}   // namespace f4m_14171d5c0

// @f4 0x14171d5d0
namespace f4m_14171d5d0 {
class hkbContext;
class hkbStateMachine;

// src: PC_PDB_2019 (hkbStateListener), 16 bytes
class hkbStateListener
{
public:
    virtual void onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm);
};

// src: PC_PDB_2019 0x14171d5d0
void hkbStateListener::onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm)
{
}
}   // namespace f4m_14171d5d0

// @f4 0x14171d5e0
namespace f4m_14171d5e0 {
class hkbContext;

class hkbGenerator
{
public:
    virtual void preUpdate(hkbContext const& context, float timestep);
};

// src: PC_PDB_2019 0x14171d5e0
void hkbGenerator::preUpdate(hkbContext const& context, float timestep)
{
}
}   // namespace f4m_14171d5e0

// @f4 0x14171d5f0
namespace f4m_14171d5f0 {
class hkbContext;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void precompute(const hkbContext& context);
};

// src: PC_PDB_2019 0x14171d5f0
void hkbNode::precompute(const hkbContext& context)
{
}
}   // namespace f4m_14171d5f0

// @f4 0x14171d600
namespace f4m_14171d600 {
class hkReferencedObject;

class hkbNode
{
public:
    virtual void setInternalState(hkReferencedObject const& internalState);
};

// src: PC_PDB_2019 0x14171d600
void hkbNode::setInternalState(hkReferencedObject const& internalState)
{
}
}   // namespace f4m_14171d600

// @f4 0x14171d610
namespace f4m_14171d610 {
class hkbContext;
class hkReferencedObject;
class hkbNodeInternalStateInfo;
struct hkContainerHeapAllocator;
template <class K, class V, class A> class hkPointerMap;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& internalState,
        hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap);
};

// The base node stores no user state.
// src: PC_PDB_2019 0x14171d610
void hkbNode::setInternalStateUser(const hkbContext& context, const hkReferencedObject& internalState,
    hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>& nodeIdToInternalStateMap)
{
}
}   // namespace f4m_14171d610

// @f4 0x14171d620
namespace f4m_14171d620 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkBool
{
public:
    hkBool() : m_bool(0) {}

private:
    char m_bool;
};

class hkbNode;

struct hkbNodeChildInfo
{
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0) {}

    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size);
};

// src: PC_PDB_2019 0x14171d620
template <>
void hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(hkbNodeChildInfo));
    }
    int count = size - m_size;
    hkbNodeChildInfo* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkbNodeChildInfo();
    }
    m_size = size;
}
}   // namespace f4m_14171d620

// @f4 0x14171d6b0
namespace f4m_14171d6b0 {
// src: PC_PDB_2019 (hkbGenerator), 136 bytes
class hkbGenerator
{
public:
    virtual void startEcho(float echoDuration);
};

// src: PC_PDB_2019 0x14171d6b0
void hkbGenerator::startEcho(float echoDuration)
{
}
}   // namespace f4m_14171d6b0

// @f4 0x14171d6c0
namespace f4m_14171d6c0 {
class hkbContext;

// src: PC_PDB_2019 (hkbNode), 80 bytes
class hkbNode
{
public:
    virtual void update(const hkbContext& context, float timestep);
};

// src: PC_PDB_2019 0x14171d6c0
void hkbNode::update(const hkbContext& context, float timestep)
{
}
}   // namespace f4m_14171d6c0

// @f4 0x14171d6d0
namespace f4m_14171d6d0 {
struct LumHandle {
    uint32_t field0;
    uint32_t field4;
    uint32_t field8;
    uint32_t fieldC;
    uint64_t field10;
};
LumHandle* FUN_14171d6d0(LumHandle* handle) {
    memset(&handle->field0, 0, 4);
    handle->field10 = 0;
    handle->field8 = 0xffffffff;
    return handle;
}
}   // namespace f4m_14171d6d0

// @f4 0x14171d6f0
namespace f4m_14171d6f0 {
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
}   // namespace f4m_14171d6f0

// @f4 0x14171d840
namespace f4m_14171d840 {
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    uint16_t MemSize() const { return ((const uint16_t*)&memSizeAndRefCount)[1]; }

    void addReference() {
        if (MemSize()) {
            uint32_t old;
            uint32_t value;
            do {
                old = memSizeAndRefCount;
                value = (old & 0xffff0000) | ((old + 1) & 0xffff);
            } while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, value, old) != old);
        }
    }
    void removeReference() {
        if (MemSize()) {
            uint32_t old;
            uint32_t value;
            do {
                old = memSizeAndRefCount;
                value = (old & 0xffff0000) | ((old - 1) & 0xffff);
            } while ((uint32_t)_InterlockedCompareExchange((long*)&memSizeAndRefCount, value, old) != old);
            if ((uint16_t)value == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t memSizeAndRefCount;
};

struct RefSlot {
    uint32_t key;
    uint32_t pad04;
    uint32_t extra;
    uint32_t pad0c;
    hkReferencedObject* object;
};

RefSlot* FUN_14171d840(RefSlot* self, const RefSlot* src)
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
}   // namespace f4m_14171d840

// @f4 0x14171d8e0
namespace f4m_14171d8e0 {
// src: RTTI (BGSGamebryoSequenceGenerator : hkbGenerator : hkbNode) and Havok's class shape. Constructor: the
// generator part for node type 0xf, the sequence part (+0x88, stored before the final vtable, so it is a base),
// then the playback defaults: not looping, rate 1, no events, an empty array, start time -FLT_MAX, and the node
// flags at +0x30 cleared.

class hkbNode;
void FUN_1418bb520(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { FUN_1418bb520(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

struct Member141872490
{
    Member141872490() { FUN_141872490(); }
    void FUN_141872490() throw();

    char unk00[0x28];
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(int nodeType) : hkbNode(nodeType), unk78(0) { flags |= 1; }
    virtual ~hkbGenerator();

    Member141872490 unk50;          // 50
    void* unk78;                    // 78
};

struct SequenceData14171d8e0
{
    SequenceData14171d8e0() : sequence(0) {}

    char unk80[0x88 - 0x80];
    void* sequence;   // 88
};

// src: Havok (hkArray<T>)
template <class T>
struct hkArray14171d8e0
{
    hkArray14171d8e0() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Playback14171d8e0
{
    Playback14171d8e0() : looping(false), rate(1.0f), active(false), eventIndex(0) {}

    bool looping;                        // 00
    float rate;                          // 04
    bool active;                         // 08
    int32_t eventIndex;                  // 0c
};

struct Timing14171d8e0
{
    Timing14171d8e0() : startTime(-3.402823466e+38f), unkB4(false), unkB5(true) {}

    float startTime;                     // 00
    bool unkB4;                          // 04
    bool unkB5;                          // 05
};

// src: RTTI (BGSGamebryoSequenceGenerator)
class BGSGamebryoSequenceGenerator : public hkbGenerator, public SequenceData14171d8e0
{
public:
    BGSGamebryoSequenceGenerator();
    virtual ~BGSGamebryoSequenceGenerator();

    Playback14171d8e0 playback;          // 90
    hkArray14171d8e0<void*> events;      // a0
    Timing14171d8e0 timing;              // b0
};

BGSGamebryoSequenceGenerator::BGSGamebryoSequenceGenerator()
    : hkbGenerator(0xf)
{
    flags = 0;
}
}   // namespace f4m_14171d8e0

// @f4 0x14171db00
namespace f4m_14171db00 {
extern hkVector4f DAT_143828470;
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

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
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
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
      hkString::memSet16(poseLocal, &DAT_143828470, (sizeof(hkQsTransformf) * numPoseLocal) >> 4);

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
  hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_14171db00

// @f4 0x14171dc80
namespace f4m_14171dc80 {
// src: reasoned layout: a counter at +0xb0 and a flag at +0xb4
struct State_14171dc80 {
    char unk000[0xb0];
    unsigned int count;  // b0
    bool dirty;          // b4
};

// src: reasoned; clears the counter and marks the state dirty. Name unknown.
void FUN_14171dc80(State_14171dc80* state)
{
    state->count = 0;
    state->dirty = true;
}
}   // namespace f4m_14171dc80

// @f4 0x14171df90
namespace f4m_14171df90 {
class hkReferencedObject  // src: RTTI (Havok)
{
public:
	virtual ~hkReferencedObject();
	virtual const void* getClassType() const;
	virtual void calcContentStatistics() const;
	virtual void deleteThisReferencedObject() const;  // 18

	void removeReference() const
	{
		if (memSizeAndFlags != 0) {
			long oldValue;
			long newValue;
			do {
				oldValue = *reinterpret_cast<const long*>(&memSizeAndFlags - 1);
				newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
			} while (_InterlockedCompareExchange(const_cast<long*>(reinterpret_cast<const long*>(&memSizeAndFlags - 1)), newValue, oldValue) != oldValue);
			if ((newValue & 0xFFFF) == 0)
				deleteThisReferencedObject();
		}
	}

	uint16_t referenceCount;   // 08
	uint16_t memSizeAndFlags;  // 0A
};

template <class T>
class hkRefPtr
{
public:
	~hkRefPtr()
	{
		if (pntr)
			pntr->removeReference();
		pntr = 0;
	}

	T* pntr;
};

struct SequenceEntry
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

struct GeneratorObserver
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void OnReset(void* a_generator);  // 10
};

extern GeneratorObserver* DAT_145b06798;

class SequenceGenerator
{
public:
	void FUN_14171df90();

	uint8_t        unk00[0xA0];
	SequenceEntry* entries;           // A0
	int32_t        size;              // A8
	int32_t        capacityAndFlags;  // AC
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

void SequenceGenerator::FUN_14171df90()
{
	state.Reset();
	SequenceEntry* data = entries;
	int count = size;
	for (int i = count - 1; i >= 0; --i)
		data[i].~SequenceEntry();
	size = 0;
	if (DAT_145b06798)
		DAT_145b06798->OnReset(this);
}
}   // namespace f4m_14171df90
