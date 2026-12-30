#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"


namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<8>)
    {
        unsigned int hash;
        GenerateCRC(hash, reinterpret_cast<const unsigned __int64&>(arData), auiSeed);
        return hash;
    }

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed = 0)
    {
        return CRC(arData, auiSeed, BSIntToType<sizeof(T)>());
    }
}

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

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pTemp = pPtr;
        if (pTemp)
            RefCount<T>::Release(pTemp);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                RefCount<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefCount<T>::Release(pOld);
        }
        return *this;
    }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    inline unsigned int operator()(const Key& key) const
    {
        return BSCRC32::CRC(key);
    }
};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    size_t reserved;
    Entry* entries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinimumCapacity>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableBase
{
protected:
    typedef typename Traits::entry_type entry_type;

    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeCursor;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

public:
    const entry_type* GetAt(const entry_type* entries, unsigned int hash, const key_type& key) const
    {
        const entry_type* result = 0;
        if (entries)
        {
            const entry_type* entry = &entries[hash & (this->capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->sentinel);
            }
        }
        return result;
    }

    bool GetAt(const entry_type* entries, unsigned int hash, const key_type& key, value_type& value) const
    {
        const entry_type* entry = GetAt(entries, hash, key);
        bool found = (entry != 0);
        if (found)
            value = entry->value;
        return found;
    }

    bool GetAt(const key_type& key, value_type& value) const
    {
        unsigned int hash = typename Traits::hash_policy()(key);
        return GetAt(this->allocator.entries, hash, key, value);
    }
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{};

namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

class lambda_adca726c99bbb16ae76c37c241f2092b;

namespace BSScript
{
    class ObjectTypeInfo;
    class LinkerProcessor;

    struct ILinkerNotify
    {
        virtual ~ILinkerNotify();
        virtual void OnObjectLinked(const BSTSmartPointer<ObjectTypeInfo>& arspObject) = 0;
    };

    class ObjectTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        enum ParentTraversalOrder
        {
            kParentFirst = 0,
            kChildFirst = 1,
            kChildOnly = 2
        };

        virtual ~ObjectTypeInfo();

        bool QLinkedValid() const { return eLinkedValid == 3; }

        void SetLinkedInvalid()
        {
            if (eLinkedValid == 3)
                eLinkedValid = 2;
        }

        BSFixedString sName;                              // 0x10
        BSTSmartPointer<ObjectTypeInfo> spParent;         // 0x18
        BSFixedString sDocString;                         // 0x20
        unsigned __int64 unk28;                           // 0x28
        unsigned __int64 unk30;                           // 0x30
        unsigned __int64 unk38;                           // 0x38
        unsigned int eLinkedValid : 2;                    // 0x40
        unsigned int unk40Flags : 30;
    };

    class LinkerProcessor
    {
    public:
        virtual ~LinkerProcessor();

        typedef BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo>, BSTDefaultScatterTable> ObjectTypeMap;

        void* unk08;                                      // 0x08
        void* pErrorLogger;                               // 0x10
        void* pLoader;                                    // 0x18
        ILinkerNotify* pNotifier;               // 0x20
        bool bAllowUnlinked;                              // 0x28
        unsigned __int64 unk30;                           // 0x30
        unsigned __int64 unk38;                           // 0x38
        unsigned __int64 unk40;                           // 0x40
        unsigned __int64 unk48;                           // 0x48
        unsigned __int64 unk50;                           // 0x50
        unsigned __int64 unk58;                           // 0x58
        unsigned __int64 unk60;                           // 0x60
        unsigned __int64 unk68;                           // 0x68
        unsigned __int64 unk70;                           // 0x70
        unsigned __int64 unk78;                           // 0x78
        unsigned __int64 unk80;                           // 0x80
        unsigned __int64 unk88;                           // 0x88
        ObjectTypeMap* pObjectMap;                        // 0x90
        void* pStructMap;                                 // 0x98

    protected:
        bool TypeCheckProperties(const ObjectTypeInfo& arObject);
        bool TypeCheckParents(const ObjectTypeInfo& arObject);

        friend class ::lambda_adca726c99bbb16ae76c37c241f2092b;
    };
}

struct CheckFunctionFunctor
{
    BSScript::LinkerProcessor* pProcessor;
    BSScript::ObjectTypeInfo* pObject;
    bool* pbValid;
};

struct CheckStateFunctor
{
    CheckFunctionFunctor* pFunc;
};

BSContainer::ForEachResult BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(
    const BSScript::ObjectTypeInfo* apObject,
    CheckStateFunctor& arFunctor,
    BSScript::ObjectTypeInfo::ParentTraversalOrder aeOrder);

class lambda_adca726c99bbb16ae76c37c241f2092b
{
    BSScript::LinkerProcessor* pThis;

public:
    // src: PC_PDB_2019 0x14279f0d0
    BSContainer::ForEachResult operator()(const BSFixedString& asClassName) const;
};

BSContainer::ForEachResult lambda_adca726c99bbb16ae76c37c241f2092b::operator()(const BSFixedString& asClassName) const
{
    BSTSmartPointer<BSScript::ObjectTypeInfo> pclass;
    if (pThis->pObjectMap->GetAt(asClassName, pclass) && pclass)
    {
        if (pclass->QLinkedValid())
        {
            if (!pThis->TypeCheckProperties(*pclass))
                pclass->SetLinkedInvalid();

            if (!pThis->TypeCheckParents(*pclass))
                pclass->SetLinkedInvalid();

            bool bValid = true;
            CheckFunctionFunctor fnCheckFunc;
            fnCheckFunc.pProcessor = pThis;
            fnCheckFunc.pObject = pclass.get();
            fnCheckFunc.pbValid = &bValid;

            CheckStateFunctor fnCheckState;
            fnCheckState.pFunc = &fnCheckFunc;

            BSScript_ObjectTypeInfo_ForEachState_lambda_dfe4efeb(pclass.get(), fnCheckState, BSScript::ObjectTypeInfo::kChildOnly);

            if (!bValid)
                pclass->SetLinkedInvalid();

            if (pclass->QLinkedValid())
            {
                if (pThis->pNotifier)
                    pThis->pNotifier->OnObjectLinked(pclass);
            }
        }
    }

    return BSContainer::kContinue;
}
