// Functions of bspathfinding/MovementManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x142519130  bspathfinding/movementarbitrationmaxweight.h:73
struct BSIntrusiveRefCounted
{
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    long uiRefCount;
};

class IMovementParameters : public BSIntrusiveRefCounted
{
public:
    virtual ~IMovementParameters();
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr) {
            T* pOld = pPtr;
            T* pNew = aRhs.pPtr;
            if (pNew)
                RefManager::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* pPtr;
};

template <class T>
struct WeightedModifier
{
    WeightedModifier() : fWeight(0.0f) {}
    float fWeight;   // name guessed
    T Modifier;      // name guessed
};

template <class T>
class WeightedModifierVisitor
{
public:
    virtual ~WeightedModifierVisitor();
    virtual bool GetFirst(WeightedModifier<T>& arModifier) = 0;
    virtual bool GetNext(WeightedModifier<T>& arModifier) = 0;
};

template <class T>
class MovementArbitrationScheme
{
};

template <class T>
class MovementArbitrationMaxWeight : public MovementArbitrationScheme<T>
{
public:
    static bool DoArbitrate(WeightedModifierVisitor<T>& arVisitor, T& arRetValue);
};

// src: PC_PDB_2019 0x142519130
template <>
bool MovementArbitrationMaxWeight<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> >::DoArbitrate(
    WeightedModifierVisitor<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> >& arVisitor,
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& arRetValue)
{
    bool bResult = false;
    WeightedModifier<BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> > modifier;
    if (arVisitor.GetFirst(modifier)) {
        arRetValue = modifier.Modifier;
        float fMaxWeight = modifier.fWeight;
        while (arVisitor.GetNext(modifier)) {
            if (modifier.fWeight > fMaxWeight) {
                fMaxWeight = modifier.fWeight;
                arRetValue = modifier.Modifier;
            }
        }
        bResult = fMaxWeight > 0.0f;
    }
    return bResult;
}
