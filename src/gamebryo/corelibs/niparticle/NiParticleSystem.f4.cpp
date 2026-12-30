// Functions of gamebryo/corelibs/niparticle/NiParticleSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "NiTransform.h"
#include "NiAVObject.h"
#include "types/NiCloningProcess.h"
#include "types/BSPointerAllocator.h"
#include "types/NiStream.h"
#include "types/NiParticles.h"
#include "types/NiPSysModifier.h"
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiRTTI.h"
#include "types/BSGeometry.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"

// @f4 0x141c56f90  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:406
namespace ns_NiParticleSystem_CopyMembers {

class NiObject {
public:
    virtual ~NiObject() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void Destroy() throw() { DeleteThis(); }
    void DecRefCount() throw() {
        unsigned count = _InterlockedDecrement(&m_uiRefCount);
        if (!count) Destroy();
    }
    NiObject *CreateClone(NiCloningProcess &kCloning) throw() {
        struct Dispatch { void *methods[26]; NiObject *(*clone)(NiObject *, NiCloningProcess &) throw(); };
        return (*reinterpret_cast<Dispatch **>(this))->clone(this, kCloning);
    }
    void SlotForty(int arg) throw() {
        struct Dispatch { void *methods[40]; void (*fn)(NiObject *, int) throw(); };
        (*reinterpret_cast<Dispatch **>(this))->fn(this, arg);
    }
};

class NiObjectPtr {
public:
    NiObject *m_pObject;
    NiObjectPtr(NiObject *p) throw() : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiObjectPtr(const NiObjectPtr &o) throw() : m_pObject(o.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiObjectPtr &operator=(NiObject *p) throw() {
        NiObject *old = m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
    ~NiObjectPtr() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    NiObjectPtr &operator=(const NiObjectPtr &o) throw() {
        NiObject *old = m_pObject;
        if (old != o.m_pObject) {
            if (o.m_pObject) o.m_pObject->IncRefCount();
            m_pObject = o.m_pObject;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};

struct ModifierItem {
    ModifierItem *m_pkNext;
    ModifierItem *m_pkPrev;
    NiObjectPtr m_element;
};

class NiTransform {
public:
    void MakeIdentity() throw();
};

struct NiPoint3 { float x, y, z; NiPoint3 &operator=(const NiPoint3 &o) throw() { x = o.x; y = o.y; z = o.z; return *this; } };
extern const NiPoint3 NiPoint3_ZERO;

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
    NiBound() throw();
    NiBound(const NiPoint3 &c, const float &r) throw() { m_kCenter = c; m_fRadius = r; }
    NiBound &operator=(const NiBound &o) throw() { m_kCenter = o.m_kCenter; m_fRadius = o.m_fRadius; return *this; }
};

// The game zeroes the radius as a 32-bit integer store and reloads it as a float.
inline NiBound::NiBound() throw() { m_kCenter = NiPoint3_ZERO; *reinterpret_cast<unsigned *>(&m_fRadius) = 0; }

class NiParticles {
public:
    virtual void CopyMembers(NiParticles *pDest, NiCloningProcess &kCloning);
    char pad0[0x68];
    NiTransform m_kWorld;
    char pad2[0x120 - 0x71];
    NiBound m_kBound;
    char pad3[0x160 - 0x130];
    NiObjectPtr m_spData;
    char pad4[0x170 - 0x168];
};

extern void NiParticles_CopyMembers(NiParticles *self, NiParticles *pDest, NiCloningProcess &kCloning) throw();
extern void *BSPointerAllocator_Allocate(BSPointerAllocator *self) throw();

class NiParticleSystem : public NiParticles {
public:
    ModifierItem *m_pkHead;
    ModifierItem *m_pkTail;
    unsigned m_uiCount;
    char pad[0x198 - 0x184];
    float m_fLastTime;
    char m_bResetSystem;
    char m_bDynamicBounds;
    char m_bWorldSpace;

    ModifierItem *NewItem() {
        return static_cast<ModifierItem *>(BSPointerAllocator_Allocate(reinterpret_cast<BSPointerAllocator *>(&m_uiCount)));
    }
    __forceinline void AddTail(const NiObjectPtr &element) {
        ModifierItem *pkNode = NewItem();
        pkNode->m_element = element;
        pkNode->m_pkNext = 0;
        pkNode->m_pkPrev = m_pkTail;
        if (m_pkTail) m_pkTail->m_pkNext = pkNode;
        else m_pkHead = pkNode;
        m_pkTail = pkNode;
        m_uiCount++;
    }
    virtual void CopyMembers(NiParticleSystem *pDest, NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141c56f90
void NiParticleSystem::CopyMembers(NiParticleSystem *pkDest, NiCloningProcess &kCloning)
{
    NiParticles_CopyMembers(this, pkDest, kCloning);
    pkDest->m_bWorldSpace = m_bWorldSpace;
    if (m_bWorldSpace)
        m_kWorld.MakeIdentity();
    ModifierItem *pos = m_pkHead;
    while (pos) {
        NiObjectPtr &rkElement = pos->m_element;
        pos = pos->m_pkNext;
        NiObjectPtr spClone(rkElement.m_pObject->CreateClone(kCloning));
        pkDest->AddTail(spClone);
    }
    pkDest->m_fLastTime = m_fLastTime;
    pkDest->m_bDynamicBounds = m_bDynamicBounds;
    pkDest->m_spData = m_spData.m_pObject->CreateClone(kCloning);
    pkDest->m_spData.m_pObject->SlotForty(0);
    if (m_bDynamicBounds) {
        NiBound kzerobound;
        pkDest->m_kBound.m_kCenter = kzerobound.m_kCenter;
        pkDest->m_kBound.m_fRadius = kzerobound.m_fRadius;
    }
}
}   // namespace ns_NiParticleSystem_CopyMembers

// @f4 0x141c57220  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:488
namespace ns_NiParticleSystem_LinkObject {

class NiParticleSystem;

class NiPSysModifier : public NiObject {
public:
    char modifierState[8];
    unsigned m_uiOrder;
    void SetSystemPointer(NiParticleSystem *pkTarget) throw() {
        struct Dispatch { void *methods[44]; void (*set)(NiPSysModifier *, NiParticleSystem *) throw(); };
        (*reinterpret_cast<Dispatch **>(this))->set(this, pkTarget);
    }
};

class NiPSysModifierPtr {
public:
    NiPSysModifier *m_pObject;
    NiPSysModifierPtr(NiPSysModifier *p) throw() : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPSysModifierPtr(const NiPSysModifierPtr &o) throw() : m_pObject(o.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPSysModifierPtr() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPSysModifierPtr &operator=(const NiPSysModifierPtr &o) throw() {
        NiPSysModifier *old = m_pObject;
        if (old != o.m_pObject) {
            if (o.m_pObject) o.m_pObject->IncRefCount();
            m_pObject = o.m_pObject;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};

struct ModifierItem {
    ModifierItem *m_pkNext;
    ModifierItem *m_pkPrev;
    NiPSysModifierPtr m_element;
};


extern void NiParticles_LinkObject(NiParticles *self, NiStream &kStream) throw();
extern unsigned NiStream_GetNumberOfLinkIDs(NiStream *self) throw();
extern NiObject *NiStream_GetObjectFromLinkID(NiStream *self) throw();
extern void *BSPointerAllocator_Allocate(BSPointerAllocator *self) throw();

class NiParticleSystem : public NiParticles {
public:
    ModifierItem *m_pkHead;
    ModifierItem *m_pkTail;
    unsigned m_uiCount;
    char pad[0x14];

    ModifierItem *NewItem() {
        return static_cast<ModifierItem *>(BSPointerAllocator_Allocate(reinterpret_cast<BSPointerAllocator *>(&m_uiCount)));
    }
    __forceinline void AddHead(const NiPSysModifierPtr &element) {
        ModifierItem *pkNode = NewItem();
        pkNode->m_element = element;
        pkNode->m_pkPrev = 0;
        pkNode->m_pkNext = m_pkHead;
        if (m_pkHead) m_pkHead->m_pkPrev = pkNode;
        else m_pkTail = pkNode;
        m_uiCount++;
        m_pkHead = pkNode;
    }
    __forceinline void AddTail(const NiPSysModifierPtr &element) {
        ModifierItem *pkNode = NewItem();
        pkNode->m_element = element;
        pkNode->m_pkNext = 0;
        pkNode->m_pkPrev = m_pkTail;
        if (m_pkTail) m_pkTail->m_pkNext = pkNode;
        else m_pkHead = pkNode;
        m_pkTail = pkNode;
        m_uiCount++;
    }
    __forceinline void InsertBefore(ModifierItem *kPos, const NiPSysModifierPtr &element) {
        ModifierItem *pkNode = NewItem();
        pkNode->m_element = element;
        pkNode->m_pkNext = kPos;
        pkNode->m_pkPrev = kPos->m_pkPrev;
        if (kPos->m_pkPrev) kPos->m_pkPrev->m_pkNext = pkNode;
        else m_pkHead = pkNode;
        kPos->m_pkPrev = pkNode;
        m_uiCount++;
    }
    virtual void LinkObject(NiStream &kStream);
};

// src: PC_PDB_2019 0x141c57220
void NiParticleSystem::LinkObject(NiStream &kStream)
{
    NiParticles_LinkObject(this, kStream);
    unsigned uiSize = NiStream_GetNumberOfLinkIDs(&kStream);
    for (unsigned i = 0; i < uiSize; i++) {
        NiPSysModifier *pkModifier = static_cast<NiPSysModifier *>(NiStream_GetObjectFromLinkID(&kStream));
        ModifierItem *pos = m_pkHead;
        if (!pos) {
            AddHead(NiPSysModifierPtr(pkModifier));
        } else {
            while (pos) {
                if (pos->m_element.m_pObject->m_uiOrder > pkModifier->m_uiOrder) {
                    InsertBefore(pos, NiPSysModifierPtr(pkModifier));
                    break;
                }
                pos = pos->m_pkNext;
            }
            if (!pos) AddTail(NiPSysModifierPtr(pkModifier));
        }
        pkModifier->SetSystemPointer(this);
    }
}
}   // namespace ns_NiParticleSystem_LinkObject

// @f4 0x141c57610  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:469
namespace ns_NiParticleSystem_CreateObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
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
class NiParticleSystem : public NiObject {
public:
    // NiParticleSystem::NiParticleSystem  // src: modding community (Buffout 4 PDB)
    NiParticleSystem* NiParticleSystem_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiParticleSystem::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = GetMemoryManager().Allocate(0x1A0, 0x10, true);  // sizeof(NiParticleSystem)
    if (memory) {
        return static_cast<NiParticleSystem*>(memory)->NiParticleSystem_ctor();
    }
    return 0;
}
}   // namespace ns_NiParticleSystem_CreateObject

// @f4 0x141c576a0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:69
namespace ns_NiParticleSystem_ctor_ushort {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned* fence);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);
};

class NiParticlesData;

class NiPSysData {
    unsigned char particleData[0xB0];

public:
    NiPSysData(unsigned short maxParticles, bool hasColors, bool hasRotations);

    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);
};

class NiParticles {
protected:
    unsigned char particleGeometry[0x168];

public:
    explicit NiParticles(NiParticlesData* data);
    virtual ~NiParticles();
};


class NiTPointerList {
    struct Link;
    Link* head;
    Link* tail;
    unsigned count;

public:
    NiTPointerList() : count(0)
    {
        head = 0;
        tail = 0;
    }
};

class NiParticleSystem : public NiParticles {
    NiTPointerList m_kModifierList;
    float fLODEmitScale;
    float fLODLastEmitScale;
    float fLODSizeScale;
    float fEmitScale;
    float m_fLastTime;
    bool m_bResetSystem;
    bool m_bDynamicBounds;
    bool m_bWorldSpace;

    virtual ~NiParticleSystem();
public:
    NiParticleSystem(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations, bool bWorldSpace);
};

// src: PC_PDB_2019 0x141c576a0
NiParticleSystem::NiParticleSystem(unsigned short usMaxNumParticles, bool bHasColors, bool bHasRotations,
                                   bool bWorldSpace)
    : NiParticles(reinterpret_cast<NiParticlesData*>(new NiPSysData(usMaxNumParticles, bHasColors, bHasRotations)))
{
    m_bWorldSpace = bWorldSpace;
    fLODEmitScale = 1.0f;
    fLODLastEmitScale = 1.0f;
    fLODSizeScale = 1.0f;
    fEmitScale = 1.0f;
    m_fLastTime = -3.402823466e+38F;
    m_bResetSystem = false;
    m_bDynamicBounds = false;
}
}   // namespace ns_NiParticleSystem_ctor_ushort

// @f4 0x141c579f0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:212
namespace ns_NiParticleSystem_AddModifier {






class NiParticleSystem;
class NiPSysModifier : public NiObject
{
public:
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void SetTarget(NiParticleSystem*); // inferred name
    BSFixedString m_kName;
    unsigned int m_uiOrder;
};


template<class T>
class NiTListItem
{
public:
    NiTListItem* next;
    NiTListItem* prev;
    T element;
};

template<class T>
class NiTPointerAllocator : public BSPointerAllocator
{
public:
    unsigned int count;
};

template<class Alloc, class T>
class NiTPointerListBase
{
public:
    typedef NiTListItem<T> Node;
    Node* head;
    Node* tail;
    Alloc allocator;

protected:
    Node* NewItem()
    {
        return static_cast<Node*>(allocator.Allocate());
    }

public:
    void AddHead(const T& element)
    {
        Node* node = NewItem();
        node->element = element;
        node->prev = 0;
        node->next = head;
        if (head)
            head->prev = node;
        else
            tail = node;
        ++allocator.count;
        head = node;
    }

    void AddTail(const T& element)
    {
        Node* node = NewItem();
        node->element = element;
        node->next = 0;
        node->prev = tail;
        if (tail)
            tail->next = node;
        else
            head = node;
        tail = node;
        ++allocator.count;
    }

    void InsertBefore(Node* pos, const T& element)
    {
        Node* node = NewItem();
        node->element = element;
        node->next = pos;
        node->prev = pos->prev;
        if (pos->prev)
            pos->prev->next = node;
        else
            head = node;
        pos->prev = node;
        ++allocator.count;
    }
};

template<class T>
class NiTPointerList : public NiTPointerListBase<NiTPointerAllocator<uint64_t>, T> {};

class NiParticleSystem : public NiParticles
{
public:
    typedef NiTPointerList<NiPointer<NiPSysModifier> > ModifierList;
    ModifierList m_kModifierList;
    void AddModifier(NiPSysModifier* pkModifier);
};

// src: PC_PDB_2019 0x141c579f0
void NiParticleSystem::AddModifier(NiPSysModifier* pkModifier)
{
    ModifierList::Node* pos = m_kModifierList.head;
    if (!pos)
        m_kModifierList.AddHead(pkModifier);
    else
    {
        while (pos && pos->element->m_uiOrder <= pkModifier->m_uiOrder)
            pos = pos->next;
        if (pos)
            m_kModifierList.InsertBefore(pos, pkModifier);
        else
            m_kModifierList.AddTail(pkModifier);
    }
    pkModifier->SetTarget(this);
}
}   // namespace ns_NiParticleSystem_AddModifier
