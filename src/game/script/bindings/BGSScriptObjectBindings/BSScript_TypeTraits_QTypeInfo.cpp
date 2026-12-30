#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"

struct BSTSmartPointerIntrusiveRefCount {};
extern BSFixedString sBaseObjectNameC_BGSScriptObjectBindings;

namespace BSScript {

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();
    volatile long refCount;     // 0x08
};

}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((_InterlockedDecrement(&p->refCount)) == 0)
                delete p;
        }
    }
    T* pObject;
};

namespace BSScript {

class TypeInfo
{
public:
    TypeInfo() { uData.raw = 0; }
    explicit TypeInfo(uint32_t t) { uData.raw = 0; uData.type = t; }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspObject, bool abIsArray) throw();

    union
    {
        uint64_t raw;
        uint32_t type;
    } uData;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool GetScriptObjectType(const BSFixedString& asObjectName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspObjectType);
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<BSTSmartPointer<class Object, BSTSmartPointerIntrusiveRefCount> >
{
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

// src: PC_PDB_2019 0x1413e5280
TypeInfo TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> >::QTypeInfo(IVirtualMachine& arVM)
{
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
    return arVM.GetScriptObjectType(sBaseObjectNameC_BGSScriptObjectBindings, pobjType) ? TypeInfo(pobjType, false) : TypeInfo(1);
}

}
