// src/f4staging/f4blk_142730000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x142734770
namespace f4m_142734770 {
// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, kept copies e.g. 0x1400b3fa0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment kept copy 0x14000d7d0)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }
    // Q14: the raw-pointer assignment compares before it copies the old pointer and stores before it acquires (the
    // game's order in this function); the smart-pointer assignment above follows its kept copy
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = apPtr;
            RefManager<T>::Acquire(apPtr);
            RefManager<T>::Release(pOld);
        }
        return *this;
    }
    bool operator==(const BSTSmartPointer& arRHS) const { return pPtr == arRHS.pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::ObjectTypeInfo: virtual, reference count at 0x08, name, parent type)
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    const BSFixedString& GetName() const { return kName; }
    ObjectTypeInfo* GetParent() const { return pParentTypeInfo; }

    long uiRefCount;                                  // 0x08
    BSFixedString kName;                              // 0x10
    ObjectTypeInfo* pParentTypeInfo;   // 0x18
};

// src: PC_PDB_2019 (BSScript::Object: reference counted through out-of-line IncRef/DecRef; its type at 0x08)
class Object
{
public:
    ~Object();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void IncRef();
    unsigned int DecRef();
    unsigned __int64 GetHandle() const;
    ObjectTypeInfo* GetTypeInfo() const { return pType; }

    unsigned int uiLockStructure;   // 0x00 (src: reasoned name)
    ObjectTypeInfo* pType;          // 0x08
};

// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy: slot 1 HandleIsType, slot 6 EmptyHandle)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 aHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 aHandle, unsigned int& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 aHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 aHandle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
};

class ObjectBindPolicy
{
public:
    void BindObject(const BSTSmartPointer<Object>& arObject, unsigned __int64 aHandle);
};

// src: PC_PDB_2019 (BSScript::IVirtualMachine; slots 12, 23 and 31 as this function calls them)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& arClassName, unsigned int& auiTypeID) const = 0;   // slot 12
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual bool CreateObject(const BSFixedString& arObjName, BSTSmartPointer<Object>& arNewObj) = 0;   // slot 23
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual bool FindBoundObject(unsigned __int64 aHandle, const char* apObjType, bool abAllowConst, BSTSmartPointer<Object>& arAttachedObj,
        bool abExactMatch) const = 0;   // slot 31
    virtual bool CastObject(const BSTSmartPointer<Object>& apSourceObj, const BSTSmartPointer<ObjectTypeInfo>& apTargetType,
        BSTSmartPointer<Object>& arCastedObj) = 0;

    long uiRefCount;   // 0x08
};

namespace Internal
{
// src: PC_PDB_2019 BSScript::Internal::VirtualMachine (only the members used here)
class VirtualMachine : public IVirtualMachine
{
public:
    virtual bool CastObject(const BSTSmartPointer<Object>& apSourceObj, const BSTSmartPointer<ObjectTypeInfo>& apTargetType,
        BSTSmartPointer<Object>& arCastedObj);

    unsigned char kOtherBases[0x70];          // 0x10: IVMObjectBindInterface, IVMSaveLoadInterface, IVMDebugInterface, BSTEventSource<StatsEvent>
    void* rkErrorLogger;                      // 0x80
    void* rkMemoryPagePolicy;                 // 0x88
    IObjectHandlePolicy& rkHandlePolicy;      // 0x90
    ObjectBindPolicy& rkObjectBindPolicy;     // 0x98
};

// src: PC_PDB_2019 0x142734770
bool VirtualMachine::CastObject(const BSTSmartPointer<Object>& apSourceObj, const BSTSmartPointer<ObjectTypeInfo>& apTargetType,
    BSTSmartPointer<Object>& arCastedObj)
{
    arCastedObj = 0;

    // Q14: declared empty and then assigned (constructing it from the type gives another instruction order)
    BSTSmartPointer<ObjectTypeInfo> spType;
    spType = apSourceObj->GetTypeInfo();
    while (spType && !arCastedObj)
    {
        if (spType == apTargetType)
            arCastedObj = apSourceObj;
        else
            spType = spType->GetParent();
    }

    const unsigned __int64 handle = apSourceObj->GetHandle();
    if (!arCastedObj && handle != rkHandlePolicy.EmptyHandle())
    {
        unsigned int uitypeID = 0;
        const bool bHasTypeID = GetTypeIDForScriptObject(apTargetType->GetName(), uitypeID);
        const char* pTypeName = apTargetType->GetName().QString();   // Q14: a named local (passed inline, the registers differ)
        FindBoundObject(handle, pTypeName, !bHasTypeID, arCastedObj, false);
        if (!arCastedObj && bHasTypeID && rkHandlePolicy.HandleIsType(uitypeID, handle) &&
            CreateObject(apTargetType->GetName(), arCastedObj) && arCastedObj)
            rkObjectBindPolicy.BindObject(arCastedObj, handle);
    }

    return arCastedObj;
}
}
}
}   // namespace f4m_142734770
