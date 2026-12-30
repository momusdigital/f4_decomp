// Functions of gamebryo/corelibs/nianimation/BSTreadTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include <new>
#include "shared/NiBinaryStream.h"
#include "NiObject.h"
#include "types/NiKeyBasedInterpolator.h"
#include "types/NiQuatTransform.h"
#include "types/NiCloningProcess.h"
#include "types/NiFloatData.h"

// @f4 0x141c49aa0  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:55
namespace ns_BSTreadTransfInterpolator_LoadBinary {
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};
class NiObject;
class NiStream;
extern void NiKeyBasedInterpolator_LoadBinary(NiKeyBasedInterpolator *self, class NiStream & kStream);
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void * MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void NiStream_LoadFixedString(NiStream *self, class BSFixedString & kString);
extern void NiQuatTransform_LoadBinary(NiQuatTransform *self, class NiStream & kStream);
extern class NiObject * NiStream_ResolveLinkID(NiStream *self);

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long refCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (!newRefCount) DeleteThis();
    }
};
class NiFloatData : public NiObject {};
class BSTreadTransfInterpolator : public NiKeyBasedInterpolator {
    struct LinkInfo {
        LinkInfo();
        ~LinkInfo();
        static void* operator new[](size_t size) {
            if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
        }
        NiQuatTransform first, second;
        BSFixedString name;
    };
    LinkInfo* Links;
    unsigned uiNumLinks;
    float fCurrLerp, fDiffLerp;
    unsigned uiLastLerpIdx;
    NiFloatData* spLerpData;
public:
    void LoadBinary(NiStream&);
};

// src: PC_PDB_2019 0x141c49aa0
void BSTreadTransfInterpolator::LoadBinary(NiStream& arStream)
{
    NiKeyBasedInterpolator_LoadBinary(this, arStream);
    arStream.Read(uiNumLinks);
    Links = new LinkInfo[uiNumLinks];
    for (unsigned i = 0; i < uiNumLinks; ++i) {
        NiStream_LoadFixedString(&arStream, Links[i].name);
        NiQuatTransform_LoadBinary(&Links[i].first, arStream);
        NiQuatTransform_LoadBinary(&Links[i].second, arStream);
    }
    NiFloatData* data = static_cast<NiFloatData*>(NiStream_ResolveLinkID(&arStream));
    NiFloatData* old = spLerpData;
    if (old != data) {
        if (data) _InterlockedIncrement(&data->refCount);
        spLerpData = data;
        if (old) old->DecRefCount();
    }
}
}   // namespace ns_BSTreadTransfInterpolator_LoadBinary

// @f4 0x141c49d90  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:48
namespace ns_BSTreadTransfInterpolator_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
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


// src: RTTI
class NiKeyBasedInterpolator : public NiObject {
protected:
    // NiKeyBasedInterpolator::NiKeyBasedInterpolator  // src: PC_PDB_2019 0x141c2cc50
    NiKeyBasedInterpolator();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSTreadTransfInterpolator : public NiKeyBasedInterpolator {
public:
    BSTreadTransfInterpolator() : Links(0), field020(0), field028(0), field030(0), field034(0.0f) {}
    static NiObject* CreateObject();

    void* Links;  // src: reasoned (+0x18)
    void* field020;  // src: reasoned (+0x20)
    void* field028;  // src: reasoned (+0x28)
    uint32_t field030;  // src: reasoned (+0x30)
    float field034;  // src: reasoned (+0x34)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c49d90
NiObject* BSTreadTransfInterpolator::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(BSTreadTransfInterpolator), 0, false);
    if (memory) {
        return new (memory) BSTreadTransfInterpolator;
    }
    return 0;
}
}   // namespace ns_BSTreadTransfInterpolator_CreateObject

// @f4 0x141c49e50  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:139
namespace ns_BSTreadTransfInterpolator_CreateClone {
extern __declspec(thread) uint32_t etMemContextS;

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;


// Sets the thread's memory context for the lifetime of the scope.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};


class NiRefObject {
public:
    virtual void* DeleteThis(uint32_t flags);

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* p);

    uint32_t m_uiRefCount; // +0x08
};

class NiObject : public NiRefObject {
public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiInterpolator : public NiObject {
public:
    float m_fLastTime; // +0x10
};

class NiKeyBasedInterpolator : public NiInterpolator {
protected:
    NiKeyBasedInterpolator();
};

class BSTreadTransfInterpolator : public NiKeyBasedInterpolator {
public:
    struct LinkInfo;

    BSTreadTransfInterpolator()
        : Links(0), uiNumLinks(0), fCurrLerp(0.0f), fDiffLerp(0.0f), uiLastLerpIdx(0), spLerpData(0) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSTreadTransfInterpolator* pkDest, NiCloningProcess& kCloning);

    LinkInfo* Links;          // +0x18
    uint32_t uiNumLinks;      // +0x20
    float fCurrLerp;          // +0x24
    float fDiffLerp;          // +0x28
    uint32_t uiLastLerpIdx;   // +0x2C
    NiFloatData* spLerpData;  // +0x30
};

// Creates an empty interpolator of the same type and copies this one's members into it.
NiObject* BSTreadTransfInterpolator::CreateClone(NiCloningProcess& kCloning) // src: PC_PDB_2019 0x141c49e50
{
    MemoryContextScope context(0x74);
    BSTreadTransfInterpolator* pkClone = new BSTreadTransfInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
}   // namespace ns_BSTreadTransfInterpolator_CreateClone
