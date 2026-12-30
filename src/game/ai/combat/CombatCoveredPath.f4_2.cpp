// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"
#include "shared/BSPathingSolution.h"
#include "types/CombatObjectBase.h"

// @f4 0x1408aef90  game/ai/combat/CombatCoveredPath.cpp:1245
namespace ns_CombatCoveredPathDebugData_ctor {
// src: PC_PDB_2019 0x1408aef90
// Game/AI/Combat/CombatCoveredPath.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

extern unsigned int NiRefObject_ms_uiObjects;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};


class BSFixedString
{
public:
    BSFixedString(const BSFixedString& kString);
    ~BSFixedString();

    void* pData;  // BSStringPool::Entry*
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTSmartPointerIntrusiveRefCount;
class CombatCoverSearchDebugData;

class CombatObject : public NiRefObject
{
public:
    virtual ~CombatObject();
};

class CombatCoveredPathDebugData : public CombatObject
{
public:
    CombatCoveredPathDebugData(const BSFixedString& arName);
    virtual ~CombatCoveredPathDebugData();

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator> CoverSearchDataArray;
    BSFixedString Name;
};

CombatCoveredPathDebugData::CombatCoveredPathDebugData(const BSFixedString& arName) : Name(arName)
{
}
}   // namespace ns_CombatCoveredPathDebugData_ctor

// @f4 0x1408b3b40
namespace ns_CombatPathingSearchArea_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocal;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return (uiCapacityAndLocal & 0x80000000) ? aLocal : pHeap; }

    union
    {
        void* pHeap;
        char aLocal[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    ~BSTSmallArray()
    {
        if (allocator.GetData())
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTSmallArrayHeapAllocator<sizeof(T) * N> allocator;
    BSTArrayBaseOwner base;
};


class __declspec(novtable) CombatObject : public CombatObjectBase
{
public:
    virtual ~CombatObject() {}
};

namespace CombatMathUtilities {

struct GenericShape
{
    char shapeData[0x20];
};

class ShapeCollection
{
public:
    BSTSmallArray<GenericShape, 10> ShapesA;
};

}

class __declspec(novtable) CombatPathingSearchArea : public CombatObject, public CombatMathUtilities::ShapeCollection
{
public:
    virtual ~CombatPathingSearchArea();
};

// src: PC_PDB_2019 0x1408b3b40
CombatPathingSearchArea::~CombatPathingSearchArea()
{
}
}   // namespace ns_CombatPathingSearchArea_dtor
