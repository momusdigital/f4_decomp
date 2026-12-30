// src/f4staging/f4blk_142520000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>

// @f4 0x142527000
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142527000 {
#define BSTARRAY_SPECIAL_MEMBERS
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned capacity : 31;
    unsigned local : 1;
    union { void* heap; uint64_t inlineFilters[8]; };
    void Deallocate();
};
class FilterStorage : public BSTSmallArrayHeapAllocatorCore {
public:
    FilterStorage() {
        BSTSmallArrayHeapAllocatorCore* core = this;
        core->capacity = 0;
        core->local = 1;
    }
};
struct TriangleFilters : FilterStorage, BSTArrayBase {
    void* context;
    TriangleFilters() : context(0) {}
    ~TriangleFilters() {
        if (local) {
            Deallocate();
            size = 0;
        } else if (heap) {
            Deallocate();
            size = 0;
        }
    }
};
class BSPathingRequest;
struct RequestPtr { BSPathingRequest* request; void FUN_142529720(TriangleFilters&) const; };
class BSPathingSolution;
class BSPathing { public:
    struct CheckLineOfSightFilter { virtual ~CheckLineOfSightFilter() {} };
    bool BuildStraightPath(BSPathingLocation&, BSPathingLocation&, const BSPathingRequest&, CheckLineOfSightFilter&, BSPathingSolution*) const;
};
namespace {
class CheckLineOfSightTriangleFlagFiltersAdapter : public BSPathing::CheckLineOfSightFilter {
public:
    explicit CheckLineOfSightTriangleFlagFiltersAdapter(TriangleFilters& filters) : flags(filters) {}
    TriangleFilters& flags;
};
}
extern BSPathing* DAT_1458ceb18;
class BSPathBuilder { public: virtual ~BSPathBuilder(); BSPathingLocation StartLocation; RequestPtr spRequest;
    bool CheckStraightPath(BSPathingLocation&, BSPathingLocation&) const;
};
// src: PC_PDB_2019 0x142527000
bool BSPathBuilder::CheckStraightPath(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation) const {
    TriangleFilters flagFilters;
    spRequest.FUN_142529720(flagFilters);
    CheckLineOfSightTriangleFlagFiltersAdapter triangleFlagsAdapter(flagFilters);
    return DAT_1458ceb18->BuildStraightPath(aStartLocation, aGoalLocation, *spRequest.request, triangleFlagsAdapter, 0);
}
}   // namespace f4m_142527000
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142527b60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142527b60 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmeshInfo;
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

// src: PC_PDB_2019 0x1424acdf0 (BSNavmesh::QNavmeshInfo)
BSNavmeshInfo* FUN_1424acdf0(BSNavmesh* apNavmesh);

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
    }

    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pOld != pNew)
        {
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    T* pPtr;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<K, V>
{
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class Entry> struct BSTScatterTableScrapAllocator
{
    ScrapHeap* pScrapHeap;
};

template <class K, class V, template <class, class> class Storage, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicy
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::Entry* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator
{
public:
    typedef typename Traits::Entry Entry;

    struct ConstIterator
    {
        const Entry* pCurrent;
        const Entry* pEnd;

        void operator++()
        {
            do
            {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
        }

        bool operator!=(const ConstIterator& arOther) const
        {
            return pCurrent != arOther.pCurrent;
        }

        explicit ConstIterator(const Entry* apEnd) : pCurrent(apEnd), pEnd(apEnd) {}
        explicit ConstIterator(const BSTScatterTableBase& arTable)
            : pCurrent(0), pEnd(0)
        {
            Entry* pTable = arTable.pTable;
            if (pTable)
            {
                pCurrent = pTable;
                pEnd = pTable + arTable.uiSize;
                while (pCurrent < pEnd ? pCurrent->pNext == 0 : false) // Q14: Keep the initial scan test at the loop head.
                    ++pCurrent;
            }
        }
    };

    ConstIterator begin() const { return ConstIterator(*this); }
    ConstIterator end() const { return ConstIterator(pTable ? pTable + this->uiSize : 0); }

    Entry* pTable;
};

template <class K, class V>
struct BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<K>,
          BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, BSTDefaultScrapScatterTable<K, V> > >
{
};

namespace
{
// src: PC_PDB_2019 0x142527b60
void UseAllLoadedNavmeshes(
    BSScrapArray<const BSNavmeshInfo*>& arOutAllowedMeshesA,
    const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >& aspLoadedNavmeshes)
{
    if (arOutAllowedMeshesA.QBuffer())
        arOutAllowedMeshesA.size = 0;

    typedef BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > NavmeshMap;
    for (NavmeshMap::ConstIterator it = aspLoadedNavmeshes.begin(); it != aspLoadedNavmeshes.end(); ++it)
    {
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;
        if (it.pCurrent && it.pCurrent->Value.pPtr) // Q14: Test the incoming pointer before assigning the smart pointer.
            spNavmesh = it.pCurrent->Value;
        const BSNavmeshInfo* pInfo = FUN_1424acdf0(spNavmesh.pPtr);
        uint32_t uiIndex = arOutAllowedMeshesA.AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arOutAllowedMeshesA),
            arOutAllowedMeshesA.QAllocSize(), sizeof(pInfo));
        if (uiIndex != uint32_t(-1))
            new (static_cast<const BSNavmeshInfo**>(arOutAllowedMeshesA.QBuffer()) + uiIndex)
                const BSNavmeshInfo*(pInfo);
    }
}
}
}   // namespace f4m_142527b60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
