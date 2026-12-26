// src/f4staging/f4blk_1413a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1413a5da0
namespace f4m_1413a5da0 {
// FUN_1413a5da0: binds a script object to the game object it stands for: looks up the type id of the object's script
// type, takes the object's handle from the handle policy, and binds when the handle is of that type or is the empty
// handle. Names after CommonLibF4 (BSScript.h: Object, ObjectTypeInfo, IObjectHandlePolicy, IVirtualMachine,
// ObjectBindPolicy; BSTSmartPointer.h); private stand-ins until include/ has them, unnamed slots by offset.

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    long refCount;
    uint8_t unknown00c[0x4];
    BSFixedString name;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : _ptr(0)
    {
        if (other._ptr)
        {
            _ptr = other._ptr;
            _InterlockedIncrement(&_ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        if (_ptr && _InterlockedDecrement(&_ptr->refCount) == 0)
            delete _ptr;
    }

    T* operator->() const { return _ptr; }

    T* _ptr;
};

class Object
{
public:
    uint8_t unknown000[0x8];
    BSTSmartPointer<ObjectTypeInfo> type;
};

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t type, size_t handle) const;
    virtual bool GetHandleType(size_t handle, uint32_t& type) const;
    virtual bool IsHandleLoaded(size_t handle) const;
    virtual bool IsHandleObjectAvailable(size_t handle) const;
    virtual bool ShouldAttemptToCleanHandle(size_t handle) const;
    virtual size_t EmptyHandle() const;
    virtual size_t GetHandleForObject(uint32_t type, const void* object) const;
};

class ObjectBindPolicy
{
public:
    void FUN_1426e3bc0(const BSTSmartPointer<Object>& object, size_t handle);   // BindObject (src: CommonLibF4 id 709728)
};
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void unknown008();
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
    virtual bool GetTypeIDForScriptObject(const BSFixedString& objectTypeName, uint32_t& typeID) const;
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
    virtual ObjectBindPolicy& GetObjectBindPolicy();
};

void FUN_1413a5da0(const BSTSmartPointer<Object>& object, const void* source, IObjectHandlePolicy& policy,
                   IVirtualMachine& vm)
{
    uint32_t typeID = 0;
    BSTSmartPointer<ObjectTypeInfo> typeInfo(object->type);
    if (vm.GetTypeIDForScriptObject(typeInfo->name, typeID))
    {
        size_t handle = policy.GetHandleForObject(0x50, source);   // kQUST (CommonLibF4 TESForms.h)
        if (policy.HandleIsType(typeID, handle) || handle == policy.EmptyHandle())
            vm.GetObjectBindPolicy().FUN_1426e3bc0(object, handle);
    }
}
}   // namespace f4m_1413a5da0
