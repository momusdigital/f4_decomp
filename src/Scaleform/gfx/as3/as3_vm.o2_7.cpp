// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <cstdint>
#include <atomic>
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>
#include <type_traits>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "shared/ASStringNode.h"
#include "shared/RCntPtr.h"
#include "shared/StringView.h"
#include "shared/WeakProxy.h"
#include "shared/RefCounted.h"
#include "shared/SlotInfo.h"
#include "shared/CheckResult.h"
#include "shared/MemoryHeap.h"
#include "enums/Scaleform_GFx_AS3.h"

// @f4 0x1420cdae0  Scaleform/kernel/sf_hash.h:1295
namespace ns_Scaleform_Hash_Set_ASString_ASStringHashFunctor {
// src: PC_PDB_2019 0x1420cdae0

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

namespace GFx {

struct ASStringNode {
    char pad[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;

    void ReleaseNode();

    void AddRef() {
        RefCount++;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ASString& operator=(const ASString& src) {
        ASStringNode* pnew = src.pNode;
        pnew->AddRef();
        pNode->Release();
        pNode = pnew;
        return *this;
    }

    bool operator==(const ASString& str) const {
        return pNode == str.pNode;
    }
};

struct ASStringHashFunctor {
    UPInt operator()(const ASString& data) const {
        return data.pNode->HashFlags;
    }
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];

    void Assign(const Value& other);
};

} // namespace AS3
} // namespace GFx

template <class T, int SID>
struct AllocatorLH {};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeRef {
        const C* pFirst;
        const U* pSecond;

        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
    };

    struct NodeHashF {
        UPInt operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
        UPInt operator()(const NodeRef& data) const {
            return HashF()(*data.pFirst);
        }
    };

    struct NodeAltHashF {};

    void operator=(const NodeRef& src) {
        const C* pFirst = src.pFirst;
        const U* pSecond = src.pSecond;
        First = *pFirst;
        Second.Assign(*pSecond);
    }

    bool operator==(const NodeRef& src) const {
        return First == *src.pFirst;
    }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    SPInt NextInChain;
    T Value;

    bool IsEmpty() const {
        return NextInChain == -2;
    }

    bool IsEndOfChain() const {
        return NextInChain == -1;
    }

    UPInt GetCachedHash(UPInt maskValue) const {
        return HashF()(Value) & maskValue;
    }
};

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    Entry& E(UPInt index) {
        return pTable->Entries[index];
    }

    const Entry& E(UPInt index) const {
        return pTable->Entries[index];
    }

    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const {
        UPInt index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index)) {
            return -1;
        }
        for (;;) {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key)) {
                return (SPInt)index;
            }
            index = (UPInt)e->NextInChain;
            if ((SPInt)index == -1) {
                break;
            }
            e = &E(index);
        }
        return -1;
    }

    template <class K>
    void Set(void* pmemAddr, const K& key, UPInt hashValue) {
        SPInt index = (SPInt)-1;
        if (pTable != 0) {
            index = findIndexCore(key, hashValue & pTable->SizeMask);
        }
        if (index >= 0) {
            E((UPInt)index).Value = key;
        } else {
            add(pmemAddr, key, hashValue);
        }
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, UPInt hashValue);
};

template <class T, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<T, HashF, AltHashF, Allocator, Entry> {
public:
    template <class K>
    void Set(void* pmemAddr, const K& key, UPInt hashValue) {
        HashSetBase<T, HashF, AltHashF, Allocator, Entry>::Set(pmemAddr, key, hashValue);
    }
};

template <
    class C,
    class U,
    class HashF,
    class Allocator,
    class HashNodeT,
    class Entry,
    class Container
>
class Hash {
public:
    Container mHash;

    void Set(const C& key, const U& value);
};

typedef HashNode<GFx::ASString, GFx::AS3::Value, GFx::ASStringHashFunctor> AS3ValueHashNode;
typedef HashsetNodeEntry<AS3ValueHashNode, AS3ValueHashNode::NodeHashF> AS3ValueHashEntry;
typedef HashSet<
    AS3ValueHashNode,
    AS3ValueHashNode::NodeHashF,
    AS3ValueHashNode::NodeAltHashF,
    AllocatorLH<GFx::ASString, 324>,
    AS3ValueHashEntry
> AS3ValueHashSet;

template <>
void Hash<
    GFx::ASString,
    GFx::AS3::Value,
    GFx::ASStringHashFunctor,
    AllocatorLH<GFx::ASString, 324>,
    AS3ValueHashNode,
    AS3ValueHashEntry,
    AS3ValueHashSet
>::Set(const GFx::ASString& key, const GFx::AS3::Value& value) {
    UPInt hashValue = GFx::ASStringHashFunctor()(key);
    mHash.Set(this, AS3ValueHashNode::NodeRef(key, value), hashValue);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_Hash_Set_ASString_ASStringHashFunctor

// @f4 0x1420cdcb0  Scaleform/gfx/as3/as3_vm.h:239
namespace ns_Scaleform_GFx_AS3_MultinameHash_Set {
struct Counter;
struct RefCounted;

struct Object
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Namespace
{
    uint8_t unk00[0x20];
    uint32_t count;
};

struct Context
{
    uint8_t unk00[8];
    void* unk08;
};

struct WorkState
{
    Object* entry;
    Namespace* handle;
};

struct CallArgs
{
    WorkState* state;
    void* fourth;
};

void Scaleform_HashSetBase_Set_MultinameHash(Context* context, void* target, CallArgs* args, void* fourth);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);
void Scaleform_GFx_ASStringNode_ReleaseNode(Counter*);

void Scaleform_GFx_AS3_MultinameHash_Set(Context* context, Object** name, Namespace* ns, void* val)
{
    CallArgs args;
    WorkState state;

    state.entry = *name;
    ++state.entry->refCount;
    state.handle = ns;

    if (ns)
        ns->count = (ns->count + 1) & 0x8fbfffff;

    args.state = &state;
    args.fourth = val;
    Scaleform_HashSetBase_Set_MultinameHash(context, context->unk08, &args, val);

    ns = state.handle;
    if (ns)
    {
        if ((uintptr_t)ns & 1)
            state.handle = (Namespace*)((uintptr_t)ns - 1);
        else
        {
            uint32_t count = ns->count;
            if ((count & 0x3fffff) != 0)
            {
                ns->count = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)ns);
            }
        }
    }

    Object* entry = state.entry;
    if (--entry->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((Counter*)entry);
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Set

// @f4 0x1420cdd40  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Set_AS3_All {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

// src: PC_PDB_2019 0x1420cdd40
RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Set_AS3_All

// @f4 0x1420cddb0  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits_Set {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits_Set

// @f4 0x1420cde20  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Set_DisplayObject {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_DisplayObject

// @f4 0x1420cde90  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Function_Set {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Function_Set

// @f4 0x1420cdf00  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_Set {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_Set

// @f4 0x1420cdf70  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Set_GlobalObjectScript {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_GlobalObjectScript

// @f4 0x1420cdfe0  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Set_AS3_All_2 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl { class Object : public RefCountBaseGC<328> {}; }
				namespace fl { class Namespace : public Object {}; }
			}

			template <class T>
			class SPtr
			{
			public:
				SPtr(const SPtr& other) : pObject(other.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}
				~SPtr()
				{
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = (reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
				T* GetPtr() const { return pObject; }
				SPtr& Set(const SPtr& other);
				T* pObject;
			};

			// src: PC_PDB_2019 0x1420cdfe0
			template <>
			SPtr<Instances::fl::Namespace>& SPtr<Instances::fl::Namespace>::Set(const SPtr<Instances::fl::Namespace>& other)
			{
				if (&other != this) {
					if (other.pObject)
						other.pObject->AddRef();
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
					pObject = other.pObject;
				}
				return *this;
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_Set_AS3_All_2

// @f4 0x1420ce050  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits_Set {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits_Set

// @f4 0x1420ce0c0  Scaleform/gfx/as3/abc/as3_abc_type.h:265
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}

// @f4 0x1420ce1d0  Scaleform/gfx/as3/as3_value.cpp:2018
namespace ns_Scaleform_GFx_AS3_STPtr_Set {
struct RefCounted;

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

struct STPtr
{
    uint64_t pointer;
    STPtr* Set(STPtr* other);
};

struct PtrLow
{
    uint32_t low;
};

STPtr* STPtr::Set(STPtr* other)
{
    if (other == this)
        return this;

    uint64_t oldPointer = pointer;
    if (oldPointer != 0)
    {
        uint64_t oldValue = oldPointer & 0xfffffffffffffff9;
        if (oldValue & 1)
        {
            uint64_t low = ((PtrLow*)this)->low;
            uint64_t adjust = (low & 6) - 1;
            pointer = oldValue + adjust;
        }
        else
        {
            LocalRefCounted* object = (LocalRefCounted*)oldValue;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
            }
        }
    }

    uint64_t newPointer = other->pointer;
    if (newPointer != 0)
    {
        LocalRefCounted* object = (LocalRefCounted*)(newPointer & 0xfffffffffffffff8);
        object->refCount = (object->refCount + 1) & 0x8fbfffff;
    }

    pointer = other->pointer;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_STPtr_Set

// @f4 0x1420ce250  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:45
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SetAS3Obj {
struct DisplayObject;
struct GFxDisplayObject;

struct GFxDisplayObject
{
    uint8_t pad0[0x38];
    void* field38;
};

struct AvmDisplayObj
{
    uint8_t pad0[0x8];
    DisplayObject* pAS3CollectiblePtr;
    DisplayObject* pAS3RawPtr;
    GFxDisplayObject* pDispObj;
};

struct RefCountBaseGC_0ce250
{
    uint8_t pad0[0x20];
    int RefCount;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);
DisplayObject* Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(DisplayObject** ptr, DisplayObject* value);

// src: PC_PDB_2019 0x1420ce250
void ScaleformGFxAS3AvmDisplayObjSetAS3Obj(AvmDisplayObj* obj, DisplayObject* p)
{
    AvmDisplayObj* self = obj;
    if (obj->pDispObj->field38 != 0)
    {
        Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(&obj->pAS3CollectiblePtr, p);
        self->pAS3RawPtr = 0;
        return;
    }
    self->pAS3RawPtr = p;
    void* old = self->pAS3CollectiblePtr;
    if (old != 0)
    {
        if ((((unsigned __int64)old) & 1) != 0)
        {
            self->pAS3CollectiblePtr = (DisplayObject*)((uint8_t*)old - 1);
        }
        else
        {
            RefCountBaseGC_0ce250* ref = (RefCountBaseGC_0ce250*)old;
            if ((ref->RefCount & 0x3fffff) != 0)
            {
                ref->RefCount = ref->RefCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        self->pAS3CollectiblePtr = 0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SetAS3Obj

// @f4 0x1420ce2d0  Scaleform/gfx/as3/as3_avmdisplayobj.h:98
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SetAS3ObjCollectible {
struct AvmDisplayObj;

struct AvmDisplayObj
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

void Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(void*);

void Scaleform_GFx_AS3_AvmDisplayObj_SetAS3ObjCollectible(AvmDisplayObj* apArg1)
{
    Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(&apArg1->m8);
    apArg1->m10 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SetAS3ObjCollectible

// @f4 0x1420ce2f0  Scaleform/gfx/as3/as3_avmdisplayobj.h:93
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SetAS3ObjRaw {
struct DisplayObject;
struct RefCountBaseGC
{
    uint8_t pad0[0x20];
    int RefCount;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class AvmDisplayObj
{
public:
    uint8_t pad0[8];
    RefCountBaseGC* pAS3CollectiblePtr;
    DisplayObject* pAS3RawPtr;

    void SetAS3ObjRaw(DisplayObject* p);
};
}
}
}

// src: PC_PDB_2019 0x1420ce2f0
void Scaleform::GFx::AS3::AvmDisplayObj::SetAS3ObjRaw(DisplayObject* p)
{
    this->pAS3RawPtr = p;
    RefCountBaseGC* obj = this->pAS3CollectiblePtr;
    if (obj != 0)
    {
        if ((((unsigned __int64)obj) & 1) != 0)
        {
            this->pAS3CollectiblePtr = (RefCountBaseGC*)((uint8_t*)obj - 1);
        }
        else
        {
            if ((obj->RefCount & 0x3fffff) != 0)
            {
                obj->RefCount = obj->RefCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
        this->pAS3CollectiblePtr = 0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SetAS3ObjRaw

// @f4 0x1420ce350  Scaleform/gfx/as3/as3_movieroot.h:1080
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_SetAction_EventId {
namespace Scaleform {
class SysAllocPaged;
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;
    struct AllocInfo;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t newSize);
    virtual void Free(void* allocation);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountNTSImplCore {
public:
    virtual ~RefCountNTSImplCore();

protected:
    mutable int RefCount;
};

class RefCountNTSImpl : public RefCountNTSImplCore {
public:
    void AddRef() const { ++RefCount; }
    void Release() const;
};

class RefCountImpl;
}

extern "C" void Scaleform_RefCountImpl_Release(const Scaleform::RefCountImpl* object);

namespace Scaleform {
template <class T>
class Ptr {
    T* pObject;

public:
    void SetPtr(T* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
    }
};

template <>
class Ptr<RefCountImpl> {
    RefCountImpl* pObject;

public:
    void Clear()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
        pObject = nullptr;
    }
};

namespace GFx {
class DisplayObject : public RefCountNTSImpl {};

class EventId {
public:
    EventId& operator=(const EventId& other)
    {
        Id = other.Id;
        WcharCode = other.WcharCode;
        KeyCode = other.KeyCode;
        AsciiCode = other.AsciiCode;
        RollOverCnt = other.RollOverCnt;
        ControllerIndex = other.ControllerIndex;
        KeysState = other.KeysState;
        MouseWheelDelta = other.MouseWheelDelta;
        return *this;
    }

private:
    uint32_t Id;
    uint32_t WcharCode;
    uint32_t KeyCode;
    union {
        uint8_t AsciiCode;
        uint8_t ButtonId;
        unsigned TouchID;
    };
    uint8_t RollOverCnt;
    int8_t ControllerIndex;
    uint8_t KeysState;
    int8_t MouseWheelDelta;
};

namespace AS3 {
template <int Stat>
class RefCountBaseGC {
    uintptr_t CollectorAndGeneration;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrevious;
    mutable unsigned RefCount;
    void ReleaseInternal() const;

public:
    virtual ~RefCountBaseGC();
    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
    T* pObject;

public:
    void Clear()
    {
        if (pObject) {
            uintptr_t address = reinterpret_cast<uintptr_t>(pObject);
            if (address & 1)
                pObject = reinterpret_cast<T*>(address - 1);
            else
                pObject->Release();
            pObject = nullptr;
        }
    }
};

namespace Instances { namespace fl_display {
class DisplayObject : public RefCountBaseGC<328> {};
}}
class Value;
}}}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* value);

namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
    enum { KindMask = 0x1f, LastPrimitive = 9, WeakRefFlag = 0x200 };

    struct WeakRef {
        unsigned RefCount;
    };

    unsigned Flags;
    WeakRef* pWeakRef;
    void* ValueData;
    void* ValueDataAux;

    void ReleaseWeakRef()
    {
        WeakRef* weakRef = pWeakRef;
        if (--weakRef->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(weakRef);
        Flags &= ~(KindMask | WeakRefFlag);
        pWeakRef = nullptr;
        ValueData = nullptr;
        ValueDataAux = nullptr;
    }

public:
    unsigned GetFlags() const { return Flags; }
    static bool IsRefCounted(unsigned flags) { return static_cast<int>(flags & KindMask) > LastPrimitive; }
    static bool IsWeakRef(unsigned flags) { return (static_cast<unsigned char>(flags >> 9) & 1) != 0; }
    void ReleaseStrongRef() { Scaleform_GFx_AS3_Value_ReleaseInternal(this); }
    void SetKindUndefined() { Flags &= ~KindMask; }
    friend class MovieRoot;
};

class MovieRoot {
public:
    struct ActionEntry {
        void SetAction(GFx::DisplayObject* target, const EventId& event);

    private:
        enum ActionType { Action_None, Action_Event, Action_Function, Action_Native };

        ActionEntry* pNextEntry;
        ActionType Type;
        Ptr<GFx::DisplayObject> pTarget;
        SPtr<Instances::fl_display::DisplayObject> pInstance;
        EventId Event;
        Value Function;
        void (*NativeFunction)(const ActionEntry&);
        Ptr<RefCountImpl> pFunctionOwner;
    };
};

// src: PC_PDB_2019 0x1420ce350
void MovieRoot::ActionEntry::SetAction(GFx::DisplayObject* pcharacter, const EventId& id)
{
    Type = Action_Event;
    pTarget.SetPtr(pcharacter);
    Event = id;
    NativeFunction = nullptr;
    pInstance.Clear();
    const unsigned flags = Function.GetFlags();
    if (Value::IsRefCounted(flags)) {
        if (Value::IsWeakRef(flags))
            Function.ReleaseWeakRef();
        else
            Function.ReleaseStrongRef();
    }
    Function.SetKindUndefined();
    pFunctionOwner.Clear();
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_SetAction_EventId

// @f4 0x1420ce460  Scaleform/gfx/as3/as3_movieroot.h:1091
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_SetAction_Value {
struct ActionEntry;
struct DisplayObject;
struct Object3;

struct ActionEntry
{
    uint8_t pad0[0x8];
    int Type; // +0x8
    uint8_t padc[0x4];
    void* pCharacter; // +0x10
    Object3* pAS3Obj; // +0x18
    uint8_t pad20[0x18];
    unsigned char m38; // +0x38
    uint8_t pad39[0x1f];
    void* CFunction; // +0x58
    void* pNLoadInitCL; // +0x60
    void SetAction(DisplayObject* apArg2, void* apArg3);
};

struct DisplayObject
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_Value_Assign_AS3_All(void*, void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_RefCountNTSImpl_Release(void*, DisplayObject*, void*);

void ActionEntry::SetAction(DisplayObject* pcharacter, void* v)
{
    Type = 2;
    if (pcharacter != 0)
    {
        ++pcharacter->m8;
    }
    if (pCharacter != 0)
    {
        Scaleform_RefCountNTSImpl_Release(pCharacter, pcharacter, v);
    }
    pCharacter = pcharacter;
    Scaleform_GFx_AS3_Value_Assign_AS3_All(&m38, v);
    (&CFunction)[0] = 0;
    if (pAS3Obj != 0)
    {
        if ((((unsigned __int64)pAS3Obj) & 1) != 0)
        {
            pAS3Obj = (Object3*)((uint8_t*)pAS3Obj - 1);
        }
        else
        {
            if ((pAS3Obj->m20 & 0x3fffff) != 0)
            {
                void* value4 = pAS3Obj;
                pAS3Obj->m20 = pAS3Obj->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value4);
            }
        }
        pAS3Obj = 0;
    }
    if (pNLoadInitCL != 0)
    {
        Scaleform_RefCountImpl_Release(pNLoadInitCL);
    }
    pNLoadInitCL = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_SetAction_Value

// @f4 0x1420ce500  Scaleform/gfx/GFx_Input.h:424
namespace ns_Scaleform_GFx_MouseState_SetActiveEntity {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct WeakPtrProxy
{
    int32_t RefCount;
};

struct MouseState
{
    uint64_t unk00;
    uint64_t unk08;
    WeakPtrProxy* block;
    void SetActiveEntity(void* source);
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

WeakPtrProxy* Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(void* source);

void MouseState::SetActiveEntity(void* pch)
{
    if (pch != 0)
    {
        WeakPtrProxy* incoming = Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(pch);
        WeakPtrProxy* previous = block;
        if (previous != 0 && --previous->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, previous);
        block = incoming;
    }
    else
    {
        WeakPtrProxy* previous = block;
        if (previous != 0 && --previous->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, previous);
        block = 0;
    }
}
}   // namespace ns_Scaleform_GFx_MouseState_SetActiveEntity

// @f4 0x1420ce570  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:739
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SetAppDomain {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint8_t Scaleform_GFx_AS3_VMAppDomain_Enabled[];

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VMAppDomain;

class AvmDisplayObj
{
public:
    void SetAppDomain(VMAppDomain& appDomain);

    uint8_t unknown000[0x28];
    VMAppDomain* AppDomain;
};
}
}
}

void Scaleform::GFx::AS3::AvmDisplayObj::SetAppDomain(VMAppDomain& appDomain)
{
    if (Scaleform_GFx_AS3_VMAppDomain_Enabled[0] != 0)
    {
        AppDomain = &appDomain;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SetAppDomain

// @f4 0x1420ce580  Scaleform/gfx/as3/as3_intervaltimer.cpp:39
namespace ns_Scaleform_GFx_AS3_IntervalTimer_SetArguments {
// src: PC_PDB_2019 0x1420ce580

namespace Scaleform {

typedef uint64_t UPInt;

template<class T, int SID>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        T* pslot = Data + Size - 1;
        if (pslot)
            new (pslot) T(val);
    }
};

namespace GFx { namespace AS3 {

struct WeakProxy
{
    int32_t RefCount;
};

struct ASStringNode
{
    void* pData;
    void* pManager;
    void* pNextAlloc;
    uint32_t RefCount;      // +0x18
};

struct RefCountBaseGC
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;      // +0x20

    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kMethodInd,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };

    struct VS
    {
        union
        {
            ASStringNode* VStr;
            RefCountBaseGC* VObj;
        } _1;
        union
        {
            RefCountBaseGC* VObj;
        } _2;
    };

    uint32_t Flags;
    WeakProxy* pWeakProxy;
    VS value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return (static_cast<uint8_t>(Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), pWeakProxy(other.pWeakProxy), value(other.value)
    {
        if (other.GetKind() > kMethodInd)
        {
            if (other.IsWeakRef())
            {
                ++other.pWeakProxy->RefCount;
            }
            else
            {
                switch (other.GetKind())
                {
                case kString:
                    ++other.value._1.VStr->RefCount;
                    break;
                case kNamespace:
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    if (other.value._1.VObj)
                        other.value._1.VObj->AddRef();
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    if (other.value._2.VObj)
                        other.value._2.VObj->AddRef();
                    break;
                default:
                    break;
                }
            }
        }
    }
};

class IntervalTimer
{
public:
    void* vtable;
    uint64_t unk08;
    Value Function;                 // +0x10
    void* TimerObj;                 // +0x30
    ArrayDataBase<Value, AllocatorLH<Value, 2>, ArrayDefaultPolicy> Params;    // +0x38

    void SetArguments(unsigned int num, const Value* argArr);
};

void IntervalTimer::SetArguments(unsigned int num, const Value* argArr)
{
    for (unsigned int i = 0; i < num; ++i)
    {
        ArrayDataBase<Value, AllocatorLH<Value, 2>, ArrayDefaultPolicy>& params = Params;
        params.ResizeNoConstruct(&params, params.Size + 1);
        Value* pslot = params.Data + params.Size - 1;
        if (pslot)
            new (pslot) Value(argArr[i]);
    }
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_SetArguments

// @f4 0x1420ce690  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:787
extern void Scaleform_GFx_AS3_Impl_SparseArray_Resize(uint64_t, uint64_t);

uint8_t Scaleform_GFx_Value_ObjectInterface_SetArraySize(uint64_t self,int64_t pdata,uint32_t sz)
{
  Scaleform_GFx_AS3_Impl_SparseArray_Resize((uint64_t)(pdata + 0x40), (uint64_t)(sz));
  return 1;
}

// @f4 0x1420ce790  Scaleform/gfx/GFx_InteractiveObject.h:206
void Scaleform_GFx_DisplayObjectBase_SetBlendMode(void*);
void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(void*);

void Scaleform_GFx_InteractiveObject_SetBlendMode(void* apArg1)
{
    Scaleform_GFx_DisplayObjectBase_SetBlendMode(apArg1);
    Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(apArg1);
}

// @f4 0x1420ce7d0  Scaleform/gfx/as3/as3_value.h:744
namespace ns_Scaleform_GFx_AS3_Value_SetBool {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
namespace Scaleform { namespace GFx { namespace AS3 {
struct WeakProxy { int RefCount; };
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    enum { kKindMask = 0x1f, kWeakRefMask = 0x200 };
    union VU {
        VU() {}
        VU(bool v) : VBool(v) {}
        bool VBool;
        struct { void* _1; void* _2; } VS;
    };
    void SetBool(bool v);
    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void ReleaseWeakRef() {
        WeakProxy* p = Bonus.pWeakProxy;
        if (--p->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(p);
        Bonus.pWeakProxy = 0;
        Flags &= ~(kKindMask | kWeakRefMask);
        value.VS._1 = 0;
        value.VS._2 = 0;
    }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
private:
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // ReleaseInternal
public:
    uint32_t Flags;
    union { WeakProxy* pWeakProxy; } Bonus;
    VU value;
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420ce7d0
void Value::SetBool(bool v) {
    Release();
    SetKind(kBoolean);
    value = VU(v);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_SetBool

// @f4 0x1420ce850  Scaleform/gfx/as3/as3_value.h:751
namespace ns_Scaleform_GFx_AS3_Value_SetBoolUnsafe {
struct Value
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t value10;
    uint64_t value18;
    void SetBoolUnsafe(bool value);
};

void Value::SetBoolUnsafe(bool v)
{
    flags &= 0xffffffe1;
    flags |= 1;

    uint64_t packed[2];
    *reinterpret_cast<uint8_t*>(packed) = v;

    value10 = packed[0];
    value18 = packed[1];
}
}   // namespace ns_Scaleform_GFx_AS3_Value_SetBoolUnsafe

// @f4 0x1420ceb30  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.cpp:159
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_SetChildIndex {
struct Outer;

struct AvmDisplayObjContainer;

struct DisplayObjectBase {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8(int arg);

    uint32_t field08;
    uint32_t unk0c;
    uint32_t field10;
    uint32_t unk14;
    uint32_t field18;
    uint32_t unk1c;
    uint32_t field20;
    uint32_t unk24;
    uint32_t field28;
    uint32_t unk2c;
    uint32_t field30;
};

struct Container {
    uint8_t unk00[0xd8];
    uint8_t unkD8[0x08];
    uint32_t count;
    uint8_t unkE4[0x2a];
    uint8_t flags;
};

struct AvmDisplayObjContainer {
    uint8_t unk00[0x18];
    Container* container;
};

int64_t Scaleform_GFx_DisplayList_FindDisplayIndex_DisplayObjectBase(Container* container);
void Scaleform_GFx_DisplayList_RemoveEntryAtIndex(Container* container, Container* container2, int64_t index);
void Scaleform_GFx_DisplayList_AddEntryAtIndex(Container* container, Container* container2, uint64_t index, DisplayObjectBase* entry);
void Scaleform_RefCountNTSImpl_Release(Outer*);

bool Scaleform_GFx_AS3_AvmDisplayObjContainer_SetChildIndex(AvmDisplayObjContainer* object, DisplayObjectBase* ch, uint32_t index)
{
    Container* container = object->container;
    if (index >= container->count)
        return false;

    Container* base = (Container*)((uint8_t*)container + 0xd8);

    int64_t slot = Scaleform_GFx_DisplayList_FindDisplayIndex_DisplayObjectBase(base);
    if (slot < 0)
        return false;

    if (ch)
        ++ch->field08;

    Scaleform_GFx_DisplayList_RemoveEntryAtIndex(base, object->container, slot);
    Scaleform_GFx_DisplayList_AddEntryAtIndex(base, object->container, index, ch);

    ch->unk1a8(0);
    ch->field30 = 0;
    ch->unk2c = 0xffffffff;
    *(uint8_t*)((uint8_t*)base + 0x2a) |= 3;
    Scaleform_RefCountNTSImpl_Release((Outer*)ch);
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_SetChildIndex

// @f4 0x1420cecb0  Scaleform/gfx/as3/as3_traits.h:676
namespace ns_Scaleform_GFx_AS3_Traits_SetConstructor {
namespace Scaleform
{
    template <typename T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }
        T* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Class;
            class VM;
            class VTable;

            template <int STAT>
            class RefCountBaseGC
            {
            public:
                void Release() const
                {
                    if ((RefCount & 0x3fffff) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

                uint8_t unk00[0x20];
                mutable unsigned int RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Class : public GASRefCountBase
            {
            };

            template <typename T>
            class SPtr
            {
            public:
                SPtr& operator=(Pickable<T> v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<uintptr_t>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            class Traits : public GASRefCountBase
            {
            protected:
                void SetConstructor(Pickable<Class> pc);

            public:
                uint8_t unk24[0x88 - 0x24];
                SPtr<Class> pConstructor;
            };
        }
    }
}

// src: PC_PDB_2019 0x1420cecb0
void Scaleform::GFx::AS3::Traits::SetConstructor(Scaleform::Pickable<Scaleform::GFx::AS3::Class> pc)
{
    pConstructor = pc;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_SetConstructor

// @f4 0x1420ced70  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1497
namespace ns_Scaleform_GFx_Value_ObjectInterface_SetCxform {
struct Target
{
    uint8_t unk00[0x70];
    uint8_t flags;
    uint8_t unk71[7];
    uint32_t kind;
};

struct Source
{
    uint8_t unk00[0x28];
    Target* target;
    uint8_t unk30[0x30];
    void* worker;
};

struct DisplayObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8(uint32_t flags);
};

void Scaleform_GFx_DisplayObjectBase_SetCxform(void* worker, void* arg);

bool Scaleform_GFx_Value_ObjectInterface_SetCxform(void* unusedTag, Source* pdata, void* cx)
{
    Target* target = pdata->target;
    uint32_t kind = target->kind - 0x11;

    if (kind < 0xc)
    {
        uint8_t flagBits = target->flags >> 5;
        if (((uint8_t)~flagBits & 1) != 0)
        {
            void* worker = pdata->worker;
            Scaleform_GFx_DisplayObjectBase_SetCxform(worker, cx);

            ((DisplayObject*)worker)->unk1a8(0);
            return true;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_SetCxform

// @f4 0x1420cede0  Scaleform/gfx/as3/as3_vm.h:2360
namespace ns_Scaleform_GFx_AS3_VM_SetDefXMLNamespace {
// src: PC_PDB_2019 0x1420cede0
// Assigns the VM's default XML namespace smart pointer.

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int STAT>
            class RefCountBaseGC
            {
            public:
                void* vtable;
                uint64_t unk08;
                uint64_t unk10;
                uint64_t unk18;
                mutable uint32_t RefCount;

                void AddRef() const
                {
                    RefCount = (RefCount + 1) & 0x8fbfffffu;
                }

                void Release() const
                {
                    if ((RefCount & 0x3fffffu) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public RefCountBaseGC<328>
                    {
                    };
                }
            }

            template <typename T>
            class SPtr
            {
            public:
                T* pObject;

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();

                        if (pObject)
                        {
                            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
                            if (raw & 1)
                            {
                                pObject = reinterpret_cast<T*>(raw - 1);
                            }
                            else
                            {
                                pObject->Release();
                            }
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
            };

            class VM
            {
            public:
                uint8_t pad00[0x280];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;

                void SetDefXMLNamespace(const SPtr<Instances::fl::Namespace>& ns);
            };
        }
    }
}

void Scaleform::GFx::AS3::VM::SetDefXMLNamespace(const SPtr<Instances::fl::Namespace>& ns)
{
    DefXMLNamespace = ns;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_SetDefXMLNamespace

// @f4 0x1420ceee0  Scaleform/gfx/GFx_InteractiveObject.h:308
namespace ns_Scaleform_GFx_InteractiveObject_SetDisplayCallback {
struct InteractiveObject;

struct InteractiveObject
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
    void* md0; // +0xd0
};


void Scaleform_GFx_InteractiveObject_SetDisplayCallback(InteractiveObject* apArg1, void* callback, void* userPtr)
{
    apArg1->mc8 = callback;
    apArg1->md0 = userPtr;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_SetDisplayCallback

// @f4 0x1420cfb10  Scaleform/gfx/as3/as3_avmbutton.cpp:511
namespace ns_Scaleform_GFx_AS3_AvmButton_SetDownStateObject {
void Scaleform_GFx_AS3_AvmButton_SetStateObject(void*, int, void*);

void Scaleform_GFx_AS3_AvmButton_SetDownStateObject(void* apArg1, void* ch)
{
    Scaleform_GFx_AS3_AvmButton_SetStateObject(apArg1, 2, ch);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_SetDownStateObject

// @f4 0x1420cfb20  Scaleform/gfx/as3/as3_traits.h:611
namespace ns_Scaleform_GFx_AS3_Traits_SetDynamicType {
// src: REASONED 0x1420cfb20
//
// No name for this address survived in the symbol data. It reads as the setter of one flag
// bit in a 64-bit state word at 0x70 of an engine object: the word is cleared of bit 1 and
// the bit is set from the incoming condition, which is why it is left under the address name.

// The object whose state word this sets. Only the flag word at 0x70 is named; the words
// before it are the object's other state and are not touched here.
struct Traits
{
    unsigned __int64 m_state[14];   // 0x00
    unsigned __int64 m_flags;       // 0x70
    void SetDynamicType(bool value);
};

// Stores `value` into bit 1 of the flag word.
void Traits::SetDynamicType(bool isDynamic)
{
    m_flags = (m_flags & ~2ull) | ((unsigned __int64)(-(__int64)isDynamic) & 2u);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_SetDynamicType

// @f4 0x1420cfb40  Scaleform/gfx/gfx_player.h:567
namespace ns_Scaleform_GFx_Value_DisplayInfo_SetEdgeAAMode {
struct DisplayInfo
{
    uint8_t unknown000[0xd0];
    uint32_t field0d0;
    uint16_t field0d4;
    void SetEdgeAAMode(uint32_t value);
};

void DisplayInfo::SetEdgeAAMode(uint32_t edgeaaMode)
{
    field0d0 = edgeaaMode;
    field0d4 |= 0x4000;
}
}   // namespace ns_Scaleform_GFx_Value_DisplayInfo_SetEdgeAAMode

// @f4 0x1420cfc00  Scaleform/gfx/as3/as3_movieroot.cpp:1565
namespace ns_Scaleform_GFx_AS3_MovieRoot_SetExternalInterfaceRetVal {
struct MovieRoot;

struct MovieRoot
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void Scaleform_GFx_AS3_MovieRoot_GFxValue2ASValue(MovieRoot*, void*, void*);

void Scaleform_GFx_AS3_MovieRoot_SetExternalInterfaceRetVal(MovieRoot* apArg1, void* retVal)
{
    Scaleform_GFx_AS3_MovieRoot_GFxValue2ASValue(apArg1, retVal, &apArg1->m58);
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_SetExternalInterfaceRetVal

// @f4 0x1420cfc10  Scaleform/gfx/gfx_player.h:546
namespace ns_Scaleform_GFx_Value_DisplayInfo_SetFOV {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace Value {

class DisplayInfo
{
public:
    double X;
    double Y;
    double Rotation;
    double XScale;
    double YScale;
    double Alpha;
    double Z;
    double XRotation;
    double YRotation;
    double ZScale;
    double FOV;
    uint8_t unknown058[0x7c];
    unsigned short VarsSet;
    bool Visible;
};

} } }

void Scaleform_GFx_Value_DisplayInfo_SetFOV(Scaleform::GFx::Value::DisplayInfo* const object, double fov)
{
    object->FOV = fov;
    object->VarsSet |= 0x800;
}
}   // namespace ns_Scaleform_GFx_Value_DisplayInfo_SetFOV

// @f4 0x1420cfc30  Scaleform/gfx/as3/as3_traits.h:616
namespace ns_Scaleform_GFx_AS3_Traits_SetFinal {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

class Traits
{
public:
    void SetFinal(bool isFinal);

    uint8_t unknown000[0x70];
    int64_t Flags;
};

} } }

void Scaleform::GFx::AS3::Traits::SetFinal(bool isFinal)
{
    Flags &= ~0x40;
    Flags |= -(int64_t)(uint8_t)isFinal & 0x40;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_SetFinal

// @f4 0x1420cfc50  Scaleform/gfx/as3/as3_avmdisplayobj.h:207
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SetFirstFrameCalledFlag {
struct AvmDisplayObj
{
    uint8_t pad00[0x30];
    uint8_t flags;
    void SetFirstFrameCalledFlag(bool enable);
};

void AvmDisplayObj::SetFirstFrameCalledFlag(bool v)
{
    if (v)
        flags |= 2;
    else
        flags &= 0xfd;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SetFirstFrameCalledFlag

// @f4 0x1420cfc60  Scaleform/gfx/as3/as3_value.h:1572
// Writes a 32-bit value through the given pointer.
void Scaleform_GFx_AS3_Value_SetFlags(int* target, int value)
{
    *target = value;
}

// @f4 0x1420cfc70  Scaleform/gfx/as3/as3_slot.cpp:128
namespace ns_Scaleform_GFx_AS3_SlotInfo_SetFlagsFromInt {
struct Object;

struct Object
{
    int m0; // +0x0
};


void Scaleform_GFx_AS3_SlotInfo_SetFlagsFromInt(Object* apArg1, int a)
{
    apArg1->m0 &= -0x400;
    apArg1->m0 |= ((((((((((unsigned int)a >> 4) & 1) * 4) | (((unsigned int)a >> 3) & 1)) * 4) | (((unsigned int)a >> 2) & 1)) * 4) | (((unsigned int)a >> 1) & 1)) * 4) | (a & 1);
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_SetFlagsFromInt

// @f4 0x1420cfcc0  Scaleform/gfx/as3/as3_object.cpp:613
namespace ns_Scaleform_GFx_AS3_Multiname_SetFromQName {
namespace Scaleform {
namespace GFx {

class ASString {
public:
    void* pNode;
};

namespace AS3 {

class GASRefCountBase;

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr<T>& SetPtr(T* p);
};

namespace Abc {
    enum MultinameKind : std::uint32_t {
        MN_Invalid = 0
    };
}

class QNameObject {
public:
    std::uint8_t pad00[0x40];
    ASString LocalName;
    GASRefCountBase* Ns;
};

class Value {
public:
    unsigned long Flags;
    std::uint32_t pad04;
    void* Bonus;
    union VU {
        QNameObject* VObj;
        std::uint64_t raw[2];
    } value;

    void Assign(ASString const& v);
};

class Multiname {
private:
    Abc::MultinameKind Kind;
    std::uint32_t pad04;
    SPtr<GASRefCountBase> Obj;
    Value Name;

    void SetFromQName(Value const& nameVal);
};

// src: PC_PDB_2019 0x1420cfcc0
void Multiname::SetFromQName(Value const& nameVal) {
    QNameObject* qname = nameVal.value.VObj;
    Name.Assign(qname->LocalName);
    Obj.SetPtr(qname->Ns);
    Kind = static_cast<Abc::MultinameKind>(Kind & ~6u);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Multiname_SetFromQName

// @f4 0x1420cfd20  Scaleform/gfx/GFx_Sprite.h:63
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AvmSpriteBase_SetHitAreaNotify() {
}

// @f4 0x1420cfd30  Scaleform/gfx/as3/as3_avmbutton.cpp:525
void Scaleform_GFx_AS3_AvmButton_SetStateObject(void*, int, void*);

void Scaleform_GFx_AS3_AvmButton_SetHitStateObject(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_AvmButton_SetStateObject(apArg1, 3, apArg2);
}

// @f4 0x1420cfd40  Scaleform/gfx/GFx_TextField.h:198
namespace ns_Scaleform_GFx_TextField_SetHtml {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct TextField
{
    uint8_t unknown000[0xfc];
    uint32_t unknown0fc;
    void SetHtml(bool enable);
};

void TextField::SetHtml(bool v)
{
    if (v)
        unknown0fc |= 2;
    else
        unknown0fc &= ~2u;
}
}   // namespace ns_Scaleform_GFx_TextField_SetHtml

// @f4 0x1420cfd60  Scaleform/gfx/as3/as3_intervaltimer.h:67
namespace ns_Scaleform_GFx_AS3_IntervalTimer_SetId {
// src: PC_PDB_2019 0x1420cfd60
namespace Scaleform {
namespace GFx {
namespace AS3 {
class IntervalTimer {
public:
    virtual void SetId(int);
};
}
}
}

void Scaleform::GFx::AS3::IntervalTimer::SetId(int id)
{
    *reinterpret_cast<int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x68) = id;
}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_SetId

// @f4 0x1420cfd70  Scaleform/gfx/as3/as3_avmbitmap.h:96
namespace ns_Scaleform_GFx_AS3_AvmBitmap_SetImage {
// src: PC_PDB_2019 0x1420cfd70

namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

class ImageResource : public Resource
{
};

namespace AS3 {

class AvmBitmap
{
public:
    void SetImage(Scaleform::GFx::ImageResource* img);

private:
    // DisplayObject and AvmDisplayObj bases, then the movie-definition pointer.
    unsigned char m_object[0xc8];
    void* m_pDefImpl;
    Scaleform::GFx::ImageResource* pImage;
};

void AvmBitmap::SetImage(Scaleform::GFx::ImageResource* img)
{
    if (img)
        img->AddRef();
    if (pImage)
        pImage->Release();
    pImage = img;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_SetImage

// @f4 0x1420cfdb0  Scaleform/gfx/GFx_ImageResource.h:151
namespace ns_Scaleform_GFx_ImageResource_SetImage {
struct Image
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct ImageResource
{
    char unk00[0x18];
    Image* pImage;
    char unk20[0x28];
    Image* Delegate_pImage;
    void SetImage(Image* incoming);
};

void ImageResource::SetImage(Image* pimage)
{
    Image* oldFirst = pImage;
    if (oldFirst != 0 && oldFirst != (Image*)((char*)this + 0x20))
        oldFirst->unk10();

    if (pimage != 0)
        pimage->unk08();

    Image* oldSecond = Delegate_pImage;
    if (oldSecond != 0)
        oldSecond->unk10();

    Delegate_pImage = pimage;
    pImage = (Image*)((char*)this + 0x20);
}
}   // namespace ns_Scaleform_GFx_ImageResource_SetImage

// @f4 0x1420cfe40  Scaleform/gfx/as3/as3_traits.cpp:1437
namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits {
// src: PC_PDB_2019 0x1420cfe40 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pV, the constructors, GetPtr, operator->)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}

        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

    private:
        T* pV;
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr);
    };

    namespace GFx
    {
        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22
            // bits (a literal, the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Decrement() const { --RefCount; }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, Pick,
            // the assignment from a pickable, GetPtr, Release); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr& operator=(Pickable<T> v) { return Pick(v); }

                SPtr& Pick(Pickable<T> v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();

                        pObject = v.GetPtr();
                    }

                    return *this;
                }

                T* GetPtr() const { return pObject; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable T* pObject;
            };

            // src: PDB 1.10.155 (class, base, member Flags, IsInterface, SetIsInterface and the interface bit); the other
            // members are gaps
            class Traits : public GASRefCountBase
            {
            public:
                bool IsInterface() const { return (Flags & IsInterfaceMask) != 0; }

                void SetIsInterface(bool flag = true)
                {
                    Flags = (Flags & ~IsInterfaceMask) | (-static_cast<__int64>(flag) & IsInterfaceMask);
                }

            private:
                // the interface flag is bit 2 (a literal, the PDB lacks the enumerators)
                enum
                {
                    IsInterfaceMask = 1 << 2
                };

                unsigned char unknown028[0x48];
                __int64 Flags;
                unsigned char unknown078[0x50];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class, base)
                class Traits : public AS3::Traits
                {
                public:
                    unsigned char unknown0c8[0x8];
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, base, member ITraits, SetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);

                    SPtr<InstanceTraits::Traits> ITraits;
                };
            }

            // src: PC_PDB_2019 0x1420cfe40 (function name, parameter name)
            // written after the Scaleform GFx 4.3 source
            void ClassTraits::Traits::SetInstanceTraits(Pickable<InstanceTraits::Traits> itr)
            {
                SetIsInterface(itr->IsInterface());
                ITraits = itr;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits

// @f4 0x1420cfec0  Scaleform/render/Render_Matrix2x4.h:907
namespace ns_Scaleform_Render_Matrix2x4_float_SetInverse {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    void SetIdentity()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    // Sets this matrix to the inverse of m (a singular m inverts the translation only).
    // src: PC_PDB_2019 0x1420cfec0
    void SetInverse(const Matrix2x4& m)
    {
        T det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
        if (det == 0)
        {
            SetIdentity();
            M[0][3] = -m.M[0][3];
            M[1][3] = -m.M[1][3];
        }
        else
        {
            T invDet = 1 / det;
            M[0][0] = m.M[1][1] * invDet;
            M[1][1] = m.M[0][0] * invDet;
            M[0][1] = -(m.M[0][1] * invDet);
            M[1][0] = -(m.M[1][0] * invDet);
            M[0][3] = -(m.M[0][3] * M[0][0] + m.M[1][3] * M[0][1]);
            M[1][3] = -(m.M[0][3] * M[1][0] + m.M[1][3] * M[1][1]);
        }
    }

    T M[2][4];
};

template void Matrix2x4<float>::SetInverse(const Matrix2x4<float>& m);

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_SetInverse

// @f4 0x1420d0040  Scaleform/gfx/as3/as3_slot.cpp:1008
namespace ns_Scaleform_GFx_AS3_SlotContainerType_SetKey {
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    // src: PDB 1.10.155 (class template, the construction of movable objects in place)
    template <class ElemT>
    class ConstructorMov
    {
    };

    // src: PDB 1.10.155 (class template, the base of the allocators of the local heap)
    template <int StatTag>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (struct template, the allocator of movable objects in the local heap)
    template <class ElemT, int StatTag>
    struct AllocatorLH : AllocatorBaseLH<StatTag>, ConstructorMov<ElemT>
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ItemType;

        ElemT* Data;
        UPInt Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, base)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
    };

    // src: PDB 1.10.155 (class template, member Data, operator[])
    template <class DataT>
    class ArrayBase
    {
    public:
        typename DataT::ItemType& operator[](UPInt index) { return Data.Data[index]; }

        DataT Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ElemT, int StatTag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, StatTag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template, member pObject; the constructors, the destructor, the assignment, operator==,
    // operator-> and the conversion to the pointer)
    template <class T>
    class Ptr
    {
    public:
        Ptr(T* pobj)
        {
            if (pobj)
                pobj->AddRef();

            pObject = pobj;
        }
        Ptr(const Ptr<T>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();

            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        const Ptr<T>& operator=(T* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();

            pObject = psrc;
            return *this;
        }

        const Ptr<T>& operator=(const Ptr<T>& src)
        {
            if (src)
                src->AddRef();
            if (pObject)
                pObject->Release();

            pObject = src;
            return *this;
        }

        bool operator==(T* pother) const { return pObject == pother; }
        bool operator==(const Ptr& other) const { return pObject == other.pObject; }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

    protected:
        T* pObject;
    };

    // src: PDB 1.10.155 (struct template of the hash node: members First and Second, the nested reference and the hash functors)
    template <class KeyT, class ValT, class HashT>
    struct HashNode
    {
        KeyT First;
        ValT Second;

        struct NodeRef
        {
            const KeyT* pFirst;
            const ValT* pSecond;

            NodeRef(const KeyT& f, const ValT& s) : pFirst(&f), pSecond(&s) {}
            NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
        };

        HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
        HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }

        UPInt GetHash() const { return HashT()(First); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return HashNode<KeyT, ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry that recomputes the hash from its node)
    template <class NodeT, class HashT>
    class HashsetNodeEntry
    {
    public:
        SPInt NextInChain;
        NodeT Value;

        HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
        HashsetNodeEntry(const typename NodeT::NodeRef& keyRef, SPInt next) : NextInChain(next), Value(keyRef) {}

        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashT()(Value) & maskValue; }
        void SetCachedHash(UPInt hashValue) {}
    };

    // src: PDB 1.10.155 (class template: Add, CheckExpand, the iterators, FindAlt; findIndexAlt, findIndexCore, add, E,
    // setRawCapacity, the table header type and the member pTable)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        template <class RefT>
        void Add(void* pmemAddr, const RefT& key)
        {
            UPInt hash = HashT()(key);
            add(pmemAddr, key, hash);
        }

        void CheckExpand(void* pmemAddr)
        {
            if (pTable == 0)
            {
                setRawCapacity(pmemAddr, 8);
            }
            else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
            {
                setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
            }
        }

        struct ConstIterator
        {
            bool IsEnd() const
            {
                return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
            }

            ConstIterator(const HashSetBase* h, SPInt index) : pHash(h), Index(index) {}

        protected:
            const HashSetBase* pHash;
            SPInt Index;
        };

        friend struct ConstIterator;

        struct Iterator : public ConstIterator
        {
            ValT& operator*() const
            {
                return const_cast<HashSetBase*>(ConstIterator::pHash)->E(ConstIterator::Index).Value;
            }

            ValT* operator->() const
            {
                return &(operator*());
            }

            Iterator(const HashSetBase* h, SPInt index) : ConstIterator(h, index) {}
        };

        friend struct Iterator;

        template <class QueryT>
        Iterator FindAlt(const QueryT& key)
        {
            SPInt pos = findIndexAlt(key);
            if (pos >= 0)
                return Iterator(this, pos);

            return Iterator(0, 0);
        }

    private:
        template <class QueryT>
        SPInt findIndexAlt(const QueryT& key) const
        {
            if (pTable == 0)
                return -1;

            UPInt hash = AltHashT()(key) & pTable->SizeMask;
            return findIndexCore(key, hash);
        }

        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt pos = hashValue;
            const EntryT* entry = &E(pos);

            if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != pos))
                return -1;

            while (1)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                    return pos;

                pos = entry->NextInChain;
                if (pos == (UPInt)-1)
                    break;

                entry = &E(pos);
            }

            return -1;
        }

        template <class RefT>
        void add(void* pmemAddr, const RefT& key, UPInt hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            SPInt home = hashValue;
            EntryT* homeEntry = &(E(home));

            if (homeEntry->IsEmpty())
            {
                new (homeEntry) EntryT(key, -1);
            }
            else
            {
                SPInt vacant = home;
                do
                {
                    vacant = (vacant + 1) & pTable->SizeMask;
                } while (!E(vacant).IsEmpty());

                EntryT* vacantEntry = &E(vacant);

                if (homeEntry->GetCachedHash(pTable->SizeMask) == (UPInt)home)
                {
                    // The occupant belongs here: it moves to the vacant entry and the new node heads the chain
                    new (vacantEntry) EntryT(*homeEntry);

                    homeEntry->Value = key;
                    homeEntry->NextInChain = vacant;
                }
                else
                {
                    // The occupant belongs to another chain: the link to it is moved to the vacant entry
                    SPInt walk = homeEntry->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryT* link = &E(walk);
                        if (link->NextInChain == home)
                        {
                            new (vacantEntry) EntryT(*homeEntry);
                            link->NextInChain = vacant;
                            break;
                        }
                        walk = link->NextInChain;
                    }

                    homeEntry->Value = key;
                    homeEntry->NextInChain = -1;
                }
            }

            homeEntry->SetCachedHash(hashValue);
        }

        EntryT& E(UPInt index)
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }
        const EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

        void setRawCapacity(void* pheapAddr, UPInt newSize);

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        TableType* pTable;
    };

    // src: PDB 1.10.155 (class template, base, Add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSet : public HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>
    {
    public:
        template <class RefT>
        void Add(const RefT& ref)
        {
            HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>::Add(this, ref);
        }
    };

    // src: PDB 1.10.155 (class template, member mHash, Add, the iterator, Find)
    template <class KeyT, class ValT, class HashT, class AllocT, class NodeT, class EntryT,
              class ContainerT = HashSet<NodeT, typename NodeT::NodeHashF, typename NodeT::NodeAltHashF, AllocT, EntryT> >
    class Hash
    {
    public:
        ContainerT mHash;

        void Add(const KeyT& key, const ValT& value)
        {
            typename NodeT::NodeRef e(key, value);
            mHash.Add(e);
        }

        typedef typename ContainerT::Iterator Iterator;

        Iterator Find(const KeyT& key) { return mHash.FindAlt(key); }
    };

    // src: PDB 1.10.155 (class template, base)
    template <class KeyT, class ValT, class HashT, int StatTag, class NodeT, class EntryT>
    class HashLH : public Hash<KeyT, ValT, HashT, AllocatorLH<KeyT, StatTag>, NodeT, EntryT>
    {
    };

    // src: PDB 1.10.155 (class template, base: the hash whose entries do not cache the hash)
    template <class KeyT, class ValT, class HashT, int StatTag>
    class HashUncachedLH
        : public HashLH<KeyT, ValT, HashT, StatTag, HashNode<KeyT, ValT, HashT>,
              HashsetNodeEntry<HashNode<KeyT, ValT, HashT>, typename HashNode<KeyT, ValT, HashT>::NodeHashF> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (struct, members RefCount and HashFlags, AddRef, Release, ReleaseNode); the members before and
        // after them are gaps
        struct ASStringNode
        {
            void AddRef() { RefCount++; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            unsigned char unknown000[0x18];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned char unknown020[8];
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base)
        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (class, the call operator taking a node, which is the node's cached hash code)
            class ASStringNodeHashFunc
            {
            public:
                UPInt operator()(const ASStringNode* data) const { return (UPInt)data->HashFlags; }
            };

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            class VMAbcFile;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            private:
                mutable T* pObject;
            };


            // src: PDB 1.10.155 (class, member Index, the constructor, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, the copy constructor, the destructor)
            class SlotInfo
            {
            public:
                SlotInfo(const SlotInfo& other);
                ~SlotInfo();

            private:
                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                mutable SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members Size, VArray and KVHashSet, the nested Pair, SetType, SetKey)
            class SlotContainerType
            {
            public:
                struct Pair
                {
                    Ptr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                typedef HashUncachedLH<ASStringNode*, __int64, ASStringNodeHashFunc, 333> SetType;

                void SetKey(AbsoluteIndex ind, const ASString& k);

            private:
                typedef ArrayLH<Pair, 332, ArrayDefaultPolicy> VArrayType;

                UPInt Size;
                VArrayType VArray;
                SetType KVHashSet;
            };

            // src: PC_PDB_2019 0x1420d0040 (function name, parameter names, local name)
            // written after the Scaleform GFx 4.3 source
            void SlotContainerType::SetKey(AbsoluteIndex ind, const ASString& k)
            {
                const UPInt slot = ind.Get(); // Q14: kept for the bytes; ind.Get() or a widening cast at every use changes them

                if (VArray[slot].Key == k.GetNode())
                    return;

                ASStringNode* node = k.GetNode();
                VArray[slot].Key = node;
                SetType::Iterator found = KVHashSet.Find(node);

                if (found.IsEnd())
                {
                    KVHashSet.Add(node, slot);
                    VArray[slot].Prev = -1;
                }
                else
                {
                    VArray[slot].Prev = (*found).Second;
                    found->Second = slot;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SlotContainerType_SetKey

// @f4 0x1420d05b0  Scaleform/render/Render_Image.h:1478
namespace ns_Scaleform_Render_ImageDelegate_SetMatrix {
struct ImageDelegate;
struct Image;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
};


void Scaleform_Render_ImageDelegate_SetMatrix(ImageDelegate* apArg1)
{
    apArg1->pImage->vf13();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_SetMatrix

// @f4 0x1420d05c0  Scaleform/render/Render_Image.h:1481
namespace ns_Scaleform_Render_ImageDelegate_SetMatrixInverse {
struct Image {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
};

struct ImageDelegate {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTexture;
    uint64_t pUpdateSync;
    uint64_t pInverseMatrix;
    Image* pImage;
};

void Scaleform_Render_ImageDelegate_SetMatrixInverse(ImageDelegate* holder)
{
    holder->pImage->unk78();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_SetMatrixInverse

// @f4 0x1420d05d0  Scaleform/gfx/as3/as3_traits.h:643
namespace ns_Scaleform_GFx_AS3_Traits_SetMemSize {
// src: PC_PDB_2019 0x1420d05d0
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits {
protected:
    void SetMemSize(unsigned int);
};
}
}
}

void Scaleform::GFx::AS3::Traits::SetMemSize(unsigned int size)
{
    *reinterpret_cast<unsigned int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x68) = size;
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_SetMemSize

// @f4 0x1420d0b00  Scaleform/gfx/as3/as3_movieroot.h:874
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_AS3_MovieRoot_SetMemoryParams() {
}

// @f4 0x1420d0bc0  Scaleform/render/Render_TreeShape.h:86
namespace ns_Scaleform_Render_TreeShape_SetMorphRatio {
namespace Scaleform { namespace Render
{
    namespace ContextImpl
    {
        class EntryData
        {
        };

        class Entry
        {
        public:
            template<class D>
            D* GetWritableData(unsigned changeBits)
            {
                return static_cast<D*>(getWritableData(changeBits));
            }

        protected:
            EntryData* getWritableData(unsigned changeBits);
        };
    }

    enum ChangeBits
    {
        Change_MorphRatio = 0x10
    };

    class TreeNode : public ContextImpl::Entry
    {
    };

    class TreeShape : public TreeNode
    {
    public:
        class NodeData : public ContextImpl::EntryData
        {
        public:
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
                uint64_t unk58;
                uint64_t unk60;
                uint64_t unk68;
                uint64_t unk70;
                uint64_t unk78;
                uint64_t unk80;
                uint64_t unk88;
                uint64_t unk90;
                float    MorphRatio;
        };

        void SetMorphRatio(float ratio);
    };

    // src: PC_PDB_2019 0x1420d0bc0
    void TreeShape::SetMorphRatio(float ratio)
    {
        NodeData* data = GetWritableData<NodeData>(Change_MorphRatio);
        data->MorphRatio = ratio;
    }
} }
}   // namespace ns_Scaleform_Render_TreeShape_SetMorphRatio

// @f4 0x1420d0bf0  Scaleform/gfx/as3/as3_movieroot.cpp:4345
namespace ns_Scaleform_GFx_AS3_MovieRoot_SetMouseCursorType {
// src: PC_PDB_2019 0x1420d0bf0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (member)
        struct ASStringNode
        {
            const char* pData;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, operator==)
        class ASString : public ASConstString
        {
        public:
            bool operator==(const char* str) const { return SFstrcmp(pNode->pData, str) == 0; }
        };

        // src: PDB 1.10.155 (enum values)
        class MouseCursorEvent
        {
        public:
            enum CursorShapeType
            {
                ARROW = 0,
                HAND = 1,
                IBEAM = 2,
                BUTTON = 3
            };
        };

        // src: PDB 1.10.155 (members, PresetCursorType)
        class MouseState
        {
        public:
            void PresetCursorType(unsigned int type) { CursorType = mPresetCursorType = type; }

            uint8_t unknown000[0x40];
            unsigned int mPresetCursorType;
            unsigned int CursorType;
            uint8_t unknown048[0x8];
        };

        // src: PDB 1.10.155 (member, GetMouseState)
        class MovieImpl
        {
        public:
            MouseState* GetMouseState(unsigned int mouseIndex)
            {
                if (mouseIndex >= 1)
                {
                    return 0;
                }
                return &mMouseState[mouseIndex];
            }

            uint8_t unknown000[0x21d0];
            MouseState mMouseState[1];
        };

        // src: PDB 1.10.155 (slots, member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void ChangeMouseCursorType(unsigned int mouseIdx, unsigned int newCursorType) = 0;

            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown008[0x8];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base, ChangeMouseCursorType)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                virtual void ChangeMouseCursorType(unsigned int mouseIdx, unsigned int newCursorType);

                void SetMouseCursorType(const ASString& cursor, unsigned long mouseIndex);
            };

            void MovieRoot::SetMouseCursorType(const ASString& cursor, unsigned long mouseIndex)
            {
                unsigned int shape = ~0u;
                if (cursor == "arrow")
                {
                    shape = MouseCursorEvent::ARROW;
                }
                else if (cursor == "button")
                {
                    shape = MouseCursorEvent::BUTTON;
                }
                else if (cursor == "hand")
                {
                    shape = MouseCursorEvent::HAND;
                }
                else if (cursor == "ibeam")
                {
                    shape = MouseCursorEvent::IBEAM;
                }

                MouseState* state = GetMovieImpl()->GetMouseState(mouseIndex);
                ChangeMouseCursorType(mouseIndex, shape);
                state->PresetCursorType(shape);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_SetMouseCursorType

// @f4 0x1420d0d40  Scaleform/gfx/gfx_asmovierootbase.h:62
namespace ns_Scaleform_GFx_ASMovieRootBase_SetMovie {
struct ASMovieRootBase
{
    char pad[16];
    __int64 pMovieImpl;
    void Scaleform_GFx_ASMovieRootBase_SetMovie(__int64 v);
};

void ASMovieRootBase::Scaleform_GFx_ASMovieRootBase_SetMovie(__int64 pmovie)
{
    pMovieImpl = pmovie;
}
}   // namespace ns_Scaleform_GFx_ASMovieRootBase_SetMovie

// @f4 0x1420d0d50  Scaleform/gfx/GFx_DisplayObject.h:636
namespace ns_Scaleform_GFx_DisplayObjectBase_SetMovieClipFlag {
struct DisplayObjectBase
{
    uint8_t unk00[0x6a];
    uint16_t flags;
    void SetMovieClipFlag();
};

void DisplayObjectBase::SetMovieClipFlag()
{
    flags |= 0x800;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetMovieClipFlag

// @f4 0x1420d0d60  Scaleform/gfx/as3/as3_avmsprite.h:222
namespace ns_Scaleform_GFx_AS3_AvmSprite_SetNeedExecuteFrameFlag {
struct AvmSprite
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint8_t flags;
    void SetNeedExecuteFrameFlag(bool enable);
};

bool Scaleform_GFx_InteractiveObject_IsInPlayList(void* object);
void Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(void* object);

void AvmSprite::SetNeedExecuteFrameFlag(bool v)
{
    if (v)
    {
        flags |= 2;
        if (Scaleform_GFx_InteractiveObject_IsInPlayList(unk18))
            Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(unk18);
    }
    else
    {
        flags &= ~2;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_SetNeedExecuteFrameFlag

// @f4 0x1420d0df0  Scaleform/gfx/as3/as3_value.h:731
namespace ns_Scaleform_GFx_AS3_Value_SetNull {
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct WeakProxy
{
    int refCount;
};

class Value
{
public:
    // src: PC_PDB_2019 0x1420d0df0
    void SetNull();

private:
    unsigned int Flags;
    union Extra
    {
        WeakProxy* pWeakProxy;
    } Bonus;
    union VU
    {
        struct
        {
            unsigned __int64 pStr;
            unsigned __int64 obj;
        } parts;
    } value;
};

void Value::SetNull()
{
    struct __declspec(align(16)) Scratch
    {
        unsigned __int64 first;
        unsigned __int64 second;
    } scratch;
    unsigned __int64* scratchPtr = &scratch.second;

    unsigned int flags = Flags;
    if ((int)(flags & 0x1F) > 9)
    {
        if (((unsigned char)(flags >> 9) & 1) != 0)
        {
            WeakProxy* proxy = Bonus.pWeakProxy;
            if (--proxy->refCount == 0)
            {
                void* heap = (void*)Scaleform_Memory_pGlobalHeap;
                void** vtable = *(void***)heap;
                ((void (*)(void*, void*))vtable[0x60 / 8])(heap, proxy);
            }
            Flags &= 0xFFFFFDE0;
            Bonus.pWeakProxy = nullptr;
            value.parts.pStr = 0;
            value.parts.obj = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    unsigned __int64 savedObject = *scratchPtr;
    Flags &= 0xFFFFFFEC;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    Flags |= 0xC;
    value.parts.pStr = 0;
    value.parts.obj = savedObject;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_SetNull

// @f4 0x1420d0e70  Scaleform/gfx/as3/as3_value.h:738
namespace ns_Scaleform_GFx_AS3_Value_SetNullUnsafe {
union ValueData
{
    uint64_t q[2];
    struct { uint64_t a; uint64_t b; } parts;
};

struct Value
{
    uint32_t flags;
    char pad[0xc];
    ValueData data;
    void SetNullUnsafe();
};

void Value::SetNullUnsafe()
{
    flags = (flags & 0xffffffecu) | 0xcu;
    ValueData temp;
    temp.parts.a = 0;
    data = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_SetNullUnsafe

// @f4 0x1420d0e90  Scaleform/gfx/as3/as3_value.h:798
namespace ns_Scaleform_GFx_AS3_Value_SetNumber {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx { namespace AS3 {

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    enum { kKindMask = 0x1f, kNumber = 4, kNamespace = 9 };
    union VU
    {
        double NValue;
        void* VObj[2];
    };
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();
    void SetNumber(double v);

    unsigned long Flags;
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw()
    {
        WeakProxy* proxy = (WeakProxy*)Bonus;
        if (--proxy->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(proxy);
    }
    void Release()
    {
        if (IsWeakRef())
        {
            ReleaseWeakRef();
            Bonus = 0;
            Flags &= ~0x21f;
            value.VObj[0] = 0;
            value.VObj[1] = 0;
        }
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
public:
    enum KindType { kKNum = 4, kKNs = 9 };
    KindType GetKind() const { return KindType(Flags & kKindMask); }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Clean()
    {
        if (GetKind() > kNamespace)
            Release();
    }
};

// src: PC_PDB_2019 0x1420d0e90
void Value::SetNumber(double v)
{
    Clean();
    Flags = (Flags & ~kKindMask) | kNumber;
    VU t;
    t.NValue = v;
    value = t;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_SetNumber

// @f4 0x1420d0f10  Scaleform/gfx/as3/as3_value.h:805
namespace ns_Scaleform_GFx_AS3_Value_SetNumberUnsafe {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;     // +0x00
    unsigned __int64 Bonus;  // +0x08

    union VU {
        VU(int v) : m_int(v) {}
        VU(unsigned v) : m_uint(v) {}
        VU(double v) : m_num(v) {}

        int m_int;
        unsigned int m_uint;
        double m_num;
        void* pV;
        unsigned char m_bytes[16];
    } value;   // +0x10

    void SetNumberUnsafe(double v);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420d0f10
void Scaleform::GFx::AS3::Value::SetNumberUnsafe(double v)
{
    Flags = (Flags & ~0x1Bu) | 4u;
    value = v;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_SetNumberUnsafe

// @f4 0x1420d0f30  Scaleform/gfx/as3/as3_avmstage.cpp:403
namespace ns_Scaleform_GFx_AS3_Stage_SetOrientation {
struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Stage
{
    uint8_t unk000[0x120];
    ASStringNode* CurrentStageOrientation;
    void SetOrientation(ASStringNode** source);
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);

void Stage::SetOrientation(ASStringNode** newOrient)
{
    ASStringNode* incoming = *newOrient;
    ++incoming->refCount;

    ASStringNode* previous = CurrentStageOrientation;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);

    CurrentStageOrientation = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_SetOrientation

// @f4 0x1420d0f70  Scaleform/gfx/as3/as3_avmbutton.cpp:497
void Scaleform_GFx_AS3_AvmButton_SetStateObject(void*, int, void*);

void Scaleform_GFx_AS3_AvmButton_SetOverStateObject(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_AvmButton_SetStateObject(apArg1, 1, apArg2);
}

// @f4 0x1420d0f80  Scaleform/gfx/as3/as3_gc.cpp:62
namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_SetParams {
struct ASRefCountCollector
{
    uint8_t unk00[0xac];
    uint32_t unkAC;
    uint8_t unkB0[0x18];
    uint32_t unkC8;
    uint32_t unkCC;
    uint8_t unkD0[4];
    uint32_t unkD4;
    uint32_t unkD8;
    uint32_t unkDC;
    void SetParams(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e);
};

void ASRefCountCollector::SetParams(unsigned int frameBetweenCollections, unsigned int maxRootCount, unsigned int runsToUpgradeGen, unsigned int runsToCollectYoung, unsigned int runsToCollectOld)
{
    unkCC = (frameBetweenCollections != -1) ? frameBetweenCollections : 0;

    if (maxRootCount != -1)
    {
        unkAC = maxRootCount;
        unkC8 = maxRootCount;
    }
    else
    {
        unkAC = 1000;
        unkC8 = 1000;
    }

    unkD4 = (runsToUpgradeGen != -1) ? runsToUpgradeGen : 5;
    unkD8 = (runsToCollectYoung != -1) ? runsToCollectYoung : 5;
    unkDC = (runsToCollectOld != -1) ? runsToCollectOld : 10;
}
}   // namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_SetParams

// @f4 0x1420d1000  Scaleform/gfx/GFx_DisplayObject.h:270
namespace ns_Scaleform_GFx_DisplayObjectBase_SetParent {
struct DisplayObjectBase
{
    char pad[56];
    __int64 f;
    void Scaleform_GFx_DisplayObjectBase_SetParent(__int64 v);
};

void DisplayObjectBase::Scaleform_GFx_DisplayObjectBase_SetParent(__int64 parent)
{
    f = parent;
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetParent

// @f4 0x1420d1010  Scaleform/gfx/as3/obj/as3_obj_classclass.h:95
namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_SetParentTraits {
struct ClassClass;

struct ClassClass
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
    void SetParentTraits();
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(void*);

void ClassClass::SetParentTraits()
{
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(&m90);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_SetParentTraits

// @f4 0x1420d1020  Scaleform/gfx/as3/as3_traits.h:717
namespace ns_Scaleform_GFx_AS3_Traits_SetParentTraits {
struct Traits;

struct Traits
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
    void SetParentTraits();
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(void*);

void Traits::SetParentTraits()
{
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(&m90);
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_SetParentTraits

// @f4 0x1420d1030  Scaleform/gfx/GFx_InteractiveObject.h:272
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_InteractiveObject_SetPause() {
}

// @f4 0x1420d1040  Scaleform/gfx/GFx_InteractiveObject.h:397
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_InteractiveObject_SetPlayState() {
}

// @f4 0x1420d1050  Scaleform/render/render_types2d.h:210
namespace ns_Scaleform_Render_Point_float_SetPoint_AS3_All {
struct Object
{
    uint32_t id;
    float value;
};

void Scaleform_Render_Point_float_SetPoint_AS3_All(Object* dest, const Object* pt)
{
    uint32_t id = pt->id;
    __m128 value = _mm_load_ss(&pt->value);
    *&dest->id = id;
    _mm_store_ss(&dest->value, value);
}
}   // namespace ns_Scaleform_Render_Point_float_SetPoint_AS3_All

// @f4 0x1420d1060  Scaleform/render/render_types2d.h:208
// Stores the value into both floats of the pair held by the object.
void Scaleform_Render_Point_float_SetPoint_AS3_All_2(float* values, float v)
{
    values[0] = values[1] = v;
}

// @f4 0x1420d1070  Scaleform/render/render_types2d.h:209
struct Vec2
{
    float x;
    float y;
};

void Scaleform_Render_Point_float_SetPoint_AS3_All_3(Vec2* out, float x, float y)
{
    out->x = x;
    out->y = y;
}

// @f4 0x1420d1080  Scaleform/gfx/gfx_player.h:548
namespace ns_Scaleform_GFx_Value_DisplayInfo_SetProjectionMatrix3D {
struct DisplayInfo;
struct Object2;

struct DisplayInfo
{
    uint8_t pad0[0x90];
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    int ma0; // +0xa0
    int ma4; // +0xa4
    int ma8; // +0xa8
    int mac; // +0xac
    int mb0; // +0xb0
    int mb4; // +0xb4
    int mb8; // +0xb8
    int mbc; // +0xbc
    int mc0; // +0xc0
    int mc4; // +0xc4
    int mc8; // +0xc8
    int mcc; // +0xcc
    uint8_t padd0[0x4];
    unsigned short VarsSet; // +0xd4
    void SetProjectionMatrix3D(Object2* apArg2);
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
};


void DisplayInfo::SetProjectionMatrix3D(Object2* pmat)
{
    if (pmat != 0)
    {
        VarsSet |= 0x1000;
        m90 = pmat->m0;
        m94 = pmat->m4;
        m98 = pmat->m8;
        m9c = pmat->mc;
        ma0 = pmat->m10;
        ma4 = pmat->m14;
        ma8 = pmat->m18;
        mac = pmat->m1c;
        mb0 = pmat->m20;
        mb4 = pmat->m24;
        mb8 = pmat->m28;
        mbc = pmat->m2c;
        mc0 = pmat->m30;
        mc4 = pmat->m34;
        mc8 = pmat->m38;
        mcc = pmat->m3c;
        return;
    }
    VarsSet &= 0xefff;
}
}   // namespace ns_Scaleform_GFx_Value_DisplayInfo_SetProjectionMatrix3D

// @f4 0x1420d14f0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x1420d1570  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Traits_SetPtr

// @f4 0x1420d15f0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_ClassTraits_Traits_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x1420d1670  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_ASStringNode_SetPtr {

struct ASStringNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

ASStringNode** Scaleform_GFx_AS3_SPtr_Scaleform_GFx_ASStringNode_SetPtr(ASStringNode** slot, ASStringNode* p)
{
    if (p != *slot)
    {
        if (p != 0)
            ++p->refCount;

        ASStringNode* previous = *slot;
        if (previous != 0)
        {
            if (((uintptr_t)previous & 1) != 0)
            {
                *slot = (ASStringNode*)((uintptr_t)previous - 1);
            }
            else if (--previous->refCount == 0)
            {
                Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)previous);
            }
        }
        *slot = p;
    }
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_ASStringNode_SetPtr

// @f4 0x1420d16d0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array_SetPtr

// @f4 0x1420d1750  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_BitmapData(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x1420d17d0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr

// @f4 0x1420d1850  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_SetPtr {
// src: PC_PDB_2019 0x1420d1850
namespace Scaleform {

class RefCountNTSImpl
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const;
    void* vtbl;
    mutable int RefCount;
};

namespace GFx {

class DisplayObject : public RefCountNTSImpl
{
};

namespace AS3 {

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            if (pObject)
            {
                if ((unsigned __int64)pObject & 1)
                    pObject = (T*)((unsigned __int64)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = p;
        }
        return *this;
    }
    T* pObject;
};

template SPtr<DisplayObject>& SPtr<DisplayObject>::SetPtr(DisplayObject*);

} } }
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_DisplayObject_SetPtr

// @f4 0x1420d18b0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x1420d1930  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr

// @f4 0x1420d19b0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Loader(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x1420d1a30  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2 {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2

// @f4 0x1420d1ab0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Object_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x1420d1b30  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr

// @f4 0x1420d1bb0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_utils_Timer_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x1420d1c30  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_URLLoader {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_URLLoader(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_URLLoader

// @f4 0x1420d1cb0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_URLRequest(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x1420d1d30  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAbcFile_SetPtr

// @f4 0x1420d1eb0  Scaleform/gfx/as3/as3_object.cpp:587
extern void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(uint64_t);

void Scaleform_GFx_AS3_Multiname_SetRTNamespace(uint32_t *self)
{
  Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr((uint64_t)(self + 2));
  *self = *self & 0xfffffffc;
  return;
}

// @f4 0x1420d1ed0  Scaleform/gfx/GFx_DisplayObject.h:298
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayObjectBase_SetRatio() {
}

// @f4 0x1420d1ee0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:908
namespace ns_Scaleform_GFx_AS3_ShapeObject_SetRatio {
struct HeapRegion;

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapSlotOwner {
    uint8_t unk00[0x08];
    uint16_t type;
};

struct ShapeObject {
    uint8_t unk00[0x48];
    void* pRenNode;
};

struct Target {
    uint8_t unk00[0x98];
    float value;
};

void* Scaleform_GFx_DisplayObjectBase_GetRenderNode(ShapeObject* object);
void* Scaleform_Render_ContextImpl_Entry_getWritableData(void* owner, int size);

void Scaleform_GFx_AS3_ShapeObject_SetRatio(ShapeObject* object, float f)
{
    void* block = Scaleform_GFx_DisplayObjectBase_GetRenderNode(object);
    if (block != 0)
    {
        uintptr_t address = (uintptr_t)block;
        HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
        int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
        int64_t index = offset / 56;
        HeapPageLookup* lookup = *(HeapPageLookup**)((uint8_t*)region + 0x20);
        HeapSlotOwner* owner = (HeapSlotOwner*)lookup->slots[(uint32_t)index];
        if (owner->type == 3)
        {
            Target* target = (Target*)Scaleform_Render_ContextImpl_Entry_getWritableData(object->pRenNode, 0x10);
            target->value = f;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_SetRatio

// @f4 0x1420d20d0  Scaleform/gfx/as3/as3_tracer.h:406
namespace ns_Scaleform_GFx_AS3_TR_State_SetRegister {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class AbsoluteIndex {
public:
    unsigned int Index;
    unsigned int pad04;
};

class Value {
public:
    unsigned long Flags;
    unsigned char pad08[8];
    unsigned long long value[2];
};

}
}
}

extern "C" void Scaleform_GFx_AS3_Value_Assign_AS3_All(Scaleform::GFx::AS3::Value* self, const Scaleform::GFx::AS3::Value& other);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace TR {

class State {
public:
    unsigned char pad00[0x18];
    Scaleform::GFx::AS3::Value* Registers;
    unsigned char pad20[0x58];
    unsigned char* RegistersAlive;

    void SetRegister(Scaleform::GFx::AS3::AbsoluteIndex index, const Scaleform::GFx::AS3::Value& v);
};

}
}
}
}

// src: PC_PDB_2019 0x1420d20d0
void Scaleform::GFx::AS3::TR::State::SetRegister(Scaleform::GFx::AS3::AbsoluteIndex index, const Scaleform::GFx::AS3::Value& v)
{
    Scaleform_GFx_AS3_Value_Assign_AS3_All(&Registers[index.Index], v);
    unsigned int slot = index.Index;
    unsigned int bit = slot & 7;
    unsigned char* bits = RegistersAlive + (slot >> 3);
    *bits |= static_cast<unsigned char>(1u << bit);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_SetRegister

// @f4 0x1420d2120  Scaleform/gfx/as3/as3_vm.h:1941
namespace ns_Scaleform_GFx_AS3_VM_SetRegister {
struct Tag {};

struct VM;

struct VM
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
    void SetRegister(int apArg2, void* apArg3, Tag);
};

void Scaleform_GFx_AS3_Value_Assign_AS3_All(void*, void*, void*);

void VM::SetRegister(int ind, void* value, Tag)
{
    Scaleform_GFx_AS3_Value_Assign_AS3_All((uint8_t*)m68 + (((unsigned __int64)(unsigned int)ind) << 5), value, value);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_SetRegister

// @f4 0x1420d2140  Scaleform/gfx/as3/as3_vm.h:1946
namespace ns_Scaleform_GFx_AS3_VM_SetRegisterPick {
struct Tag {};

struct VM;

struct VM
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
    void SetRegisterPick(int apArg2, void* apArg3, Tag);
};

void Scaleform_GFx_AS3_Value_Pick_AS3_All(void*, void*, void*);

void VM::SetRegisterPick(int ind, void* value, Tag)
{
    Scaleform_GFx_AS3_Value_Pick_AS3_All((uint8_t*)m68 + (((unsigned __int64)(unsigned int)ind) << 5), value, value);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_SetRegisterPick

// @f4 0x1420d2160  Scaleform/gfx/as3/as3_avmbitmap.cpp:380
namespace ns_Scaleform_GFx_AS3_AvmBitmap_SetResourceMovieDef {
struct AvmBitmap;

struct AvmBitmap
{
    uint8_t pad0[0xc8];
    void* pDefImpl; // +0xc8
    void SetResourceMovieDef(void* apArg2);
};

void Scaleform_GFx_Resource_AddRef(void*, void*);
void Scaleform_GFx_Resource_Release(void*);

void AvmBitmap::SetResourceMovieDef(void* md)
{
    if (md != 0)
    {
        Scaleform_GFx_Resource_AddRef(md, md);
    }
    if (pDefImpl != 0)
    {
        Scaleform_GFx_Resource_Release(pDefImpl);
    }
    pDefImpl = md;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_SetResourceMovieDef

// @f4 0x1420d21a0  Scaleform/gfx/as3/as3_avmstage.h:92
namespace ns_Scaleform_GFx_AS3_Stage_SetRoot {

struct Stage
{
    char unk00[0x110];
    RefCounted* pRoot;
    void SetRoot(RefCounted* item);
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* item);

void Stage::SetRoot(RefCounted* proot)
{
    if (proot != 0)
        ++proot->refCount;

    RefCounted* old = pRoot;
    if (old != 0)
        Scaleform_RefCountNTSImpl_Release(old);

    pRoot = proot;
}
}   // namespace ns_Scaleform_GFx_AS3_Stage_SetRoot

// @f4 0x1420d21f0  Scaleform/gfx/as3/as3_value.h:757
namespace ns_Scaleform_GFx_AS3_Value_SetSInt32 {
namespace Scaleform
{
	typedef unsigned long UInt32;
	typedef long SInt32;

	class MemoryHeap
	{
	public:
		virtual ~MemoryHeap();
		virtual void v08();
		virtual void v10();
		virtual void v18();
		virtual void v20();
		virtual void v28();
		virtual void v30();
		virtual void v38();
		virtual void v40();
		virtual void v48();
		virtual void v50();
		virtual void v58();
		virtual void Free(void* p);
	};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Value;
			void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v); // Value::ReleaseInternal

			struct WeakProxy
			{
				int RefCount;
				void Release()
				{
					if (--RefCount == 0)
						Scaleform_Memory_pGlobalHeap->Free(this);
				}
			};

			class Value
			{
			public:
				enum KindType
				{
					kUndefined = 0,
					kBoolean = 1,
					kInt = 2,
					kNamespace = 9,
					kKindMask = 0x1f
				};
				enum { kWeakRef = 0x200 };

				union VU
				{
					struct
					{
						union { SInt32 VInt; void* VP; } _1;
						union { void* VP; } _2;
					} VS;
					VU() {}
					VU(SInt32 v) { VS._1.VInt = v; }
				};

				KindType GetKind() const { return (KindType)(Flags & kKindMask); }
				bool IsRefCounted() const { return GetKind() > kNamespace; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
				void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

				void Release()
				{
					if (IsRefCounted())
					{
						if (IsWeakRef())
							ReleaseWeakRef();
						else
							Scaleform_GFx_AS3_Value_ReleaseInternal(this);
					}
				}

				void ReleaseWeakRef()
				{
					Bonus.pWeakProxy->Release();
					Bonus.pWeakProxy = 0;
					Flags &= ~(kKindMask | kWeakRef);
					value.VS._1.VP = 0;
					value.VS._2.VP = 0;
				}

				void SetSInt32(SInt32 v);

				UInt32 Flags;
				union { WeakProxy* pWeakProxy; } Bonus;
				VU value;
			};

			// src: PC_PDB_2019 0x1420d21f0
			void Value::SetSInt32(SInt32 v)
			{
				Release();
				SetKind(kInt);
				value = VU(v);
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_SetSInt32

// @f4 0x1420d2270  Scaleform/gfx/as3/as3_value.h:764
namespace ns_Scaleform_GFx_AS3_Value_SetSInt32Unsafe {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;     // +0x00
    unsigned __int64 Bonus;  // +0x08

    union VU {
        VU(int v) : m_int(v) {}
        VU(unsigned v) : m_uint(v) {}
        VU(double v) : m_num(v) {}

        int m_int;
        unsigned int m_uint;
        double m_num;
        void* pV;
        unsigned char m_bytes[16];
    } value;   // +0x10

    void SetSInt32Unsafe(int v);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420d2270
void Scaleform::GFx::AS3::Value::SetSInt32Unsafe(int v)
{
    Flags = (Flags & ~0x1Du) | 2u;
    value = v;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_SetSInt32Unsafe

// @f4 0x1420d22c0  Scaleform/render/Render_TreeShape.h:75
namespace ns_Scaleform_Render_TreeShape_SetShape {
typedef void (*Callback1V)(uint64_t);
extern void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(uint64_t);
extern uint64_t Scaleform_Render_ContextImpl_Entry_getWritableData(uint64_t, uint64_t);

void Scaleform_Render_TreeShape_SetShape(int64_t self,int64_t pshape)
{
  int64_t value1;
  int64_t writableData;

  writableData = Scaleform_Render_ContextImpl_Entry_getWritableData((uint64_t)(self), (uint64_t)(0x400));
  if (pshape != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(pshape + 0x10) + 8)))((uint64_t)(pshape + 0x10));
  }
  value1 = *(int64_t *)(writableData + 0x90);
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  *(int64_t *)(writableData + 0x90) = pshape;
  if (*(int64_t *)(self + 0x28) == 0) {
    Scaleform_Render_ContextImpl_Entry_addToPropagateImpl((uint64_t)(self));
  }
  return;
}
}   // namespace ns_Scaleform_Render_TreeShape_SetShape

// @f4 0x1420d2490  Scaleform/gfx/as3/as3_traits.cpp:50
namespace ns_Scaleform_GFx_AS3_Slots_SetSlotInfo {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

class ASString
{
    uint8_t unknown000[0x10];
};

namespace AS3 {

class AbsoluteIndex
{
public:
    uint32_t value;
    uint8_t unknown004[0x4];
};

class SlotInfo
{
public:
    uint8_t unknown000[0x38];
};

class Slots
{
public:
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint64_t unknown010;
};

}}}

Scaleform::GFx::AS3::SlotInfo& Scaleform_GFx_AS3_SlotInfo_operator_assign(Scaleform::GFx::AS3::SlotInfo* target, const Scaleform::GFx::AS3::SlotInfo& info);
void Scaleform_GFx_AS3_Slots_SetKey(Scaleform::GFx::AS3::Slots* slots, Scaleform::GFx::AS3::AbsoluteIndex index, const Scaleform::GFx::ASString& key);

void Scaleform_GFx_AS3_Slots_SetSlotInfo(Scaleform::GFx::AS3::Slots* slots, Scaleform::GFx::AS3::AbsoluteIndex ind, const Scaleform::GFx::ASString& name, const Scaleform::GFx::AS3::SlotInfo& v)
{
    uint64_t slotIndex = ind.value - slots->unknown000;
    Scaleform::GFx::AS3::SlotInfo* destination = (Scaleform::GFx::AS3::SlotInfo*)(slots->unknown010 + 0x10) + slotIndex;
    Scaleform_GFx_AS3_SlotInfo_operator_assign(destination, v);
    Scaleform_GFx_AS3_Slots_SetKey(slots, ind, name);
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_SetSlotInfo

// @f4 0x1420d2520  Scaleform/gfx/as3/as3_object.h:1048
namespace ns_Scaleform_GFx_AS3_SetSlotStringNode {

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

void Scaleform_GFx_AS3_SetSlotStringNode(char* obj, unsigned long offset, ASStringNode* v)
{
    ASStringNode** slot = (ASStringNode**)(obj + offset);
    ASStringNode* previous = *slot;
    if (previous != 0 && --previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)previous);
    *slot = v;
    if (v != 0)
        ++v->refCount;
}
}   // namespace ns_Scaleform_GFx_AS3_SetSlotStringNode

// @f4 0x1420d2580  Scaleform/gfx/as3/as3_object.cpp:1403
extern void Scaleform_GFx_AS3_Traits_SetSlotValue(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_Object_SetSlotValue(int64_t argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4)
{
  Scaleform_GFx_AS3_Traits_SetSlotValue((uint64_t)(*(int64_t *)(argument1 + 0x28)), (uint64_t)(argument2), (uint64_t)(((uint64_t)argument3 - 1) +
                (uint64_t)*(uint32_t *)(*(int64_t *)(argument1 + 0x28) + 0x58)), (uint64_t)(argument4), (uint64_t)(argument1));
  return argument2;
}

// @f4 0x1420d25b0  Scaleform/gfx/as3/as3_object.cpp:1925
namespace ns_Scaleform_GFx_AS3_PropRef_SetSlotValue {
void Scaleform_GFx_AS3_Value_Assign_AS3_All(__int64, __int64);
__int64 Scaleform_GFx_AS3_SlotInfo_SetSlotValue(__int64, __int64, __int64, __int64, __int64, __int64);

__int64 Scaleform_GFx_AS3_PropRef_SetSlotValue(__int64 obj, __int64 obj2, __int64 vm, __int64 value)
{
    __int64 value5;
    __int64 value6;
    __int64 value3 = *(__int64*)obj;
    __int64 value4 = (unsigned int)value3 & 3;
    if ((unsigned int)value4 != 0) {
        value5 = value4 - 1;
        if (value5 != 0) {
            if (value5 - 1 == 0) {
                *(unsigned char*)obj2 = 0;
                return obj2;
            }
            *(unsigned char*)obj2 = 1;
            return obj2;
        }
        Scaleform_GFx_AS3_Value_Assign_AS3_All(value3 & -2, value);
        *(unsigned char*)obj2 = 1;
        return obj2;
    }
    *(unsigned char*)obj2 = (unsigned char)(unsigned int)*(unsigned char*)Scaleform_GFx_AS3_SlotInfo_SetSlotValue(value3, (__int64)&value6, vm, value, obj + 16, 0);
    return obj2;
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_SetSlotValue

// @f4 0x1420d32d0  Scaleform/gfx/as3/as3_traits.h:488
namespace ns_Scaleform_GFx_AS3_Traits_SetSlotValue {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Value;
class VM;
class AbsoluteIndex {
    __int64 Index;
public:
    bool operator<(unsigned __int64 other) { return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other; }
    unsigned Get() const { return static_cast<unsigned>(Index); }
};
class CheckResult {
    bool Result;
};
class SlotInfo {
    char data[40];
public:
    CheckResult SetSlotValue(VM&, const Value&, Object* const) const;
};
class Slots {
    struct Pair {
        void* Key;
        __int64 Prev;
        SlotInfo Value;
    };
    unsigned __int64 FirstOwnSlotNum;
    const Slots* Parent;
    struct VArrayType {
        Pair* Data;
        unsigned __int64 Size, Capacity;
        const Pair& operator[](__int64 i) const { return Data[i]; }
    } VArray;
    void* Set;
public:
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const {
        if (ind < FirstOwnSlotNum)
            return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }
};
class GASRefCountBase { char state[40]; };
class Traits : public GASRefCountBase, public Slots {
    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned MemSize;
    __int64 Flags;
    unsigned TraitsType;
    VM* pVM;
public:
    VM& GetVM() const { return *pVM; }
    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }
    CheckResult SetSlotValue(AbsoluteIndex ind, const Value& v, Object* const obj);
};
// src: PC_PDB_2019 0x1420d32d0
CheckResult Traits::SetSlotValue(AbsoluteIndex ind, const Value& v, Object* const obj) {
    return GetSlotInfo(ind).SetSlotValue(GetVM(), v, obj);
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Traits_SetSlotValue

// @f4 0x1420d3390  Scaleform/gfx/GFx_DisplayObject.h:652
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_DisplayObjectBase_SetStateChangeFlags() {
}

// @f4 0x1420d33a0  Scaleform/gfx/GFx_InteractiveObject.h:403
void Scaleform_GFx_InteractiveObject_SetStateChangeFlags(int64_t self,uint8_t flags)
{
  *(uint32_t *)(self + 0xb8) = *(uint32_t *)(self + 0xb8) & 0xfff0ffff;
  *(uint32_t *)(self + 0xb8) = *(uint32_t *)(self + 0xb8) | ((flags & 0xf) << 0x10);
  return;
}

// @f4 0x1420d35d0  Scaleform/gfx/as3/as3_object.cpp:1831
namespace ns_Scaleform_GFx_AS3_SetSuperProperty {
struct Value;
struct Multiname;
struct VTable;
struct VM;

struct CheckResult
{
    CheckResult(bool r = false) : Result(r) {}
    CheckResult(const CheckResult& o) : Result(o.Result) {}
    operator bool() const { return Result; }
    bool Result;
};

struct SlotOut
{
    SlotOut() : Value(0) {}
    int Value;
};

struct Traits
{
    uint8_t pad0[0x90];
    Traits* pBase;
};

Traits* Scaleform_GFx_AS3_VM_GetValueTraits(VM*, Value const*);
VTable* Scaleform_GFx_AS3_Traits_GetVT(void*);
SlotInfo* Scaleform_GFx_AS3_FindFixedSlot_Multiname(void*, void*, void*, void*, void*);
unsigned char* Scaleform_GFx_AS3_SlotInfo_SetSlotValue(void*, SlotOut*, void*, void*, void*, void*);

CheckResult Scaleform_GFx_AS3_SetSuperProperty(VM& vm, Traits* ot, Value const& _this, Multiname const& mn, Value const& value)
{
    SlotOut out;
    if (ot == 0)
        ot = Scaleform_GFx_AS3_VM_GetValueTraits(&vm, &_this);
    Traits* base = ot->pBase;
    if (base != 0)
    {
        unsigned __int64 index = 0;
        SlotInfo* slot = Scaleform_GFx_AS3_FindFixedSlot_Multiname(&vm, base, (void *)(&mn), &index, 0);
        return CheckResult(slot != 0 && *Scaleform_GFx_AS3_SlotInfo_SetSlotValue(slot, &out, &vm, (void *)(&value), (void *)(&_this), Scaleform_GFx_AS3_Traits_GetVT(base)) != 0);
    }
    return CheckResult(false);
}
}   // namespace ns_Scaleform_GFx_AS3_SetSuperProperty

// @f4 0x1420d36c0  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1373
namespace ns_Scaleform_GFx_Value_ObjectInterface_SetText_char {
extern const char str_htmlText[];
extern const char str_text[];

namespace Scaleform {
class RefCountVImpl { public: void Release() throw(); };
namespace GFx {
class Value;
class ASStringNode { public: void ReleaseNode() throw(); int pad[6]; int RefCount; };
class TextField { public: char pad[0xfc]; unsigned int Flags; bool SetTextValue(const char* text, bool html, bool flag) throw(); };
namespace AS3 {
template <int N> class RefCountBaseGC {
    void ReleaseInternal() const throw();
public:
    char pad[0x20];
    unsigned int RefCount;
    friend class Scaleform::GFx::Value;
};
class Traits {
public:
    char pad[0x70];
    unsigned char Flags;
    char pad2[7];
    int TraitsType;
};
class DisplayNode {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual int GetKind();
};
class Object {
public:
    char pad[0x28];
    Traits* pTraits;
    char pad2[0x30];
    DisplayNode* pDispObj;
};
}

class Value {
public:
    class ObjectInterface;
    void* pObjectInterface;
    unsigned int Type;
    unsigned int pad;
    union { const char* pStr; void* pData; unsigned long long bits; } mValue;
    Value(const char* s) { pObjectInterface = 0; Type = 6; mValue.pStr = s; }
    ~Value()
    {
        if ((unsigned char)(Type >> 6) & 1) {
            switch ((int)(Type & 0x8f)) {
            case 6: {
                ASStringNode* n = (ASStringNode*)mValue.pData;
                if (--n->RefCount == 0) n->ReleaseNode();
                break;
            }
            case 7:
                ((RefCountVImpl*)((char*)mValue.pData - 0x18))->Release();
                break;
            case 8:
            case 9:
            case 10: {
                AS3::RefCountBaseGC<328>* o = (AS3::RefCountBaseGC<328>*)mValue.pData;
                if (o->RefCount & 0x3fffff) { --o->RefCount; o->ReleaseInternal(); }
                break;
            }
            case 11: {
                AS3::RefCountBaseGC<328>* o = (AS3::RefCountBaseGC<328>*)(mValue.bits & ~2ULL);
                if (o->RefCount & 0x3fffff) { --o->RefCount; o->ReleaseInternal(); }
                break;
            }
            }
        }
    }
};

class Value::ObjectInterface {
public:
    void* vtbl;
    void* pMovieRoot;
    bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
    bool SetText(void* pdata, const char* ptext, bool reqHtml) throw();
};

// src: PC_PDB_2019 0x1420d36c0
bool Value::ObjectInterface::SetText(void* pdata, const char* ptext, bool reqHtml)
{
    AS3::Object* obj = (AS3::Object*)pdata;
    AS3::Traits* traits = obj->pTraits;
    unsigned char traitsFlags = traits->Flags;
    if ((unsigned int)(traits->TraitsType - 0x11) >= 0xc || !((unsigned char)~(unsigned char)(traitsFlags >> 5) & 1))
        return false;
    AS3::DisplayNode* node = obj->pDispObj;
    if (node->GetKind() != 4) {
        Value v(ptext);
        return SetMember(pdata, reqHtml ? str_htmlText : str_text, v, true);
    }
    TextField* tf = (TextField*)node;
    bool isHtml = ((unsigned char)(tf->Flags >> 1) & 1) != 0;
    if (reqHtml) {
        if (!isHtml) tf->Flags |= 2;
    } else if (isHtml) {
        tf->Flags &= ~2u;
    }
    tf->SetTextValue(ptext, reqHtml, true);
    return true;
}
} }
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_SetText_char

// @f4 0x1420d3840  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:1391
namespace ns_Scaleform_GFx_Value_ObjectInterface_SetText_wchar_t {
extern const char str_htmlText[];
extern const char str_text[];

namespace Scaleform {
class RefCountVImpl { public: void Release() throw(); };
namespace GFx {
class Value;
class ASStringNode { public: void ReleaseNode() throw(); int pad[6]; int RefCount; };
class TextField { public: void SetText(const wchar_t* text, bool html) throw(); };
namespace AS3 {
template <int N> class RefCountBaseGC {
    void ReleaseInternal() const throw();
public:
    char pad[0x20];
    unsigned int RefCount;
    friend class Scaleform::GFx::Value;
};
class Traits {
public:
    char pad[0x70];
    unsigned char Flags;
    char pad2[7];
    int TraitsType;
};
class DisplayNode {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void vfn68();
    virtual void vfn69();
    virtual void vfn70();
    virtual void vfn71();
    virtual void vfn72();
    virtual void vfn73();
    virtual void vfn74();
    virtual void vfn75();
    virtual void vfn76();
    virtual void vfn77();
    virtual void vfn78();
    virtual void vfn79();
    virtual void vfn80();
    virtual int GetKind();
};
class Object {
public:
    char pad[0x28];
    Traits* pTraits;
    char pad2[0x30];
    DisplayNode* pDispObj;
};
}

class Value {
public:
    class ObjectInterface;
    void* pObjectInterface;
    unsigned int Type;
    unsigned int pad;
    union { const wchar_t* pWStr; void* pData; unsigned long long bits; } mValue;
    Value(const wchar_t* s) { pObjectInterface = 0; Type = 7; mValue.pWStr = s; }
    ~Value()
    {
        if ((unsigned char)(Type >> 6) & 1) {
            switch ((int)(Type & 0x8f)) {
            case 6: {
                ASStringNode* n = (ASStringNode*)mValue.pData;
                if (--n->RefCount == 0) n->ReleaseNode();
                break;
            }
            case 7:
                ((RefCountVImpl*)((char*)mValue.pData - 0x18))->Release();
                break;
            case 8:
            case 9:
            case 10: {
                AS3::RefCountBaseGC<328>* o = (AS3::RefCountBaseGC<328>*)mValue.pData;
                if (o->RefCount & 0x3fffff) { --o->RefCount; o->ReleaseInternal(); }
                break;
            }
            case 11: {
                AS3::RefCountBaseGC<328>* o = (AS3::RefCountBaseGC<328>*)(mValue.bits & ~2ULL);
                if (o->RefCount & 0x3fffff) { --o->RefCount; o->ReleaseInternal(); }
                break;
            }
            }
        }
    }
};

class Value::ObjectInterface {
public:
    void* vtbl;
    void* pMovieRoot;
    bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj) throw();
    bool SetText(void* pdata, const wchar_t* ptext, bool reqHtml) throw();
};

// src: PC_PDB_2019 0x1420d3840
bool Value::ObjectInterface::SetText(void* pdata, const wchar_t* ptext, bool reqHtml)
{
    AS3::Object* obj = (AS3::Object*)pdata;
    AS3::Traits* traits = obj->pTraits;
    unsigned char traitsFlags = traits->Flags;
    if ((unsigned int)(traits->TraitsType - 0x11) >= 0xc || !((unsigned char)~(unsigned char)(traitsFlags >> 5) & 1))
        return false;
    AS3::DisplayNode* node = obj->pDispObj;
    if (node->GetKind() != 4) {
        Value v(ptext);
        return SetMember(pdata, reqHtml ? str_htmlText : str_text, v, true);
    }
    ((TextField*)node)->SetText(ptext, reqHtml);
    return true;
}
} }
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_SetText_wchar_t

// @f4 0x1420d3990  Scaleform/gfx/as3/obj/events/as3_obj_events_textevent.h:92
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_SetText_ASString {
namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASConstString
    {
    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }
    };
} }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events
{
    class Event
    {
    public:
        virtual ~Event();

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
            uint64_t unk58;
    };

    class TextEvent : public Event
    {
    public:
        void SetText(const ASString& t);

        ASString Text;
    };

    // src: PC_PDB_2019 0x1420d3990
    void TextEvent::SetText(const ASString& t)
    {
        Text = t;
    }
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_SetText_ASString

// @f4 0x1420d3a80  Scaleform/gfx/as3/as3_value.h:785
namespace ns_Scaleform_GFx_AS3_Value_SetUInt32 {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kUInt = 3,
        kNamespace = 10
    };

    struct VU {
        union {
            unsigned int VUInt;
            void* VPtr;
        };
        void* VPad;
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    VU value;

private:
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                VWeak->Release();
                VWeak = 0;
                value.VPtr = 0;
                value.VPad = 0;
                Flags &= ~0x21Fu;
            } else {
                ReleaseInternal();
            }
        }
    }

    void SetUInt32(unsigned long v);
};

void Value::SetUInt32(unsigned long v) {
    Release();
    Flags = (Flags & ~0x1Fu) | kUInt;
    VU u;
    u.VUInt = v;
    value = u;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_SetUInt32

// @f4 0x1420d3b00  Scaleform/gfx/as3/as3_value.h:792
namespace ns_Scaleform_GFx_AS3_Value_SetUInt32Unsafe {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;     // +0x00
    unsigned __int64 Bonus;  // +0x08

    union VU {
        VU(int v) : m_int(v) {}
        VU(unsigned v) : m_uint(v) {}
        VU(double v) : m_num(v) {}

        int m_int;
        unsigned int m_uint;
        double m_num;
        void* pV;
        unsigned char m_bytes[16];
    } value;   // +0x10

    void SetUInt32Unsafe(unsigned int v);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1420d3b00
void Scaleform::GFx::AS3::Value::SetUInt32Unsafe(unsigned int v)
{
    Flags = (Flags & ~0x1Cu) | 3u;
    value = v;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_SetUInt32Unsafe

// @f4 0x1420d3b30  Scaleform/gfx/as3/as3_value.h:720
namespace ns_Scaleform_GFx_AS3_Value_SetUndefined {
struct RefCountedBlock
{
    int32_t refCount;
};

struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct Value
{
    uint32_t flags;
    RefCountedBlock* block;
    void* unk10;
    void* unk18;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* object);

void Scaleform_GFx_AS3_Value_SetUndefined(Value* object)
{
    uint32_t flags = object->flags;
    int type = flags & 0x1f;
    if (type > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            RefCountedBlock* block = object->block;
            if (--block->refCount == 0)
            {
                MemoryManager* manager = Scaleform_Memory_pGlobalHeap;
                manager->vtbl->unk60(manager, block);
            }
            object->block = 0;
            object->flags &= 0xfffffde0;
            object->unk10 = 0;
            object->unk18 = 0;
            return;
        }
        Scaleform_GFx_AS3_Value_ReleaseInternal(object);
    }
    object->flags &= 0xffffffe0;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_SetUndefined

// @f4 0x1420d3be0  Scaleform/gfx/as3/as3_avmbutton.cpp:483
void Scaleform_GFx_AS3_AvmButton_SetStateObject(void*, int, void*);

void Scaleform_GFx_AS3_AvmButton_SetUpStateObject(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_AvmButton_SetStateObject(apArg1, 0, apArg2);
}

// @f4 0x1420d3bf0  Scaleform/gfx/as3/as3_object.cpp:1716
namespace ns_Scaleform_GFx_AS3_Object_SetUserData {
namespace Scaleform {
    typedef unsigned __int64 UPInt;

    struct AllocInfo {
        unsigned StatId;
        AllocInfo(unsigned statId = 0) : StatId(statId) {}
    };

    class MemoryHeap {
    public:
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual void v7();
        virtual void v8();
        virtual void v9();
        virtual void v10();
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void v13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
    class Memory {
    public:
        static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    namespace GFx {
        class Movie;
        namespace Value { class ObjectInterface; }

        class ASUserData
        {
        public:
            virtual void v0();
            virtual void OnDestroy(Movie* pmovie, void* pobject);
            void SetLastObjectValue(Value::ObjectInterface* pobjIfc, void* pdata, bool isdobj);

            char pad08[0x10 - 8];
            Value::ObjectInterface* pLastObjectInterface;       // 0x10
        };

        class Movie
        {
        public:
            char pad00[0x38];
            Value::ObjectInterface* pObjectInterface;           // 0x38
        };

        namespace AS3 {
            class Object
            {
            public:
                struct UserDataHolder
                {
                    Movie* pMovieView;
                    ASUserData* pData;
                };

                void SetUserData(Movie* pmovieView, ASUserData* puserData, bool isdobj);

                char pad00[0x38];
                UserDataHolder* pUserDataHolder;                // 0x38
            };

            // src: PC_PDB_2019 0x1420d3bf0
            void Object::SetUserData(Movie* pmovieView, ASUserData* puserData, bool isdobj)
            {
                UserDataHolder* holder = pUserDataHolder;
                if (holder)
                {
                    if (holder->pData)
                    {
                        holder->pData->SetLastObjectValue(0, 0, false);
                        holder->pData->OnDestroy(holder->pMovieView, this);
                        holder->pData = 0;
                    }
                    if (pUserDataHolder)
                        Memory::Free(pUserDataHolder);
                }
                holder = (UserDataHolder*)Memory::AllocAutoHeap(this, sizeof(UserDataHolder), AllocInfo(0x151));
                if (holder)
                {
                    holder->pMovieView = pmovieView;
                    holder->pData = puserData;
                }
                pUserDataHolder = holder;
                if (puserData)
                    puserData->SetLastObjectValue(pmovieView->pObjectInterface, this, isdobj);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Object_SetUserData

// @f4 0x1420d3ce0  Scaleform/gfx/as3/as3_value.cpp:2004
namespace ns_Scaleform_GFx_AS3_STPtr_SetValue {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class GASRefCountBase {
public:
    char reserved[0x20];
    uint32_t refCount;
};

class Value;

template <int N>
class RefCountBaseGC {
    friend class STPtr;
private:
    void ReleaseInternal() const;
};

class STPtr {
    GASRefCountBase* pObject;

    static GASRefCountBase* MakeAddr(const Value& v);

public:
    STPtr& SetValue(const Value& v);
};

STPtr& STPtr::SetValue(const Value& v) // src: PC_PDB_2019 0x1420d3ce0
{
    GASRefCountBase* const newPtr = MakeAddr(v);
    if (newPtr != pObject) {
        if (pObject) {
            uintptr_t base = (uintptr_t)pObject & ~(uintptr_t)6;
            if (base & 1) {
                const unsigned count = (unsigned)(uintptr_t)pObject & 6u;
                pObject = (GASRefCountBase*)(base + ((uintptr_t)count - 1));
            } else {
                GASRefCountBase* const obj = (GASRefCountBase*)base;
                const uint32_t count = obj->refCount;
                if ((count & 0x3fffffu) != 0) {
                    obj->refCount = count - 1;
                    ((RefCountBaseGC<328>*)obj)->ReleaseInternal();
                }
            }
        }
        pObject = newPtr;
        if (newPtr) {
            GASRefCountBase* const obj = (GASRefCountBase*)((uintptr_t)newPtr & ~(uintptr_t)7);
            obj->refCount = (obj->refCount + 1) & 0x8fbfffffu;
        }
    }
    return *this;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_STPtr_SetValue

// @f4 0x1420d3d60  Scaleform/gfx/as3/obj/as3_obj_global.h:177
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_SetValueArray {
// src: PC_PDB_2019 0x1420d3d60
// Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP::SetValueArray

namespace Scaleform { namespace GFx { namespace AS3 {

class AbsoluteIndex
{
public:
    __int64 Index;      // 0x00
};

class Value
{
public:
    void Assign(const Value& v);

private:
    unsigned long Flags;        // 0x00
    unsigned int m_bonusFlags;  // 0x04
    void* Bonus;                // 0x08
    struct VU
    {
        void* pFirst;           // 0x10
        void* pSecond;          // 0x18
    } value;
};

template <class T>
class ArrayLH
{
public:
    T& operator[](unsigned int index)
    {
        return m_data[index];
    }

private:
    T* m_data;          // 0x00
    int m_size;         // 0x08
    int m_capacity;     // 0x0C
};

namespace Instances { namespace fl {

class GlobalObjectCPP
{
public:
    void SetValueArray(AbsoluteIndex ind, const Value& v);

private:
    unsigned char m_state[0xB0];    // 0x00
    ArrayLH<Value> Values;          // 0xB0
};

void GlobalObjectCPP::SetValueArray(AbsoluteIndex ind, const Value& v)
{
    Values[static_cast<unsigned int>(ind.Index)].Assign(v);
}

} } // namespace Instances::fl

} } } // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_SetValueArray

// @f4 0x1420d4de0  Scaleform/gfx/GFx_DisplayObject.h:383
namespace ns_Scaleform_GFx_DisplayObjectBase_SetVisible {
void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(void*);
void Scaleform_GFx_DisplayObjectBase_SetVisibleFlag(void*);

void Scaleform_GFx_DisplayObjectBase_SetVisible(void* apArg1)
{
    Scaleform_GFx_DisplayObjectBase_SetVisibleFlag(apArg1);
    Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(apArg1);
}
}   // namespace ns_Scaleform_GFx_DisplayObjectBase_SetVisible

// @f4 0x1420d4e50  Scaleform/render/Render_Matrix3x4.h:152
namespace ns_Scaleform_Render_Matrix3x4_float_SetXScale {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix3x4
    {
    public:
        T GetXScale() const
        {
            return sqrtf(M[0][0] * M[0][0] + M[1][0] * M[1][0] + M[2][0] * M[2][0]);
        }

        // Rescales the x column to length s.
        // src: PC_PDB_2019 0x1420d4e50
        void SetXScale(T s)
        {
            s /= GetXScale();
            M[0][0] *= s;
            M[1][0] *= s;
            M[2][0] *= s;
        }

        T M[3][4];
    };

    template void Matrix3x4<float>::SetXScale(float s);
} }
}   // namespace ns_Scaleform_Render_Matrix3x4_float_SetXScale

// @f4 0x1420d4ef0  Scaleform/render/Render_Matrix3x4.h:153
namespace ns_Scaleform_Render_Matrix3x4_float_SetYScale {
namespace Scaleform { namespace Render
{
    template<typename T>
    class Matrix3x4
    {
    public:
        T GetYScale() const
        {
            return sqrtf(M[0][1] * M[0][1] + M[1][1] * M[1][1] + M[2][1] * M[2][1]);
        }

        // Rescales the y column to length s.
        // src: PC_PDB_2019 0x1420d4ef0
        void SetYScale(T s)
        {
            s /= GetYScale();
            M[0][1] *= s;
            M[1][1] *= s;
            M[2][1] *= s;
        }

        T M[3][4];
    };

    template void Matrix3x4<float>::SetYScale(float s);
} }
}   // namespace ns_Scaleform_Render_Matrix3x4_float_SetYScale

// @f4 0x1420d4f90  Scaleform/render/Render_Matrix3x4.h:154
namespace ns_Scaleform_Render_Matrix3x4_float_SetZScale {
namespace Scaleform
{
namespace Render
{

template <typename T>
class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    T M[Rows][4];
};

template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;

    T GetZScale() const
    {
        return sqrtf(M[0][2] * M[0][2] + M[1][2] * M[1][2] + M[2][2] * M[2][2]);
    }

    void SetZScale(T s);
};

// src: PC_PDB_2019 0x1420d4f90
template <typename T>
void Matrix3x4<T>::SetZScale(T s)
{
    s /= GetZScale();
    M[0][2] *= s;
    M[1][2] *= s;
    M[2][2] *= s;
}

template class Matrix3x4<float>;

}
}
}   // namespace ns_Scaleform_Render_Matrix3x4_float_SetZScale

// @f4 0x1420d5b90  Scaleform/gfx/as3/as3_traits.cpp:237
bool* Scaleform_GFx_AS3_Traits_SetupSlotValues_AS3_All(void* self, bool* obj)
{
    *obj = true;
    return obj;
}

// @f4 0x1420d5ba0  Scaleform/gfx/as3/as3_movieroot.h:417
namespace ns_Scaleform_GFx_AS3_EventChains_Shutdown {
void Scaleform_HashSetBase_Clear_int();

void Scaleform_GFx_AS3_EventChains_Shutdown(void)
{
    Scaleform_HashSetBase_Clear_int();
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_EventChains_Shutdown

// @f4 0x1420d5bb0  Scaleform/gfx/as3/as3_movieroot.cpp:241
namespace ns_Scaleform_GFx_AS3_MovieRoot_Shutdown {
extern "C" void Scaleform_HashSetBase_dtor_ASString_ASStringHashFunctor(void*);
extern "C" void Scaleform_HashSetBase_Clear_int(void*);
extern "C" void Scaleform_GFx_AS3_MovieRoot_ActionQueueType_Clear(void*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_SPtr_VMAbcFile(void*, void*, int);
extern "C" void Scaleform_GFx_AS3_VM_UnregisterAllAbcFiles(void*);
extern "C" void Scaleform_GFx_MovieImpl_ClearPlayList(void*);
extern "C" void Scaleform_RefCountNTSImpl_Release(void*);
extern "C" unsigned __int64 Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T>
class Ptr {
public:
    Ptr& operator=(T* p) {
        if (p) {}
        if (pObject) Scaleform_RefCountNTSImpl_Release(pObject);
        pObject = p;
        return *this;
    }
    T* pObject;
};

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
    void* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
};

namespace GFx {
class InteractiveObject {};

namespace AS3 {

struct MovieDefRootNode {
    char padding[0x10];
    MovieDefRootNode* pNext;
    char arrayPadding[0x28];
    char abcFiles[8];
};

struct MovieImpl {
    char initialPadding[0x68];
    struct {
        struct {
            char Policy;
        } Data;
    } MovieLevels;
    char padding[0x0F];
    struct {
        struct {
            MovieDefRootNode* pNext;
        } Root;
    } RootMovieDefNodes;
};

struct WeakProxyLayout {
    int RefCount;
};

struct ValueLayout {
    void SetUndefined() {
        unsigned int flags = Flags;
        if (static_cast<int>(flags & 0x1F) > 9) {
            if (((unsigned char)(flags >> 9) & 1) != 0) {
                WeakProxyLayout* pWeakProxy = Bonus.pWeakProxy;
                if (--pWeakProxy->RefCount == 0)
                    (*reinterpret_cast<void (***)(void*, void*)>(Scaleform_Memory_pGlobalHeap))[12](reinterpret_cast<void*>(Scaleform_Memory_pGlobalHeap), pWeakProxy);
                Flags &= 0xFFFFFDE0u;
                Bonus.pWeakProxy = 0;
                objectValue = 0;
                reserved = 0;
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
        Flags &= 0xFFFFFFE0u;
    }
    unsigned int Flags;
    unsigned int padding;
    union {
        WeakProxyLayout* pWeakProxy;
        void* stringValue;
    } Bonus;
    void* objectValue;
    void* reserved;
};

struct StageLayout {
};

struct ASVMLayout {
    virtual void Destroy(int) = 0;
};

struct MovieRootBaseLayout {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void ForceCollect(unsigned int) = 0;
    char basePadding[8];
    MovieImpl* pMovieImpl;
    char trailingBasePadding[0x10];
};

struct FlashUILayout {
    char data[0x10];
};

struct KeyboardListenerLayout {
    char data[8];
};

struct MemoryHeapLayout {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Free(void*) = 0;
};

struct MovieRoot : MovieRootBaseLayout, FlashUILayout, KeyboardListenerLayout {
    struct AutoVM {
        ASVMLayout* pObject;
        bool Owner;
        char padding[7];
    };

    struct MouseState {
        struct {
            ArrayDataBase<Ptr<InteractiveObject>, AllocatorLH<Ptr<InteractiveObject>, 323>, ArrayDefaultPolicy> Data;
        } RolloverStack;
        Ptr<InteractiveObject> LastMouseOverObj;

        void Clear() {
            RolloverStack.Data.ResizeNoConstruct(this, 0);
            if (LastMouseOverObj.pObject != nullptr)
                Scaleform_RefCountNTSImpl_Release(LastMouseOverObj.pObject);
            LastMouseOverObj.pObject = nullptr;
        }
    };

    void* MemContext;
    AutoVM pAVM;
    ValueLayout ExternalIntfRetVal;
    unsigned int NumAdvancesSinceCollection;
    unsigned int LastCollectionFrame;
    void* pInvokeAliases;
    char ActionQueue[0xC8];
    char mEventChains[8];
    Ptr<StageLayout> pStage;
    char BuiltinsMgr[0x218];
    unsigned int ASFramesToExecute;
    char padding2[4];
    MouseState mMouseState[1];

    virtual void Shutdown();
};

// src: PC_PDB_2019 0x1420d5bb0
void MovieRoot::Shutdown()
{
    Scaleform_GFx_MovieImpl_ClearPlayList(pMovieImpl);
    Scaleform_GFx_AS3_MovieRoot_ActionQueueType_Clear(&ActionQueue);

    pStage = nullptr;
    ForceCollect(2u);

    if (this->pInvokeAliases != nullptr) {
        void* aliases = this->pInvokeAliases;
        Scaleform_HashSetBase_dtor_ASString_ASStringHashFunctor(aliases);
        reinterpret_cast<MemoryHeapLayout*>(Scaleform_Memory_pGlobalHeap)->Free(aliases);
    }
    this->pInvokeAliases = nullptr;

    ExternalIntfRetVal.SetUndefined();

    Scaleform_HashSetBase_Clear_int(&mEventChains);
    mMouseState[0].Clear();

    MovieDefRootNode* node = pMovieImpl->RootMovieDefNodes.Root.pNext;
    for (;;) {
        char* policyAddress = &pMovieImpl->MovieLevels.Data.Policy + 8;
        MovieDefRootNode* end;
        if (policyAddress != nullptr)
            end = reinterpret_cast<MovieDefRootNode*>(policyAddress - 8);
        else
            end = nullptr;
        if (node == end)
            break;
        Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_SPtr_VMAbcFile(node->abcFiles, node->abcFiles, 0);
        node = node->pNext;
    }

    ForceCollect(2u);
    Scaleform_GFx_AS3_VM_UnregisterAllAbcFiles(pAVM.pObject);
    ForceCollect(2u);
    ASVMLayout* pAVMObject = pAVM.pObject;
    if (pAVMObject != nullptr) {
        if (pAVM.Owner) {
            pAVM.Owner = false;
            pAVMObject->Destroy(1);
        }
        pAVM.pObject = nullptr;
    }
    pAVM.Owner = false;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_Shutdown

// @f4 0x1420d5ee0  Scaleform/gfx/as3/as3_tracer.cpp:5191
extern void Scaleform_ArrayBase_PushBack_uint64(uint64_t);

void Scaleform_GFx_AS3_Tracer_SkipOrigOpCode(int64_t self,uint64_t *opcode_cp,uint64_t new_cp)
{
  if (*opcode_cp < *(uint64_t *)(self + 0x50)) {
    Scaleform_ArrayBase_PushBack_uint64((uint64_t)(self + 0x68));
    *(uint64_t *)(*(int64_t *)(self + 200) + *opcode_cp * 8) =
         *(uint64_t *)(*(int64_t *)(self + 0x28) + 0x10);
    *opcode_cp = new_cp;
    return;
  }
  *opcode_cp = new_cp;
  return;
}

// @f4 0x1420d5fa0  Scaleform/gfx/as3/as3_intervaltimer.cpp:47
namespace ns_Scaleform_GFx_AS3_IntervalTimer_Start {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {

class MovieImpl
{
public:
    uint8_t unknown000[0x250];
    uint64_t time;
};

namespace AS3 {

class IntervalTimer
{
public:
    uint8_t unknown000[0x58];
    uint32_t interval;
    uint8_t unknown05c[4];
    uint64_t startTime;
};

}
}
}

void Scaleform_GFx_AS3_IntervalTimer_Start(Scaleform::GFx::AS3::IntervalTimer* object, Scaleform::GFx::MovieImpl* proot)
{
    object->startTime = object->interval + proot->time;
}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_Start

// @f4 0x1420d5fb0  Scaleform/render/render_shapedatafloat.h:99
namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartLayer_Array {
namespace Scaleform {

struct ArrayDefaultPolicy {
  unsigned __int64 Capacity;
};

struct ArrayDataBase_unsigned_char {
  unsigned char *Data;
  unsigned __int64 Size;
  ArrayDefaultPolicy Policy;
};

struct Array_unsigned_char {
  ArrayDataBase_unsigned_char Data;
};

namespace Render {

enum ShapeDataFloatStatus {
  Status_Clean = 0x0,
  Status_StartLayer = 0x1,
  Status_StartPath = 0x2,
  Status_MoveTo = 0x3,
  Status_EdgeTo = 0x4,
  Status_EndPath = 0x5,
  Status_EndShape = 0x6,
};

struct __declspec(align(8)) ShapeDataFloatTempl_unsigned_char {
  void *__vftable;
  int RefCount;
  char pad10[4];
  ShapeDataFloatStatus Status;
  char pad14[4];
  char Fills[24];
  char Strokes[24];
  Array_unsigned_char *Data;
  unsigned int StartingPos;
  float StartX;
  float StartY;
  float LastX;
  float LastY;
  char pad64[8];

  void StartLayer(void);
};

}
}

extern "C" void __fastcall Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(
  Scaleform::ArrayDataBase_unsigned_char *arrayData,
  Scaleform::Array_unsigned_char *allocator,
  unsigned __int64 newSize);

void Scaleform::Render::ShapeDataFloatTempl_unsigned_char::StartLayer(
  void)  // src: PC_PDB_2019 0x1420d5fb0
{
  unsigned __int64 newSize = this->Data->Data.Size;
  Scaleform::Array_unsigned_char *data = this->Data;
  ++newSize;

  if (newSize < data->Data.Size) {
    if (newSize < (data->Data.Policy.Capacity >> 1)) {
      Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(&data->Data, data, newSize);
    }
  } else if (newSize > data->Data.Policy.Capacity) {
    Scaleform_ArrayDataBase_Reserve_uchar_AllocatorGH(&data->Data, data, newSize + (newSize >> 2));
  }

  unsigned char *p = data->Data.Data;
  data->Data.Size = newSize;
  unsigned char *last = &p[newSize - 1];
  if (last != nullptr) {
    *last = 0;
  }

  this->Status = Scaleform::Render::Status_StartLayer;
}
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartLayer_Array

// @f4 0x1420d6030  Scaleform/render/render_shapedatafloat.h:107
namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartPath_Array {
namespace Scaleform {

typedef size_t UPInt;

template <class T, int SID>
struct AllocatorGH {
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(this, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array {
public:
    void PushBack(const T& val) { Data.PushBack(val); }

    ArrayData<T, AllocatorGH<T, SID>, SizePolicy> Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH {
public:
    void* Data;
    UPInt Size;
    UPInt Capacity;
};

namespace Render {

    struct FillStyleType;
    struct StrokeStyleType;

    template <class ContainerType>
    class PathDataEncoder {
    public:
        PathDataEncoder(ContainerType& data) : pData(&data) {}

        unsigned WriteUInt30(unsigned v);

        ContainerType* pData;
    };

    class ShapeDataInterface {
    public:
        virtual ~ShapeDataInterface();

        int RefCount;
    };

    template <class ContainerType>
    class ShapeDataFloatTempl : public ShapeDataInterface {
    public:
        enum DataStatus {
            Status_Start,
            Status_Layer,
            Status_Path
        };

        void StartLayer();
        void StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle);

        DataStatus Status;
        ArrayLH<FillStyleType*> Fills;
        ArrayLH<StrokeStyleType*> Strokes;
        ContainerType* Data;
        unsigned StartingPos;
        float StartX;
        float StartY;
        float LastX;
        float LastY;
    };

    // src: PC_PDB_2019 0x1420d6030
    template <>
    void ShapeDataFloatTempl<Array<unsigned char, 2, ArrayDefaultPolicy> >::StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle)
    {
        Array<unsigned char, 2, ArrayDefaultPolicy>& data = *Data;
        PathDataEncoder<Array<unsigned char, 2, ArrayDefaultPolicy> > encoder(data);
        if (Status == Status_Start)
            StartLayer();
        data.PushBack(1);
        encoder.WriteUInt30(leftStyle);
        encoder.WriteUInt30(rightStyle);
        encoder.WriteUInt30(strokeStyle);
        Status = Status_Path;
    }

}  // namespace Render

}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_ShapeDataFloatTempl_StartPath_Array

// @f4 0x1420d6100  Scaleform/gfx/as3/as3_tracer.cpp:5098
namespace ns_Scaleform_GFx_AS3_Tracer_StoreOffset {
// Scaleform::GFx::AS3::Tracer::StoreOffset(UPInt bcp, const TR::State& st, SInt32 offset, int base)
// src: PC_PDB_2019 0x1420d6100 (Scaleform/GFx/AS3/AS3_All.cpp)
// Writes a jump offset into the new code: a backward jump is resolved at once from the position map; a forward
// jump starts a block at the target and leaves a placeholder that is recalculated later.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef int SInt32;

    class MemoryHeap;

    // src: Scaleform SDK (allocator and size-policy tags)
    template <class T, int SID>
    struct AllocatorDH_POD
    {
    };

    struct ArrayDefaultPolicy
    {
    };

    // src: Scaleform SDK (ArrayDataBase, used here with a dynamic heap: Data, Size, Policy capacity, pHeap)
    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Capacity >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Capacity)
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        void PushBack(const T& val)
        {
            ResizeNoConstruct(pHeap, Size + 1);
            Data[Size - 1] = val;
        }

        const T& operator[](UPInt index) const { return Data[index]; }

        T* Data;              // 00
        UPInt Size;           // 08
        UPInt Capacity;       // 10
        MemoryHeap* pHeap;    // 18
    };

namespace GFx { namespace AS3
{
    // src: Scaleform SDK (MethodInfo, reduced: the generated opcode array)
    class MethodInfo
    {
    public:
        UPInt GetCodeSize() const { return OpCodeSize; }

        void* OpCodeOwner;     // 00
        UPInt* OpCodeData;     // 08
        UPInt OpCodeSize;      // 10
    };

namespace TR
{
    class State;

    class Block
    {
    public:
        enum EType
        {
            tNormal = 0
        };
    };
}

    // src: PC_PDB_2019 (Tracer)
    class Tracer
    {
    public:
        // src: PC_PDB_2019 (Tracer::Recalculate)
        struct Recalculate
        {
            Recalculate(UPInt pos, SInt32 base) : Pos(pos), Base(base) {}

            UPInt Pos;
            SInt32 Base;
        };

        void StoreOffset(UPInt bcp, const TR::State& st, SInt32 offset, int base);

        UPInt GetNewCodePos() const { return MI.GetCodeSize(); }

    private:
        TR::Block* AddBlock(const TR::State& st, UPInt bcp, TR::Block::EType type, bool checkIfExists);
        void PushNewOpCodeArg0(UPInt arg);

    public:

        void* vtable;                              // 00
        void* pFlashUI;                            // 08
        bool Done;                                 // 10
        MemoryHeap* Heap;                          // 18
        const void* CF;                            // 20
        MethodInfo& MI;                            // 28
        UPInt CurrOffset;                          // 30
        const char* BCodeStr;                      // 38
        UPInt BCodeSize;                           // 40
        const unsigned char* pCode;                // 48
        const UPInt CodeEnd;                       // 50
        UPInt PrintOffset;                         // 58
        TR::Block* CurrBlock;                      // 60
        ArrayDataBase<UPInt, AllocatorDH_POD<UPInt, 328>, ArrayDefaultPolicy> OrigOpcodePos;          // 68
        ArrayDataBase<UPInt, AllocatorDH_POD<UPInt, 328>, ArrayDefaultPolicy> NewOpcodePos;           // 88
        ArrayDataBase<Recalculate, AllocatorDH_POD<Recalculate, 328>, ArrayDefaultPolicy> PosToRecalculate; // a8
        ArrayDataBase<UPInt, AllocatorDH_POD<UPInt, 328>, ArrayDefaultPolicy> Orig2newPosMap;         // c8
    };

    void Tracer::StoreOffset(UPInt bcp, const TR::State& st, SInt32 offset, int base)
    {
        const UPInt new_bcp = bcp + offset;

        if (offset < 0)
        {
            // A backward jump: the target is known already.
            return PushNewOpCodeArg0(Orig2newPosMap[new_bcp] - GetNewCodePos() + base);
        }

        AddBlock(st, new_bcp, TR::Block::tNormal, true);
        PushNewOpCodeArg0(new_bcp);
        PosToRecalculate.PushBack(Recalculate(GetNewCodePos() - 1, base));
    }
}}
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_StoreOffset

// @f4 0x1420d61f0  Scaleform/gfx/as3/as3_traits.cpp:959
namespace ns_Scaleform_GFx_AS3_Traits_StoreScopeStack {
namespace Scaleform {

typedef uint64_t UPInt;

template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    const void* pHeap;

    void Reserve(UPInt newCapacity)
    {
        if (newCapacity > this->Policy.GetCapacity()) {
            ArrayDataBase<T, Allocator, SizePolicy>::Reserve(pHeap, newCapacity);
        }
    }
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    UPInt GetSize() const { return Data.Size; }
    void Reserve(UPInt newCapacity) { Data.Reserve(newCapacity); }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }

    ArrayData Data;
};

template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

struct WeakProxy {
    int RefCount;
};

struct ASStringNode {
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
};

struct RefCountBaseGC {
    void* vtable;
    void* pRCCNext;
    void* pRCCPrev;
    void* pNextToKill;
    unsigned RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
};

class Value {
public:
    struct VU {
        void* V1;
        void* V2;
    };

    Value(const Value& other)
        : Flags(other.Flags), pWeakProxy(other.pWeakProxy), value(other.value)
    {
        if (other.IsRefCounted()) {
            other.AddRefInternal();
        }
    }

    int GetKind() const { return (int)(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsRefCounted() const { return GetKind() > 9; }

    void AddRefInternal() const
    {
        if (IsWeakRef()) {
            ++pWeakProxy->RefCount;
            return;
        }
        switch (GetKind()) {
        case 10:
            ++((ASStringNode*)value.V1)->RefCount;
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (value.V1) {
                ((RefCountBaseGC*)value.V1)->AddRef();
            }
            break;
        case 16:
        case 17:
            if (value.V2) {
                ((RefCountBaseGC*)value.V2)->AddRef();
            }
            break;
        }
    }

    unsigned Flags;
    WeakProxy* pWeakProxy;
    VU value;
};

class Traits {
private:
    void StoreScopeStack(UPInt baseSSInd, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss);

public:

    void* vtable;
    void* pRCCNext;
    void* pRCCPrev;
    void* pNextToKill;
    uint64_t RefCount;
    void* slotsVtable;
    void* slotsKeys;
    void* slotsValues;
    uint64_t slotsSize;
    uint64_t slotsCapacity;
    void* slotsParent;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t MemSize;
    int64_t Flags;
    uint64_t TraitsType;
    void* pVM;
    void* pConstructor;
    void* pParent;
    void* pVTable;
    void* pVTableOwner;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

// src: PC_PDB_2019 0x1420d61f0
void Traits::StoreScopeStack(UPInt baseSSInd, const ArrayDH<Value, 2, ArrayDefaultPolicy>& ss)
{
    UPInt size = ss.GetSize();
    InitScope.Reserve(InitScope.GetSize() + size);
    for (UPInt i = baseSSInd; i < size; ++i) {
        InitScope.PushBack(ss[i]);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Traits_StoreScopeStack

// @f4 0x1420d6340  Scaleform/gfx/as3/as3_value.cpp:1457
namespace ns_Scaleform_GFx_AS3_StrictEqual {
// src: PC_PDB_2019 0x1420d6340 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, member, method and enumerator names, layouts)
namespace Scaleform
{
    namespace GFx
    {
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class WeakProxy;
            class ThunkInfo;
            class Traits;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class, members, the kinds and mask, GetKind, the kind tests, the accessors): an
            // ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                enum
                {
                    kindMask = 0x1F
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    const ThunkInfo* VThunk;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }

                static bool IsNumeric(const KindType kind) { return kind >= kInt && kind <= kNumber; }
                bool IsNumeric() const { return IsNumeric(GetKind()); }
                // either integer kind
                static bool IsInt(const KindType kind) { return kind == kInt || kind == kUInt; }
                bool IsInt() const { return IsInt(GetKind()); }
                static bool IsUInt(const KindType kind) { return kind == kInt || kind == kUInt; }
                bool IsUInt() const { return IsUInt(GetKind()); }
                static bool IsNumber(const KindType kind) { return kind == kNumber; }
                bool IsNumber() const { return IsNumber(GetKind()); }

                bool AsBool() const { return value.VS._1.VBool; }
                long AsInt() const { return value.VS._1.VInt; }
                unsigned long AsUInt() const { return value.VS._1.VUInt; }
                double AsNumber() const { return value.VNumber; }
                ASStringNode* AsStringNode() const { return value.VS._1.VStr; }
                const Instances::fl::Namespace& AsNamespace() const { return *value.VS._1.VNs; }
                Object* GetObject() const { return value.VS._1.VObj; }
                Object* GetClosure() const { return value.VS._2.VObj; }
                const ThunkInfo& AsThunk() const { return *value.VS._1.VThunk; }
                long GetVTableInd() const { return value.VS._1.VInt; }
                const Traits& GetTraits() const { return *value.VS._2.pTraits; }

            private:
                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // ActionScript's strict equality (ECMA-262 11.9.6): values of different kinds are equal only as numbers of
            // equal value; otherwise equal kinds compare their values, strings by node, objects by identity, closures
            // by their object and their thunk or vtable index.
            bool StrictEqual(const Value& x, const Value& y)
            {
                if (x.GetKind() != y.GetKind())
                {
                    if (x.IsNumeric() && y.IsNumeric())
                    {
                        if (x.IsUInt())
                        {
                            switch (y.GetKind())
                            {
                            case Value::kInt:
                                if (y.AsInt() < 0)
                                    return false;

                                return x.AsUInt() == static_cast<unsigned long>(y.AsInt());
                            case Value::kNumber:
                                return x.AsUInt() == y.AsNumber();
                            default:
                                break;
                            }
                        }
                        else if (x.IsInt())
                        {
                            switch (y.GetKind())
                            {
                            case Value::kUInt:
                                if (x.AsInt() < 0)
                                    return false;

                                return static_cast<unsigned long>(x.AsInt()) == y.AsUInt();
                            case Value::kNumber:
                                return x.AsInt() == y.AsNumber();
                            default:
                                break;
                            }
                        }
                        else if (x.IsNumber())
                        {
                            switch (y.GetKind())
                            {
                            case Value::kInt:
                                return x.AsNumber() == y.AsInt();
                            case Value::kUInt:
                                return x.AsNumber() == y.AsUInt();
                            default:
                                break;
                            }
                        }
                    }
                    else
                        return false;
                }

                switch (x.GetKind())
                {
                case Value::kUndefined:
                    return true;
                case Value::kBoolean:
                    return x.AsBool() == y.AsBool();
                case Value::kInt:
                    return x.AsInt() == y.AsInt();
                case Value::kUInt:
                    return x.AsUInt() == y.AsUInt();
                case Value::kNumber:
                    return x.AsNumber() == y.AsNumber();
                case Value::kString:
                    return x.AsStringNode() == y.AsStringNode();
                case Value::kNamespace:
                    return &x.AsNamespace() == &y.AsNamespace();
                case Value::kFunction:
                case Value::kObject:
                case Value::kClass:
                case Value::kThunkFunction:
                    if (x.GetObject() == y.GetObject())
                        return true;

                    break;
                case Value::kThunkClosure:
                    if (x.GetClosure() == y.GetClosure())
                    {
                        if (&x.AsThunk() == &y.AsThunk())
                            return true;
                    }

                    break;
                case Value::kVTableIndClosure:
                    if (x.GetClosure() == y.GetClosure())
                    {
                        if (x.GetVTableInd() == y.GetVTableInd())
                            return true;
                    }

                    break;
                case Value::kVTableInd:
                    return x.GetVTableInd() == y.GetVTableInd() && &x.GetTraits() == &y.GetTraits();
                case Value::kThunk:
                    return &x.AsThunk() == &y.AsThunk();
                default:
                    break;
                }

                return false;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_StrictEqual

// @f4 0x1420d6540  Scaleform/gfx/as3/as3_tracer.cpp:6849
namespace ns_Scaleform_GFx_AS3_Tracer_SubstituteGetlocal {
namespace Scaleform
{
typedef unsigned __int64 UPInt;
class MemoryHeap;

// src: reasoned layout of a string view
struct StringDataPtr
{
    const char* Data;
    UPInt Size;
};

// src: reasoned from the array capacity checks
struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template <class T, int Stat> struct AllocatorDH_POD;
template <class T, int Stat> struct AllocatorDH;

template <class T, class Allocator, class Policy> struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    Policy SizePolicy;

    void Reserve(const void* heap, UPInt capacity);

    void ResizeNoConstruct(const void* heap, UPInt size)
    {
        if (size < Size)
        {
            if (size < SizePolicy.Capacity / 2)
                Reserve(heap, size);
        }
        else if (size > SizePolicy.Capacity)
            Reserve(heap, size + size / 4);

        Size = size;
    }
};

template <class T, class Allocator, class Policy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, Policy>
{
    MemoryHeap* pHeap;

    void Resize(UPInt size);

    void PushBack(const T& value)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        this->Data[this->Size - 1] = value;
    }
};

template <class T, int Stat, class Policy>
class ArrayDH
{
    ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> Data;

public:
    const T& operator[](UPInt index) const { return Data.Data[index]; }
};

template <class T, int Stat, class Policy>
class ArrayDH_POD
{
    ArrayDataDH<T, AllocatorDH_POD<T, Stat>, Policy> Data;

public:
    void PushBack(const T& value) { Data.PushBack(value); }
    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt size) { Data.Resize(size); }
};

namespace GFx
{
namespace AS3
{
class Tracer;
class MethodInfo;
class Traits;
class VM;

namespace Abc
{
namespace Code
{
// src: public AVM2 opcode values and reasoned names for the register specializations
enum OpCode
{
    op_inclocal_i_optimized = 0x0a,
    op_declocal_i_optimized = 0x0b,
    op_inclocal_u_optimized = 0x37,
    op_declocal_u_optimized = 0x38,
    op_setlocal = 0x63,
    op_convert_i = 0x73,
    op_convert_u = 0x74,
    op_convert_d = 0x75,
    op_increment = 0x91,
    op_inclocal = 0x92,
    op_decrement = 0x93,
    op_declocal = 0x94,
    op_increment_i = 0xc0,
    op_decrement_i = 0xc1,
    op_inclocal_i = 0xc2,
    op_declocal_i = 0xc3,
    op_setlocal0 = 0xd4,
    op_setlocal1 = 0xd5,
    op_setlocal2 = 0xd6,
    op_setlocal3 = 0xd7
};
}

template <class T> int ReadU30(const T* code, UPInt& position);
}

// src: reasoned from the VM register conversions
enum BuiltinType
{
    Builtin_Int = 2,
    Builtin_UInt = 3,
    Builtin_Number = 4
};

// src: reasoned layout of the trait fields used during opcode substitution
class Traits
{
public:
    std::aligned_storage<0x70, 8>::type TraitData;
    unsigned char Flags;
    std::aligned_storage<4, 4>::type TraitAttributes;
    BuiltinType Type;

    bool IsInstanceTraits() const
    {
        const unsigned kind = Flags >> 5;
        return (~kind & 1) != 0;
    }
};

namespace ClassTraits
{
class Traits : public AS3::Traits {};
}

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
}

// src: reasoned from register indexing and value trait lookup
class Value
{
public:
    enum Kind
    {
        kUndefined = 0,
        kClassTraits = 8,
        kInstanceTraits = 9,
        kKindMask = 31
    };

    unsigned Flags;
    unsigned Bonus;
    const void* Extra;
    union
    {
        const ClassTraits::Traits* ClassTrait;
        const InstanceTraits::Traits* InstanceTrait;
    };
    const void* Closure;

    const ClassTraits::Traits* GetClassTraits() const { return ClassTrait; }
    const InstanceTraits::Traits* GetInstanceTraits() const { return InstanceTrait; }
    Kind GetKind() const { return static_cast<Kind>(Flags & kKindMask); }
};

// src: reasoned layout of the call frame's link to its virtual machine
class VMAbcFile
{
public:
    std::aligned_storage<0x28, 8>::type FileData;
    VM* pVM;
};

class CallFrame
{
public:
    std::aligned_storage<0x28, 8>::type FrameData;
    VMAbcFile* pFile;
};

// src: reasoned names for the virtual machine's special-case traits
class VM
{
public:
    std::aligned_storage<0x1d0, 8>::type RuntimeData;
    const Traits* ClassTraits;
    const Traits* ClassInstanceTraits;
    std::aligned_storage<0x90, 8>::type BuiltinTraits;
    const Traits* VoidTraits;

    Traits& GetValueTraits(const Value& value) const;
};

namespace TR
{
// src: PC_PDB_2019 0x1420d6540
class State
{
public:
    Tracer* pTracer;
    UPInt BCP;
    UPInt OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;

    const Value& GetRegister(unsigned index) const { return Registers[index]; }
    void exec_convert_reg_d(unsigned long index);
    void exec_convert_reg_i(unsigned long index);
    void exec_convert_reg_u(unsigned long index);
};

class Block;
}

// src: PC_PDB_2019 0x1420d6540
class FlashUI
{
public:
    virtual ~FlashUI();

private:
    bool CheckOpCode; // src: reasoned from NeedToCheckOpCode
};

// src: PC_PDB_2019 0x1420d6540
class Tracer : public FlashUI
{
    bool Done;
    MemoryHeap* Heap;
    const CallFrame& CF;
    MethodInfo& MI;
    UPInt CurrOffset;
    const StringDataPtr BCode;
    const unsigned char* pCode;
    const UPInt CodeEnd;
    UPInt PrintOffset;
    TR::Block* CurrBlock;
    ArrayDH_POD<UPInt, 328, ArrayDefaultPolicy> OrigOpcodePos;

    bool SubstituteGetlocal(UPInt& bcp, UPInt ccp, TR::State& st, int src_reg_num);
    void PushNewOpCode(Abc::Code::OpCode opcode, UPInt operand);
    void SkipOrigOpCode(UPInt& bcp, UPInt ccp);

    VM& GetVM() const { return *CF.pFile->pVM; }

public:
    const Traits* GetValueTraits(const Value& value, bool useInstanceTraits) const
    {
        const Traits* traits;
        switch (value.GetKind())
        {
        case Value::kUndefined:
            traits = GetVM().VoidTraits;
            break;
        case Value::kClassTraits:
            traits = value.GetClassTraits();
            break;
        case Value::kInstanceTraits:
            traits = value.GetInstanceTraits();
            break;
        default:
            traits = &GetVM().GetValueTraits(value);
            break;
        }

        if (useInstanceTraits && traits)
        {
            VM& vm = GetVM();
            if (traits == vm.ClassTraits)
                traits = vm.ClassInstanceTraits;
        }

        return traits;
    }
};

using namespace Abc::Code;

// src: PC_PDB_2019 0x1420d6540
bool Tracer::SubstituteGetlocal(UPInt& bcp, UPInt ccp, TR::State& st, int src_reg_num)
{
    const unsigned char* code = pCode;
    const Value& reg = st.GetRegister(src_reg_num);
    const OpCode op = static_cast<OpCode>(code[ccp++]);
    switch (op)
    {
    case op_increment:
    case op_decrement:
    case op_increment_i:
    case op_decrement_i:
    {
        OrigOpcodePos.PushBack(ccp);
        int skipped = 1;
        code = pCode;
        OpCode next = static_cast<OpCode>(code[ccp++]);
        BuiltinType type;
        switch (next)
        {
        case op_convert_i:
            type = Builtin_Int;
            goto skipConversion;
        case op_convert_u:
            type = Builtin_UInt;
            goto skipConversion;
        case op_convert_d:
            type = Builtin_Number;
        skipConversion:
            OrigOpcodePos.PushBack(ccp);
            code = pCode;
            next = static_cast<OpCode>(code[ccp++]);
            ++skipped;
            break;
        default:
            switch (op)
            {
            case op_increment_i:
            case op_decrement_i:
                type = Builtin_Int;
                break;
            default:
                type = Builtin_Number;
                break;
            }
            break;
        }

        int dst_reg_num;
        switch (next)
        {
        case op_setlocal:
            dst_reg_num = Abc::ReadU30(code, ccp);
            break;
        case op_setlocal0:
            dst_reg_num = 0;
            break;
        case op_setlocal1:
            dst_reg_num = 1;
            break;
        case op_setlocal2:
            dst_reg_num = 2;
            break;
        case op_setlocal3:
            dst_reg_num = 3;
            break;
        default:
            goto rollback;
        }

        if (dst_reg_num == src_reg_num)
        {
            const Traits* traits = GetValueTraits(reg, true);
            BuiltinType regType = Builtin_Number;
            if (traits && traits->IsInstanceTraits())
                regType = traits->Type;

            switch (op)
            {
            case op_increment:
            case op_increment_i:
                if (regType == type)
                {
                    switch (regType)
                    {
                    case Builtin_Int:
                        PushNewOpCode(op_inclocal_i_optimized, src_reg_num);
                        st.exec_convert_reg_i(src_reg_num);
                        break;
                    case Builtin_UInt:
                        PushNewOpCode(op_inclocal_u_optimized, src_reg_num);
                        st.exec_convert_reg_u(src_reg_num);
                        break;
                    case Builtin_Number:
                        PushNewOpCode(op_inclocal, src_reg_num);
                        st.exec_convert_reg_d(src_reg_num);
                        break;
                    }
                }
                else if (type == Builtin_Int)
                {
                    PushNewOpCode(op_inclocal_i, src_reg_num);
                    st.exec_convert_reg_i(src_reg_num);
                }
                else
                {
                    PushNewOpCode(op_inclocal, src_reg_num);
                    st.exec_convert_reg_d(src_reg_num);
                }
                SkipOrigOpCode(bcp, ccp);
                return true;

            case op_decrement:
            case op_decrement_i:
                if (regType == type)
                {
                    switch (regType)
                    {
                    case Builtin_Int:
                        PushNewOpCode(op_declocal_i_optimized, src_reg_num);
                        st.exec_convert_reg_i(src_reg_num);
                        break;
                    case Builtin_UInt:
                        PushNewOpCode(op_declocal_u_optimized, src_reg_num);
                        st.exec_convert_reg_u(src_reg_num);
                        break;
                    case Builtin_Number:
                        PushNewOpCode(op_declocal, src_reg_num);
                        st.exec_convert_reg_d(src_reg_num);
                        break;
                    }
                }
                else if (type == Builtin_Int)
                {
                    PushNewOpCode(op_declocal_i, src_reg_num);
                    st.exec_convert_reg_i(src_reg_num);
                }
                else
                {
                    PushNewOpCode(op_declocal, src_reg_num);
                    st.exec_convert_reg_d(src_reg_num);
                }
                SkipOrigOpCode(bcp, ccp);
                return true;

            default:
                return false;
            }

        }

    rollback:
        OrigOpcodePos.Resize(OrigOpcodePos.GetSize() - skipped);
        break;
    }
    default:
        break;
    }
    return false;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_SubstituteGetlocal

// @f4 0x1420d7b20  Scaleform/gfx/GFx_ASString.h:437
extern uint64_t Scaleform_GFx_ASConstString_SubstringNode(uint64_t, uint64_t, uint64_t);

int64_t * Scaleform_GFx_ASString_Substring(uint64_t argument1,int64_t *argument2,uint32_t argument3,uint32_t argument4)
{
  int64_t substringNode;

  substringNode = Scaleform_GFx_ASConstString_SubstringNode((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4));
  *argument2 = substringNode;
  *(int *)(substringNode + 0x18) = *(int *)(substringNode + 0x18) + 1;
  return argument2;
}

// @f4 0x1420d7b50  Scaleform/gfx/as3/as3_instance.cpp:219
namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_SupportsInterface {
// src: PC_PDB_2019 0x1420d7b50
// Scaleform::GFx::AS3::InstanceTraits::CTraits::SupportsInterface

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname {
public:
    bool IsAnyType() const;
    char reserved[0x30];
};

namespace ClassTraits {
class Traits;
}

class VMAppDomain {
public:
    ClassTraits::Traits** GetClassTrait(const Multiname& name);
};

template <class T, int N>
class MultinameHash {
public:
    T* Get(const Multiname& name);
};

namespace InstanceTraits {

class Traits {
public:
    virtual bool v00() const;
    virtual bool v01() const;
    virtual bool v02() const;
    virtual bool v03() const;
    virtual bool v04() const;
    virtual bool v05() const;
    virtual bool v06() const;
    virtual bool v07() const;
    virtual bool v08() const;
    virtual bool v09() const;
    virtual bool v10() const;
    virtual bool v11() const;
    virtual bool v12() const;
    virtual bool compare(const Traits& other) const;
};

} // namespace InstanceTraits

namespace ClassTraits {

class Traits {
public:
    char reserved[0xc8];
    InstanceTraits::Traits* instanceTraits;
};

} // namespace ClassTraits

struct DomainData {
    char reserved[0x28];
    VMAppDomain* domain;
    MultinameHash<ClassTraits::Traits*, 329> hash;
};

struct DomainHolder {
    char reserved[0x30];
    DomainData* data;
};

struct VM {
    char reserved0[0x198];
    DomainData* defaultData;
    char reserved1[0x30];
    ClassTraits::Traits* anyTypeTrait;
};

namespace InstanceTraits {

class CTraits {
public:
    virtual bool c00() const;
    virtual bool c01() const;
    virtual bool c02() const;
    virtual bool c03() const;
    virtual bool c04() const;
    virtual bool c05() const;
    virtual bool c06() const;
    virtual DomainHolder* domainHolder() const = 0;

    virtual bool SupportsInterface(const Traits& itraits) const;

    char reserved0[0x78];
    VM* vm;
    char reserved1[0x50];
    Multiname* implementsInterfaces;
    uint64_t implementsInterfacesCount;
};

bool CTraits::SupportsInterface(const Traits& itraits) const
{
    VM* vm = this->vm;
    for (uint64_t i = 0; i < this->implementsInterfacesCount; ++i) {
        DomainHolder* holder = this->domainHolder();
        DomainData* data;
        if (holder)
            data = holder->data;
        else
            data = this->vm->defaultData;

        const Multiname& name = this->implementsInterfaces[i];
        ClassTraits::Traits* trait = 0;
        if (name.IsAnyType()) {
            trait = vm->anyTypeTrait;
        } else {
            ClassTraits::Traits** found = 0;
            if (data->domain)
                found = data->domain->GetClassTrait(name);
            if (!found)
                found = data->hash.Get(name);
            if (found)
                trait = *found;
        }
        if (!trait)
            continue;
        InstanceTraits::Traits* instanceTraits = trait->instanceTraits;
        if (instanceTraits == &itraits || instanceTraits->compare(itraits))
            return true;
    }
    return false;
}

} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_CTraits_SupportsInterface

// @f4 0x1420d7c60  Scaleform/gfx/as3/as3_instance.cpp:90
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_InstanceTraits_Traits_SupportsInterface()
{
    return false;
}

// @f4 0x1420d7c70  Scaleform/gfx/as3/as3_gc.h:1356
namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_SuspendGC {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class ASRefCountCollector
{
public:
    uint8_t unknown000[0xe4];
    uint8_t SuspendCnt;

    void SuspendGC(bool suspend);
};

}
}
}

void Scaleform::GFx::AS3::ASRefCountCollector::SuspendGC(bool suspend)
{
    if (suspend)
        ++SuspendCnt;
    else
        --SuspendCnt;
}
}   // namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_SuspendGC

// @f4 0x1420d7c90  Scaleform/gfx/as3/as3_movieroot.cpp:1469
namespace ns_Scaleform_GFx_AS3_MovieRoot_SuspendGC {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

struct GCState
{
    uint8_t unknown000[0xe4];
    uint8_t suspendCount;
};

struct MemContextHolder
{
    uint8_t unknown000[0x20];
    GCState* gcState;
};

class MovieRoot
{
public:
    uint8_t unknown000[0x40];
    MemContextHolder* MemContext;
    uint8_t unknown048[0x460];
};

void Scaleform_GFx_AS3_MovieRoot_SuspendGC(MovieRoot* const object, bool suspend)
{
    GCState* state = object->MemContext->gcState;
    if (suspend)
        ++state->suspendCount;
    else
        --state->suspendCount;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_SuspendGC

// @f4 0x1420d7cb0  Scaleform/gfx/as3/as3_value.cpp:331
namespace ns_Scaleform_GFx_AS3_Value_Swap {
// src: Scaleform/GFx/AS3/AS3_All.cpp
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                union Extra
                {
                    uint64_t uiValue;
                    void* pvValue;
                };

                union VU
                {
                    uint64_t auValue[2];
                    void* apvValue[2];
                };

                Value()
                {
                }

                Value(const Value& r)
                {
                    Flags = r.Flags;
                    Bonus = r.Bonus;
                    value = r.value;
                }

                Value& operator=(const Value& r)
                {
                    Flags = r.Flags;
                    Bonus = r.Bonus;
                    value = r.value;
                    return *this;
                }

                void Swap(Value& other);

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };
        }
    }
}

// src: PC_PDB_2019 0x1420d7cb0
void Scaleform::GFx::AS3::Value::Swap(Value& other)
{
    Value t = other;
    other = *this;
    *this = t;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Swap

// @f4 0x1420d7d00  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.cpp:182
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_SwapChildren {
namespace Scaleform
{
	namespace GFx
	{
		class DisplayObjectBase;

		class DisplayList
		{
		public:
			intptr_t FindDisplayIndex(const DisplayObjectBase* pchar) const;
		};

		struct DisplayObjContainer
		{
			uint8_t unk00[0xD8];
			DisplayList mDisplayList;  // D8
		};

		namespace AS3
		{
			class AvmDisplayObjContainer
			{
			public:
				bool SwapChildren(DisplayObjectBase* ch1, DisplayObjectBase* ch2);
				bool SwapChildrenAt(unsigned i1, unsigned i2);

				uint8_t unk00[0x18];
				DisplayObjContainer* pDispObj;  // 18
			};

			// src: PC_PDB_2019 0x1420d7d00
			bool AvmDisplayObjContainer::SwapChildren(DisplayObjectBase* ch1, DisplayObjectBase* ch2)
			{
				DisplayList& dl = pDispObj->mDisplayList;
				const intptr_t i1 = dl.FindDisplayIndex(ch1);
				const intptr_t i2 = dl.FindDisplayIndex(ch2);
				return SwapChildrenAt(static_cast<unsigned>(i1), static_cast<unsigned>(i2));
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_SwapChildren

// @f4 0x1420d7d60  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.cpp:190
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_SwapChildrenAt {
// src: PC_PDB_2019 0x1420d7d60 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (slot 0)
        class AvmInteractiveObjBase
        {
        public:
            virtual ~AvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        // src: PDB 1.10.155 (members, FlagMasks value, slots, SetDepth, SetCreateFrame, IsInteractiveObject,
        // CharToInteractiveObject_Unsafe, GetAvmObjImpl)
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_InteractiveObject = 0x80
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void SetAcceptAnimMoves(bool accept);

            void SetDepth(int depth) { Depth = depth; }
            void SetCreateFrame(unsigned int frame) { CreateFrame = frame; }
            bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
            InteractiveObject* CharToInteractiveObject_Unsafe();

            // the AVM object sits AvmObjOffset 32-bit words after the display object
            AvmDisplayObjBase* GetAvmObjImpl() { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset); }

            uint8_t unknown008[0x24];
            int Depth;
            unsigned int CreateFrame;
            uint8_t unknown034[0x36];
            unsigned short Flags;
            uint8_t unknown06c[0x1];
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        // src: PDB 1.10.155 (base, layout)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown070[0x20];
        };

        // src: PDB 1.10.155 (base, layout)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        // the caller has checked that this is an interactive object
        inline InteractiveObject* DisplayObjectBase::CharToInteractiveObject_Unsafe()
        {
            return static_cast<InteractiveObject*>(this);
        }

        // src: PDB 1.10.155 (members, DisplayEntry, GetCount, GetDisplayObject, SwapEntriesAtIndexes, InvalidateDepthMappings)
        class DisplayList
        {
        public:
            struct DisplayEntry
            {
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

                DisplayObjectBase* pCharacter;
                uint8_t unknown008[0x8];
            };

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
            DisplayObjectBase* GetDisplayObject(unsigned __int64 index) const { return DisplayObjectArray[index].GetDisplayObject(); }
            bool SwapEntriesAtIndexes(DisplayObjectBase* owner, unsigned __int64 first, unsigned __int64 second);

            // 1 | 2: the depth map is out of date and the list may hold foreign entries
            void InvalidateDepthMappings() { Flags |= 0x3; }

            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            uint8_t unknown018[0x12];
            unsigned char Flags;
        };

        // src: PDB 1.10.155 (base, member, GetDisplayList)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            DisplayList& GetDisplayList() { return mDisplayList; }

            DisplayList mDisplayList;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base, members, GetDispObj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                DisplayObject* GetDispObj() const { return pDispObj; }

                uint8_t unknown008[0x10];
                DisplayObject* pDispObj;
                uint8_t unknown020[0x18];
            };

            // src: PDB 1.10.155 (bases, layout, MoveBranchInPlayList)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                void MoveBranchInPlayList();

                uint8_t unknown040[0x8];
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj); forced inline, as the library declares it
            __forceinline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* object)
            {
                if (!object)
                {
                    return 0;
                }
                return static_cast<AvmInteractiveObj*>(object->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            // src: PDB 1.10.155 (bases, GetDisplayObjContainer, GetDisplayList, SwapChildrenAt)
            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                DisplayObjContainer* GetDisplayObjContainer() { return static_cast<DisplayObjContainer*>(GetDispObj()); }
                DisplayList& GetDisplayList() { return GetDisplayObjContainer()->GetDisplayList(); }

                bool SwapChildrenAt(unsigned int i1, unsigned int i2);
            };

            bool AvmDisplayObjContainer::SwapChildrenAt(unsigned int i1, unsigned int i2)
            {
                DisplayList& list = GetDisplayList();
                if (i1 >= list.GetCount())
                {
                    return false;
                }
                if (i2 >= list.GetCount())
                {
                    return false;
                }
                if (!list.SwapEntriesAtIndexes(GetDisplayObjContainer(), i1, i2))
                {
                    return false;
                }

                // a swapped child leaves the timeline's control: no frame, no depth
                DisplayObjectBase* first = list.GetDisplayObject(i1);
                DisplayObjectBase* second = list.GetDisplayObject(i2);
                if (first)
                {
                    first->SetAcceptAnimMoves(false);
                    first->SetCreateFrame(0);
                    first->SetDepth(-1);
                }
                if (second)
                {
                    second->SetAcceptAnimMoves(false);
                    second->SetCreateFrame(0);
                    second->SetDepth(-1);
                }
                list.InvalidateDepthMappings();

                if (first->IsInteractiveObject())
                {
                    ToAvmInteractiveObj(first->CharToInteractiveObject_Unsafe())->MoveBranchInPlayList();
                }
                if (second->IsInteractiveObject())
                {
                    ToAvmInteractiveObj(second->CharToInteractiveObject_Unsafe())->MoveBranchInPlayList();
                }
                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_SwapChildrenAt

// @f4 0x1420d7fa0  Scaleform/gfx/as3/as3_valuestack.h:184
namespace ns_Scaleform_GFx_AS3_VSBase_SwapTop {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value {
    unsigned int Flags;
    struct Extra { void* pWeakProxy; } Bonus;
    struct Payload {
        uintptr_t first, second;
    } value;
public:
    enum PickType { PickValue };
    Value(Value& other, PickType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.Flags = 0;
    }

    void PickUnsafe(Value& other);
};

template<class T>
inline void PrefetchObj(const T* object) {
    for (size_t offset = 0; offset < sizeof(T); offset += 32)
        _mm_prefetch(reinterpret_cast<const char*>(object) + offset, _MM_HINT_T1);
}

inline void Value::PickUnsafe(Value& other) {
    PrefetchObj(&other);
    memcpy(this, &other, sizeof(Value));
    other.Flags = 0;
}

class VSBase {
    Value* pCurrent;
    Value* pStack;
    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return pCurrent[-1]; }
public:
    void SwapTop();
};

// src: PC_PDB_2019 0x1420d7fa0
void VSBase::SwapTop() {
    Value _1(Top0(), Value::PickValue);
    Top0().PickUnsafe(Top1());
    Top1().PickUnsafe(_1);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VSBase_SwapTop

// @f4 0x1420d8010  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:64
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SwitchAS3ObjPtrType {
// src: PC_PDB_2019 0x1420d8010
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
public:
    char pad[0x20];
    mutable unsigned int RefCount; // 0x20
};

template <class T> class SPtr
{
public:
    T* GetPtr() const
    {
        if ((unsigned __int64)pObject & 1)
            return (T*)((unsigned __int64)pObject - 1);
        return pObject;
    }
    SPtr& SetPtr(T* p);
    void SetNull()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (T*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
    T* pObject;
};

namespace Instances { namespace fl_display { class DisplayObject : public RefCountBaseGC<328> {}; } }

class AvmDisplayObj
{
public:
    enum AS3ObjPtrType { ObjPtr_Raw = 0, ObjPtr_SPtr = 1 };
    void* vtbl;
    SPtr<Instances::fl_display::DisplayObject> pAS3Obj;    // +0x08
    Instances::fl_display::DisplayObject* pAS3RawPtr;      // +0x10

    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        Instances::fl_display::DisplayObject* p = pAS3RawPtr;
        if (!p)
            p = pAS3Obj.pObject;
        if ((unsigned __int64)p & 1)
            p = (Instances::fl_display::DisplayObject*)((unsigned __int64)p - 1);
        return p;
    }
    void SwitchAS3ObjPtrType(AS3ObjPtrType t);
};

void AvmDisplayObj::SwitchAS3ObjPtrType(AS3ObjPtrType t)
{
    if (t == ObjPtr_SPtr)
    {
        pAS3Obj.SetPtr(GetAS3Obj());
        pAS3RawPtr = 0;
    }
    else
    {
        pAS3RawPtr = GetAS3Obj();
        pAS3Obj.SetNull();
    }
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_SwitchAS3ObjPtrType

// @f4 0x1420d80b0  Scaleform/gfx/as3/as3_avmbutton.cpp:276
namespace ns_Scaleform_GFx_AS3_AvmButton_SwitchState {
struct OwnerData {
    uint8_t unk00[0x2c];
    int32_t unk2c;
    uint8_t unk30[0x3a];
    uint16_t flags;
};

struct AvmButton {
    uint8_t unk00[0x30];
    OwnerData* owner;
};

int Scaleform_GFx_Button_GetButtonState(int value);
void Scaleform_GFx_AS3_AvmButton_SwitchStateIntl(void* target, int value);

void Scaleform_GFx_AS3_AvmButton_SwitchState(AvmButton* context, int mouseState)
{
    OwnerData* owner = *(OwnerData**)((uint8_t*)context - 0x30);
    uint16_t flags = owner->flags;

    if (((uint8_t)(flags >> 4) & 1) != 0)
        return;
    if ((flags & 0x1000) != 0)
        return;
    if (owner->unk2c < -1)
        return;

    int result = Scaleform_GFx_Button_GetButtonState(mouseState);
    Scaleform_GFx_AS3_AvmButton_SwitchStateIntl((uint8_t*)context - 0x48, result);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_SwitchState

// @f4 0x1420d83a0  Scaleform/render/Render_Image.h:1449
void Scaleform_Render_Image_releaseTexture(void* self);

void Scaleform_Render_Image_TextureLost(void* self, int flag)
{
    if (flag == 0)
        Scaleform_Render_Image_releaseTexture(self);
}

// @f4 0x1420d83b0  Scaleform/render/Render_Image.h:1509
namespace ns_Scaleform_Render_ImageDelegate_TextureLost {
struct ImageDelegate;
struct Image;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
};


void Scaleform_Render_ImageDelegate_TextureLost(ImageDelegate* apArg1)
{
    apArg1->pImage->vf24();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_TextureLost

// @f4 0x1420d83c0  Scaleform/gfx/as3/as3_vm.h:2242
namespace ns_Scaleform_GFx_AS3_VM_Throw {
struct VM;

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    unsigned char mb0; // +0xb0
    void Throw();
};

void Scaleform_GFx_AS3_Value_Assign_AS3_All(void*);

void VM::Throw()
{
    ma8 = 1;
    Scaleform_GFx_AS3_Value_Assign_AS3_All(&mb0);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_Throw

// @f4 0x1420d83e0  Scaleform/gfx/as3/as3_vm.cpp:5856
extern unsigned char Scaleform_GFx_AS3_fl_ArgumentErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, apArg2, Scaleform_GFx_AS3_fl_ArgumentErrorTI);
}

// @f4 0x1420d83f0  Scaleform/gfx/as3/as3_vm.cpp:5806
namespace ns_Scaleform_GFx_AS3_VM_ThrowError {
extern unsigned char Scaleform_GFx_AS3_fl_ErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowError(void* apArg1, void* e)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, e, Scaleform_GFx_AS3_fl_ErrorTI);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ThrowError

// @f4 0x1420d8750  Scaleform/gfx/as3/as3_vm.cpp:5811
extern unsigned char Scaleform_GFx_AS3_fl_EvalErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowEvalError(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, apArg2, Scaleform_GFx_AS3_fl_EvalErrorTI);
}

// @f4 0x1420d8760  Scaleform/gfx/as3/as3_vm.cpp:5861
namespace ns_Scaleform_GFx_AS3_VM_ThrowMemoryError {
extern unsigned char Scaleform_GFx_AS3_fl_errors_MemoryErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowMemoryError(void* apArg1, void* e)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, e, Scaleform_GFx_AS3_fl_errors_MemoryErrorTI);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ThrowMemoryError

// @f4 0x1420d8770  Scaleform/gfx/as3/as3_tracer.cpp:5478
namespace ns_Scaleform_GFx_AS3_Tracer_ThrowMergeTypeError {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_VerifyErrorTI;

class VM
{
public:
    enum ErrorID { eMergeTypeError = 0x42c };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

private:
    friend class Tracer;
    void ThrowErrorInternal(const Error& err, const TypeInfo& type) throw();
};

struct VMHolder
{
    char pad[0x28];
    VM* vm;                         // 0x28
};

struct CallFrame
{
    char pad[0x28];
    VMHolder* holder;               // 0x28
};

class Traits;

class Tracer
{
public:
    void ThrowMergeTypeError(const Traits& to_tr, const Traits& from_tr) const;

    char pad00[0x20];
    const CallFrame* CF;            // 0x20 (reference member)
};

void Tracer::ThrowMergeTypeError(const Traits& to_tr, const Traits& from_tr) const
{
    VM& vm = *CF->holder->vm;
    vm.ThrowErrorInternal(VM::Error(VM::eMergeTypeError, vm), Scaleform_GFx_AS3_fl_VerifyErrorTI);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_ThrowMergeTypeError

// @f4 0x1420d87c0  Scaleform/gfx/as3/as3_vm.cpp:5816
extern unsigned char Scaleform_GFx_AS3_fl_RangeErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowRangeError(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, apArg2, Scaleform_GFx_AS3_fl_RangeErrorTI);
}

// @f4 0x1420d87d0  Scaleform/gfx/as3/as3_vm.cpp:5821
namespace ns_Scaleform_GFx_AS3_VM_ThrowReferenceError {
extern unsigned char Scaleform_GFx_AS3_fl_ReferenceErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowReferenceError(void* apArg1, void* e)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, e, Scaleform_GFx_AS3_fl_ReferenceErrorTI);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ThrowReferenceError

// @f4 0x1420d87e0  Scaleform/gfx/as3/as3_vm.cpp:5826
extern unsigned char Scaleform_GFx_AS3_fl_SecurityErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowSecurityError(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, apArg2, Scaleform_GFx_AS3_fl_SecurityErrorTI);
}

// @f4 0x1420d87f0  Scaleform/gfx/as3/as3_vm.cpp:5831
namespace ns_Scaleform_GFx_AS3_VM_ThrowSyntaxError {
extern unsigned char Scaleform_GFx_AS3_fl_SyntaxErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowSyntaxError(void* apArg1, void* e)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, e, Scaleform_GFx_AS3_fl_SyntaxErrorTI);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ThrowSyntaxError

// @f4 0x1420d8800  Scaleform/gfx/as3/as3_vm.cpp:5836
extern unsigned char Scaleform_GFx_AS3_fl_TypeErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowTypeError(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, apArg2, Scaleform_GFx_AS3_fl_TypeErrorTI);
}

// @f4 0x1420d8810  Scaleform/gfx/as3/as3_vm.cpp:5841
namespace ns_Scaleform_GFx_AS3_VM_ThrowURIError {
extern unsigned char Scaleform_GFx_AS3_fl_URIErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowURIError(void* apArg1, void* e)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, e, Scaleform_GFx_AS3_fl_URIErrorTI);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ThrowURIError

// @f4 0x1420d8820  Scaleform/gfx/as3/as3_vm.cpp:5851
extern unsigned char Scaleform_GFx_AS3_fl_UninitializedErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowUninitializedError(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, apArg2, Scaleform_GFx_AS3_fl_UninitializedErrorTI);
}

// @f4 0x1420d8830  Scaleform/gfx/as3/as3_vm.cpp:5846
namespace ns_Scaleform_GFx_AS3_VM_ThrowVerifyError {
extern unsigned char Scaleform_GFx_AS3_fl_VerifyErrorTI[];
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(void*, void*, void*);

void Scaleform_GFx_AS3_VM_ThrowVerifyError(void* apArg1, void* e)
{
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(apArg1, e, Scaleform_GFx_AS3_fl_VerifyErrorTI);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ThrowVerifyError

// @f4 0x1420d8840  Scaleform/gfx/as3/as3_movieroot.h:1129
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* Scaleform_GFx_AS3_ToAS3Root();
};

void* Unk::Scaleform_GFx_AS3_ToAS3Root() {
    return unk18;
}

// @f4 0x1420d8850  Scaleform/gfx/as3/as3_avmbutton.h:54
namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmButttonBase {
struct AvmButton;

struct AvmButton
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};


void* Scaleform_GFx_AS3_AvmButton_ToAvmButttonBase(AvmButton* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m48;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmButttonBase

// @f4 0x1420d8880  Scaleform/gfx/as3/as3_avmdisplayobj.h:116
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ToAvmButttonBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmDisplayObj_ToAvmButttonBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmDisplayObj_ToAvmButttonBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ToAvmButttonBase

// @f4 0x1420d8890  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:56
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmButttonBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmButttonBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmButttonBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmButttonBase

// @f4 0x1420d88b0  Scaleform/gfx/as3/as3_avminteractiveobj.h:75
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmButttonBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmButttonBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmButttonBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmButttonBase

// @f4 0x1420d88c0  Scaleform/gfx/as3/as3_avmsprite.h:99
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmButttonBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmSprite_ToAvmButttonBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmSprite_ToAvmButttonBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmButttonBase

// @f4 0x1420d88f0  Scaleform/gfx/as3/as3_avmtextfield.h:83
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmButttonBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmTextField_ToAvmButttonBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmTextField_ToAvmButttonBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmButttonBase

// @f4 0x1420d8910  Scaleform/gfx/as3/as3_avmbutton.h:56
namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmDispContainerBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmButton_ToAvmDispContainerBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmButton_ToAvmDispContainerBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmDispContainerBase

// @f4 0x1420d8930  Scaleform/gfx/as3/as3_avmdisplayobj.h:118
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ToAvmDispContainerBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmDisplayObj_ToAvmDispContainerBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmDisplayObj_ToAvmDispContainerBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ToAvmDispContainerBase

// @f4 0x1420d8940  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:58
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase_AS3_All {
struct AvmDisplayObjContainer;

struct AvmDisplayObjContainer
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};


void* Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase(AvmDisplayObjContainer* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m48;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase_AS3_All

// @f4 0x1420d8950
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase();
    char pad[0x30];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8950
    virtual void Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase_AS3_All_2

// @f4 0x1420d895c
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase_AS3_All_3 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase();
    char pad[0x40];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d895c
    virtual void Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmDispContainerBase_AS3_All_3

// @f4 0x1420d8970  Scaleform/gfx/as3/as3_avminteractiveobj.h:77
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmDispContainerBase_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmDispContainerBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmDispContainerBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmDispContainerBase_AS3_All

// @f4 0x1420d8974
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmDispContainerBase_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmDispContainerBase();
    char pad[0x30];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmDispContainerBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8974
    virtual void Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmDispContainerBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmDispContainerBase_AS3_All_2

// @f4 0x1420d8980  Scaleform/gfx/as3/as3_avmsprite.h:102
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase_AS3_All {
struct AvmSprite;

struct AvmSprite
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};


void* Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase(AvmSprite* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m48;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase_AS3_All

// @f4 0x1420d8990
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the shared conversion virtual and secondary base displacement.
struct AvmObject;
struct DisplayObject;
struct ScriptObject;

struct DisplayBinding
{
    virtual AvmObject* Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase() = 0;

    DisplayObject* displayObject;
    ScriptObject* scriptObject;
    void* movieRoot;
    void* applicationDomain;
    void* eventHandlers;
    void* scriptClass;
};

struct AvmInterface
{
    virtual AvmObject* Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase() = 0;
};

template <class Interface>
struct AvmBinding : DisplayBinding, Interface
{
    AvmBinding() {}
    virtual AvmObject* Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase();
};

template AvmBinding<AvmInterface>::AvmBinding();

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase_AS3_All_2

// @f4 0x1420d899c
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase_AS3_All_3 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase();
    char pad[0x40];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d899c
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase_AS3_All_3

// @f4 0x1420d89a8
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase_AS3_All_4 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase();
    char pad[0x48];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d89a8
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmDispContainerBase_AS3_All_4

// @f4 0x1420d89c0  Scaleform/gfx/as3/as3_avmtextfield.h:85
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase_AS3_All

// @f4 0x1420d89c4
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {
class DisplayObject;
class AvmDisplayObjBase;

namespace AS3 {
// src: PC_PDB_2019 0x1420d89c4 (AS3 unit only)
// src: reasoned from the adjacent display object conversions and secondary base offset.
class AvmDisplayObj
{
public:
    virtual AvmDisplayObjBase* Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase() = 0;

    DisplayObject* displayObject;
    class MovieRoot* root;
    class VMAppDomain* appDomain;
    class Object* asObject;
    const char* className;
    unsigned flags;
};

class AvmDisplayInterface
{
public:
    virtual AvmDisplayObjBase* Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase() = 0;
};

template <class Interface>
class AvmDisplayAdapter : public AvmDisplayObj, public Interface
{
public:
    AvmDisplayAdapter() {}
    virtual AvmDisplayObjBase* Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase();
};

template AvmDisplayAdapter<AvmDisplayInterface>::AvmDisplayAdapter();
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase_AS3_All_2

// @f4 0x1420d89d0
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase_AS3_All_3 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the secondary base adjustment and shared virtual entry.
// Only the extent of the primary object's state is known.
class PrimaryObject
{
public:
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase() = 0;

private:
    std::aligned_storage<0x48 - sizeof(void*), 8>::type state;
};

class SecondaryInterface
{
public:
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase() = 0;
};

template <class Base>
class InterfaceImplementation : public Base, public SecondaryInterface
{
public:
    InterfaceImplementation() {}
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase() override;
};

// The secondary virtual entry forwards to the primary implementation.
template InterfaceImplementation<PrimaryObject>::InterfaceImplementation();

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmDispContainerBase_AS3_All_3

// @f4 0x1420d89e0  Scaleform/gfx/as3/as3_avmdisplayobj.h:280
namespace ns_Scaleform_GFx_AS3_ToAvmDisplayObj {
struct DisplayObject
{
    uint8_t unk00[0x6d];
    uint8_t count;
};

void* Scaleform_GFx_AS3_ToAvmDisplayObj(DisplayObject* po)
{
    if (po == 0)
        return 0;

    uint64_t offset = po->count;
    return (uint8_t*)po + offset * 4;
}
}   // namespace ns_Scaleform_GFx_AS3_ToAvmDisplayObj

// @f4 0x1420d8a00  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:204
namespace ns_Scaleform_GFx_AS3_ToAvmDisplayObjContainer {
// src: PC_PDB_2019 0x1420d8a00

namespace Scaleform {
namespace GFx {

class InteractiveObject;

namespace AS3 {

class AvmInteractiveObj;

// Interface object attached to a display object; the fifth virtual slot
// hands back the AS3 wrapper bound to it.
class AvmDisplayObjBase
{
public:
    virtual void* GetInterface0();
    virtual void* GetInterface1();
    virtual void* GetInterface2();
    virtual void* GetInterface3();
    virtual void* GetInterface4();
    virtual void* GetInterface5();
};

} // namespace AS3

class DisplayObject
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
    unsigned char unk6b;
    unsigned char unk6c;
    unsigned char AvmObjIndex;  // 0x6d: which interface slot is bound
};

class InteractiveObject : public DisplayObject
{
public:
    unsigned long long unk90;
    unsigned long long unk98;
    unsigned long long unka0;
    unsigned long long unka8;
    unsigned long long unkb0;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned long long unkc8;
    unsigned long long unkd0;
};

namespace AS3 {

AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    if (!po)
        return 0;

    // The interface object lives inside the display object's interface table.
    AvmDisplayObjBase* pbase =
        (AvmDisplayObjBase*)((char*)po + (unsigned long long)po->AvmObjIndex * 4);
    void* pobj = pbase->GetInterface5();

    // Its wrapper starts 0x48 bytes into the object handed back.
    return pobj ? (AvmInteractiveObj*)((char*)pobj - 0x48) : 0;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ToAvmDisplayObjContainer

// @f4 0x1420d8a30  Scaleform/gfx/as3/as3_avminteractiveobj.h:164
namespace ns_Scaleform_GFx_AS3_ToAvmInteractiveObj {
// src: PC_PDB_2019 0x1420d8a30

namespace Scaleform {
namespace GFx {

namespace AS3 {

class AvmInteractiveObjBase;

// AVM side of a display object.
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    // Interface base of the interactive part, or null when there is none.
    virtual AvmInteractiveObjBase* GetInteractiveObjBase();

private:
    unsigned char m_pad[0x38 - 0x08];
};

// The display object base, only the AVM link is used here.
class DisplayObjectBase
{
public:
    AvmDisplayObjBase* GetAvmObj() const
    {
        return (AvmDisplayObjBase*)((unsigned int*)this + AvmObjOffset);
    }

private:
    unsigned char m_pad[0x6c];
    unsigned char AVMFlags;     // 0x6c
    unsigned char AvmObjOffset; // 0x6d
};

class InteractiveObject : public DisplayObjectBase
{
};

class AvmInteractiveObjBase
{
public:
    virtual ~AvmInteractiveObjBase();
};

class AvmInteractiveObj : public AvmDisplayObjBase,
                          public AvmInteractiveObjBase
{
public:
    unsigned char MouseOverCnt; // 0x40
    unsigned char Flags;        // 0x41
};

AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* po)
{
    if (po)
    {
        AvmInteractiveObjBase* pbase = po->GetAvmObj()->GetInteractiveObjBase();
        if (pbase)
            return static_cast<AvmInteractiveObj*>(pbase);
    }
    return 0;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ToAvmInteractiveObj

// @f4 0x1420d8a60  Scaleform/gfx/as3/as3_avmbutton.h:50
namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase_AS3_All {
struct AvmButton;

struct AvmButton
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase(AvmButton* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m38;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase_AS3_All

// @f4 0x1420d8a70
namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase();
    char pad[0x30];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8a70
    virtual void Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase_AS3_All_2

// @f4 0x1420d8a7c
namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase_AS3_All_3 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the adjacent AVM conversion methods and secondary base adjustment
class AvmPrimaryBase
{
public:
    virtual void* Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase() = 0;

    void* displayObject;
    void* scriptObject;
    void* appDomain;
    void* className;
    void* movieRoot;
    void* parent;
    void* eventHandlers;
    uintptr_t flags;
};

class AvmSecondaryBase
{
public:
    virtual void* Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase() = 0;
};

template <class Primary, class Secondary>
class AvmAdapter : public Primary, public Secondary
{
public:
    AvmAdapter() {}
    virtual void* Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase();
};

template AvmAdapter<AvmPrimaryBase, AvmSecondaryBase>::AvmAdapter();

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmInteractiveObjBase_AS3_All_3

// @f4 0x1420d8a90  Scaleform/gfx/as3/as3_avmdisplayobj.h:114
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ToAvmInteractiveObjBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmDisplayObj_ToAvmInteractiveObjBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmDisplayObj_ToAvmInteractiveObjBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ToAvmInteractiveObjBase

// @f4 0x1420d8aa0  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:52
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmInteractiveObjBase_AS3_All {
struct AvmDisplayObjContainer;

struct AvmDisplayObjContainer
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmInteractiveObjBase(AvmDisplayObjContainer* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m38;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmInteractiveObjBase_AS3_All

// @f4 0x1420d8ab0
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmInteractiveObjBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {
class AvmSpriteBase;
namespace AS3 {

struct AvmSpritePrimaryBase {
    virtual ~AvmSpritePrimaryBase();
    virtual Scaleform::GFx::AvmSpriteBase* ToAvmSpriteBase();
    char pad[0x30];
};

struct AvmSpriteSecondaryBase {
    virtual Scaleform::GFx::AvmSpriteBase* ToAvmSpriteBase();
};

class AvmSprite : public AvmSpritePrimaryBase, public AvmSpriteSecondaryBase {
public:
    // src: RTTI 0x1420d8ab0
    virtual Scaleform::GFx::AvmSpriteBase* ToAvmSpriteBase();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmInteractiveObjBase_AS3_All_2

// @f4 0x1420d8abc
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmInteractiveObjBase_AS3_All_3 {
namespace Scaleform {
namespace GFx {
class InteractiveObject {};
class Sprite : public InteractiveObject {};

class AvmSpriteBase
{
public:
    virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
};

namespace AS3 {
class AvmInteractiveObj
{
public:
    explicit AvmInteractiveObj(InteractiveObject* po);
    virtual AvmSpriteBase* ToAvmSpriteBase();

private:
    // src: reasoned layout of the primary display object and its script state
    InteractiveObject* pDispObj;
    class MovieRoot* pMovieRoot;
    class ASVM* pVM;
    class Object* pAS3Obj;
    class Class* pClass;
    class AppDomain* pAppDomain;
    class StringNode* pClassName;
    class EventHandlers* pHandlers;
};

static_assert(sizeof(AvmInteractiveObj) == 72, "Secondary sprite interface offset");

// src: PC_PDB_2019 0x1420d8abc
// The same override serves both the interactive object and the sprite interface.
class AvmSprite : public AvmInteractiveObj, public AvmSpriteBase
{
public:
    explicit AvmSprite(Sprite* po);
    virtual AvmSpriteBase* ToAvmSpriteBase() override;
};

// src: PC_PDB_2019 0x14205ed20
AvmSprite::AvmSprite(Sprite* po) : AvmInteractiveObj(po)
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmInteractiveObjBase_AS3_All_3

// @f4 0x1420d8ad0  Scaleform/gfx/as3/as3_avminteractiveobj.h:73
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmInteractiveObjBase_AS3_All {
struct AvmInteractiveObj;

struct AvmInteractiveObj
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmInteractiveObjBase(AvmInteractiveObj* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m38;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmInteractiveObjBase_AS3_All

// @f4 0x1420d8ae0
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmInteractiveObjBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {
class AvmInteractiveObjBase;
namespace AS3 {

struct AvmButtonPrimaryBase {
    virtual ~AvmButtonPrimaryBase();
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    char pad[0x30];
};

struct AvmButtonSecondaryBase {
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

class AvmButton : public AvmButtonPrimaryBase, public AvmButtonSecondaryBase {
public:
    // src: RTTI 0x1420d8ae0
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmButton>();
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmInteractiveObjBase_AS3_All_2

// @f4 0x1420d8af0  Scaleform/gfx/as3/as3_avmsprite.h:95
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase_AS3_All {
struct AvmSprite;

struct AvmSprite
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase(AvmSprite* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m38;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase_AS3_All

// @f4 0x1420d8b00
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the two virtual interfaces and the secondary base offset
struct AvmObjectInterface
{
    virtual void* Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase() = 0;
    void* displayObject;
    void* movie;
    void* scriptObject;
    void* applicationDomain;
    void* parent;
    void* eventHandlers;
};

struct AvmInteractiveInterface
{
    virtual void* Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase() = 0;
};

// The secondary interface forwards to the same override as the primary one.
template <class Interface>
struct AvmObjectImpl : AvmObjectInterface, Interface
{
    AvmObjectImpl() {}
    virtual void* Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase();
};

template AvmObjectImpl<AvmInteractiveInterface>::AvmObjectImpl();

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase_AS3_All_2

// @f4 0x1420d8b0c
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase_AS3_All_3 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase();
    char pad[0x40];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8b0c
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase_AS3_All_3

// @f4 0x1420d8b18
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase_AS3_All_4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x1420d8b18
// The neighbouring AVM conversions and the adjustment identify a secondary
// interface. Only the extent of the primary object is known here.
struct AvmPrimary
{
    virtual void* Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase() = 0;
    std::aligned_storage<0x50 - sizeof(void*), 8>::type displayState;
};

struct AvmInterface
{
    virtual void* Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase() = 0;
};

// src: reasoned from the shared override on both interfaces.
// Q14: Instantiate the constructor to emit the secondary virtual entry.
template <class Interface>
struct AvmImplementation : AvmPrimary, Interface
{
    AvmImplementation() {}
    virtual void* Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase();
};

template AvmImplementation<AvmInterface>::AvmImplementation();

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmInteractiveObjBase_AS3_All_4

// @f4 0x1420d8b30  Scaleform/gfx/as3/as3_avmtextfield.h:79
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmInteractiveObjBase_AS3_All {
struct AvmTextField;

struct AvmTextField
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* Scaleform_GFx_AS3_AvmTextField_ToAvmInteractiveObjBase(AvmTextField* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m38;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmInteractiveObjBase_AS3_All

// @f4 0x1420d8b40
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmInteractiveObjBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {

class AvmInteractiveObjBase;
class DisplayObject;

class AvmSpriteBase {
public:
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
};

namespace AS3 {

class VMAppDomain;
class MovieRoot;

// src: reasoned layout of the primary display container base.
class AvmDisplayObjContainer {
public:
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;

    DisplayObject* displayObject;
    void* scriptObject;
    void* collectibleObject;
    const char* className;
    VMAppDomain* appDomain;
    MovieRoot* movieRoot;
};

// src: PC_PDB_2019 0x1420d8b40
// The secondary AvmSpriteBase interface shares the display container override.
class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase {
public:
    template <class T>
    explicit AvmSprite(T* po) { displayObject = po; }
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

template AvmSprite::AvmSprite(DisplayObject* po);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmInteractiveObjBase_AS3_All_2

// @f4 0x1420d8b4c
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmInteractiveObjBase_AS3_All_3 {
namespace Scaleform {
namespace GFx {
class AvmInteractiveObjBase;
namespace AS3 {

struct AvmSpritePrimaryBase {
    virtual ~AvmSpritePrimaryBase();
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
    char pad[0x40];
};

struct AvmSpriteSecondaryBase {
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

class AvmSprite : public AvmSpritePrimaryBase, public AvmSpriteSecondaryBase {
public:
    // src: RTTI 0x1420d8b4c
    virtual Scaleform::GFx::AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmInteractiveObjBase_AS3_All_3

// @f4 0x1420d8b60  Scaleform/gfx/as3/as3_avmsprite.h:261
namespace ns_Scaleform_GFx_AS3_ToAvmSprite {
// The Scaleform display-object and AS3 sprite types are not in the shared headers yet (the pack carries no include/
// for them), so the parts this unit touches are declared here. Everything else stays opaque.

namespace Scaleform
{
namespace GFx
{
// A display object that carries an AS3 sprite slot number in its header.
class InteractiveObject
{
public:
    uint8_t m_displayObject[0x6d];   // 0x00: the DisplayObject part of the object
    uint8_t m_avmSlot;               // 0x6d: the slot of this object's AS3 sprite
};

namespace AS3
{
class AvmSprite;

// One entry of the AS3 sprite table.
struct AvmSlot
{
    uint32_t m_value;   // 0x00
};

AvmSprite* ToAvmSprite(InteractiveObject* po);
}
}
}

// src: PC_PDB_2019 0x1420d8b60
Scaleform::GFx::AS3::AvmSprite* Scaleform::GFx::AS3::ToAvmSprite(Scaleform::GFx::InteractiveObject* po)
{
    return reinterpret_cast<AvmSprite*>(reinterpret_cast<AvmSlot*>(po) + po->m_avmSlot);
}
}   // namespace ns_Scaleform_GFx_AS3_ToAvmSprite

// @f4 0x1420d8b70  Scaleform/gfx/as3/as3_avmbutton.h:53
namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase_AS3_All

// @f4 0x1420d8b74
namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase();
    char pad[0x30];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8b74
    virtual void Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase_AS3_All_2

// @f4 0x1420d8b80
namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase_AS3_All_3 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase();
    char pad[0x40];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8b80
    virtual void Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmSpriteBase_AS3_All_3

// @f4 0x1420d8b90  Scaleform/gfx/as3/as3_avmdisplayobj.h:115
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ToAvmSpriteBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmDisplayObj_ToAvmSpriteBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmDisplayObj_ToAvmSpriteBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ToAvmSpriteBase

// @f4 0x1420d8ba0  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:55
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase_AS3_All

// @f4 0x1420d8ba4
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the adjacent AVM base conversions and the secondary interface offset
class AvmSpriteBase;

struct AvmDisplayInterface
{
    virtual AvmSpriteBase* Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase() = 0;
    class DisplayObject* displayObject;
    class MovieImpl* movie;
    class Object* scriptObject;
    class AppDomain* appDomain;
    class StringNode* className;
    class EventDispatcher* dispatcher;
};

struct AvmInteractiveInterface
{
    virtual AvmSpriteBase* Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase() = 0;
};

// The secondary interface shares the conversion with the display interface.
template <class Interface>
struct AvmInteractiveAdapter : AvmDisplayInterface, Interface
{
    AvmInteractiveAdapter() {}
    virtual AvmSpriteBase* Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase() override;
};

template AvmInteractiveAdapter<AvmInteractiveInterface>::AvmInteractiveAdapter();

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase_AS3_All_2

// @f4 0x1420d8bb0
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase_AS3_All_3 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the adjacent display object conversions and secondary base adjustment
class AvmDisplayObjBase;

class DisplayObjectAdapter
{
public:
    virtual AvmDisplayObjBase* Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase() = 0;

private:
    // Only the extent of the adapter state is known.
    std::aligned_storage<0x40, 8>::type adapterState;
};

class DisplayObjectInterface
{
public:
    virtual AvmDisplayObjBase* Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase() = 0;
};

// The secondary interface forwards to the same override as the primary base.
template <class Interface>
class AvmAdapter : public DisplayObjectAdapter, public Interface
{
public:
    AvmAdapter() {}
    virtual AvmDisplayObjBase* Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase();
};

template AvmAdapter<DisplayObjectInterface>::AvmAdapter();

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmSpriteBase_AS3_All_3

// @f4 0x1420d8bc0  Scaleform/gfx/as3/as3_avminteractiveobj.h:74
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmSpriteBase_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmSpriteBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmSpriteBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmSpriteBase_AS3_All

// @f4 0x1420d8bc4
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmSpriteBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {
class AvmTextFieldBase;
namespace AS3 {

struct AvmButtonPrimaryBase {
    virtual ~AvmButtonPrimaryBase();
    virtual Scaleform::GFx::AvmTextFieldBase* ToAvmTextFieldBase();
    char pad[0x30];
};

struct AvmButtonSecondaryBase {
    virtual Scaleform::GFx::AvmTextFieldBase* ToAvmTextFieldBase();
};

class AvmButton : public AvmButtonPrimaryBase, public AvmButtonSecondaryBase {
public:
    // src: RTTI 0x1420d8bc4
    virtual Scaleform::GFx::AvmTextFieldBase* ToAvmTextFieldBase();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::AS3::AvmButton>();
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmSpriteBase_AS3_All_2

// @f4 0x1420d8bd0  Scaleform/gfx/as3/as3_avmsprite.h:98
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase_AS3_All {
struct AvmSprite;

struct AvmSprite
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};


void* Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase(AvmSprite* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m50;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase_AS3_All

// @f4 0x1420d8be0
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase();
    char pad[0x30];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8be0
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase_AS3_All_2

// @f4 0x1420d8bec
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase_AS3_All_3 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase();
    char pad[0x40];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8bec
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase_AS3_All_3

// @f4 0x1420d8bf8
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase_AS3_All_4 {
namespace Scaleform {
namespace GFx {
class AvmTextFieldBase
{
public:
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase() = 0;
};

namespace AS3 {
// src: reasoned from the adjacent ToAvmTextFieldBase overrides.
// Only the extent of the primary base is known here.
class AvmInteractiveObj
{
public:
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase() = 0;

private:
    void* displayObject;
    void* scriptObject;
    void* movieRoot;
    void* appDomain;
    void* className;
    void* loaderInfo;
    void* eventHandlers;
    void* focusHandler;
    void* mouseHandler;
};

template <class Base>
class AvmTextField : public Base, public AvmTextFieldBase
{
public:
    AvmTextField() {}
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase();
};

// The secondary interface shares the primary virtual override.
template AvmTextField<AvmInteractiveObj>::AvmTextField();
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmSpriteBase_AS3_All_4

// @f4 0x1420d8c10  Scaleform/gfx/as3/as3_avmtextfield.h:82
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase_AS3_All

// @f4 0x1420d8c14
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase();
    char pad[0x30];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8c14
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase_AS3_All_2

// @f4 0x1420d8c20
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase_AS3_All_3 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase();
    char pad[0x40];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8c20
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmSpriteBase_AS3_All_3

// @f4 0x1420d8c30  Scaleform/gfx/as3/as3_avmbutton.h:55
namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase_AS3_All

// @f4 0x1420d8c34
namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {
class DisplayObject;
class AvmTextFieldBase;

// src: reasoned from the adjacent display object conversion methods.
class AvmInteractiveObjBase
{
public:
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase() = 0;
};

namespace AS3 {
class Object;
class MovieRoot;

class AvmDisplayObj
{
public:
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase() = 0;

    DisplayObject* displayObject;
    Object* scriptObject;
    MovieRoot* movieRoot;
    AvmDisplayObj* parent;
    AvmDisplayObj* previous;
    AvmDisplayObj* next;
};

// src: reasoned from the secondary interface adjustment at 0x1420d8c34.
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
    template <class T>
    explicit AvmInteractiveObj(T* object)
    {
        displayObject = object;
    }

    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase();
};

template AvmInteractiveObj::AvmInteractiveObj(DisplayObject*);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase_AS3_All_2

// @f4 0x1420d8c40
namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase_AS3_All_3 {
namespace Scaleform {
namespace GFx {
class AvmTextFieldBase;

namespace AS3 {
// src: reasoned from the adjacent display object conversions and secondary base offset.
// The PC_PDB_2019 0x1420d8c40 hint for ToAvmSprite conflicts with its registered address.
class AvmObjectBase
{
public:
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase() = 0;

    void* displayObject;
    void* as3Object;
    void* movieRoot;
    void* prototype;
    void* parent;
    void* eventHandlers;
    void* scriptObject;
    void* binding;
};

class AvmObjectInterface
{
public:
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase() = 0;
};

// src: reasoned. The secondary interface forwards to the primary virtual override.
template <class Interface>
class AvmObject : public AvmObjectBase, public Interface
{
public:
    AvmObject() {}
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase();
};

template AvmObject<AvmObjectInterface>::AvmObject();
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ToAvmTextFieldBase_AS3_All_3

// @f4 0x1420d8c50  Scaleform/gfx/as3/as3_avmdisplayobj.h:117
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ToAvmTextFieldBase {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmDisplayObj_ToAvmTextFieldBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmDisplayObj_ToAvmTextFieldBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ToAvmTextFieldBase

// @f4 0x1420d8c60  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:57
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmTextFieldBase_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmTextFieldBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmTextFieldBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmTextFieldBase_AS3_All

// @f4 0x1420d8c64
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmTextFieldBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {

class DisplayObject;
class AvmTextFieldBase;

// src: reasoned from the secondary display object interface
class AvmDisplayObjBase
{
public:
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
};

namespace AS3 {

// src: reasoned primary base layout from the secondary interface offset
class DisplayObjectState
{
public:
    virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;

    DisplayObject* displayObject;
    class Object* scriptObject;
    class MovieRoot* movieRoot;
    class VMAppDomain* domain;
    class Class* scriptClass;
    class EventHandlers* handlers;
};

// src: PC_PDB_2019 0x1420d8c64
// Both interfaces dispatch to the same override through different base pointers.
class AvmDisplayObj : public DisplayObjectState, public AvmDisplayObjBase
{
public:
    AvmDisplayObj(DisplayObject* po);
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

AvmDisplayObj::AvmDisplayObj(DisplayObject* po) : DisplayObjectState()
{
    displayObject = po;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmTextFieldBase_AS3_All_2

// @f4 0x1420d8c70
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmTextFieldBase_AS3_All_3 {
namespace Scaleform {
namespace GFx {
    class DisplayObject;
    class AvmTextFieldBase;

    namespace AS3 {
        // src: reasoned from the primary and secondary virtual entries.
        class DisplayObjectPrimary
        {
        public:
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            std::aligned_storage<0x40, 8>::type state;
        };

        class DisplayObjectInterface
        {
        public:
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
        };

        // src: PC_PDB_2019 0x1420d8c70
        class AvmDisplayObj : public DisplayObjectPrimary, public DisplayObjectInterface
        {
        public:
            template <class T>
            explicit AvmDisplayObj(T*) {}
            virtual AvmTextFieldBase* ToAvmTextFieldBase();
        };

        // Instantiate the virtual tables and the secondary interface thunk.
        template AvmDisplayObj::AvmDisplayObj(DisplayObject* po);
    }
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ToAvmTextFieldBase_AS3_All_3

// @f4 0x1420d8c80  Scaleform/gfx/as3/as3_avminteractiveobj.h:76
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmTextFieldBase_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmTextFieldBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmTextFieldBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmTextFieldBase_AS3_All

// @f4 0x1420d8c84
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmTextFieldBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the neighboring AVM conversion methods and the secondary base offset.
class AvmTextFieldBase;
class AvmDisplayInterface
{
public:
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmTextFieldBase() = 0;

    void* displayObject;
    void* scriptObject;
    void* scriptClass;
    void* applicationDomain;
    void* className;
    void* eventHandlers;
};

class AvmInteractiveInterface
{
public:
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmTextFieldBase() = 0;
};

// The same conversion is available through both interfaces.
template <class Interface>
class AvmDisplayAdapter : public AvmDisplayInterface, public Interface
{
public:
    AvmDisplayAdapter() {}
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmTextFieldBase();
};

template AvmDisplayAdapter<AvmInteractiveInterface>::AvmDisplayAdapter();

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ToAvmTextFieldBase_AS3_All_2

// @f4 0x1420d8c90  Scaleform/gfx/as3/as3_avmsprite.h:100
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase_AS3_All {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase();
};

int BGSActionData::Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase_AS3_All

// @f4 0x1420d8c94
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase_AS3_All_2 {
namespace Scaleform {
namespace GFx {
class AvmTextFieldBase;
class DisplayObject;

namespace AS3 {
class VMAppDomain;
class MovieRoot;
namespace Instances { namespace fl_display { class DisplayObject; } }

// src: reasoned partial layout from the secondary base displacement and display object accessors
struct DisplayObjectBinding
{
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase() = 0;

    DisplayObject* displayObject;
    Instances::fl_display::DisplayObject* scriptObject;
    VMAppDomain* appDomain;
    MovieRoot* movieRoot;
    const char* className;
    unsigned flags;
};

struct TextFieldInterface
{
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase() = 0;
};

// src: reasoned from the adjacent text field conversions and secondary virtual entry
template <class Interface>
struct DisplayBinding : DisplayObjectBinding, Interface
{
    DisplayBinding() {}
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase();
};

template DisplayBinding<TextFieldInterface>::DisplayBinding();
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase_AS3_All_2

// @f4 0x1420d8ca0
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase_AS3_All_3 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase();
    char pad[0x40];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8ca0
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase_AS3_All_3

// @f4 0x1420d8cac
namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase_AS3_All_4 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase();
    char pad[0x48];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8cac
    virtual void Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ToAvmTextFieldBase_AS3_All_4

// @f4 0x1420d8cc0  Scaleform/gfx/as3/as3_avmtextfield.h:84
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase_AS3_All {
struct AvmTextField;

struct AvmTextField
{
    uint8_t pad0[0x48];
    unsigned char m48; // +0x48
};


void* Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase(AvmTextField* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m48;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase_AS3_All

// @f4 0x1420d8cd0
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase_AS3_All_2 {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase();
    char pad[0x30];
};

struct ThunkSecondaryBase {
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase();
};

class ThunkOwner : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: REASONED 0x1420d8cd0
    virtual void Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ThunkOwner>();
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase_AS3_All_2

// @f4 0x1420d8cdc
namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase_AS3_All_3 {
namespace Scaleform {
namespace GFx {
class InteractiveObject;
class AvmTextFieldBase;

namespace AS3 {

// src: Reasoned from the adjacent AvmDisplayObj conversions and the secondary interface offset.
// The primary base layout is inferred. Only its size is known here.
class DisplayObjectBinding
{
public:
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase() = 0;

    InteractiveObject* po;
    void* asObject;
    void* appDomain;
    void* className;
    void* eventHandlers;
    void* parent;
    void* movieRoot;
    uint32_t flags;
    uint32_t refCount;
};

class DisplayObjectInterface
{
public:
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase() = 0;
};

// src: PC_PDB_2019 0x1420d8cdc (the suggested free function is bound elsewhere)
// The secondary interface shares the primary override.
template <class Object>
class InteractiveBinding : public DisplayObjectBinding, public DisplayObjectInterface
{
public:
    explicit InteractiveBinding(Object* object) { po = object; }
    virtual AvmTextFieldBase* Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase();
};

template InteractiveBinding<InteractiveObject>::InteractiveBinding(InteractiveObject*);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ToAvmTextFieldBase_AS3_All_3

// @f4 0x1420d8d00  Scaleform/gfx/as3/as3_value.h:1245
unsigned char Scaleform_GFx_AS3_Value_Convert2Boolean(void*);
void Scaleform_GFx_AS3_Value_SetBool(void*, int);

void Scaleform_GFx_AS3_Value_ToBooleanValue(void* apArg1)
{
    Scaleform_GFx_AS3_Value_SetBool(apArg1, Scaleform_GFx_AS3_Value_Convert2Boolean(apArg1));
}

// @f4 0x1420d8d80  Scaleform/gfx/as3/as3_value.cpp:1168
namespace ns_Scaleform_GFx_AS3_Value_ToInt32Value {
struct Object2
{
    unsigned char m0;
};

unsigned char* Scaleform_GFx_AS3_Value_Convert2Int32(void*, unsigned char*, int*);
void Scaleform_GFx_AS3_Value_SetSInt32(void*, int);

void* Scaleform_GFx_AS3_Value_ToInt32Value(void* apArg1, Object2* apArg2)
{
    Object2* res = apArg2;
    unsigned char cr;
    int r;
    if (*Scaleform_GFx_AS3_Value_Convert2Int32(apArg1, &cr, &r) != 0)
    {
        Scaleform_GFx_AS3_Value_SetSInt32(apArg1, r);
        res->m0 = 1;
        return res;
    }
    res->m0 = 0;
    return res;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ToInt32Value

// @f4 0x1420d8de0  Scaleform/gfx/as3/as3_value.cpp:465
namespace ns_Scaleform_GFx_AS3_Value_ToNumberValue {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Convert2NumberInline(void*, void*, void*);
void Scaleform_GFx_AS3_Value_SetNumber(void*, double);

void* Scaleform_GFx_AS3_Value_ToNumberValue(void* apArg1, Object* apArg2)
{
    double result;
    unsigned char tmp2;
    apArg2->m0 = 1;
    Scaleform_GFx_AS3_Value_Convert2NumberInline(apArg1, &tmp2, &result);
    if (tmp2 != 0)
    {
        Scaleform_GFx_AS3_Value_SetNumber(apArg1, result);
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ToNumberValue

// @f4 0x1420d8e40  Scaleform/gfx/as3/as3_value.h:1293
namespace ns_Scaleform_GFx_AS3_Value_ToNumberValueInline {
namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY(); // src: PC_PDB_2019 0x1421ae900
double POSITIVE_ZERO();     // src: PC_PDB_2019 0x1421ae940
}

namespace AS3
{
class CheckResult // src: PC_PDB_2019 0x1420d8e40
{
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value // src: PC_PDB_2019 0x1420d8e40
{
public:
    CheckResult ToNumberValueInline();
    void SetNumber(double number); // src: PC_PDB_2019 0x1420d0e90

private:
    enum KindType // src: PC_PDB_2019 0x1420873d0
    {
        // src: reasoned from the numeric conversion for each kind.
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kKindMask = 0x1f
    };

    union Extra // src: PC_PDB_2019 0x1420d8e40
    {
        void* pointer; // src: reasoned from the eight-byte auxiliary storage.
    };

    union VU // src: PC_PDB_2019 0x1420d8e40
    {
        // src: reasoned from the scalar loads for the numeric conversions.
        bool boolean;
        int integer;
        unsigned int unsignedInteger;
        double number;
        // src: reasoned from the size of the value payload.
        struct
        {
            void* first;
            void* second;
        } pointers;
    };

    CheckResult Convert2NumberInternal(double& number, KindType kind) const; // src: PC_PDB_2019 0x1420873d0

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x1420d8e40
CheckResult Value::ToNumberValueInline()
{
    const KindType kind = static_cast<KindType>(Flags & kKindMask);
    CheckResult result(true);
    double number;
    bool converted = true;

    switch (kind)
    {
    case kUndefined:
        number = NumberUtil::POSITIVE_INFINITY();
        break;
    case kBoolean:
        number = value.boolean ? 1.0 : NumberUtil::POSITIVE_ZERO();
        break;
    case kInt:
        number = value.integer;
        break;
    case kUInt:
        number = value.unsignedInteger;
        break;
    case kNumber:
        number = value.number;
        break;
    default:
    {
        const CheckResult conversion = Convert2NumberInternal(number, kind);
        converted = conversion;
        break;
    }
    }

    if (converted)
        SetNumber(number);
    else
        result = CheckResult(false);
    return result;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ToNumberValueInline

// @f4 0x1420d9600  Scaleform/gfx/as3/as3_value.cpp:1181
namespace ns_Scaleform_GFx_AS3_Value_ToUInt32Value {
uint8_t* Scaleform_GFx_AS3_Value_Convert2UInt32(void* context, void* output, void* scratch);
void Scaleform_GFx_AS3_Value_SetUInt32(void* context, uint32_t value);

uint8_t* Scaleform_GFx_AS3_Value_ToUInt32Value(void* context, uint8_t* result)
{
    *result = 1;
    uint32_t r;
    uint8_t status;
    uint8_t* ret = Scaleform_GFx_AS3_Value_Convert2UInt32(context, &status, &r);
    if (*ret != 0)
        Scaleform_GFx_AS3_Value_SetUInt32(context, r);
    else
        *result = 0;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ToUInt32Value

// @f4 0x1420d9660  Scaleform/gfx/as3/as3_vm.cpp:1178
namespace ns_Scaleform_GFx_AS3_XMLSupport_ToXMLString {
struct CheckResult
{
    bool Result;
};

CheckResult* Scaleform_GFx_AS3_XMLSupport_ToXMLString(int vm, CheckResult& v)
{
    v.Result = false;
    return &v;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLSupport_ToXMLString

// @f4 0x1420d9a00  Scaleform/gfx/as3/as3_tracer.cpp:4998
namespace ns_Scaleform_GFx_AS3_Tracer_TraceBlock {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Result;
};

namespace Abc {
class Code {
public:
    enum OpCode { op_nop };
};
}

namespace TR {
class State {
public:
    void exec_opcode(Abc::Code::OpCode op, unsigned __int64& pos);
};

class Block {
public:
    Block* pPrev;
    Block* pNext;
    unsigned long IsInitialized : 1;
    unsigned long Type;
    State* pState;
    unsigned __int64 From;
    unsigned __int64 CurOpStackSize;
};
}

struct ExceptionHolder {
    char pad[0xa8];
    bool HasException;
};
struct CallFrameOwner {
    char pad[0x28];
    ExceptionHolder* pVM;
};
class CallFrame {
public:
    char pad[0x28];
    CallFrameOwner* pOwner;
};

class FlashUI {
public:
    virtual ~FlashUI();
    char pad[8];
};

struct BlockList {
    TR::Block* pLast;
    TR::Block* pFirst;
};

class Tracer : public FlashUI {
public:
    void TraceBlock(unsigned __int64 bcp, const TR::Block& initBlock);
    CheckResult MergeBlock(TR::Block& to, const TR::Block& from);
    void InitializeBlock(TR::Block& block, const TR::Block& from);

private:
    void SkipDeadCode(unsigned __int64& bcp);
    void RegisterOrigOpCode(unsigned __int64 bcp);
    bool SubstituteOpCode(Abc::Code::OpCode op, unsigned __int64& bcp, TR::State& state);

    __forceinline TR::Block* FindBlock(unsigned __int64 bcp)
    {
        TR::Block* block = Blocks.pLast;
        while (block && bcp < block->From)
            block = block->pPrev;
        return block;
    }

    bool Done;
    void* Heap;
    const CallFrame& CF;
    void* MI;
    unsigned __int64 CurrOffset;
    char BCode[16];
    const unsigned char* pCode;
    const unsigned __int64 CodeEnd;
    unsigned __int64 PrintOffset;
    TR::Block* CurrBlock;
    char Arrays[0xa0];
    BlockList Blocks;
};

// src: PC_PDB_2019 0x1420d9a00
void Tracer::TraceBlock(unsigned __int64 bcp, const TR::Block& initBlock)
{
    TR::Block* block = FindBlock(bcp);
    CurrBlock = block;
    if (block->IsInitialized) {
        if (block != &initBlock) {
            if (!MergeBlock(*block, initBlock).Result)
                return;
        }
    } else {
        InitializeBlock(*block, initBlock);
    }

    while (bcp < CodeEnd) {
        if (CF.pOwner->pVM->HasException)
            return;

        TR::Block* prev = CurrBlock;
        block = FindBlock(bcp);
        if (block && block->From == bcp) {
            CurrBlock = block;
            if (block->IsInitialized) {
                if (block != prev) {
                    if (!MergeBlock(*block, *prev).Result)
                        return;
                }
            } else {
                InitializeBlock(*block, *prev);
            }
        }

        SkipDeadCode(bcp);
        if (bcp >= CodeEnd)
            return;
        RegisterOrigOpCode(bcp);
        unsigned char code = pCode[bcp];
        ++bcp;
        TR::State* state = CurrBlock->pState;
        Abc::Code::OpCode op = static_cast<Abc::Code::OpCode>(code);
        if (!SubstituteOpCode(op, bcp, *state)) {
            if (CF.pOwner->pVM->HasException)
                return;
            CurrBlock->pState->exec_opcode(op, bcp);
        }
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_TraceBlock

// @f4 0x1420d9c30  Scaleform/render/Render_Matrix2x4.h:536
void Scaleform_Render_Matrix2x4_float_TransformByInverse_AS3_All_2(void*, void*);

void* Scaleform_Render_Matrix2x4_float_TransformByInverse_AS3_All(void* apArg1, void* apArg2)
{
    Scaleform_Render_Matrix2x4_float_TransformByInverse_AS3_All_2(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1420d9c50  Scaleform/render/Render_Matrix2x4.h:899
namespace ns_Scaleform_Render_Matrix2x4_float_TransformByInverse_AS3_All_2 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point
{
public:
    T x;
    T y;
};

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    // Sets this matrix to the inverse of m.
    void SetInverse(const Matrix2x4& m);

    void Invert()
    {
        Matrix2x4 m(*this);
        SetInverse(m);
    }

    Matrix2x4 GetInverse() const
    {
        Matrix2x4 m(*this);
        m.Invert();
        return m;
    }

    void Transform(Point<T>* result, const Point<T>& p) const
    {
        result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
        result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
    }

    // Maps p through the inverse of this matrix.
    // src: PC_PDB_2019 0x1420d9c50
    void TransformByInverse(Point<T>* result, const Point<T>& p) const
    {
        GetInverse().Transform(result, p);
    }

    T M[2][4];
};

template void Matrix2x4<float>::TransformByInverse(Point<float>* result, const Point<float>& p) const;

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_TransformByInverse_AS3_All_2

// @f4 0x1420da720  Scaleform/render/Render_Image.h:1364
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_Image_Unmap()
{
    return false;
}

// @f4 0x1420da730  Scaleform/render/Render_Image.h:1505
namespace ns_Scaleform_Render_ImageDelegate_Unmap {
struct ImageDelegate;
struct Image;

struct ImageDelegate
{
    uint8_t pad0[0x28];
    Image* pImage; // +0x28
};

struct Image
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
};


void Scaleform_Render_ImageDelegate_Unmap(ImageDelegate* apArg1)
{
    apArg1->pImage->vf18();
}
}   // namespace ns_Scaleform_Render_ImageDelegate_Unmap

// @f4 0x1420da740  Scaleform/gfx/as3/as3_vm.cpp:2057
namespace ns_Scaleform_GFx_AS3_VM_UnregisterAllAbcFiles {
struct VM;
struct Object2;

struct VM
{
    uint8_t pad0[0x9];
    unsigned char m9;
    uint8_t pada[0x2ae];
    void* m2b8;
    void* m2c0;
    unsigned __int64 m2c8;
    void UnregisterAllAbcFiles();
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x58];
    void* m60;
};

extern Object2* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_VMAbcFile_UnRegister(void*);

void VM::UnregisterAllAbcFiles()
{
    void* value = m2c0;
    unsigned char value2 = m9;
    unsigned __int64 value4 = 0;
    m9 = 1;
    unsigned __int64 cur = 0;
    if (value != 0)
    {
        do
        {
            Scaleform_GFx_AS3_VMAbcFile_UnRegister(((void**)m2b8)[cur]);
            cur = cur + 1;
        } while (cur < (unsigned __int64)value);
    }
    if ((unsigned __int64)m2c0 > value4 && (unsigned __int64)(m2c8 & -2) > value4)
    {
        void* ptr = m2b8;
        if (ptr != 0)
        {
            Object2* obj = Scaleform_Memory_pGlobalHeap;
            void** vt = (void**)obj->m0;
            ((void(*)(void*, void*))vt[0x0c])(obj, ptr);
            m2b8 = 0;
        }
        m2c8 = 0;
    }
    (&m2c0)[0] = 0;
    m9 = value2;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_UnregisterAllAbcFiles

// @f4 0x1420da800  Scaleform/gfx/as3/as3_vm.cpp:2314
namespace ns_Scaleform_GFx_AS3_VM_UnregisterGlobalObject {
// memmove import thunk (unnamed in the symbol map)
extern "C" void* memmove_2(void* dest, const void* src, unsigned __int64 count);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
        virtual void VirtualSlot13();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    template <class T, int SID>
    struct AllocatorLH
    {
        static void* Alloc(const void* pheapAddr, UPInt size)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, AllocInfo(SID));
        }
        static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        static void Construct(T* p, const T& src) { ::new (p) T(src); }
        static bool IsMovable() { return true; }
        static void Destruct(T* p) { p->~T(); }
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    struct ArrayDefaultPolicy
    {
        enum { Granularity = 4 };

        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }
        bool NeverShrinking() const { return false; }

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;
        typedef Allocator AllocatorType;

        void Reserve(const void* pheapAddr, UPInt newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
                return;
            if (newCapacity == 0)
            {
                if (Data)
                {
                    Allocator::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                UPInt gran = SizePolicy::Granularity;
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Allocator::IsMovable())
                    {
                        Data = static_cast<T*>(Allocator::Realloc(Data, sizeof(T) * newCapacity));
                    }
                    else
                    {
                        T* newData = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                        UPInt i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Allocator::Construct(&newData[i], Data[i]);
                            Allocator::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Allocator::Destruct(&Data[i]);
                        Allocator::Free(Data);
                        Data = newData;
                    }
                }
                else
                    Data = static_cast<T*>(Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity));
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                Allocator::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(this, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(this, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ~ArrayDataBase()
        {
            Allocator::DestructArray(Data, Size);
            Allocator::Free(Data);
        }

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        void Resize(UPInt newSize) { this->ResizeNoConstruct(newSize); }
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        void Clear() { Data.Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Data.Size == 1)
            {
                Clear();
            }
            else
            {
                ArrayData::AllocatorType::Destruct(Data.Data + index);
                memmove_2(Data.Data + index, Data.Data + index + 1, (Data.Size - 1 - index) * sizeof(ValueType));
                --Data.Size;
            }
        }

        ArrayData Data;
    };
}

namespace Scaleform
{
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class GlobalObject;
                }
            }

            class VM
            {
            public:
                virtual ~VM();

                void UnregisterGlobalObject(Instances::fl::GlobalObject& go);

                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                void* unk70;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                void* unkA8;
                void* unkB0;
                void* unkB8;
                void* unkC0;
                void* unkC8;
                ArrayLH<Instances::fl::GlobalObject*> GlobalObjects;
            };

            // src: PC_PDB_2019 0x1420da800
            void VM::UnregisterGlobalObject(Instances::fl::GlobalObject& go)
            {
                for (UPInt i = 0; i < GlobalObjects.GetSize(); ++i)
                {
                    if (GlobalObjects[i] == &go)
                    {
                        GlobalObjects.RemoveAt(i);
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_UnregisterGlobalObject

// @f4 0x1420da9e0  Scaleform/render/Render_Image.h:1403
namespace ns_Scaleform_Render_Image_Update_ImageUpdate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ImageUpdate;

struct Image
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct ImageUpdateSync
{
    virtual void unknown000() = 0;
    virtual void unknown008(ImageUpdate* update) = 0;
};

bool Scaleform_Render_Image_Update_ImageUpdate(Image* object, ImageUpdate* pupdate)
{
    ImageUpdateSync* pointer = (ImageUpdateSync*)object->unknown018;
    if (pointer != NULL)
    {
        pointer->unknown008(pupdate);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_Image_Update_ImageUpdate

// @f4 0x1420daa10  Scaleform/render/Render_Image.h:1393
namespace ns_Scaleform_Render_Image_Update_AS3_All {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ImageUpdateSync;

struct Image
{
    uint8_t unknown000[0x18];
    ImageUpdateSync* pUpdateSync;
    uint8_t unknown020[0x8];
};

struct ImageUpdateSync
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010(Image* object) = 0;
};

bool Scaleform_Render_Image_Update_AS3_All(Image* const object)
{
    ImageUpdateSync* sync = object->pUpdateSync;
    if (sync != NULL)
    {
        sync->unknown010(object);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_Image_Update_AS3_All

// @f4 0x1420daa40  Scaleform/render/Render_Image.h:1512
namespace ns_Scaleform_Render_ImageDelegate_Update_ImageUpdate {
struct Image {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void target();
};
struct ImageDelegate {
    char m_pad[0x28];
    Image* pImage;
};

void Scaleform_Render_ImageDelegate_Update_ImageUpdate(ImageDelegate* self) { self->pImage->target(); }
}   // namespace ns_Scaleform_Render_ImageDelegate_Update_ImageUpdate

// @f4 0x1420daa50  Scaleform/render/Render_Image.h:1511
namespace ns_Scaleform_Render_ImageDelegate_Update_AS3_All {
struct Image {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void target();
};
struct ImageDelegate {
    char m_pad[0x28];
    Image* pImage;
};

void Scaleform_Render_ImageDelegate_Update_AS3_All(ImageDelegate* self) { self->pImage->target(); }
}   // namespace ns_Scaleform_Render_ImageDelegate_Update_AS3_All

// @f4 0x1420daa60  Scaleform/gfx/as3/as3_movieroot.cpp:1523
// Does nothing (an empty override or callback).
void Scaleform_GFx_AS3_MovieRoot_Update()
{
}

// @f4 0x1420daa70  Scaleform/gfx/as3/as3_avmtextfield.cpp:212
namespace ns_Scaleform_GFx_AS3_AvmTextField_UpdateAutosizeSettings {
namespace Scaleform { namespace Render { namespace Text {
class DocView
{
public:
    enum { Flags_AutoSizeX = 1, Flags_AutoSizeY = 2, Flags_WordWrap = 8 };
    char pad00[0x148];
    unsigned char Flags;

    bool IsWordWrap() const { return (Flags & Flags_WordWrap) != 0; }
    void Scaleform_Render_Text_DocView_SetAutoSizeX();
    void Scaleform_Render_Text_DocView_SetAutoSizeY();
    void SetAutoSizeX() { Scaleform_Render_Text_DocView_SetAutoSizeX(); }
    void ClearAutoSizeX() { Flags &= ~Flags_AutoSizeX; }
    void SetAutoSizeY() { Scaleform_Render_Text_DocView_SetAutoSizeY(); }
    void ClearAutoSizeY() { Flags &= ~Flags_AutoSizeY; }
};
}}}

namespace Scaleform { namespace GFx {
class TextField
{
public:
    enum { Flags_AutoSize = 1, Flags_NeedUpdateLayout = 0x2000 };
    char pad00[0xe0];
    Render::Text::DocView* pDocument;
    char padE8[0x14];
    unsigned int Flags;

    bool IsAutoSize() const { return (Flags & Flags_AutoSize) != 0; }
    bool IsWordWrap() const { return pDocument->IsWordWrap(); }
    Render::Text::DocView* GetDocument() const { return pDocument; }
    void SetNeedUpdateLayoutFlag() { Flags |= Flags_NeedUpdateLayout; }
    void SetDirtyFlag();
};

namespace AS3 {
class AvmTextField
{
public:
    char pad00[0x18];
    TextField* pDispObj;

    TextField* GetTextField() const { return pDispObj; }
    void UpdateAutosizeSettings();
};

// src: PC_PDB_2019 0x1420daa70
void AvmTextField::UpdateAutosizeSettings()
{
    TextField* ptxtDisp = GetTextField();
    const bool autoSizeByX = (ptxtDisp->IsAutoSize() && !ptxtDisp->IsWordWrap());
    const bool autoSizeByY = (ptxtDisp->IsAutoSize());
    if (autoSizeByX)
        ptxtDisp->GetDocument()->SetAutoSizeX();
    else
        ptxtDisp->GetDocument()->ClearAutoSizeX();
    if (autoSizeByY)
        ptxtDisp->GetDocument()->SetAutoSizeY();
    else
        ptxtDisp->GetDocument()->ClearAutoSizeY();
    ptxtDisp->SetNeedUpdateLayoutFlag();
    ptxtDisp->SetDirtyFlag();
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_UpdateAutosizeSettings

// @f4 0x1420dab00  Scaleform/gfx/as3/as3_tracer.cpp:4587
namespace ns_Scaleform_GFx_AS3_Tracer_UpdateBlock {
namespace Scaleform {
class MemoryHeap;
struct StringDataPtr { const char* pStr; size_t Size; };
struct ArrayDefaultPolicy;
template<class T, int Stat, class Policy> class ArrayDH {
    T* Data;
    size_t Size, Capacity;
    MemoryHeap* pHeap;
};
template<class T, int Stat, class Policy> class ArrayDH_POD {
    T* Data;
    size_t Size, Capacity;
    MemoryHeap* pHeap;
};
template<class T, class Base> struct List {
    T* pLast;
    T* pFirst;
    T* GetLast() const { return pLast; }
};

namespace GFx { namespace AS3 {
class CheckResult {
    bool Result;
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};
namespace TR {
class State;
class Block {
public:
    Block* pPrev;
    Block* pNext;
    unsigned Flags;
    State* pState;
    size_t From;
    size_t GetFrom() const { return From; }
    bool IsInitializedBlock() const { return (Flags & 1) != 0; }
};
}

class FlashUI { unsigned char state[16]; };
class CallFrame;
class MethodInfo;
template<class T> class SPtr;
namespace InstanceTraits { namespace fl { class Catch; }}
class Tracer : public FlashUI {
    bool Done;
    MemoryHeap* Heap;
    const CallFrame& CF;
    MethodInfo& MI;
    size_t CurrOffset;
    const StringDataPtr BCode;
    const unsigned char* pCode;
    const size_t CodeEnd;
    size_t PrintOffset;
    TR::Block* CurrBlock;
    ArrayDH_POD<size_t, 328, ArrayDefaultPolicy> OrigOpcodePos, NewOpcodePos;
    struct Recalculate;
    ArrayDH_POD<Recalculate, 328, ArrayDefaultPolicy> PosToRecalculate;
    ArrayDH_POD<size_t, 328, ArrayDefaultPolicy> Orig2newPosMap;
    ArrayDH<TR::State*, 328, ArrayDefaultPolicy> States;
    List<TR::Block, TR::Block> Blocks;
    ArrayDH<SPtr<InstanceTraits::fl::Catch>, 2, ArrayDefaultPolicy> CatchTraits;

    // Q14: Keep the backward search separate from the exact-offset check.
    TR::Block* FindAtOrBefore(size_t bcp) const {
        TR::Block* block = Blocks.GetLast();
        while (block && bcp < block->GetFrom())
            block = block->pPrev;
        return block;
    }
    CheckResult UpdateBlock(size_t bcp);
public:
    CheckResult MergeBlock(TR::Block&, const TR::Block&);
    void InitializeBlock(TR::Block&, const TR::Block&);
};

// src: PC_PDB_2019 0x1420dab00
CheckResult Tracer::UpdateBlock(size_t bcp) {
    TR::Block* previous = CurrBlock;
    TR::Block* block = FindAtOrBefore(bcp);

    if (block && block->GetFrom() == bcp) {
        CurrBlock = block;
        if (block->IsInitializedBlock()) {
            if (block != previous && !MergeBlock(*block, *previous))
                return false;
        } else {
            InitializeBlock(*block, *previous);
        }
    }
    return true;
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_UpdateBlock

// @f4 0x1420dab90  Scaleform/gfx/as3/as3_avmtextfield.h:167
// Always false (a trivial override).
bool Scaleform_GFx_AS3_AvmTextField_UpdateTextFromVariable()
{
    return false;
}

// @f4 0x1420daba0  Scaleform/gfx/as3/as3_traits.cpp:1150
namespace ns_Scaleform_GFx_AS3_Traits_UpdateVT4IM {
// src: PC_PDB_2019 0x1420daba0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member and method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        struct ASStringNode;
        class ASString;

        namespace AS3
        {
            class Value;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class, base, member RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class VM;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind and IsInterface, GetIsInterface); the members after them are gaps
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        bool GetIsInterface() const { return IsInterface; }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        unsigned char unknown030[0x40];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member PublicNamespace, GetPublicNamespace); the rest is gaps
            class VM
            {
            public:
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

            private:
                unsigned char unknown000[0x1a8];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x120];
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, the binding type, GetBindingType, GetAValueInd, GetNamespace)
            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0,
                    BT_ValueArray,
                    BT_Value,
                    BT_ObjectAS,
                    BT_ObjectCpp,
                    BT_Boolean,
                    BT_Int,
                    BT_UInt,
                    BT_Number,
                    BT_String,
                    BT_ConstChar,
                    BT_Code,
                    BT_Get,
                    BT_Set,
                    BT_GetSet
                };

                BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
                AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(ValueInd); }
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, the virtual method table of a traits; SetMethod is called out of line)
            class VTable
            {
            public:
                void SetMethod(AbsoluteIndex ind, const Value& m, SlotInfo::BindingType dt);
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // GetPrevSlotIndex, FindSlotValues)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                const unsigned long* FindSlotValues(const ASString& name) const;

                __int64 GetPrevSlotIndex(__int64 ind) const
                {
                    if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                        return Parent->GetPrevSlotIndex(ind);

                    return VArray[ind - FirstOwnSlotNum].Prev;
                }

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class, bases, members FirstOwnSlotInd and pVM, GetVM, GetVT, UpdateVT, UpdateVT4IM)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                VTable& GetVT() const;

            private:
                void UpdateVT(const SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt);
                void UpdateVT4IM(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const Value& v, SlotInfo::BindingType bt);

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x20];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // The method table is updated for the slot of the same method that a name has under an interface's namespace
            // src: PC_PDB_2019 0x1420dacb0 (function name, parameter names)
            // @f4-second-body 0x1420dacb0
            // written after the Scaleform GFx 4.3 source
            void Traits::UpdateVT(const SlotInfo& si, const Value& v, SlotInfo::BindingType new_bt)
            {
                VTable& table = GetVT();
                AbsoluteIndex valueInd = si.GetAValueInd();
                const SlotInfo::BindingType oldType = si.GetBindingType();

                // Code is never replaced by a getter or a setter
                if (oldType == SlotInfo::BT_Code && new_bt != oldType)
                    return;

                table.SetMethod(valueInd, v, new_bt);
            }

            // When a method is registered under the public namespace it may also be an interface method: the first slot of the
            // same name that sits in an interface's namespace gets the method too
            // src: PC_PDB_2019 0x1420daba0 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            void Traits::UpdateVT4IM(const ASString& mn_name, const Instances::fl::Namespace& mn_ns, const Value& v, SlotInfo::BindingType bt)
            {
                VM& machine = GetVM();

                if (&mn_ns == &machine.GetPublicNamespace())
                {
                    const unsigned long* slotValues = FindSlotValues(mn_name);

                    for (__int64 cursor = *slotValues; cursor >= 0; cursor = GetPrevSlotIndex(cursor))
                    {
                        const AbsoluteIndex slotIndex(cursor);
                        const SlotInfo& record = GetSlotInfo(slotIndex);
                        const Instances::fl::Namespace& recordNs = record.GetNamespace();

                        if (recordNs.GetIsInterface())
                        {
                            UpdateVT(record, v, bt);
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Traits_UpdateVT4IM

// @f4 0x1420dacb0  Scaleform/gfx/as3/as3_traits.cpp:738
void* Scaleform_GFx_AS3_Traits_GetVT(void* self, const int* ref);
void Scaleform_GFx_AS3_VTable_SetMethod(void* self, __int64 hi, __int64 other, int kind);

void Scaleform_GFx_AS3_Traits_UpdateVT(void* self, const int* ref, __int64 other, int kind)
{
    void* p = Scaleform_GFx_AS3_Traits_GetVT(self, ref);
    int packed = *ref;
    __int64 hi = (__int64)packed >> 15;
    int type = (packed << 17) >> 27;
    if (type == 0xb && kind != type) {
        return;
    }
    Scaleform_GFx_AS3_VTable_SetMethod(p, hi, other, kind);
}

// @f4 0x1420dad10  Scaleform/gfx/as3/as3_avmtextfield.h:168
// Does nothing (an empty override or callback).
void Scaleform_GFx_AS3_AvmTextField_UpdateVariable()
{
}

// @f4 0x1420dad20  Scaleform/gfx/as3/as3_gc.h:615
// Stand-in object: the manipulated 2-bit state lives at offset +8.
struct StateHolder {
    void* unk00;
    uint64_t unk08;
};

// Bumps a saturating 2-bit counter held in the low bits of the state word.
void Scaleform_GFx_AS3_RefCountBaseGC_328_UpgradeGen(StateHolder* self) {
    int32_t state = (int32_t)self->unk08 & 3;
    if (state < 2) {
        self->unk08 &= ~3ULL;
        self->unk08 |= (uint64_t)((state + 1) & 3);
    }
}

// @f4 0x1420dad40  Scaleform/gfx/as3/as3_movieroot.h:980
namespace ns_Scaleform_GFx_AS3_MovieRoot_ValidateStage {
struct MovieRoot {
    char m_pad_0x0[0x460];
    unsigned char StageInvalidated;
    void ValidateStage();
};

void MovieRoot::ValidateStage() { StageInvalidated = 0; }
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ValidateStage

// @f4 0x1420dad50  Scaleform/kernel/sf_array.h:480
// A view over a byte table: the table pointer sits at offset 0.
class ByteTable {
public:
    unsigned char Scaleform_ArrayBase_ValueAt_AllocatorGH(size_t index);

    unsigned char* entries;
};

// Returns the byte at the given index in the table.
unsigned char ByteTable::Scaleform_ArrayBase_ValueAt_AllocatorGH(size_t index)
{
    return entries[index];
}

// @f4 0x1420dad60  Scaleform/gfx/as3/as3_tracer.cpp:9141
namespace ns_Scaleform_GFx_AS3_Tracer_ValueIsOfType_ClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace InstanceTraits {
class Traits
{
public:
    bool IsOfType(const Traits& other) const;
};
}

namespace ClassTraits {
class Traits
{
public:
    bool IsOfType(const Traits& other) const;

    char pad0[0xc8];
    InstanceTraits::Traits* pITraits;
};
}

struct ValueObject
{
    char pad0[0x28];
    ClassTraits::Traits* pClassTraits;
    const ClassTraits::Traits& GetClassTraits() const { return *pClassTraits; }
};

class Value
{
public:
    uint32_t Flags;
    uint32_t Bonus;
    void* Pad8;
    union
    {
        ClassTraits::Traits* pTraits;
        ValueObject* pObject;
    };

    uint32_t GetKind() const { return Flags & 0x1F; }
};

class Tracer
{
public:
    bool ValueIsOfType(const Value& value, const ClassTraits::Traits& type) const;
    const InstanceTraits::Traits& GetInstanceTraits(const Value& value) const;
};

// src: PC_PDB_2019 0x1420dad60
bool Tracer::ValueIsOfType(const Value& value, const ClassTraits::Traits& type) const
{
    switch (value.GetKind())
    {
    case 9:
        return value.pTraits->IsOfType(type);
    case 13:
        return value.pObject->GetClassTraits().IsOfType(type);
    default:
        return GetInstanceTraits(value).IsOfType(*type.pITraits);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_ValueIsOfType_ClassTraits

// @f4 0x1420dadc0  Scaleform/gfx/as3/as3_tracer.h:1430
namespace ns_Scaleform_GFx_AS3_Tracer_ValueIsOfType_InstanceTraits {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

namespace InstanceTraits {

class Traits
{
public:
    virtual ~Traits();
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
    virtual bool SupportsInterface(const Traits& itr) const;

    const Traits* GetParent() const { return pParent; }

    char pad08[0x88];
    Traits* pParent;  // 0x90
};

}  // namespace InstanceTraits

class Tracer
{
public:
    const InstanceTraits::Traits& GetInstanceTraits(const Value& v) const;
    bool ValueIsOfType(const Value& v, const InstanceTraits::Traits& ot) const;
};

// src: PC_PDB_2019 0x1420dadc0
bool Tracer::ValueIsOfType(const Value& value, const InstanceTraits::Traits& type) const
{
    const InstanceTraits::Traits* cur = &GetInstanceTraits(value);
    if (&type == cur)
        return true;
    while (cur)
    {
        if (cur->SupportsInterface(type))
            return true;
        cur = cur->GetParent();
        if (cur == &type)
            return true;
    }
    return false;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Tracer_ValueIsOfType_InstanceTraits

// @f4 0x1420db0b0  Scaleform/gfx/as3/as3_movieroot.cpp:4196
namespace ns_Scaleform_GFx_AS3_MovieRoot_UnloadMovie_TextFormatVisitor_Visit {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Result0
{
	char pad00[0x38];
	unsigned __int64 u38;
};

Result0* Scaleform_Render_Text_TextFormat_GetFontHandle(unsigned __int64);

unsigned char Scaleform_GFx_AS3_MovieRoot_UnloadMovie_TextFormatVisitor_Visit(Object* apThis, unsigned __int64 tf)
{
	Result0* fontHandle = Scaleform_Render_Text_TextFormat_GetFontHandle(tf);
	Result0* v0 = fontHandle;
	if (v0)
	{
	if (v0->u38 == apThis->u8)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_UnloadMovie_TextFormatVisitor_Visit

// @f4 0x1420db880  Scaleform/gfx/as3/as3_socketbuffer.cpp:87
struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
    uint32_t count18;
};

extern "C" void Scaleform_GFx_AS3_SocketBuffer_Write_File(Cls* self, void* obj)
{
    uint32_t count = self->count18;
    void** vtable = *reinterpret_cast<void***>(obj);
    uint32_t local = count;
    typedef void (*Fn)(void*, uint32_t*, uint32_t);
    reinterpret_cast<Fn>(vtable[9])(obj, &local, 4);
    if (count != 0) {
        void** vtable2 = *reinterpret_cast<void***>(obj);
        reinterpret_cast<Fn>(vtable2[9])(obj, static_cast<uint32_t*>(self->ptr10), self->count18);
    }
}

// @f4 0x1420db8e0  Scaleform/gfx/as3/as3_socketbuffer.cpp:100
// src: reasoned name
struct SocketBuffer
{
    uint8_t  m_auGap00[0x10];
    int64_t  Data_Data_Data;   // 0x10
    void*    Data_Data_Size;   // 0x18
};

// src: reasoned name — copies into the tail of the buffer.
int Scaleform_GFx_AS3_SocketBuffer_Write_uchar(SocketBuffer* self, void* src, int32_t size)
{
    char* dest = (char*)self->Data_Data_Size + self->Data_Data_Data - size;
    memcpy(dest, src, size);
    return size;
}

// @f4 0x1420db910  Scaleform/render/render_pathdatapacker.h:207
namespace ns_Scaleform_Render_PathDataEncoder_WriteChar_Array {
namespace Scaleform
{
typedef size_t UPInt;
typedef uint8_t UByte;
typedef int8_t SByte;

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorGH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T*, UPInt) {}
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* heapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* heapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1)) {
                Reserve(heapAddr, newSize);
            }
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(heapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ValueType* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayDataType>
class ArrayBase
{
public:
    typedef typename ArrayDataType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayDataType Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};

namespace Render
{
template <class ContainerType>
class PathDataEncoder
{
public:
    PathDataEncoder(ContainerType& data) : Data(data) {}

    void WriteChar(char v);

    ContainerType& Data;
};

// src: PC_PDB_2019 0x1420db910
template <class ContainerType>
void PathDataEncoder<ContainerType>::WriteChar(char v)
{
    Data.PushBack(UByte(v));
}

template void PathDataEncoder<Array<UByte, 2, ArrayDefaultPolicy> >::WriteChar(char);

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteChar_Array

// @f4 0x1420db980  Scaleform/render/render_pathdatapacker.h:333
struct Scaleform_Render_PathDataEncoder_WriteFloat_Array_Holder {
    void* src;
};

extern void Scaleform_ArrayData_PushBack_uchar(void* src, bool* out);

void Scaleform_Render_PathDataEncoder_WriteFloat_Array(Scaleform_Render_PathDataEncoder_WriteFloat_Array_Holder* self, float value) {
    bool* bytes = reinterpret_cast<bool*>(&value);
    Scaleform_ArrayData_PushBack_uchar(self->src, bytes + 0);
    Scaleform_ArrayData_PushBack_uchar(self->src, bytes + 1);
    Scaleform_ArrayData_PushBack_uchar(self->src, bytes + 2);
    Scaleform_ArrayData_PushBack_uchar(self->src, bytes + 3);
}

// @f4 0x1420db9d0  Scaleform/gfx/as3/as3_gfxvalueimpl.cpp:744
namespace ns_Scaleform_GFx_Value_ObjectInterface_WriteToByteArray {
// src: reasoned names for the byte-array lookup, runtime objects, and value ownership.
struct ByteArrayClass;
struct ApplicationDomain;

struct VM
{
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64;
    ApplicationDomain* currentDomain;
};

struct MovieRuntime
{
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    VM* vm;
};

struct MovieContext
{
    uint64_t : 64, : 64, : 64;
    MovieRuntime* runtime;
};

struct ValueInterface
{
    uint64_t : 64;
    MovieContext* movie;
};

struct Namespace
{
    uint64_t : 64, : 64, : 64, : 64;
    uint32_t refCount;
};

struct ValueFlags
{
    enum
    {
        LastPlainKind = 9
    };

    uint32_t kind : 5;
    uint32_t : 4;
    uint32_t ownsStorage : 1;
    uint32_t : 22;
};

struct BoxedValue
{
    ValueFlags flags;
    uint32_t : 32;
    uint32_t* storageRefCount;
    void* data;
    void* auxiliary;
};

struct Multiname
{
    uint32_t kind;
    Namespace* nameSpace;
    BoxedValue name;
};

struct Class
{
    uint64_t : 64, : 64, : 64, : 64, : 64;
    ByteArrayClass* objectClass;
};

struct Traits
{
    struct Operations
    {
        uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
        void (*initializeTraits)(Traits*);
    };

    Operations* operations;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    Class* traits;
};

struct ByteArray
{
    uint64_t : 64, : 64, : 64, : 64, : 64;
    Traits* pTraits;
};

struct ValueHeap
{
    struct Operations
    {
        uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
        uint64_t : 64, : 64, : 64, : 64;
        void (*free)(ValueHeap*, void*);
    };

    Operations* operations;
};

extern ValueHeap* Scaleform_Memory_pGlobalHeap;
extern const char str_flash_utils_ByteArray[]; // src: STRING "flash.utils.ByteArray"
void Scaleform_GFx_AS3_Multiname_ctor_StringDataPtr(Multiname* name, VM* vm, const StringView* text);
ByteArrayClass* Scaleform_GFx_AS3_VM_Resolve2ClassTraits_Multiname_VMAppDomain(VM* vm, const Multiname* name, ApplicationDomain* domain);
bool Scaleform_GFx_AS3_ClassTraits_Traits_IsOfType(ByteArrayClass* actual, ByteArrayClass* expected);
void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Set_uint64(ByteArray* value, void* buffer, size_t length);
void Scaleform_GFx_AS3_Value_ReleaseInternal(BoxedValue* value);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Namespace* nameSpace, uint32_t refCount);

bool TryTransferByteArray(ValueInterface* source, ByteArray* pdata, void* srcBuff, size_t writeSize)
{
    VM* vm = source->movie->runtime->vm;
    StringView className = {str_flash_utils_ByteArray, sizeof("flash.utils.ByteArray") - 1};
    Multiname mn;
    Scaleform_GFx_AS3_Multiname_ctor_StringDataPtr(&mn, vm, &className);

    ByteArrayClass* byteArrayClass = Scaleform_GFx_AS3_VM_Resolve2ClassTraits_Multiname_VMAppDomain(vm, &mn, vm->currentDomain);
    bool transferred;
    if (byteArrayClass)
    {
        Traits* object = pdata->pTraits;
        if (!object->traits)
            object->operations->initializeTraits(object);
        if (Scaleform_GFx_AS3_ClassTraits_Traits_IsOfType(object->traits->objectClass, byteArrayClass))
        {
            Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_Set_uint64(pdata, srcBuff, writeSize);
            transferred = true;
        }
        else
        {
            transferred = false;
        }
    }
    else
    {
        transferred = false;
    }

    BoxedValue& boxedName = mn.name;
    ValueFlags flags = boxedName.flags;
    if (static_cast<int>(flags.kind) > ValueFlags::LastPlainKind)
    {
        if (static_cast<unsigned char>(flags.ownsStorage) != 0)
        {
            uint32_t* refCount = boxedName.storageRefCount;
            uint32_t remaining = *refCount - 1;
            *refCount = remaining;
            if (remaining == 0)
                Scaleform_Memory_pGlobalHeap->operations->free(Scaleform_Memory_pGlobalHeap, refCount);
            boxedName.storageRefCount = 0;
            boxedName.data = 0;
            boxedName.auxiliary = 0;
            boxedName.flags.kind = 0;
            boxedName.flags.ownsStorage = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&boxedName);
        }
    }

    Namespace* nameSpace = mn.nameSpace;
    if (nameSpace && !(reinterpret_cast<uintptr_t>(nameSpace) & 1))
    {
        if (nameSpace->refCount & 0x3fffff)
        {
            uint32_t refCount = --nameSpace->refCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(nameSpace, refCount);
        }
    }
    return transferred;
}
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_WriteToByteArray

// @f4 0x1420dbb20  Scaleform/render/render_pathdatapacker.h:419
namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt30_Array {
// src: PC_PDB_2019 0x1420dbb20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseGH
    {
    };

    // src: PDB 1.10.155 (Construct, DestructArray)
    template <class T>
    class ConstructorMov
    {
    public:
        static void Construct(void* place, const T& original) { ::new (place) T(original); }

        // destroys number elements, the last one first
        static void DestructArray(T* first, unsigned __int64 number)
        {
            T* last = first + (number - 1);
            for (unsigned __int64 done = 0; done < number; ++done)
            {
                last->~T();
                --last;
            }
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorGH : AllocatorBaseGH<Id>, ConstructorMov<T>
    {
    };

    // src: PDB 1.10.155 (members, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

        // the new size without constructing the added elements: the caller does that
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
        {
            unsigned __int64 previousSize = Size;
            if (newSize < previousSize)
            {
                Allocation::DestructArray(Data + newSize, previousSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack): the array itself is the address that names its heap
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Id>, Sizing> >
    {
    };

    namespace Render
    {
        struct PathDataPackerTypes
        {
        };

        template <class Container> class PathDataEncoder;

        // src: PDB 1.10.155 (base, member, WriteUInt30)
        template <>
        class PathDataEncoder<Array<unsigned char, 2, ArrayDefaultPolicy> > : public PathDataPackerTypes
        {
        public:
            unsigned int WriteUInt30(unsigned int v);

            Array<unsigned char, 2, ArrayDefaultPolicy>* Data;
        };

        // Appends an unsigned value as 6, 14, 22 or 30 bits after a 2-bit width code (0 to 3), packed from the low bits
        // up. Returns the number of bytes written.
        unsigned int PathDataEncoder<Array<unsigned char, 2, ArrayDefaultPolicy> >::WriteUInt30(unsigned int v)
        {
            // 6 bits: one byte
            if (v <= 63)
            {
                Data->PushBack((unsigned char)(v << 2));
                return 1;
            }
            // 14 bits: two bytes
            if (v <= 16383)
            {
                Data->PushBack((unsigned char)((v << 2) | 1));
                Data->PushBack((unsigned char)(v >> 6));
                return 2;
            }
            // 22 bits: three bytes
            if (v <= 4194303)
            {
                Data->PushBack((unsigned char)((v << 2) | 2));
                Data->PushBack((unsigned char)(v >> 6));
                Data->PushBack((unsigned char)(v >> 14));
                return 3;
            }

            // 30 bits: four bytes
            Data->PushBack((unsigned char)((v << 2) | 3));
            Data->PushBack((unsigned char)(v >> 6));
            Data->PushBack((unsigned char)(v >> 14));
            Data->PushBack((unsigned char)(v >> 22));
            return 4;
        }
    }
}
}   // namespace ns_Scaleform_Render_PathDataEncoder_WriteUInt30_Array

// @f4 0x1420dbec0  Scaleform/kernel/SF_File.h:231
// Reasoned: writes a 32-bit value through the stream's write (0x48).
class Scaleform_File_WriteUInt32_Stream
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();    virtual void Write(const void* data, uint32_t size); // 0x48

    void Scaleform_File_WriteUInt32(uint32_t value);
};

void Scaleform_File_WriteUInt32_Stream::Scaleform_File_WriteUInt32(uint32_t value)
{
    uint32_t v = value;
    Write(&v, 4);
}

// @f4 0x1420dc020  Scaleform/kernel/sf_arraypaged.h:394
namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_AS3 {
extern "C" void Scaleform_ArrayPagedBase_allocatePage_AS3(void* self, uint64_t index);

struct Scaleform_ArrayPagedBase_acquireDataPtr_AS3_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* Scaleform_ArrayPagedBase_acquireDataPtr_AS3(Scaleform_ArrayPagedBase_acquireDataPtr_AS3_Struct* self)
{
    uint64_t index = self->unk08 >> 6;
    if (index >= self->unk10) {
        Scaleform_ArrayPagedBase_allocatePage_AS3(self, index);
    }
    uint64_t offset = (self->unk08 & 0x3F) * 0x88;
    return reinterpret_cast<uint8_t*>(self->unk20[index]) + offset;
}
}   // namespace ns_Scaleform_ArrayPagedBase_acquireDataPtr_AS3

// @f4 0x1420dc070  Scaleform/render/render_containers.h:133
namespace ns_Scaleform_Render_LinearHeap_allocFromLastPage {
// src: PC_PDB_2019 0x1420dc070 (declaration types; members are read and written at byte offsets)

struct Page
{
    uint8_t* pStart;
    uint8_t* pEnd;
    uint8_t* pFree;
};

struct LinearHeap
{
    uint8_t pad0[0x18];
    Page* pLastPage;
};

void Scaleform_Render_LinearHeap_allocPage(uint8_t*, uint64_t);

uint8_t* Scaleform_Render_LinearHeap_allocFromLastPage(uint8_t* self, uint64_t size)
{
    LinearHeap* h = (LinearHeap*)self;
    if (h->pLastPage->pEnd - h->pLastPage->pFree >= (int64_t)size) {
        h->pLastPage[0].pFree = h->pLastPage->pFree + size;
        return h->pLastPage->pFree - size;
    }
    if (h->pLastPage->pFree == h->pLastPage->pStart) {
        if (h->pLastPage->pEnd - h->pLastPage->pFree < (int64_t)size) {
            Scaleform_Render_LinearHeap_allocPage(self, size);
        }
        h->pLastPage->pFree += size;
        return h->pLastPage->pStart;
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_LinearHeap_allocFromLastPage

// @f4 0x1420dc0f0  Scaleform/render/render_containers.h:153
namespace ns_Scaleform_Render_LinearHeap_allocPage {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual uint64_t unknown050(uint64_t size, uint64_t alignment);
    virtual void unknown058();
    virtual void unknown060(uint64_t oldPointer);
};

struct PageType
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t pFree;
};

struct LinearHeap
{
    MemoryHeap* unknown000;
    uint64_t unknown008;
    uint8_t unknown010[8];
    PageType* unknown018;
    void allocPage(uint64_t size);
};

void LinearHeap::allocPage(uint64_t size)
{
    uint64_t oldPointer = unknown018->unknown000;
    if (oldPointer != 0)
        unknown000->unknown060(oldPointer);

    uint64_t granularity = unknown008;
    uint64_t aligned = ((size + granularity - 1) / granularity) * granularity;
    uint64_t result = unknown000->unknown050(aligned, 0);

    unknown018->pFree = result;
    unknown018->unknown000 = result;
    unknown018->unknown008 = unknown018->unknown000 + aligned;
}
}   // namespace ns_Scaleform_Render_LinearHeap_allocPage

// @f4 0x1420dc170  Scaleform/kernel/sf_arraypaged.h:372
namespace ns_Scaleform_ArrayPagedBase_allocatePage_AS3 {
// The allocator interface.
// src: reasoned name
struct AllocatorVtable
{
    char pad0[0x58];
    void* (*m_pReallocate)(void* aSelf, void* aBlock, unsigned long long aSize);  // +0x58
    char pad60[0x10];
    void* (*m_pAllocate)(void* aSelf, void* aOwner, unsigned long long aSize,
                         int* aType);  // +0x70
};

// The allocator object.  src: reasoned name
struct Allocator
{
    AllocatorVtable* m_pVtable;  // +0x00
};

// The global allocator.  src: reasoned name
extern "C" Allocator* Scaleform_Memory_pGlobalHeap;

// A growable array of pointers.
// src: reasoned name
struct PtrArray
{
    char pad0[0x10];
    unsigned long long m_uiCount;      // +0x10
    unsigned long long m_uiCapacity;   // +0x18
    void** m_pData;                    // +0x20
};

// Allocates a block of the given size for the owner.  src: reasoned name
static __forceinline void* AllocateBlock(void* aOwner, unsigned long long aSize)
{
    int type = 0x149;
    return Scaleform_Memory_pGlobalHeap->m_pVtable->m_pAllocate(Scaleform_Memory_pGlobalHeap, aOwner, aSize, &type);
}

// Returns the element at the index, allocating it and growing the array first.
// src: reasoned name
void* Scaleform_ArrayPagedBase_allocatePage_AS3(PtrArray* self, unsigned long long nb)
{
    if (nb >= self->m_uiCapacity)
    {
        if (self->m_pData)
            self->m_pData = (void**)Scaleform_Memory_pGlobalHeap->m_pVtable->m_pReallocate(
                Scaleform_Memory_pGlobalHeap, self->m_pData, self->m_uiCapacity * 8 + 0x200);
        else
            self->m_pData = (void**)AllocateBlock(self, 0x200);
        self->m_uiCapacity += 0x40;
    }

    void* element = AllocateBlock(self, 0x2200);
    self->m_pData[nb] = element;
    ++self->m_uiCount;
    return element;
}
}   // namespace ns_Scaleform_ArrayPagedBase_allocatePage_AS3

// @f4 0x1420dc210  Scaleform/gfx/as3/as3_aotc2execute.cpp:140
namespace ns_Scaleform_GFx_AS3_VM_aot_newclass {
namespace Scaleform {

class MemoryHeap;
struct ArrayDefaultPolicy;

template <class T, int Stat>
struct AllocatorDH;

template <class T>
struct ConstructorMov
{
    static void Construct(void* address, const T& source);
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase
{
    T* Data;
    size_t Size;
    size_t Capacity;

    void ResizeNoConstruct(const void* heap, size_t newSize);
};

template <class T, int Stat, class Policy>
class ArrayDH
{
public:
    void PushBack(const T& value)
    {
        Data.ResizeNoConstruct(pHeap, Data.Size + 1);
        ConstructorMov<T>::Construct(Data.Data + Data.Size - 1, value);
    }

private:
    ArrayDataBase<T, AllocatorDH<T, Stat>, Policy> Data;
    MemoryHeap* pHeap;
};

template <class T, int PageShift, int PageCount, int Stat>
class ArrayPagedCC
{
public:
    size_t GetSize() const { return Size; }

    const T& Back() const
    {
        const size_t index = Size - 1;
        return Pages[index >> PageShift][index & ((1 << PageShift) - 1)];
    }

private:
    MemoryHeap* pHeap;
    size_t Size;
    size_t NumPages;
    size_t PageCapacity;
    T** Pages;
};

namespace GFx { namespace AS3 {

class Class;
class VM;

class Value
{
public:
    void Assign(Class* cl);

private:
    uint64_t Storage[4];
};

typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStackType;

class Traits
{
    friend class VM;

    void StoreScopeStack(size_t base, const ScopeStackType& scopeStack);

    char TraitState[0xA8];
    ScopeStackType SavedScope;
    Traits* pInstanceTraits;
};

class Class
{
public:
    Traits& GetTraits() const { return *pTraits; }

private:
    char ObjectState[0x28];
    Traits* pTraits;
};

class CallFrame
{
public:
    size_t GetScopeBase() const { return ScopeBase; }

private:
    char FrameFlags[8];
    size_t ScopeBase;
    char FrameState[0x78];
};

class ValueStack
{
public:
    Value& Top() { return *pCurrent; }

private:
    Value* pCurrent;
    char StackState[0x18];
};

class VM
{
public:
    void aot_newclass(Class& cl);

private:
    size_t GetScopeBase() const
    {
        return CallStack.GetSize() == 0 ? 0 : CallStack.Back().GetScopeBase();
    }

    char VMState[0x40];
    ValueStack OpStack;
    char RegisterFile[0x28];
    ScopeStackType ScopeStack;
    char ExceptionAndGlobalState[0x40];
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
};

// src: PC_PDB_2019 0x1420dc210
void VM::aot_newclass(Class& cl)
{
    Traits& traits = cl.GetTraits();
    Traits& instanceTraits = *traits.pInstanceTraits;
    traits.StoreScopeStack(GetScopeBase(), ScopeStack);
    instanceTraits.StoreScopeStack(GetScopeBase(), ScopeStack);

    Value& result = OpStack.Top();
    result.Assign(&cl);
    instanceTraits.SavedScope.PushBack(result);
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_aot_newclass

// @f4 0x1420dc340  Scaleform/gfx/as3/as3_vm.cpp:4778
namespace ns_Scaleform_GFx_AS3_VM_constructBuiltinObject {
namespace Scaleform
{
// src: reasoned from the heap allocation interface and virtual Free call
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, size_t alignment, const struct AllocInfo* info);
    virtual void* Alloc(size_t size, const struct AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, size_t alignment,
                                const struct AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const struct AllocInfo* info);
    virtual void* Realloc(void* address, size_t size);
    virtual void* AllocSysDirect(size_t size);
    virtual void Free(void* address);
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VMAppDomain;
class StringManager;
class FlashUI;
class XMLSupport;

// src: PC_PDB_2019 0x1420c6790
template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if (RefCount & RefCountMask) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    // src: reasoned from the collector's linked objects and packed reference count
    enum { RefCountMask = 0x3fffff };
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    class RefCountCollectorBase* pCollector;
    mutable unsigned int RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

// src: PC_PDB_2019 0x1420d1ab0
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    void Reset()
    {
        if (pObject) {
            const uintptr_t taggedAddress = reinterpret_cast<uintptr_t>(pObject);
            if (taggedAddress & 1)
                pObject = reinterpret_cast<T*>(taggedAddress - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }

    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

// src: reasoned from the weak reference release
class WeakProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }

private:
    int RefCount;
};

// src: PC_PDB_2019 0x1420dc340
class Value
{
public:
    Value() : Flags(0) { Bonus.pWeakProxy = 0; }

    void Release()
    {
        if (static_cast<long>(GetKind()) > ReferenceKindThreshold) {
            if (static_cast<unsigned char>(Flags >> WeakRefShift) & 1)
                Bonus.pWeakProxy->Release();
            else
                ReleaseInternal();
        }
    }

    bool IsUndefined() const { return GetKind() == Undefined; }

    bool IsNull() const
    {
        const unsigned long kind = GetKind();
        return (kind - FirstObjectKind <= LastObjectKind - FirstObjectKind ||
                kind == NamespaceKind) &&
               value.pObject == 0;
    }

    Object* GetObject() const { return value.pObject; }

private:
    // src: reasoned from the value-kind and ownership tests
    enum
    {
        Undefined = 0,
        KindMask = 0x1f,
        ReferenceKindThreshold = 9,
        NamespaceKind = 10,
        FirstObjectKind = 12,
        LastObjectKind = 15,
        WeakRefShift = 9
    };

    unsigned long GetKind() const { return Flags & KindMask; }
    void ReleaseInternal();

    union Extra
    {
        WeakProxy* pWeakProxy;
    };

    union VU
    {
        Object* pObject;
        double Number;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
    uint64_t ValueAux;
};

// src: PC_PDB_2019 0x1420dc340
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

private:
    bool Result;
};

// src: PC_PDB_2019 0x1420dc340
class VM
{
public:
    virtual ~VM();

private:
    bool Construct(const char* name, VMAppDomain& domain, Value& result, unsigned int argc,
                   const Value* argv, bool external);
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc,
                                       const Value* argv);

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<XMLSupport> XMLSupport_;
    std::aligned_storage<32, 8>::type OpStack;
    std::aligned_storage<40, 8>::type RegisterFile;
    std::aligned_storage<32, 8>::type ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    std::aligned_storage<24, 8>::type GlobalObjects;
    std::aligned_storage<176, 8>::type CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
};

// src: PC_PDB_2019 0x1420dc340
CheckResult VM::constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc,
                                       const Value* argv)
{
    bool result = false;
    Value v;
    Construct(gname, *CurrentDomain.GetPtr(), v, argc, argv, true);

    if (!HandleException && !v.IsUndefined() && !v.IsNull()) {
        pobj.SetPtr(v.GetObject());
        result = true;
    } else {
        pobj.Reset();
        if (HandleException)
            HandleException = false;
    }
    CheckResult checkedResult(result);
    v.Release();
    return checkedResult;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_constructBuiltinObject

// @f4 0x1420dc480  Scaleform/gfx/as3/as3_object.cpp:1645
namespace ns_Scaleform_GFx_AS3_Object_constructor {
extern "C" void Scaleform_GFx_AS3_Value_Assign_Class(void* self, void* ptr);

struct Object {
    uint8_t unk00[0x28];
    void* field28;
};

struct Sub {
    void* vtable;
    uint8_t unk08[0x80];
    void* field88;
};

extern "C" void Scaleform_GFx_AS3_Object_constructor(Object* self, void* result)
{
    Sub* obj = static_cast<Sub*>(self->field28);
    if (obj->field88 == nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*);
        Fn fn = reinterpret_cast<Fn>(vt[0x50 / 8]);
        fn(obj);
    }
    Scaleform_GFx_AS3_Value_Assign_Class(result, obj->field88);
}
}   // namespace ns_Scaleform_GFx_AS3_Object_constructor

// @f4 0x1420dc4c0  Scaleform/gfx/as3/as3_vm.cpp:5532
struct Scaleform_GFx_AS3_VM_describeTypeEx_Shared
{
    uint8_t  unk00[0x18];
    uint32_t refCount; // 0x18
};

// A counted pointer (copying adds a reference).
struct Scaleform_GFx_AS3_VM_describeTypeEx_Ptr
{
    Scaleform_GFx_AS3_VM_describeTypeEx_Ptr(Scaleform_GFx_AS3_VM_describeTypeEx_Shared* p) : object(p) { ++p->refCount; }
    Scaleform_GFx_AS3_VM_describeTypeEx_Shared* object;
};

// Reasoned: a new counted pointer to the object the link at 0x10 points to.
struct Scaleform_GFx_AS3_VM_describeTypeEx_Owner
{
    Scaleform_GFx_AS3_VM_describeTypeEx_Ptr Scaleform_GFx_AS3_VM_describeTypeEx() const;

    uint8_t                 unk00[0x10];
    Scaleform_GFx_AS3_VM_describeTypeEx_Shared**  link; // 0x10
};

Scaleform_GFx_AS3_VM_describeTypeEx_Ptr Scaleform_GFx_AS3_VM_describeTypeEx_Owner::Scaleform_GFx_AS3_VM_describeTypeEx() const
{
    return Scaleform_GFx_AS3_VM_describeTypeEx_Ptr(*link);
}

// @f4 0x1420dcb10  Scaleform/gfx/as3/as3_tracer.cpp:1240
void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(void *object, int adjusted, void *data, int tag);

void Scaleform_GFx_AS3_TR_State_exec_add_d(void *object) {
  char *first = *reinterpret_cast<char **>(object);
  char *second = *reinterpret_cast<char **>(first + 0x20);
  char *third = *reinterpret_cast<char **>(second + 0x28);
  char *fourth = *reinterpret_cast<char **>(third + 0x28);
  char *fifth = *reinterpret_cast<char **>(fourth + 0x1f8);
  uint32_t tag = 0x7c;
  char *data = *reinterpret_cast<char **>(fifth + 0xc8);
  Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(object, tag + 0x1f, data, tag);
}

// @f4 0x1420dcb40  Scaleform/gfx/as3/as3_codeexecute.cpp:1343
namespace ns_Scaleform_GFx_AS3_VM_exec_add_d {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" double Scaleform_GFx_AS3_ToType_double_tmp;

namespace Scaleform {

struct MemoryHeap
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.References.First = 0;
                value.References.Second = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2NumberInline(double& result) const;
    __declspec(noalias) void SetNumber(double number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        double VNumber;
        struct { void* First; void* Second; } References;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_add_d();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

class NumberConversion
{
public:
    NumberConversion(const Value& value, double& number)
        : Result(value.Convert2NumberInline(number))
    {
    }

    bool Succeeded() const { return Result; }

private:
    CheckResult Result;
};

inline ConversionStatus ConvertOperand(Value& operand, ConversionStatus passed)
{
    double converted;
    if (IsConversionSuccessful(passed) && NumberConversion(operand, converted).Succeeded())
    {
        operand.SetNumber(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

struct OperandView
{
    double& Reference;
    const bool Passed;
    OperandView(double& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    double& Get() const { return Reference; }
};

inline OperandView SelectOperand(double& normal, double& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420dcb40
void VM::exec_add_d()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertOperand(right, ConversionSucceeded);
    const double addend =
        SelectOperand(right.value.VNumber, Scaleform_GFx_AS3_ToType_double_tmp, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertOperand(left, passed);
    double* operand = &Scaleform_GFx_AS3_ToType_double_tmp;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VNumber;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand += addend;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_add_d

// @f4 0x1420dcc70  Scaleform/gfx/as3/as3_tracer.cpp:1245
namespace ns_Scaleform_GFx_AS3_TR_State_exec_add_i {
// Issues the update with the given selector and value.  src: reasoned name
void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(void* self, uint32_t selector, void* table, uint32_t value);

// Root object reached here.  src: reasoned name
struct State {
    void* level1;       // +0
    void exec_add_i();
};

// Walks the object chain and issues the update.  src: reasoned name
void State::exec_add_i()
{
    const uint32_t value = 0x79;
    void* a = *(void**)((char*)level1 + 0x20);
    void* b = *(void**)((char*)a + 0x28);
    void* c = *(void**)((char*)b + 0x28);
    void* d = *(void**)((char*)c + 0x200);
    void* table = *(void**)((char*)d + 0xc8);
    Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(this, value + 0x4c, table, value);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_add_i

// @f4 0x1420dcca0  Scaleform/gfx/as3/as3_codeexecute.cpp:1701
namespace ns_Scaleform_GFx_AS3_VM_exec_add_i {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" long Scaleform_GFx_AS3_ToType_long_tmp;

namespace Scaleform {

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2Int32(long& result) const;
    __declspec(noalias) void SetSInt32(long number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        long VInt;
        struct { void* _1; void* _2; } VS;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_add_i();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

inline ConversionStatus ConvertRightOperand(Value& right)
{
    long converted;
    if (right.Convert2Int32(converted))
    {
        right.SetSInt32(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

inline ConversionStatus ConvertLeftOperand(Value& left, ConversionStatus passed)
{
    long converted;
    if (!IsConversionSuccessful(passed) || !left.Convert2Int32(converted))
        return ConversionFailed;
    left.SetSInt32(converted);
    return ConversionSucceeded;
}

struct OperandView
{
    long& Reference;
    const bool Passed;
    OperandView(long& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    long& Get() const { return Reference; }
};

inline OperandView SelectOperand(long& normal, long& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420dcca0
void VM::exec_add_i()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertRightOperand(right);
    const long addend =
        SelectOperand(right.value.VInt, Scaleform_GFx_AS3_ToType_long_tmp, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertLeftOperand(left, passed);
    long* operand = &Scaleform_GFx_AS3_ToType_long_tmp;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VInt;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand += addend;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_add_i

// @f4 0x1420dd580  Scaleform/gfx/as3/as3_codeexecute.cpp:1331
namespace ns_Scaleform_GFx_AS3_VM_exec_bitnot {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) throw() : Result(r) {}
    bool operator!() const throw() { return !Result; }
    bool Result;
};

class Value
{
public:
    CheckResult Convert2Int32(long& v) const;
    void SetSInt32(long v);
    char pad[32];
};

struct ValueStack
{
    Value* pCurrent;
    char pad[24];
};

class VM
{
public:
    void exec_bitnot();

    virtual void dummy0();
    char pad0[56];
    ValueStack OpStack;
};

// src: PC_PDB_2019 0x1420dd580
void VM::exec_bitnot()
{
    Value& _1 = *OpStack.pCurrent;
    long v;
    if (_1.Convert2Int32(v).Result)
        _1.SetSInt32(~v);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_bitnot

// @f4 0x1420e0cd0  Scaleform/gfx/as3/as3_tracer.cpp:1184
namespace ns_Scaleform_GFx_AS3_TR_State_exec_coerce_s {
struct Value
{
    uint32_t unk00;
    uint8_t unk04[28];
};

struct State
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Value* items;
    uint64_t count;
    void exec_coerce_s();
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(void* target, int tag);
void Scaleform_GFx_AS3_TR_State_exec_1OpString(State* holder);

void State::exec_coerce_s()
{
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(unk00, 0x85);
    uint32_t flags = items[count - 1].unk00;
    if ((flags & 0x1F) != 0x0A)
        Scaleform_GFx_AS3_TR_State_exec_1OpString(this);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_coerce_s

// @f4 0x1420e1bc0  Scaleform/gfx/as3/as3_codeexecute.cpp:1197
namespace ns_Scaleform_GFx_AS3_VM_exec_convert_b {
struct VM;

struct VM
{
	char pad00[0x40];
	unsigned __int64 u40;
    void exec_convert_b();
};

unsigned char Scaleform_GFx_AS3_Value_Convert2Boolean(unsigned __int64);
void Scaleform_GFx_AS3_Value_SetBool(unsigned __int64, unsigned int);

void VM::exec_convert_b()
{
	unsigned __int64 u402 = u40;
	unsigned char convert2Boolean = Scaleform_GFx_AS3_Value_Convert2Boolean(u402);
	Scaleform_GFx_AS3_Value_SetBool(u402, (unsigned char)convert2Boolean);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_convert_b

// @f4 0x1420e1d00  Scaleform/gfx/as3/as3_codeexecute.cpp:1189
namespace ns_Scaleform_GFx_AS3_VM_exec_convert_d {
uint64_t Scaleform_GFx_AS3_Value_Convert2NumberInline(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_Value_SetNumber(uint64_t, double);

uint64_t Scaleform_GFx_AS3_VM_exec_convert_d(uint64_t self)
{
    uint8_t outputValue1;
    double outputValue2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x40);
    const uint64_t callResult1 = Scaleform_GFx_AS3_Value_Convert2NumberInline(value1, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue2));
    const uint8_t value3 = outputValue1;
    if (value3 == 0) {
        return callResult1;
    }
    const double value4 = outputValue2;
    const uint64_t callResult2 = Scaleform_GFx_AS3_Value_SetNumber(value1, value4);
    return callResult2;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_convert_d

// @f4 0x1420e1e40  Scaleform/gfx/as3/as3_codeexecute.cpp:1173
extern uint64_t Scaleform_GFx_AS3_Value_Convert2Int32(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Value_SetSInt32(uint64_t, uint64_t);

void Scaleform_GFx_AS3_VM_exec_convert_i(int64_t self)
{
  uint64_t value1;
  char *convert2Int;
  uint8_t buffer8 [4];
  uint32_t buffer10 [2];

  value1 = *(uint64_t *)(self + 0x40);
  convert2Int = (char *)Scaleform_GFx_AS3_Value_Convert2Int32((uint64_t)(value1), (uint64_t)(buffer8), (uint64_t)(buffer10));
  if (*convert2Int != '\0') {
    Scaleform_GFx_AS3_Value_SetSInt32((uint64_t)(value1), (uint64_t)(buffer10[0]));
  }
  return;
}

// @f4 0x1420e1e90  Scaleform/gfx/as3/as3_codeexecute.cpp:1204
namespace ns_Scaleform_GFx_AS3_VM_exec_convert_o {
// An engine object whose reference count is the word at +0x18.  src: reasoned name
struct RefCounted {
    char reserved[0x18];
    long refCount;
};

// Describes a resource kind; the low five bits hold the kind code.  src: reasoned name
struct Value {
    uint32_t flags;
    char reserved[0xc];
    void* owner;
};

// The object this routine inspects.  src: reasoned name
struct VM {
    char reserved[0x40];
    Value* kind;
    void exec_convert_o();
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* object);

// An error code paired with a counted detail record.  src: reasoned name
struct ErrorRecord {
    uint32_t code;
    uint32_t reserved;
    RefCounted* detail;

    ~ErrorRecord()
    {
        RefCounted* held = detail;
        if (--held->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(held);
    }
};

ErrorRecord Scaleform_GFx_AS3_VM_Error_ctor(uint32_t code, VM* owner);
extern "C" void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* owner, ErrorRecord* record, void* name);
extern char Scaleform_GFx_AS3_fl_TypeErrorTI[];

// Scaleform_GFx_AS3_VM_exec_convert_o: reports an error when the owner's kind code is unset, or is
// one of the standalone kinds (10, 12-15) without an owner.
void VM::exec_convert_o()
{
    Value* kind = this->kind;
    uint32_t code = kind->flags & 0x1f;
    if (code == 0 || (((code >= 12 && code <= 15) || code == 10) && kind->owner == nullptr)) {
        Scaleform_GFx_AS3_VM_ThrowErrorInternal(this, &Scaleform_GFx_AS3_VM_Error_ctor(0x3f1, this), Scaleform_GFx_AS3_fl_TypeErrorTI);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_convert_o

// @f4 0x1420e2210  Scaleform/gfx/as3/as3_codeexecute.cpp:1181
namespace ns_Scaleform_GFx_AS3_VM_exec_convert_u {
struct VM
{
    uint8_t m_auGap00[0x40];
    void*   m_pField40;
    void exec_convert_u();
};

extern "C" bool* Scaleform_GFx_AS3_Value_Convert2UInt32(void* ctx, bool* ok, uint32_t* value);
extern "C" void  Scaleform_GFx_AS3_Value_SetUInt32(void* ctx, uint32_t value);

void VM::exec_convert_u()
{
    void* p = m_pField40;
    bool ok;
    uint32_t value;
    if (*Scaleform_GFx_AS3_Value_Convert2UInt32(p, &ok, &value))
        Scaleform_GFx_AS3_Value_SetUInt32(p, value);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_convert_u

// @f4 0x1420e2330  Scaleform/gfx/as3/as3_codeexecute.cpp:1309
namespace ns_Scaleform_GFx_AS3_VM_exec_declocal {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
    double __cdecl POSITIVE_ZERO();
    double __cdecl POSITIVE_INFINITY();
}

namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4
    };

    unsigned int Flags; // +0x00
    unsigned int pad04;
    void* pWeak;        // +0x08
    union {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        double VNumber;
    };                  // +0x10
    void* V2;           // +0x18

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    void SetNumber(double v);

    CheckResult Convert2Number(double& result) const {
        KindType k = GetKind();
        switch (k) {
        case kUndefined:
            result = NumberUtil::POSITIVE_INFINITY();
            break;
        case kBoolean:
            result = VBool ? 1.0 : NumberUtil::POSITIVE_ZERO();
            break;
        case kInt:
            result = static_cast<double>(VInt);
            break;
        case kUInt:
            result = static_cast<double>(VUInt);
            break;
        case kNumber:
            result = VNumber;
            break;
        default:
            return Convert2NumberInternal(result, k);
        }
        return true;
    }

private:
    CheckResult Convert2NumberInternal(double& result, KindType kind) const;
};

struct LocalVM {
    char pad00[0x68];
    Value* Registers; // +0x68

    void exec_declocal(unsigned long reg);
};

void LocalVM::exec_declocal(unsigned long reg) {
    Value& v = Registers[reg];
    double num;
    if (v.Convert2Number(num)) {
        v.SetNumber(num - 1.0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_declocal

// @f4 0x1420e23e0  Scaleform/gfx/as3/as3_tracer.cpp:1601
namespace ns_Scaleform_GFx_AS3_TR_State_exec_declocal_i {
struct State;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_200;

struct State
{
	Type1_0* pTracer;
    void exec_declocal_i(unsigned long auiArg1);
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x200];
	Type5_200* p200;
};

struct Type5_200
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeReg1(State*, unsigned int, unsigned __int64, unsigned int, unsigned int);

void State::exec_declocal_i(unsigned long v)
{
	Type3_28* p282 = pTracer->p20->p28;
	Scaleform_GFx_AS3_TR_State_RefineOpCodeReg1(this, 0xc3, pTracer->p20->p28->p28->p200->uc8, 0xb, (unsigned int)v);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_declocal_i

// @f4 0x1420e2420  Scaleform/gfx/as3/as3_codeexecute.cpp:1644
struct FindResult {
    bool found;
};

struct Bucket {
    FindResult Scaleform_GFx_AS3_Value_Convert2Int32(uint32_t* index);
    void Scaleform_GFx_AS3_Value_SetSInt32(uint32_t index);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
    uint32_t unk14;
    uint64_t unk18;
};

struct BucketTable {
    void Scaleform_GFx_AS3_VM_exec_declocal_i(uint32_t bucket);

    uint8_t unk00[0x68];
    Bucket* buckets;
};

// Removes the bucket's current entry.
void BucketTable::Scaleform_GFx_AS3_VM_exec_declocal_i(uint32_t bucket) {
    Bucket* entry = &buckets[bucket];
    uint32_t index;
    if (entry->Scaleform_GFx_AS3_Value_Convert2Int32(&index).found) {
        entry->Scaleform_GFx_AS3_Value_SetSInt32(index);
        --entry->count;
    }
}

// @f4 0x1420e24a0  Scaleform/gfx/as3/as3_codeexecute.cpp:1296
namespace ns_Scaleform_GFx_AS3_VM_exec_decrement {
// Scaleform::GFx::AS3::Value structure (offsets from disassembly) // src: reasoned
struct Value {
    char        pad[0x10];
    double      VNumber;
};

// Scaleform::GFx::AS3::CheckResult // src: reasoned
struct CheckResult {
    uint8_t success;
};

// Scaleform::GFx::AS3::VM::OpStack // src: reasoned
struct OpStack {
    Value* pCurrent;
};

// Scaleform::GFx::AS3::VM (offset 0x40 = OpStack) // src: reasoned
struct VM {
    char    pad[0x40];
    OpStack OpStack;
};

// Callees
void __fastcall Scaleform_GFx_AS3_Value_Convert2NumberInline(Value* pValue, CheckResult* pResult, double* outNumber); // Convert2NumberInline // src: PDB 1.10.155
void __fastcall Scaleform_GFx_AS3_Value_SetNumber(Value* pValue, double number); // SetNumber // src: PDB 1.10.155

// Globals
extern const double real_3ff0000000000000;

// Scaleform::GFx::AS3::VM::exec_decrement // src: PDB 1.10.155
void __fastcall Scaleform_GFx_AS3_VM_exec_decrement(VM* pVM) {
    Value* pCurrent = pVM->OpStack.pCurrent;
    CheckResult checkResult;
    double result;

    Scaleform_GFx_AS3_Value_Convert2NumberInline(pCurrent, &checkResult, &result);
    if (checkResult.success) {
        Scaleform_GFx_AS3_Value_SetNumber(pCurrent, result);
        pCurrent->VNumber = pCurrent->VNumber - real_3ff0000000000000;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_decrement

// @f4 0x1420e24f0  Scaleform/gfx/as3/as3_tracer.cpp:1230
namespace ns_Scaleform_GFx_AS3_TR_State_exec_decrement_i {
struct RuntimeType;

struct int_ {
    unsigned char otherTypes[0xc8];
    RuntimeType* expectedType;
};

struct VM {
    unsigned char domainState[0x200];
    int_* primitives;
};

struct VMAbcFile {
    unsigned char environmentState[0x28];
    VM* domain;
};

struct CallFrame {
    unsigned char contextState[0x28];
    VMAbcFile* environment;
};

struct Tracer {
    unsigned char interpreterState[0x20];
    CallFrame* context;
};

struct State {
    Tracer* state;
    void exec_decrement_i();
};

extern "C" void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1(State*, uint32_t, RuntimeType*, uint32_t);

void State::exec_decrement_i()
{
    RuntimeType* type = state->context->environment->domain->primitives->expectedType;
    Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1(this, 0xc1, type, 0x99);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_decrement_i

// @f4 0x1420e2520  Scaleform/gfx/as3/as3_codeexecute.cpp:1573
namespace ns_Scaleform_GFx_AS3_VM_exec_decrement_i {
// Fills the two out-parameters and returns a status flag.  src: traced callee
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(void* pObject, void* pValue, void* pFlags);

// Releases the object's held resource.  src: traced callee
extern "C" void Scaleform_GFx_AS3_Value_SetSInt32(void* pObject, uint32_t uFlags);

// The held object.  src: reasoned name
struct HeldObject {
    uint8_t m_pad00[0x10];
    uint32_t m_uField10;   // +0x10
};

// The owner.  src: reasoned name
struct VM {
    uint8_t m_pad00[0x40];
    HeldObject* m_pField40;   // +0x40
    void exec_decrement_i();
};

// Releases the held resource when the status flag is set.  src: reasoned name
void VM::exec_decrement_i()
{
    HeldObject* pObject = m_pField40;

    uint32_t uValue;
    uint64_t uFlags;

    bool* pStatus = (bool*)Scaleform_GFx_AS3_Value_Convert2Int32(pObject, &uValue, &uFlags);

    if (*pStatus) {
        Scaleform_GFx_AS3_Value_SetSInt32(pObject, (uint32_t)uFlags);
        --pObject->m_uField10;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_decrement_i

// @f4 0x1420e28b0  Scaleform/gfx/as3/as3_tracer.cpp:1270
namespace ns_Scaleform_GFx_AS3_TR_State_exec_divide {
struct State;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_1f8;

struct State
{
	Type1_0* pTracer;
    void exec_divide();
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x1f8];
	Type5_1f8* p1f8;
};

struct Type5_1f8
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(State*, unsigned int, unsigned __int64, unsigned int);

void State::exec_divide()
{
	Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(this, 0xa3, pTracer->p20->p28->p28->p1f8->uc8, 0x7f);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_divide

// @f4 0x1420e28e0  Scaleform/gfx/as3/as3_codeexecute.cpp:1385
namespace ns_Scaleform_GFx_AS3_VM_exec_divide {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" double Scaleform_GFx_AS3_ToType_double_tmp;

namespace Scaleform {

struct MemoryHeap
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.References.First = 0;
                value.References.Second = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2NumberInline(double& result) const;
    __declspec(noalias) void SetNumber(double number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        double VNumber;
        struct { void* First; void* Second; } References;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_divide();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

class NumberConversion
{
public:
    NumberConversion(const Value& value, double& number)
        : Result(value.Convert2NumberInline(number))
    {
    }

    bool Succeeded() const { return Result; }

private:
    CheckResult Result;
};

inline ConversionStatus ConvertOperand(Value& operand, ConversionStatus passed)
{
    double converted;
    if (IsConversionSuccessful(passed) && NumberConversion(operand, converted).Succeeded())
    {
        operand.SetNumber(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

struct OperandView
{
    double& Reference;
    const bool Passed;
    OperandView(double& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    double& Get() const { return Reference; }
};

inline OperandView SelectOperand(double& normal, double& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420e28e0
void VM::exec_divide()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertOperand(right, ConversionSucceeded);
    const double divisor =
        SelectOperand(right.value.VNumber, Scaleform_GFx_AS3_ToType_double_tmp, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertOperand(left, passed);
    double* operand = &Scaleform_GFx_AS3_ToType_double_tmp;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VNumber;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand /= divisor;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_divide

// @f4 0x1420e2a30  Scaleform/gfx/as3/as3_tracer.cpp:2269
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_TR_State_exec_dup {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (Scaleform_String_InitStruct_vftable) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = Scaleform_String_InitStruct_vftable; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            class Traits
            {
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                InstanceTraits::Traits& GetITraitsBoolean() const;
                InstanceTraits::Traits& GetITraitsNumber() const;
                InstanceTraits::Traits& GetITraitsSInt() const;
                InstanceTraits::Traits& GetITraitsUInt() const;
                InstanceTraits::Traits& GetITraitsNull() const;
                InstanceTraits::Traits& GetITraitsVoid() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object;
            class Value;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            WeakProxy* p = (WeakProxy*)Bonus;
                            if (--p->RefCount == 0)
                                Scaleform_Memory_pGlobalHeap->Free(p);
                        }
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                Value(InstanceTraits::Traits& tr) { Bonus = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++((WeakProxy*)Bonus)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = (WeakProxy*)Bonus;
                    if (--p->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_AS3_All;
extern unsigned int S9_AS3_All;
void __cdecl atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(S9_AS3_All & 1))
                {
                    S9_AS3_All |= 1;
                    ::new (&v_AS3_All) Value();
                    atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
                }
                return v_AS3_All;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: the traits of the primitive types
            struct VMTraitsTable
            {
                char unk00[0x1f0];
                ClassTraits::Traits* TraitsBoolean;
                ClassTraits::Traits* TraitsNumber;
                ClassTraits::Traits* TraitsSInt;
                ClassTraits::Traits* TraitsUInt;
                char unk210[0x58];
                InstanceTraits::Traits* TraitsNull;
                InstanceTraits::Traits* TraitsVoid;
            };

            inline InstanceTraits::Traits& VM::GetITraitsBoolean() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsBoolean->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsSInt() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsSInt->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsUInt() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsUInt->GetInstanceTraits(); }
            inline InstanceTraits::Traits& VM::GetITraitsNull() const { return *reinterpret_cast<const VMTraitsTable*>(this)->TraitsNull; }
            inline InstanceTraits::Traits& VM::GetITraitsVoid() const { return *reinterpret_cast<const VMTraitsTable*>(this)->TraitsVoid; }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_dup = 0x2a,
                        op_dup_nrc = 0x69
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);
                VM& GetVM() const { return pContext->pFile->GetVM(); }
                bool IsNotRefCountedType(const Traits* tr) const
                {
                    const VM& vm = GetVM();
                    return tr == &vm.GetITraitsBoolean() || tr == &vm.GetITraitsVoid() || tr == &vm.GetITraitsNull() || tr == &vm.GetITraitsSInt() || tr == &vm.GetITraitsUInt() || tr == &vm.GetITraitsNumber();
                }

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_dup();

                private:
                    const Traits* GetValueTraits(const Value& v) const;

                public:

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420e2a30
                void State::exec_dup()
                {
                    Tracer& tr = GetTracer();
                    if (tr.IsNotRefCountedType(GetValueTraits(OpStack.Back())))
                        tr.PushNewOpCode(Abc::Code::op_dup_nrc);
                    else
                        tr.PushNewOpCode(Abc::Code::op_dup);
                    PushOp(Value::GetUndefined());
                    OpStack.Back().AssignUnsafe(OpStack[OpStack.GetSize() - 2]);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_dup
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e2d60  Scaleform/gfx/as3/as3_codeexecute.cpp:126
namespace ns_Scaleform_GFx_AS3_VM_exec_dxns {
struct Obj
{
    char pad00[0x20];
    uint32_t refs;              // 0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Obj* object) throw();

struct SmartPtr
{
    uintptr_t value;

    explicit SmartPtr(Obj* object) throw() : value((uintptr_t)object)
    {
        AddRef();
    }
    ~SmartPtr() throw() { Release(); }

    void AddRef() throw()
    {
        Obj* object = (Obj*)value;
        if (object)
        {
            object->refs++;
            object->refs &= 0x8fbfffff;
        }
    }
    void Release() throw()
    {
        if (value)
        {
            if (value & 1)
            {
                value = value - 1;
            }
            else
            {
                Obj* object = (Obj*)value;
                uint32_t bits = object->refs;
                if (bits & 0x3fffff)
                {
                    object->refs = bits - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                }
            }
        }
    }
    SmartPtr& operator=(const SmartPtr& other) throw()
    {
        if (&other != this)
        {
            if (other.value)
                ((Obj*)other.value)->refs = (((Obj*)other.value)->refs + 1) & 0x8fbfffff;
            Release();
            value = other.value;
        }
        return *this;
    }
};

struct CallFrame
{
    char pad00[0x28];
    void* table;                // 0x28
};

struct VM
{
    char pad00[0x280];
    SmartPtr current; // 0x280
    void exec_dxns(CallFrame* source, unsigned long index);
};

Obj* Scaleform_GFx_AS3_VMFile_GetInternedNamespace(void* table, uint32_t index) throw();

void VM::exec_dxns(CallFrame* cf, unsigned long index)
{
    SmartPtr object(Scaleform_GFx_AS3_VMFile_GetInternedNamespace(cf->table, index));
    current = object;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_dxns

// @f4 0x1420e31a0  Scaleform/gfx/as3/as3_codeexecute.cpp:1475
namespace ns_Scaleform_GFx_AS3_VM_exec_equals {
struct Object;
struct Object2;
struct MemoryHeap;
struct VM;

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    Object2* m8;
    void* m10;
    void* m18;
};

struct Object2
{
    int32_t m0;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object*);
};

struct VM
{
    uint8_t pad0[0x40];
    Object* m40;
    void exec_equals();
};

struct Object5
{
    uint8_t m0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" Object5* Scaleform_GFx_AS3_AbstractEqual(void*, void*, void*, void*);
extern "C" void Scaleform_GFx_AS3_Value_SetBool(void*, uint8_t);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

void VM::exec_equals()
{
    struct Stack
    {
        uint32_t m0;
        uint8_t pad4[0x4];
        Object* m8;
        void* m10;
        void* m18;
        Object* m20;
    };

    Stack stack;
    uint8_t result;
    uint8_t dummy;

    Object* value = m40;
    uint32_t flags = value->m0;
    stack.m0 = flags;
    stack.m8 = *(Object**)((uint8_t*)value + 0x8);
    stack.m10 = *(void**)((uint8_t*)value + 0x10);
    stack.m18 = *(void**)((uint8_t*)value + 0x18);
    m40 = (Object*)((uint8_t*)value - 0x20);
    stack.m20 = (Object*)((uint8_t*)value - 0x20);

    Object5* check = Scaleform_GFx_AS3_AbstractEqual(&dummy, &result, (Object*)((uint8_t*)value - 0x20), &stack);
    if (*(uint8_t*)check != 0)
    {
        Scaleform_GFx_AS3_Value_SetBool(stack.m20, result);
    }

    uint32_t valueFlags = stack.m0;
    if ((int)(valueFlags & 0x1f) > 9)
    {
        if (((uint8_t)(valueFlags >> 9) & 1) != 0)
        {
            Object* ref = stack.m8;
            if (--ref->m0 != 0)
            {
                return;
            }
            Scaleform_Memory_pGlobalHeap->vf12(ref);
            return;
        }
        Scaleform_GFx_AS3_Value_ReleaseInternal(&stack);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_equals

// @f4 0x1420e32f0  Scaleform/gfx/as3/as3_codeexecute.cpp:1154
namespace ns_Scaleform_GFx_AS3_VM_exec_esc_xattr {
// Minimal stand-ins for the Scaleform types this function touches.
namespace Scaleform {

struct MemoryHeap;

struct ASStringNode {
    char reserved[0x18];
    int refCount;
};

struct ASString {
    ASStringNode* node;
};

struct StringBuffer {
    char* data;
    size_t length;
    char reserved[0x20];
};

namespace GFx {

struct ASStringManager {
    char reserved[0x40];
    ASStringNode builtinNode;
    char reserved2[0x10];

    ASStringNode* CreateStringNode(const char* text, size_t length);
};

struct StringManagerHolder {
    char reserved[0x208];
    ASStringManager* manager;
};

namespace AS3 {

struct ValueStack {
    void* top;
};

struct CheckResult {
    bool Result;
    CheckResult(bool r) : Result(r) {}
    bool operator !() const { return !Result; }
    operator bool() const { return Result; }
};

struct Value {
    char reserved[0x10];
    ASString string;
};

class VM {
public:
    void exec_esc_xattr();

private:
    void* vtable;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    char reserved0[5];
    StringManagerHolder& StringManagerRef;
    char reserved1[0x28];
    ValueStack OpStack;
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" {
void Scaleform_GFx_AS3_Value_Assign_ASString(void* self, const void* str);
bool* Scaleform_GFx_AS3_Value_Convert2String_ASString(void* self, void* result, void* str);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
void Scaleform_StringBuffer_ctor_SF_String_2(void* buffer, void* heap);
void Scaleform_StringBuffer_dtor(void* buffer);
void Scaleform_GFx_AS3_Instances_fl_XML_EscapeElementValue(void* buffer, const void* str);
void* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void* manager, const char* text, size_t length);
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const char str_empty[];

// src: PC_PDB_2019 0x1420e32f0
void Scaleform::GFx::AS3::VM::exec_esc_xattr()
{
    CheckResult success(true);
    Scaleform::GFx::AS3::Value* value = static_cast<Scaleform::GFx::AS3::Value*>(OpStack.top);
    Scaleform::GFx::StringManagerHolder& managerRef = StringManagerRef;
    {
        Scaleform::ASString buf;
        buf.node = &managerRef.manager->builtinNode;
        ++buf.node->refCount;
        bool converted;
        bool* result = Scaleform_GFx_AS3_Value_Convert2String_ASString(value, &converted, &buf);
        if (*result) {
            Scaleform_GFx_AS3_Value_Assign_ASString(value, &buf);
        } else {
            success = false;
        }
        Scaleform::ASStringNode* bufNode = buf.node;
        if (--bufNode->refCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(bufNode);
    }
    if (!success) return;

    Scaleform::StringBuffer escaped;
    Scaleform_StringBuffer_ctor_SF_String_2(&escaped, Scaleform_Memory_pGlobalHeap);
    {
        Scaleform::ASString text;
        text.node = value->string.node;
        ++text.node->refCount;
        Scaleform_GFx_AS3_Instances_fl_XML_EscapeElementValue(&escaped, &text);
        Scaleform::ASStringNode* textNode = text.node;
        if (--textNode->refCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(textNode);
    }
    Scaleform::ASStringNode* node = static_cast<Scaleform::ASStringNode*>(
        Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(managerRef.manager, escaped.data ? escaped.data : str_empty, escaped.length));
    {
        Scaleform::ASStringNode* wrappedNode = node;
        Scaleform::ASString wrapped;
        wrapped.node = wrappedNode;
        ++wrappedNode->refCount;
        Scaleform_GFx_AS3_Value_Assign_ASString(value, &wrapped);
        if (--wrappedNode->refCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(wrappedNode);
    }
    Scaleform_StringBuffer_dtor(&escaped);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_esc_xattr

// @f4 0x1420e34b0  Scaleform/gfx/as3/as3_codeexecute.cpp:1134
namespace ns_Scaleform_GFx_AS3_VM_exec_esc_xelem {
class ASStringNode
{
public:
    void Scaleform_GFx_ASStringNode_ReleaseNode();  // ReleaseNode

    uint8_t unk00[0x18];
    int32_t refCount;  // 18
};

struct ASString
{
    ASStringNode* node;

    void Release()
    {
        ASStringNode* current = node;
        if (--current->refCount == 0)
            current->Scaleform_GFx_ASStringNode_ReleaseNode();
    }
};

class VM;

struct Error
{
    int32_t id;       // 00
    ASString message; // 08
};

Error* Scaleform_GFx_AS3_VM_Error_ctor(Error* error, int32_t id, VM& vm);

struct TypeInfo;
extern TypeInfo Scaleform_GFx_AS3_fl_VerifyErrorTI;


class XMLSupport
{
public:
    virtual ~XMLSupport();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual CheckResult Slot08(VM& vm, void* argument);

    uint8_t unk08[0x20];
    bool Enabled;  // 28
};

class VM
{
public:
    void ThrowErrorInternal(const Error& error, const TypeInfo& type);  // ThrowError
    void exec_esc_xelem();

    uint8_t unk00[0x38];
    XMLSupport* callable;  // 38
    void* argument;      // 40
};

void VM::exec_esc_xelem()
{
    if (!callable->Enabled) {
        Error error;
        ThrowErrorInternal(*Scaleform_GFx_AS3_VM_Error_ctor(&error, 1001, *this), Scaleform_GFx_AS3_fl_VerifyErrorTI);
        error.message.Release();
    } else {
        callable->Slot08(*this, argument);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_esc_xelem

// @f4 0x1420e4830  Scaleform/gfx/as3/as3_tracer.cpp:896
namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlex {
// The AS3 object model, cut down to the members this opcode handler walks through.
// src: PDB 1.10.155
struct AS3Traits;
struct AS3VM;
struct AS3File;
struct AS3CallFrame;
struct Tracer;

// The pointer half of an AS3 value that holds a class or instance traits object.
struct AS3TraitsPtr {
    AS3Traits* pObject;
};

// A traits object, reached through the file the tracer is running.  src: PDB 1.10.155
struct AS3Traits {
    char pad00[0xC8];
    AS3TraitsPtr ITraits;
};

// The traits of the object currently executing; 0x1D8 is TraitsObject.pObject.  src: PDB 1.10.155
struct AS3VM {
    char pad00[0x1D8];
    AS3TraitsPtr TraitsObject;
};

// A compiled script file; keeps the VM it belongs to.  src: PDB 1.10.155
struct AS3File {
    char pad00[0x28];
    AS3VM* VMRef;
};

// The call frame being traced.  src: PDB 1.10.155
struct AS3CallFrame {
    char pad00[0x28];
    AS3File* pFile;
};

// The tracer that records the translated opcodes.  src: PDB 1.10.155
struct Tracer {
    char pad00[0x20];
    AS3CallFrame* CF;
};

// The low half of an AS3 value.  src: PDB 1.10.155
union VStruct {
    int VInt;
    AS3VM* VObj;
    AS3Traits* ITr;
};

// The high half of a struct-shaped AS3 value.  src: PDB 1.10.155
union V2U {
    AS3VM* VObj;
    const AS3Traits* pTraits;
};

// The struct view of an AS3 value.  src: PDB 1.10.155
struct VU {
    VStruct _1;
    V2U _2;
};

// A 32-byte tagged AS3 value as kept on the operand stack.  src: PDB 1.10.155
struct Value {
    unsigned int Flags;
    void* pWeakProxy;
    VU VS;
};

// The dynamic array of AS3 values; 0x18 holds the heap the block came from.  src: PDB 1.10.155
struct AS3ValueArray {
    Value* Data;
    uint64_t Size;
    uint64_t Capacity;
    void* pHeap;
};

// One translated opcode being traced; only the tracer and the operand stack are read here.
// src: PDB 1.10.155
struct State {
    Tracer* pTracer;
    char pad08[0x30];
    AS3ValueArray OpStack;
    void exec_getlex(unsigned long mn_index);
};

// Tracer::PushNewOpCode records the opcode and its operand size.  src: PDB 1.10.155
void Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(Tracer* pTracer, unsigned opcode, unsigned mn_index);

// Grows the value array without constructing the new tail element.
// src: PDB 1.10.155
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(AS3ValueArray* pArray, void* pHeap, uint64_t newSize);

// Scaleform::GFx::AS3::TR::State::exec_getlex: traces a getlex instruction and pushes the
// traits object it looks up.  src: PDB 1.10.155
void State::exec_getlex(unsigned long mn_index)
{
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(pTracer, 0x60, mn_index);

    AS3Traits* pObject = pTracer->CF->pFile->VMRef->TraitsObject.pObject->ITraits.pObject;

    AS3ValueArray* pOpStack = &OpStack;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(pOpStack, pOpStack->pHeap, pOpStack->Size + 1);

    Value v;
    Value* pScratch = &v;

    Value* pValue = &pOpStack->Data[pOpStack->Size - 1];
    if (pValue != nullptr)
    {
        pValue->VS._1.ITr = pObject;
        pValue->Flags = 8;
        pValue->VS._2 = pScratch->VS._2;
        pValue->pWeakProxy = nullptr;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlex

// @f4 0x1420e4c60  Scaleform/gfx/as3/as3_tracer.cpp:1606
namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlocal0 {
// 32-byte script value.
struct Value
{
    uint32_t flags;
    uint32_t bonus;
    void* object;
    void* unk10;
    void* unk18;

    void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(const Value& other);
};

// Array of values with its heap pointer after the capacity.
struct ScriptValueArray
{
    Value* data;
    size_t size;
    size_t capacity;
    void* heap;

    void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* arrayHeap, size_t newSize);
    void PushBack(const Value& value)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(heap, size + 1);
        data[size - 1].Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(value);
    }
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(void* vm, uint32_t code);

struct State
{
    void* vm;
    void* unk08;
    void* unk10;
    Value* registers;
    void* unk20;
    void* unk28;
    void* unk30;
    ScriptValueArray values;

    void Scaleform_GFx_AS3_TR_State_exec_getlocal0();
};

// Pushes a copy of register 0 onto the value array (opcode 0xd0).
void State::Scaleform_GFx_AS3_TR_State_exec_getlocal0()
{
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(vm, 0xd0);
    values.PushBack(registers[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlocal0

// @f4 0x1420e4d40  Scaleform/gfx/as3/as3_tracer.cpp:1619
namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlocal1 {
// 32-byte script value.
struct Value
{
    uint32_t flags;
    uint32_t bonus;
    void* object;
    void* unk10;
    void* unk18;

    void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(const Value& other);
};

// Array of values with its heap pointer after the capacity.
struct ScriptValueArray
{
    Value* data;
    size_t size;
    size_t capacity;
    void* heap;

    void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* arrayHeap, size_t newSize);
    void PushBack(const Value& value)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(heap, size + 1);
        data[size - 1].Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(value);
    }
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(void* vm, uint32_t code);

struct State
{
    void* vm;
    void* unk08;
    void* unk10;
    Value* registers;
    void* unk20;
    void* unk28;
    void* unk30;
    ScriptValueArray values;

    void Scaleform_GFx_AS3_TR_State_exec_getlocal1();
};

// Pushes a copy of register 1 onto the value array (opcode 0xd1).
void State::Scaleform_GFx_AS3_TR_State_exec_getlocal1()
{
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(vm, 0xd1);
    values.PushBack(registers[1]);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlocal1

// @f4 0x1420e4e20  Scaleform/gfx/as3/as3_tracer.cpp:1632
namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlocal2 {
// 32-byte script value.
struct Value
{
    uint32_t flags;
    uint32_t bonus;
    void* object;
    void* unk10;
    void* unk18;

    void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(const Value& other);
};

// Array of values with its heap pointer after the capacity.
struct ScriptValueArray
{
    Value* data;
    size_t size;
    size_t capacity;
    void* heap;

    void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* arrayHeap, size_t newSize);
    void PushBack(const Value& value)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(heap, size + 1);
        data[size - 1].Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(value);
    }
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(void* vm, uint32_t code);

struct State
{
    void* pTracer;
    void* BCP;
    void* unk10;
    Value* registers;
    void* unk20;
    void* unk28;
    void* unk30;
    ScriptValueArray values;

    void Scaleform_GFx_AS3_TR_State_exec_getlocal2();
};

// Pushes a copy of register 2 onto the value array (opcode 0xd2).
void State::Scaleform_GFx_AS3_TR_State_exec_getlocal2()
{
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(pTracer, 0xd2);
    values.PushBack(registers[2]);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlocal2

// @f4 0x1420e4f00  Scaleform/gfx/as3/as3_tracer.cpp:1645
namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlocal3 {
// 32-byte script value.
struct Value
{
    uint32_t flags;
    uint32_t bonus;
    void* object;
    void* unk10;
    void* unk18;

    void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(const Value& other);
};

// Array of values with its heap pointer after the capacity.
struct ScriptValueArray
{
    Value* data;
    size_t size;
    size_t capacity;
    void* heap;

    void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* arrayHeap, size_t newSize);
    void PushBack(const Value& value)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(heap, size + 1);
        data[size - 1].Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_Construct(value);
    }
};

struct ScriptValueSource
{
    const Value& GetValue() const { return *reinterpret_cast<const Value*>(reinterpret_cast<const uint8_t*>(this) + 0x60); }
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(void* vm, uint32_t code);

struct State
{
    void* vm;
    void* unk08;
    void* unk10;
    ScriptValueSource* source;
    void* unk20;
    void* unk28;
    void* unk30;
    ScriptValueArray values;

    void Scaleform_GFx_AS3_TR_State_exec_getlocal3();
};

// Pushes a copy of the source's value onto the value array.
void State::Scaleform_GFx_AS3_TR_State_exec_getlocal3()
{
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(vm, 0xd3);
    values.PushBack(source->GetValue());
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlocal3

// @f4 0x1420e4fe0  Scaleform/gfx/as3/as3_tracer.cpp:919
namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlocal {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    class Value {
    public:
        char pad[0x20];
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_getlocal = 0x62 };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op, UPInt arg);
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_getlocal(unsigned long reg_ind);

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;  // 38
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420e4fe0
void TR::State::exec_getlocal(unsigned long reg_ind)
{
    pTracer->PushNewOpCode(Abc::Code::op_getlocal, reg_ind);
    PushOp(GetRegister(reg_ind));
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_getlocal

// @f4 0x1420e51c0  Scaleform/gfx/as3/as3_vm.cpp:3469
namespace ns_Scaleform_GFx_AS3_VM_exec_getproperty {
namespace Scaleform
{
// src: reasoned names for the heap interface
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void AddRef();
    virtual void Release() throw();
    virtual void* Alloc(size_t);
    virtual void* Alloc(size_t, size_t);
    virtual void* AllocAutoHeap(const void*, size_t);
    virtual void* AllocAutoHeap(const void*, size_t, size_t);
    virtual void* Realloc(void*, size_t);
    virtual void* AllocSysDirect(size_t);
    __declspec(nothrow) virtual void Free(void*) throw();
};

namespace GFx
{
// src: PC_PDB_2019 0x1421aca00; reasoned field names
struct ASStringNode
{
    const char* Data;
    void* Manager;
    ASStringNode* Lowercase;
    unsigned RefCount;

    __declspec(nothrow) void ReleaseNode() throw();
    void Release() throw()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

// src: reasoned name for ownership of a string node
class ASString
{
    ASStringNode* Node;

public:
    ~ASString() throw()
    {
        Node->Release();
    }
};
}
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM;
class VMFile;
class Value;
class Multiname;
struct TypeInfo;

extern const TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;
extern const TypeInfo Scaleform_GFx_AS3_fl_ReferenceErrorTI;

namespace Abc
{
class Multiname;
}

// src: reasoned name for the weak reference stored in a value
struct WeakRef
{
    unsigned RefCount;
};

__declspec(nothrow) void Scaleform_GFx_AS3_Value_ReleaseInternal(Value*) throw();

// src: PC_PDB_2019 0x1420b4580 and 0x1420b4f60; reasoned fields and kind names
class Value
{
public:
    enum KindType
    {
        Undefined = 0,
        Number = 4,
        LastNonRefCounted = 9,
        String = 10,
        FirstNullableObject = 12,
        LastNullableObject = 15,
        KindMask = 0x1f,
    };

    union Extra
    {
        size_t Bits;
        WeakRef* Weak;
    };

    class Owner
    {
        Value& Operand;
        const Extra Bonus;
        const unsigned Flags;

    public:
        Owner(Value& operand, Value& source) throw()
            : Operand(operand), Bonus(source.Bonus), Flags(source.Flags)
        {
            Operand.Payload.First = source.Payload.First;
            const size_t second = source.Payload.Second;
            source.Flags = Undefined;
            Operand.Payload.Second = second;
            Operand.Flags = Flags;
            Operand.Bonus = Bonus;
        }

        KindType GetKind() const { return static_cast<KindType>(Flags & KindMask); }

        bool IsPrimitive() const
        {
            KindType kind = GetKind();
            return kind <= Number || kind == String;
        }

        ~Owner() throw()
        {
            if (GetKind() > LastNonRefCounted)
            {
                if (static_cast<unsigned char>(Flags >> 9) & 1)
                {
                    if (--Bonus.Weak->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(Bonus.Weak);
                }
                else
                    Scaleform_GFx_AS3_Value_ReleaseInternal(&Operand);
            }
        }
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & KindMask); }

    bool IsNull() const
    {
        KindType kind = GetKind();
        return ((kind >= FirstNullableObject && kind <= LastNullableObject) || kind == String) &&
               Payload.First == 0;
    }

    bool IsNullOrUndefined() const { return GetKind() == Undefined || IsNull(); }

    bool IsPrimitive() const
    {
        KindType kind = GetKind();
        return kind <= Number || kind == String;
    }

    bool IsRefCounted() const { return GetKind() > LastNonRefCounted; }

private:
    unsigned Flags;
    Extra Bonus;
    struct
    {
        size_t First;
        size_t Second;
    } Payload;
};

// src: PC_PDB_2019 0x1420614a0 and 0x14206ccf0; reasoned field names
class Multiname
{
public:
    __declspec(nothrow) Multiname(VMFile& file, const Abc::Multiname& mn) throw();
    __declspec(nothrow) ~Multiname() throw();

private:
    unsigned Flags;
    void* Namespace;
    Value Name;
};

// src: reasoned fields for the operand stack, register file and scope stack
class ValueStack
{
public:
    Value* Current;
    Value* Reserve;
    void* CurrentPage;
    void* FreePages;
};
class ValueRegisterFile
{
    Value* Registers;
    Value* Reserve;
    void* CurrentPage;
    void* FreePages;
    size_t Size;
};
struct ScopeStack
{
    Value* Data;
    size_t Size;
    size_t Capacity;
    MemoryHeap* Heap;
};

// src: PC_PDB_2019 0x1420e51c0
class VM
{
    virtual ~VM();
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    class StringManager& StringManagerRef;
    void* GC;
    class FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    class XMLSupport* XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeStack Scopes;
    bool HandleException;

    // src: reasoned names for the ActionScript runtime errors
    enum ErrorID
    {
        NullPointerError = 1009,
        UndefinedPointerError = 1010,
        ReadSealedError = 1069
    };

    class Error
    {
    public:
        __declspec(nothrow) Error(ErrorID id, VM& vm) throw();

    private:
        ErrorID ID;
        ASString Message;
    };

    __declspec(nothrow) void ThrowErrorInternal(const Error& error, const TypeInfo& type) throw();

public:
    void exec_getproperty(VMFile& file, const Abc::Multiname& mn);

    ValueStack& GetOpStack() { return OpStack; }

    void ThrowTypeError(ErrorID id) throw() { ThrowErrorInternal(Error(id, *this), Scaleform_GFx_AS3_fl_TypeErrorTI); }
    void ThrowReferenceError(const Error& error) throw() { ThrowErrorInternal(error, Scaleform_GFx_AS3_fl_ReferenceErrorTI); }

    friend class StackReader;
};

// src: PC_PDB_2019 0x14206bfe0; reasoned fields for the collector links
class GASRefCountBase
{
protected:
    virtual ~GASRefCountBase();
    void* Collector;
    GASRefCountBase* Prev;
    GASRefCountBase* Next;
    unsigned RefCount;
};

// src: PC_PDB_2019 0x1420e51c0
class VMFile : public GASRefCountBase
{
    VM& VMRef;

public:
    VM& GetVM() const { return VMRef; }
};

// src: PC_PDB_2019 0x1420c38d0 and 0x1420835b0
class StackReader
{
protected:
    explicit StackReader(VM& vm) throw() : Vm(vm), OpStack(vm.GetOpStack()) {}
    __declspec(nothrow) void Read(Multiname& name) throw();

    Value& Top() const { return *OpStack.Current; }

public:
    void CheckObject(const Value& object) const throw()
    {
        if (object.IsNullOrUndefined())
            Vm.ThrowTypeError(object.IsNull() ? VM::NullPointerError : VM::UndefinedPointerError);
    }

private:
    VM& Vm;
    ValueStack& OpStack;
};

// src: reasoned name for the receiver and resolved multiname of a property operation
class ReadValueMN : public StackReader
{
public:
    Multiname Name;
    Value* Object;

    ReadValueMN(VMFile& file, const Abc::Multiname& mn) throw() : StackReader(file.GetVM()), Name(file, mn)
    {
        Read(Name);
        Object = &Top();
        CheckObject(*Object);
    }
};

// src: PC_PDB_2019 0x1420aa950; reasoned result field
class CheckResult
{
public:
    operator bool() const throw() { return Success; }

private:
    bool Success;
};

__declspec(nothrow) CheckResult GetPropertyUnsafe(VM& vm, const Value& object, const Multiname& name, Value& result) throw();

// src: PC_PDB_2019 0x1420e51c0
void VM::exec_getproperty(VMFile& file, const Abc::Multiname& mn)
{
    ReadValueMN args(file, mn);
    if (HandleException)
        return;

    Value _this;
    Value::Owner owner(_this, *args.Object);
    if (!GetPropertyUnsafe(*this, _this, args.Name, *args.Object))
    {
        if (HandleException)
            return;

        if (owner.IsPrimitive())
            return ThrowReferenceError(Error(ReadSealedError, *this));
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_getproperty

// @f4 0x1420e53a0  Scaleform/gfx/as3/as3_tracer.cpp:1418
namespace ns_Scaleform_GFx_AS3_TR_State_exec_getscopeobject {
namespace Scaleform {

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    const void* pHeap;

    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, int SID, class SizePolicy>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;

    void PushBack(const T& val) {
        Data.PushBack(val);
    }

    T& Back() {
        return Data.Data[Data.Size - 1];
    }

    const T& operator[](size_t i) const {
        return Data.Data[i];
    }
};

namespace GFx {
namespace AS3 {

namespace Abc {
namespace Code {
enum OpCode {
    op_getscopeobject = 0x65
};
} // namespace Code
} // namespace Abc

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

namespace TR {
class State;
} // namespace TR

class Tracer {
    friend class TR::State;
    void PushNewOpCode(Abc::Code::OpCode opcode, size_t arg);
};

namespace TR {

class State {
public:
    Tracer* pTracer;
    uint64_t BCP;
    uint64_t OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;

    void exec_getscopeobject(unsigned long scope_index);
};

// src: PC_PDB_2019 0x1420e53a0
void State::exec_getscopeobject(unsigned long scope_index) {
    pTracer->PushNewOpCode(Abc::Code::op_getscopeobject, scope_index);
    OpStack.PushBack(ScopeStack[scope_index]);
    OpStack.Back().Flags &= ~0x100u;
}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_getscopeobject

// @f4 0x1420e6330  Scaleform/gfx/as3/as3_tracer.cpp:1111
namespace ns_Scaleform_GFx_AS3_TR_State_exec_hasnext {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++pdata)
            ::new (pdata) T();
    }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    T& Back() { return this->Data[this->Size - 1]; }

    __forceinline void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    __forceinline void PopBack() { Resize(this->Size - 1); }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    class Value {
    public:
        Value() : Flags(0), Bonus(nullptr) {}

        enum TraceNullType { NotNull, Null };

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_hasnext = 0x1f };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Traits;

    namespace InstanceTraits {
        class Traits;
    }

    // Reasoned layouts: only the members this unit reads.
    namespace ClassTraits {
        class Traits {
        public:
            const AS3::Traits& GetInstanceTraits() const { return *pInstanceTraits; }
            InstanceTraits::Traits& GetITraits() const { return *pITraits; }

            char pad00[0xc8];
            union {
                AS3::Traits* pInstanceTraits;           // C8 (as the base class)
                InstanceTraits::Traits* pITraits;       // C8
            };
        };
    }

    class VM {
    public:
        const Traits& GetITraitsBoolean() const { return pTraitsBoolean->GetInstanceTraits(); }
        const Traits& GetITraitsNumber() const { return pTraitsNumber->GetInstanceTraits(); }
        const Traits& GetITraitsSInt() const { return pTraitsInt->GetInstanceTraits(); }
        InstanceTraits::Traits& GetITraitsSIntInstance() const { return pTraitsInt->GetITraits(); }
        const Traits& GetITraitsUInt() const { return pTraitsUInt->GetInstanceTraits(); }
        const Traits& GetITraitsNull() const { return *pITraitsNull; }
        const Traits& GetITraitsVoid() const { return *pITraitsVoid; }

        char pad00[0x1f0];
        ClassTraits::Traits* pTraitsBoolean;  // 1F0
        ClassTraits::Traits* pTraitsNumber;   // 1F8
        ClassTraits::Traits* pTraitsInt;      // 200
        ClassTraits::Traits* pTraitsUInt;     // 208
        char pad210[0x268 - 0x210];
        Traits* pITraitsNull;                 // 268
        Traits* pITraitsVoid;                 // 270
    };

    class VMAbcFile {
    public:
        char pad00[0x28];
        VM* pVM;  // 28
    };

    class CallFrame {
    public:
        char pad00[0x28];
        VMAbcFile* pFile;  // 28
    };

    class Tracer {
    public:
        VM& GetVM() const { return *pCallFrame->pFile->pVM; }

    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op);

        char pad00[0x20];
        CallFrame* pCallFrame;  // 20
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_hasnext();
            void PushOp(InstanceTraits::Traits& tr, Value::TraceNullType isNull);

            Tracer& GetTracer() const { return *pTracer; }

        private:
            const Traits* GetValueTraits(const Value& v) const;

        public:

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;     // 38
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;  // 58
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420e6330
void TR::State::exec_hasnext()
{
    GetTracer().PushNewOpCode(Abc::Code::op_hasnext);
    OpStack.PopBack();
    OpStack.PopBack();
    PushOp(GetTracer().GetVM().GetITraitsSIntInstance(), Value::NotNull);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_hasnext

// @f4 0x1420e6520  Scaleform/gfx/as3/as3_tracer.cpp:2681
namespace ns_Scaleform_GFx_AS3_TR_State_exec_if {
// src: PC_PDB_2019 0x1420e6520 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, member, method, enumeration, enumerator and parameter names, layouts, base
// classes, template arguments)
namespace Scaleform
{
    class MemoryHeap;

    template <int Id>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <int Id>
    class AllocatorBaseDH
    {
    };

    // src: PDB 1.10.155 (Construct, ConstructArray): elements that may be moved in memory
    template <class Element>
    class ConstructorMov
    {
    public:
        static void Construct(void* place) { ::new (place) Element; }

        static void ConstructArray(void* place, unsigned __int64 elementCount)
        {
            Element* item = static_cast<Element*>(place);
            for (unsigned __int64 made = 0; made < elementCount; ++made, ++item)
            {
                Construct(item);
            }
        }
    };

    // src: PDB 1.10.155 (bases)
    template <class Element, int Id>
    struct AllocatorDH : AllocatorBaseDH<Id>, ConstructorMov<Element>
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class Element, class Store, class Growth>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapOwner, unsigned __int64 elementCount);

        Element* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    // src: PDB 1.10.155 (base, member, Resize): an array on the heap it names
    template <class Element, class Store, class Growth>
    struct ArrayDataDH : public ArrayDataBase<Element, Store, Growth>
    {
        void Resize(unsigned __int64 elementCount)
        {
            unsigned __int64 oldCount = this->Size;
            this->ResizeNoConstruct(pHeap, elementCount);
            if (elementCount > oldCount)
            {
                Store::ConstructArray(this->Data + oldCount, elementCount - oldCount);
            }
        }

        const MemoryHeap* pHeap;
    };

    template <class Contents> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, At, operator[], Back, PopBack)
    template <class Element, class Store, class Growth>
    class ArrayBase<ArrayDataDH<Element, Store, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Element& At(unsigned __int64 slot) { return Data.Data[slot]; }
        Element& operator[](unsigned __int64 slot) { return Data.Data[slot]; }
        Element& Back() { return At(Data.Size - 1); }

        void PopBack(unsigned __int64 howMany = 1) { Data.Resize(Data.Size - howMany); }

        ArrayDataDH<Element, Store, Growth> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Id, class Growth>
    class ArrayDH : public ArrayBase<ArrayDataDH<Element, AllocatorDH<Element, Id>, Growth> >
    {
    };

    namespace GFx
    {
        class ASStringNode;

        namespace AS3
        {
            class Object;
            class WeakProxy;
            class Tracer;

            namespace InstanceTraits
            {
                class Traits;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (member, the member access, the dereference, the conversion to a pointer): a counted
            // pointer to a collected object
            template <class Element>
            class SPtr
            {
            public:
                Element& operator*() const { return *pObject; }
                Element* operator->() const { return pObject; }
                operator Element*() const { return pObject; }

            private:
                Element* pObject;
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (class, enumeration, the enumerators used here)
                class Code
                {
                public:
                    enum OpCode
                    {
                        op_ifnlt = 0x0c,
                        op_ifnle = 0x0d,
                        op_ifngt = 0x0e,
                        op_ifnge = 0x0f,
                        op_ifeq = 0x13,
                        op_ifne = 0x14,
                        op_iflt = 0x15,
                        op_ifle = 0x16,
                        op_ifgt = 0x17,
                        op_ifge = 0x18,
                        op_ifstricteq = 0x19,
                        op_ifstrictne = 0x1a,
                        op_ifnlt_ti = 0x8a,
                        op_ifnle_ti = 0x8b,
                        op_ifngt_ti = 0x8c,
                        op_ifnge_ti = 0x8d,
                        op_ifeq_ti = 0x8e,
                        op_ifge_ti = 0x8f,
                        op_ifgt_ti = 0x9c,
                        op_ifle_ti = 0x9d,
                        op_iflt_ti = 0x9e,
                        op_ifne_ti = 0x9f,
                        op_ifgt_td = 0xbc,
                        op_ifle_td = 0xbd,
                        op_iflt_td = 0xbe,
                        op_ifne_td = 0xbf,
                        op_ifnlt_td = 0xc8,
                        op_ifnle_td = 0xc9,
                        op_ifngt_td = 0xca,
                        op_ifnge_td = 0xcb,
                        op_ifeq_td = 0xcc,
                        op_ifge_td = 0xcd
                    };
                };

                // src: PDB 1.10.155 (function name, template argument): a signed 24-bit operand of the byte code
                template <class T>
                int ReadS24(const T*, unsigned __int64&);

                template <>
                int ReadS24(const unsigned char*, unsigned __int64&);
            }

            // src: PDB 1.10.155 (class, member, GetParent): what the instances of a class or the class itself have
            class Traits
            {
            public:
                const Traits* GetParent() const { return pParent; }

            private:
                uint8_t unknown000[0x90];
                SPtr<const Traits> pParent;
                uint8_t unknown098[0x30];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (bases)
                class Traits : public AS3::Traits
                {
                };

                class CTraits : public Traits
                {
                };

                class Thunk : public CTraits
                {
                };

                class VTableInd : public CTraits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, member, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                private:
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                // src: PDB 1.10.155 (base)
                class ClassClass : public Traits
                {
                };

                // src: PDB 1.10.155 (base, members, GetThunkTraits, GetVTableTraits)
                class Function : public Traits
                {
                public:
                    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits; }
                    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits; }

                private:
                    SPtr<InstanceTraits::Thunk> ThunkTraits;
                    uint8_t unknown0d8[0x10];
                    SPtr<InstanceTraits::VTableInd> VTableTraits;
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (bases)
                    class Object : public Traits
                    {
                    };

                    class Namespace : public Object
                    {
                    };

                    class Boolean : public Object
                    {
                    };

                    class Number : public Object
                    {
                    };

                    class int_ : public Object
                    {
                    };

                    class uint : public Object
                    {
                    };

                    class String : public Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, GetTraits)
            class Object
            {
            public:
                Traits& GetTraits() { return *pTraits; }

            private:
                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (class, members, the kinds and the kind mask, Extra with its member and constructor, V1U
            // with the members used here, V2U, VStruct and VU with their members, the default constructor, GetKind,
            // IsString, IsObject, IsNull, GetObjectA, GetStringNode, GetInstanceTraits, GetClassTraits): an ActionScript
            // value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                enum
                {
                    kindMask = 0x1F
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                    InstanceTraits::Traits* ITr;
                    ClassTraits::Traits* CTr;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                Value() : Flags(kUndefined) {}

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                static bool IsString(const KindType kind) { return kind == kString; }
                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }

                // only an object or a string can be null
                bool IsNull() const
                {
                    const KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASStringNode* GetStringNode() const { return value.VS._1.VStr; }
                InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.ITr; }
                ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.CTr; }

            private:
                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (members, GetValueTraits and its parameter, the traits getters used here): the virtual
            // machine
            class VM
            {
            public:
                Traits& GetValueTraits(const Value& v) const;

                const ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass; }
                ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject; }
                const ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace; }
                const ClassTraits::Function& GetClassTraitsFunction() const { return *TraitsFunction; }
                const ClassTraits::fl::Boolean& GetClassTraitsBoolean() const { return *TraitsBoolean; }
                const ClassTraits::fl::Number& GetClassTraitsNumber() const { return *TraitsNumber; }
                const ClassTraits::fl::int_& GetClassTraitsSInt() const { return *TraitsInt; }
                const ClassTraits::fl::uint& GetClassTraitsUInt() const { return *TraitsUint; }
                const ClassTraits::fl::String& GetClassTraitsString() const { return *TraitsString; }

                InstanceTraits::Traits& GetITraitsNumber() const { return GetClassTraitsNumber().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsSInt() const { return GetClassTraitsSInt().GetInstanceTraits(); }
                InstanceTraits::Traits& GetITraitsVoid() const { return *TraitsVoid; }

            private:
                uint8_t unknown000[0x1d0];
                SPtr<ClassTraits::ClassClass> TraitsClassClass;
                SPtr<ClassTraits::fl::Object> TraitsObject;
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
                SPtr<ClassTraits::Function> TraitsFunction;
                SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
                SPtr<ClassTraits::fl::Number> TraitsNumber;
                SPtr<ClassTraits::fl::int_> TraitsInt;
                SPtr<ClassTraits::fl::uint> TraitsUint;
                SPtr<ClassTraits::fl::String> TraitsString;
                uint8_t unknown218[0x58];
                SPtr<InstanceTraits::Traits> TraitsVoid;
            };

            // VM::GetValueTraits is defined here, written inline only so the checker accepts a second definition; the
            // original unit defined it beside this function, and the compiler keeps it out of line as in the game.
            // The traits of the value's kind; undefined values and method indices have the void traits.
            inline Traits& VM::GetValueTraits(const Value& v) const
            {
                switch (v.GetKind())
                {
                case Value::kUndefined:
                    break;
                case Value::kBoolean:
                    return GetClassTraitsBoolean().GetInstanceTraits();
                case Value::kInt:
                    return GetClassTraitsSInt().GetInstanceTraits();
                case Value::kUInt:
                    return GetClassTraitsUInt().GetInstanceTraits();
                case Value::kNumber:
                    return GetClassTraitsNumber().GetInstanceTraits();
                case Value::kString:
                    if (v.GetStringNode())
                    {
                        return GetClassTraitsString().GetInstanceTraits();
                    }
                    return GetClassTraitsObject().GetInstanceTraits();
                case Value::kNamespace:
                    return GetClassTraitsNamespace().GetInstanceTraits();
                case Value::kFunction:
                case Value::kObject:
                case Value::kClass:
                case Value::kThunkFunction:
                    if (v.IsNull())
                    {
                        return GetClassTraitsObject().GetInstanceTraits();
                    }
                    return v.GetObjectA()->GetTraits();
                case Value::kThunk:
                case Value::kThunkClosure:
                    return GetClassTraitsFunction().GetThunkTraits();
                case Value::kVTableInd:
                case Value::kVTableIndClosure:
                    return GetClassTraitsFunction().GetVTableTraits();
                case Value::kInstanceTraits:
                    return v.GetInstanceTraits();
                case Value::kClassTraits:
                    return v.GetClassTraits();
                case Value::kMethodInd:
                    break;
                }
                return GetITraitsVoid();
            }

            // src: PDB 1.10.155 (bases' name, members' names, GetFile, GetOriginationTraits)
            class VMFile
            {
            public:
                VM& GetVM() const { return VMRef; }

            private:
                uint8_t unknown000[0x28];
                VM& VMRef;
            };

            // src: PDB 1.10.155 (base)
            class VMAbcFile : public VMFile
            {
            };

            // src: PDB 1.10.155 (members, GetFile, GetOriginationTraits)
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }
                const Traits& GetOriginationTraits() const { return *OriginationTraits; }

            private:
                uint8_t unknown000[0x28];
                VMAbcFile* pFile;
                uint8_t unknown030[0x10];
                const Traits* OriginationTraits;
            };

            namespace TR
            {
                // src: PDB 1.10.155 (base, members, GetTracer, BackOpValue, BackOp2ndValue, PopOp, exec_if): the
                // tracer's view of the registers and stacks at one point of the byte code
                class State : public NewOverrideBase<2>
                {
                public:
                    Tracer& GetTracer() const { return *pTracer; }

                    Value& BackOpValue() { return OpStack.Back(); }
                    Value& BackOp2ndValue() { return OpStack[OpStack.GetSize() - 2]; }
                    void PopOp(unsigned __int64 howMany = 1) { OpStack.PopBack(howMany); }

                    void exec_if(unsigned __int64& bcp, const Abc::Code::OpCode opcode);

                private:
                    Tracer* pTracer;
                    uint8_t unknown008[0x30];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };
            }

            // src: PDB 1.10.155 (class, members, GetFile, GetOriginationTraits, GetVM, GetValueTraits with its
            // parameters, GetNumberType, GetSIntType, GetVoidType, IsSIntType, IsNumberType and their parameter v,
            // PushNewOpCode, StoreOffset): the byte code's type tracer
            class Tracer
            {
                friend class TR::State;

            public:
                VMAbcFile& GetFile() const { return CF.GetFile(); }
                const Traits& GetOriginationTraits() const { return CF.GetOriginationTraits(); }
                VM& GetVM() const { return GetFile().GetVM(); }

                const Traits* GetValueTraits(const Value& v, const bool super_tr = false) const;

                InstanceTraits::Traits& GetNumberType() const { return GetVM().GetITraitsNumber(); }
                InstanceTraits::Traits& GetSIntType() const { return GetVM().GetITraitsSInt(); }
                InstanceTraits::Traits& GetVoidType() const { return GetVM().GetITraitsVoid(); }

                bool IsSIntType(const Traits* traits) const { return traits == &GetSIntType(); }
                bool IsSIntType(const Value& v) const { return IsSIntType(GetValueTraits(v)); }
                bool IsNumberType(const Traits* traits) const { return traits == &GetNumberType(); }
                bool IsNumberType(const Value& v) const { return IsNumberType(GetValueTraits(v)); }

            private:
                void PushNewOpCode(Abc::Code::OpCode);
                void StoreOffset(unsigned __int64, const TR::State&, long, int);

                uint8_t unknown000[0x20];
                const CallFrame& CF;
                uint8_t unknown028[0x20];
                const unsigned char* pCode;
            };

            // Tracer::GetValueTraits is defined here, written inline only so the checker accepts a second definition;
            // the original unit defined it beside this function.
            // The traits the tracer gives a value: the traits of its kind, the class of classes counted as Object; with
            // super_tr, the parent of the traits the code runs in.
            inline const Traits* Tracer::GetValueTraits(const Value& v, const bool super_tr) const
            {
                const Traits* found = 0;

                if (super_tr)
                {
                    found = &GetOriginationTraits();
                }

                if (found == 0)
                {
                    switch (v.GetKind())
                    {
                    case Value::kUndefined:
                        found = &GetVoidType();
                        break;
                    case Value::kInstanceTraits:
                        found = &v.GetInstanceTraits();
                        break;
                    case Value::kClassTraits:
                        found = &v.GetClassTraits();
                        break;
                    default:
                        found = &GetVM().GetValueTraits(v);
                    }

                    if (found && found == &GetVM().GetClassTraitsClassClass())
                    {
                        found = &GetVM().GetClassTraitsObject();
                    }
                }

                if (super_tr && found)
                {
                    found = found->GetParent();
                }

                return found;
            }

            namespace TR
            {
                // Traces a conditional branch: with both operands of the same known numeric type the opcode becomes
                // its typed form; then the two operands leave the stack and the branch target is recorded.
                void State::exec_if(unsigned __int64& bcp, const Abc::Code::OpCode opcode)
                {
                    Tracer& tracer = GetTracer();

                    if (tracer.IsSIntType(BackOpValue()) && tracer.IsSIntType(BackOp2ndValue()))
                    {
                        Abc::Code::OpCode typed = opcode;
                        switch (opcode)
                        {
                        case Abc::Code::op_ifnlt:
                            typed = Abc::Code::op_ifnlt_ti;
                            break;
                        case Abc::Code::op_ifnle:
                            typed = Abc::Code::op_ifnle_ti;
                            break;
                        case Abc::Code::op_ifngt:
                            typed = Abc::Code::op_ifngt_ti;
                            break;
                        case Abc::Code::op_ifnge:
                            typed = Abc::Code::op_ifnge_ti;
                            break;
                        case Abc::Code::op_ifeq:
                            typed = Abc::Code::op_ifeq_ti;
                            break;
                        case Abc::Code::op_ifge:
                            typed = Abc::Code::op_ifge_ti;
                            break;
                        case Abc::Code::op_ifgt:
                            typed = Abc::Code::op_ifgt_ti;
                            break;
                        case Abc::Code::op_ifle:
                            typed = Abc::Code::op_ifle_ti;
                            break;
                        case Abc::Code::op_iflt:
                            typed = Abc::Code::op_iflt_ti;
                            break;
                        case Abc::Code::op_ifne:
                            typed = Abc::Code::op_ifne_ti;
                            break;
                        case Abc::Code::op_ifstricteq:
                            typed = Abc::Code::op_ifeq_ti;
                            break;
                        case Abc::Code::op_ifstrictne:
                            typed = Abc::Code::op_ifne_ti;
                            break;
                        default:
                            break;
                        }
                        tracer.PushNewOpCode(typed);
                    }
                    else if (tracer.IsNumberType(BackOpValue()) && tracer.IsNumberType(BackOp2ndValue()))
                    {
                        Abc::Code::OpCode typed = opcode;
                        switch (opcode)
                        {
                        case Abc::Code::op_ifnlt:
                            typed = Abc::Code::op_ifnlt_td;
                            break;
                        case Abc::Code::op_ifnle:
                            typed = Abc::Code::op_ifnle_td;
                            break;
                        case Abc::Code::op_ifngt:
                            typed = Abc::Code::op_ifngt_td;
                            break;
                        case Abc::Code::op_ifnge:
                            typed = Abc::Code::op_ifnge_td;
                            break;
                        case Abc::Code::op_ifeq:
                            typed = Abc::Code::op_ifeq_td;
                            break;
                        case Abc::Code::op_ifge:
                            typed = Abc::Code::op_ifge_td;
                            break;
                        case Abc::Code::op_ifgt:
                            typed = Abc::Code::op_ifgt_td;
                            break;
                        case Abc::Code::op_ifle:
                            typed = Abc::Code::op_ifle_td;
                            break;
                        case Abc::Code::op_iflt:
                            typed = Abc::Code::op_iflt_td;
                            break;
                        case Abc::Code::op_ifne:
                            typed = Abc::Code::op_ifne_td;
                            break;
                        case Abc::Code::op_ifstricteq:
                            typed = Abc::Code::op_ifeq_td;
                            break;
                        case Abc::Code::op_ifstrictne:
                            typed = Abc::Code::op_ifne_td;
                            break;
                        default:
                            break;
                        }
                        tracer.PushNewOpCode(typed);
                    }
                    else
                    {
                        tracer.PushNewOpCode(opcode);
                    }

                    // the branch target, relative to the code after the operand
                    const int distance = Abc::ReadS24(tracer.pCode, bcp);

                    PopOp();
                    PopOp();
                    tracer.StoreOffset(bcp, *this, distance, -1);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_if

// @f4 0x1420e67f0  Scaleform/gfx/as3/as3_tracer.cpp:3051
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_TR_State_exec_if_boolean {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        T& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (Scaleform_String_InitStruct_vftable) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = Scaleform_String_InitStruct_vftable; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}

                void Assign(const ASString& v);
                void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_iftrue = 0x11,
                        op_iftrue_tr = 0x33,
                        op_iffalse_tr = 0x34
                    };
                }

                template <class T>
                int ReadS24(const T* code, UPInt& bcp);
            }

            namespace TR
            {
                class State;
            }

            class Tracer
            {
                friend class TR::State;

            public:
                bool IsBooleanType(const Value& v) const;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);
                void StoreOffset(UPInt bcp, const TR::State& st, long offset, int base);

            public:
                void* unk00[9];
                const unsigned char* pCode;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_if_boolean(UPInt& bcp, Abc::Code::OpCode opcode);

                    Tracer& GetTracer() const { return *pTracer; }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420e67f0
                void State::exec_if_boolean(UPInt& bcp, Abc::Code::OpCode opcode)
                {
                    Tracer& tr = GetTracer();
                    if (tr.IsBooleanType(OpStack.Back()))
                        tr.PushNewOpCode(opcode == Abc::Code::op_iftrue ? Abc::Code::op_iftrue_tr : Abc::Code::op_iffalse_tr);
                    else
                        tr.PushNewOpCode(opcode);
                    const long offset = Abc::ReadS24(tr.pCode, bcp);
                    OpStack.PopBack();
                    tr.StoreOffset(bcp, *this, offset, -1);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_if_boolean
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e68e0  Scaleform/gfx/as3/as3_codeexecute.cpp:390
namespace ns_Scaleform_GFx_AS3_VM_exec_ifeq {
struct VM;
struct Object2;
struct Object3;
struct Object4;
struct MemoryHeap;

struct VM
{
    uint8_t pad0[0x40];
    Object3* m40;
    unsigned int exec_ifeq(long apArg2);
};

struct Object2
{
    uint8_t m0;
};

struct Object3
{
    unsigned int m0;
    uint8_t pad4[0x4];
    Object4* m8;
    void* m10;
    void* m18;
};

struct Object4
{
    int m0;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object4*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
Object2* Scaleform_GFx_AS3_AbstractEqual(void*, void*, void*, void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Object3*);

unsigned int VM::exec_ifeq(long v)
{
    int tmp2;
    unsigned char result;
    int value2;
    value2 = 0;
    if (((Object2*)(Scaleform_GFx_AS3_AbstractEqual(&tmp2, &result, (int8_t*)m40 - 0x20, (m40))))->m0)
    {
        value2 = (result ? v : 0);
    }
    int cur = 2;
    do
    {
        Object3* value12 = m40;
        cur--;
        if (((int)(value12->m0 & 0x1f)) > 9)
        {
            if (0 != (((uint8_t)(value12->m0 >> 0x9) & 1)))
            {
                Object4* value7 = value12->m8;
                if (--value7->m0 == 0)
                {
                    Scaleform_Memory_pGlobalHeap->vf12(value7);
                }
                value12->m0 &= 0xfffffde0;
                value12->m8 = 0;
                value12->m10 = 0;
                value12->m18 = 0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(value12);
            }
        }
        (*(__int64*)&m40) += -0x20;
    } while (cur != 0);
    return value2;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_ifeq

// @f4 0x1420e6a00  Scaleform/gfx/as3/as3_codeexecute.cpp:366
namespace ns_Scaleform_GFx_AS3_VM_exec_iffalse {
uint64_t Scaleform_GFx_AS3_Value_Convert2Boolean(uint64_t);
uint64_t Scaleform_GFx_AS3_Value_SetBool(uint64_t, uint32_t);

uint32_t Scaleform_GFx_AS3_VM_exec_iffalse(uint64_t self, long v)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x40);
    const uint64_t callResult1 = Scaleform_GFx_AS3_Value_Convert2Boolean(value1);
    Scaleform_GFx_AS3_Value_SetBool(value1, static_cast<uint32_t>(static_cast<uint8_t>(callResult1)));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value1 + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x40) = (*reinterpret_cast<const uint64_t*>(self + 0x40) + 0xffffffffffffffe0ULL);
    return (static_cast<uint8_t>(static_cast<uint32_t>(value4)) == 0) ? v : 0;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_iffalse

// @f4 0x1420e6a70  Scaleform/gfx/as3/as3_codeexecute.cpp:606
namespace ns_Scaleform_GFx_AS3_VM_exec_ifge {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{
namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class CheckResult
{
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
};

enum Boolean3
{
    kUndefined = 0,
    kFalse = 1,
    kTrue = 2
};

CheckResult AbstractLessThan(Boolean3& result, const Value& a, const Value& b);

class Value
{
public:
    unsigned long Flags;
    unsigned long* counter;
    uint64_t words[2];

    enum { kLastPrimitive = 9 };

    __forceinline void Release()
    {
        const unsigned long flags = Flags;
        const int kind = static_cast<int>(flags & 0x1fu);
        if (kind <= kLastPrimitive)
            return;
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* ref = counter;
            if (--*ref == 0)
                Scaleform_Memory_pGlobalHeap->Free(ref);
            Flags &= 0xfffffde0u;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 8) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x10) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x18) = 0;
        }
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
};

class VSBase
{
public:
    Value* pCurrent;
    Value* pStack;

    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return *(pCurrent - 1); }

    __forceinline void PopBack()
    {
        pCurrent->Release();
        --pCurrent;
    }
};

class VM
{
public:
    int exec_ifge(long v);
    char pad[0x40];
    VSBase OpStack;
};

// src: PC_PDB_2019 0x1420e6a70
int VM::exec_ifge(long v)
{
    long branch = 0;
    Boolean3 result = kUndefined;
    if (AbstractLessThan(result, OpStack.Top1(), OpStack.Top0()).Result)
    {
        if (result == kTrue)
            branch = v;
    }
    unsigned int n = 2;
    while (n)
    {
        --n;
        OpStack.PopBack();
    }
    return branch;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_ifge

// @f4 0x1420e6b80  Scaleform/gfx/as3/as3_codeexecute.cpp:567
namespace ns_Scaleform_GFx_AS3_VM_exec_ifgt {
class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Value
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18

    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);


bool* Scaleform_GFx_AS3_AbstractLessThan(uint8_t* out, int* kind, Value* first, Value* second);

struct VM
{
    char pad00[0x40];
    Value* top;   // 0x40

    uint32_t Scaleform_GFx_AS3_VM_exec_ifgt(long param);
};

uint32_t VM::Scaleform_GFx_AS3_VM_exec_ifgt(long param)
{
    uint8_t tmp;
    uint32_t result = 0;
    Value* last = top;
    int kind = 0;
    if (*Scaleform_GFx_AS3_AbstractLessThan(&tmp, &kind, last, last - 1) != 0)
    {
        if (kind == 1)
            result = param;
    }
    int n = 2;
    do
    {
        Value* v = top;
        --n;
        uint32_t f = v->flags;
        if (Value::Kind(f) > 9)
        {
            if (Value::IsOwned(f))
            {
                int* shared = v->shared;
                if (--*shared == 0)
                    Scaleform_Memory_pGlobalHeap->Free(shared);
                v->shared = 0;
                v->second = 0;
                v->third = 0;
                v->flags &= 0xfffffde0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(v);
            }
        }
        --top;
    } while (n != 0);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_ifgt

// @f4 0x1420e6c90  Scaleform/gfx/as3/as3_codeexecute.cpp:513
namespace ns_Scaleform_GFx_AS3_VM_exec_ifle {
struct VM;
struct Object2;
struct Object3;
struct Object4;
struct MemoryHeap;

struct VM
{
    uint8_t pad0[0x40];
    Object3* m40;
    int32_t exec_ifle(long apArg2);
};

struct Object2
{
    uint8_t m0;
};

struct Object3
{
    uint32_t m0;
    uint8_t pad4[0x4];
    Object4* m8;
    void* m10;
    void* m18;
};

struct Object4
{
    int32_t m0;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object4*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
Object2* Scaleform_GFx_AS3_AbstractLessThan(void*, void*, void*, void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Object3*);

int32_t VM::exec_ifle(long v)
{
    int32_t tmp;
    uint8_t checkValue;
    int32_t result = 0;
    Object3* value = m40;
    tmp = 0;
    Object2* check = Scaleform_GFx_AS3_AbstractLessThan(&checkValue, &tmp, value, (uint8_t*)value - 0x20);
    if (check->m0 != 0)
    {
        if (tmp == 2)
        {
            result = v;
        }
    }
    int32_t count = 2;
    do
    {
        Object3* stackValue = m40;
        --count;
        uint32_t flags = stackValue->m0;
        if ((int32_t)(flags & 0x1f) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
            {
                Object4* ref = stackValue->m8;
                if (--ref->m0 == 0)
                {
                    Scaleform_Memory_pGlobalHeap->vf12(ref);
                }
                stackValue->m0 &= 0xfffffde0;
                stackValue->m8 = 0;
                stackValue->m10 = 0;
                stackValue->m18 = 0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(stackValue);
            }
        }
        (*(int64_t*)&m40) += -0x20;
    } while (count != 0);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_ifle

// @f4 0x1420e6da0  Scaleform/gfx/as3/as3_codeexecute.cpp:474
namespace ns_Scaleform_GFx_AS3_VM_exec_iflt {
struct VM;
struct Object2;
struct Object3;
struct Object4;
struct MemoryHeap;

struct VM
{
    uint8_t pad0[0x40];
    Object3* __restrict m40;
    int exec_iflt(long apArg2);
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    unsigned int m0;
    uint8_t pad4[0x4];
    Object4* __restrict m8;
    void* m10;
    void* m18;
};

struct Object4
{
    int m0;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object4*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
Object2* Scaleform_GFx_AS3_AbstractLessThan(void*, void*, void*, void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Object3*);

int VM::exec_iflt(long v)
{
    int tmp;
    char tmp2;
    Object3* value = m40;
    int value4 = 0;
    tmp = 0;
    Object2* result = (Object2*)(Scaleform_GFx_AS3_AbstractLessThan(&tmp2, &tmp, ((uint8_t*)m40 - 0x20), m40));
    if ((&result->m0)[0])
    {
        value4 = (tmp == 1 ? v : 0);
    }
    int32_t cur = 2;
    do
    {
        Object3* value12 = m40;
        cur = cur - 1;
        if (((int)(value12->m0 & 0x1f)) > 9)
        {
            if (0 != (((uint8_t)(value12->m0 >> 9) & 1)))
            {
                Object4* value7 = value12->m8;
                if (--(&value7->m0)[0] == 0)
                {
                    Scaleform_Memory_pGlobalHeap->vf12(value7);
                }
                value12->m0 &= 0xfffffde0;
                value12->m8 = 0;
                value12->m10 = 0;
                value12->m18 = 0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(value12);
            }
        }
        (*(__int64*)&m40) += -0x20;
    } while (cur);
    return value4;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_iflt

// @f4 0x1420e6eb0  Scaleform/gfx/as3/as3_codeexecute.cpp:432
namespace ns_Scaleform_GFx_AS3_VM_exec_ifne {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{
namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class CheckResult
{
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
};

CheckResult AbstractEqual(bool& result, const Value& a, const Value& b);

class Value
{
public:
    unsigned long Flags;
    unsigned long* counter;
    uint64_t words[2];

    enum { kLastPrimitive = 9 };

    __forceinline void Release()
    {
        const unsigned long flags = Flags;
        const int kind = static_cast<int>(flags & 0x1fu);
        if (kind <= kLastPrimitive)
            return;
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* ref = counter;
            if (--*ref == 0)
                Scaleform_Memory_pGlobalHeap->Free(ref);
            Flags &= 0xfffffde0u;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 8) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x10) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x18) = 0;
        }
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
};

class VSBase
{
public:
    Value* pCurrent;
    Value* pStack;

    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return *(pCurrent - 1); }

    __forceinline void PopBack()
    {
        pCurrent->Release();
        --pCurrent;
    }
};

class VM
{
public:
    int exec_ifne(long v);
    char pad[0x40];
    VSBase OpStack;
};

// src: PC_PDB_2019 0x1420e6eb0
int VM::exec_ifne(long v)
{
    bool result;
    long branch = 0;
    if (AbstractEqual(result, OpStack.Top1(), OpStack.Top0()).Result)
    {
        if (!result)
            branch = v;
    }
    unsigned int n = 2;
    while (n)
    {
        --n;
        OpStack.PopBack();
    }
    return branch;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_ifne

// @f4 0x1420e6fd0  Scaleform/gfx/as3/as3_codeexecute.cpp:294
namespace ns_Scaleform_GFx_AS3_VM_exec_ifnge {
struct Value {
    uint32_t flags;
    enum Type { Managed = 10 };
    Type GetType() const { return static_cast<Type>(flags & 31); }
    uint32_t referenceCountPadding;
    uint32_t* referenceCount;
    uint64_t payload;
    uint64_t auxiliary;
};
struct ValueStack;
struct Allocator;
typedef void (*AllocatorMethod)(Allocator*, void*);
struct Allocator { AllocatorMethod* methods; };
extern Allocator* Scaleform_Memory_pGlobalHeap;
extern bool* Scaleform_GFx_AS3_AbstractLessThan(bool* result, uint32_t* comparison, Value* left, Value* right);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

// src: Reasoned from comparison of the top two values followed by their release.
uint32_t CompareAndPopValues(ValueStack* stack, uint32_t v)
{
    Value*& top = *reinterpret_cast<Value**>(reinterpret_cast<char*>(stack) + 0x40);
    bool comparisonResult;
    uint32_t comparison;
    uint32_t result = Scaleform::GFx::AS3::undefined3;
    if (*Scaleform_GFx_AS3_AbstractLessThan(&comparisonResult, &comparison, top - 1, top)) {
        if (comparison != 2)
            result = v;
    }
    int count = 2;
    do {
        Value* value = top;
        --count;
        uint32_t type = value->flags;
        if (value->GetType() > 9) {
            if (static_cast<unsigned char>(type >> 9) & 1) {
                uint32_t* references = value->referenceCount;
                if (--*references == 0)
                    Scaleform_Memory_pGlobalHeap->methods[12](Scaleform_Memory_pGlobalHeap, references);
                value->flags &= 0xfffffde0;
                value->referenceCount = 0;
                value->payload = 0;
                value->auxiliary = 0;
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(value);
            }
        }
        --top;
    } while (count);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_ifnge

// @f4 0x1420e70e0  Scaleform/gfx/as3/as3_codeexecute.cpp:252
namespace ns_Scaleform_GFx_AS3_VM_exec_ifngt {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx
{
namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class CheckResult
{
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
};

enum Boolean3
{
    kUndefined = 0,
    kFalse = 1,
    kTrue = 2
};

CheckResult AbstractLessThan(Boolean3& result, const Value& a, const Value& b);

class Value
{
public:
    unsigned long Flags;
    unsigned long* counter;
    uint64_t words[2];

    enum { kLastPrimitive = 9 };

    __forceinline void Release()
    {
        const unsigned long flags = Flags;
        const int kind = static_cast<int>(flags & 0x1fu);
        if (kind <= kLastPrimitive)
            return;
        if (static_cast<unsigned char>(flags >> 9) & 1)
        {
            unsigned long* ref = counter;
            if (--*ref == 0)
                Scaleform_Memory_pGlobalHeap->Free(ref);
            Flags &= 0xfffffde0u;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 8) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x10) = 0;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x18) = 0;
        }
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
};

class VSBase
{
public:
    Value* pCurrent;
    Value* pStack;

    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return *(pCurrent - 1); }

    __forceinline void PopBack()
    {
        pCurrent->Release();
        --pCurrent;
    }
};

class VM
{
public:
    int exec_ifngt(long v);
    char pad[0x40];
    VSBase OpStack;
};

// src: PC_PDB_2019 0x1420e70e0
int VM::exec_ifngt(long v)
{
    Boolean3 result;
    long branch = 0;
    if (AbstractLessThan(result, OpStack.Top0(), OpStack.Top1()).Result)
    {
        if (result != kFalse)
            branch = v;
    }
    unsigned int n = 2;
    while (n)
    {
        --n;
        OpStack.PopBack();
    }
    return branch;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_ifngt

// @f4 0x1420e71f0  Scaleform/gfx/as3/as3_codeexecute.cpp:209
namespace ns_Scaleform_GFx_AS3_VM_exec_ifnle {
class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Value
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18

    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);


bool* Scaleform_GFx_AS3_AbstractLessThan(uint8_t* out, int* kind, Value* first, Value* second);

struct VM
{
    char pad00[0x40];
    Value* top;   // 0x40

    uint32_t Scaleform_GFx_AS3_VM_exec_ifnle(long param);
};

uint32_t VM::Scaleform_GFx_AS3_VM_exec_ifnle(long param)
{
    int kind;
    uint8_t tmp;
    uint32_t result = Scaleform::GFx::AS3::undefined3;
    Value* last = top;
    if (*Scaleform_GFx_AS3_AbstractLessThan(&tmp, &kind, last, last - 1) != 0)
    {
        if (kind != 2)
            result = param;
    }
    int n = 2;
    do
    {
        Value* v = top;
        --n;
        uint32_t f = v->flags;
        if (Value::Kind(f) > 9)
        {
            if (Value::IsOwned(f))
            {
                int* shared = v->shared;
                if (--*shared == 0)
                    Scaleform_Memory_pGlobalHeap->Free(shared);
                v->shared = 0;
                v->second = 0;
                v->third = 0;
                v->flags &= 0xfffffde0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(v);
            }
        }
        --top;
    } while (n != 0);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_ifnle

// @f4 0x1420e7300  Scaleform/gfx/as3/as3_codeexecute.cpp:166
namespace ns_Scaleform_GFx_AS3_VM_exec_ifnlt {
struct VM;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct VM
{
    uint8_t pad0[0x40];
    Object3* m40;
    int32_t exec_ifnlt(long apArg2);
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    unsigned int m0;
    uint8_t pad4[0x4];
    Object4* m8;
    void* m10;
    void* m18;
};

struct Object4
{
    unsigned int m0;
};

struct Object5
{
    uint8_t pad0[0x60];
    void* m60;
};

extern Object5* Scaleform_Memory_pGlobalHeap;
Object2* Scaleform_GFx_AS3_AbstractLessThan(void*, void*, void*, void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Object3* a);

int32_t VM::exec_ifnlt(long v)
{
    int tmp;
    char tmp2;
    int value2 = 0;
    Object2* result = (Object2*)(Scaleform_GFx_AS3_AbstractLessThan(&tmp2, &tmp, (uint8_t*)m40 - 0x20, m40));
    if (result->m0 != 0)
    {
        value2 = (tmp != 1 ? v : 0);
    }
    int cur = 2;
    do
    {
        Object3* value12 = m40;
        cur = cur - 1;
        if (((int)(value12->m0 & 0x1f)) > 9)
        {
            if ((((uint8_t)(value12->m0 >> 9) & 1)) != 0)
            {
                Object4* value7 = value12->m8;
                if (--value7->m0 == 0)
                {
                    Object5* mgr = Scaleform_Memory_pGlobalHeap;
                    void* vtbl = *(void**)mgr;
                    ((void (__stdcall*)(Object5*, void*))(*(void***)((uint8_t*)vtbl + 0x60)))(mgr, value7);
                }
                value12->m0 &= 0xfffffde0;
                value12->m8 = 0;
                value12->m10 = 0;
                value12->m18 = 0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(value12);
            }
        }
        (*(__int64*)&m40) += -0x20;
    } while (cur != 0);
    return value2;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_ifnlt

// @f4 0x1420e7410  Scaleform/gfx/as3/as3_codeexecute.cpp:645
namespace ns_Scaleform_GFx_AS3_VM_exec_ifstricteq {
struct MemoryHeap;
struct Object2;
struct VM;
struct Object4;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object2
{
    unsigned int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

struct VM
{
    uint8_t pad0[0x40];
    void* m40;
    int exec_ifstricteq(long apArg2);
};

struct Object4
{
    void* m0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
bool Scaleform_GFx_AS3_StrictEqual(Object4*, Object4*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

int VM::exec_ifstricteq(long v)
{
    Object2* value = (Object2*)m40;
    bool result = Scaleform_GFx_AS3_StrictEqual((Object4*)value, (Object4*)((uint8_t*)value - 0x20));
    int result2 = 0;
    if (result)
    {
        result2 = v;
    }
    unsigned int flags = value->m0;
    if ((int)(flags & 0x1f) > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            void* value4 = value->m8;
            if (--(*(int*)value->m8) == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value4);
            }
            (&value->m0)[0] &= -0x220;
            (&value->m8)[0] = 0;
            (&value->m10)[0] = 0;
            (&value->m18)[0] = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
        }
    }
    m40 = (void*)((uint8_t*)m40 - 0x20);
    Object2* value6 = (Object2*)m40;
    unsigned int flags2 = value6->m0;
    if ((int)(flags2 & 0x1f) > 9)
    {
        if (((uint8_t)(flags2 >> 9) & 1) != 0)
        {
            void* value8 = value6->m8;
            if (--(*(int*)value6->m8) == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value8);
            }
            (&value6->m0)[0] &= -0x220;
            (&value6->m8)[0] = 0;
            (&value6->m10)[0] = 0;
            (&value6->m18)[0] = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(value6);
        }
    }
    m40 = (void*)((uint8_t*)m40 - 0x20);
    return result2;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_ifstricteq

// @f4 0x1420e7500  Scaleform/gfx/as3/as3_codeexecute.cpp:659
namespace ns_Scaleform_GFx_AS3_VM_exec_ifstrictne {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A script value: kind in the low five bits of flags, bit 9 marks a weak reference.
struct Value
{
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };
    enum KindType { kLastPlainKind = 9 };

    ~Value() { Release(); }

    KindType GetKind() const { return (KindType)(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kLastPlainKind; }
    bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }

    void Scaleform_GFx_AS3_Value_ReleaseInternal();               // releases a strong reference

    void ReleaseWeakRef()
    {
        WeakProxy* proxy = weakProxy;
        if (--proxy->refCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(proxy);
        flags &= ~(kKindMask | kWeakRef);
        weakProxy = 0;
        value0 = 0;
        value1 = 0;
    }

    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    uint32_t flags;
    WeakProxy* weakProxy;     // 0x08
    uint64_t value0;                    // 0x10
    uint64_t value1;                    // 0x18
};

bool Scaleform_GFx_AS3_StrictEqual(const Value* left, const Value* right);

struct VM
{
    uint32_t Scaleform_GFx_AS3_VM_exec_ifstrictne(long result);

    char pad00[0x40];
    Value* OpStack_pCurrent;               // 0x40
};

// Compares the top two values, pops both, and returns result when Scaleform_GFx_AS3_StrictEqual reports false for them, else 0.
uint32_t VM::Scaleform_GFx_AS3_VM_exec_ifstrictne(long v)
{
    Value* last = OpStack_pCurrent;
    uint32_t answer = 0;
    if (!Scaleform_GFx_AS3_StrictEqual(last, last - 1))
        answer = v;
    last->~Value();
    --OpStack_pCurrent;
    OpStack_pCurrent->~Value();
    --OpStack_pCurrent;
    return answer;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_ifstrictne

// @f4 0x1420e75f0  Scaleform/gfx/as3/as3_codeexecute.cpp:342
uint64_t Scaleform_GFx_AS3_Value_Convert2Boolean(uint64_t);
uint64_t Scaleform_GFx_AS3_Value_SetBool(uint64_t, uint32_t);

uint32_t Scaleform_GFx_AS3_VM_exec_iftrue(uint64_t self, uint32_t v)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x40);
    const uint64_t callResult1 = Scaleform_GFx_AS3_Value_Convert2Boolean(value1);
    Scaleform_GFx_AS3_Value_SetBool(value1, static_cast<uint32_t>(static_cast<uint8_t>(callResult1)));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value1 + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x40) = (*reinterpret_cast<const uint64_t*>(self + 0x40) + 0xffffffffffffffe0ULL);
    return (static_cast<uint8_t>(static_cast<uint32_t>(value4)) == 1) ? v : 0;
}

// @f4 0x1420e7940  Scaleform/gfx/as3/as3_codeexecute.cpp:1287
namespace ns_Scaleform_GFx_AS3_VM_exec_inclocal {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
    double __cdecl POSITIVE_ZERO();
    double __cdecl POSITIVE_INFINITY();
}

namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4
    };

    unsigned int Flags; // +0x00
    unsigned int pad04;
    void* pWeak;        // +0x08
    union {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        double VNumber;
    };                  // +0x10
    void* V2;           // +0x18

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    void SetNumber(double v);

    CheckResult Convert2Number(double& result) const {
        KindType k = GetKind();
        switch (k) {
        case kUndefined:
            result = NumberUtil::POSITIVE_INFINITY();
            break;
        case kBoolean:
            result = VBool ? 1.0 : NumberUtil::POSITIVE_ZERO();
            break;
        case kInt:
            result = static_cast<double>(VInt);
            break;
        case kUInt:
            result = static_cast<double>(VUInt);
            break;
        case kNumber:
            result = VNumber;
            break;
        default:
            return Convert2NumberInternal(result, k);
        }
        return true;
    }

private:
    CheckResult Convert2NumberInternal(double& result, KindType kind) const;
};

struct LocalVM {
    char pad00[0x68];
    Value* Registers; // +0x68

    void exec_inclocal(unsigned long reg);
};

void LocalVM::exec_inclocal(unsigned long reg) {
    Value& v = Registers[reg];
    double num;
    if (v.Convert2Number(num)) {
        v.SetNumber(num + 1.0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_inclocal

// @f4 0x1420e79f0  Scaleform/gfx/as3/as3_tracer.cpp:1596
namespace ns_Scaleform_GFx_AS3_TR_State_exec_inclocal_i {
struct State;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_200;

struct State
{
	Type1_0* pTracer;
    void exec_inclocal_i(unsigned long auiArg1);
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x200];
	Type5_200* p200;
};

struct Type5_200
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeReg1(State*, unsigned int, unsigned __int64, unsigned int, unsigned int);

void State::exec_inclocal_i(unsigned long v)
{
	Type3_28* p282 = pTracer->p20->p28;
	Scaleform_GFx_AS3_TR_State_RefineOpCodeReg1(this, 0xc2, pTracer->p20->p28->p28->p200->uc8, 0xa, (unsigned int)v);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_inclocal_i

// @f4 0x1420e7a30  Scaleform/gfx/as3/as3_codeexecute.cpp:1618
namespace ns_Scaleform_GFx_AS3_VM_exec_inclocal_i {
// One 32-byte record in the table held by the owning object.
struct Value {
    uint32_t f00, f04, f08, f0c;
    uint32_t count; // offset 0x10
    uint32_t f14, f18, f1c;
};

struct VM {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38, f40, f48, f50, f58, f60;
    Value* field68; // offset 0x68
    void exec_inclocal_i(unsigned long index);
};

extern "C" char* Scaleform_GFx_AS3_Value_Convert2Int32(Value* elem, bool* out1, uint32_t* out2);
extern "C" void Scaleform_GFx_AS3_Value_SetSInt32(Value* elem, uint32_t value);

void VM::exec_inclocal_i(unsigned long index) {
    Value* elem = field68 + index;
    bool out1;
    uint32_t out2;
    if (*Scaleform_GFx_AS3_Value_Convert2Int32(elem, &out1, &out2) != 0) {
        Scaleform_GFx_AS3_Value_SetSInt32(elem, out2);
        ++elem->count;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_inclocal_i

// @f4 0x1420e7ab0  Scaleform/gfx/as3/as3_codeexecute.cpp:1274
namespace ns_Scaleform_GFx_AS3_VM_exec_increment {
uint64_t Scaleform_GFx_AS3_Value_Convert2NumberInline(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_Value_SetNumber(uint64_t, double);

uint64_t Scaleform_GFx_AS3_VM_exec_increment(uint64_t self)
{
    uint8_t outputValue1;
    double outputValue2;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x40);
    const uint64_t callResult231 = Scaleform_GFx_AS3_Value_Convert2NumberInline(value61, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue2));
    const uint8_t value281 = outputValue1;
    if (value281 == 0) {
        return callResult231;
    } else {
        const double value351 = outputValue2;
        const uint64_t callResult441 = Scaleform_GFx_AS3_Value_SetNumber(value61, value351);
        const double value491 = *reinterpret_cast<const double*>(value61 + 0x10);
        const double value541 = 1.0;
        *reinterpret_cast<double*>(value61 + 0x10) = (value491 + value541);
        return callResult441;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_increment

// @f4 0x1420e7b00  Scaleform/gfx/as3/as3_tracer.cpp:1225
namespace ns_Scaleform_GFx_AS3_TR_State_exec_increment_i {
struct State;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_200;

struct State
{
	Type1_0* p0;
    void exec_increment_i();
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x200];
	Type5_200* p200;
};

struct Type5_200
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1(State*, unsigned int, unsigned __int64, unsigned int);

void State::exec_increment_i()
{
	Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1(this, 0xc0, p0->p20->p28->p28->p200->uc8, 0x98);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_increment_i

// @f4 0x1420e7b30  Scaleform/gfx/as3/as3_codeexecute.cpp:1560
namespace ns_Scaleform_GFx_AS3_VM_exec_increment_i {
// The looked-up node; the counter is at +0x10.  src: reasoned name
struct Sub
{
    uint8_t  pad00[0x10];
    uint32_t field10;   // +0x10
};

// The owning object.  src: reasoned name
struct VM
{
    uint8_t pad00[0x40];
    Sub*    field40;   // +0x40
    void exec_increment_i();
};

// Looks the value up, writing a found flag and the value; returns the flag.
// src: reasoned name
extern "C" bool* Scaleform_GFx_AS3_Value_Convert2Int32(Sub* p, bool* found, uint32_t* value);
// Applies the looked-up value.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_Value_SetSInt32(Sub* p, uint32_t value);

// Looks up and applies the value.  src: reasoned name
void VM::exec_increment_i()
{
    Sub* p = field40;
    bool found;
    uint32_t value;
    if (!*Scaleform_GFx_AS3_Value_Convert2Int32(p, &found, &value))
        return;

    Scaleform_GFx_AS3_Value_SetSInt32(p, value);
    p->field10++;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_increment_i

// @f4 0x1420e8320  Scaleform/gfx/as3/as3_tracer.cpp:3180
uint64_t Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(uint64_t, uint32_t);
uint64_t Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_Tracer_StoreOffset(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t Scaleform_GFx_AS3_Tracer_AddBlock(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

void Scaleform_GFx_AS3_TR_State_exec_jump(uint64_t self, uint64_t bcp)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(value1, 16);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x48);
    const uint64_t callResult2 = Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(value3, bcp);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(bcp);
    Scaleform_GFx_AS3_Tracer_StoreOffset(value1, value5, self, static_cast<uint32_t>(callResult2), 0xffffffffu);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(bcp);
    Scaleform_GFx_AS3_Tracer_AddBlock(value1, self, value7, 1, 1);
}

// @f4 0x1420e83b0  Scaleform/gfx/as3/as3_codeexecute.cpp:160
namespace ns_Scaleform_GFx_AS3_VM_exec_kill {
struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct VM {
    uint8_t unk00[0x68];
    Object* entries;
    void* exec_kill(unsigned long index);
};

extern uint32_t v_AS3_All;
extern uint64_t v_Bonus_pWeakProxy_AS3_All;
extern uint32_t S9_AS3_All;

void atexit_atonexit(void (*callback)());
void atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();
void* Scaleform_GFx_AS3_Value_Assign_AS3_All(Object* entry, uint32_t* shared);

void* VM::exec_kill(unsigned long v)
{
    uint32_t flags = S9_AS3_All;
    uint32_t idx = v;
    VM* ownerPtr = this;
    if ((flags & 1) == 0) {
        S9_AS3_All = flags | 1;
        v_AS3_All = 0;
        v_Bonus_pWeakProxy_AS3_All = 0;
        atexit_atonexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
    }
    return Scaleform_GFx_AS3_Value_Assign_AS3_All(&ownerPtr->entries[idx], &v_AS3_All);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_kill

// @f4 0x1420e8570  Scaleform/gfx/as3/as3_tracer.cpp:541
namespace ns_Scaleform_GFx_AS3_TR_State_exec_lf32 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_lf32(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_lf32

// @f4 0x1420e85c0  Scaleform/gfx/as3/as3_tracer.cpp:549
namespace ns_Scaleform_GFx_AS3_TR_State_exec_lf64 {
struct MovieRoot;
struct EventBinding;
struct EventReference
{
    void* dispatch;
    void* movie;
    void* owner;
    uint32_t references;
};

struct DisplayEvent
{
    uint32_t id;
    EventReference* reference;
};

struct VMAbcFile
{
    void* stateFields[5];
    MovieRoot* root;
};

struct CallFrame
{
    void* objectFields[5];
    VMAbcFile* movie;
};

struct Tracer
{
    void* targetFields[4];
    CallFrame* displayObject;
};

struct State
{
    Tracer* target;
    void exec_lf64() const;
};

extern const EventBinding Scaleform_GFx_AS3_fl_VerifyErrorTI;

DisplayEvent* Scaleform_GFx_AS3_VM_Error_ctor(DisplayEvent* event, uint32_t id, MovieRoot* root);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(MovieRoot* root, DisplayEvent* event, const EventBinding* binding);
void Scaleform_GFx_ASStringNode_ReleaseNode(EventReference* reference);

void State::exec_lf64() const
{
    MovieRoot* root = target->displayObject->movie->root;
    DisplayEvent event;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(root, Scaleform_GFx_AS3_VM_Error_ctor(&event, 1001, root), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    EventReference* reference = event.reference;
    if (--reference->references == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(reference);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_lf64

// @f4 0x1420e8620  Scaleform/gfx/as3/as3_tracer.cpp:525
namespace ns_Scaleform_GFx_AS3_TR_State_exec_li16 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_li16(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_li16

// @f4 0x1420e8670  Scaleform/gfx/as3/as3_tracer.cpp:533
namespace ns_Scaleform_GFx_AS3_TR_State_exec_li32 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_li32(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_li32

// @f4 0x1420e86c0  Scaleform/gfx/as3/as3_tracer.cpp:517
namespace ns_Scaleform_GFx_AS3_TR_State_exec_li8 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_li8(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_li8

// @f4 0x1420e8710  Scaleform/gfx/as3/as3_codeexecute.cpp:673
namespace ns_Scaleform_GFx_AS3_VM_exec_lookupswitch {
struct VM;
struct Object2;
struct Object3;
struct MemoryHeap;

struct VM
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
    int32_t exec_lookupswitch();
};

struct Object2
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x4];
    Object3* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
};

struct Object3
{
    int m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

int32_t VM::exec_lookupswitch()
{
    void* value13 = m40;
    int value14 = m40->m10;
    if (((int)(0x1f & m40->m0)) > 9)
    {
        void* value11;
        int value12;
        if ((((uint8_t)(m40->m0 >> 9) & 1)) != 0)
        {
            Object2* value = m40;
            int value3 = value14;
            void* value5;
            value5 = m40->m8;
            if (--m40->m8->m0 == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value5);
            }
            value->m8 = 0;
            value->m0 &= -0x220;
            (*(void**)&value->m10) = 0;
            (&value->m18)[0] = 0;
            value11 = value;
            value12 = value3;
        }
        else
        {
            void* value7 = m40;
            int value8 = value14;
            Scaleform_GFx_AS3_Value_ReleaseInternal(m40);
            value11 = value7;
            value12 = value8;
            value13 = value11;
        }
        value14 = value12;
    }
    (*(__int64*)&m40) += -0x20;
    return value14;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_lookupswitch

// @f4 0x1420e8790  Scaleform/gfx/as3/as3_codeexecute.cpp:1411
namespace ns_Scaleform_GFx_AS3_VM_exec_lshift {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" long Scaleform_GFx_AS3_ToType_long_tmp;
extern "C" unsigned long Scaleform_GFx_AS3_ToType_unsigned_long_tmp;

namespace Scaleform {

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    __declspec(noalias) void SetSInt32(long number);
    __declspec(noalias) void SetUInt32(unsigned long number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        long VInt;
        unsigned long VUInt;
        struct { void* _1; void* _2; } VS;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_lshift();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

inline ConversionStatus ConvertShiftCount(Value& right)
{
    unsigned long converted;
    if (right.Convert2UInt32(converted))
    {
        right.SetUInt32(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

inline ConversionStatus ConvertLeftOperand(Value& left, ConversionStatus passed)
{
    long converted;
    ConversionStatus status = ConversionSucceeded;
    if (IsConversionSuccessful(passed) && left.Convert2Int32(converted))
        left.SetSInt32(converted);
    else
        status = ConversionFailed;
    return status;
}

template <class T>
struct OperandView
{
    T& Reference;
    const bool Passed;
    OperandView(T& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    T& Get() const { return Reference; }
};

template <class T>
__forceinline OperandView<T> SelectOperand(T& normal, T& fallback, bool flag)
{
    const OperandView<T> operand(normal, flag);
    if (operand.Succeeded())
        return OperandView<T>(operand.Get(), flag);
    return OperandView<T>(fallback, flag);
}

// src: PC_PDB_2019 0x1420e8790
void VM::exec_lshift()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertShiftCount(right);
    const unsigned long shift =
        SelectOperand(right.value.VUInt, Scaleform_GFx_AS3_ToType_unsigned_long_tmp, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertLeftOperand(left, passed);
    long& operand =
        SelectOperand(left.value.VInt, Scaleform_GFx_AS3_ToType_long_tmp, IsConversionSuccessful(passed)).Get();
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        operand <<= shift & 0x1f;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_lshift

// @f4 0x1420e88c0  Scaleform/gfx/as3/as3_codeexecute.cpp:1402
namespace ns_Scaleform_GFx_AS3_VM_exec_modulo {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" double Scaleform_GFx_AS3_ToType_double_tmp;

namespace Scaleform {

struct MemoryHeap
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.References.First = 0;
                value.References.Second = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2NumberInline(double& result) const;
    __declspec(noalias) void SetNumber(double number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        double VNumber;
        struct { void* First; void* Second; } References;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_modulo();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

class NumberConversion
{
public:
    NumberConversion(const Value& value, double& number)
        : Result(value.Convert2NumberInline(number))
    {
    }

    bool Succeeded() const { return Result; }

private:
    CheckResult Result;
};

inline ConversionStatus ConvertOperand(Value& operand, ConversionStatus passed)
{
    double converted;
    if (IsConversionSuccessful(passed) && NumberConversion(operand, converted).Succeeded())
    {
        operand.SetNumber(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

struct OperandView
{
    double& Reference;
    const bool Passed;
    OperandView(double& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    double& Get() const { return Reference; }
};

inline OperandView SelectOperand(double& normal, double& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420e88c0
void VM::exec_modulo()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertOperand(right, ConversionSucceeded);
    const double divisor =
        SelectOperand(right.value.VNumber, Scaleform_GFx_AS3_ToType_double_tmp, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertOperand(left, passed);
    double* operand = &Scaleform_GFx_AS3_ToType_double_tmp;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VNumber;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand = fmod(*operand, divisor);
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_modulo

// @f4 0x1420e89f0  Scaleform/gfx/as3/as3_tracer.cpp:1260
namespace ns_Scaleform_GFx_AS3_TR_State_exec_multiply {
struct State;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_1f8;

struct State
{
	Type1_0* p0;
    void exec_multiply();
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x1f8];
	Type5_1f8* p1f8;
};

struct Type5_1f8
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(State*, unsigned int, unsigned __int64, unsigned int);

void State::exec_multiply()
{
	Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(this, 0xa2, p0->p20->p28->p28->p1f8->uc8, 0x7e);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_multiply

// @f4 0x1420e8be0  Scaleform/gfx/as3/as3_tracer.cpp:1265
namespace ns_Scaleform_GFx_AS3_TR_State_exec_multiply_i {
struct State;
struct Tracer;
struct CallFrame;
struct VMAbcFile;
struct VM;
struct int_;

struct State
{
	Tracer* p0;
    void exec_multiply_i();
};

struct Tracer
{
	char pad00[0x20];
	CallFrame* p20;
};

struct CallFrame
{
	char pad00[0x28];
	VMAbcFile* p28;
};

struct VMAbcFile
{
	char pad00[0x28];
	VM* p28;
};

struct VM
{
	char pad00[0x200];
	int_* p200;
};

struct int_
{
	char pad00[0xc8];
	unsigned __int64 ITraits;
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(State*, unsigned int, unsigned __int64, unsigned int);

void State::exec_multiply_i()
{
	Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(this, 0xc7, p0->p20->p28->p28->p200->ITraits, 0x7b);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_multiply_i

// @f4 0x1420e8c10  Scaleform/gfx/as3/as3_codeexecute.cpp:1751
namespace ns_Scaleform_GFx_AS3_VM_exec_multiply_i {
namespace Scaleform {
// src: reasoned interface prefix for the global heap.
class MemoryHeap {
    virtual void UnknownVirtual0() = 0;
    virtual void UnknownVirtual1() = 0;
    virtual void UnknownVirtual2() = 0;
    virtual void UnknownVirtual3() = 0;
    virtual void UnknownVirtual4() = 0;
    virtual void UnknownVirtual5() = 0;
    virtual void UnknownVirtual6() = 0;
    virtual void UnknownVirtual7() = 0;
    virtual void UnknownVirtual8() = 0;
    virtual void UnknownVirtual9() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual void UnknownVirtual11() = 0;
public:
    virtual void Free(void* allocation) = 0;
};

namespace GFx {
namespace AS3 {

typedef long SInt32;  // src: PC_PDB_2019 0x142087060

// src: PC_PDB_2019 0x142087060
class CheckResult {
public:
    bool Result;
    CheckResult() : Result(false) {}
    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    bool operator==(bool expected) const { return Result == expected; }
    bool operator!() const { return !Result; }
private:
    CheckResult& operator=(const CheckResult&);
};

// src: PC_PDB_2019 0x14208b330
struct WeakProxy {
    int RefCount;
};

extern "C" SInt32 Scaleform_GFx_AS3_ToType_long_tmp;
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;
class Value;
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

// src: PC_PDB_2019 0x142087060
class Value {
public:
    // src: reasoned names for the value kind and weak-reference flag.
    enum {
        KindMask = 0x1f,
        LastUnmanagedKind = 9,
        WeakRefShift = 9,
        WeakRefFlag = 1 << WeakRefShift
    };

    // src: reasoned names for the fields used by the reference cleanup.
    long Flags;
    WeakProxy* Proxy;
    union {
        struct { void* Primary; void* Secondary; } References;
        SInt32 Int;
    } Payload;
    CheckResult Convert2Int32(SInt32& result) const;  // src: PC_PDB_2019 0x142087060
    void SetSInt32(SInt32 value);  // src: PC_PDB_2019 0x1420d21f0
};

// src: PC_PDB_2019 0x142065ea0
struct ValueStack {
    Value* pCurrent;  // src: reasoned name for the top operand pointer.
};

class XMLSupport;
class StringManager;
class FlashUI;

// src: PC_PDB_2019 0x1420e8c10
class VM {
    virtual ~VM();  // src: PC_PDB_2019 0x14206e5c0

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    struct GCGuard
    {
        void* Collector;  // src: reasoned name for the guarded collector.
    } GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    ValueStack OpStack;
public:
    void exec_multiply_i();
};

// src: PC_PDB_2019 0x1420e8c10
void VM::exec_multiply_i() {
    SInt32 result;
    Value* rightValue = OpStack.pCurrent;

    int rightConverted;
    if (rightValue->Convert2Int32(result)) {
        rightValue->SetSInt32(result);
        rightConverted = 1;
    } else {
        rightConverted = 0;
    }

    SInt32* leftOperand = &Scaleform_GFx_AS3_ToType_long_tmp;
    SInt32* rightOperand;
    if (static_cast<unsigned char>(rightConverted))
        rightOperand = &rightValue->Payload.Int;
    else
        rightOperand = &Scaleform_GFx_AS3_ToType_long_tmp;
    SInt32 right = *rightOperand;

    Value& next = OpStack.pCurrent[-1];
    int operandsConverted = 1;
    if (!static_cast<unsigned char>(rightConverted) || !next.Convert2Int32(result)) {
        operandsConverted = 0;
    } else {
        next.SetSInt32(result);
    }

    if ((operandsConverted & 0xff) != 0)
        leftOperand = &next.Payload.Int;

    Value* top = OpStack.pCurrent;
    if ((top->Flags & Value::KindMask) > Value::LastUnmanagedKind) {
        if (static_cast<unsigned char>(static_cast<unsigned long>(top->Flags) >> Value::WeakRefShift) & 1) {
            WeakProxy* proxy = top->Proxy;
            if (--proxy->RefCount == 0)
                Scaleform_Memory_pGlobalHeap->Free(proxy);
            top->Flags &= ~(Value::WeakRefFlag | Value::KindMask);
            top->Proxy = nullptr;
            top->Payload.References.Primary = nullptr;
            top->Payload.References.Secondary = nullptr;
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(top);
        }
    }
    --OpStack.pCurrent;
    if (static_cast<unsigned char>(operandsConverted))
        *leftOperand *= right;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_multiply_i

// @f4 0x1420e8d60  Scaleform/gfx/as3/as3_tracer.cpp:1219
namespace ns_Scaleform_GFx_AS3_TR_State_exec_negate {
struct State;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_1f8;

struct State
{
	Type1_0* p0;
    void exec_negate();
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x1f8];
	Type5_1f8* p1f8;
};

struct Type5_1f8
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1(State*, unsigned int, unsigned __int64, unsigned int);

void State::exec_negate()
{
	Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1(this, 0x90, p0->p20->p28->p28->p1f8->uc8, 0x54);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_negate

// @f4 0x1420e8d90  Scaleform/gfx/as3/as3_codeexecute.cpp:1261
namespace ns_Scaleform_GFx_AS3_VM_exec_negate {
// The byte-pair flags word and the value built from the lookup.
struct Value {
    char pad00[0x10];
    double value;  // +0x10
};

// The object holding the target reference.  src: reasoned name
struct VM {
    char pad00[0x40];
    Value* target;  // +0x40
    void exec_negate();
};

// Looks the value up, returning validity in the byte and the value itself.
// src: reasoned name
extern "C" void Scaleform_GFx_AS3_Value_Convert2NumberInline(Value* target, bool* valid, double* value);

// Applies the looked-up value.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_Value_SetNumber(Value* target, double value);

// Applies the current value and negates the stored one.  src: reasoned name
void VM::exec_negate()
{
    Value* target = this->target;

    bool valid;
    double value;
    Scaleform_GFx_AS3_Value_Convert2NumberInline(target, &valid, &value);

    if (valid)
    {
        Scaleform_GFx_AS3_Value_SetNumber(target, value);
        target->value = -target->value;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_negate

// @f4 0x1420e8de0  Scaleform/gfx/as3/as3_tracer.cpp:1235
namespace ns_Scaleform_GFx_AS3_TR_State_exec_negate_i {
struct State;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_200;

struct State
{
	Type1_0* p0;
    void exec_negate_i();
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x200];
	Type5_200* p200;
};

struct Type5_200
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1(State*, unsigned int, unsigned __int64, unsigned int);

void State::exec_negate_i()
{
	Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1(this, 0xc4, p0->p20->p28->p28->p200->uc8, 0x3f);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_negate_i

// @f4 0x1420e8e10  Scaleform/gfx/as3/as3_codeexecute.cpp:1672
namespace ns_Scaleform_GFx_AS3_VM_exec_negate_i {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    ~CheckResult() {}
    uint8_t unknown000;
};

class Value
{
public:
    uint8_t unknown000[0x10];
    int unknown010;
    CheckResult Convert2Int32(long&) const;
    void SetSInt32(long);
};

class VM
{
public:
    uint8_t unknown000[0x40];
    Value* opStack;
};

}}}

void Scaleform_GFx_AS3_VM_exec_negate_i(Scaleform::GFx::AS3::VM* const object)
{
    Scaleform::GFx::AS3::Value* value = object->opStack;
    long number;
    if (value->Convert2Int32(number).unknown000 != 0)
    {
        value->SetSInt32(number);
        value->unknown010 = -value->unknown010;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_negate_i

// @f4 0x1420e8e80  Scaleform/gfx/as3/as3_tracer.cpp:931
namespace ns_Scaleform_GFx_AS3_TR_State_exec_newactivation {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <typename T, int SID>
struct AllocatorDH {};

template <typename T, typename Allocator, typename SizePolicy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t Policy;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

template <typename T, int SID, typename SizePolicy>
struct ArrayDH {
    ArrayDataBase<T, AllocatorDH<T, SID>, SizePolicy> Data;
    const void* pHeap;

    void PushBack(const T& val) {
        Data.ResizeNoConstruct(pHeap, Data.Size + 1);
        T* p = &Data.Data[Data.Size - 1];
        if (p) {
            new (p) T(val);
        }
    }
};

namespace GFx {
namespace AS3 {

namespace Abc {
namespace Code {
enum OpCode {
    op_newactivation = 0x57
};
}

class MbiInd {
public:
    int32_t Ind;
};
}

namespace InstanceTraits {
class Traits;
}

class VMFile {
public:
    InstanceTraits::Traits& GetActivationInstanceTraits(Abc::MbiInd mbi_ind);
};

struct VMAbcFile {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    VMFile* pFile;
    Abc::MbiInd MbiIndVal;
};

class Value {
public:
    uint32_t Flags;
    uint64_t Bonus;
    void* V1;
    uint64_t V2;

    Value(InstanceTraits::Traits* v) : Flags(8), Bonus(0), V1(v) {}
    Value(const Value& other) {
        V1 = other.V1;
        Flags = other.Flags;
        V2 = other.V2;
        Bonus = other.Bonus;
    }
};

namespace TR {
class State;
}

class Tracer {
    friend class TR::State;
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    VMAbcFile* pFile;

private:
    void PushNewOpCode(Abc::Code::OpCode op);
};

namespace TR {

class State {
public:
    Tracer* pTracer;
    uint64_t BCP;
    uint64_t OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;

    void exec_newactivation();
};

// src: PC_PDB_2019 0x1420e8e80
void State::exec_newactivation() {
    pTracer->PushNewOpCode(Abc::Code::op_newactivation);
    VMFile* vmFile = pTracer->pFile->pFile;
    InstanceTraits::Traits& tr = vmFile->GetActivationInstanceTraits(pTracer->pFile->MbiIndVal);
    OpStack.PushBack(Value(&tr));
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_newactivation

// @f4 0x1420e91a0  Scaleform/gfx/as3/as3_tracer.cpp:654
namespace ns_Scaleform_GFx_AS3_TR_State_exec_newcatch {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};
template <class T, class A, class P>
struct ArrayDataBase
{
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    unsigned __int64 Alloc;
public:
    void ResizeNoConstruct(const void* src, unsigned __int64 n);
};

namespace GFx {
namespace AS3 {

class Value
{
public:
    unsigned int Type;
    unsigned int Flags;
    unsigned __int64 A;
    unsigned __int64 B;
    unsigned __int64 C;
};

namespace Abc { namespace Code {
enum OpCode { OP_NewCatch = 90 };
} }

struct Level4;
struct Level3;
struct Level2;
struct Level1;

struct Level4 { unsigned char pad[0xc8]; unsigned __int64 field; };
struct Level3 { unsigned char pad[0x1d8]; Level4* next; };
struct Level2 { unsigned char pad[0x28]; Level3* next; };
struct Level1 { unsigned char pad[0x28]; Level2* next; };

namespace TR { class State; }

class Tracer
{
    friend class TR::State;
    unsigned char pad[0x20];
    Level1* level1;
    void PushNewOpCode(Abc::Code::OpCode op, unsigned __int64 arg);
};

template <class T, int N, class P>
struct ArrayDH
{
    ArrayDataBase<T, AllocatorDH<T, N>, P> Data;
};

namespace TR {

class State
{
public:
    void exec_newcatch(unsigned long v);
private:
    Tracer* pTracer;
    unsigned __int64 BCP;
    unsigned __int64 OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    unsigned __int64 RegistersAlive[2];
};

// src: PC_PDB_2019 0x1420e91a0
void State::exec_newcatch(unsigned long v)
{
    void* sourceValue;
    ArrayDH<Value, 2, ArrayDefaultPolicy>* self = (ArrayDH<Value, 2, ArrayDefaultPolicy>*)this;
    ((State*)self)->pTracer->PushNewOpCode(Abc::Code::OP_NewCatch, v);

    sourceValue = (void*)pTracer->level1->next->next->next->field;
    ArrayDataBase<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy>* data =
        &((State*)self)->OpStack.Data;
    unsigned __int64 count = data->Size + 1;
    unsigned __int64 alloc = data->Alloc;
    data->ResizeNoConstruct((const void*)alloc, count);

    Value* last = data->Data + data->Size - 1;
    if (last)
    {
        unsigned __int64 extra[4];
        last->B = (unsigned __int64)sourceValue;
        last->Type = 8;
        last->C = extra[3];
        last->A = 0;
    }
    (void)self;
}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_newcatch

// @f4 0x1420e9950  Scaleform/gfx/as3/as3_tracer.cpp:597
namespace ns_Scaleform_GFx_AS3_TR_State_exec_newfunction {
// A script value: kind 8 holds an object.  src: modding community (Scaleform AS3 Value)
struct ScriptValue {
    explicit ScriptValue(void* object) : flags(8), bonus(0), object(object) {}
    ScriptValue(const ScriptValue& other) {
        object = other.object;
        flags = other.flags;
        extra = other.extra;
        bonus = other.bonus;
    }

    uint32_t flags;
    void* bonus;
    void* object;
    void* extra;
};

struct ValueArray;
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(ValueArray* array, void* heap, size_t size);

struct ValueArray {
    void PushBack(const ScriptValue& value) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(this, heap, size + 1);
        ScriptValue* slot = data + size - 1;
        if (slot) {
            new (slot) ScriptValue(value);
        }
    }

    ScriptValue* data;
    size_t size;
    size_t capacity;
    void* heap;
};

struct GlobalsHolder {
    uint8_t unk00[0xc8];
    void* globals;
};

struct DomainHolder {
    uint8_t unk00[0x1e8];
    GlobalsHolder* holder;
};

struct DomainLink {
    uint8_t unk00[0x28];
    DomainHolder* domain;
};

struct ScriptFile {
    uint8_t unk00[0x28];
    DomainLink* link;
};

struct VirtualMachine {
    uint8_t unk00[0x20];
    ScriptFile* file;
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(VirtualMachine* vm, uint32_t kind, uint32_t value);

struct State {
    VirtualMachine* vm;
    uint8_t unk08[0x30];
    ValueArray values;
    void exec_newfunction(unsigned long value);
};

// Records value with the machine, then pushes the domain's globals object.
void State::exec_newfunction(unsigned long method_ind) {
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(vm, 0x40, method_ind);
    values.PushBack(ScriptValue(vm->file->link->domain->holder->globals));
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_newfunction

// @f4 0x1420e99e0  Scaleform/gfx/as3/as3_vm.cpp:2995
namespace ns_Scaleform_GFx_AS3_VM_exec_newfunction {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual void Unused58();
    virtual void Free(void* p) throw();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
typedef unsigned __int64 UPInt;
typedef unsigned char UByte;
struct ArrayDefaultPolicy { UPInt Capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
public:
    T* Data;
    UPInt Size;
    Policy SizePolicy;
};
template<class T, int Stat, class Policy> class ArrayDH : public ArrayLH<T, Stat, Policy> {
    MemoryHeap* pHeap;
};
template<class T, int Stat> class AllocatorPagedCC {};
template<class T, int Shift, int Increment, int Stat> class ArrayPagedCC {
public:
    AllocatorPagedCC<T, Stat> Allocator;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;

    UPInt GetSize() const { return Size; }
    bool IsEmpty() const { return Size == 0; }
    const T& At(UPInt index) const
    {
        return Pages[index >> Shift][index & ((1 << Shift) - 1)];
    }
    const T& Back() const { return Pages[(Size - 1) >> Shift][(Size - 1) & ((1 << Shift) - 1)]; }
};
template<class T> class Pickable {
public:
    T* pV;
};

namespace GFx {

struct ASStringNode {
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
};

namespace AS3 {
template<int Stat> class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC();
    void AddRef_Unsafe()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
private:
    uintptr_t collectorAndFlags;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    unsigned RefCount;
};

namespace Instances {
class FunctionBase {};
class Function : public FunctionBase {};
namespace fl { class GlobalObjectScript; class GlobalObject; class Namespace; }
}

class WeakProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }

    int RefCount;
};

class Value {
public:
    Value() : Flags(0) { Bonus = 0; }
    Value(const Value& source) throw()
        : Flags(source.Flags), Bonus(source.Bonus), value(source.value)
    {
        source.AddRef();
    }
    ~Value() throw()
    {
        if (static_cast<int>(Flags & 31) > 9) {
            if ((UByte)(Flags >> 9) & 1)
                Bonus->Release();
            else
                ReleaseInternal();
        }
    }
    Instances::fl::GlobalObjectScript* GlobalObjectPointer() const
    {
        return reinterpret_cast<Instances::fl::GlobalObjectScript*>(value.object);
    }
    enum KindType { kObject = 12, kClass, kFunction, kThunkFunction };
    KindType GetKind() const { return static_cast<KindType>(Flags & 31); }
    bool HoldsObject() const
    {
        switch (GetKind())
        {
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            return true;
        default:
            return false;
        }
    }
    void PickUnsafe(Instances::FunctionBase* function) throw();
private:
    void AddRef() const
    {
        if (static_cast<int>(Flags & 31) > 9) {
            if ((UByte)(Flags >> 9) & 1)
                ++Bonus->RefCount;
            else
                AddRefInternal();
        }
    }
    void AddRefInternal() const
    {
        switch (static_cast<int>(Flags & 31)) {
        case 10:
            ++value.stringNode->RefCount;
            break;
        case 11: case 12: case 13: case 14: case 15:
            if (value.object)
                value.object->AddRef_Unsafe();
            break;
        case 16: case 17:
            if (value.extra)
                value.extra->AddRef_Unsafe();
            break;
        }
    }
    void ReleaseWeakRef() throw();
    void ReleaseInternal() throw();
    unsigned long Flags;
    WeakProxy* Bonus;
    struct VU {
        union { ASStringNode* stringNode; RefCountBaseGC<328>* object; };
        RefCountBaseGC<328>* extra;
    } value;
};

class VMAbcFile;
template<class T> class SPtr { T* pObject; };
class ValueRegisterFile {
public:
    struct Page;
    unsigned short Size;
    Value* Registers;
    unsigned uiUnknown10; // meaning unknown
    Page* CurrentPage;
    Page* Reserved;
};
typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeArray;

class CallFrame {
public:
    bool DiscardResult;
    bool ACopy;
    unsigned __int64 ScopeStackBaseInd;
    const unsigned __int64* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    int MBIIndex;
    const ScopeArray* pSavedScope;
    const class Traits* OriginationTraits;
    ScopeArray* pScopeStack;
    Value* PrevInitialStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;

    Instances::fl::GlobalObjectScript* GetGlobalObject() const
    {
        if (pSavedScope->Size)
            return pSavedScope->Data[0].GlobalObjectPointer();
        const Value& receiver = pRegisterFile->Registers[0];
        return receiver.HoldsObject() ? receiver.GlobalObjectPointer() : 0;
    }
};

namespace Classes {
class Function;
}

namespace ClassTraits {
class Function
{
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void InitOfClass() throw();

    Classes::Function& GetInstanceClass() throw()
    {
        if (!pClass)
            InitOfClass();
        return *pClass;
    }

    UByte Pad08[0x80];
    Classes::Function* pClass;
};
}

struct TraitsProvider
{
    UByte Pad00[0xc8];
    ClassTraits::Function* pFunctionTraits;
};

namespace Classes {
class Function {
public:
    Pickable<Instances::Function> MakeInstance(VMAbcFile&, unsigned long,
        const ScopeArray&, Instances::fl::GlobalObjectScript&) const throw();
};
}

class VM {
public:
    void exec_newfunction(const CallFrame& cf, unsigned long method_ind) throw();
private:
    Instances::fl::GlobalObjectScript* GetGlobalObject() const
    {
        Instances::fl::GlobalObjectScript* global;
        if (!CallStack.IsEmpty())
            global = CallStack.Back().GetGlobalObject();
        else
            global = 0;
        return global;
    }
public:
    Classes::Function& GetClassFunction() const { return pTraits->pFunctionTraits->GetInstanceClass(); }
private:
    void PushResult(Value& value)
    {
        ++OpStack.pCurrent;
        new (OpStack.pCurrent) Value(value);
    }

    virtual ~VM();
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    class StringManager& StringManagerRef;
    struct GCGuard { class ASRefCountCollector* Collector; } GC;
    class FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<class XMLSupport> XMLSupport_;
    struct ValueStack {
        struct Page;
        Value* pCurrent;
        Value* pBase;
        Page* pCurrentPage;
        Page* pReserved;
    } OpStack;
    ValueRegisterFile RegisterFile;
    ScopeArray ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
    UByte Pad110[0xd8];
    TraitsProvider* pTraits;
};

// src: PC_PDB_2019 0x1420e99e0
void VM::exec_newfunction(const CallFrame& cf, unsigned long method_ind) throw()
{
    Instances::fl::GlobalObjectScript* global = GetGlobalObject();
    const ScopeArray& scope = *cf.pSavedScope;
    VMAbcFile& file = *cf.pFile;
    Pickable<Instances::Function> funct =
        GetClassFunction().MakeInstance(file, method_ind, scope, *global);
    Value value;
    value.PickUnsafe(funct.pV);
    PushResult(value);
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_newfunction

// @f4 0x1420ea2f0  Scaleform/gfx/as3/as3_tracer.cpp:1137
namespace ns_Scaleform_GFx_AS3_TR_State_exec_nextvalue {
// src: PC_PDB_2019 0x1420ea2f0 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, template arguments, enumerators)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heap, unsigned __int64 target);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        // grow or shrink; new slots are default-built in place
        void Resize(unsigned __int64 wanted)
        {
            unsigned __int64 before = this->Size;
            this->ResizeNoConstruct(pHeap, wanted);
            if (wanted > before)
            {
                T* slot = this->Data + before;
                for (unsigned __int64 n = wanted - before; n != 0; --n, ++slot)
                {
                    new (slot) T();
                }
            }
        }

        // one more slot at the end, copy-built in place
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            new (this->Data + this->Size - 1) T(value);
        }

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PopBack, PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        void PopBack(unsigned __int64 howMany = 1) { Data.Resize(Data.Size - howMany); }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum type, enumerator)
                class Code
                {
                public:
                    enum OpCode
                    {
                        op_nextvalue = 0x23
                    };
                };
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            class WeakProxy;
            class VM;

            // src: PDB 1.10.155 (member)
            template <class T>
            class SPtr
            {
            public:
                T* pObject;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (layout up to ITraits)
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.pObject; }

                    uint8_t unknown000[0xc8];
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (layout up to TraitsObject)
            class VM
            {
            public:
                ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject.pObject; }

                uint8_t unknown000[0x1d8];
                SPtr<ClassTraits::fl::Object> TraitsObject;
            };

            // src: PDB 1.10.155 (layout up to VMRef)
            class VMFile
            {
            public:
                VM& GetVM() const { return VMRef; }

                uint8_t unknown000[0x28];
                VM& VMRef;
            };

            // src: PDB 1.10.155 (base)
            class VMAbcFile : public VMFile
            {
            };

            // src: PDB 1.10.155 (layout up to pFile)
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

                uint8_t unknown000[0x28];
                VMAbcFile* pFile;
            };

            // src: PDB 1.10.155 (members, constructors)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kInstanceTraits = 8
                };

                enum TraceNullType
                {
                    NotNull = 0,
                    Null = 1,
                    NullOrNot = 2
                };

                // src: PDB 1.10.155 (one member)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (used member plus a gap at the union's size)
                union V1U
                {
                    InstanceTraits::Traits* ITr;
                    uint64_t unknown000[0x1];
                };

                // src: PDB 1.10.155 (_1; _2 unused, kept as an offset gap)
                struct VStruct
                {
                    V1U _1;
                    uint64_t unknown008[0x1];
                };

                // src: PDB 1.10.155 (used member plus a gap at the union's size)
                union VU
                {
                    VStruct VS;
                    uint64_t unknown000[0x2];
                };

                Value() : Flags(kUndefined) {}

                // a traced value of the given type; the null state sits in bits 5-6
                Value(InstanceTraits::Traits& traits, TraceNullType nullState)
                    : Flags(kInstanceTraits | (static_cast<unsigned long>(nullState) << 5))
                {
                    value.VS._1.ITr = &traits;
                }

                // member by member; the reference count step is left out (here only traits values are copied)
                Value(const Value& from) : Flags(from.Flags), Bonus(from.Bonus), value(from.value) {}

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            namespace TR
            {
                class State;
            }

            // src: PDB 1.10.155 (members up to CF, PushNewOpCode)
            class Tracer
            {
                friend class TR::State;

            public:
                VM& GetVM() const { return CF.GetFile().GetVM(); }
                InstanceTraits::Traits& GetObjectType() const { return GetVM().GetClassTraitsObject().GetInstanceTraits(); }

            private:
                void PushNewOpCode(Abc::Code::OpCode code);

                uint8_t unknown000[0x20];
                const CallFrame& CF;
            };

            namespace TR
            {
                // src: PDB 1.10.155 (members up to OpStack, exec_nextvalue)
                class State
                {
                public:
                    void exec_nextvalue();

                    Tracer& GetTracer() const { return *pTracer; }
                    InstanceTraits::Traits& GetObjectType() const { return GetTracer().GetObjectType(); }
                    void PopOp(unsigned __int64 howMany = 1) { OpStack.PopBack(howMany); }
                    void PushOp(InstanceTraits::Traits& traits, Value::TraceNullType nullState)
                    {
                        OpStack.PushBack(Value(traits, nullState));
                    }

                    Tracer* pTracer;
                    unsigned __int64 BCP;
                    unsigned __int64 OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                void State::exec_nextvalue()
                {
                    // the index and the object come off the stack; the next value (an Object, never null) goes on
                    GetTracer().PushNewOpCode(Abc::Code::op_nextvalue);

                    PopOp();
                    PopOp();

                    PushOp(GetObjectType(), Value::NotNull);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_nextvalue

// @f4 0x1420ea530  Scaleform/gfx/as3/as3_tracer.cpp:1214
namespace ns_Scaleform_GFx_AS3_TR_State_exec_not {
struct State;
struct Type1_0;
struct Type2_20;
struct Type3_28;
struct Type4_28;
struct Type5_1f0;

struct State
{
	Type1_0* p0;
    void exec_not();
};

struct Type1_0
{
	char pad00[0x20];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Type3_28
{
	char pad00[0x28];
	Type4_28* p28;
};

struct Type4_28
{
	char pad00[0x1f0];
	Type5_1f0* p1f0;
};

struct Type5_1f0
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1(State*, unsigned int, unsigned __int64, unsigned int);

void State::exec_not()
{
	Scaleform_GFx_AS3_TR_State_RefineOpCodeStack1(this, 0x96, p0->p20->p28->p28->p1f0->uc8, 0x22);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_not

// @f4 0x1420ea560  Scaleform/gfx/as3/as3_codeexecute.cpp:1318
namespace ns_Scaleform_GFx_AS3_VM_exec_not {
uint64_t Scaleform_GFx_AS3_Value_Convert2Boolean(uint64_t);
uint64_t Scaleform_GFx_AS3_Value_SetBool(uint64_t, uint32_t);

void Scaleform_GFx_AS3_VM_exec_not(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x40);
    const uint64_t callResult1 = Scaleform_GFx_AS3_Value_Convert2Boolean(value1);
    Scaleform_GFx_AS3_Value_SetBool(value1, static_cast<uint32_t>(static_cast<uint8_t>(callResult1)));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value1 + 0x10);
    *reinterpret_cast<uint8_t*>(value1 + 0x10) = static_cast<uint8_t>(value4 == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_not

// @f4 0x1420eb4d0  Scaleform/gfx/as3/as3_tracer.cpp:2242
namespace ns_Scaleform_GFx_AS3_TR_State_exec_pop {
void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(void*,int);

namespace Scaleform { namespace GFx { namespace AS3 {

// src: PC_PDB_2019 Traits
class Traits;

struct ClassTraits {
    char pad0[0xc8];
    const Traits* ITraits;
};

struct LocalVM {
    char pad0[0x1f0];
    ClassTraits* TraitsBoolean;
    ClassTraits* TraitsNumber;
    ClassTraits* TraitsInt;
    ClassTraits* TraitsUint;
    char pad210[0x268 - 0x210];
    const Traits* TraitsNull;
    const Traits* TraitsVoid;
};

struct Holder2 {
    char pad0[0x28];
    LocalVM* VMRef;
};

struct Holder1 {
    char pad0[0x28];
    Holder2* pFile;
};

// src: PC_PDB_2019 Value
class Value {
public:
    Value() : Flags(0), Bonus(0) {}
    uint32_t Flags;
    void* Bonus;
    void* value[2];
};

// src: PC_PDB_2019 Tracer
class Tracer {
public:
    char pad0[0x20];
    Holder1* CF;
    LocalVM& GetVM() const { return *CF->pFile->VMRef; }
    // src: PC_PDB_2019 0x1420b4f90
    bool IsPrimitiveType(const Traits* tr) const
    {
        const LocalVM& vm = GetVM();
        return tr == vm.TraitsBoolean->ITraits
            || tr == vm.TraitsVoid
            || tr == vm.TraitsNull
            || tr == vm.TraitsInt->ITraits
            || tr == vm.TraitsUint->ITraits
            || tr == vm.TraitsNumber->ITraits;
    }
};

}}}

namespace Scaleform {

// src: PC_PDB_2019 ArrayDefaultPolicy
struct ArrayDefaultPolicy { uint64_t Capacity; };

// src: PC_PDB_2019 AllocatorDH
template <class T, int SID> struct AllocatorDH {};

// src: PC_PDB_2019 ArrayDataBase
template <class T, class A, class P>
struct ArrayDataBase {
    T* Data;
    uint64_t Size;
    P Policy;
    // src: PC_PDB_2019 0x1420cbf50
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize);
};

// src: PC_PDB_2019 ArrayDH
template <class T, int SID, class P>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, SID>, P> {
public:
    const void* pHeap;
    void Resize(uint64_t newSize)
    {
        uint64_t oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize) {
            T* p = this->Data + oldSize;
            for (uint64_t n = newSize - oldSize; n != 0; --n, ++p)
                ::new (p) T();
        }
    }
};

}

namespace Scaleform { namespace GFx { namespace AS3 { namespace TR {

// src: PC_PDB_2019 State
class State {
public:
    Tracer* pTracer;
    uint64_t BCP;
    uint64_t OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;

    void exec_pop();
private:
    // src: PC_PDB_2019 0x1420ae6b0
    const Traits* GetValueTraits(const Value& v) const;
};

// src: PC_PDB_2019 0x1420eb4d0
void State::exec_pop()
{
    Tracer& tracer = *pTracer;
    ArrayDH<Value, 2, ArrayDefaultPolicy>& stack = OpStack;
    const Traits* tr = GetValueTraits(stack.Data[stack.Size - 1]);
    if (tracer.IsPrimitiveType(tr))
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(&tracer, 0x6b);
    else
        Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(&tracer, 0x29);
    stack.Resize(stack.Size - 1);
}

}}}}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_pop

// @f4 0x1420eb5d0  Scaleform/gfx/as3/as3_codeexecute.cpp:784
namespace ns_Scaleform_GFx_AS3_VM_exec_pop {
struct MemoryHeap {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C(__int64);
};

extern __int64 Scaleform_Memory_pGlobalHeap;
__int64 Scaleform_GFx_AS3_Value_ReleaseInternal(__int64);

__int64 Scaleform_GFx_AS3_VM_exec_pop(__int64 obj)
{
    __int64 ptr2;
    __int64 ptr = *(__int64*)(obj + 0x40);
    unsigned int value = *(int*)ptr;
    __int64 result = value & 31;
    if ((char)(unsigned char)result > 9) {
        if (((unsigned char)(value >> 9) & 1) != 0) {
            ptr2 = *(__int64*)(ptr + 8);
            *(int*)ptr2 -= 1;
            if (*(int*)ptr2 == 0) {
                ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Unk_0C(ptr2);
            }
            *(int*)ptr &= -544;
            *(__int64*)(ptr + 8) = 0;
            *(__int64*)(ptr + 0x10) = 0;
            *(__int64*)(ptr + 0x18) = 0;
            *(__int64*)(obj + 0x40) += (__int64)-32;
            return (int)(__int64)(unsigned int)0;
        }
        result = Scaleform_GFx_AS3_Value_ReleaseInternal(ptr);
    }
    *(__int64*)(obj + 0x40) += (__int64)-32;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_pop

// @f4 0x1420eb660  Scaleform/gfx/as3/as3_tracer.cpp:2558
namespace ns_Scaleform_GFx_AS3_TR_State_exec_popscope {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++pdata)
            ::new (pdata) T();
    }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    T& Back() { return this->Data[this->Size - 1]; }

    __forceinline void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    __forceinline void PopBack() { Resize(this->Size - 1); }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    class Value {
    public:
        Value() : Flags(0), Bonus(nullptr) {}

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_popscope = 0x1d };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op);
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_popscope();

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;     // 38
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;  // 58
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420eb660
void TR::State::exec_popscope()
{
    pTracer->PushNewOpCode(Abc::Code::op_popscope);
    ScopeStack.PopBack();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_popscope

// @f4 0x1420eb6e0  Scaleform/gfx/as3/as3_codeexecute.cpp:708
namespace ns_Scaleform_GFx_AS3_VM_exec_popscope {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void const* Heap;

    void ResizeNoConstruct(void const* heap, unsigned __int64 newSize);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
};

template <class S>
class ArrayBase {
public:
    S Data;

    unsigned __int64 GetSize() const { return Data.Size; }

    void Resize(unsigned __int64 newSize) {
        unsigned __int64 oldSize = Data.Size;
        Data.ResizeNoConstruct(Data.Heap, newSize);
        if (newSize > oldSize) {
            typename S::ValueType* p = Data.Data + oldSize;
            unsigned __int64 count = newSize - oldSize;
            for (unsigned __int64 i = 0; i < count; ++i) {
                ::new ((void*)&p[i]) typename S::ValueType();
            }
        }
    }

    void PopBack(unsigned __int64 count = 1) {
        Resize(Data.Size - count);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint64_t Bonus;
    struct VU {
        void* pInstance;
        uint64_t v[1];
    } value;

    Value() : Flags(0), Bonus(0) {}
};

class VM {
public:
    char pad_00[0x88];
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;

    // src: PC_PDB_2019 0x1420eb6e0
    void exec_popscope();
};

void VM::exec_popscope() {
    ScopeStack.PopBack();
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_popscope

// @f4 0x1420eb7d0  Scaleform/gfx/as3/as3_codeexecute.cpp:748
namespace ns_Scaleform_GFx_AS3_VM_exec_pushbyte {
// Pushes a signed character onto an operand stack of 32-byte values as an integer value (kind 2).

union VU
{
    int32_t VInt;
    struct
    {
        void* p1;
        void* p2;
    } VS;
};

struct Value
{
    union
    {
        uint64_t Header;
        uint32_t Flags;    // kind in the low 5 bits
    };                     // 00
    void* Bonus;           // 08
    VU value;      // 10
};

class VM
{
public:
    void Scaleform_GFx_AS3_VM_exec_pushbyte(char c);

    char pad[0x40];
    Value* pCurrent;       // 40
};

void VM::Scaleform_GFx_AS3_VM_exec_pushbyte(char c)
{
    ++pCurrent;
    pCurrent->Header = 0;
    Value* top = pCurrent;
    top->Flags = (top->Flags & ~0x1Fu) | 2;
    VU v;
    v.VInt = c;
    top->value = v;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_pushbyte

// @f4 0x1420eb8b0  Scaleform/gfx/as3/as3_codeexecute.cpp:845
namespace ns_Scaleform_GFx_AS3_VM_exec_pushdouble {
// Scaleform::GFx::AS3::VM::exec_pushdouble - 0x1420eb8b0, 55 bytes
// Vendor sources: Scaleform/GFx/AS3/AS3_CodeExecute.cpp (VM::exec_pushdouble),
// Scaleform/GFx/AS3/AS3_ValueStack.h (VSBase::Acquire1/Top0),
// Scaleform/GFx/AS3/AS3_Value.h (Value::SetNumberUnsafe/SetKind, Value layout).
// Stand-in Scaleform types (project debt, standards Q5).

typedef signed __int64 SPInt;
typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;
typedef int SInt32;
typedef double Number;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value
{
public:
    enum KindType { kUndefined = 0, kNull = 1, kInt = 2, kUInt = 3, kNumber = 4 };
    enum { kindMask = 0x1B };

    void SetNumberUnsafe(Number v)
    {
        SetKind(kNumber);
        value = v;
    }

private:
    void SetKind(KindType v)
    {
        // Four bits.
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }

    // Size: one word.
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(void* v) : pWeakProxy(v) {}
        void* pWeakProxy;
    };

    // Size: one word.
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        void* VStr;
        void* VObj;
    };

    // Size: one word.
    union V2U
    {
        void* VObj;
    };

    // Size: two words.
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    // Size: two words.
    // Both parts have to be initialized because they will be used to calculate a hash key.
    union VU
    {
    public:
        VU() {}
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(Number v) { VNumber = v; }

        VStruct VS;
        double VNumber;
    };

    UInt32 Flags;
    Extra Bonus;
    VU value;
};

class ValueStack
{
public:
    typedef Value ValueType;

    ValueType& Top0() { return *pCurrent; }

    void Acquire1()
    {
        ++pCurrent;
        *(UPInt*)pCurrent = 0;
    }

protected:
    // Pointer to the current element.
    // In case of a stack initial value should point to an element previous
    // to a first valid pointer so we can safely increase it in Push().
    ValueType* pCurrent;
    ValueType* pStack;
};

class VM
{
public:
    void exec_pushdouble(Number v);

private:
    void* aVMReserved[8];
    ValueStack OpStack;
};

// src: PC_PDB_2019 0x1420eb8b0
void VM::exec_pushdouble(Number v)
{
    OpStack.Acquire1();
    OpStack.Top0().SetNumberUnsafe(v);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_pushdouble

// @f4 0x1420eb8f0  Scaleform/gfx/as3/as3_codeexecute.cpp:770
namespace ns_Scaleform_GFx_AS3_VM_exec_pushfalse {
union ValueData { bool b; struct { void* a; void* c; } p; };
struct Value {
    unsigned int flags; unsigned int hi; void* bonus; ValueData data;
};
struct VM {
    char pad[0x40]; Value* top;
    void Scaleform_GFx_AS3_VM_exec_pushfalse();
};
void VM::Scaleform_GFx_AS3_VM_exec_pushfalse() {
    ++top;
    ValueData d;
    d.b = false;
    *(unsigned __int64*)top = 0;
    Value* v = top;
    v->flags = (v->flags & 0xffffffe1) | 1;
    v->data = d;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_pushfalse

// @f4 0x1420eb930  Scaleform/gfx/as3/as3_tracer.cpp:993
namespace ns_Scaleform_GFx_AS3_TR_State_exec_pushint {
struct File
{
    uint8_t mapData[0x38];
    const int32_t* indices;
};

struct VMAbcFile
{
    uint8_t collectionData[0x98];
    File* map;
};

struct CallFrame
{
    uint8_t tableData[0x28];
    VMAbcFile* collection;
};

struct Tracer
{
    uint8_t streamData[0x20];
    CallFrame* table;
};

union VU
{
    int32_t index;
    uint64_t words[2];
};

struct Value
{
    uint32_t kind;
    void* context;
    VU payload;

    explicit Value(int32_t index) : kind(2), context(0)
    {
        payload.index = index;
    }

    Value(const Value& other) : kind(other.kind), context(other.context), payload(other.payload) {}
};

struct CommandAllocator;
struct CommandArray
{
    Value* commands;
    size_t count;
    size_t capacity;
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(Tracer* stream, uint32_t opcode, int64_t operand);
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(CommandArray* commands, CommandAllocator* allocator, size_t count);

struct State
{
    Tracer* stream;
    uint8_t writerData[0x30];
    CommandArray pending;
    CommandAllocator* allocator;

    void Scaleform_GFx_AS3_TR_State_exec_pushint(long index);
};

void State::Scaleform_GFx_AS3_TR_State_exec_pushint(long v)
{
    int32_t mappedIndex = stream->table->collection->map->indices[v];
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(stream, 0x2d, mappedIndex);

    Value command(mappedIndex);
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(&pending, allocator, pending.count + 1);
    new (pending.commands + pending.count - 1) Value(command);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_pushint

// @f4 0x1420eb9c0  Scaleform/gfx/as3/as3_codeexecute.cpp:831
namespace ns_Scaleform_GFx_AS3_VM_exec_pushint {
// Scaleform::GFx::AS3::VM::exec_pushint - 0x1420eb9c0, 61 bytes.


typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef signed long      SInt32;

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    enum KindType { kUndefined = 0, kNull = 1, kInt = 2, kUInt = 3, kNumber = 4 };
    enum { kindMask = 0x1F };

    void SetSInt32Unsafe(SInt32 v)
    {
        SetKind(kInt);
        value = v;
    }

private:
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(void* v) : pWeakProxy(v) {}
        void* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        void* VStr;
        void* VObj;
    };

    union V2U
    {
        void* VObj;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
    public:
        VU() {}
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(double v) { VNumber = v; }
        VStruct VS;
        double VNumber;
    };

    UInt32 Flags;
    Extra Bonus;
    VU value;
};

class ValueStack
{
public:
    typedef Value ValueType;

    ValueType& Top0() { return *pCurrent; }

    void Acquire1()
    {
        ++pCurrent;
        *(UPInt*)pCurrent = 0;
    }

protected:
    // Pointer to the current element.
    ValueType* pCurrent;
    ValueType* pStack;
};

class VM
{
public:
    void exec_pushint(SInt32 v);

private:
    void* aVMReserved[8];
    ValueStack OpStack;
};

// Take the next operand-stack slot and fill it in place with the byte-code's
// 32-bit integer operand: kind kInt, value written straight over the cleared
// slot without touching the reference counts.
// src: PC_PDB_2019 0x1420eb9c0
void VM::exec_pushint(SInt32 v)
{
    OpStack.Acquire1();
    OpStack.Top0().SetSInt32Unsafe(v);
}

}}} // namespace Scaleform { GFx { AS3
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_pushint

// @f4 0x1420ebaf0  Scaleform/gfx/as3/as3_codeexecute.cpp:777
// Returns the current global time value.  src: traced callee
extern "C" double Scaleform_GFx_NumberUtil_NaN();

// The arena owner.  src: reasoned name
struct ArenaOwner {
    uint8_t m_pad000[0x40];
    uint8_t* m_pNext;   // +0x40
};

// The allocated record.  src: reasoned name
struct AllocatedRecord {
    uint32_t m_uFlags;    // +0x00
    uint8_t m_pad004[0x0c];
    double m_dField10;    // +0x10
    double m_dField18;    // +0x18
};

// The uninitialised local pair; only the second word is used.  src: reasoned name
struct LocalPair {
    double m_dField00;
    double m_dField08;
    LocalPair() {}
};

// Allocates and initialises a record from the arena.  src: reasoned name
void Scaleform_GFx_AS3_VM_exec_pushnan(ArenaOwner* self)
{
    self->m_pNext += 0x20;
    *(uint64_t*)self->m_pNext = 0;
    AllocatedRecord* pRecord = (AllocatedRecord*)self->m_pNext;

    LocalPair local;
    double dNow = Scaleform_GFx_NumberUtil_NaN();

    pRecord->m_uFlags = (pRecord->m_uFlags & 0xffffffe4) | 4;
    pRecord->m_dField10 = dNow;
    pRecord->m_dField18 = local.m_dField08;
}

// @f4 0x1420ebb30  Scaleform/gfx/as3/as3_codeexecute.cpp:727
namespace ns_Scaleform_GFx_AS3_VM_exec_pushnull {
// src: PC_PDB_2019 0x1420ebb30
struct Slot
{
    volatile uint32_t Flags;
    uint8_t pad04[4];
    uint64_t Bonus;
    uint64_t value0;
    volatile uint64_t value1;
};
struct VM
{
    uint8_t pad[0x40];
    uint8_t* volatile sp;
    void exec_pushnull();
};
struct Uninitialized
{
    uint64_t a;
    volatile uint64_t x;
    Uninitialized() {}
};

void VM::exec_pushnull()
{
    Uninitialized u;
    sp += 0x20;
    uint8_t* p = sp;
    *(uint64_t*)p = 0;
    uint8_t* q = sp;
    Slot* s = (Slot*)q;
    uint32_t f = s->Flags;
    s->value0 = 0;
    s->Flags = (f & 0xffffffec) | 0xc;
    s->value1 = u.x;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_pushnull

// @f4 0x1420ebb70  Scaleform/gfx/as3/as3_tracer.cpp:1404
namespace ns_Scaleform_GFx_AS3_TR_State_exec_pushscope {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++pdata)
            ::new (pdata) T();
    }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    T& Back() { return this->Data[this->Size - 1]; }

    __forceinline void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    __forceinline void PopBack() { Resize(this->Size - 1); }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    class Value {
    public:
        Value() : Flags(0), Bonus(nullptr) {}

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_pushscope = 0x30 };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op);
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_pushscope();

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;     // 38
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;  // 58
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420ebb70
void TR::State::exec_pushscope()
{
    pTracer->PushNewOpCode(Abc::Code::op_pushscope);
    ScopeStack.PushBack(OpStack.Back());
    OpStack.PopBack();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_pushscope

// @f4 0x1420ebe60  Scaleform/gfx/as3/as3_tracer.cpp:956
namespace ns_Scaleform_GFx_AS3_TR_State_exec_pushshort {
struct Value
{
    int32_t first;
    int64_t second;
};

struct Entry
{
    Entry() {}
    Entry(const Entry& o) : type(o.type), pointer(o.pointer), value(o.value) {}

    int32_t type;           // 0x00
    void* pointer;          // 0x08
    Value value;  // 0x10
};

struct Array;
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(Array* array, void* allocator, uint64_t newSize);

struct Array
{
    Entry* data;  // 0x00
    uint64_t size;          // 0x08
    char pad10[0x18 - 0x10];
    void* allocator;        // 0x18

    void push_back(const Entry& entry)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(this, allocator, size + 1);
        Entry* e = &data[size - 1];
        new (e) Entry(entry);
    }
};

class State
{
public:
    void Scaleform_GFx_AS3_TR_State_exec_pushshort(long index);

    void* context;          // 0x00
    char pad08[0x38 - 0x8];
    Array entries;    // 0x38
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(void* context, int type, int64_t index);

void State::Scaleform_GFx_AS3_TR_State_exec_pushshort(long v)
{
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(context, 0x25, v);
    Entry entry;
    entry.type = 2;
    entry.pointer = 0;
    entry.value.first = v;
    entries.push_back(entry);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_pushshort

// @f4 0x1420ebee0  Scaleform/gfx/as3/as3_codeexecute.cpp:756
namespace ns_Scaleform_GFx_AS3_VM_exec_pushshort {
// Scaleform::GFx::AS3::VM::exec_pushshort - 0x1420ebee0, 61 bytes.


typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef signed long      SInt32;

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    enum KindType { kUndefined = 0, kNull = 1, kInt = 2, kUInt = 3, kNumber = 4 };
    enum { kindMask = 0x1F };

    void SetSInt32Unsafe(SInt32 v)
    {
        SetKind(kInt);
        value = v;
    }

private:
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(void* v) : pWeakProxy(v) {}
        void* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        void* VStr;
        void* VObj;
    };

    union V2U
    {
        void* VObj;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
    public:
        VU() {}
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(double v) { VNumber = v; }
        VStruct VS;
        double VNumber;
    };

    UInt32 Flags;
    Extra Bonus;
    VU value;
};

class ValueStack
{
public:
    typedef Value ValueType;

    ValueType& Top0() { return *pCurrent; }

    void Acquire1()
    {
        ++pCurrent;
        *(UPInt*)pCurrent = 0;
    }

protected:
    // Pointer to the current element.
    ValueType* pCurrent;
    ValueType* pStack;
};

class VM
{
public:
    void exec_pushshort(SInt32 v);

private:
    void* aVMReserved[8];
    ValueStack OpStack;
};

// Take the next operand-stack slot and fill it in place with the byte-code's
// short integer operand: kind kInt, value written straight over the cleared
// slot without touching the reference counts.
// src: PC_PDB_2019 0x1420ebee0
void VM::exec_pushshort(SInt32 v)
{
    OpStack.Acquire1();
    OpStack.Top0().SetSInt32Unsafe(v);
}

}}} // namespace Scaleform { GFx { AS3
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_pushshort

// @f4 0x1420ec110  Scaleform/gfx/as3/as3_codeexecute.cpp:818
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_VM_exec_pushstring {
// src: PC_PDB_2019 0x1420ec110
// Scaleform/GFx/AS3/AS3_All.cpp

#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char*   pData;      // 0x00
    char*         pManager;   // 0x08 (null string node lives at +0x68)
    ASStringNode* pNextAlloc; // 0x10
    unsigned int  RefCount;   // 0x18
};

class ASString
{
public:
    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    bool IsNull() const
    {
        return pNode == reinterpret_cast<ASStringNode*>(pNode->pManager + 0x68);
    }

    ASStringNode* pNode;
};

namespace AS3 {

class Value
{
public:
    enum { kKindMask = 0x1F };
    union V1 { void* pData; ASStringNode* pStr; };
    union V2 { void* pData; };
    struct VStruct
    {
        VStruct(void* p) { _1.pData = p; }
        V1 _1;
        V2 _2;
    };

    SF_INLINE void Construct(const ASString& s)
    {
        if (s.IsNull())
        {
            Flags = (Flags & ~0x13u) | 0xC;
            VS = VStruct(nullptr);
        }
        else
        {
            Flags = (Flags & ~0x15u) | 0xA;
            VS = VStruct(s.pNode);
            VS._1.pStr->AddRef();
        }
    }

    unsigned int Flags;    // 0x00
    unsigned int Bonus;    // 0x04
    void* pWeakProxy;      // 0x08
    VStruct VS;            // 0x10
};

class ValueStack
{
public:
    SF_INLINE void PushBackUndefined()
    {
        ++pCurrent;
        Value& v = *pCurrent;
        v.Flags = 0;
        v.Bonus = 0;
    }
    Value& Top0() { return *pCurrent; }

    Value* pCurrent;  // 0x00
};

class VMFile;

class VM
{
public:
    void exec_pushstring(VMFile& file, unsigned __int64 ind);

    void*      pVTable;            // 0x00
    bool       Initialized;        // 0x08
    bool       InDestructor;       // 0x09
    bool       LoadingAbcFile;     // 0x0A
    void*      pStringManagerRef;  // 0x10
    void*      pGC;                // 0x18
    void*      pUI;                // 0x20
    int        InInitializer;      // 0x28
    void*      MHeap;              // 0x30
    void*      pXMLSupport;        // 0x38
    ValueStack OpStack;            // 0x40
};

void VM::exec_pushstring(VMFile&, unsigned __int64 ind)
{
    // The interned string node arrives in the index slot of the folded body.
    OpStack.PushBackUndefined();
    ASString str(reinterpret_cast<ASStringNode*>(ind));
    OpStack.Top0().Construct(str);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_pushstring
#pragma pop_macro("SF_INLINE")

// @f4 0x1420ec180  Scaleform/gfx/as3/as3_codeexecute.cpp:763
namespace ns_Scaleform_GFx_AS3_VM_exec_pushtrue {
struct EntryDesc
{
    bool enabled;
    uint64_t value;
};

struct Entry
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    EntryDesc desc;
};

struct VM
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t next40;
    void exec_pushtrue();
};

// Allocates the next 0x20-byte arena entry, clears its header, sets state bit
// 0 and copies a default descriptor into it.
void VM::exec_pushtrue()
{
    next40 += 0x20;

    uint64_t* header = reinterpret_cast<uint64_t*>(next40);
    *header = 0;

    Entry* entry = reinterpret_cast<Entry*>(next40);
    entry->flags = (entry->flags & ~0x1Eu) | 1;

    EntryDesc desc;
    desc.enabled = true;
    entry->desc = desc;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_pushtrue

// @f4 0x1420ec1c0  Scaleform/gfx/as3/as3_tracer.cpp:1010
namespace ns_Scaleform_GFx_AS3_TR_State_exec_pushuint {
namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID>
struct AllocatorDH {
    static void Construct(T* p, const T& src) { ::new (p) T(src); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    T* Data;          // 00
    size_t Size;      // 08
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    void* pHeap;      // 18
};
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    void PushBack(const T& val) { Data.PushBack(val); }
    ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
};
namespace GFx { namespace AS3 {
class Value {
public:
    enum { kUInt = 3 };
    explicit Value(uint32_t v) : Flags(kUInt), Bonus(0) { value.VU.UIntValue = v; }
    Value(const Value& o) : Flags(o.Flags), Bonus(o.Bonus) { value.VS = o.value.VS; }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    union {
        union { uint32_t UIntValue; } VU;
        struct { void* p1; void* p2; } VS;
    } value;          // 10
};
namespace Abc {
struct ConstPool {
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
    uint32_t* UInts;   // 50
    uint32_t GetUInt(int ind) const { return UInts[ind]; }
};
struct File {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    ConstPool* pConstPool;   // 98
    const ConstPool& GetConstPool() const { return *pConstPool; }
};
namespace Code { enum OpCode { op_pushuint = 0x2e }; }
}
struct VMAbcFile {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Abc::File* pFile;   // 28
    const Abc::File& GetAbcFile() const { return *pFile; }
};
struct MethodInfoOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    VMAbcFile* pFile;   // 20
};
namespace TR { class State; }
class Tracer {
    friend class TR::State;
private:
    void PushNewOpCode(Abc::Code::OpCode op, uintptr_t arg);
public:
    const VMAbcFile& GetFile() const { return *reinterpret_cast<const MethodInfoOwner*>(this)->pFile; }
};
namespace TR {
class State {
public:
    void exec_pushuint(long v);
    Tracer& GetTracer() const { return *pTracer; }
    void PushOp(const Value& v) { OpStack.PushBack(v); }
    Tracer* pTracer;   // 00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;   // 38
};
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420ec1c0
void TR::State::exec_pushuint(long v) {
    const uint32_t value = GetTracer().GetFile().GetAbcFile().GetConstPool().GetUInt(v);
    GetTracer().PushNewOpCode(Abc::Code::op_pushuint, value);
    PushOp(Value(value));
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_pushuint

// @f4 0x1420ec250  Scaleform/gfx/as3/as3_codeexecute.cpp:838
namespace ns_Scaleform_GFx_AS3_VM_exec_pushuint {
struct EntryDesc
{
    uint32_t first;
    uint32_t pad;
    uint64_t second;
};

struct Entry
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    EntryDesc desc;
};

struct VM
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t next40;
    void exec_pushuint(unsigned long value);
};

// Allocates the next 0x20-byte arena entry, clears its header, sets state bits
// 0-1 and copies a descriptor whose first value comes from the caller.
void VM::exec_pushuint(unsigned long v)
{
    next40 += 0x20;

    uint64_t* header = reinterpret_cast<uint64_t*>(next40);
    *header = 0;

    Entry* entry = reinterpret_cast<Entry*>(next40);
    entry->flags = (entry->flags & ~0x1Cu) | 3;

    EntryDesc desc;
    desc.first = v;
    entry->desc = desc;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_pushuint

// @f4 0x1420ec290  Scaleform/gfx/as3/as3_tracer.cpp:1125
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_TR_State_exec_pushundefined {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (Scaleform_String_InitStruct_vftable) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = Scaleform_String_InitStruct_vftable; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                InstanceTraits::Traits& GetITraitsNumber() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object;
            class Value;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            WeakProxy* p = (WeakProxy*)Bonus;
                            if (--p->RefCount == 0)
                                Scaleform_Memory_pGlobalHeap->Free(p);
                        }
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                Value(InstanceTraits::Traits& tr) { Bonus = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++((WeakProxy*)Bonus)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = (WeakProxy*)Bonus;
                    if (--p->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_AS3_All;
extern unsigned int S9_AS3_All;
void __cdecl atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(S9_AS3_All & 1))
                {
                    S9_AS3_All |= 1;
                    ::new (&v_AS3_All) Value();
                    atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
                }
                return v_AS3_All;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_pushundefined = 0x21
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_pushundefined();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420ec290
                void State::exec_pushundefined()
                {
                    GetTracer().PushNewOpCode(Abc::Code::op_pushundefined);
                    PushOp(Value::GetUndefined());
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_pushundefined
#pragma pop_macro("SF_INLINE")

// @f4 0x1420ec710  Scaleform/gfx/as3/as3_vm.cpp:2608
namespace ns_Scaleform_GFx_AS3_VM_exec_returnvalue {
class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Value
{
    uint32_t flags;         // 0x00
    uint32_t pad04;
    int* shared;            // 0x08
    void* second;           // 0x10
    void* third;            // 0x18

    static bool IsOwned(uint32_t f) { return (f >> 9) & 1; }
    static int Kind(uint32_t f) { int k = f & 0x1f; return k; }
};

struct CallFrame
{
    bool flag;
    char pad01[0x87];
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

struct VM
{
    char pad00[0x40];
    Value* top;           // 0x40
    char pad48[0xf0 - 0x48];
    uint64_t frameCount;            // 0xf0
    char padf8[0x108 - 0xf8];
    CallFrame** frameBlocks;  // 0x108

    void Scaleform_GFx_AS3_VM_exec_returnvalue();
};

void Scaleform_GFx_AS3_VM_Coerce2ReturnType(VM* machine, Value* a, Value* b);

void VM::Scaleform_GFx_AS3_VM_exec_returnvalue()
{
    uint64_t index = frameCount - 1;
    if (frameBlocks[index >> 6][index & 0x3f].flag)
    {
        Value* v = top;
        uint32_t f = v->flags;
        if (Value::Kind(f) > 9)
        {
            if (Value::IsOwned(f))
            {
                int* shared = v->shared;
                if (--*shared == 0)
                    Scaleform_Memory_pGlobalHeap->Free(shared);
                v->flags &= 0xfffffde0;
                v->shared = 0;
                v->second = 0;
                v->third = 0;
            }
            else
            {
                Scaleform_GFx_AS3_Value_ReleaseInternal(v);
            }
        }
        --top;
    }
    else
    {
        Scaleform_GFx_AS3_VM_Coerce2ReturnType(this, top, top);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_returnvalue

// @f4 0x1420ec7d0  Scaleform/gfx/as3/as3_vm.cpp:2586
namespace ns_Scaleform_GFx_AS3_VM_exec_returnvoid {
// src: PC_PDB_2019 0x1420ec7d0

namespace Scaleform { namespace GFx { namespace AS3 {

class CounterHolder
{
public:
    char     Pad00[0x18];
    volatile unsigned C18;      // 0x18
    unsigned Pad1c;
    volatile unsigned C20;      // 0x20
};

class Value
{
public:
    unsigned Raw;      // 0x00
    unsigned Pad04;
    void*    P08;      // 0x08
    void*    P10;      // 0x10
    void*    P18;      // 0x18
};

class SlotEntry
{
public:
    bool     Occupied; // 0x00
    char     Pad01[0x87];
};

class VM
{
public:
    void*           Pad000[0x40 / 8];
    Value*          pCurrent_;    // 0x40
    char            Pad048[0xf0 - 0x48];
    unsigned __int64 OpCount_;    // 0xf0
    char            Pad0f8[0x108 - 0xf8];
    SlotEntry**     Pages_;       // 0x108

    void exec_returnvoid();
};

}}} // Scaleform::GFx::AS3

extern "C" unsigned v_AS3_All;
extern "C" void*    v_Bonus_pWeakProxy_AS3_All;
extern "C" void*    v_value_VNumber_AS3_All;
extern "C" void*    v_value_VS_2_VObj_AS3_All;
extern "C" unsigned S9_AS3_All;

extern "C" void atexit_atonexit(void (*fn)());
extern "C" void atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

void Scaleform::GFx::AS3::VM::exec_returnvoid()
{
    unsigned __int64 i = OpCount_ - 1;
    if (Pages_[i >> 6][i & 0x3f].Occupied)
        return;

    if ((S9_AS3_All & 1) == 0)
    {
        S9_AS3_All |= 1;
        v_AS3_All = 0;
        v_Bonus_pWeakProxy_AS3_All = 0;
        atexit_atonexit(&atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
    }

    Value* pv = ++pCurrent_;
    if (!pv)
        return;

    pv->Raw = v_AS3_All;
    pv->P08 = v_Bonus_pWeakProxy_AS3_All;
    pv->P10 = v_value_VNumber_AS3_All;
    pv->P18 = v_value_VS_2_VObj_AS3_All;

    unsigned v = v_AS3_All;
    int kind = (int)(v & 0x1f);
    if (kind <= 9)
        return;

    if ((unsigned char)(v >> 9) & 1)
    {
        ++*(unsigned*)v_Bonus_pWeakProxy_AS3_All;
        return;
    }

    CounterHolder* pc;
    switch (kind)
    {
    case 10:
    {
        CounterHolder* p = (CounterHolder*)v_value_VNumber_AS3_All;
        ++p->C18;
        return;
    }
    case 11: case 12: case 13: case 14: case 15:
        pc = (CounterHolder*)v_value_VNumber_AS3_All;
        break;
    case 16: case 17:
        pc = (CounterHolder*)v_value_VS_2_VObj_AS3_All;
        break;
    default:
        return;
    }
    if (pc)
    {
        ++pc->C20;
        pc->C20 &= 0x8fbfffff;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_returnvoid

// @f4 0x1420ec8e0  Scaleform/gfx/as3/as3_codeexecute.cpp:1422
namespace ns_Scaleform_GFx_AS3_VM_exec_rshift {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" long Scaleform_GFx_AS3_ToType_long_tmp;
extern "C" unsigned long Scaleform_GFx_AS3_ToType_unsigned_long_tmp;

namespace Scaleform {

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    __declspec(noalias) void SetSInt32(long number);
    __declspec(noalias) void SetUInt32(unsigned long number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        long VInt;
        unsigned long VUInt;
        struct { void* _1; void* _2; } VS;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_rshift();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

inline ConversionStatus ConvertShiftCount(Value& right)
{
    unsigned long converted;
    if (right.Convert2UInt32(converted))
    {
        right.SetUInt32(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

inline ConversionStatus ConvertLeftOperand(Value& left, ConversionStatus passed)
{
    long converted;
    ConversionStatus status = ConversionSucceeded;
    if (IsConversionSuccessful(passed) && left.Convert2Int32(converted))
        left.SetSInt32(converted);
    else
        status = ConversionFailed;
    return status;
}

template <class T>
struct OperandView
{
    T& Reference;
    const bool Passed;
    OperandView(T& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    T& Get() const { return Reference; }
};

template <class T>
__forceinline OperandView<T> SelectOperand(T& normal, T& fallback, bool flag)
{
    const OperandView<T> operand(normal, flag);
    if (operand.Succeeded())
        return OperandView<T>(operand.Get(), flag);
    return OperandView<T>(fallback, flag);
}

// src: PC_PDB_2019 0x1420ec8e0
void VM::exec_rshift()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertShiftCount(right);
    const unsigned long shift =
        SelectOperand(right.value.VUInt, Scaleform_GFx_AS3_ToType_unsigned_long_tmp, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertLeftOperand(left, passed);
    long& operand =
        SelectOperand(left.value.VInt, Scaleform_GFx_AS3_ToType_long_tmp, IsConversionSuccessful(passed)).Get();
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        operand >>= shift & 0x1f;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_rshift

// @f4 0x1420ecb90  Scaleform/gfx/as3/as3_tracer.cpp:2359
namespace ns_Scaleform_GFx_AS3_TR_State_exec_setglobalslot {
void Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(void *arg0, uint32_t arg1, uint32_t arg2);
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void *array, void *allocator, uint64_t newSize);

struct Value {
    uint32_t field0;
    uint32_t pad4;
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
};

struct Array {
    Value *data; // 0x00
    uint64_t size;       // 0x08
    uint64_t capacity;   // 0x10
    void *allocator;     // 0x18
};

struct State {
    void *field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    Array array38;
    void exec_setglobalslot(unsigned long slot_index);
};

void State::exec_setglobalslot(unsigned long slot_index)
{
    Array *arr;
    uint64_t oldSize;
    uint64_t newSize;

    Scaleform_GFx_AS3_Tracer_PushNewOpCode_uint64_AS3_All_2(field00, 0x6f, slot_index);
    arr = &array38;
    oldSize = arr->size;
    newSize = oldSize - 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(arr, arr->allocator, newSize);
    if (newSize > oldSize) {
        Value *ptr = arr->data + oldSize;
        newSize = newSize - oldSize;
        if (newSize != 0) {
            do {
                if (ptr != 0) {
                    ptr->field0 = 0;
                    ptr->field8 = 0;
                }
                ++ptr;
                --newSize;
            } while (newSize != 0);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_setglobalslot

// @f4 0x1420ecc10  Scaleform/gfx/as3/as3_codeexecute.cpp:1116
namespace ns_Scaleform_GFx_AS3_VM_exec_setglobalslot {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class VM;
class Object;
class Value;

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    enum Kind : unsigned int
    {
        FirstObjectKind = 12,
        LastObjectKind = 15
    };

    Kind GetKind() const { return static_cast<Kind>(Flags & 0x1f); }
    bool IsObject() const
    {
        switch (GetKind())
        {
        case FirstObjectKind:
        case FirstObjectKind + 1:
        case FirstObjectKind + 2:
        case LastObjectKind:
            return true;
        default:
            return false;
        }
    }
    Object* GetObject() const { return value.VObj; }

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        Object* VObj;
        struct { void* _1; void* _2; } VS;
    } value;
};

class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(__int64 index) : Index(index) {}
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }

private:
    __int64 Index;
};

class SlotInfo
{
public:
    CheckResult SetSlotValue(VM& vm, const Value& v, Object* const obj) const;
};

class Slots
{
public:
    struct SlotEntry
    {
        void* Name[2];
        SlotInfo Info;
        unsigned char InfoData[0x28 - sizeof(SlotInfo)];
    };

    class EntryView
    {
    public:
        explicit EntryView(const SlotEntry* entries) : Entries(entries) {}
        const SlotEntry& operator[](unsigned __int64 index) const { return Entries[index]; }

    private:
        const SlotEntry* Entries;
    };

    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const;

    __forceinline const SlotInfo& GetSlotInfoInline(AbsoluteIndex ind) const
    {
        if (ind.IsValid() && static_cast<unsigned __int64>(ind.Get()) >= FirstOwnSlotInd)
        {
            const EntryView& entries = EntryView(VArray);
            return entries[static_cast<unsigned int>(ind.Get()) - FirstOwnSlotInd].Info;
        }
        return Parent->GetSlotInfo(ind);
    }

    unsigned __int64 FirstOwnSlotInd;
    const Slots* Parent;
    SlotEntry* VArray;
};

class Traits
{
public:
    unsigned char unk00[0x28];
    Slots SlotTable;
    unsigned char unk40[0x18];
    unsigned int FirstOwnSlotNum;
    unsigned char unk5c[0x24];
    VM* pVM;

    VM& GetVM() const { return *pVM; }
};

class Object
{
public:
    unsigned char unk00[0x28];
    Traits* pTraits;

    Traits& GetTraits() const { return *pTraits; }
};

struct ScopeStackType
{
    Value* Data;
    unsigned __int64 Size;
};

struct GlobalHolder
{
    void* unk00;
    Value* pGlobal;
};

struct CallFrame
{
    unsigned char unk00[0x18];
    GlobalHolder* pFile;
    unsigned char unk20[0x18];
    ScopeStackType* pSavedScope;
    unsigned char unk40[0x48];

    Object* GetGlobalObject() const
    {
        if (pSavedScope->Size != 0)
            return pSavedScope->Data[0].GetObject();
        const Value& global = *pFile->pGlobal;
        return global.IsObject() ? global.GetObject() : 0;
    }
};

struct CallStackType
{
    unsigned __int64 Size;
    unsigned __int64 MaxPages;
    unsigned __int64 NumPages;
    CallFrame** Pages;

    CallFrame& Back() const
    {
        const unsigned __int64 index = Size - 1;
        return Pages[index >> 6][index & 0x3f];
    }
};

struct CallStackView
{
    unsigned __int64 Size;
    const CallStackType& Stack;

    bool IsEmpty() const { return Size == 0; }
    CallFrame& Back() const { return Stack.Back(); }
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_setglobalslot(unsigned long slot_index);

    Object* GetGlobalObject()
    {
        const CallStackView stack = { CallStack.Size, CallStack };
        if (!stack.IsEmpty())
            return stack.Back().GetGlobalObject();
        return 0;
    }

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
    unsigned char unk48[0xa8];
    CallStackType CallStack;
};

// src: PC_PDB_2019 0x1420ecc10
void VM::exec_setglobalslot(unsigned long slot_index)
{
    Object* global = GetGlobalObject();
    Traits& traits = global->GetTraits();
    const AbsoluteIndex index((__int64)((unsigned __int64)slot_index - 1 + traits.FirstOwnSlotNum));
    VM& vm = traits.GetVM();
    const SlotInfo& info = traits.SlotTable.GetSlotInfoInline(index);
    info.SetSlotValue(vm, OpStack.Top0(), global);
    OpStack.PopBack();
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_setglobalslot

// @f4 0x1420ecd50  Scaleform/gfx/as3/as3_tracer.cpp:1658
namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal0 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Policy;
    void const* Heap;

    void ResizeNoConstruct(void const* heap, unsigned __int64 newSize);
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
};

template <class S>
class ArrayBase {
public:
    S Data;

    unsigned __int64 GetSize() const { return Data.Size; }

    void Resize(unsigned __int64 newSize) {
        unsigned __int64 oldSize = Data.Size;
        Data.ResizeNoConstruct(Data.Heap, newSize);
        if (newSize > oldSize) {
            typename S::ValueType* p = Data.Data + oldSize;
            unsigned __int64 count = newSize - oldSize;
            for (unsigned __int64 i = 0; i < count; ++i) {
                ::new ((void*)&p[i]) typename S::ValueType();
            }
        }
    }

    void PopBack(unsigned __int64 count = 1) {
        Resize(Data.Size - count);
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    unsigned __int64 Bonus;
    struct VU {
        void* pInstance;
        unsigned __int64 v[1];
    } value;

    Value() : Flags(0), Bonus(0) {}

    void Assign(Value const& other);
};

namespace Abc { namespace Code {
enum OpCode { OP_setlocal0 = 212 };
} }

namespace TR { class State; }

class Tracer {
    friend class TR::State;
private:
    void PushNewOpCode(Abc::Code::OpCode op);
};

struct FixedBitSetDH {
    unsigned char* Bits;
    unsigned __int64 WordCount;
};

namespace TR {

class State {
public:
    // src: PC_PDB_2019 0x1420ecd50
    void exec_setlocal0();
private:
    Tracer* pTracer;                                     // +0x00
    unsigned __int64 BCP;                                // +0x08
    unsigned __int64 OpcodeCP;                           // +0x10
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;     // +0x18
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;       // +0x38
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;    // +0x58
    FixedBitSetDH RegistersAlive;                        // +0x78
};

void State::exec_setlocal0()
{
    Value* top = OpStack.Data.Data + OpStack.Data.Size;
    pTracer->PushNewOpCode(Abc::Code::OP_setlocal0);
    Registers.Data.Data[0].Assign(top[-1]);
    RegistersAlive.Bits[0] |= 1;
    OpStack.PopBack();
}

} // namespace TR
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal0

// @f4 0x1420ecdf0  Scaleform/gfx/as3/as3_codeexecute.cpp:1813
extern void Scaleform_GFx_AS3_Value_Pick_AS3_All(void* owner, void* entry);

// src: reasoned name; releases the current entry and rewinds a thirty-two-byte cursor.
void ReleaseAndRewindEntryCursor(void* state)
{
    char** cursor = reinterpret_cast<char**>(static_cast<char*>(state) + 0x40);
    void* owner = *reinterpret_cast<void**>(static_cast<char*>(state) + 0x68);
    Scaleform_GFx_AS3_Value_Pick_AS3_All(owner, *cursor);
    *cursor -= 32;
}

// @f4 0x1420ece20  Scaleform/gfx/as3/as3_tracer.cpp:1676
namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal1 {
// src: PC_PDB_2019 0x1420ece20

namespace Scaleform {
template<class T, int N> class AllocatorDH;
class ArrayDefaultPolicy;

template<class T, class A, class P>
class ArrayDataBase {
public:
    void* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template<class T, int N, class P>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, N>, P> {
public:
    const void* pHeap;
};

template<int N>
class FixedBitSetDH {
public:
    uint8_t* pData;
};

namespace GFx {
namespace AS3 {
namespace Abc {
namespace Code {
enum OpCode { OpCodeDummy };
}
}

class Value {
};

class Tracer {
};

namespace TR {
class State {
public:
    void exec_setlocal1();

    Tracer* pTracer;
    uint64_t BCP;
    uint64_t OpcodeCP;
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    FixedBitSetDH<341> RegistersAlive;
};
}
}
}
}

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(void* tracer, unsigned int op);
void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* obj, const void* value);
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* array, const void* heap, unsigned __int64 newSize);

// src: PC_PDB_2019 0x1420ece20
void Scaleform::GFx::AS3::TR::State::exec_setlocal1()
{
    ArrayDH<Value, 2, ArrayDefaultPolicy>* opStack = &OpStack;
    Scaleform::GFx::AS3::Value* top = (Scaleform::GFx::AS3::Value*)((uint8_t*)opStack->Data + (opStack->Size - 1) * 0x20);
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(pTracer, 0xd5);
    Scaleform_GFx_AS3_Value_Assign_AS3_All((uint8_t*)Registers.Data + 0x20, top);
    *RegistersAlive.pData |= (uint8_t)2;
    unsigned __int64 oldSize = opStack->Size;
    unsigned __int64 newSize = oldSize - 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(opStack, opStack->pHeap, newSize);
    if (newSize > oldSize)
    {
        Scaleform::GFx::AS3::Value* dest = (Scaleform::GFx::AS3::Value*)((uint8_t*)opStack->Data + oldSize * 0x20);
        unsigned __int64 count = newSize - oldSize;
        if (count != 0)
        {
            do
            {
                if (dest != nullptr)
                {
                    *(uint32_t*)dest = 0;
                    *(uint64_t*)((uint64_t*)dest + 1) = 0;
                }
                dest = (Scaleform::GFx::AS3::Value*)((uint64_t*)dest + 4);
                --count;
            } while (count != 0);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal1

// @f4 0x1420ecec0  Scaleform/gfx/as3/as3_codeexecute.cpp:1826
namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal1 {
struct VM;
struct Type1_68;

struct VM
{
	char pad00[0x40];
	unsigned __int64 OpStack_pCurrent;
	char pad48[0x20];
	Type1_68* RegisterFile_pRF;
    void exec_setlocal1();
};

struct Member20_Type1_68
{
	char data[0x8];
};

struct Type1_68
{
	char pad00[0x20];
	Member20_Type1_68 k20;
};

unsigned __int64 Scaleform_GFx_AS3_Value_Pick_AS3_All(void*, unsigned __int64);

void VM::exec_setlocal1()
{
	unsigned __int64 u402 = Scaleform_GFx_AS3_Value_Pick_AS3_All(&RegisterFile_pRF->k20, OpStack_pCurrent);
	unsigned __int64 v0 = u402;
	OpStack_pCurrent = OpStack_pCurrent + 0xffffffffffffffe0;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal1

// @f4 0x1420ecef0  Scaleform/gfx/as3/as3_tracer.cpp:1694
namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal2 {
// Reports the node event that accompanies moving an entry out of the list.
// src: reasoned name
extern "C" void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(void* node, int32_t id);

// Assigns one tagged value over another.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* dest, const void* source);

// Sets a value array's element count, growing or shrinking its block as needed.
// src: reasoned name
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* array, void* extra, uint64_t count);

// A tagged value: an empty value is a zero type and a null reference.
// src: reasoned name
typedef struct
{
    int32_t type;    // 0x00
    int32_t pad04;   // 0x04
    void* ref;       // 0x08
    void* data10;    // 0x10
    void* data18;    // 0x18
} Value;

// The engine's dynamic array of values.  src: reasoned name
typedef struct
{
    Value* items;       // 0x00
    uint64_t size;      // 0x08
    uint64_t capacity;  // 0x10
    void* extra;        // 0x18

    // Changes the element count; elements the new count exposes start empty.
    void SetSize(uint64_t count)
    {
        uint64_t prev = size;
        Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(this, extra, count);
        if (count > prev)
        {
            Value* p = items + prev;
            for (uint64_t n = count - prev; n != 0; --n, ++p)
            {
                if (p)
                {
                    p->type = 0;
                    p->ref = 0;
                }
            }
        }
    }
} ValueArray;

// The object holding the list being drained.  src: reasoned name
typedef struct
{
    void* node;          // 0x00
    char pad08[0x10];    // 0x08
    char* out;           // 0x18
    char pad20[0x18];    // 0x20
    ValueArray values;   // 0x38
    char pad58[0x20];    // 0x58
    uint8_t* flags;      // 0x78
} Owner;

// Copies the last value of the list into the output slot, flags the object and
// drops that value from the list.  src: reasoned name
void MoveLastToOutput(Owner* self)
{
    ValueArray& a = self->values;
    Value* last = &a.items[a.size - 1];
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(self->node, 0xd6);
    Scaleform_GFx_AS3_Value_Assign_AS3_All(self->out + 0x40, last);
    *self->flags |= 4;
    uint64_t old = a.size;
    a.SetSize(old - 1);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal2

// @f4 0x1420ecf90  Scaleform/gfx/as3/as3_codeexecute.cpp:1839
namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal2 {
struct VM;
struct Type1_68;

struct VM
{
	char pad00[0x40];
	unsigned __int64 OpStack_pCurrent;
	char pad48[0x20];
	Type1_68* RegisterFile_pRF;
    void exec_setlocal2();
};

struct Member40_Type1_68
{
	char data[0x8];
};

struct Type1_68
{
	char pad00[0x40];
	Member40_Type1_68 k40;
};

unsigned __int64 Scaleform_GFx_AS3_Value_Pick_AS3_All(void*, unsigned __int64);

void VM::exec_setlocal2()
{
	unsigned __int64 u402 = Scaleform_GFx_AS3_Value_Pick_AS3_All(&RegisterFile_pRF->k40, OpStack_pCurrent);
	unsigned __int64 v0 = u402;
	OpStack_pCurrent = OpStack_pCurrent + 0xffffffffffffffe0;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal2

// @f4 0x1420ecfc0  Scaleform/gfx/as3/as3_tracer.cpp:1712
namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal3 {
// src: reasoned name unknown; kept as the placeholder.

struct Value {
    int unk00;
    void* unk08;
    uint8_t unk10[0x20 - 0x10];
    Value() : unk00(0), unk08(0) {}
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(void* owner, int code);
void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* list, Value* entry);

struct EntryArray;
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(EntryArray* array, void* allocator, size_t count);

struct EntryArray {
    Value* data;
    size_t size;
    size_t capacity;
    void* allocator;

    void resize(size_t count) {
        size_t oldSize = size;
        Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(this, allocator, count);
        if (count > oldSize) {
            Value* p = data + oldSize;
            for (size_t n = count - oldSize; n != 0; --n, ++p)
                new (p) Value();
        }
    }
};

struct State {
    void* unk00;
    uint8_t unk08[0x18 - 0x08];
    uint8_t* unk18;
    uint8_t unk20[0x38 - 0x20];
    EntryArray entries;
    uint8_t unk58[0x78 - 0x58];
    uint8_t* unk78;

    void Scaleform_GFx_AS3_TR_State_exec_setlocal3();
};

void State::Scaleform_GFx_AS3_TR_State_exec_setlocal3() {
    EntryArray& list = entries;
    Value* last = list.data + list.size;
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(unk00, 0xd7);
    Scaleform_GFx_AS3_Value_Assign_AS3_All(unk18 + 0x60, last - 1);
    *unk78 |= 8;
    list.resize(list.size - 1);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal3

// @f4 0x1420ed060  Scaleform/gfx/as3/as3_codeexecute.cpp:1852
namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal3 {
struct VM;
struct Type1_68;

struct VM
{
	char pad00[0x40];
	unsigned __int64 u40;
	char pad48[0x20];
	Type1_68* p68;
    void exec_setlocal3();
};

struct Member60_Type1_68
{
	char data[0x8];
};

struct Type1_68
{
	char pad00[0x60];
	Member60_Type1_68 k60;
};

unsigned __int64 Scaleform_GFx_AS3_Value_Pick_AS3_All(void*, unsigned __int64);

void VM::exec_setlocal3()
{
	unsigned __int64 u402 = Scaleform_GFx_AS3_Value_Pick_AS3_All(&p68->k60, u40);
	unsigned __int64 v0 = u402;
	u40 = u40 + 0xffffffffffffffe0;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal3

// @f4 0x1420ed090  Scaleform/gfx/as3/as3_tracer.cpp:1578
namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal {
// src: PC_PDB_2019 0x1420ed090 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, template arguments, enumerators)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
    {
    };

    template <int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heap, unsigned __int64 target);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        // grow or shrink; new slots are default-built in place
        void Resize(unsigned __int64 wanted)
        {
            unsigned __int64 before = this->Size;
            this->ResizeNoConstruct(pHeap, wanted);
            if (wanted > before)
            {
                T* slot = this->Data + before;
                for (unsigned __int64 n = wanted - before; n != 0; --n, ++slot)
                {
                    new (slot) T();
                }
            }
        }

        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, PopBack, Back, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        void PopBack(unsigned __int64 howMany = 1) { Data.Resize(Data.Size - howMany); }
        T& Back() { return Data.Data[Data.Size - 1]; }
        T& operator[](unsigned __int64 i) { return Data.Data[i]; }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (class, member pData, Set)
    template <class Allocation>
    class FixedBitSetBase
    {
    public:
        // set one bit: the byte holding it gets its bit or-ed in
        void Set(unsigned bitIndex)
        {
            pData[bitIndex >> 3] |= static_cast<unsigned char>(1 << (bitIndex & 7));
        }

        unsigned char* pData;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (enum type, enumerator)
                class Code
                {
                public:
                    enum OpCode
                    {
                        op_setlocal = 0x63
                    };
                };
            }

            class WeakProxy;

            // src: PDB 1.10.155 (members, Assign, assignment)
            class Value
            {
            public:
                // src: PDB 1.10.155 (one member)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                Value() : Flags(0) {}

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

                unsigned long Flags;
                Extra Bonus;
                unsigned char unknown010[0x10];
            };

            namespace TR
            {
                class State;
            }

            // src: PDB 1.10.155 (class, member Index, the constructor, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (members up to CF, PushNewOpCode)
            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode code, unsigned __int64 offset);

                unsigned char unknown000[0x28];
            };

            namespace TR
            {
                // src: PDB 1.10.155 (members up to RegistersAlive, exec_setlocal)
                class State
                {
                public:
                    void exec_setlocal(unsigned long rnum);

                    Tracer& GetTracer() const { return *pTracer; }
                    void PopOp(unsigned __int64 howMany = 1) { OpStack.PopBack(howMany); }
                    Value& BackOpValue() { return OpStack.Back(); }

                    void SetRegister(AbsoluteIndex index, const Value& v)
                    {
                        Registers[index.Get()] = v;
                        RegistersAlive.Set(index.Get());
                    }

                    Tracer* pTracer;
                    unsigned __int64 BCP;
                    unsigned __int64 OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                    unsigned char unknown058[0x20];
                    FixedBitSetBase<AllocatorLH<341> > RegistersAlive;
                    unsigned char unknown080[0x8];
                };

                // src: PC_PDB_2019 0x1420ed090 (function name)
                // written after the Scaleform GFx 4.3 source
                void State::exec_setlocal(unsigned long rnum)
                {
                    // the top of the stack goes into the register, which is then marked as holding a value
                    GetTracer().PushNewOpCode(Abc::Code::op_setlocal, rnum);

                    Value& value = BackOpValue();

                    SetRegister(AbsoluteIndex(rnum), value);

                    PopOp();
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_setlocal

// @f4 0x1420ed160  Scaleform/gfx/as3/as3_codeexecute.cpp:1800
namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal {
uint64_t Scaleform_GFx_AS3_Value_Pick_AS3_All(uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_VM_exec_setlocal(uint64_t self, uint64_t v)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x40);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x68);
    const uint64_t callResult1 = Scaleform_GFx_AS3_Value_Pick_AS3_All(((static_cast<uint64_t>(static_cast<uint32_t>(v)) << 5) + value2), value1);
    *reinterpret_cast<uint64_t*>(self + 0x40) = (*reinterpret_cast<const uint64_t*>(self + 0x40) + 0xffffffffffffffe0ULL);
    return callResult1;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_setlocal

// @f4 0x1420ed7c0  Scaleform/gfx/as3/as3_tracer.cpp:581
namespace ns_Scaleform_GFx_AS3_TR_State_exec_sf32 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_sf32(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_sf32

// @f4 0x1420ed820  Scaleform/gfx/as3/as3_tracer.cpp:589
namespace ns_Scaleform_GFx_AS3_TR_State_exec_sf64 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_sf64(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_sf64

// @f4 0x1420ed880  Scaleform/gfx/as3/as3_tracer.cpp:565
namespace ns_Scaleform_GFx_AS3_TR_State_exec_si16 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_si16(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_si16

// @f4 0x1420ed8e0  Scaleform/gfx/as3/as3_tracer.cpp:573
namespace ns_Scaleform_GFx_AS3_TR_State_exec_si32 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_si32(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_si32

// @f4 0x1420ed940  Scaleform/gfx/as3/as3_tracer.cpp:557
namespace ns_Scaleform_GFx_AS3_TR_State_exec_si8 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_si8(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_si8

// @f4 0x1420ed9a0  Scaleform/gfx/as3/as3_codeexecute.cpp:1485
namespace ns_Scaleform_GFx_AS3_VM_exec_strictequals {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct WeakProxy {
    uint32_t RefCount;
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    WeakProxy* Bonus;
    uint64_t V1;
    uint64_t V2;

    void SetBool(bool v);

private:
    friend class VM;
    void ReleaseInternal();
};

bool StrictEqual(const Value& l, const Value& r);

struct ValueStack {
    Value* pCurrent;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;

    void PopBack() {
        pCurrent -= 1;
    }
};

struct OpStackFrame {
    Value v;
    Value* pTop;
    ~OpStackFrame() {}
};

class VM {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ValueStack OpStack;

    void exec_strictequals();
};

// src: PC_PDB_2019 0x1420ed9a0
void VM::exec_strictequals() {
    Value* top = OpStack.pCurrent;
    WeakProxy* object = top->Bonus;
    uint32_t type = top->Flags;

    {
        OpStackFrame stack;
        uint64_t v1 = top->V1;
        stack.v.Flags = type;
        stack.v.V1 = v1;
        stack.v.V2 = top->V2;
        stack.v.Bonus = object;
        OpStack.PopBack();
        Value* frame = OpStack.pCurrent;
        stack.pTop = frame;

        frame->SetBool(StrictEqual(*frame, stack.v));

        if ((int32_t)(type & 0x1f) > 9) {
            if ((uint8_t)(type >> 9) & 1) {
                if (--object->RefCount != 0)
                    return;
            } else {
                stack.v.ReleaseInternal();
                return;
            }
        } else {
            return;
        }
    }

    Scaleform_Memory_pGlobalHeap->Free(object);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_strictequals

// @f4 0x1420eda50  Scaleform/gfx/as3/as3_tracer.cpp:1250
namespace ns_Scaleform_GFx_AS3_TR_State_exec_subtract {
struct LocalE { char pad[0xc8]; void* value; };
struct LocalD { char pad[0x1f8]; LocalE* e; };
struct LocalC { char pad[0x28]; LocalD* d; };
struct LocalB { char pad[0x28]; LocalC* c; };
struct Tracer { char pad[0x20]; LocalB* b; };
    struct State { Tracer* a;
    void exec_subtract();
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(State* ctx, int id, void* value, int n);

void State::exec_subtract()
{
    int n = 0x7d;
    Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(this, n + 0x24, a->b->c->d->e->value, n);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_subtract
