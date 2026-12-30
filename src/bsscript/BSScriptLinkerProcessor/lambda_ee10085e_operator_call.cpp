#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSScript_TypeInfo.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScrapArray.h"
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "types/ScrapHeap.h"


namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, uint64_t data, unsigned int seed);
}

template <class T>
class VariableMap {
public:
    struct Entry {
        BSFixedString key;
        T value;
        Entry* next;
    };

    const Entry* Find(const BSFixedString& key, unsigned int hash) const
    {
        if (!entries)
            return 0;
        const Entry* entry = entries + (hash & (size - 1));
        if (!entry || !entry->next)
            return 0;
        const Entry* found = 0;
        do {
            if (entry->key.pData == key.pData) {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
        return found;
    }

    void Get(const BSFixedString& key, T& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        const Entry* entry = Find(key, hash);
        if (entry)
            value = entry->value;
    }

    void* allocatorState;
    unsigned int hashPolicy;
    unsigned int size;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    ScrapHeap* heap;
    Entry* entries;
};

namespace BSScript { namespace UnlinkedTypes { struct Object; }}

struct ObjectVariableDescription {
    const BSFixedString* variableName;
    const BSScript::UnlinkedTypes::Object* source;
};

struct DescribeVariableCallback;
struct DescribeVariableTable {
    DescribeVariableCallback* (*copy)(const DescribeVariableCallback*, void*);
    DescribeVariableCallback* (*move)(const DescribeVariableCallback*, void*);
    BSFixedString* (*invoke)(DescribeVariableCallback*, BSFixedString*);
    const void* (*targetType)(const DescribeVariableCallback*);
    void (*destroy)(DescribeVariableCallback*, bool);
};

// The function implementation for the object variable description callback.
extern "C" const DescribeVariableTable std_Func_impl_vftable_lambda_193429bc;

struct DescribeVariableCallback {
    DescribeVariableCallback(ObjectVariableDescription desc) : vtable(&std_Func_impl_vftable_lambda_193429bc), description(desc) {}
    const DescribeVariableTable* vtable;
    struct Callable {
        Callable(ObjectVariableDescription desc) : data(desc) {}
        ObjectVariableDescription data;
    } description;
    struct ThreadScrapAllocator {} allocator;
};

template <class Signature> class BSTThreadScrapFunction;

template <>
class BSTThreadScrapFunction<BSFixedString()> {
public:
    BSFixedString operator()() const;
    BSTThreadScrapFunction(ObjectVariableDescription desc)
    {
        void* buffer = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(DescribeVariableCallback), 8);
        // Q14: Construct the callable before storing its address in the function wrapper.
        DescribeVariableCallback* callback = new (buffer) DescribeVariableCallback(desc);
        target = callback;
    }

    ~BSTThreadScrapFunction()
    {
        if (target)
            target->vtable->destroy(target, target != static_cast<void*>(storage));
    }

private:
    uint64_t storage[3];
    DescribeVariableCallback* target;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject) { if (pObject) pObject->IncRef(); }
    ~BSTSmartPointer() { if (pObject) pObject->DecRef(); }
    BSTSmartPointer& operator=(T* apObject)
    {
        T* old = pObject;
        if (apObject != old) {
            if (apObject) apObject->IncRef();
            pObject = apObject;
            if (old) old->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class K, class V>
class BSTHashMap {
public:
    bool GetAt(const K& aKey, V& arValue) const;
    bool SetAt(const K& aKey, const V& aValue);
};

namespace BSScript {
class ObjectTypeInfo {
public:
    enum LinkValidState { kNotLinked = 0, kCurrentlyLinking = 1, kLinkedInvalid = 2, kLinkedValid = 3 };
    explicit ObjectTypeInfo(const BSFixedString& asName);
    LinkValidState GetLinkValidState() const;
    void IncRef();
    void DecRef();
};

class StructTypeInfo {
public:
    enum LinkValidState { kNotLinked = 0, kCurrentlyLinking = 1, kLinkedInvalid = 2, kLinkedValid = 3 };
    explicit StructTypeInfo(const BSFixedString& asName);
    LinkValidState GetLinkValidState() const;
    void IncRef();
    void DecRef();
};

bool StringIsArrayType(const char* apType, BSFixedString& arElementType);
bool StringIsStructType(const char* apType, BSFixedString& arStructName);

class VariableType : public TypeInfo {
public:
    RawType GetRawType() const;
    VariableType(const BSTSmartPointer<ObjectTypeInfo>& aspType, bool abArray);
    VariableType(const BSTSmartPointer<StructTypeInfo>& aspType, bool abArray);
    VariableType(RawType type = static_cast<RawType>(0))
    {
        uData = 0;
        memcpy(&uData, &type, sizeof(type));
    }
};

namespace ByteCode {
    class Argument {
    public:
        enum Kind { None = 0, VariableName = 1, StringLiteral = 2, TypeName = 8 };

        Argument() : kind(None) {}
        void Clear() { memset(&data, 0, sizeof(data)); }
        Argument& operator=(const Argument&);
        void GetStringLiteral(BSFixedString& arValue) const;
        void GetIntLiteral(int& aiValue) const;
        void GetFloatLiteral(float& afValue) const;
        void GetBoolLiteral(bool& abValue) const;

        ~Argument()
        {
            if (kind == VariableName || kind == StringLiteral || kind == TypeName)
                reinterpret_cast<BSFixedString*>(&data)->~BSFixedString();
        }

        Kind kind;
        union Payload {
            Payload() { number = 0; }
            int number;
            float real;
            uint32_t words[2];
        } data;
    };
}

namespace UnlinkedTypes {
    struct ObjVariable {
        BSFixedString type;
        unsigned int userFlags;
        bool isConst;
    };

    struct Object {
        unsigned char pad_0000[0xd8];
        bool isConst;
        unsigned char pad_00d9[0x12f];
        VariableMap<ByteCode::Argument> defaults;
    };
}

extern "C" TypeInfo::RawType BSScript_TypeInfo_GetRawType_(const TypeInfo* type);

class Variable {
    void Cleanup();
    void Assign(const Variable&);
public:
    Variable() : data(0) {}
    Variable(const Variable& value) : data(0) { Assign(value); }
    explicit Variable(const VariableType& aType) : type(aType), data(0) {}
    ~Variable() { Cleanup(); }

    Variable& operator=(const Variable& value)
    {
        Assign(value);
        return *this;
    }

    Variable& operator=(Variable&& value)
    {
        VariableType oldType = type;
        uint64_t oldData = data;
        type = value.type;
        data = value.data;
        value.type = oldType;
        value.data = oldData;
        return *this;
    }

    void SetBool(bool abValue)
    {
        if (type.GetRawType() == static_cast<TypeInfo::RawType>(5))
            data = abValue;
    }

    void SetInt(int aiValue)
    {
        if (type.GetRawType() == static_cast<TypeInfo::RawType>(3))
            data = static_cast<unsigned int>(aiValue);
    }

    void SetFloat(float afValue)
    {
        if (type.GetRawType() == static_cast<TypeInfo::RawType>(4)) {
            uint64_t bits = 0;
            memcpy(&bits, &afValue, sizeof(afValue));
            data = bits;
        }
    }

    void FromString(const BSFixedString& asValue);
    const VariableType& GetType() const { return type; }
    bool IsNoneObject() const { return data == 0; }

    bool IsNone() const
    {
        int raw = BSScript_TypeInfo_GetRawType_(&type);
        if (!raw)
            return true;
        unsigned int kind = static_cast<unsigned int>(type.uData);
        // Arrays and reference types with no payload also represent None.
        if ((kind >= 11 && kind <= 17) || (kind >= 18 && (kind & 1)) || raw == 1 || raw == 6 || raw == 7) {
            if (!data)
                return true;
        }
        return false;
    }

private:
    VariableType type;
    uint64_t data;
};

class LinkerProcessor {
    friend struct lambda_ee10085e1adc088269972a2277eaa01d;
public:
    bool ConvertVariableType(const BSFixedString& aType, TypeInfo& arConvertedType);
protected:
    bool ConvertVarTypeAndValue(const BSFixedString&, const ByteCode::Argument&, TypeInfo&, Variable&,
                                const BSTThreadScrapFunction<BSFixedString()>&);
    unsigned char pad_0000[0x10];
    ErrorLogger* logger;
    void* pLoader;
    void* pTypeLinkedCallback;
    bool bForceReload;
    BSTArray<BSFixedString, BSScrapArrayAllocator> LoadedParentsA;
    BSTArray<BSFixedString, BSScrapArrayAllocator> ObjectsToTypecheckA;
    BSTArray<BSFixedString, BSScrapArrayAllocator> ProcessQueueA;
    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo> >& rClassMap;
    BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo> >& rStructMap;
};

namespace Internal {
    // src: RTTI CachedErrorMessageImpl for the object variable error callback
    // The callback is an anonymous type with a dedicated dispatch table.
    struct VariableErrorTable;
    extern "C" const VariableErrorTable BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_vftable;

    class __declspec(novtable) CachedVariableError : public ICachedErrorMessage {
    public:
        CachedVariableError(const ObjectVariableDescription& description) : message(Bind(description)) {}
        virtual void GetErrorMsg(BSFixedString&) const;

    private:
        const ObjectVariableDescription* Bind(const ObjectVariableDescription& description)
        {
            // Q14: Bind the original callback table before constructing the cached text.
            const VariableErrorTable* table = &BSScript_Internal_CachedErrorMessageImpl_lambda_ca49331d_vftable;
            memcpy(this, &table, sizeof(table));
            return &description;
        }

        const ObjectVariableDescription* message;
        BSFixedString cache;
    };
}
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger_(
    ErrorLogger* logger, const ICachedErrorMessage& message, ErrorLogger::Severity severity);
}

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

template<class K> struct BSTScatterTableDefaultHashPolicy;
template<class K, class V, class Store> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template<class K, class V, class Store, class Hash, class Allocator, unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, Store> Entry;

    static unsigned int Hash(const K& aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(aKey.pData), 0);
        return uiHash;
    }
};

template<class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    template<class Handler>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& aKey, const Value& aValue, Handler& arPrevious);

    Entry* GetFreeEntry(Entry* apEntries)
    {
        Entry* pEntry;
        do {
            uiFreeIndex = (uiFreeIndex - 1) & (uiCapacity - 1);
            pEntry = apEntries + uiFreeIndex;
        } while (pEntry->pNext);
        return pEntry;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiFreeIndex;
    Entry* pSentinel;
    void* pAllocatorHeap;
    Entry* entries;
    void* pAllocatorTail;
};

template<class Traits>
template<class Handler>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* apEntries, unsigned int auiHash, const Key& aKey, const Value& aValue, Handler& arPrevious)
{
    if (!apEntries)
        return false;
    Entry* pHome = apEntries + (auiHash & (uiCapacity - 1));
    if (!pHome->pNext) {
        if (!uiFree)
            return false;
        new (&pHome->key) Key(aKey);
        new (&pHome->value) Value(aValue);
        pHome->pNext = pSentinel;
        --uiFree;
        return true;
    }
    for (Entry* pEntry = pHome; pEntry != pSentinel; pEntry = pEntry->pNext) {
        if (pEntry->key.pData == aKey.pData) {
            arPrevious(pEntry->value);
            pEntry->value = aValue;
            return true;
        }
    }
    if (!uiFree)
        return false;
    Entry* pFree = GetFreeEntry(apEntries);
    --uiFree;
    Entry* pOccupantHome = apEntries + (Traits::Hash(pHome->key) & (uiCapacity - 1));
    if (pOccupantHome == pHome) {
        new (&pFree->key) Key(aKey);
        new (&pFree->value) Value(aValue);
        pFree->pNext = pHome->pNext;
        pHome->pNext = pFree;
    } else {
        Entry* pPrev = pOccupantHome;
        while (pPrev->pNext != pHome)
            pPrev = pPrev->pNext;
        new (&pFree->key) Key(pHome->key);
        new (&pFree->value) Value(pHome->value);
        pFree->pNext = pHome->pNext;
        pPrev->pNext = pFree;
        pHome->key = aKey;
        pHome->value = aValue;
        pHome->pNext = pSentinel;
    }
    return true;
}


template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
private:
    void Rehash();

protected:
    bool SetAtImpl(const Key& key, const Value& value);

public:
    void Put(const Key& key, const Value& value) { SetAtImpl(key, value); }

    static unsigned int Hash(const Key& key)
    {
        unsigned int result;
        BSCRC32::GenerateCRC(result, reinterpret_cast<uint64_t>(key.pData), 0);
        return result;
    }

    // Q14: Keep the hash and insert retry loop in the caller; the kernel insert stays a call.
    __forceinline void Set(const Key& key, const Value& value)
    {
        unsigned int hash = Hash(key);
        NoOpPreviousValueFunctor previous;
        while (!SetAt(entries, hash, key, value, previous))
            Rehash();
    }
};

template<class T>
class VariableTable : public BSTScatterTableBase<
    BSTScatterTableTraits<BSFixedString, T, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, T, BSTScatterTableDefaultKVStorage> >, 8> > {};

namespace BSScript {
namespace Internal {
struct LinkedType {
    unsigned char pad_0000[0x50];
    VariableTable<TypeInfo> types;
    VariableTable<unsigned int> flags;
    VariableTable<bool> constants;
    unsigned char pad_00e0[0x118];
    VariableTable<Variable> defaults;
};

}

typedef BSTArray<BSFixedString, BSScrapArrayAllocator> NameList;
extern "C" unsigned int NameList_Add_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(NameList* names, const BSFixedString& key);

struct lambda_ee10085e1adc088269972a2277eaa01d {
    const UnlinkedTypes::Object& source;
    bool& succeeded;
    LinkerProcessor* linker;
    Internal::LinkedType& destination;
    NameList& names;

    BSContainer::ForEachResult operator()(const BSFixedString& asName, const UnlinkedTypes::ObjVariable& aVar) const;
};

// Produces the description of the variable being converted, for the error text.
struct VariableNameText {
    const BSTThreadScrapFunction<BSFixedString()>& rNameFunctor;
    BSFixedString operator()() const { return rNameFunctor(); }
};

namespace Internal {
    template <class T>
    class CachedErrorMessageImpl : public ICachedErrorMessage {
    public:
        CachedErrorMessageImpl(const T& aFunctor) : Functor(aFunctor) {}
        virtual void GetErrorMsg(BSFixedString& arMessage) const;
        const T& Functor;
        BSFixedString sCachedValue;
    };
}

extern "C" const BSFixedString sNoneTypeC_BSScriptLinkerProcessor;
extern "C" const BSFixedString sStringTypeC_BSScriptLinkerProcessor;
extern "C" const BSFixedString sIntTypeC_BSScriptLinkerProcessor;
extern "C" const BSFixedString sFloatTypeC_BSScriptLinkerProcessor;
extern "C" const BSFixedString sBoolTypeC_BSScriptLinkerProcessor;
extern "C" const BSFixedString sVarTypeC_BSScriptLinkerProcessor;

// Both conversion helpers are defined in the same source file as the object linker callback below. Their bodies
// show that the converted type is only written through by value, which the callback relies on.
// src: PC_PDB_2019 0x1427993c0
bool LinkerProcessor::ConvertVariableType(const BSFixedString& aType, TypeInfo& arConvertedType)
{
    bool bResult = true;
    BSFixedString elementType(aType);
    const bool bIsArray = StringIsArrayType(aType.QString(), elementType);
    if (elementType.pData == sNoneTypeC_BSScriptLinkerProcessor.pData) {
        arConvertedType = VariableType(static_cast<TypeInfo::RawType>(0));
    } else if (elementType.pData == sStringTypeC_BSScriptLinkerProcessor.pData) {
        arConvertedType = VariableType(static_cast<TypeInfo::RawType>(bIsArray ? 12 : 2));
    } else if (elementType.pData == sIntTypeC_BSScriptLinkerProcessor.pData) {
        arConvertedType = VariableType(static_cast<TypeInfo::RawType>(bIsArray ? 13 : 3));
    } else if (elementType.pData == sFloatTypeC_BSScriptLinkerProcessor.pData) {
        arConvertedType = VariableType(static_cast<TypeInfo::RawType>(bIsArray ? 14 : 4));
    } else if (elementType.pData == sBoolTypeC_BSScriptLinkerProcessor.pData) {
        arConvertedType = VariableType(static_cast<TypeInfo::RawType>(bIsArray ? 15 : 5));
    } else if (elementType.pData == sVarTypeC_BSScriptLinkerProcessor.pData) {
        arConvertedType = VariableType(static_cast<TypeInfo::RawType>(bIsArray ? 16 : 6));
    } else {
        BSFixedString typeName(elementType);
        const bool bIsStruct = StringIsStructType(aType.QString(), typeName);
        BSTSmartPointer<ObjectTypeInfo> spObjectType;
        BSTSmartPointer<StructTypeInfo> spStructType;
        if (bIsStruct) {
            if (!rStructMap.GetAt(typeName, spStructType)) {
                spStructType = new (MemoryManager::Instance().Allocate(sizeof(StructTypeInfo), 0, false))
                    StructTypeInfo(typeName);
                rStructMap.SetAt(typeName, spStructType);
                NameList_Add_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(&ProcessQueueA, typeName);
            }
        } else if (!rClassMap.GetAt(typeName, spObjectType)) {
            spObjectType = new (MemoryManager::Instance().Allocate(0x58, 0, false)) ObjectTypeInfo(typeName);
            rClassMap.SetAt(typeName, spObjectType);
            NameList_Add_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(&LoadedParentsA, typeName);
        }

        if (bIsStruct) {
            if (spStructType->GetLinkValidState() == StructTypeInfo::kLinkedInvalid) {
                arConvertedType = VariableType(static_cast<TypeInfo::RawType>(0));
                bResult = false;
            } else {
                arConvertedType = VariableType(spStructType, bIsArray);
            }
        } else if (spObjectType->GetLinkValidState() == ObjectTypeInfo::kLinkedInvalid) {
            arConvertedType = VariableType(static_cast<TypeInfo::RawType>(0));
            bResult = false;
        } else {
            arConvertedType = VariableType(spObjectType, bIsArray);
        }
    }
    return bResult;
}

// src: PC_PDB_2019 0x14279b790
bool LinkerProcessor::ConvertVarTypeAndValue(const BSFixedString& aType, const ByteCode::Argument& aValue,
                                             TypeInfo& arConvertedType, Variable& arConvertedValue,
                                             const BSTThreadScrapFunction<BSFixedString()>& aNameFunctor)
{
    bool bResult = true;
    if (!ConvertVariableType(aType, arConvertedType)) {
        const VariableNameText typeError = { aNameFunctor };
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger_(logger, Internal::CachedErrorMessageImpl<VariableNameText>(typeError),
                                      ErrorLogger::ERR_ERROR);
        bResult = false;
    }

    switch (aValue.kind) {
    case ByteCode::Argument::None:
        break;
    case ByteCode::Argument::StringLiteral: {
        BSFixedString stringValue;
        aValue.GetStringLiteral(stringValue);
        Variable temp(VariableType(static_cast<TypeInfo::RawType>(2)));
        temp.FromString(stringValue);
        arConvertedValue = static_cast<Variable&&>(temp);
        break;
    }
    case 3: {
        int intValue = 0;
        aValue.GetIntLiteral(intValue);
        Variable temp(VariableType(static_cast<TypeInfo::RawType>(3)));
        temp.SetInt(intValue);
        arConvertedValue = static_cast<Variable&&>(temp);
        break;
    }
    case 4: {
        float floatValue = 0.0f;
        aValue.GetFloatLiteral(floatValue);
        Variable temp(VariableType(static_cast<TypeInfo::RawType>(4)));
        temp.SetFloat(floatValue);
        arConvertedValue = static_cast<Variable&&>(temp);
        break;
    }
    case 5: {
        bool boolValue = false;
        aValue.GetBoolLiteral(boolValue);
        Variable temp(VariableType(static_cast<TypeInfo::RawType>(5)));
        temp.SetBool(boolValue);
        arConvertedValue = static_cast<Variable&&>(temp);
        break;
    }
    default: {
        const VariableNameText valueError = { aNameFunctor };
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger_(logger, Internal::CachedErrorMessageImpl<VariableNameText>(valueError),
                                      ErrorLogger::ERR_ERROR);
        bResult = false;
        break;
    }
    }

    TypeInfo::RawType valueType = arConvertedValue.GetType().GetRawType();
    if (valueType != static_cast<TypeInfo::RawType>(0)) {
        const unsigned int rawData = static_cast<unsigned int>(arConvertedValue.GetType().uData);
        const bool bObjectLike = (rawData - 11 <= 6) || (rawData >= 0x12 && (rawData & 1)) ||
                                 valueType == static_cast<TypeInfo::RawType>(1) ||
                                 (static_cast<unsigned int>(valueType) - 6 <= 1);
        if ((!bObjectLike || !arConvertedValue.IsNoneObject()) &&
            arConvertedType.uData != arConvertedValue.GetType().uData) {
            const VariableNameText mismatchError = { aNameFunctor };
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger_(logger, Internal::CachedErrorMessageImpl<VariableNameText>(mismatchError),
                                          ErrorLogger::ERR_ERROR);
            static Variable noneValue;
            arConvertedValue = noneValue;
            return false;
        }
    }
    return bResult;
}

// src: PC_PDB_2019 0x14279c7a0
BSContainer::ForEachResult lambda_ee10085e1adc088269972a2277eaa01d::operator()(
    const BSFixedString& asName, const UnlinkedTypes::ObjVariable& aVar) const
{
    // Q14: Keep the result alive through the release of the default argument.
    Variable convertedValue;
    ByteCode::Argument initialValue;
    VariableType varType;
    // Q14: Clear the entire payload after initializing the destination type.
    initialValue.Clear();
    source.defaults.Get(asName, initialValue);

    ObjectVariableDescription description = { &asName, &source };
    succeeded = linker->ConvertVarTypeAndValue(aVar.type, initialValue, varType, convertedValue, description) && succeeded;

    // Constant objects cannot declare mutable variables.
    if (source.isConst && !aVar.isConst) {
        ObjectVariableDescription error = { &asName, &source };
        ErrorLogger* logger = linker->logger;
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger_(
            logger, Internal::CachedVariableError(error), ErrorLogger::ERR_ERROR);
        succeeded = false;
    }

    // Keep collecting the declarations so later linkage errors can still be diagnosed.
    destination.types.Set(asName, varType);
    if (aVar.userFlags)
        destination.flags.Put(asName, aVar.userFlags);
    if (!convertedValue.IsNone())
        destination.defaults.Set(asName, convertedValue);
    destination.constants.Put(asName, aVar.isConst);
    NameList_Add_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BGSAnimationSubGraphDataSingleton(&names, asName);
    return BSContainer::kContinue;
}
}
