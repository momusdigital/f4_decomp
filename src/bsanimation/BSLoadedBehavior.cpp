// Functions of bsanimation/BSLoadedBehavior in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/Pointer.h"
#include "havok_base.h"

// @f4 0x141884360  bsanimation/BSLoadedBehavior.cpp:19
Pointer* LoadedBehavior_ctor_BSLoadedBehavior(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x141884380  bsanimation/BSLoadedBehavior.cpp:28
namespace ns_LoadedBehavior_ctor_hkbBehaviorGraph {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: stores it, then takes a reference)
LocalHkRefPtr::LocalHkRefPtr(hkReferencedObject* apLoadedBehavior) : object(apLoadedBehavior)
{
    if (apLoadedBehavior)
        apLoadedBehavior->addReference();
}
}   // namespace ns_LoadedBehavior_ctor_hkbBehaviorGraph

// @f4 0x1418843d0  bsanimation/BSLoadedBehavior.cpp:37
namespace ns_LoadedBehavior_ctor_BSLoadedBehavior_2 {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(const LocalHkRefPtr& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: copies the pointer, then takes a reference)
LocalHkRefPtr::LocalHkRefPtr(const LocalHkRefPtr& arLoadedBehavior) : object(arLoadedBehavior.object)
{
    if (arLoadedBehavior.object)
        arLoadedBehavior.object->addReference();
}
}   // namespace ns_LoadedBehavior_ctor_BSLoadedBehavior_2

// @f4 0x141884410  bssystem/BSTSmartPointer.h:116
namespace ns_BSTSmartPointer_hkbBehaviorGraph_BSTSmartPointerHavokRefCount_ctor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: stores it, then takes a reference)
LocalHkRefPtr::LocalHkRefPtr(hkReferencedObject* apRhs) : object(apRhs)
{
    if (apRhs)
        apRhs->addReference();
}
}   // namespace ns_BSTSmartPointer_hkbBehaviorGraph_BSTSmartPointerHavokRefCount_ctor
