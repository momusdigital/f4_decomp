// src/f4staging/f4blk_141cb0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>
#include <cstdint>
#include <new>

// @f4 0x141cb9070
namespace f4m_141cb9070 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

struct StatCounter {
    volatile int count;
};

extern "C" void* FUN_140125320(void*, void*);
extern "C" __int64 FUN_141b41ca0(__int64);
extern "C" void FUN_141b41fc0(__int64, __int64);
extern "C" void FUN_141b41e60(__int64);
extern "C" void FUN_141cb3f90(__int64, __int64);

void FUN_141cb9070(__int64 self, uint8_t** apReq)
{
    uint8_t* req = *apReq;
    StatCounter* stat = (StatCounter*)(*(void**)(req + 0xd8));
    if (stat != 0) {
        int value = stat->count;
        req = *apReq;
        ((StatCounter*)(*(void**)(req + 0xd8)))->count = *(uint8_t*)(req + 0x10c) + value;
    }

    req = *apReq;
    __int64 zero = (unsigned int)0;
    void* obj = *(void**)(req + 0xc8);
    if (obj != 0) {
        *(void**)(req + 0xc8) = (void*)(uintptr_t)zero;
        long n = _InterlockedDecrement((long*)((uint8_t*)obj + 8));
        if (n == 0) {
            ((vc0*)obj)->s1();
        }
    }

    req = *apReq;
    FUN_140125320((void*)(req + 0xc0), (void*)0);

    req = *apReq;
    __int64 temp;
    __int64* pTemp = &temp;
    *(uint64_t*)(req + 0xb0) = (uint64_t)zero;
    __int64 str = FUN_141b41ca0((__int64)pTemp);
    req = *apReq;
    FUN_141b41fc0((__int64)(req + 0xd0), str);
    FUN_141b41e60((__int64)pTemp);

    req = *apReq;
    *(uint64_t*)(req + 0xe0) = (uint64_t)zero;
    req = *apReq;
    *(uint64_t*)(req + 0xd8) = (uint64_t)zero;
    req = *apReq;
    *(uint8_t*)(req + 0x10a) = (uint8_t)zero;
    req = *apReq;
    *(uint8_t*)(req + 0x10c) = 1;
    req = *apReq;
    *(uint8_t*)(req + 0x10d) = (uint8_t)zero;

    req = *apReq;
    if (*(uint8_t*)(req + 0x10b) != (uint8_t)zero) {
        FUN_141cb3f90(self + 0x90280, (__int64)req);
    }

    *apReq = (uint8_t*)(uintptr_t)zero;
}
}   // namespace f4m_141cb9070

// @f4 0x141cb9170
namespace f4m_141cb9170 {
struct TaggedRBNode_141cb9170 {
    uint64_t entryField0;
    uint64_t entryField1;
    TaggedRBNode_141cb9170* left;
    TaggedRBNode_141cb9170* right;
    TaggedRBNode_141cb9170** rootPtr;
    uint64_t entryField2;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141cb9170* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141cb9170*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141cb9170* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool FUN_141cb0dd0(TaggedRBNode_141cb9170** rootPtr, TaggedRBNode_141cb9170*& x, TaggedRBNode_141cb9170*& xParent);
extern bool FUN_141cb1060(TaggedRBNode_141cb9170** rootPtr, TaggedRBNode_141cb9170*& x, TaggedRBNode_141cb9170*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode_141cb9170(TaggedRBNode_141cb9170* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode_141cb9170** rootPtr = node->rootPtr;
    TaggedRBNode_141cb9170* x;
    TaggedRBNode_141cb9170* xParent;
    TaggedRBNode_141cb9170* y = node;
    TaggedRBNode_141cb9170* cx;
    TaggedRBNode_141cb9170* cp;

    TaggedRBNode_141cb9170* left = node->left;
    TaggedRBNode_141cb9170* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        xParent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            xParent = cp;
        } else {
            cp = y->GetParent();
            xParent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode_141cb9170* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = FUN_141cb0dd0(rootPtr, x, xParent);
            } else {
                done = FUN_141cb1060(rootPtr, x, xParent);
            }
            if (!done) {
                cx = x;
                cp = xParent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace f4m_141cb9170

// @f4 0x141cb9310
namespace f4m_141cb9310 {
struct _141cb9310_Node;
extern "C" bool FUN_141cb0f10(_141cb9310_Node** root, _141cb9310_Node** fixNode, _141cb9310_Node** fixParent);
extern "C" bool FUN_141cb11a0(_141cb9310_Node** root, _141cb9310_Node** fixNode, _141cb9310_Node** fixParent);

struct _141cb9310_Node {
    uint8_t pad_0[0x90];
    uintptr_t parentColor;
    _141cb9310_Node* left;
    _141cb9310_Node* right;
    _141cb9310_Node** root;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode_141cb9310(_141cb9310_Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    _141cb9310_Node** rootPtr = z->root;
    _141cb9310_Node* leftNode = z->left;
    _141cb9310_Node* y = z;
    _141cb9310_Node* fixNode;
    _141cb9310_Node* fixParent;
    _141cb9310_Node* fn;
    _141cb9310_Node* fp;
    _141cb9310_Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (_141cb9310_Node*)(z->parentColor & ~(uintptr_t)1);
        fixParent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            fixParent = fp;
        } else {
            fp = (_141cb9310_Node*)(y->parentColor & ~(uintptr_t)1);
            fixParent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        _141cb9310_Node* zParent = (_141cb9310_Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? FUN_141cb0f10(rootPtr, &fixNode, &fixParent)
                : FUN_141cb11a0(rootPtr, &fixNode, &fixParent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = fixParent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace f4m_141cb9310

// @f4 0x141cb9510
namespace f4m_141cb9510 {
struct Object;

struct Object
{
	char pad00[0xffc];
	unsigned int uffc;
};

unsigned __int64 FUN_141cba300(Object*, unsigned int, unsigned int);

void FUN_141cb9510(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->uffc - 1;
	unsigned __int64 r0 = FUN_141cba300(apThis, (unsigned int)auiArg1 - 1, v0);
	unsigned __int64 v1 = r0;
	apThis->uffc = v0;
}
}   // namespace f4m_141cb9510

// @f4 0x141cb9540
namespace f4m_141cb9540 {
struct TaggedRBNode_141cb9170 {
    uint64_t flags;
    uint64_t unk08;
    TaggedRBNode_141cb9170* left;
    TaggedRBNode_141cb9170* right;
    TaggedRBNode_141cb9170** rootPtr;
    TaggedRBNode_141cb9170* prev;
    TaggedRBNode_141cb9170* next;
    uintptr_t parentColor;
};

struct TaggedRBTree_141cb9540 {
    uint64_t unk00;
    TaggedRBNode_141cb9170* root;
    int32_t count;
};

void UnlinkTaggedRBNode_141cb9170(TaggedRBNode_141cb9170* node);

void remove_node_141cb9540(TaggedRBTree_141cb9540* tree, TaggedRBNode_141cb9170* node) {
    if (node->flags & 0x4000000000000000ULL) {
        TaggedRBNode_141cb9170* next = node->next;
        if (next != node) {
            TaggedRBNode_141cb9170** rootPtr = &tree->root;
            next->parentColor = (node->parentColor & 1) ? (next->parentColor | 1) : (next->parentColor & ~1ULL);
            TaggedRBNode_141cb9170* parent = (TaggedRBNode_141cb9170*)(node->parentColor & ~1ULL);
            next->parentColor = (next->parentColor & 1) | (uintptr_t)parent;
            if (!parent) {
                *rootPtr = next;
            } else if (parent->left == node) {
                parent->left = next;
            } else {
                parent->right = next;
            }
            TaggedRBNode_141cb9170* left = node->left;
            next->left = left;
            if (left) {
                left->parentColor = (left->parentColor & 1) | (uintptr_t)next;
            }
            TaggedRBNode_141cb9170* right = node->right;
            next->right = right;
            if (right) {
                right->parentColor = (right->parentColor & 1) | (uintptr_t)next;
            }
            next->flags |= 0x4000000000000000ULL;
            next->rootPtr = rootPtr;
            next->prev = node->prev;
            node->prev->next = next;
            node->flags &= ~0x4000000000000000ULL;
            --tree->count;
            return;
        }
        UnlinkTaggedRBNode_141cb9170(node);
        node->flags &= ~0x4000000000000000ULL;
    } else {
        node->next->prev = node->prev;
        node->prev->next = node->next;
    }
    --tree->count;
}
}   // namespace f4m_141cb9540

// @f4 0x141cb9660
namespace f4m_141cb9660 {
extern "C" void FUN_141b137e0(void* q, void* blk);
struct Block {
    char data[0x22000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void FUN_141cb9660(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        FUN_141b137e0(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace f4m_141cb9660

// @f4 0x141cb98b0
namespace f4m_141cb98b0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct RefObject_141cb98b0
{
    virtual ~RefObject_141cb98b0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Request_141cb98b0
{
    char pad00[0x78];
    char name[8];
};

struct ObjectPtr_141cb98b0
{
    RefObject_141cb98b0* ptr;
    ObjectPtr_141cb98b0& operator=(RefObject_141cb98b0* p) throw()
    {
        RefObject_141cb98b0* old = ptr;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct Item_141cb98b0
{
    char pad00[0xb0];
    uint64_t result;
    char pad0b8[0x10];
    ObjectPtr_141cb98b0 object;
    char name[8];
    uint64_t userData;
    char pad0e0[8];
    uint32_t type;
    uint32_t priority;
    char pad0f0[4];
    uint32_t state;
    char pad0f8[0xc];
    uint32_t count;
    char pad108[2];
    bool cancelled;
    char pad10b;
    bool active;
    bool finished;
};

struct Manager_141cb98b0
{
    char pad00[0x88080];
    char queue[0x8200];
    char pool[0x8b20];
    void* event;
};

Item_141cb98b0* FUN_141cb8210(void* pool);
struct Spin_141cb98b0
{
    uint32_t n;
    Spin_141cb98b0() throw() : n(0) {}
    void Yield() throw() { if (n < 10000) { ++n; Sleep(0); } else Sleep(1); }
};

inline Item_141cb98b0* AcquireItem(void* pool)
{
    Spin_141cb98b0 spin;
    Item_141cb98b0* item = FUN_141cb8210(pool);
    while (!item)
    {
        spin.Yield();
        item = FUN_141cb8210(pool);
    }
    return item;
}
inline Item_141cb98b0* AcquireItem2(void* pool)
{
    Item_141cb98b0* item;
    uint32_t spins = 0;
    while ((item = FUN_141cb8210(pool)) == 0)
    {
        if (spins < 10000) { ++spins; Sleep(0); }
        else Sleep(1);
    }
    return item;
}

void FUN_141b41ed0(void* dst, const void* src);
void FUN_141cb3770(Item_141cb98b0* item, Request_141cb98b0* request);
void FUN_141cb3f90(void* queue, Item_141cb98b0* item);

bool FUN_141cb98b0(Manager_141cb98b0* self, RefObject_141cb98b0* object, Request_141cb98b0* request,
                   uint32_t type, uint32_t priority, uint64_t userData)
{
    Spin_141cb98b0 spin;
    Item_141cb98b0* item = FUN_141cb8210(self->pool);
    while (!item)
    {
        spin.Yield();
        item = FUN_141cb8210(self->pool);
    }
    FUN_141b41ed0(item->name, request->name);
    FUN_141cb3770(item, request);
    item->result = 0;
    item->object = object;
    item->type = type;
    item->priority = priority;
    item->state = 0;
    item->count = 1;
    item->cancelled = false;
    item->userData = userData;
    item->active = true;
    item->finished = false;
    FUN_141cb3f90(self->queue, item);
    SetEvent(self->event);
    return true;
}
}   // namespace f4m_141cb98b0

// @f4 0x141cb9c60
namespace f4m_141cb9c60 {
extern "C" uint8_t* FUN_141b13790(void* alloc, uint32_t sz);

void* FUN_141cb9c60(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 139264) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 139264);
        } else {
            blk = FUN_141b13790(pool, 139272);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 139264) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 139264;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 272;
    return res;
}
}   // namespace f4m_141cb9c60

// @f4 0x141cb9d00
namespace f4m_141cb9d00 {
int FUN_141b588f0(void* p);

bool FUN_141cb9d00(char* self)
{
    return FUN_141b588f0(self + 0x10) == 0;
}
}   // namespace f4m_141cb9d00

// @f4 0x141cb9d30
namespace f4m_141cb9d30 {
struct ComparableEntry_141cb9d30
{
    unsigned char unk00[0xec];   
    uint32_t key0;               
    uint32_t key1;               
    unsigned char unk_f4[0x10];  
    int32_t key2;                
};

struct ActiveEntryHolder_141cb9d30
{
    unsigned char unk00[0x98d90];          
    uint64_t unk98d90;                     
    ComparableEntry_141cb9d30* current;    
};

void FUN_141cb7780(void* slot, void* value, uint64_t* key);

void FUN_141cb9d30(ActiveEntryHolder_141cb9d30* holder, ComparableEntry_141cb9d30* entry)
{
    ComparableEntry_141cb9d30* current = holder->current;

    if (current != 0)
    {
        uint64_t currentKey = ((uint64_t)((int64_t)current->key2 << 0x1c) | current->key0) << 0x20 | current->key1;
        uint64_t entryKey   = ((uint64_t)((int64_t)entry->key2 << 0x1c) | entry->key0) << 0x20 | entry->key1;

        if (entryKey < currentKey)
            holder->current = entry;
    }
    else
    {
        holder->current = entry;
    }

    uint64_t key;
    FUN_141cb7780(&holder->unk98d90, entry, &key);
}
}   // namespace f4m_141cb9d30

// @f4 0x141cb9db0
namespace f4m_141cb9db0 {
void FUN_141cb7780(uint64_t, uint64_t, uint64_t);

void FUN_141cb9db0(int64_t argument1,int64_t *argument2)



{

  int64_t value1;

  int64_t value2;

  uint8_t auStackX_10 [8];

  

  value1 = *argument2;

  while (value1 != 0) {

    *argument2 = *(int64_t *)(value1 + 0xb0);

    *(uint64_t *)(value1 + 0xb0) = 0;

    value2 = *(int64_t *)(argument1 + 0x98d98);

    if ((value2 == 0) ||

       ((((int64_t)*(int *)(value1 + 0x104) << 0x1c | (uint64_t)*(uint32_t *)(value1 + 0xec)) << 0x20 |

        (uint64_t)*(uint32_t *)(value1 + 0xf0)) <

        (((int64_t)*(int *)(value2 + 0x104) << 0x1c | (uint64_t)*(uint32_t *)(value2 + 0xec)) << 0x20 |

        (uint64_t)*(uint32_t *)(value2 + 0xf0)))) {

      *(int64_t *)(argument1 + 0x98d98) = value1;

    }

    FUN_141cb7780((uint64_t)(argument1 + 0x98d90),(uint64_t)(value1),(uint64_t)(auStackX_10));

    value1 = *argument2;

  }

  return;

}
}   // namespace f4m_141cb9db0

// @f4 0x141cb9ee0
namespace f4m_141cb9ee0 {
// src: PC_PDB_2019 0x141cb9ee0

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;

    __forceinline uint64_t GetValue64() const {
        return (static_cast<uint64_t>(uiExt) << 32) | uiFile;
    }
    __forceinline void SetValue64(uint64_t aVal) {
        uiFile = static_cast<uint32_t>(aVal);
        uiExt = static_cast<uint32_t>(aVal >> 32);
    }
    __forceinline FileID& operator=(const FileID& arOther) {
        SetValue64(arOther.GetValue64());
        return *this;
    }
    __forceinline bool operator==(const FileID& arOther) const {
        return GetValue64() == arOther.GetValue64();
    }
    __forceinline bool operator<(const FileID& arOther) const {
        return GetValue64() < arOther.GetValue64();
    }
    __forceinline bool operator>(const FileID& arOther) const {
        return GetValue64() > arOther.GetValue64();
    }
};

struct ID : FileID {
    uint32_t uiDir;

    __forceinline ID& operator=(const ID& arOther) {
        uiDir = arOther.uiDir;
        FileID::operator=(arOther);
        return *this;
    }
    __forceinline bool operator==(const ID& arOther) const {
        return (uiDir == arOther.uiDir) & FileID::operator==(arOther);
    }
    __forceinline bool operator<(const ID& arOther) const {
        return (uiDir < arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator<(arOther));
    }
    __forceinline bool operator>(const ID& arOther) const {
        return (uiDir > arOther.uiDir) | ((uiDir == arOther.uiDir) & FileID::operator>(arOther));
    }
};

class Stream {
public:
    virtual ~Stream();
    uint32_t pad08;
    long uiRefCount;

    __forceinline void DecRef() {
        long expected = uiRefCount;
        long oldVal;
        long newVal;
        do {
            oldVal = expected;
            newVal = oldVal - 0x1000;
            expected = _InterlockedCompareExchange(&uiRefCount, newVal, oldVal);
        } while (expected != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            delete this;
        }
    }
};

namespace Archive2 {
namespace Index {
class Pager;
struct EntryHeader {
    BSResource::ID NameID;
    uint8_t DataFileIndex;
    uint8_t ChunkCount;
    uint16_t ChunkOffsetOrType;
};
class Entry : public EntryHeader {
public:
    char Buffer[16];
    void* StringName;

    Entry(const Entry& arOther);
    ~Entry();
    Entry& operator=(const Entry& arOther);
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

} // namespace BSResource

namespace BGSCombinedCellGeometryDB {
class CDXInfoKey {
public:
    uint64_t HighBits;
    uint64_t LowBits;

    __forceinline const CDXInfoKey& GetKey() const { return *this; }
    __forceinline bool operator==(const CDXInfoKey& o) const {
        return HighBits == o.HighBits && LowBits == o.LowBits;
    }
    __forceinline bool operator<(const CDXInfoKey& o) const {
        return HighBits < o.HighBits || (HighBits == o.HighBits && LowBits < o.LowBits);
    }
    __forceinline bool operator>(const CDXInfoKey& o) const {
        return HighBits > o.HighBits || (HighBits == o.HighBits && LowBits > o.LowBits);
    }
};
namespace CDX { class Pager; }
} // namespace BGSCombinedCellGeometryDB

namespace BSTextureArray {
class PagerType;
class MasterTexture;

struct Info {
    uint32_t uiWidth;
    uint32_t uiHeight;
    uint32_t uiFormat;
    uint32_t uiUserKey;

    __forceinline uint64_t Low64() const {
        return (static_cast<uint64_t>(uiHeight) << 32) | uiWidth;
    }
    __forceinline uint64_t High64() const {
        return (static_cast<uint64_t>(uiUserKey) << 32) | uiFormat;
    }
    __forceinline bool operator==(const Info& o) const {
        return Low64() == o.Low64() && High64() == o.High64();
    }
    __forceinline bool operator<(const Info& o) const {
        return Low64() <= o.Low64() && (Low64() != o.Low64() || High64() < o.High64());
    }
    __forceinline bool operator>(const Info& o) const {
        return o < *this;
    }
};

namespace MasterTextureDB {
struct Entry {
    Info Key;
    MasterTexture* pValue;

    __forceinline const Info& GetKey() const { return Key; }
};
}

class MasterTexture {
public:
    struct IDToVirtualEntry {
        BSResource::ID ID;
        uint32_t uiVirtualIndex;

        __forceinline const BSResource::ID& GetKey() const { return ID; }
    };
};

} // namespace BSTextureArray

namespace BSGraphics {
struct TextureHeader {
    uint64_t ui64;
};
}

namespace BSTextureStreamer {
class Pager;
struct TextureDescHeader {
    BSResource::ID ID;
    uint8_t ucDataFileIndex;
    uint8_t ucChunkCount;
    uint16_t usChunkOffset;
};
struct ChunkDesc {
    uint64_t uiDataFileOffset;
    uint32_t uiSize;
    uint32_t uiUncompressedSize;
    uint16_t usMipFirst;
    uint16_t usMipLast;
    uint32_t uiPadding;
};
template <class Hdr>
struct NativeDesc : TextureDescHeader {
    Hdr Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;

    NativeDesc(const NativeDesc& arOther);
    const NativeDesc& operator=(const NativeDesc& arOther);

    __forceinline const BSResource::ID& GetKey() const { return ID; }
};
}

namespace BSStaticTriShapeDB {
namespace Index {
class Pager;
struct Entry {
    BSResource::ID NameID;
    uint32_t BaseOffset;
    BSResource::Stream* Stream;
    uint64_t VertexDesc;
    uint32_t VertexCount;
    uint32_t IndexCount;

    Entry(const Entry& arOther);
    __forceinline ~Entry() {
        if (Stream) {
            Stream->DecRef();
        }
    }
    __forceinline const BSResource::ID& GetKey() const { return NameID; }
};
}
}

namespace BSBTreeFile {

template <class Pager, class NodePolicy, uint32_t MAX_DEPTH>
class BPTree {
public:
    struct NOOPFunctor {
        template <class T>
        __forceinline void operator()(T&) {}
    };
};

template <class Key, uint32_t PAGE_SIZE>
struct PageBasics {
    static const uint32_t FooterOffset = PAGE_SIZE - sizeof(uint32_t);
    static const uint32_t MaxInteriorKeys = ((PAGE_SIZE - 12U) / (sizeof(Key) + sizeof(uint64_t))) & ~1U;
    static const uint32_t HalfInteriorKeys = MaxInteriorKeys / 2;

    struct InteriorNode {
        Key KeyA[MaxInteriorKeys];
        uint64_t uiPageIndexA[MaxInteriorKeys + 1];
    };

    static __forceinline uint32_t GetInteriorCount(const InteriorNode* apNode) {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(apNode) + FooterOffset);
    }
    static __forceinline void SetInteriorCount(InteriorNode* apNode, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(apNode) + FooterOffset) = auiCount;
    }
    static __forceinline uint32_t GetLeafCount(const void* apPage) {
        return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(apPage) + FooterOffset) & 0x7fffffffU;
    }
    static __forceinline void SetLeafCount(void* apPage, uint32_t auiCount) {
        *reinterpret_cast<uint32_t*>(static_cast<char*>(apPage) + FooterOffset) = auiCount | 0x80000000U;
    }

    static void MoveToNode(InteriorNode* __restrict apDest, uint32_t auiDestPos, InteriorNode* __restrict apSrc, uint32_t auiSourcePos, uint32_t auiCount);
    static void ShiftRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void ShiftLeft(InteriorNode* apNode, uint32_t auiStart, uint32_t auiEnd);
    static void MoveLeft(InteriorNode* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount);
    static void MoveRight(InteriorNode* apNode, uint32_t auiStart, uint32_t auiDest, uint32_t auiCount);
    static bool TryInsertAt(InteriorNode* apNode, const Key& arKey, uint64_t auiPageIndex, uint32_t auiPos);
    static uint32_t QPosForKey(const InteriorNode* apNode, const Key& arKey);
    static void InsertSplit(InteriorNode* __restrict apDest, InteriorNode* __restrict apSrc, Key& arKeySplit, uint64_t auiPageIndex, uint32_t auiPos);
};

template <class Entry, class Key, uint32_t PAGE_SIZE>
struct PGFSEDL : PageBasics<Key, PAGE_SIZE> {
    static const uint32_t MaxLeafEntries = ((PAGE_SIZE - sizeof(uint32_t)) / sizeof(Entry)) & ~1U;
    static const uint32_t HalfEntries = MaxLeafEntries / 2;

    struct LeafNode {
        Entry EntryA[MaxLeafEntries];
    };

private:
    static inline void MoveToNode(LeafNode* __restrict apDest, uint32_t auiDestPos, LeafNode* __restrict apSrc, uint32_t auiSrcPos, uint32_t auiCount) {
        if (auiCount != 0) {
            Entry* pDest = apDest->EntryA + auiDestPos;
            Entry* pSrc = apSrc->EntryA + auiSrcPos;
            size_t bytes = uint32_t(auiCount * uint32_t(sizeof(Entry)));
            memcpy_s(pDest, bytes, pSrc, bytes);
        }
    }
    static __forceinline void ShiftRight(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p + 1, bytes, p, bytes);
        }
    }
    static __forceinline void ShiftLeft(LeafNode* apNode, uint32_t auiStart, uint32_t auiEnd) {
        auiEnd -= auiStart;
        if (auiEnd != 0) {
            Entry* p = apNode->EntryA + auiStart;
            size_t bytes = uint32_t(auiEnd * uint32_t(sizeof(Entry)));
            memmove_s(p, bytes, p + 1, bytes);
        }
    }

public:
    template <class Functor>
    static void ClearEach(LeafNode* apNode, Functor& arFunctor);
    static bool TryRemoveAt(LeafNode* __restrict apNode, Entry& arPrev, uint32_t auiPos, uint32_t& aruiUnderflow);
    static bool Search(const LeafNode* apNode, const Key& arKey, uint32_t& aruiPos);
};

} // namespace BSBTreeFile

namespace BSBTreeFile {
template <>
bool PGFSEDL<BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader>, BSResource::ID, 4096>::Search(const LeafNode* apNode, const BSResource::ID& arKey, uint32_t& aruiPos) {
    uint32_t count = GetLeafCount(apNode);
    uint32_t low = 0;
    uint32_t high = count;
    while (low < high) {
        uint32_t mid = (low + high) >> 1;
        if (!(arKey > apNode->EntryA[mid].GetKey())) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    aruiPos = high;
    return high < count && apNode->EntryA[high].GetKey() == arKey;
}
}
}   // namespace f4m_141cb9ee0
