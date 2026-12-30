// Functions of gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <new>
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/NiTObjectArray.h"
#include "shared/NiTNewInterface.h"
#include "types/NiCloningProcess.h"
#include "types/NiParticleSystem.h"
#include "types/NiPSysModifier.h"

// @f4 0x141c604b0  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:145
namespace ns_BSPSysHavokUpdateModifier_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kPSysMeshUpdateModifier = 0x3e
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

extern const BSFixedString BSPSysHavokUpdateModifier_HavokUpdateModTagS;

class NiPSysModifier : public NiObject
{
public:
    virtual void vfn2() {}
    virtual void vfn3() {}
    virtual void vfn4() {}
    virtual void vfn5() {}
    virtual void vfn6() {}
    virtual void vfn7() {}
    virtual void vfn8() {}
    virtual void vfn9() {}
    virtual void vfn10() {}
    virtual void vfn11() {}
    virtual void vfn12() {}
    virtual void vfn13() {}
    virtual void vfn14() {}
    virtual void vfn15() {}
    virtual void vfn16() {}
    virtual void vfn17() {}
    virtual void vfn18() {}
    virtual void vfn19() {}
    virtual void vfn20() {}
    virtual void vfn21() {}
    virtual void vfn22() {}
    virtual void vfn23() {}
    virtual void vfn24() {}
    virtual void vfn25() {}

protected:
    __declspec(nothrow) NiPSysModifier();

private:
    char modifierState[32];
};



class NiTArrayBase
{
protected:
    __forceinline NiTArrayBase()
    {
        m_field3 = 0x10000;
        m_field1 = m_field2 = 0;
    }

    uint64_t m_field1;
    unsigned int m_field2;
    unsigned int m_field3;
};


class NiPSysMeshUpdateModifier : public NiPSysModifier
{
public:
    __declspec(nothrow) NiPSysMeshUpdateModifier(const char* name);
    void CopyMembers(NiPSysMeshUpdateModifier* clone, NiCloningProcess& kCloning);

private:
    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

class NiPSysRotationModifier : public NiPSysModifier
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

template <class T>
class NiSmartPointer
{
public:
    NiSmartPointer() : m_pPointer(nullptr) {}

    T* get() const { return m_pPointer; }
    T* operator->() const { return m_pPointer; }
    operator bool() const { return m_pPointer != nullptr; }

    NiSmartPointer& operator=(NiObject* p)
    {
        if (m_pPointer != p)
        {
            NiObject* previous = m_pPointer;
            if (p)
                p->IncRefCount();
            m_pPointer = static_cast<T*>(p);
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pPointer;
};

class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier
{
public:
    BSPSysHavokUpdateModifier()
        : NiPSysMeshUpdateModifier(BSPSysHavokUpdateModifier_HavokUpdateModTagS.QString()),
          pCollisionObjectHandler(nullptr),
          spRotationModifier()
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    class ICollisionObjectHandler;
    ICollisionObjectHandler* pCollisionObjectHandler;
    NiSmartPointer<NiPSysRotationModifier> spRotationModifier;
};

// src: PC_PDB_2019 0x141c604b0
NiObject* BSPSysHavokUpdateModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kPSysMeshUpdateModifier);
    BSPSysHavokUpdateModifier* clone = new BSPSysHavokUpdateModifier;
    CopyMembers(clone, kCloning);
    if (spRotationModifier)
        clone->spRotationModifier = spRotationModifier->CreateClone(kCloning);
    return clone;
}
}   // namespace ns_BSPSysHavokUpdateModifier_CreateClone

// @f4 0x141c607f0  gamebryo/corelibs/niparticle/BSPSysHavokUpdateModifier.cpp:171
namespace ns_BSPSysHavokUpdateModifier_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kPSysMeshUpdateModifier = 0x3e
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

extern const BSFixedString BSPSysHavokUpdateModifier_HavokUpdateModTagS;

class NiPSysModifier : public NiObject
{
public:
    virtual void vfn2() {}
    virtual void vfn3() {}
    virtual void vfn4() {}
    virtual void vfn5() {}
    virtual void vfn6() {}
    virtual void vfn7() {}
    virtual void vfn8() {}
    virtual void vfn9() {}
    virtual void vfn10() {}
    virtual void vfn11() {}
    virtual void vfn12() {}
    virtual void vfn13() {}
    virtual void vfn14() {}
    virtual void vfn15() {}
    virtual void vfn16() {}
    virtual void vfn17() {}
    virtual void vfn18() {}
    virtual void vfn19() {}
    virtual void vfn20() {}
    virtual void vfn21() {}
    virtual void vfn22() {}
    virtual void vfn23() {}
    virtual void vfn24() {}
    virtual void vfn25() {}

protected:
    __declspec(nothrow) NiPSysModifier();

private:
    char modifierState[32];
};



class NiTArrayBase
{
protected:
    __forceinline NiTArrayBase()
    {
        m_field3 = 0x10000;
        m_field1 = m_field2 = 0;
    }

    uint64_t m_field1;
    unsigned int m_field2;
    unsigned int m_field3;
};


class NiPSysMeshUpdateModifier : public NiPSysModifier
{
public:
    __declspec(nothrow) NiPSysMeshUpdateModifier(const char* name);
    void CopyMembers(NiPSysMeshUpdateModifier* clone, NiCloningProcess& kCloning);

private:
    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

class NiPSysRotationModifier : public NiPSysModifier
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

template <class T>
class NiSmartPointer
{
public:
    NiSmartPointer() : m_pPointer(nullptr) {}

    T* get() const { return m_pPointer; }
    T* operator->() const { return m_pPointer; }
    operator bool() const { return m_pPointer != nullptr; }

    NiSmartPointer& operator=(NiObject* p)
    {
        if (m_pPointer != p)
        {
            NiObject* previous = m_pPointer;
            if (p)
                p->IncRefCount();
            m_pPointer = p;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pPointer;
};

class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier
{
public:
    static NiObject* CreateObject();

private:
    BSPSysHavokUpdateModifier()
        : NiPSysMeshUpdateModifier(BSPSysHavokUpdateModifier_HavokUpdateModTagS.QString()),
          pCollisionObjectHandler(nullptr),
          spRotationModifier()
    {
    }

    class ICollisionObjectHandler;
    ICollisionObjectHandler* pCollisionObjectHandler;
    NiSmartPointer<NiPSysRotationModifier> spRotationModifier;
};

static_assert(sizeof(BSPSysHavokUpdateModifier) == 88, "layout");

// src: PC_PDB_2019 0x141c607f0
NiObject* BSPSysHavokUpdateModifier::CreateObject()
{
    AutoMemContext context(kPSysMeshUpdateModifier);
    return new BSPSysHavokUpdateModifier;
}
}   // namespace ns_BSPSysHavokUpdateModifier_CreateObject

// @f4 0x141c61100  gamebryo/corelibs/niparticle/NiPSysMeshUpdateModifier.inl:28
namespace ns_NiPSysMeshUpdateModifier_SetMeshAt {
template <class T> class NiPointer {
public:
  NiPointer(T *object = 0) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *object) {
    T *old = m_pObject;
    if (old != object) {
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &other) {
    T *next = other.m_pObject;
    if (m_pObject != next) {
      T *previous = m_pObject;
      if (next)
        next->IncRefCount();
      m_pObject = next;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  T *m_pObject;
};

template <class T, class Alloc> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
  void SetSize(unsigned uiMaxSize);
};

typedef NiPointer<NiAVObject> MeshPointer;
typedef NiTArray<MeshPointer, NiTNewInterface<MeshPointer>> MeshArray;
extern unsigned NiTArray_local_static_guard_NiAVObject_NiTNewInterface;
extern MeshPointer NiTArray_tcmp_NiAVObject_NiTNewInterface;
extern void atexit_NiTArray_tcmp_NiAVObject_NiTNewInterface();
extern "C" int __cdecl atexit(void(__cdecl *)());

// The array uses one shared empty element and registers its destructor on first
// use. The array object is passed first to the element setter.
// @f4-second-body 0x141b9a460
void NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(MeshArray *array, unsigned uiIndex,
                   const MeshPointer &element) {
  if (!(NiTArray_local_static_guard_NiAVObject_NiTNewInterface & 1)) {
    NiTArray_local_static_guard_NiAVObject_NiTNewInterface |= 1;
    NiTArray_tcmp_NiAVObject_NiTNewInterface.m_pObject = 0;
    atexit(atexit_NiTArray_tcmp_NiAVObject_NiTNewInterface);
  }
  if (uiIndex >= array->m_usSize) {
    array->m_usSize = static_cast<unsigned short>(uiIndex + 1);
    if (element.m_pObject != NiTArray_tcmp_NiAVObject_NiTNewInterface.m_pObject)
      ++array->m_usESize;
  } else if (element.m_pObject != NiTArray_tcmp_NiAVObject_NiTNewInterface.m_pObject) {
    if (array->m_pBase[uiIndex].m_pObject == NiTArray_tcmp_NiAVObject_NiTNewInterface.m_pObject)
      ++array->m_usESize;
  } else if (array->m_pBase[uiIndex].m_pObject != NiTArray_tcmp_NiAVObject_NiTNewInterface.m_pObject) {
    --array->m_usESize;
  }
  array->m_pBase[uiIndex] = element;
}
static inline void SetAtGrow(MeshArray &array, unsigned uiIndex,
                             const MeshPointer &element) {
  if (uiIndex >= array.m_usMaxSize)
    array.SetSize(uiIndex + array.m_usGrowBy);
  NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(&array, uiIndex, element);
}
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};
class NiPSysMeshUpdateModifier : public NiPSysModifier {
  NiTObjectArray<NiPointer<NiAVObject>> m_kMeshes;

public:
  void SetMeshAt(unsigned uiIndex, NiAVObject *pkMesh,
                 NiPointer<NiAVObject> &aspAVObject);
};

// src: PC_PDB_2019 0x141c61100
void NiPSysMeshUpdateModifier::SetMeshAt(unsigned uiIndex, NiAVObject *pkMesh,
                                         NiPointer<NiAVObject> &aspAVObject) {
  if (uiIndex < m_kMeshes.m_usSize) {
    NiPointer<NiAVObject> old = m_kMeshes.m_pBase[uiIndex].m_pObject;
    NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_SetAt(&m_kMeshes, uiIndex, pkMesh);
    aspAVObject = old;
  } else {
    SetAtGrow(m_kMeshes, uiIndex, pkMesh);
    aspAVObject = 0;
  }
}
}   // namespace ns_NiPSysMeshUpdateModifier_SetMeshAt
