// Functions of game/interface/PipboyValue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140c47ac0  game/interface/PipboyValue.cpp:32
namespace ns_PipboyValue_ctor {
extern int32_t PipboyValue_uiNextIdS;

class PipboyValue {
public:
    PipboyValue(uint64_t value);
    virtual ~PipboyValue();
    uint32_t id;
    uint8_t flagA;
    uint8_t flagB;
    uint8_t pade[0x2];
    uint64_t value;
};

PipboyValue::PipboyValue(uint64_t value)
    : id((uint32_t)PipboyValue_uiNextIdS), flagA(1), flagB(1), value(value)
{
    ++PipboyValue_uiNextIdS;
}
}   // namespace ns_PipboyValue_ctor

// @f4 0x140c47af0  game/interface/PipboyValue.cpp:37
namespace ns_PipboyValue_dtor {
// The destructor of PipboyValue: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class PipboyValue {
public:
    virtual ~PipboyValue();
};

PipboyValue::~PipboyValue()
{
}
}   // namespace ns_PipboyValue_dtor

// @f4 0x140c47b10  game/interface/PipboyValue.cpp:42
// Stand-in for the object this accessor reads a counter from.
struct CounterObject
{
    void *unk00;
    int unk08;
};

int PipboyValue_GetId(CounterObject *self)
{
    return self->unk08;
}

// @f4 0x140c47b20  game/interface/PipboyValue.cpp:98
namespace ns_PipboyValue_SerializeChanges {
class Stream;

void BSByteBuffer_Write(Stream* stream, const void* data, uint32_t size) throw();

class PipboyValue
{
public:
    virtual void Slot0();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual uint8_t GetType();

    uint32_t id;        // 0x08
    uint8_t pad[1];
    uint8_t dirty;      // 0x0d

    void PipboyValue_SerializeChanges(Stream** stream);
};

void PipboyValue::PipboyValue_SerializeChanges(Stream** arSerializer)
{
    union { uint8_t byte; uint32_t word; } tmp;
    tmp.byte = GetType();
    BSByteBuffer_Write(*arSerializer, &tmp, 1);
    tmp.word = id;
    BSByteBuffer_Write(*arSerializer, &tmp, 4);
    dirty = 0;
}
}   // namespace ns_PipboyValue_SerializeChanges

// @f4 0x140c47b80  game/interface/PipboyValue.cpp:50
// name: tail-called by 16 functions

// src: reasoned name (walks a linked list of nodes, initializing each node's two flags to 1 and

struct FlagNode {
    uint32_t pad[3];
    uint8_t initialized;
    uint8_t done;
    uint8_t pad2[2];
    FlagNode* next;
};

void MarkNodeChainDone(FlagNode* node)
{
    for (;;) {
        if (node->initialized && node->done)
            return;
        node->initialized = 1;
        node->done = 1;
        node = node->next;
        if (!node)
            return;
    }
}

// @f4 0x140c47bb0  game/interface/PipboyValue.cpp:67
// Reasoned: marks this node and its unmarked parents (flag 0xc, parent 0x10).
struct PipboyValue_SetDirtyToGame_Node
{
    void PipboyValue_SetDirtyToGame();

    uint8_t          unk00[0xc];
    bool             marked; // 0xc
    uint8_t          unkPad[3];
    PipboyValue_SetDirtyToGame_Node*     parent; // 0x10
};

void PipboyValue_SetDirtyToGame_Node::PipboyValue_SetDirtyToGame()
{
    PipboyValue_SetDirtyToGame_Node* node = this;
    if (node->marked)
        return;
    do
    {
        node->marked = true;
        node = node->parent;
    } while (node && !node->marked);
}

// @f4 0x140c47be0  game/interface/PipboyValue.cpp:83
// Reasoned: marks this node and its unmarked parents (flag 0xd, parent 0x10).
struct PipboyValue_SetDirtyToCompanion_Node
{
    void PipboyValue_SetDirtyToCompanion();

    uint8_t          unk00[0xd];
    bool             marked; // 0xd
    uint8_t          unkPad[2];
    PipboyValue_SetDirtyToCompanion_Node*     parent; // 0x10
};

void PipboyValue_SetDirtyToCompanion_Node::PipboyValue_SetDirtyToCompanion()
{
    PipboyValue_SetDirtyToCompanion_Node* node = this;
    if (node->marked)
        return;
    do
    {
        node->marked = true;
        node = node->parent;
    } while (node && !node->marked);
}

// @f4 0x140c47c10  bscompanion/BSBinarySerializer.h:46
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 1, then answers 1).
uint32_t BSBinarySerializer_Serialize_PipboyValue_SERIALIZATION_DATA_TYPE(void** holder, void* argument)
{
    BSByteBuffer_Write(*holder, argument, 1);
    return 1;
}

// @f4 0x140c47c30
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVPipboyValue@@)
class PipboyValue {
public:
    virtual ~PipboyValue() {}
};

// src: RTTI (slot 0 of PipboyValue's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyValue* object, unsigned int flags)
{
    object->PipboyValue::~PipboyValue();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
