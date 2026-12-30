// Functions of bspathfinding/BSPathingNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include "shared/RefObject.h"
#include "shared/RefCounted.h"
#include "types/MovementMessage.h"
#include "BSPathingLocation.h"
#include "types/BSPathingDoor.h"

// @f4 0x1424cac60  bspathfinding/BSPathingNode.cpp:33
namespace ns_BSPathingNode_ctor {
extern void BSPathingLocation_ctor(void*);

// Stand-in (Q5 flagged until include/ has the class).
class BSPathingNode {
public:
    char pad1[0x2B];        // Q4 debt (0x00-0x2A)
    uint8_t Location_uiClientData;            // +0x2b
    char pad2[4];           // Q4 debt (0x2c-0x2f)
    uint64_t spActionAtNode;           // +0x30

    BSPathingNode* BSPathingNode_ctor();
};

BSPathingNode* BSPathingNode::BSPathingNode_ctor()
{
    BSPathingLocation_ctor(this);
    spActionAtNode = 0;
    Location_uiClientData = 0;
    return this;
}
}   // namespace ns_BSPathingNode_ctor

// @f4 0x1424cac90  bspathfinding/BSPathingNode.cpp:43
namespace ns_BSPathingNode_ctor_2 {
extern "C" void BSPathingLocation_ctor_2(void* self, void* other);


struct BSPathingNode {
    uint8_t unk00[0x30];
    RefCounted* spActionAtNode;
    uint32_t Tangent_x;
    uint32_t Tangent_y;
    uint32_t Tangent_z;
};

extern "C" BSPathingNode* BSPathingNode_ctor_2(BSPathingNode* self, BSPathingNode* arNode)
{
    BSPathingLocation_ctor_2(self, arNode);
    self->spActionAtNode = arNode->spActionAtNode;
    if (arNode->spActionAtNode != nullptr) {
        _InterlockedIncrement(&arNode->spActionAtNode->refCount);
    }
    self->Tangent_x = arNode->Tangent_x;
    self->Tangent_y = arNode->Tangent_y;
    self->Tangent_z = arNode->Tangent_z;
    return self;
}
}   // namespace ns_BSPathingNode_ctor_2

// @f4 0x1424cace0  bspathfinding/BSPathingNode.cpp:53
namespace ns_BSPathingNode_ctor_BSPathingLocation_NiPoint3 {
extern "C" void BSPathingLocation_ctor_2(void* self);

struct NiPoint3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct BSPathingNode {
    uint8_t unk00[0x2B];
    uint8_t Location_uiClientData;
    uint8_t unk2c[0x04];
    MovementMessage* spActionAtNode;
    uint32_t Tangent_x;
    uint32_t Tangent_y;
    uint32_t Tangent_z;
};

extern "C" BSPathingNode* BSPathingNode_ctor_BSPathingLocation_NiPoint3(BSPathingNode* self, void* arLocation, const NiPoint3& arTangent)
{
    BSPathingLocation_ctor_2(self);
    uint32_t v0 = arTangent.x;
    self->spActionAtNode = nullptr;
    self->Tangent_x = v0;
    uint32_t v1 = arTangent.y;
    self->Tangent_y = v1;
    uint32_t v2 = arTangent.z;
    self->Tangent_z = v2;
    self->Location_uiClientData = 0;
    return self;
}
}   // namespace ns_BSPathingNode_ctor_BSPathingLocation_NiPoint3

// @f4 0x1424cad30  bspathfinding/BSPathingNode.cpp:66
namespace ns_BSPathingNode_ctor_BSPathingDoor {


struct RefCountedPtr {
    BSPathingDoor* object;
};

struct Message {
    uint8_t field00[0x2b];
    uint8_t unk2b;
    uint8_t unk2c[4];
    RefCountedPtr door;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

struct NiPoint3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

void BSPathingLocation_ctor_2(BSPathingLocation* self, const BSPathingLocation* other);
void MemoryManager_UpdateInitState(void* lock, int* state);
void* MemoryManager_Allocate(void* lock, uint32_t size, uint32_t flags, uint32_t extra);
BSPathingDoor* MovementMessageActivateDoor_ctor(BSPathingDoor* self, const RefCountedPtr* source);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

Message* BSPathingNode_ctor_BSPathingDoor(Message* self, const BSPathingLocation& arLocation, const RefCountedPtr* aspDoor, const NiPoint3& arTangent)
{
    BSPathingLocation_ctor_2(reinterpret_cast<BSPathingLocation*>(self), &arLocation);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* owner = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    BSPathingDoor* created = owner ? MovementMessageActivateDoor_ctor(reinterpret_cast<BSPathingDoor*>(owner), aspDoor) : 0;

    self->door.object = created;
    if (created)
        _InterlockedIncrement(reinterpret_cast<long*>(&created->uiRefCount));

    self->unk38 = arTangent.x;
    self->unk3c = arTangent.y;
    self->unk40 = arTangent.z;

    uint8_t* flagSlot = &self->unk2b;
    *flagSlot = 0;

    return self;
}
}   // namespace ns_BSPathingNode_ctor_BSPathingDoor

// @f4 0x1424cadd0  bspathfinding/BSPathingNode.cpp:79
namespace ns_BSPathingNode_ctor_MovementMessage {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct ObjectPointer
{
    NiRefObject* object;
};

struct BSPathingLocation
{
    uint32_t Location_x;          // 00
    uint32_t Location_y;          // 04
    uint32_t Location_z;          // 08
    uint64_t pNavMesh;          // 10
    uint64_t pNavMeshes;          // 18
    ObjectPointer spCell;     // 20
    uint16_t usTriangle;          // 28
    uint8_t uiFlags;           // 2A
    uint8_t uiClientData;           // 2B
};

// Copy constructor of the base record.
BSPathingLocation* BSPathingLocation_ctor_2(BSPathingLocation* self, const BSPathingLocation& other);

struct BSPathingNode : BSPathingLocation
{
    ObjectPointer object;  // 30
    NiPoint3 position;     // 38

    BSPathingNode* BSPathingNode_ctor_MovementMessage(const BSPathingLocation& base, const ObjectPointer& source, const NiPoint3& point);
};

// Builds the record from a base record, a counted object reference and a position.
BSPathingNode* BSPathingNode::BSPathingNode_ctor_MovementMessage(const BSPathingLocation& arLocation, const ObjectPointer& aspActionAtNode, const NiPoint3& arTangent)
{
    BSPathingLocation_ctor_2(this, arLocation);
    object.object = aspActionAtNode.object;
    if (aspActionAtNode.object)
        _InterlockedIncrement(&aspActionAtNode.object->refCount);
    position.x = arTangent.x;
    position.y = arTangent.y;
    position.z = arTangent.z;
    uiClientData = 0;
    return this;
}
}   // namespace ns_BSPathingNode_ctor_MovementMessage

// @f4 0x1424cae30  bspathfinding/BSPathingNode.cpp:87
namespace ns_BSPathingNode_dtor {
// An object holding a counted pointer at +0x30.  src: reasoned name
struct BSPathingNode {
    char unknown000[0x30];
    RefObject* spActionAtNode;

    void BSPathingNode_dtor();
};

void BSPathingLocation_dtor(BSPathingNode* holder);

// Drops the held reference, then finishes the teardown.
void BSPathingNode::BSPathingNode_dtor()
{
    if (RefObject* held = spActionAtNode) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSPathingLocation_dtor(this);
}
}   // namespace ns_BSPathingNode_dtor

// @f4 0x1424cae70  bspathfinding/BSPathingNode.cpp:93
namespace ns_BSPathingNode_Read {
struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void Read(void* data);
};

struct NiPoint3
{
    float x; // +0x38
    float y; // +0x3c
    float z; // +0x40

    void Read(BSPathingStreamRead& arStream)
    {
        arStream.Read(&x);
        arStream.Read(&y);
        arStream.Read(&z);
    }
};

class MovementMessage;
struct BSPathingNode
{
    char pad0[0x30];
    void* spActionAtNode; // +0x30
    NiPoint3 Tangent; // +0x38

    void Read(BSPathingStreamRead& arStream);
};

void BSPathingLocation_Read(BSPathingNode* self, BSPathingStreamRead& arStream);
void BSTPathingFactoryManager_Read_MovementMessage(BSPathingStreamRead& arStream, void*& spActionAtNode);

void BSPathingNode::Read(BSPathingStreamRead& arStream)
{
    BSPathingLocation_Read(this, arStream);
    Tangent.Read(arStream);
    return BSTPathingFactoryManager_Read_MovementMessage(arStream, spActionAtNode);
}
}   // namespace ns_BSPathingNode_Read

// @f4 0x1424caee0  bspathfinding/BSPathingNode.cpp:107
class SaveStream {
public:
    virtual void Unk00();
    virtual void WriteFloat(float value);
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteUInt32(uint32_t value);
};

class SavedChild {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual uint32_t GetSaveType();
    virtual void Save(SaveStream* stream);
};

struct SavedVector {
    void BSPathingNode_Write(SaveStream* stream);

    uint8_t unk00[0x30];
    SavedChild* child;
    float x;
    float y;
    float z;
};

void BSPathingLocation_Write(SavedVector* object, SaveStream* stream);

// Saves the base part, the three components, then the child's type and data (type 0 when there is none).
void SavedVector::BSPathingNode_Write(SaveStream* stream) {
    BSPathingLocation_Write(this, stream);
    stream->WriteFloat(x);
    stream->WriteFloat(y);
    stream->WriteFloat(z);
    if (child) {
        uint32_t type = child->GetSaveType();
        stream->WriteUInt32(type);
        child->Save(stream);
    } else {
        stream->WriteUInt32(0);
    }
}

// @f4 0x1424caf70  bspathfinding/BSPathingNode.cpp:122
namespace ns_BSPathingNode_Copy {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct MovementMessage
{
    virtual ~MovementMessage();
    volatile long uiRefCount;       // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            _InterlockedIncrement(&aOther.pPtr->uiRefCount);
    }
    T* pPtr;
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& aOther) throw();
    char pad[0x30];
};

class BSPathingNode
{
public:
    BSPathingNode* Copy() const;

    static void* operator new(size_t aSize) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aSize, 0, false);
    }

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spActionAtNode;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 0x1424caf70
BSPathingNode* BSPathingNode::Copy() const
{
    return new BSPathingNode(*this);
}
}   // namespace ns_BSPathingNode_Copy

// @f4 0x1424cb020  bspathfinding/BSPathingNode.cpp:211
struct Counted {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Assigns a reference-counted pointer to the member at +0x30: takes a reference on the new object and releases the
// old one (the last reference destroys it).
void BSPathingNode_SetActionAtNode(char* object, Counted* const* source)
{
    Counted* incoming = *source;
    Counted* old = *reinterpret_cast<Counted**>(object + 0x30);
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *reinterpret_cast<Counted**>(object + 0x30) = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeletingDestructor(1);
        }
    }
}

// @f4 0x1424cb060  bspathfinding/BSPathingNode.cpp:203
struct Source {
    virtual void Unused0();
    virtual void Unused1();
    virtual uint32_t GetId();
};

uint32_t MovementMessageActivateDoor_GetClassType();

// Answers whether the object's source (+0x30) reports the id MovementMessageActivateDoor_GetClassType returns.
bool BSPathingNode_IsTeleportDoorNode(char* object)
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

// @f4 0x1424cb0a0  bspathfinding/BSPathingNode.cpp:131
namespace ns_BSPathingNode_SetTeleportDoor {
struct Object;
struct BSPathingDoor;
struct BSPathingNode;
struct Object4;
struct MovementMessage;

struct Object
{
    BSPathingDoor* m0; // +0x0
};

struct BSPathingDoor
{
    virtual void vf0();
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsOpen();
    virtual void IsClosed();
    virtual void IsOpening();
    virtual void IsClosing();
    virtual unsigned char GetThisSideDoorLoc(void*);
};

struct BSPathingNode
{
    uint8_t pad0[0x30];
    MovementMessage* spActionAtNode; // +0x30
    void SetTeleportDoor(Object* apArg2);
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct MovementMessage
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingLocation_ctor(void*, void*);
void* BSPathingLocation_dtor(void*);
void* BSPathingLocation_SetLocation(void*, void*);
Object4* MovementMessageActivateDoor_ctor(void*, void*);

void BSPathingNode::SetTeleportDoor(Object* aspDoor)
{
    unsigned char markerLoc[48];
    BSPathingLocation_ctor(markerLoc, aspDoor);
    if (aspDoor->m0 != 0)
    {
        unsigned char result2 = aspDoor->m0->GetThisSideDoorLoc(markerLoc);
        if (result2 != 0)
        {
            BSPathingLocation_SetLocation(this, markerLoc);
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* result5 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0);
        Object4* value7 = (Object4*)result5;
        if (result5 != 0)
        {
            Object4* result6 = (Object4*)(MovementMessageActivateDoor_ctor(result5, aspDoor));
            value7 = result6;
        }
        if (value7 != (void*)spActionAtNode)
        {
            MovementMessage* value9 = spActionAtNode;
            if (value7 != 0)
            {
                void* value8 = spActionAtNode;
                _InterlockedIncrement((long*)&value7->m8);
                value9 = (MovementMessage*)value8;
            }
            spActionAtNode = (MovementMessage*)value7;
            if (value9 != 0)
            {
                if (_InterlockedDecrement((long*)&value9->uiRefCount) == 0)
                {
                    value9->vf0(1);
                }
            }
        }
    }
    BSPathingLocation_dtor(markerLoc);
}
}   // namespace ns_BSPathingNode_SetTeleportDoor

// @f4 0x1424cb170  bspathfinding/BSPathingNode.cpp:166
namespace ns_BSPathingNode_GetActionAtNode {
struct MovementMessage
{
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct BSPathingNode
{
    char pad00[0x30];
    MovementMessage* spActionAtNode;       // 0x30

    bool BSPathingNode_GetActionAtNode(MovementMessage** out);
};

bool BSPathingNode::BSPathingNode_GetActionAtNode(MovementMessage** aspRetAction)
{
    MovementMessage* newObj = spActionAtNode;
    if (newObj)
    {
        MovementMessage* old = *aspRetAction;
        if (newObj != old)
        {
            _InterlockedIncrement(&newObj->refCount);
            *aspRetAction = newObj;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSPathingNode_GetActionAtNode

// @f4 0x142b39120  bscore/bscoremath.h:47
extern float DEG_1_BSPathingNode;
extern float real_41700000;
extern float DEG_15_BSPathingNode;

void init_DEG_15_BSPathingNode()
{
	DEG_15_BSPathingNode = real_41700000 * DEG_1_BSPathingNode;
}

// @f4 0x142b39140  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSPathingNode;
extern float DEG_1_BSPathingNode;

void init_DEG_1_BSPathingNode()
{
    DEG_1_BSPathingNode = DEG_TO_RAD_BSPathingNode;
}

// @f4 0x142b39160  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSPathingNode;
extern float fMaxAngleToConsiderForwardC_BSPathingNode;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingNode()
{
    fMaxAngleToConsiderForwardC_BSPathingNode = DEG_15_BSPathingNode;
}

// @f4 0x142b39180  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSPathingNode;
extern float fSmallAngleS_BSPathingNode;

void init_Movement_Constants_fSmallAngleS_BSPathingNode()
{
    fSmallAngleS_BSPathingNode = DEG_1_BSPathingNode;
}

// @f4 0x142b391a0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BSPathingNode;
extern float fSmallAngleSpeedS_BSPathingNode;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathingNode()
{
    fSmallAngleSpeedS_BSPathingNode = DEG_1_BSPathingNode;
}
