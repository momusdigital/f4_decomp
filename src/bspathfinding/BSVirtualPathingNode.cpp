// Functions of bspathfinding/BSVirtualPathingNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "shared/RefObject.h"
#include "BSPathingLocation.h"
#include "shared/MovementMessage.h"
#include "MemoryManager.h"
#include "types/BSNavmeshInfo.h"
#include "NiPoint3.h"

// @f4 0x1424fb4c0  bspathfinding/BSVirtualPathingNode.cpp:30
void BSPathingLocation_ctor(void* object);

// Runs BSPathingLocation_ctor on the object, then clears its pointer at +0x30 and its flags byte at +0x2B; returns the object.
char* BSVirtualPathingNode_ctor(char* object)
{
    BSPathingLocation_ctor(object);
    *reinterpret_cast<void**>(object + 0x30) = 0;
    object[0x2B] = 0;
    return object;
}

// @f4 0x1424fb4f0  bspathfinding/BSVirtualPathingNode.cpp:196
// An object holding a counted pointer at +0x30.  src: reasoned name
struct Holder {
    char unknown000[0x30];
    RefObject* object;

    void BSVirtualPathingNode_dtor();
};

void BSPathingLocation_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSVirtualPathingNode_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSPathingLocation_dtor(this);
}

// @f4 0x1424fb530  bspathfinding/BSVirtualPathingNode.cpp:40
namespace ns_BSVirtualPathingNode_ctor_2 {
struct Counted {
    void* vtable;
    volatile long refCount;
};

void BSPathingLocation_ctor_2(void* object, const void* source);

// Copies the common part (BSPathingLocation_ctor_2) and the reference-counted pointer at +0x30, adding a reference; returns the
// object.
char* BSVirtualPathingNode_ctor_2(char* object, const char* arNode)
{
    BSPathingLocation_ctor_2(object, arNode);
    *reinterpret_cast<Counted**>(object + 0x30) = *reinterpret_cast<Counted* const*>(arNode + 0x30);
    if (*reinterpret_cast<Counted* const*>(arNode + 0x30)) {
        _InterlockedIncrement(&(*reinterpret_cast<Counted* const*>(arNode + 0x30))->refCount);
    }
    return object;
}
}   // namespace ns_BSVirtualPathingNode_ctor_2

// @f4 0x1424fb570  bspathfinding/BSVirtualPathingNode.cpp:48
extern "C" void BSPathingLocation_ctor_2(void* self);
extern "C" bool BSPathingLocation_ResolveNavMeshInfo(void* self);

extern "C" void* BSVirtualPathingNode_ctor_BSPathingLocation(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_ctor_2(p);
    *reinterpret_cast<uint64_t*>(p + 0x30) = 0;
    uint8_t value = 2;
    bool result = BSPathingLocation_ResolveNavMeshInfo(p);
    if (result) {
        value = 3;
    }
    p[0x2b] = value;
    return self;
}

// @f4 0x1424fb5c0  bspathfinding/BSVirtualPathingNode.cpp:79
namespace ns_BSVirtualPathingNode_ctor_BSNavmeshInfo {
extern "C" void BSPathingLocation_ctor(void* self);
extern "C" void BSPathingLocation_SetNavMeshInfo(void* self, void* src);

class MovementMessage;
struct BSVirtualPathingNode {
    uint32_t Location_Location_x;
    uint32_t Location_Location_y;
    uint32_t Location_Location_z;
    uint8_t unk0c[0x1f];
    uint8_t Location_uiClientData;
    uint8_t unk2c[0x4];
    MovementMessage* spActionAtNode;
};

extern "C" BSVirtualPathingNode* BSVirtualPathingNode_ctor_BSNavmeshInfo(BSVirtualPathingNode* self, void* apNavMeshInfo)
{
    BSPathingLocation_ctor(self);
    self->spActionAtNode = nullptr;
    if (apNavMeshInfo != nullptr) {
        self->Location_uiClientData = 1;
        BSPathingLocation_SetNavMeshInfo(self, apNavMeshInfo);
        self->Location_Location_x = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apNavMeshInfo) + 4);
        self->Location_Location_y = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apNavMeshInfo) + 8);
        self->Location_Location_z = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apNavMeshInfo) + 0xc);
    }
    return self;
}
}   // namespace ns_BSVirtualPathingNode_ctor_BSNavmeshInfo

// @f4 0x1424fb620  bspathfinding/BSVirtualPathingNode.cpp:65
namespace ns_BSVirtualPathingNode_ctor_BSTSmartPointer_BSPathingDoor {
extern "C" {
void BSPathingLocation_ctor_2(void* object, const void* location, const void* door);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_Allocate(void* pool, uint64_t size, uint32_t flags, bool clear);
bool BSPathingLocation_ResolveNavMeshInfo(void* object);
void* MovementMessageActivateDoor_ctor(void* block, const void* door);
}

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

class BSPathingDoor;

template<class T, class R>
class BSTSmartPointer
{
public:
    T* pPtr;
};



class BSVirtualPathingNode
{
public:
    BSPathingLocation Location;
    uint8_t pad30[8];
    BSTSmartPointer<MovementMessage, int> spActionAtNode;

    BSVirtualPathingNode(const BSPathingLocation& arLocation, const BSTSmartPointer<BSPathingDoor, int>& aspDoor);
};

// src: PC_PDB_2019 0x1424fb620
BSVirtualPathingNode::BSVirtualPathingNode(const BSPathingLocation& arLocation, const BSTSmartPointer<BSPathingDoor, int>& aspDoor)
{
    BSPathingLocation_ctor_2(this, &arLocation, &aspDoor);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* block = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (block)
        block = MovementMessageActivateDoor_ctor(block, &aspDoor);
    *(void**)((uint8_t*)this + 0x30) = block;
    if (block)
        _InterlockedIncrement((long*)((uint8_t*)block + 8));
    bool resolved = BSPathingLocation_ResolveNavMeshInfo(this);
    uint8_t flags = 6;
    if (resolved)
        flags = 7;
    Location.uiClientData = flags;
}
}   // namespace ns_BSVirtualPathingNode_ctor_BSTSmartPointer_BSPathingDoor

// @f4 0x1424fb6c0  bspathfinding/BSVirtualPathingNode.cpp:104
namespace ns_BSVirtualPathingNode_ctor_NiPoint3_BSTSmartPointer {
struct Door;
struct DoorHandle;

struct DoorMessage
{
    const void* dispatchTable;
    volatile long references;
    void* door;
    const char* command;
};

struct NiPoint3
{
    float x;
    float y;
    float z;

    void CopyFrom(const NiPoint3& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

class BSPathingCell;
struct BSVirtualPathingNode
{
    NiPoint3 Location;
    Door* Location_pNavMesh;
    void* Location_pNavMeshes;
    BSPathingCell* Location_spCell;
    uint16_t Location_usTriangle;
    uint8_t Location_uiFlags;
    uint8_t Location_uiClientData;
    DoorMessage* spActionAtNode;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
DoorMessage* MovementMessageActivateDoor_ctor(void* storage, const DoorHandle* handle);
BSVirtualPathingNode* BSPathingLocation_ctor(BSVirtualPathingNode* request);
void BSPathingLocation_SetNavMeshInfo(BSVirtualPathingNode* request, Door* target);

inline void* AllocateDoorMessage()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(DoorMessage), 0, false);
}

BSVirtualPathingNode* BSVirtualPathingNode_ctor_BSTSmartPointer(BSVirtualPathingNode* request, Door* apNavMeshInfo,
                           const NiPoint3& arLocation, const DoorHandle* aspDoor)
{
    BSPathingLocation_ctor(request);
    void* storage = AllocateDoorMessage();
    DoorMessage* message = storage ? MovementMessageActivateDoor_ctor(storage, aspDoor) : 0;
    request->spActionAtNode = message;
    if (message)
        _InterlockedIncrement(&message->references);

    uint8_t mode = 6;
    if (apNavMeshInfo)
    {
        mode = 7;
        BSPathingLocation_SetNavMeshInfo(request, apNavMeshInfo);
    }
    request->Location.CopyFrom(arLocation);
    request->Location_uiClientData = mode;
    return request;
}
}   // namespace ns_BSVirtualPathingNode_ctor_NiPoint3_BSTSmartPointer

// @f4 0x1424fb780  bspathfinding/BSVirtualPathingNode.cpp:131
namespace ns_BSVirtualPathingNode_ctor_NiPoint3_BSNavmeshInfo {

// An entry that keeps a position, a state code and an optional link.  src: reasoned name
class MovementMessage;
struct BSVirtualPathingNode {
    NiPoint3 Location;          // +0x00
    char pad0c[0x2b - 0x0c];
    volatile uint8_t state; // +0x2b
    char pad2c[0x30 - 0x2c];
    MovementMessage* spActionAtNode;             // +0x30
};

extern "C" void BSPathingLocation_ctor(BSVirtualPathingNode* self);
extern "C" void BSPathingLocation_SetNavMeshInfo(BSVirtualPathingNode* self, void* target);

// Builds an entry from a position and an optional link.  src: reasoned name
BSVirtualPathingNode* BSVirtualPathingNode_ctor_NiPoint3_BSNavmeshInfo(BSVirtualPathingNode* self, const NiPoint3& arLocation, void* apNavMeshInfo)
{
    BSPathingLocation_ctor(self);

    self->spActionAtNode = NULL;

    uint8_t state = 2;
    if (apNavMeshInfo != NULL) {
        state = 3;
        BSPathingLocation_SetNavMeshInfo(self, apNavMeshInfo);
    }

    self->Location.x = arLocation.x;
    self->Location.y = arLocation.y;
    self->Location.z = arLocation.z;
    self->state = state;

    return self;
}
}   // namespace ns_BSVirtualPathingNode_ctor_NiPoint3_BSNavmeshInfo

// @f4 0x1424fb800  bspathfinding/BSVirtualPathingNode.cpp:157
void BSPathingLocation_ctor_2(void* object, const void* source);

// Copies the common part from the source with BSPathingLocation_ctor_2, clears the pointer at +0x30 and stores the flags byte at
// +0x2B; returns the object.
char* BSVirtualPathingNode_ctor_uchar(char* object, const void* source, char flags)
{
    BSPathingLocation_ctor_2(object, source);
    *reinterpret_cast<void**>(object + 0x30) = 0;
    object[0x2B] = flags;
    return object;
}

// @f4 0x1424fb840  bspathfinding/BSVirtualPathingNode.cpp:256
void BSPathingLocation_Read(void* object, void* target);
void BSTPathingFactoryManager_Read_MovementMessage(void* target, void* member);

// Runs BSPathingLocation_Read for the object and the target, then BSTPathingFactoryManager_Read_MovementMessage on the target with the object's member at +0x30.
void BSVirtualPathingNode_Read(char* object, void* target)
{
    BSPathingLocation_Read(object, target);
    BSTPathingFactoryManager_Read_MovementMessage(target, object + 0x30);
}

// @f4 0x1424fb880  bspathfinding/BSVirtualPathingNode.cpp:267
// Runs the setup step shared by both paths.  src: reasoned name
extern "C" void BSPathingLocation_Write(void* self, void* object);

// The table of the object being configured.  src: reasoned name
struct ObjectVTable {
    void* unknown[4];
    void (*SetValue)(void* object, int32_t value);  // 0x20
};

// The object being configured.  src: reasoned name
struct ConfigObject {
    ObjectVTable* vtable;  // 0x00
};

// The optional helper object.  src: reasoned name
struct HelperVTable {
    void* unknown[2];
    int32_t (*GetValue)(void* helper);          // 0x10
    void (*Apply)(void* helper, void* object);  // 0x18
};

// The helper object.  src: reasoned name
struct Helper {
    HelperVTable* vtable;  // 0x00
};

// The owner of the optional helper.  src: reasoned name
struct Owner {
    uint8_t pad00[0x30];
    Helper* helper;  // 0x30
};

// Configures the object from the helper when one is present.
// src: reasoned name
void Owner_Configure(Owner* self, ConfigObject* object)
{
    BSPathingLocation_Write(self, object);

    if (self->helper != NULL) {
        int32_t value = self->helper->vtable->GetValue(self->helper);
        object->vtable->SetValue(object, value);
        self->helper->vtable->Apply(self->helper, object);
    } else {
        object->vtable->SetValue(object, 0);
    }
}

// @f4 0x1424fb8f0  bspathfinding/BSVirtualPathingNode.cpp:203
namespace ns_BSVirtualPathingNode_Copy {
struct BSVirtualPathingNode;
struct Object2;
struct MovementMessage;

struct BSVirtualPathingNode
{
    uint8_t pad0[0x30];
    MovementMessage* spActionAtNode;
    Object2* Copy();
};

struct Object2
{
    uint8_t pad0[0x30];
    MovementMessage* spActionAtNode;
};

struct MovementMessage
{
    uint8_t pad0[0x8];
    int uiRefCount;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_ctor_2(Object2*, BSVirtualPathingNode*);
__forceinline void Help_1(Object2*& result2, MovementMessage*& action)
{
    (&result2->spActionAtNode)[0] = action;
    if (0 != action)
    {
        _InterlockedIncrement((long*)&action->uiRefCount);
    }
}

Object2* BSVirtualPathingNode::Copy()
{
    Object2* ret_p2;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object2* result2 = (Object2*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (result2 != 0)
    {
        BSPathingLocation_ctor_2(result2, this);
        Help_1(result2, ((&spActionAtNode)[0]));
        { ret_p2 = result2; goto exit_p2;
        }
        return result2;
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_BSVirtualPathingNode_Copy

// @f4 0x1424fb990  bspathfinding/BSVirtualPathingNode.cpp:175
void BSPathingLocation_operator_assign(void* object);
bool BSPathingLocation_ResolveNavMeshInfo(void* object);

// Runs BSPathingLocation_operator_assign, then rebuilds the flags byte at +0x2B: bit 1 always, bit 0 when BSPathingLocation_ResolveNavMeshInfo answers true.
void BSVirtualPathingNode_SetLocation(char* object)
{
    char flags = object[0x2B];
    BSPathingLocation_operator_assign(object);
    flags |= 2;
    if (BSPathingLocation_ResolveNavMeshInfo(object)) {
        flags |= 1;
    }
    object[0x2B] = flags;
}

// @f4 0x1424fb9d0  bspathfinding/BSVirtualPathingNode.cpp:163
bool BSPathingLocation_ResolveNavMeshInfo(void* object);

// Sets bit 0 of the byte at +0x2B once BSPathingLocation_ResolveNavMeshInfo answers true for the object; skips the test when it is set.
void BSVirtualPathingNode_UpdateNode(char* object)
{
    if (!(object[0x2B] & 1) && BSPathingLocation_ResolveNavMeshInfo(object)) {
        object[0x2B] |= 1;
    }
}

// @f4 0x1424fba00  bspathfinding/BSVirtualPathingNode.cpp:279
struct Source {
    virtual void Unused0();
    virtual void Unused1();
    virtual uint32_t GetId();
};

uint32_t MovementMessageActivateDoor_GetClassType();

// Answers whether the source held at +0x30 reports the same id as MovementMessageActivateDoor_GetClassType.
bool BSVirtualPathingNode_IsVirtualTeleportDoorNode(char* object)
{
    Source* source = *reinterpret_cast<Source**>(object + 0x30);
    if (source) {
        uint32_t id = source->GetId();
        if (id == MovementMessageActivateDoor_GetClassType()) {
            return true;
        }
    }
    return false;
}

// @f4 0x1424fba40  bspathfinding/BSVirtualPathingNode.cpp:213
namespace ns_BSVirtualPathingNode_GetActionAtNode_BSTSmartPointer {
struct MovementMessage {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Hands out the reference-counted object held at +0x30: assigns it to *out (a reference taken, the old one released)
// and answers true; answers false when there is none.
bool BSVirtualPathingNode_GetActionAtNode_BSTSmartPointer(char* object, MovementMessage** aspRetAction)
{
    MovementMessage* held = *reinterpret_cast<MovementMessage**>(object + 0x30);
    if (held) {
        MovementMessage* old = *aspRetAction;
        if (held != old) {
            _InterlockedIncrement(&held->refCount);
            *aspRetAction = held;
            if (old && _InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0) {
                old->DeletingDestructor(1);
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSVirtualPathingNode_GetActionAtNode_BSTSmartPointer
