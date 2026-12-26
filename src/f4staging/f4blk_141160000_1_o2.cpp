// src/f4staging/f4blk_141160000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <float.h>

// @f4 0x141161230
namespace f4m_141161230 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141161230(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141161230

// @f4 0x1411612b0
namespace f4m_1411612b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411612b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411612b0

// @f4 0x141161330
namespace f4m_141161330 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141161330(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141161330

// @f4 0x1411613c0
namespace f4m_1411613c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1411613c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411613c0

// @f4 0x1411613e0
namespace f4m_1411613e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1411613e0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1411613e0

// @f4 0x141161430
namespace f4m_141161430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141161430(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141161430

// @f4 0x141161480
namespace f4m_141161480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141161480(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141161480

// @f4 0x1411614e0
namespace f4m_1411614e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411614e0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1411614e0

// @f4 0x141161530
namespace f4m_141161530 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141161530(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141161530

// @f4 0x141161760
namespace f4m_141161760 {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        T* pContext = DAT_146a8c8f0->kCurrentObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x141161760
template <>
template <>
CombatBehaviorExpression<EquipItemFunc>::operator CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*kFunction.pFunction)();
}
}   // namespace f4m_141161760

// @f4 0x1411617c0
namespace f4m_1411617c0 {
// A small intrusive smart pointer (only what this unit uses).
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatInventoryItem;

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& GetItem() const;
};

// Calls a member function of the current thread context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    template <class R>
    operator R() const {
        T* pContext = DAT_146a8c8f0->kCurrentObject.GetObject<T>();
        return (pContext->*pFunction)();
    }

    F pFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;

// Returns the item the current equip context holds.
// src: PC_PDB_2019 0x1411617c0
template <>
template <>
EquipItemFunc::operator CombatInventoryItem*() const {
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
    CombatBehaviorEquipContext* pContext = kObject.GetObject<CombatBehaviorEquipContext>();
    return (pContext->*pFunction)();
}
}   // namespace f4m_1411617c0

// @f4 0x141161820
namespace f4m_141161820 {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextMagic {
public:
    float GetChargeTime() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

template <class F, class A>
class CombatBehaviorExpression<CombatBehaviorFunc1<F, A> > {
public:
    template <class R>
    operator R() const {
        return kFunction.pFunction(kFunction.kArgument);
    }

    CombatBehaviorFunc1<F, A> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const> MagicFloatFunc;

typedef CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<MagicFloatFunc> > Func1Type;

// src: PC_PDB_2019 0x141161820
template CombatBehaviorExpression<Func1Type>::operator bool() const;
}   // namespace f4m_141161820

// @f4 0x141161880
namespace f4m_141161880 {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextMagic {
public:
    float GetChargeTime() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const> MagicFloatFunc;

// src: PC_PDB_2019 0x141161880
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<MagicFloatFunc> >::operator bool() const;
}   // namespace f4m_141161880

// @f4 0x1411619f0
namespace f4m_1411619f0 {
struct FUN_1411619f0_Object;

void FUN_141161a30(FUN_1411619f0_Object* object);

// Constructor wrapper: runs the base initialisation and returns the object.
FUN_1411619f0_Object* FUN_1411619f0(FUN_1411619f0_Object* object)
{
    FUN_141161a30(object);
    return object;
}
}   // namespace f4m_1411619f0

// @f4 0x141161a10
namespace f4m_141161a10 {
void FUN_141161b20(void* apThis);

void* FUN_141161a10(void* apThis)
{
	FUN_141161b20(apThis);
	return apThis;
}
}   // namespace f4m_141161a10

// @f4 0x141161a30
namespace f4m_141161a30 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d71338;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_141161a30(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d71338;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    FUN_141b41fc0(&owner->field_08, FUN_141b41d40(&string, name));
    FUN_141b41e60(&string);
    char buffer[0x104];
    FUN_1400431d0(buffer, 0x104, "ValueNode - %s", name);
    FUN_1410c95a0(result, buffer, node);
    return result;
}
}   // namespace f4m_141161a30

// @f4 0x141161b20
namespace f4m_141161b20 {
// CombatBehaviorTreeNode base (8 bytes: vftable pointer) // src: PDB 1.10.155
// The allocated block is 0x38 bytes: node at offset 0, then a second struct at offset 0x8
// with vtable slot at +0x28 (offset 0x28 from node base = offset 0x20 from second struct)
// and value at +0x30 (offset 0x28 from second struct)
struct CombatBehaviorTreeNode {
    void* vftable;
};

// CombatBehaviorTree::TreeBuilder // src: PDB 1.10.155
struct TreeBuilder;

// --- Forward declarations ---

extern const char DAT_142d0bf80[];
extern const unsigned char DAT_142d71398[];
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(char* pInitialized, uint32_t* puiinitFence);
void* FUN_141b0efd0(void* pBuffer, uint32_t size, uint32_t alignment, bool zeroInit);
void FUN_1410cb900(CombatBehaviorTreeNode* thisptr);
BSFixedString* FUN_141b41d40(BSFixedString* thisptr, const char* apName);
void FUN_141b41e60(BSFixedString* thisptr);
BSFixedString* FUN_141b41fc0(BSFixedString* thisptr, const BSFixedString* src);
void FUN_1400431d0(char* buf, uint32_t bufSize, const char* fmt, ...);
void FUN_1410c95a0(TreeBuilder* builder, const char* name, CombatBehaviorTreeNode* node);

// CombatBehaviorTree::AddValueNodeT<unsigned int,enum MagicSystem::CastingType> // src: PDB 1.10.155
TreeBuilder* FUN_141161b20(TreeBuilder* result, const char* apName, uint32_t* arValue, const unsigned char* apNode)
{
    CombatBehaviorTreeNode* node;
    char pname[272];

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450((char*)&DAT_1438cc980, &DAT_1438cce00);
    }

    void* pAlloc = FUN_141b0efd0((void*)&DAT_1438cc980, 0x38, 0, false);
    node = (CombatBehaviorTreeNode*)pAlloc;

    if (pAlloc != nullptr) {
        FUN_1410cb900(node);
        *(const unsigned char**)((char*)node + 0x28) = apNode;
        node->vftable = (void*)&DAT_142d71398;
        *(uint32_t*)((char*)node + 0x30) = *arValue;
    } else {
        node = nullptr;
    }

    BSFixedString v13;
    BSFixedString* pStr = FUN_141b41d40(&v13, apName);
    FUN_141b41fc0((BSFixedString*)((char*)apNode + 8), pStr);
    FUN_141b41e60(&v13);

    FUN_1400431d0(pname, 0x104, DAT_142d0bf80, apName);
    FUN_1410c95a0(result, pname, node);
    return result;
}
}   // namespace f4m_141161b20

// @f4 0x141161c10
namespace f4m_141161c10 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7fd0(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7be0();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A behavior that casts a concentration spell.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCastConcentrationSpell {
public:
    CombatBehaviorCastConcentrationSpell() : startTime(-FLT_MAX), endTime(-FLT_MAX), casting(false) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    float startTime;
    float endTime;
    bool casting;
};

// Makes room for a CombatBehaviorCastConcentrationSpell on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorCastConcentrationSpell) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorCastConcentrationSpell;
    return object;
}
}   // namespace f4m_141161c10

// @f4 0x141161c70
namespace f4m_141161c70 {
// Allocates a concentration-spell casting behavior on a combat behavior stack: the stack's buffer is made big enough,
// the new object's position is taken and the size advanced, the behavior is built in place (its cast timer unset, the
// dual-cast flag from the argument), and a pointer object (stack and position) is returned.
// Names from the PDB (src: PDB 1.10.155): CombatBehaviorStack with Allocate, CheckBuffer (in a comment), pBuffer,
// uiBufferSize and uiSize, its ObjectPtr with pStack, uiPosition and QPosition, CombatBehaviorCastConcentrationSpell
// with CheckCastTimer and bDualCast, AITimer with its members. The types are private stand-ins until include/ has them.

// src: PDB 1.10.155
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155 (members and constructor)
class CombatBehaviorCastConcentrationSpell
{
public:
    CombatBehaviorCastConcentrationSpell(bool dualCast) : bDualCast(dualCast) {}

    AITimer CheckCastTimer;
    bool    bDualCast;
};

// src: PDB 1.10.155 (class, members and methods)
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(const CombatBehaviorStack* stack, uint32_t position) : pStack(stack), uiPosition(position) {}

        uint32_t QPosition() const { return uiPosition; }

        const CombatBehaviorStack* pStack;
        uint32_t                   uiPosition;
    };

    template <class T, class Data1>
    ObjectPtr Allocate(const Data1& data1);

    void FUN_14086c050(uint32_t size);   // CheckBuffer (src: PDB 1.10.155)

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastConcentrationSpell, bool>(
    const bool& data1)
{
    uint32_t newSize = uiSize + sizeof(CombatBehaviorCastConcentrationSpell);
    FUN_14086c050(newSize);
    ObjectPtr object(this, uiSize);
    uiSize = newSize;
    new (pBuffer + object.QPosition()) CombatBehaviorCastConcentrationSpell(data1);
    return object;
}
}   // namespace f4m_141161c70

// @f4 0x141161ce0
namespace f4m_141161ce0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7fd0(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7be0();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A behavior that casts a spell at once.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCastImmediateSpell {
public:
    CombatBehaviorCastImmediateSpell() : startTime(-FLT_MAX), endTime(-FLT_MAX), casting(false) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {

    }

    float startTime;
    float endTime;
    bool casting;
};

// Makes room for a CombatBehaviorCastImmediateSpell on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorCastImmediateSpell>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorCastImmediateSpell) + 3) & ~3u);
    FUN_14086c050(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorCastImmediateSpell;
    return object;
}
}   // namespace f4m_141161ce0

// @f4 0x141161d40
namespace f4m_141161d40 {
struct BehaviorBuffer;

struct SampleHandle
{
    BehaviorBuffer* buffer;
    uint32_t offset;
};

struct SampleState
{
    float minimum;
    float maximum;
    uint8_t mode;

    explicit SampleState(uint8_t sampleMode)
        : minimum(-FLT_MAX), maximum(-FLT_MAX), mode(sampleMode) {}
};

struct BehaviorBuffer
{
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t size;

    SampleHandle FUN_141161d40(const uint8_t& mode);
};

void FUN_14086c050(BehaviorBuffer* buffer, uint32_t requiredCapacity);

SampleHandle BehaviorBuffer::FUN_141161d40(const uint8_t& mode)
{
    const uint32_t newSize = size + sizeof(SampleState);
    FUN_14086c050(this, newSize);
    const uint32_t offset = size;
    SampleHandle result = { this, offset };
    size = newSize;
    new (bytes + offset) SampleState(mode);
    return result;
}
}   // namespace f4m_141161d40

// @f4 0x141161db0
namespace f4m_141161db0 {
struct PayloadLayout
{
    void* fields;
    uint64_t field08;
    uint32_t fieldCount;
    uint32_t field14;
    uint32_t payloadSize;
};

struct Entry
{
    uint64_t field00;
    uint64_t field08;
    void* owner;
    void* next;
};

struct EntryArena;
struct EntryHandle
{
    EntryArena* arena;
    uint32_t offset;
};

struct EntryArena
{
    uint8_t* storage;
    uint32_t capacity;
    uint32_t used;

    EntryHandle FUN_141161db0();
};

const PayloadLayout* FUN_141164350();
void FUN_14086c050(EntryArena* arena, uint32_t capacity);
void FUN_141162a10(Entry* entry);

inline uint32_t AlignToWord(uint32_t size)
{
    return (size + 3) & ~3u;
}

EntryHandle EntryArena::FUN_141161db0()
{
    const uint32_t payloadSize = AlignToWord(FUN_141164350()->payloadSize);
    const uint32_t newSize = used + AlignToWord(sizeof(Entry) + payloadSize);
    FUN_14086c050(this, newSize);

    const uint32_t offset = used;
    used = newSize;
    EntryHandle handle = { this, offset };

    Entry* entry = reinterpret_cast<Entry*>(reinterpret_cast<uintptr_t>(storage) + offset);
    if (entry)
    {
        FUN_141162a10(entry);
        entry->owner = 0;
        entry->next = 0;
    }
    return handle;
}
}   // namespace f4m_141161db0

// @f4 0x141161e20
namespace f4m_141161e20 {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* DAT_146a8c8f0;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret FUN_141161e20(Callback* cb);
};

Info* FUN_141164350(Buffer* b) throw();
void FUN_14086c050(Buffer* b, uint32_t size) throw();
void FUN_14115e800(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::FUN_141161e20(Callback* cb)
{
    Info* info = FUN_141164350(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x20) + this->used;
    FUN_14086c050(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = DAT_146a8c8f0;
        Table* table = td->table;
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        FUN_14115e800(ptr, *res);
    }
    return r;
}
}   // namespace f4m_141161e20

// @f4 0x141161ee0
namespace f4m_141161ee0 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_141161ee0(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_141161ee0

// @f4 0x141161f30
namespace f4m_141161f30 {
// The engine's heap.  src: reasoned name
struct MemoryManager {
    char unknown000[1];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void FUN_1410cb900(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* DAT_142d713f8[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        FUN_1410cb900(this);
        vtable = DAT_142d713f8;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* FUN_141161f30(const NodeExpression* condition, bool negated)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*condition, negated) : nullptr;
}
}   // namespace f4m_141161f30

// @f4 0x141161fd0
namespace f4m_141161fd0 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d70fd8;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_141161fd0(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d70fd8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_141161fd0
