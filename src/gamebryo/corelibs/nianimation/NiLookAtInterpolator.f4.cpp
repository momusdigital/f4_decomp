// Functions of gamebryo/corelibs/nianimation/NiLookAtInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiObject.h"
#include <new>
#include <stdlib.h>
#include "shared/NiQuaternion.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/NiInterpolator.h"
#include "types/NiQuatTransform.h"

// @f4 0x141c3dfe0  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:311
namespace ns_NiLookAtInterpolator_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;

class NiLookAtInterpolator : public NiObject
{
public:
    enum Axis
    {
        AXIS_X = 0,
        AXIS_Y,
        AXIS_Z
    };

    __declspec(nothrow) NiLookAtInterpolator(NiAVObject* target = 0, Axis axis = AXIS_X, bool look = false);
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiLookAtInterpolator* clone, NiCloningProcess& kCloning);

private:
    char interpolatorData[0x58];
};

// src: PC_PDB_2019 0x141c3dfe0
NiObject* NiLookAtInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiLookAtInterpolator* clone = new NiLookAtInterpolator;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_NiLookAtInterpolator_CreateClone

// @f4 0x141c3e4c0  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:359
namespace ns_NiLookAtInterpolator_CreateObject {
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
};


class NiLookAtInterpolator : public NiInterpolator {
public:
    enum Axis { X, Y, Z };
    NiLookAtInterpolator(NiAVObject* apLookAt, Axis aeAxis, bool abFlip) throw();
    static NiObject* CreateObject();
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemAccess::Update();
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    char pad2[0x68 - 24];
};

// src: PC_PDB_2019 0x141c3e4c0
NiObject* NiLookAtInterpolator::CreateObject()
{
    MemoryContextScope scope(0x74);
    return new NiLookAtInterpolator(0, X, false);
}
}   // namespace ns_NiLookAtInterpolator_CreateObject

// @f4 0x141c3e560  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:28
namespace ns_NiLookAtInterpolator_ctor {
class BSFixedString {
    const char* text;
public:
    BSFixedString();
    ~BSFixedString();
};
class NiInterpolator {
public:
protected:
    NiInterpolator();
public:
    virtual ~NiInterpolator();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) DeleteThis();
    }
    char state[12];
};
template<class T> class NiPointer {
    T* m_pObject;
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void operator=(T* value) {
        if (value != m_pObject) {
            T* previous = m_pObject;
            m_pObject = value;
            if (value) _InterlockedIncrement(&value->m_uiRefCount);
            if (previous) previous->DecRefCount();
        }
    }
};
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x; y = rhs.y; z = rhs.z; return *this;
    }
};
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
struct NiQuatTransform {
    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;
    NiQuatTransform() {
        translation = NiQuatTransform_INVALID_TRANSLATE;
        rotation = NiQuatTransform_INVALID_ROTATE;
        scale = NiQuatTransform_INVALID_SCALE;
    }
};
template<class T, class Owner> struct NiTFlags {
    T flags;
    explicit NiTFlags(T value) : flags(value) {}
};
class NiLookAtInterpolator : public NiInterpolator {
public:
    enum Axis { X, Y, Z };
    virtual ~NiLookAtInterpolator();
    NiTFlags<unsigned short, NiLookAtInterpolator> m_uFlags;
    NiAVObject* m_pkLookAt;
    BSFixedString m_kLookAtName;
    NiQuatTransform m_kTransformValue;
    NiPointer<NiInterpolator> m_aspInterpolators[3];
    NiLookAtInterpolator(NiAVObject*, Axis, bool);
};

// src: PC_PDB_2019 0x141c3e560
NiLookAtInterpolator::NiLookAtInterpolator(NiAVObject* pkLookAt, Axis eAxis, bool bFlip)
    : m_uFlags(0), m_pkLookAt(pkLookAt)
{
    if (bFlip) m_uFlags.flags |= 1;
    else m_uFlags.flags &= ~1;
    m_uFlags.flags = static_cast<unsigned short>((m_uFlags.flags & ~6) | (eAxis << 1));
    m_aspInterpolators[0] = 0;
    m_aspInterpolators[1] = 0;
    m_aspInterpolators[2] = 0;
}
}   // namespace ns_NiLookAtInterpolator_ctor

// @f4 0x141c3e6a0  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:39
namespace ns_NiLookAtInterpolator_dtor {
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
};
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty();
class NiLookAtInterpolator : public NiInterpolator {
public:
    unsigned short m_uFlags;
    NiAVObject* m_pkLookAt;
    BSFixedString m_kLookAtName;
    NiQuatTransform m_kTransformValue;
    NiPointer<NiInterpolator> m_aspInterpolators[3];
    virtual ~NiLookAtInterpolator();
};
// src: PC_PDB_2019 0x141c3e6a0
NiLookAtInterpolator::~NiLookAtInterpolator()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new(&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    m_kLookAtName = BSFixedString_QEmptyString_empty;
}


}   // namespace ns_NiLookAtInterpolator_dtor

// @f4 0x141c3f1d0  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:287
namespace ns_NiLookAtInterpolator_SetUpDependencies {
// src: modding community, interned string wrapper.
class BSFixedString
{
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    const char* data;
};


// src: modding community, named scene object.
struct NiAVObject : NiObject
{
    BSFixedString name;
};

// src: RTTI, interpolator that tracks a named scene object.
struct NiLookAtInterpolator : NiInterpolator
{
    uint16_t flags;
    NiAVObject* lookAt;
    BSFixedString lookAtName;
    bool ResolveLookAtName();
};

extern const char* BSFixedString_QString(const BSFixedString* name);
extern BSFixedString* BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString* source);

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty();
extern int atexit_atonexit(void (*cleanup)());

// src: reasoned name, stores the tracked object's name before clearing its pointer.
bool NiLookAtInterpolator::ResolveLookAtName()
{
    const char* name = BSFixedString_QString(&lookAt->name);
    if (name)
    {
        BSFixedString_operator_assign(&lookAtName, &BSFixedString(name));
        lookAt = 0;
        return true;
    }
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&lookAtName, &BSFixedString_QEmptyString_empty);
    return false;
}
}   // namespace ns_NiLookAtInterpolator_SetUpDependencies
