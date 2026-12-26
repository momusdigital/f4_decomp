// src/f4staging/f4blk_141c60000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x141c604b0
namespace f4m_141c604b0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kPSysMeshUpdateModifier = 0x3e
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteSelf();
    }

private:
    volatile long m_uiRefCount;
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
extern const BSFixedString DAT_145c0bdf8;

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

class NiAVObject;

template <class T>
class NiPointer
{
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

template <class T>
class NiTObjectArray : public NiTArrayBase
{
public:
    __forceinline NiTObjectArray() {}
    virtual ~NiTObjectArray();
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
        : NiPSysMeshUpdateModifier(DAT_145c0bdf8.QString()),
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
}   // namespace f4m_141c604b0

// @f4 0x141c607f0
namespace f4m_141c607f0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kPSysMeshUpdateModifier = 0x3e
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteSelf();
    }

private:
    volatile long m_uiRefCount;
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
extern const BSFixedString DAT_145c0bdf8;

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

class NiAVObject;

template <class T>
class NiPointer
{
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

template <class T>
class NiTObjectArray : public NiTArrayBase
{
public:
    __forceinline NiTObjectArray() {}
    virtual ~NiTObjectArray();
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
    static NiObject* CreateObject();

private:
    BSPSysHavokUpdateModifier()
        : NiPSysMeshUpdateModifier(DAT_145c0bdf8.QString()),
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
}   // namespace f4m_141c607f0
