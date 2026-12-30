#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_ICachedErrorMessage.h"
#include <new>
#include <string.h>
#include <stdlib.h>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/ScrapHeap.h"

extern "C" int atexit(void (*)(void));

inline BSFixedString::operator const char*() const
{
    return QString();
}

inline bool operator==(const BSFixedString& arLHS, const BSFixedString& arRHS)
{
    return arLHS.pData == arRHS.pData;
}

inline bool operator!=(const BSFixedString& arLHS, const BSFixedString& arRHS)
{
    return !(arLHS == arRHS);
}

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

inline const BSFixedString& BSFixedString::QEmptyString()
{
    return BSShaderDataEmptyPath();
}

extern BSFixedString sBaseObjectNameC_BSScriptCompiledScriptLoader;
extern BSFixedString sEmptyStateNameC_BSScriptCompiledScriptLoader;
extern char BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function;
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_vftable[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_vftable[];

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiStart);

    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiStart, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arData), auiStart);
        return uiCRC;
    }
    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiStart = 0)
    {
        return CRC(arData, auiStart, BSIntToType<sizeof(T)>());
    }
}

template <class T>
inline void BSSwap(T& arFirst, T& arSecond)
{
    T kTemp = arSecond;
    arSecond = arFirst;
    arFirst = kTemp;
}


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class TPointerTarget, class TRefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    TPointerTarget* operator->() const { return pPtr; }
    TPointerTarget& operator*() const { return *pPtr; }

    TPointerTarget* pPtr;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        NONE = 0,
        FAILED = 1,
        NOTSUPPORTED = 2
    };

    enum SeekMode
    {
        SEEK_BEGIN = 0
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, unsigned char* apBuffer) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const unsigned char* apBuffer) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arkValue) const
    {
        __declspec(align(8)) unsigned char ucbytes[sizeof(T)];
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), ucbytes);
        if (eError == BSStorageDefs::NONE)
        {
            arkValue = *reinterpret_cast<T*>(ucbytes);
        }
        return eError;
    }

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSScript
{
    namespace Internal
    {
        struct CachedMessageBase : public ICachedErrorMessage
        {
            CachedMessageBase(const void* apVtable)
            {
                *reinterpret_cast<const void**>(static_cast<ICachedErrorMessage*>(this)) = apVtable;
            }
            virtual void GetErrorMsg(BSFixedString&) const {}
        };

        template <class TFunctor>
        class CachedErrorMessageImpl
        {
        public:
            CachedErrorMessageImpl(const TFunctor& arFunctor)
                : Header(TFunctor::Vtable()), Functor(arFunctor), sCachedValue()
            {
            }

            operator const ICachedErrorMessage&() const { return Header; }

            CachedMessageBase Header;
            const TFunctor& Functor;
            BSFixedString sCachedValue;
        };

        template <class T>
        struct CachedErrorMessageType
        {
            typedef CachedErrorMessageImpl<T> Type;
        };

        template <unsigned int N>
        struct CachedErrorMessageType<const char[N]>
        {
            typedef CachedErrorMessageImpl<const char*> Type;
        };

        template <unsigned int N>
        struct CachedErrorMessageType<char[N]>
        {
            typedef CachedErrorMessageImpl<const char*> Type;
        };

        class ReadableStringTable
        {
        public:
            bool ReadString(const BSStorage& arStorage, BSFixedString& arString) const;

            uint8_t unknown000[0x18];
        };
    }

    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3
        };

        template <class T>
        void PostError(const T& aFunctorOrString, const char* apFilename, Severity aSeverity)
        {
            typename Internal::CachedErrorMessageType<T>::Type kMessage(aFunctorOrString);
            PostCachedError(kMessage, apFilename, aSeverity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& arMessage, const char* apFilename, Severity aSeverity);
    };

    template <>
    void ErrorLogger::PostError<const char[39]>(const char (&aFunctorOrString)[39], const char* apFilename, Severity aSeverity);

    class IStore : public BSStorage
    {
    public:
        virtual bool Open(const char* apFilename) = 0;
        virtual void Close() = 0;
        virtual const BSFixedString& StoreName() const = 0;
    };

    namespace UnlinkedTypes
    {
        struct Object;
        struct ObjStruct;
        struct ObjVariable;
        struct Property;
        class Function;
    }

    namespace ByteCode
    {
        class Argument
        {
        public:
            enum Type
            {
                None = 0,
                Var = 1,
                StringLit = 2,
                IntLit = 3,
                FloatLit = 4,
                BoolLit = 5,
                LocalVar = 6,
                MemberVar = 7,
                TypeName = 8
            };

            union LiteralNumber
            {
                int iVal;
                float fVal;
                bool bVal;
                unsigned int uiVal;
            };

            Argument() : kType(None)
            {
                memset(cValBuffer, 0, sizeof(cValBuffer));
                QLitNum().uiVal = 0;
            }

            Argument(const Argument& arOther) : kType(arOther.kType)
            {
                memset(cValBuffer, 0, sizeof(cValBuffer));
                switch (kType)
                {
                case Var:
                case StringLit:
                case TypeName:
                    ConstructSVal(arOther.QStr());
                    break;
                case None:
                case IntLit:
                case BoolLit:
                case LocalVar:
                case MemberVar:
                    QLitNum().uiVal = arOther.QLitNum().uiVal;
                    break;
                case FloatLit:
                    QLitNum().fVal = arOther.QLitNum().fVal;
                    break;
                }
            }

            ~Argument()
            {
                if (kType == Var || kType == StringLit || kType == TypeName)
                {
                    DestructSVal();
                }
            }

            Argument& operator=(const Argument& arOther);

            Type QType() const { return kType; }
            BSFixedString& QStr() { return *reinterpret_cast<BSFixedString*>(cValBuffer); }
            const BSFixedString& QStr() const { return *reinterpret_cast<const BSFixedString*>(cValBuffer); }
            LiteralNumber& QLitNum() { return *reinterpret_cast<LiteralNumber*>(cValBuffer); }
            const LiteralNumber& QLitNum() const { return *reinterpret_cast<const LiteralNumber*>(cValBuffer); }

            void ConstructSVal(const BSFixedString& arVal)
            {
                ::new (&QStr()) BSFixedString(arVal);
            }

            void DestructSVal()
            {
                QStr().~BSFixedString();
            }

            Type kType;
            char cValBuffer[8];
        };
    }

    class ILoader
    {
    public:
        virtual ILoader* Clone() const = 0;
        virtual void SetScriptStore(const BSTSmartPointer<IStore, BSTSmartPointerIntrusiveRefCount>& arStore) = 0;
        virtual bool GetClass(const char* apName, UnlinkedTypes::Object& arObject) = 0;
        virtual ~ILoader();
    };
}


template <class TKey>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const TKey& arKey) const
    {
        return BSCRC32::CRC(arKey);
    }
};

template <class TKey, class TValue, class TKVStorage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const TKey& aKey, const TValue& aValue)
        : Key(aKey), Value(aValue), pNext(apNext)
    {
    }

    TKey Key;
    TValue Value;
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator()
        : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
    {
    }

    void Deallocate(TEntry* apTable)
    {
        if (apTable)
            pThreadScrapHeap->Deallocate(apTable);
    }

    ScrapHeap* pThreadScrapHeap;
};

template <class TKey, class TValue, class TKVStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TKey KeyType;
    typedef TValue ValueType;
    typedef TKVStorage KVStorageType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
    typedef BSTScatterTableEntry<TKey, TValue, TKVStorage> EntryType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::HashPolicyType HashPolicyType;
    typedef typename TTraits::EntryType EntryType;

    static void NoOpFunctor(const KeyType&, const ValueType&);

    struct NoOpPreviousValueFunctor
    {
        void operator()(ValueType&, const ValueType&) const {}
    };

    struct AssignPreviousValueFunctor
    {
        void operator()(ValueType& arExisting, const ValueType& arNew) const { arExisting = arNew; }
    };

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function))
    {
    }

    static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& aKey, const ValueType& aValue)
    {
        ::new (apEntry) EntryType(apNext, aKey, aValue);
    }

    EntryType* GetFreeEntry(EntryType* apTable)
    {
        EntryType* pFree = 0;
        if (uiFree > 0)
        {
            while (!pFree)
            {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                EntryType* pCur = &apTable[uiLastFree];
                if (!pCur->pNext)
                {
                    pFree = pCur;
                }
            }
            --uiFree;
        }
        return pFree;
    }

    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValueHandler)
    {
        bool bReturn = false;
        if (apTable)
        {
            EntryType* pBucket = &apTable[auiHashValue & (uiSize - 1)];
            if (!pBucket->pNext)
            {
                ConstructEntry(pBucket, pTerminator, aKey, aValue);
                --uiFree;
                bReturn = true;
            }
            else
            {
                EntryType* pEntry = pBucket;
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        arPreviousValueHandler(pEntry->Value, aValue);
                        pEntry->Value = aValue;
                        bReturn = true;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != pTerminator);

                if (!bReturn)
                {
                    EntryType* pNewEntry = GetFreeEntry(apTable);
                    if (pNewEntry)
                    {
                        EntryType* pHome = &apTable[(*static_cast<const HashPolicyType*>(this))(pBucket->Key) & (uiSize - 1)];
                        if (pBucket == pHome)
                        {
                            ConstructEntry(pNewEntry, pBucket->pNext, aKey, aValue);
                            pBucket->pNext = pNewEntry;
                        }
                        else
                        {
                            while (pHome->pNext != pBucket) pHome = pHome->pNext;
                            memcpy_s(pNewEntry, sizeof(EntryType), pBucket, sizeof(EntryType));
                            pHome->pNext = pNewEntry;
                            ConstructEntry(pBucket, pTerminator, aKey, aValue);
                        }
                        bReturn = true;
                    }
                }
            }
        }
        return bReturn;
    }

    template <class TPreviousValueFunctor>
    int SetAtIfNotPresent(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValueHandler)
    {
        int iReturn = 0;
        if (apTable)
        {
            EntryType* pBucket = &apTable[auiHashValue & (uiSize - 1)];
            if (!pBucket->pNext)
            {
                ConstructEntry(pBucket, pTerminator, aKey, aValue);
                --uiFree;
                iReturn = 1;
            }
            else
            {
                EntryType* pEntry = pBucket;
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        arPreviousValueHandler(pEntry->Value, aValue);
                        return -1;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry != pTerminator);

                EntryType* pNewEntry = GetFreeEntry(apTable);
                if (pNewEntry)
                {
                    EntryType* pHome = &apTable[(*static_cast<const HashPolicyType*>(this))(pBucket->Key) & (uiSize - 1)];
                    if (pBucket == pHome)
                    {
                        ConstructEntry(pNewEntry, pBucket->pNext, aKey, aValue);
                        pBucket->pNext = pNewEntry;
                    }
                    else
                    {
                        while (pHome->pNext != pBucket)
                        {
                            pHome = pHome->pNext;
                        }
                        memcpy_s(pNewEntry, sizeof(EntryType), pBucket, sizeof(EntryType));
                        pHome->pNext = pNewEntry;
                        ConstructEntry(pBucket, pTerminator, aKey, aValue);
                    }
                    iReturn = 1;
                }
            }
        }
        return iReturn;
    }

    EntryType* GetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        if (!apTable)
            return 0;

        EntryType* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->Key == aKey)
                    return pEntry;
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pTerminator);
        }
        return 0;
    }

    bool QContainsKey(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        return GetAt(apTable, auiHashValue, aKey) != 0;
    }

    void Swap(BSTScatterTableKernel& arOther)
    {
        BSSwap(uiSize, arOther.uiSize);
        BSSwap(uiFree, arOther.uiFree);
        BSSwap(uiLastFree, arOther.uiLastFree);
        BSSwap(pTerminator, arOther.pTerminator);
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template <>
template <>
int BSTScatterTableKernel<
    BSTScatterTableTraits<
        BSFixedString,
        BSScript::UnlinkedTypes::ObjStruct*,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjStruct*, BSTScatterTableDefaultKVStorage> >,
        8> >::SetAtIfNotPresent<
    BSTScatterTableKernel<
        BSTScatterTableTraits<
            BSFixedString,
            BSScript::UnlinkedTypes::ObjStruct*,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<BSFixedString>,
            BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjStruct*, BSTScatterTableDefaultKVStorage> >,
            8> >::NoOpPreviousValueFunctor>(
    EntryType* apTable, unsigned int auiHashValue, const BSFixedString& aKey, BSScript::UnlinkedTypes::ObjStruct* const& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);

template <>
template <>
int BSTScatterTableKernel<
    BSTScatterTableTraits<
        BSFixedString,
        BSScript::UnlinkedTypes::Property*,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Property*, BSTScatterTableDefaultKVStorage> >,
        8> >::SetAtIfNotPresent<
    BSTScatterTableKernel<
        BSTScatterTableTraits<
            BSFixedString,
            BSScript::UnlinkedTypes::Property*,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<BSFixedString>,
            BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Property*, BSTScatterTableDefaultKVStorage> >,
            8> >::NoOpPreviousValueFunctor>(
    EntryType* apTable, unsigned int auiHashValue, const BSFixedString& aKey, BSScript::UnlinkedTypes::Property* const& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::HashPolicyType HashPolicyType;
    typedef typename TTraits::EntryType EntryType;

    __forceinline bool SetAtIfNotPresentImpl(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash = (*static_cast<const HashPolicyType*>(this))(arKey);
        typename KernelType::NoOpPreviousValueFunctor kFunctor;
        int iResult;
        while ((iResult = KernelType::SetAtIfNotPresent(pTable, uiHash, arKey, arValue, kFunctor)) == 0)
        {
            Rehash();
        }
        return iResult == 1;
    }

    __forceinline bool SetAtImpl(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash = (*static_cast<const HashPolicyType*>(this))(arKey);
        typename KernelType::NoOpPreviousValueFunctor kFunctor;
        while (!KernelType::SetAt(pTable, uiHash, arKey, arValue, kFunctor))
        {
            Rehash();
        }
        return true;
    }

    bool QContainsKeyImpl(const KeyType& arKey) const
    {
        return KernelType::QContainsKey(pTable, (*static_cast<const HashPolicyType*>(this))(arKey), arKey);
    }

    unsigned int QSizeImpl() const
    {
        return uiSize - uiFree;
    }

    void SwapImpl(BSTScatterTableBase& arOther)
    {
        KernelType::Swap(arOther);
        BSSwap(pTable, arOther.pTable);
    }

protected:
    BSTScatterTableBase() : pTable(0) {}
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

private:
    void Rehash();

    EntryType* pTable;
};

template <class TMapKey, class TMapValue>
class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<
              TMapKey,
              TMapValue,
              BSTScatterTableDefaultKVStorage,
              BSTScatterTableDefaultHashPolicy<TMapKey>,
              BSTScatterTableScrapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >,
              8> >
{
public:
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            TMapKey,
            TMapValue,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<TMapKey>,
            BSTScatterTableScrapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >,
            8> >
        BaseType;

    BSTDefaultScrapScatterTable() {}
    BSTDefaultScrapScatterTable(unsigned int auiSize) : BaseType(auiSize) {}
};

template <class TMapKey, class TMapValue, class TScatterTable>
struct BSTHashMapTraits
{
    typedef TMapKey KeyType;
    typedef TMapValue ValueType;
    typedef TScatterTable ScatterTableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, public TTraits::ScatterTableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::ScatterTableType ScatterTableType;

    BSTHashMapBase() {}
    BSTHashMapBase(unsigned int auiSize) : ScatterTableType(auiSize) {}

    __forceinline bool SetAtIfNotPresent(const KeyType& arKey, const ValueType& arValue)
    {
        return ScatterTableType::SetAtIfNotPresentImpl(arKey, arValue);
    }

    __forceinline bool SetAt(const KeyType& arKey, const ValueType& arValue)
    {
        return ScatterTableType::SetAtImpl(arKey, arValue);
    }

    bool QContainsKey(const KeyType& arKey) const
    {
        return ScatterTableType::QContainsKeyImpl(arKey);
    }

    unsigned int QSize() const
    {
        return ScatterTableType::QSizeImpl();
    }

    void Swap(BSTHashMapBase& arOther)
    {
        ScatterTableType::SwapImpl(arOther);
    }
};

template <class TMapKey, class TMapValue>
class BSTScrapHashMap
    : public BSTHashMapBase<
          BSTHashMapTraits<
              TMapKey,
              TMapValue,
              BSTDefaultScrapScatterTable<TMapKey, TMapValue> > >
{
public:
    typedef BSTHashMapBase<
        BSTHashMapTraits<
            TMapKey,
            TMapValue,
            BSTDefaultScrapScatterTable<TMapKey, TMapValue> > >
        BaseType;

    BSTScrapHashMap() {}
    BSTScrapHashMap(unsigned int auiSize) : BaseType(auiSize) {}

    static void* operator new(size_t auiSize)
    {
        ScrapHeap* pHeap = MemoryManager::Instance().GetThreadScrapHeap();
        void* pMem = pHeap->Allocate(auiSize + sizeof(ScrapHeap*), 8);
        if (pMem)
        {
            *reinterpret_cast<ScrapHeap**>(pMem) = pHeap;
            pMem = reinterpret_cast<char*>(pMem) + sizeof(ScrapHeap*);
        }
        return pMem;
    }
};

namespace BSScript
{
    namespace UnlinkedTypes
    {
        struct ObjVariable
        {
            ObjVariable() : sType(), uiUserFlags(0), bIsConst(false) {}

            BSFixedString sType;
            unsigned int uiUserFlags;
            bool bIsConst;
        };

        struct ObjStruct
        {
            BSTScrapHashMap<BSFixedString, ObjVariable> Variables;
            BSTScrapHashMap<BSFixedString, ByteCode::Argument> InitialValues;
            BSTScrapHashMap<BSFixedString, BSFixedString> DocStrings;
        };

        struct Object
        {
            uint8_t unknown000[0xc0];
            BSFixedString sName;
            BSFixedString sParentClass;
            BSFixedString sDocString;
            bool bConst;
            unsigned int uiUserFlags;
            BSTScrapHashMap<BSFixedString, ObjVariable> Variables;
            BSTScrapHashMap<BSFixedString, Property*> Properties;
            BSTScrapHashMap<BSFixedString, Function*> StaticFunctions;
            BSTScrapHashMap<BSFixedString, ObjStruct*> ChildStructs;
            BSTScrapHashMap<BSFixedString, Function*> EmptyState;
            BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, Function*>*> States;
            unsigned int uiTotalStateFunctions;
            BSTScrapHashMap<BSFixedString, ByteCode::Argument> InitialValues;
            BSFixedString sAutoState;
        };
    }

    class CompiledScriptLoader : public ILoader
    {
    protected:
        bool ReadObject(UnlinkedTypes::Object& arUnlinkedClass);
        bool ReadDocString(BSFixedString& arDocString);
        bool ReadStruct(const BSFixedString& arParentName, BSFixedString& arName, UnlinkedTypes::ObjStruct*& arpStruct);
        bool ReadVariable(BSFixedString& arName, UnlinkedTypes::ObjVariable& arVar, ByteCode::Argument& arInitialValue, bool abIsStructVar, BSFixedString& arDocString);
        bool ReadProperty(BSFixedString& arName, UnlinkedTypes::Property*& arpProp);
        __declspec(noalias) bool ReadState(BSFixedString& arName, BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*>& arStateFuncs, BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*>& arStaticFuncs); // Q14: same-TU escape analysis
        void VerifyFunctionSignatures(UnlinkedTypes::Object& arUnlinkedClass);

        bool VersionOlderThan(unsigned char aucMajor, unsigned char aucMinor) const
        {
            return ucFileMajorVersion < aucMajor || (ucFileMajorVersion == aucMajor && ucFileMinorVersion < aucMinor);
        }

    public:
        ErrorLogger& rErrorHandler;
        BSTSmartPointer<IStore, BSTSmartPointerIntrusiveRefCount> pScriptStore;
        Internal::ReadableStringTable StringTable;
        unsigned char ucFileMajorVersion;
        unsigned char ucFileMinorVersion;
        unsigned char ucLoadFlags;
    };
}

namespace
{
    struct DuplicateStructErrorFunctor
    {
        DuplicateStructErrorFunctor(const BSFixedString& arName, const BSScript::UnlinkedTypes::Object& arObj)
            : sname(arName), arUnlinkedClass(arObj) {}
        static const void* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_vftable; }
        const BSFixedString& sname;
        const BSScript::UnlinkedTypes::Object& arUnlinkedClass;
    };

    struct DuplicateVarErrorFunctor
    {
        DuplicateVarErrorFunctor(const BSFixedString& arName, const BSScript::UnlinkedTypes::Object& arObj)
            : sname(arName), arUnlinkedClass(arObj) {}
        static const void* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_vftable; }
        const BSFixedString& sname;
        const BSScript::UnlinkedTypes::Object& arUnlinkedClass;
    };

    struct NonConstInitValErrorFunctor
    {
        NonConstInitValErrorFunctor(const BSFixedString& arName, const BSScript::UnlinkedTypes::Object& arObj)
            : sname(arName), arUnlinkedClass(arObj) {}
        static const void* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_vftable; }
        const BSFixedString& sname;
        const BSScript::UnlinkedTypes::Object& arUnlinkedClass;
    };

    struct DuplicatePropErrorFunctor
    {
        DuplicatePropErrorFunctor(const BSFixedString& arName, const BSScript::UnlinkedTypes::Object& arObj)
            : sname(arName), arUnlinkedClass(arObj) {}
        static const void* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_vftable; }
        const BSFixedString& sname;
        const BSScript::UnlinkedTypes::Object& arUnlinkedClass;
    };

    struct DuplicateEmptyStateErrorFunctor
    {
        DuplicateEmptyStateErrorFunctor(const BSScript::UnlinkedTypes::Object& arObj)
            : arUnlinkedClass(arObj) {}
        static const void* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_vftable; }
        const BSScript::UnlinkedTypes::Object& arUnlinkedClass;
    };

    struct DuplicateStateErrorFunctor
    {
        DuplicateStateErrorFunctor(const BSFixedString& arName, const BSScript::UnlinkedTypes::Object& arObj)
            : sname(arName), arUnlinkedClass(arObj) {}
        static const void* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_vftable; }
        const BSFixedString& sname;
        const BSScript::UnlinkedTypes::Object& arUnlinkedClass;
    };

    struct MissingEmptyStateErrorFunctor
    {
        MissingEmptyStateErrorFunctor(const BSScript::UnlinkedTypes::Object& arObj)
            : arUnlinkedClass(arObj) {}
        static const void* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_vftable; }
        const BSScript::UnlinkedTypes::Object& arUnlinkedClass;
    };
}

// Out-of-line template member definitions (BSTScatterTable.h)
template <class TTraits>
BSTScatterTableBase<TTraits>::BSTScatterTableBase(unsigned int auiSize) : pTable(0)
{
    unsigned int uiBucketCount = 0;
    if (auiSize)
    {
        uiBucketCount = 1;
        unsigned int uiBits = 0x1f;
        if (auiSize > 1)
        {
            do
            {
                unsigned int uiRem = uiBits--;
                if (!uiRem)
                    break;
                uiBucketCount <<= 1;
            } while (uiBucketCount < auiSize);
        }
    }
    uiSize = uiBucketCount;
    uiFree = uiBucketCount;
    uiLastFree = uiBucketCount;
    pTerminator = reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef_UnlinkedTypes_Function);
    if (auiSize)
    {
        pTable = reinterpret_cast<EntryType*>(pThreadScrapHeap->Allocate(static_cast<unsigned __int64>(uiBucketCount) * sizeof(EntryType), 16));
        if (pTable && uiBucketCount)
        {
            for (unsigned int i = 0; i < uiBucketCount; ++i)
                pTable[i].pNext = 0;
        }
    }
}

template <class TTraits>
BSTScatterTableBase<TTraits>::~BSTScatterTableBase()
{
    if (pTable)
    {
        unsigned int uiCount = uiSize;
        EntryType* pCur = pTable;
        if (uiCount)
        {
            do
            {
                --uiCount;
                if (pCur->pNext)
                {
                    KernelType::NoOpFunctor(pCur->Key, pCur->Value);
                    pCur->pNext = 0;
                    pCur->~EntryType();
                }
                ++pCur;
            } while (uiCount);
        }
        if (pTable)
        {
            AllocatorType::Deallocate(pTable);
            pTable = 0;
        }
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
    else
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}

template <class TTraits>
void BSTScatterTableBase<TTraits>::Rehash()
{
    unsigned int uiNewSize = uiSize ? uiSize * 2 : 8;
    EntryType* pOld = pTable;
    unsigned int uiOldSize = uiSize;
    pTable = reinterpret_cast<EntryType*>(pThreadScrapHeap->Allocate(static_cast<unsigned __int64>(uiNewSize) * sizeof(EntryType), 16));
    uiSize = uiNewSize;
    uiFree = uiNewSize;
    uiLastFree = uiNewSize;
    if (pTable)
    {
        for (unsigned int i = 0; i < uiNewSize; ++i)
            pTable[i].pNext = 0;
    }
    if (pOld)
    {
        for (unsigned int i = 0; i < uiOldSize; ++i)
        {
            if (pOld[i].pNext)
            {
                unsigned int uiHash = (*static_cast<const HashPolicyType*>(this))(pOld[i].Key);
                typename KernelType::NoOpPreviousValueFunctor kFn;
                KernelType::SetAtIfNotPresent(pTable, uiHash, pOld[i].Key, pOld[i].Value, kFn);
                pOld[i].~EntryType();
            }
        }
        pThreadScrapHeap->Deallocate(pOld);
    }
}

// src: PC_PDB_2019 0x142720a10
bool BSScript::CompiledScriptLoader::ReadObject(UnlinkedTypes::Object& arUnlinkedClass)
{
    bool bSuccess = true;

    if (!StringTable.ReadString(*pScriptStore, arUnlinkedClass.sParentClass))
    {
        rErrorHandler.PostError("Error reading parent class name from store.", pScriptStore->StoreName(), ErrorLogger::ERR_FATAL);
        bSuccess = false;
    }

    if (arUnlinkedClass.sParentClass == BSFixedString::QEmptyString() && arUnlinkedClass.sName != sBaseObjectNameC_BSScriptCompiledScriptLoader)
    {
        arUnlinkedClass.sParentClass = sBaseObjectNameC_BSScriptCompiledScriptLoader;
    }

    if (bSuccess)
    {
        if (!ReadDocString(arUnlinkedClass.sDocString))
        {
            rErrorHandler.PostError("Error reading object docstring from store.", pScriptStore->StoreName(), ErrorLogger::ERR_FATAL);
            bSuccess = false;
        }
    }

    if (bSuccess && !VersionOlderThan(3, 3))
    {
        unsigned char ucConst = 0;
        if (pScriptStore->Read(ucConst) != BSStorageDefs::NONE)
        {
            rErrorHandler.PostError("Error reading object const flag from store.", pScriptStore->StoreName(), ErrorLogger::ERR_FATAL);
            bSuccess = false;
        }
        arUnlinkedClass.bConst = (ucConst != 0);
    }

    if (bSuccess)
    {
        if (pScriptStore->Read(arUnlinkedClass.uiUserFlags) != BSStorageDefs::NONE)
        {
            rErrorHandler.PostError("Error reading object user-flags from store.", pScriptStore->StoreName(), ErrorLogger::ERR_FATAL);
            bSuccess = false;
        }
    }

    if (bSuccess)
    {
        if (!StringTable.ReadString(*pScriptStore, arUnlinkedClass.sAutoState))
        {
            rErrorHandler.PostError("Error reading object autostate from store.", pScriptStore->StoreName(), ErrorLogger::ERR_FATAL);
            bSuccess = false;
        }
    }

    if (bSuccess && !VersionOlderThan(3, 7))
    {
        unsigned short usStructCount = 0;
        if (pScriptStore->Read(usStructCount) != BSStorageDefs::NONE)
        {
            rErrorHandler.PostError("Error reading struct count from store.", pScriptStore->StoreName(), ErrorLogger::ERR_FATAL);
            bSuccess = false;
        }

        BSFixedString sname;
        UnlinkedTypes::ObjStruct* pnewStruct = 0;
        BSTScrapHashMap<BSFixedString, UnlinkedTypes::ObjStruct*> childStructs(usStructCount);
        for (int i = 0; bSuccess && i < usStructCount; ++i)
        {
            if (ReadStruct(arUnlinkedClass.sName, sname, pnewStruct))
            {
                if (!childStructs.SetAtIfNotPresent(sname, pnewStruct))
                {
                    rErrorHandler.PostError(
                        DuplicateStructErrorFunctor(sname, arUnlinkedClass),
                        pScriptStore->StoreName(),
                        ErrorLogger::ERR_ERROR);
                }
            }
            else
            {
                bSuccess = false;
            }
        }
        arUnlinkedClass.ChildStructs.Swap(childStructs);
    }

    unsigned short usVarCount = 0;
    if (bSuccess)
    {
        if (pScriptStore->Read(usVarCount) != BSStorageDefs::NONE)
        {
            rErrorHandler.PostError("Error reading object variable count from store.", pScriptStore->StoreName(), ErrorLogger::ERR_FATAL);
            bSuccess = false;
        }
    }

    BSTScrapHashMap<BSFixedString, UnlinkedTypes::ObjVariable> kvariables(usVarCount);
    for (int i = 0; bSuccess && i < usVarCount; ++i)
    {
        BSFixedString sname;
        ByteCode::Argument initialValue;
        UnlinkedTypes::ObjVariable objVar;
        BSFixedString sunusedDocString;
        if (ReadVariable(sname, objVar, initialValue, false, sunusedDocString))
        {
            if (!kvariables.SetAtIfNotPresent(sname, objVar))
            {
                rErrorHandler.PostError(
                    DuplicateVarErrorFunctor(sname, arUnlinkedClass),
                    pScriptStore->StoreName(),
                    ErrorLogger::ERR_ERROR);
            }
            else if (initialValue.QType() != ByteCode::Argument::None)
            {
                if (initialValue.QType() == ByteCode::Argument::Var)
                {
                    rErrorHandler.PostError(
                        NonConstInitValErrorFunctor(sname, arUnlinkedClass),
                        pScriptStore->StoreName(),
                        ErrorLogger::ERR_ERROR);
                }
                else
                {
                    arUnlinkedClass.InitialValues.SetAt(sname, initialValue);
                }
            }
        }
        else
        {
            bSuccess = false;
        }
    }
    arUnlinkedClass.Variables.Swap(kvariables);

    unsigned short usPropCount = 0;
    if (bSuccess)
    {
        if (pScriptStore->Read(usPropCount) != BSStorageDefs::NONE)
        {
            rErrorHandler.PostError("Error reading object property count from store.", pScriptStore->StoreName(), ErrorLogger::ERR_FATAL);
            bSuccess = false;
        }
    }

    BSFixedString sname;
    BSTScrapHashMap<BSFixedString, UnlinkedTypes::Property*> kproperties(usPropCount);
    for (int i = 0; bSuccess && i < usPropCount; ++i)
    {
        UnlinkedTypes::Property* pnewProp;
        if (ReadProperty(sname, pnewProp))
        {
            if (!kproperties.SetAtIfNotPresent(sname, pnewProp))
            {
                rErrorHandler.PostError(
                    DuplicatePropErrorFunctor(sname, arUnlinkedClass),
                    pScriptStore->StoreName(),
                    ErrorLogger::ERR_ERROR);
            }
        }
        else
        {
            bSuccess = false;
        }
    }
    arUnlinkedClass.Properties.Swap(kproperties);

    unsigned short usStateCount = 0;
    if (bSuccess)
    {
        if (pScriptStore->Read(usStateCount) != BSStorageDefs::NONE)
        {
            rErrorHandler.PostError("Error reading object state count from store.", pScriptStore->StoreName(), ErrorLogger::ERR_FATAL);
            bSuccess = false;
        }
    }

    BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*> knewState;
    BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*> kstaticFuncs;
    BSTScrapHashMap<BSFixedString, BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*>*> kstates(usStateCount);
    bool bFoundEmptyState = false;
    for (int i = 0; bSuccess && i < usStateCount; ++i)
    {
        if (ReadState(sname, knewState, kstaticFuncs))
        {
            if (sname == sEmptyStateNameC_BSScriptCompiledScriptLoader)
            {
                if (bFoundEmptyState)
                {
                    rErrorHandler.PostError(
                        DuplicateEmptyStateErrorFunctor(arUnlinkedClass),
                        pScriptStore->StoreName(),
                        ErrorLogger::ERR_ERROR);
                }
                else
                {
                    bFoundEmptyState = true;
                    arUnlinkedClass.uiTotalStateFunctions += knewState.QSize();
                    arUnlinkedClass.EmptyState.Swap(knewState);
                    arUnlinkedClass.StaticFunctions.Swap(kstaticFuncs);
                }
            }
            else if (kstates.QContainsKey(sname))
            {
                rErrorHandler.PostError(
                    DuplicateStateErrorFunctor(sname, arUnlinkedClass),
                    pScriptStore->StoreName(),
                    ErrorLogger::ERR_ERROR);
            }
            else
            {
                BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*>* pnewstate = new BSTScrapHashMap<BSFixedString, UnlinkedTypes::Function*>();
                arUnlinkedClass.uiTotalStateFunctions += knewState.QSize();
                pnewstate->Swap(knewState);
                kstates.SetAt(sname, pnewstate);
            }
        }
        else
        {
            bSuccess = false;
        }
    }
    arUnlinkedClass.States.Swap(kstates);

    if (bSuccess)
    {
        if (!bFoundEmptyState)
        {
            rErrorHandler.PostError(
                MissingEmptyStateErrorFunctor(arUnlinkedClass),
                pScriptStore->StoreName(),
                ErrorLogger::ERR_ERROR);
        }
        VerifyFunctionSignatures(arUnlinkedClass);
    }

    return bSuccess;
}

