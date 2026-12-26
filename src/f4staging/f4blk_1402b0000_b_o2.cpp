// src/f4staging/f4blk_1402b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x1402bb080
namespace f4m_1402bb080 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_1402b3900(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1402bb080(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1402b3900(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1402bb080(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb080

// @f4 0x1402bb160
namespace f4m_1402bb160 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_1402b7690(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1402bb160(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1402b7690(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1402bb160(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb160

// @f4 0x1402bb240
namespace f4m_1402bb240 {
class NiNode;

class NiCollisionObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void* GetWorldObject();
};

// The functor run on every collision object of the tree.
struct CollisionVisitor {
    int FUN_1402b2710(NiCollisionObject* collision);
};

enum VisitControl {
    kVisitContinue,
    kVisitStop,
    kVisitSkipChildren
};

class NiAVObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual NiNode* IsNode();

    NiCollisionObject* GetCollisionObject() const {
        return *reinterpret_cast<NiCollisionObject* const*>(reinterpret_cast<const uint8_t*>(this) + 0x100);
    }
};

// The child array of a node.
struct NiChildArray {
    const void* const* vtable;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;

    NiAVObject* GetAt(uint32_t index) const { return data[index]; }
};

class NiNode : public NiAVObject {
public:
    const NiChildArray& GetChildren() const {
        return *reinterpret_cast<const NiChildArray*>(reinterpret_cast<const uint8_t*>(this) + 0x120);
    }
};

// Visits the collision objects of a scene graph, depth first, until the visitor stops it.
int FUN_1402bb240(NiAVObject* object, CollisionVisitor& visitor) {
    int result = kVisitContinue;
    if (object) {
        NiCollisionObject* collision = object->GetCollisionObject();
        if (collision && collision->GetWorldObject())
            result = visitor.FUN_1402b2710(collision);
        if (result == kVisitSkipChildren)
            result = kVisitContinue;
        else {
            NiNode* node = object->IsNode();
            if (node) {
                uint32_t count = node->GetChildren().size;
                for (uint32_t i = 0; i < count && result != kVisitStop; ++i)
                    result = FUN_1402bb240(node->GetChildren().GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb240

// @f4 0x1402bb320
namespace f4m_1402bb320 {
struct CollisionBody
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t flags;
    uint16_t unk44;
    uint16_t layer;
};

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void* GetBody();
};

CollisionBody* FUN_141d7f710(NiCollisionObject* object);

class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual NiNode* IsNode();

    NiCollisionObject* GetCollisionObject() { return *reinterpret_cast<NiCollisionObject**>(reinterpret_cast<uint8_t*>(this) + 0x100); }
};

class NiNode : public NiAVObject
{
public:
    NiAVObject** GetChildren() { return *reinterpret_cast<NiAVObject***>(reinterpret_cast<uint8_t*>(this) + 0x128); }

    uint16_t GetChildCount() { return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x132); }
};

struct LayerVisitor
{
    uint32_t* layer;
};

// Clears flag 0x10000000 on every body in the tree whose layer differs from the visitor's; returns 1 to stop.
int FUN_1402bb320(NiAVObject* object, LayerVisitor* visitor)
{
    uint32_t i = 0;
    int result = 0;
    if (object)
    {
        NiCollisionObject* collision = object->GetCollisionObject();
        if (collision && collision->GetBody())
        {
            CollisionBody* body = FUN_141d7f710(collision);
            if (body && body->layer != *visitor->layer)
                body->flags &= ~0x10000000u;
        }
        NiNode* node = object->IsNode();
        if (node)
        {
            uint32_t count = node->GetChildCount();
            for (; i < count; ++i)
            {
                if (result == 1)
                    break;
                NiAVObject* child = node->GetChildren()[i];
                result = FUN_1402bb320(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb320

// @f4 0x1402bb400
namespace f4m_1402bb400 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_1402b2c50(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_1402bb400(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1402b2c50(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_1402bb400(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb400

// @f4 0x1402bb4e0
namespace f4m_1402bb4e0 {
// FUN_1402bb4e0: walks a scene graph depth first. Each node is handed to FUN_1402b7500 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_1402b7500(Visitor* visitor, NiNode* node);

uint32_t FUN_1402bb4e0(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_1402b7500(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_1402bb4e0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb4e0

// @f4 0x1402bb5a0
namespace f4m_1402bb5a0 {
// FUN_1402bb5a0: walks a scene graph depth first. Each node is handed to FUN_1402b4090 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_1402b4090(Visitor* visitor, NiNode* node);

uint32_t FUN_1402bb5a0(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_1402b4090(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_1402bb5a0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402bb5a0

// @f4 0x1402bb7a0
namespace f4m_1402bb7a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402bb7a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402bb7a0* FUN_1402bb7a0();
};

extern void FUN_141b10d00(void*);

Cls1402bb7a0* Cls1402bb7a0::FUN_1402bb7a0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1402bb7a0

// @f4 0x1402bb7d0
namespace f4m_1402bb7d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402bb7d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402bb7d0

// @f4 0x1402bb7f0
namespace f4m_1402bb7f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402bb7f0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402bb7f0* FUN_1402bb7f0();
};

extern void FUN_141b10d00(void*);

Cls1402bb7f0* Cls1402bb7f0::FUN_1402bb7f0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1402bb7f0

// @f4 0x1402bb820
namespace f4m_1402bb820 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_142c6b140[];
extern void FUN_141b114f0(void*);
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayForC0ByteEntries(uint8_t* fields, uint32_t count) {
    FUN_141b114f0(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c6b140, fields};
    FUN_141b10d50(entries, callback, count, 0xc0);
    return fields;
}
}   // namespace f4m_1402bb820

// @f4 0x1402bb880
namespace f4m_1402bb880 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402bb880(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402bb880

// @f4 0x1402bb930
namespace f4m_1402bb930 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1402bb930(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bb930

// @f4 0x1402bb980
namespace f4m_1402bb980 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1402bb980(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bb980

// @f4 0x1402bb9d0
namespace f4m_1402bb9d0 {
struct ScratchAllocator
{
    void* heap;
};

struct ScratchBlock
{
    ScratchBlock*& Next()
    {
        return *reinterpret_cast<ScratchBlock**>(reinterpret_cast<uint8_t*>(this) + 0x30);
    }

    uint32_t& UsedCount()
    {
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x68);
    }
};

void FUN_141b13830(ScratchAllocator* allocator);
ScratchBlock* FUN_141b138a0(ScratchAllocator* allocator, uint32_t bytes);

struct ScratchBuffer
{
    ScratchAllocator allocator;
    uint32_t count;
    uint32_t capacity;
    ScratchBlock* first;
    ScratchBlock* current;

    ScratchBuffer();
    ScratchBuffer* FUN_1402bb9d0();
};

inline ScratchBuffer::ScratchBuffer()
{
    FUN_141b13830(&allocator);
    capacity = 6;
    count = 0;
    first = 0;
    current = 0;
    ScratchBlock* block = FUN_141b138a0(&allocator, 0x80);
    block->UsedCount() = 0;
    block->Next() = 0;
    first = block;
}

ScratchBuffer* ScratchBuffer::FUN_1402bb9d0()
{
    this->ScratchBuffer::ScratchBuffer();
    return this;
}
}   // namespace f4m_1402bb9d0

// @f4 0x1402bba20
namespace f4m_1402bba20 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1402bba20(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bba20

// @f4 0x1402bbad0
namespace f4m_1402bbad0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1402bbad0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bbad0

// @f4 0x1402bbb20
namespace f4m_1402bbb20 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1402bbb20(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bbb20

// @f4 0x1402bbbf0
namespace f4m_1402bbbf0 {
uint64_t FUN_1402bbbf0(uint64_t value)
{
    return value;
}
}   // namespace f4m_1402bbbf0

// @f4 0x1402bbc00
namespace f4m_1402bbc00 {
struct S { float a; float b; float c; };
S* FUN_1402bbc00(S* self, float x, float y, float z)
{
    self->a = x;
    self->b = y;
    self->c = z;
    return self;
}
}   // namespace f4m_1402bbc00

// @f4 0x1402bbc20
namespace f4m_1402bbc20 {
// Returns the object itself.
void* FUN_1402bbc20(void* self) { return self; }
}   // namespace f4m_1402bbc20

// @f4 0x1402bbc30
namespace f4m_1402bbc30 {
struct TableSentinel;
// The marker that ends every chain of an empty table.
extern const TableSentinel DAT_1436e01ac;

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    ScatterTableState* FUN_1402bbc30();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    const TableSentinel* sentinel;
    uint64_t unk18;
    void* entries;
};

// Sets the table up empty and returns it.
ScatterTableState* ScatterTableState::FUN_1402bbc30()
{
    capacity = 0;
    free = 0;
    good = 0;
    sentinel = &DAT_1436e01ac;
    entries = 0;
    return this;
}
}   // namespace f4m_1402bbc30

// @f4 0x1402bbc50
namespace f4m_1402bbc50 {
extern uint8_t DAT_1436e01ac;
// src: reasoned — initializes empty string-buffer storage and its default data
// pointer.
void *InitializeDefaultStringBuffer(void *buffer) {
  uint8_t *data = static_cast<uint8_t *>(buffer);
  *reinterpret_cast<uint64_t *>(data + 4) = 0;
  *reinterpret_cast<uint32_t *>(data + 0xC) = 0;
  *reinterpret_cast<void **>(data + 0x10) = &DAT_1436e01ac;
  *reinterpret_cast<uint64_t *>(data + 0x20) = 0;
  return buffer;
}
}   // namespace f4m_1402bbc50

// @f4 0x1402bbc70
namespace f4m_1402bbc70 {
// src: REASONED initializes two fields from separate caller-provided inputs.
uint8_t* CopyInputsToDwordAt0AndQwordAt8(uint8_t* fields, const uint32_t* first, const uint64_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    *reinterpret_cast<uint64_t*>(fields + 8) = second[0];
    return fields;
}
}   // namespace f4m_1402bbc70

// @f4 0x1402bbc80
namespace f4m_1402bbc80 {
// src: REASONED initializes one value field and the fields supplied through both input pointers.
uint8_t* InitializeThreeInputsAt0And10And8(uint8_t* fields, uintptr_t value, const uint32_t* first, const uintptr_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    const uintptr_t extra = second[0];
    *reinterpret_cast<uint64_t*>(fields + 16) = value;
    *reinterpret_cast<uint64_t*>(fields + 8) = extra;
    return fields;
}
}   // namespace f4m_1402bbc80

// @f4 0x1402bbca0
namespace f4m_1402bbca0 {
// Returns the object itself.
void* FUN_1402bbca0(void* self) { return self; }
}   // namespace f4m_1402bbca0

// @f4 0x1402bbcb0
namespace f4m_1402bbcb0 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x4];
	unsigned __int64 u4;
	unsigned int uc;
	void** pVtable10;
};
#pragma pack(pop)
extern void* DAT_1436e01ac[];

Object* FUN_1402bbcb0(Object* apThis)
{
	apThis->u4 = 0;
	apThis->uc = 0;
	apThis->pVtable10 = DAT_1436e01ac;
	return apThis;
}
}   // namespace f4m_1402bbcb0

// @f4 0x1402bbcd0
namespace f4m_1402bbcd0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_1402bbcd0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1402bbcd0

// @f4 0x1402bbe30
namespace f4m_1402bbe30 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* FUN_1402bbe30();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_1402bbe30()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace f4m_1402bbe30

// @f4 0x1402bbe70
namespace f4m_1402bbe70 {
void FUN_141b114f0(void* apThis);

void* FUN_1402bbe70(void* apThis)
{
	FUN_141b114f0(apThis);
	return apThis;
}
}   // namespace f4m_1402bbe70

// @f4 0x1402bbec0
namespace f4m_1402bbec0 {
uint64_t FUN_141b965e0();
uint64_t FUN_141b10fd0(uint64_t);
uint64_t FUN_141b10d00(uint64_t);
uint64_t FUN_141b966c0(uint64_t, uint64_t);

extern unsigned char DAT_142c6b2d8[];
extern unsigned char DAT_1458e29e8[];

uint64_t FUN_1402bbec0(uint64_t arg1)
{
    FUN_141b965e0();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c6b2d8);
    uint64_t loopValue1 = arg1 + 0x18;
    uint32_t loopValue2 = 15;
    do {
        FUN_141b10fd0(loopValue1);
        FUN_141b10d00(loopValue1 + 0x10);
        loopValue1 = (loopValue1 + 0x18);
        loopValue2 = (loopValue2 - 1);
    } while (static_cast<int32_t>(loopValue2) >= 0);
    FUN_141b966c0(arg1, reinterpret_cast<uintptr_t>(DAT_1458e29e8));
    return arg1;
}
}   // namespace f4m_1402bbec0

// @f4 0x1402bbf30
namespace f4m_1402bbf30 {
struct StringPoolEntry;

struct NiExtraData {
    const void* dispatch;
    uint32_t refCount;
    BSFixedString name;
};

struct BSShaderMaterialExtraData : NiExtraData {
    void* material;
};

extern const void* const DAT_142c6afd8[];
extern BSFixedString DAT_146723138;
NiExtraData* FUN_141b965e0(NiExtraData* data);
void FUN_141b966c0(NiExtraData* data, const BSFixedString& name);

// RTTI: BSShaderMaterialExtraData.
extern "C" BSShaderMaterialExtraData* FUN_1402bbf30(BSShaderMaterialExtraData* data, void* material)
{
    FUN_141b965e0(data);
    data->dispatch = DAT_142c6afd8;
    data->material = material;
    FUN_141b966c0(data, DAT_146723138);
    return data;
}
}   // namespace f4m_1402bbf30

// @f4 0x1402bbf90
namespace f4m_1402bbf90 {
void FUN_141b41d70(void* apThis);

void* FUN_1402bbf90(void* apThis)
{
	FUN_141b41d70(apThis);
	return apThis;
}
}   // namespace f4m_1402bbf90

// @f4 0x1402bbfb0
namespace f4m_1402bbfb0 {
void FUN_141b41d40(void*, int);

void* FUN_1402bbfb0(void* apArg1)
{
    FUN_141b41d40(apArg1, 0);
    return apArg1;
}
}   // namespace f4m_1402bbfb0
