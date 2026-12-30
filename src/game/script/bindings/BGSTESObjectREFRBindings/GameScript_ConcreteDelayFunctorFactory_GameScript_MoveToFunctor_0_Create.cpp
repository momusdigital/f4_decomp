// The shared header's own switch: it declares NiPoint3's empty and three-float constructors, which the game's
// code uses.
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// src: PDB 1.10.155 (function name; class, base, member, method and parameter names, layouts)

// src: PDB 1.10.155 (the game's global new over the memory manager, its parameter), after the game's own copy
// (0x1400030d0)
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (member, the constructor, IncRef and DecRef); the count changed atomically
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire, Release and their parameter), after the game's own copies (0x141432550, 0x1412d4b20)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the move assignment with their parameters), after the
// game's own copies (0x14141b920, 0x14137eb60, 0x141399920)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    template <class Pointee>
    BSTSmartPointer(Pointee* apRhs) : pPtr(apRhs)
    {
        RefManager<Pointee>::Acquire(apRhs);
    }

    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(BSTSmartPointer&& aRhs)
    {
        T* pold = pPtr;
        if (pold != aRhs.pPtr)
        {
            pPtr = aRhs.pPtr;
            aRhs.pPtr = pold;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript
{
// src: PDB 1.10.155 (base, the virtual destructor)
class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
};
}

namespace GameScript
{
// src: PDB 1.10.155 (base, uiStackID, the constructor with its parameter, the virtual destructor); a private stand-in
// until include/ has it
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
    virtual ~DelayFunctor();

    unsigned int uiStackID;
};

// src: PDB 1.10.155 (the virtual destructor and Create with its parameter)
class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

// src: PDB 1.10.155 (base, Create)
template <class T, int FunctorKind>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

namespace
{
// src: PDB 1.10.155 (base, members, the default constructor); a private stand-in until include/ has it
class MoveToBaseFunctor : public DelayFunctor
{
public:
    MoveToBaseFunctor() : DelayFunctor(0), RefOrContainer(0), UniqueID(0), DoneRunning(false) {}

    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
    unsigned int RefOrContainer;
    unsigned short UniqueID;
    bool DoneRunning;
};

// A stand-in for the target's BSPointerHandle<TESObjectREFR>: the shared header has the layout but not the
// default constructor, which zeroes the bits.
struct MoveToHandle
{
    MoveToHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

// MoveToFunctor (0x48 bytes): the fields past the base are not named yet; layout from the zeroing in Create.
class MoveToFunctor : public MoveToBaseFunctor
{
public:
    MoveToFunctor() : unk24(0), kOffset(0.0f, 0.0f, 0.0f), kAngle(0.0f, 0.0f, 0.0f), unk40(0), unk44(false), unk45(false) {}

    MoveToHandle hTarget;
    unsigned int unk24;
    NiPoint3 kOffset;
    NiPoint3 kAngle;
    unsigned int unk40;
    bool unk44;
    bool unk45;
};
}

// The instance is written as its explicit specialization; the body is the template's: a new functor of the factory's
// type in the caller's smart pointer.
// src: PC_PDB_2019 0x14143a720
template <>
void ConcreteDelayFunctorFactory<MoveToFunctor, 0>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = BSTSmartPointer<DelayFunctor>(new MoveToFunctor);
}
}
