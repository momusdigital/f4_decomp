// Functions of Scaleform/render/Render_StateBag in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1421cb720  Scaleform/render/Render_StateBag.cpp:44
extern uint8_t Scaleform_Render_StateData_Interface_vftable[];
extern uint8_t StateType_Interfaces[];

uint64_t * Scaleform_Render_StateData_Interface_ctor(uint64_t *self,int type)
{
  *(int *)(self + 1) = type;
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_StateData_Interface_vftable);
  *(uint64_t **)(StateType_Interfaces + (int64_t)type * 8) = self;
  return self;
}

// @f4 0x1421cb740  Scaleform/render/Render_StateBag.cpp:27
void Scaleform_Render_StateData_InitDefaultStates_ForceLink(void*);

void* Scaleform_Render_Render_States_ForceLinkClass_ctor(void* apArg1)
{
    Scaleform_Render_StateData_InitDefaultStates_ForceLink(apArg1);
    return apArg1;
}

// @f4 0x1421cb760  Scaleform/render/Render_StateBag.cpp:313
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_Render_StateBag_allocData(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t * Scaleform_Render_StateBag_ctor(uint64_t *self,uint64_t *src)
{
  uint64_t value1;

  *self = 0;
  self[1] = 0;
  value1 = *src;
  if (value1 != 0) {
    if ((value1 & 1) != 0) {
      ((Callback3V)(*(uint64_t *)(*(int64_t *)(value1 & 0xfffffffffffffffe) + 8)))((uint64_t)((int64_t *)(value1 & 0xfffffffffffffffe)), (uint64_t)(src[1]), (uint64_t)(1));
      *self = *src;
      self[1] = src[1];
      return self;
    }
    value1 = Scaleform_Render_StateBag_allocData((uint64_t)(self), (uint64_t)(src[1] + 4), (uint64_t)(value1 >> 1), (uint64_t)(0));
    self[1] = value1;
    *self = *src;
  }
  return self;
}

// @f4 0x1421cb800
namespace ns_Scaleform_Render_StateData_Interface_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_StateData_Interface_vftable;

struct Interface {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
Interface *Scaleform_Render_StateData_Interface_scalar_deleting_dtor(Interface *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_StateData_Interface_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_StateData_Interface_scalar_deleting_dtor

// @f4 0x1421cb850  Scaleform/render/Render_StateBag.cpp:243
namespace ns_Scaleform_Render_StateBag_GetAt {
namespace Scaleform { namespace Render {
class State {};
class StateBag {
public:
    const State& GetAt(unsigned long long index) const;
    void* m_storage;
    State* m_states;
};
} }

const Scaleform::Render::State& Scaleform::Render::StateBag::GetAt(unsigned long long index) const {
    if (*(const unsigned char*)this & 1) return *(const State*)this;
    return *(State*)(m_states + 4 + (index << 4));
}
}   // namespace ns_Scaleform_Render_StateBag_GetAt

// @f4 0x1421cb870  Scaleform/render/Render_StateBag.h:193
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_State_GetData();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_State_GetData()
{
    return form;
}

// @f4 0x1421cb880  Scaleform/render/Render_StateBag.cpp:113
namespace ns_Scaleform_Render_StateBag_GetState {
namespace Scaleform {
namespace Render {

enum StateType : int {};

class StateData {
public:
    uint64_t value0;
    uint64_t value1;
};

class State : public StateData {};

class StateBag : public StateData {
public:
    // src: PC_PDB_2019 0x1421cb880
    State const* GetState(StateType type) const;
};

}
}

extern uint64_t StateType_Interfaces[];

// src: PC_PDB_2019 0x1421cb880
Scaleform::Render::State const* Scaleform::Render::StateBag::GetState(Scaleform::Render::StateType type) const
{
    uint64_t tag = value0;
    if (!tag)
        return nullptr;

    uint64_t iface = StateType_Interfaces[(int64_t)type];
    uint64_t index = 0;
    if (tag & 1) {
        if ((tag & ~1ULL) == iface)
            index = (uint64_t)this;
        return (State const*)index;
    }

    State const* states = (State const*)(value1 + 4);
    uint64_t count = tag >> 1;
    if (count) {
        do {
            if (states[index].value0 == iface)
                return states + index;
            ++index;
        } while (index < count);
    }
    return nullptr;
}
}   // namespace ns_Scaleform_Render_StateBag_GetState

// @f4 0x1421cb8e0  Scaleform/render/Render_StateBag.cpp:66
struct Obj
{
    char pad[4];
    char f;
    void* Scaleform_Render_StateData_ArrayData_GetStates();
};

void* Obj::Scaleform_Render_StateData_ArrayData_GetStates()
{
    return &f;
}

// @f4 0x1421cb8f0  Scaleform/render/Render_StateBag.cpp:55
namespace ns_Scaleform_Render_StateData_ArrayData_Release {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Interface
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010(uint64_t value, uint32_t flag) = 0;
};

struct Entry
{
    Interface* object;
    uint64_t value;
};

struct StateData
{
    long refCount;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(StateData* data) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_StateData_ArrayData_Release(StateData* object, uint64_t count)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
    {
        Entry* entry = (Entry*)(&object->refCount + 1);
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                Interface* heapObject = entry->object;
                heapObject->unknown010(entry->value, 1);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
}
}   // namespace ns_Scaleform_Render_StateData_ArrayData_Release

// @f4 0x1421cb960  Scaleform/render/Render_StateBag.cpp:259
namespace ns_Scaleform_Render_StateBag_ReleaseNodes {
// src: PC_PDB_2019 0x1421cb960
// void Scaleform::Render::StateBag::ReleaseNodes() const (Scaleform/Render/Render_StateBag.cpp): drops the node
// references of every state in the bag (a tagged single state, or an array of states).

namespace Scaleform
{
    typedef size_t UPInt;

namespace Render
{
    // src: Scaleform (Render_States.h, reduced)
    class StateData
    {
    public:
        enum RefChangeType
        {
            Ref_All,
            Ref_Count,
            Ref_Node
        };

        class Interface
        {
        public:
            virtual ~Interface();
            virtual void AddRef(void* data, RefChangeType refType) = 0;
            virtual void Release(void* data, RefChangeType refType) = 0;
        };

        // src: Scaleform (one state: its interface and data)
        struct State
        {
            Interface* pInterface;
            void* pData;
        };

    protected:
        UPInt Value;    // 00: Interface* | 1 for a single state, otherwise the state count << 1
        void* pData;    // 08: the single state's data, or the bag's ArrayData
    };

#pragma pack(push, 4)
    // src: Scaleform (StateBag array block: a reference count followed by the states)
    struct StateBagArrayData
    {
        int RefCount;
        StateData::State States[1];
    };
#pragma pack(pop)

    // src: PC_PDB_2019
    class StateBag : public StateData
    {
    public:
        void ReleaseNodes() const;

    private:
        bool isSingleState() const { return (Value & 1) != 0; }
        Interface* getSingleInterface() const { return (Interface*)(Value & ~(UPInt)1); }
        UPInt getArraySize() const { return Value >> 1; }
        StateBagArrayData* getArrayData() const { return (StateBagArrayData*)pData; }
    };

    void StateBag::ReleaseNodes() const
    {
        if (!Value)
            return;
        if (isSingleState()) {
            getSingleInterface()->Release(pData, Ref_Node);
            return;
        }
        StateBagArrayData* pArray = getArrayData();
        UPInt count = getArraySize();
        for (const State* p = pArray->States; count; count--, p++)
            p->pInterface->Release(p->pData, Ref_Node);
    }
}
}
}   // namespace ns_Scaleform_Render_StateBag_ReleaseNodes

// @f4 0x1421cb9e0  Scaleform/render/Render_StateBag.cpp:188
namespace ns_Scaleform_Render_StateBag_RemoveState {
// src: PC_PDB_2019 0x1421cb9e0 (function name; parameter names type)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;

    namespace Render
    {
        // src: PDB 1.10.155 (enum StateType)
        enum StateType
        {
            State_None = 0,
            State_BlendMode = 1,
            State_Scale9 = 2,
            State_Filter = 3,
            State_MaskNode = 4,
            State_ViewMatrix3D = 5,
            State_ProjectionMatrix3D = 6,
            State_UserData = 7,
            State_OrigScale9Parent = 8,
            State_Internal_MaskOwner = 9,
            State_OrigNodeBounds = 10,
            State_Type_Count = 11
        };

        class State;

        // src: PDB 1.10.155 (class StateData: the interface and the data of one state, or the size and the array of a bag)
        class StateData
        {
            friend class State;
            friend class StateBag;

        public:
            // src: PDB 1.10.155 (class StateData::Interface: AddRef and Release are virtual slots 1 and 2)
            class Interface
            {
                StateType Type;
            public:
                virtual ~Interface();

                static Interface* FromStateType(StateType type);

                enum RefBehaviour
                {
                    Ref_All,
                    Ref_NoTreeNode,
                    Ref_ReleaseTreeNodeOnly
                };
                virtual void AddRef(void*, RefBehaviour) = 0;
                virtual void Release(void*, RefBehaviour) = 0;
            };

        protected:
            // src: PDB 1.10.155 (struct StateData::ArrayData: the states follow the count)
            struct ArrayData
            {
                volatile int RefCount;

                void AddRef();
                void Release(UPInt count);
                State* GetStates();
            };

            union
            {
                Interface* pInterface;
                UPInt ArraySize;
            };
            union
            {
                void* pData;
                UPInt DataValue;
                ArrayData* pArray;
            };

            Interface* getInterface() const { return (Interface*)(ArraySize & ~(UPInt)1); }
            Interface* getInterface_Unsafe() const { return pInterface; }

            void initSingleItem(Interface* i, void* data) { ArraySize = ((UPInt)i) | 1; pData = data; }
            void initArrayItem(Interface* i, void* data) { pInterface = i; pData = data; }
            void initArray(ArrayData* arr, UPInt size) { ArraySize = size << 1; pArray = arr; }

            bool isEmpty() const { return ArraySize == 0; }
            bool isSingleItem() const { return (ArraySize & 1) != 0; }
            UPInt getArraySize() const { return ArraySize >> 1; }
        };

        // src: PDB 1.10.155 (class State: an interface and its data)
        class State : public StateData
        {
        public:
            void* GetData() const { return pData; }
        };

        // src: PDB 1.10.155 (class StateBag: the states attached to a tree node)
        class StateBag : private StateData
        {
        public:
            bool RemoveState(StateType type);

        protected:
            ArrayData* allocData(State* pnodes, UPInt count, UPInt extra = 0);
            ArrayData* allocData2(State* source1, UPInt count1, State* source2, UPInt count2);
            static void copyArrayAddRef(State* d, State* s, UPInt count);
        };

        // The library's table of the registered state interfaces has no name in the shared map.
        extern StateData::Interface* StateType_Interfaces[State_Type_Count];

        // src: PDB 1.10.155 (function name)
        // @f4-second-body 0x1421cb840
        StateData::Interface* StateData::Interface::FromStateType(StateType type)
        {
            return StateType_Interfaces[type];
        }

        // src: PDB 1.10.155 (function name)
        // @f4-second-body 0x1421cb8e0
        inline State* StateData::ArrayData::GetStates()
        {
            return (State*)(this + 1);
        }

        // src: PDB 1.10.155 (function name, parameter names)
        // @f4-second-body 0x1421cbff0
        void StateBag::copyArrayAddRef(State* d, State* s, UPInt count)
        {
            for (; count; count--, s++, d++)
            {
                Interface* owner = s->getInterface_Unsafe();
                d->initArrayItem(owner, s->pData);
                owner->AddRef(s->pData, Interface::Ref_NoTreeNode);
            }
        }

        // src: PDB 1.10.155 (function name, parameter names)
        // @f4-second-body 0x1421cbdf0
        StateBag::ArrayData* StateBag::allocData2(State* source1, UPInt count1, State* source2, UPInt count2)
        {
            ArrayData* block = allocData(source1, count1, count2);
            if (!block)
                return 0;
            copyArrayAddRef(block->GetStates() + count1, source2, count2);
            return block;
        }

        // src: PC_PDB_2019 0x1421cb9e0
        bool StateBag::RemoveState(StateType type)
        {
            if (isEmpty())
                return false;

            Interface* iface = Interface::FromStateType(type);

            if (isSingleItem())
            {
                if (getInterface() == iface)
                {
                    iface->Release(pData, Interface::Ref_All);
                    pInterface = 0;
                    pData = 0;
                    return true;
                }
                return false;
            }

            UPInt total = getArraySize();
            State* items = pArray->GetStates();
            UPInt index;

            for (index = 0; index < total; index++)
                if (items[index].pInterface == iface)
                    break;
            if (index == total)
                return false;

            ArrayData* oldArray = pArray;
            State* removed = oldArray->GetStates() + index;

            if (total == 2)
            {
                State* survivor = oldArray->GetStates() + (index ^ 1);
                initSingleItem(survivor->getInterface_Unsafe(), survivor->GetData());
                survivor->getInterface_Unsafe()->AddRef(survivor->GetData(), Interface::Ref_NoTreeNode);
            }
            else
            {
                ArrayData* rebuilt = allocData2(oldArray->GetStates(), index,
                                                 oldArray->GetStates() + index + 1, total - index - 1);
                if (!rebuilt)
                    return false;
                initArray(rebuilt, total - 1);
            }

            removed->getInterface_Unsafe()->Release(removed->GetData(), Interface::Ref_ReleaseTreeNodeOnly);
            oldArray->Release(total);
            return true;
        }
    }
}
}   // namespace ns_Scaleform_Render_StateBag_RemoveState

// @f4 0x1421cbb90  Scaleform/render/Render_StateBag.cpp:133
namespace ns_Scaleform_Render_StateBag_SetStateVoid {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StateBag.cpp, StateBag::SetStateVoid
// src: PC_PDB_2019 0x1421cbb90

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* Size(); virtual void* GetMemoryStats(); virtual void* ContainsBlockImpl();
    virtual void* AllocateAlignImpl(); virtual void* DeallocateAlignImpl(); virtual void* TryAllocateImpl(); virtual void* GetName();
    virtual void* Allocate(); virtual void* Deallocate(); virtual void* PointerInHeap(); virtual void* TotalSize();
    virtual void* GetHeapStats(); virtual void* ShouldTrySmallBlockPools();
    virtual void* AllocAutoHeap(void* owner, size_t size, void* info);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render {

typedef size_t UPInt;

class State;

class StateData
{
public:
    class Interface
    {
        int Type;
    public:
        virtual ~Interface() {}
        enum RefBehaviour
        {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly
        };
        virtual void AddRef(void*, RefBehaviour) = 0;
        virtual void Release(void*, RefBehaviour) = 0;
    };

protected:
    struct ArrayData
    {
        int RefCount;

        void  Scaleform_Render_StateData_ArrayData_Release(UPInt count);
        inline void Release(UPInt count) { Scaleform_Render_StateData_ArrayData_Release(count); }
        inline State* GetStates();
    };

    union {
        Interface* pInterface;
        UPInt      ArraySize;
    };
    union {
        void*      pData;
        UPInt      DataValue;
        ArrayData* pArray;
    };

    Interface* getInterface() const { return (Interface*)(ArraySize & ~(UPInt)1); }

    void initSingleItem(Interface* i, void* data) { ArraySize = ((UPInt)i) | 1; pData = data; }
    void initArrayItem(Interface* i, void* data) { pInterface = i; pData = data; }
    void initArray(ArrayData* arr, UPInt size) { ArraySize = size << 1; pArray = arr; }

    bool  isEmpty() const { return ArraySize == 0; }
    bool  isSingleItem() const { return (ArraySize & 1) != 0; }
    UPInt getArraySize() const { return ArraySize >> 1; }
};

class State : public StateData
{
public:
    friend class StateBag;
};

inline State* StateData::ArrayData::GetStates()
{
    return (State*)(this + 1);
}

class StateBag : private StateData
{
public:
    void SetStateVoid(Interface* pi, void* data);

protected:
    ArrayData* allocData(State* source, UPInt count, UPInt extra = 0);
    static void copyArrayAddRef(State* d, State* s, UPInt count);
};

StateBag::ArrayData* StateBag::allocData(State* source, UPInt count, UPInt extra)
{
    UPInt size = sizeof(ArrayData) + sizeof(State) * (count + extra);
    ArrayData* data = (ArrayData*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, size, 0);
    if (!data) return 0;

    data->RefCount = 1;
    copyArrayAddRef(data->GetStates(), source, count);
    return data;
}

void StateBag::copyArrayAddRef(State* d, State* s, UPInt count)
{
    for (; count; count--, s++, d++)
    {
        Interface* pi = s->pInterface;
        d->initArrayItem(pi, s->pData);
        pi->AddRef(s->pData, Interface::Ref_NoTreeNode);
    }
}

void StateBag::SetStateVoid(Interface* pi, void* data)
{
    if (isEmpty())
    {
        initSingleItem(pi, data);
        pi->AddRef(data, Interface::Ref_All);
        return;
    }

    if (isSingleItem())
    {
        if (getInterface() == pi)
        {
            pi->AddRef(data, Interface::Ref_All);
            pi->Release(pData, Interface::Ref_All);
            pData = data;
            return;
        }

        ArrayData* arr = allocData(0, 0, 2);
        if (!arr) return;
        arr->GetStates()[0].initArrayItem(getInterface(), pData);
        arr->GetStates()[1].initArrayItem(pi, data);
        pi->AddRef(data, Interface::Ref_All);
        initArray(arr, 2);
        return;
    }

    UPInt  count = getArraySize();
    State* states = pArray->GetStates();

    for (UPInt i = 0; i < count; i++)
    {
        if (states[i].pInterface == pi)
        {
            pi->AddRef(data, Interface::Ref_All);
            pi->Release(states[i].pData, Interface::Ref_All);
            states[i].pData = data;
            return;
        }
    }

    ArrayData* arr = allocData(states, count, 1);
    if (!arr) return;

    arr->GetStates()[count].initArrayItem(pi, data);
    pi->AddRef(data, Interface::Ref_All);
    pArray->Release(count);
    initArray(arr, count + 1);
}

}}
}   // namespace ns_Scaleform_Render_StateBag_SetStateVoid

// @f4 0x1421cbdf0  Scaleform/render/Render_StateBag.cpp:295
namespace ns_Scaleform_Render_StateBag_allocData2 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StateBag.cpp, StateBag::allocData2 (copyArrayAddRef inlined)
// src: PC_PDB_2019 0x1421cbdf0
namespace Scaleform { namespace Render {

typedef size_t UPInt;

class State;

class StateData
{
    friend class State;
    friend class StateBag;
public:
    class Interface
    {
    public:
        virtual ~Interface() {}
        enum RefBehaviour
        {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly
        };
        virtual void     AddRef(void*, RefBehaviour) = 0;
        virtual void     Release(void*, RefBehaviour) = 0;
    };
protected:
    struct ArrayData
    {
        int RefCount;

        inline State* GetStates();
    };

    union {
        Interface* pInterface;
        UPInt      ArraySize;
    };
    union {
        void*      pData;
        UPInt      DataValue;
        ArrayData* pArray;
    };

    Interface* getInterface_Unsafe() const { return pInterface; }
    void       initArrayItem(Interface* i, void* data) { pInterface = i; pData = data; }
};

class State : public StateData
{
};

inline State* StateData::ArrayData::GetStates()
{
    return (State*)(this + 1);
}

class StateBag : private StateData
{
public:
protected:
    ArrayData*  allocData(State* pnodes, UPInt count, UPInt extra = 0);
    ArrayData*  allocData2(State* source1, UPInt count1, State* source2, UPInt count2);
    static void copyArrayAddRef(State* d, State* s, UPInt count);
};

inline void StateBag::copyArrayAddRef(State* d, State* s, UPInt count)
{
    for (; count; count--, s++, d++)
    {
        Interface *pi = s->getInterface_Unsafe();
        d->initArrayItem(pi, s->pData);
        pi->AddRef(s->pData, Interface::Ref_NoTreeNode);
    }
}

StateBag::ArrayData* StateBag::allocData2(State* source1, UPInt count1,
                                          State* source2, UPInt count2)
{
    ArrayData*  data = allocData(source1, count1, count2);
    if (!data) return 0;
    copyArrayAddRef(data->GetStates() + count1, source2, count2);
    return data;
}

}}
}   // namespace ns_Scaleform_Render_StateBag_allocData2

// @f4 0x1421cbe90  Scaleform/render/Render_StateBag.cpp:282
namespace ns_Scaleform_Render_StateBag_allocData {
// src: PC_PDB_2019 0x1421cbe90
//
// StateBag::allocData reserves a reference-counted block for a state array, takes one reference
// on every source state it copies into it and hands the block back to the caller.

namespace Scaleform
{
namespace Render
{

class State;

// Lifetime interface of one state type: the state data itself carries no virtual table, so its
// references are counted through the interface the state stores beside it.
class StateInterface
{
public:
    virtual void Unused00();
    virtual void AddRef(void* data, int behaviour);
    virtual void Release(void* data, int behaviour);
};

class StateData
{
public:
    // Block that holds the reference count followed by the state items.
    struct ArrayData
    {
        volatile int RefCount;  // 0x00

        State* GetStates()
        {
            return (State*)(this + 1);
        }
    };

    union
    {
        StateInterface* pInterface;  // 0x00
        unsigned __int64 ArraySize;
    };
    union
    {
        void* pData;  // 0x08
        unsigned __int64 DataValue;
        ArrayData* pArray;
    };

    StateInterface* getInterface_Unsafe() const
    {
        return pInterface;
    }

    void initArrayItem(StateInterface* i, void* data)
    {
        pInterface = i;
        pData = data;
    }
};

class State : public StateData
{
};

class StateBag : private StateData
{
protected:
    ArrayData* allocData(State* source, unsigned __int64 count, unsigned __int64 extra = 0);

    static void copyArrayAddRef(State* d, State* s, unsigned __int64 count)
    {
        for (; count; count--, s++, d++)
        {
            StateInterface* pi = s->getInterface_Unsafe();
            d->initArrayItem(pi, s->pData);
            pi->AddRef(s->pData, 1);
        }
    }
};

// The global memory router; only the allocation slot this function reaches is described.
class MemoryRouter
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void* Alloc(const void* owner, unsigned __int64 size, const int* alignment);
};

extern "C" MemoryRouter* Scaleform_Memory_pGlobalHeap;

StateData::ArrayData* StateBag::allocData(State* source, unsigned __int64 count, unsigned __int64 extra)
{
    unsigned __int64 size = sizeof(ArrayData) + sizeof(State) * (count + extra);
    ArrayData* data = (ArrayData*)Scaleform_Memory_pGlobalHeap->Alloc(this, size, 0);
    if (!data)
        return 0;

    // Must be AddRefed!
    data->RefCount = 1;

    copyArrayAddRef(data->GetStates(), source, count);
    return data;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_StateBag_allocData

// @f4 0x1421cbf50  Scaleform/render/Render_StateBag.cpp:98
namespace ns_Scaleform_Render_StateData_assignBag {
// src: PC_PDB_2019 0x1421cbf50

namespace Scaleform {
namespace Render {

struct StateData {
    struct Interface {
        virtual ~Interface() {}
        virtual void AddRef(void* data, int refType) = 0;
        virtual void Release(void* data, int refType) = 0;
    };

    struct ArrayData {
        volatile long refCount;

        void Release(size_t count);
    };

protected:
    void assignBag(const StateData& src);

    void addRefBag() const {
        if (typeAndInterface) {
            if (typeAndInterface & 1) {
                reinterpret_cast<Interface*>(typeAndInterface & ~uintptr_t(1))->AddRef(data, 1);
            } else {
                _InterlockedExchangeAdd(&arrayData->refCount, 1);
            }
        }
    }

    void releaseBag() {
        if (typeAndInterface) {
            if (typeAndInterface & 1) {
                reinterpret_cast<Interface*>(typeAndInterface & ~uintptr_t(1))->Release(data, 1);
            } else {
                arrayData->Release(typeAndInterface >> 1);
            }
            typeAndInterface = 0;
            data = 0;
        }
    }

    uintptr_t typeAndInterface;
    union {
        void* data;
        ArrayData* arrayData;
    };
};

void StateData::assignBag(const StateData& src) {
    src.addRefBag();
    releaseBag();
    typeAndInterface = src.typeAndInterface;
    data = src.data;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_StateData_assignBag

// @f4 0x1421cbff0  Scaleform/render/Render_StateBag.cpp:303
struct PairObject
{
    virtual void unk00();
    virtual void unk08(void* other, int flags) = 0;
};

struct SrcPair
{
    PairObject* first;
    void* second;
};

struct DestPair
{
    PairObject* first;
    void* second;
};

void Scaleform_Render_StateBag_copyArrayAddRef(DestPair* dest, SrcPair* src, uint64_t count)
{
    for (; count; --count)
    {
        PairObject* first = src->first;
        void* second = src->second;
        dest->first = first;
        dest->second = second;
        first->unk08(src->second, 1);
        ++src;
        ++dest;
    }
}

// @f4 0x1421cc050  Scaleform/render/Render_StateBag.cpp:83
namespace ns_Scaleform_Render_StateData_destroyBag_NotEmpty {
namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class StateData {
public:
    class Interface {
    public:
        virtual ~Interface();
        virtual void AddRef(void* data, int refType);
        virtual void Release(void* data, int refType);
    };

    struct ArrayData {
        void Release(UPInt size);
    };

    enum {
        Ref_All = 1
    };

protected:
    bool isSingleState() const { return (ArraySize & 1) != 0; }
    Interface* getInterface() const { return reinterpret_cast<Interface*>(ArraySize & ~UPInt(1)); }
    UPInt getArraySize() const { return ArraySize >> 1; }
    void destroyBag_NotEmpty();

    union {
        Interface* pInterface;
        UPInt ArraySize;
    };
    union {
        void* pData;
        UPInt DataValue;
        ArrayData* pArray;
    };
};

// src: PC_PDB_2019 0x1421cc050
void StateData::destroyBag_NotEmpty() {
    if (isSingleState()) {
        getInterface()->Release(pData, Ref_All);
    } else {
        pArray->Release(getArraySize());
    }
    pInterface = 0;
    pData = 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_StateData_destroyBag_NotEmpty

// @f4 0x142b1ae40  Scaleform/render/Render_StateBag.cpp:30
void Scaleform_Render_StateData_InitDefaultStates_ForceLink();

void init_Scaleform_Render_Render_States_ForceLinkClassInstance(void)
{
    Scaleform_Render_StateData_InitDefaultStates_ForceLink();
    return;
}
