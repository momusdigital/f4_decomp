#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "MemoryManager.h"

// src: PC_PDB_2019 0x1412d6ab0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, layouts; the hash map's and scatter table's
// types and members, the smart pointer and its reference policy, the memory manager)

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


// src: PDB 1.10.155 (the game's global delete over the memory manager, its parameter)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (member, QString)
struct BSStringPool
{
    struct Entry;
};

// src: PDB 1.10.155 (member, the constructor from a C string, the destructor, the assignment, QEmptyString with its
// local empty)
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

    // the one empty string every caller shares
    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;   // QEmptyString's guard bit
extern BSFixedString BSFixedString_QEmptyString_empty;  // QEmptyString's empty (src: PDB 1.10.155)
void atexit_BSFixedString_QEmptyString_empty();                // empty's destructor, run at exit

// The function-local static of BSFixedString::QEmptyString, which the game inlines here, written out as the compiler
// generates it (guard bit, construction, registration), because the checker binds only placeholders.
inline const BSFixedString& BSFixedString::QEmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

// src: PDB 1.10.155 (function and parameter names)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (member, IncRef, DecRef): a count the object keeps itself
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire, Release and its parameter): the last release deletes the object
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* object)
    {
        object->IncRef();
        return object;
    }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, the assignment, GetPtr, operator->)
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }

    // nothing to do for the same object; else the new one is acquired before the old one is released
    const BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* object = other.pPtr;
            if (object)
                RefManager<T>::Acquire(object);
            T* old = pPtr;
            pPtr = object;
            if (old)
                RefManager<T>::Release(old);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the scatter table's types, members, methods and their parameters): an int's hash is its CRC
template <class Keyed>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int Hash(const unsigned int& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

template <class Keyed, class Stored>
struct BSTScatterTableEntry
{
    const Keyed& QKey() const { return key; }
    const Stored& QValue() const { return value; }

    Keyed key;
    Stored value;
    BSTScatterTableEntry* pNext;
};

template <class Keyed, class Stored>
class BSTScatterTableKernel : public BSTScatterTableDefaultHashPolicy<Keyed>
{
public:
    typedef BSTScatterTableEntry<Keyed, Stored> Entry;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    const Entry* HashToEntry(const Entry* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    // the entry of aKey: its slot's chain is walked to the terminator; an empty slot has no next entry
    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Keyed& aKey) const
    {
        const Entry* presult = 0;
        if (apTable) {
            const Entry* pentry = HashToEntry(apTable, aHashValue);
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->QKey() == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pTerminator);
            }
        }
        return presult;
    }

    uint8_t unknown000[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

template <class Keyed, class Stored>
class BSTScatterTableBase : public BSTScatterTableKernel<Keyed, Stored>
{
public:
    bool GetAtImpl(const Keyed& aKey, Stored& aValue) const
    {
        const typename BSTScatterTableKernel<Keyed, Stored>::Entry* pentry = this->GetAt(pTable, this->Hash(aKey), aKey);
        bool bfound = pentry != 0;
        if (bfound)
            aValue = pentry->QValue();
        return bfound;
    }

    uint8_t unknown018[0x8];
    typename BSTScatterTableKernel<Keyed, Stored>::Entry* pTable;
};

template <class Keyed, class Stored>
struct BSTDefaultScatterTable : public BSTScatterTableBase<Keyed, Stored>
{
};

template <class Keyed, class Stored, class Table>
struct BSTHashMapTraits
{
};

template <class Traits, class Keyed, class Stored, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    bool GetAt(const Keyed& aKey, Stored& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

template <class Keyed, class Stored, template <class, class> class Table>
class BSTHashMap
    : public BSTHashMapBase<BSTHashMapTraits<Keyed, Stored, Table<Keyed, Stored> >, Keyed, Stored, Table<Keyed, Stored> >
{
};

namespace GameScript
{
    // src: PDB 1.10.155 (members, Fragment, BeginEndFragments and SceneFragments with their bases, members, accessors
    // and destructors, GetScenePhaseBeginFragment): the script fragments of quests, scenes, topics and the rest
    class FragmentSystem
    {
    public:
        struct Fragment : public BSIntrusiveRefCounted
        {
            const BSFixedString& QObjectName() const { return sObjectName; }
            const BSFixedString& QFunctionName() const { return sFunctionName; }

            BSFixedString sObjectName;
            BSFixedString sFunctionName;
        };

        struct BeginEndFragments : public BSIntrusiveRefCounted
        {
            ~BeginEndFragments();

            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;
            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;
        };

        struct SceneFragments : public BSIntrusiveRefCounted
        {
            ~SceneFragments();

            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pBeginFragment;
            BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount> pEndFragment;
            BSTHashMap<unsigned int, BSTSmartPointer<Fragment, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>
                kActionFragments;
            BSTHashMap<unsigned int, BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount>,
                BSTDefaultScatterTable> kPhaseFragments;
        };

        bool GetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex,
            BSFixedString& arsObjectName, BSFixedString& arsFunctionName) const;

    private:
        uint8_t unknown000[0x70];
        BSTHashMap<unsigned int, BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>
            kSceneFragments;
        mutable BSSpinLock kSceneFragmentSpinLock;
    };

    // The script object and function of a scene phase's begin fragment; both names empty when the scene, the phase or
    // the fragment is missing.
    bool FragmentSystem::GetScenePhaseBeginFragment(unsigned int auiSceneFormID, unsigned int auiPhaseIndex,
        BSFixedString& arsObjectName, BSFixedString& arsFunctionName) const
    {
        BSAutoLock<BSSpinLock> lock(kSceneFragmentSpinLock);

        BSTSmartPointer<SceneFragments, BSTSmartPointerIntrusiveRefCount> scene;
        const bool sceneFound = kSceneFragments.GetAt(auiSceneFormID, scene) && scene.GetPtr();
        BSTSmartPointer<BeginEndFragments, BSTSmartPointerIntrusiveRefCount> phase;
        const bool found = sceneFound && scene->kPhaseFragments.GetAt(auiPhaseIndex, phase) && phase.GetPtr() &&
            phase->pBeginFragment.GetPtr();

        arsObjectName = found ? phase->pBeginFragment->QObjectName() : BSFixedString::QEmptyString();
        arsFunctionName = found ? phase->pBeginFragment->QFunctionName() : BSFixedString::QEmptyString();
        return found;
    }
}
