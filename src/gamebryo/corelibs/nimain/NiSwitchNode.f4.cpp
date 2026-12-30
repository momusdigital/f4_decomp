// Functions of gamebryo/corelibs/nimain/NiSwitchNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stddef.h>
#include <intrin.h>

// @f4 0x141ba71e0  gamebryo/corelibs/nimain/NiSwitchNode.cpp:377
namespace ns_NiSwitchNode_CreateClone {
extern __declspec(thread) int etMemContextS;
struct Context { int previous;Context(int value):previous(etMemContextS){etMemContextS=value;}~Context(){etMemContextS=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Array{char fields[0x12];unsigned short count;void NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(unsigned short);};
struct NiSwitchNode{char fields[0x140];unsigned short flags;unsigned value;char rest[8];Array children;char tail[0xc];NiSwitchNode();static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,16,true);}void NiNode_CopyMembers(NiSwitchNode*,void*);NiSwitchNode* NiSwitchNode_CreateClone(void*);};
NiSwitchNode* NiSwitchNode::NiSwitchNode_CreateClone(void* kCloning){Context context(0x3b);NiSwitchNode* result=new NiSwitchNode;result->children.NiTArray_unsigned_int_NiTMallocInterface_unsigned_int_SetSize(children.count);NiNode_CopyMembers(result,kCloning);result->flags=flags;result->value=value;return result;}
}   // namespace ns_NiSwitchNode_CreateClone

// @f4 0x141ba74e0  gamebryo/corelibs/nimain/NiSwitchNode.cpp:395
namespace ns_NiSwitchNode_CreateObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiSwitchNode : public NiObject {
public:
    // NiSwitchNode::NiSwitchNode  // src: modding community (Buffout 4 PDB)
    NiSwitchNode* NiSwitchNode_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiSwitchNode::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x170, 0x10, true);  // sizeof(NiSwitchNode)
    if (memory) {
        return static_cast<NiSwitchNode*>(memory)->NiSwitchNode_ctor();
    }
    return 0;
}
}   // namespace ns_NiSwitchNode_CreateObject

// @f4 0x141ba76c0  gamebryo/corelibs/nimain/NiSwitchNode.cpp:54
class NiAVObject;
template <class T> class NiPointer;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    volatile long refCount;
};

template <class T> class NiPointer
{
public:
    T* object;

    ~NiPointer()
    {
        T* current = object;
        if (current != 0)
        {
            long remainingReferences = _InterlockedDecrement(&current->refCount);
            if (remainingReferences == 0)
                current->DeleteThis();
        }
    }
    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = object;
        T* incoming = other.object;
        if (previous != incoming)
        {
            T* assigned = incoming;
            if (incoming != 0)
                _InterlockedIncrement(&incoming->refCount);
            object = assigned;
            if (previous != 0)
            {
                if (_InterlockedDecrement(&previous->refCount) == 0)
                    previous->DeleteThis();
            }
        }
        return *this;
    }
};

class NiSwitchNode
{
public:
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& result);

private:
    unsigned char inheritedSceneData[0x120];
    NiAVObject** children;
    unsigned short childCapacity;
    unsigned short childCount;
    unsigned short childrenInUse;
    unsigned short childGrowth;
    uint64_t childManagement;
    uint16_t flags;
    int activeIndex;
    float savedTime;
    unsigned int revision;
    void* revisionArrayType;
    unsigned int* childRevIds;         // src: PDB 1.10.155 m_kChildRevID
    unsigned short revCapacity;
    unsigned short revCount;
    unsigned short revUsed;
};

void NiNode_DetachChild_NiPointer(NiSwitchNode* node, NiAVObject* child, NiPointer<NiAVObject>* result);

// src: PC_PDB_2019 0x141ba76c0
void NiSwitchNode::DetachChild(NiAVObject* child, NiPointer<NiAVObject>& result)
{
    NiPointer<NiAVObject> spObject;
    revision = 1;
    unsigned int count = childCount;
    unsigned int index = 0;
    if (count != 0)
    {
        NiAVObject** entries = children;
        do
        {
            if (child == entries[index])
            {
                if (index < revCount)
                {
                    unsigned int oldRev = childRevIds[index];
                    childRevIds[index] = 0;
                    if (oldRev != 0)
                        --revUsed;
                    const unsigned int last = static_cast<unsigned short>(revCount - 1);
                    if (index == last)
                        revCount = last;
                }
                break;
            }
        } while (++index < count);
    }
    spObject.object = 0;
    NiNode_DetachChild_NiPointer(this, child, &spObject);

    const unsigned int active = static_cast<unsigned int>(activeIndex);
    if (static_cast<int>(active) > -1)
    {
        if (static_cast<int>(active) >= childCount || children[active] == 0)
            activeIndex = -1;
    }

    result = spObject;
}
