#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSScript_TypeInfo.h"
#include "BSScript_ICachedErrorMessage.h"
#include <new>
#include <stddef.h>
#include "types/ScrapHeap.h"


namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, uint64_t data, unsigned int seed);
}

template <class T>
class StructMemberMap {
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
    T* get() const { return pObject; }
    T* pObject;
};

template <class K, class V>
class BSTHashMap {
public:
    bool GetAt(const K& aKey, V& arValue) const;
    bool SetAt(const K& aKey, const V& aValue);
};

template <class T>
class BSScrapArray {
public:
    unsigned int Add(const T& aItem);
private:
    ScrapHeap* heap;
    T* data;
    unsigned int capacity;
    unsigned int size;
};

struct StructVariableDescription {
    const BSFixedString* variableName;
    const BSFixedString* structName;
};

struct ScriptArrayCallbackImpl2;
struct ScriptArrayCallbackVTable {
    ScriptArrayCallbackImpl2* (*copy)(const ScriptArrayCallbackImpl2*, void*);
    ScriptArrayCallbackImpl2* (*move)(const ScriptArrayCallbackImpl2*, void*);
    BSFixedString* (*invoke)(ScriptArrayCallbackImpl2*, BSFixedString*);
    const void* (*targetType)(const ScriptArrayCallbackImpl2*);
    void (*destroy)(ScriptArrayCallbackImpl2*, bool);
};

// The function implementation for the anonymous struct member description callback.
extern "C" const ScriptArrayCallbackVTable std_Func_impl_vftable_lambda_42508bb0;

struct ScriptArrayCallbackImpl2 {
    ScriptArrayCallbackImpl2(StructVariableDescription desc) : vtable(&std_Func_impl_vftable_lambda_42508bb0), description(desc) {}
    const ScriptArrayCallbackVTable* vtable;
    struct Callable {
        Callable(StructVariableDescription desc) : data(desc) {}
        StructVariableDescription data;
    } description;
    struct ThreadScrapAllocator {} allocator;
};

template <class Signature> class BSTThreadScrapFunction;

template <>
class BSTThreadScrapFunction<BSFixedString()> {
public:
    BSTThreadScrapFunction(StructVariableDescription desc)
    {
        void* buffer = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(ScriptArrayCallbackImpl2), 8);
        // Q14: Construct the callable before storing its address in the function wrapper.
        ScriptArrayCallbackImpl2* callback = new (buffer) ScriptArrayCallbackImpl2(desc);
        target = callback;
    }

    BSFixedString operator()() const;

    ~BSTThreadScrapFunction()
    {
        if (target)
            target->vtable->destroy(target, target != static_cast<void*>(storage));
    }

private:
    uint64_t storage[3];
    ScriptArrayCallbackImpl2* target;
};

namespace BSScript {
class ObjectTypeInfo;
class StructTypeInfo;

class VariableType : public TypeInfo {
public:
    TypeInfo GetType() const { return *this; }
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
        // Clear both words of the payload, including the upper half of a string handle.
        void ClearData() { memset(&data, 0, sizeof(data)); }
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

    struct ObjStruct {
        StructMemberMap<ObjVariable> members;
        StructMemberMap<ByteCode::Argument> defaults;
        StructMemberMap<BSFixedString> documentation;
    };
}

class Variable {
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

private:
    void Cleanup();
    void Assign(const Variable&);
    VariableType type;
    uint64_t data;
};

class IVirtualMachine;
class ErrorLogger;
class ILoader;
class ITypeLinkedCallback;
class StructTypeInfo;

class ObjectTypeInfo {
public:
    enum LinkValidState { kNotLinked = 0, kCurrentlyLinking = 1, kLinkedInvalid = 2, kLinkedValid = 3 };
    explicit ObjectTypeInfo(const BSFixedString& asName);
    LinkValidState GetLinkValidState() const;
    void IncRef();
    void DecRef();
};

bool StringIsArrayType(const char* apType, BSFixedString& arElementType);
bool StringIsStructType(const char* apType, BSFixedString& arStructName);

class IObjectProcessor {
public:
    virtual ~IObjectProcessor();
};

class LinkerProcessor : public IObjectProcessor {
    friend struct lambda_084677c32354c26731fef0d8fd2b4c57;
public:
    bool ConvertVariableType(const BSFixedString& aType, TypeInfo& arConvertedType);
protected:
    IVirtualMachine* pVM;
    ErrorLogger& rErrorHandler;
    ILoader* pLoader;
    ITypeLinkedCallback* pTypeLinkedCallback;
    bool bForceReload;
    BSScrapArray<BSFixedString> LoadedParentsA;
    BSScrapArray<BSFixedString> ObjectsToTypecheckA;
    BSScrapArray<BSFixedString> ProcessQueueA;
    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo> >& rClassMap;
    BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo> >& rStructMap;

    bool ConvertVarTypeAndValue(const BSFixedString&, const ByteCode::Argument&, TypeInfo&, Variable&,
                                const BSTThreadScrapFunction<BSFixedString()>&);
};

class ErrorLogger {
    friend class LinkerProcessor;
public:
    enum Severity { ERR_INFO = 0, ERR_WARNING = 1, ERR_ERROR = 2, ERR_FATAL = 3 };
private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

namespace Internal {
    template <class T>
    class CachedErrorMessageImpl : public ICachedErrorMessage {
    public:
        CachedErrorMessageImpl(const T& aFunctor) : Functor(aFunctor) {}
        virtual void GetErrorMsg(BSFixedString& arMessage) const
        {
            if (!sCachedValue.pData)
                const_cast<BSFixedString&>(sCachedValue) = Functor();
            arMessage = sCachedValue;
        }
        const T& Functor;
        BSFixedString sCachedValue;
    };
}

class StructTypeInfo {
    friend struct lambda_084677c32354c26731fef0d8fd2b4c57;
public:
    enum LinkValidState { kNotLinked = 0, kCurrentlyLinking = 1, kLinkedInvalid = 2, kLinkedValid = 3 };
    explicit StructTypeInfo(const BSFixedString& asName);
    LinkValidState GetLinkValidState() const;
    void IncRef();
    void DecRef();
private:
    void SetVar(const BSFixedString&, const TypeInfo&, unsigned int, bool, Variable, const BSFixedString&);
};

struct lambda_084677c32354c26731fef0d8fd2b4c57 {
    const UnlinkedTypes::ObjStruct* const& source;
    bool& succeeded;
    const BSFixedString& structName;
    LinkerProcessor* const& linker;
    StructTypeInfo* const& destination;

    void operator()(const BSFixedString& asVarName, const UnlinkedTypes::ObjVariable& aVar) const;
};

static_assert(sizeof(Variable) == 16 && sizeof(VariableType) == 8, "value and type");
static_assert(sizeof(ByteCode::Argument) == 12, "packed initial value");
static_assert(offsetof(ByteCode::Argument, data) == 4, "argument payload");
static_assert(sizeof(BSTThreadScrapFunction<BSFixedString()>) == 32, "function wrapper");
static_assert(sizeof(ScriptArrayCallbackImpl2) == 32, "description callback");
static_assert(offsetof(UnlinkedTypes::ObjStruct, defaults) == 0x30, "member defaults");
static_assert(offsetof(UnlinkedTypes::ObjStruct, documentation) == 0x60, "documentation");

extern "C" const BSFixedString sNoneTypeC_BSScriptLinkerProcessor;
extern "C" const BSFixedString sStringTypeC_BSScriptLinkerProcessor;
extern "C" const BSFixedString sIntTypeC_BSScriptLinkerProcessor;
extern "C" const BSFixedString sFloatTypeC_BSScriptLinkerProcessor;
extern "C" const BSFixedString sBoolTypeC_BSScriptLinkerProcessor;
extern "C" const BSFixedString sVarTypeC_BSScriptLinkerProcessor;

// Both conversion helpers are defined in the same source file as the struct linker callback below. Their bodies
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
                ProcessQueueA.Add(typeName);
            }
        } else if (!rClassMap.GetAt(typeName, spObjectType)) {
            spObjectType = new (MemoryManager::Instance().Allocate(0x58, 0, false)) ObjectTypeInfo(typeName);
            rClassMap.SetAt(typeName, spObjectType);
            LoadedParentsA.Add(typeName);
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
        auto typeError = [&aNameFunctor]() { return aNameFunctor(); };
        rErrorHandler.PostCachedError(Internal::CachedErrorMessageImpl<decltype(typeError)>(typeError),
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
        auto valueError = [&aNameFunctor]() { return aNameFunctor(); };
        rErrorHandler.PostCachedError(Internal::CachedErrorMessageImpl<decltype(valueError)>(valueError),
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
            auto mismatchError = [&aNameFunctor]() { return aNameFunctor(); };
            rErrorHandler.PostCachedError(Internal::CachedErrorMessageImpl<decltype(mismatchError)>(mismatchError),
                                          ErrorLogger::ERR_ERROR);
            static Variable noneValue;
            arConvertedValue = noneValue;
            return false;
        }
    }
    return bResult;
}

// src: PC_PDB_2019 0x14279e940
// Call operator of <lambda_084677c32354c26731fef0d8fd2b4c57> in the struct linker.
void lambda_084677c32354c26731fef0d8fd2b4c57::operator()(const BSFixedString& asVarName, const UnlinkedTypes::ObjVariable& aVar) const
{
    // Q14: Keep the converted value alive until after the argument is released.
    Variable convertedValue;
    ByteCode::Argument initialValue;
    VariableType varType;
    // Q14: Clear the payload after the destination type has been initialized.
    initialValue.ClearData();
    BSFixedString sdocString;
    source->defaults.Get(asVarName, initialValue);
    source->documentation.Get(asVarName, sdocString);

    StructVariableDescription description = { &asVarName, &structName };
    // Run each conversion even if an earlier member failed. A failure leaves the aggregate flag clear.
    succeeded = linker->ConvertVarTypeAndValue(aVar.type, initialValue, varType, convertedValue,
                                               description) && succeeded;
    // The linker still registers this member when conversion fails.
    destination->SetVar(asVarName, varType.GetType(), aVar.userFlags, aVar.isConst, convertedValue, sdocString);
}
}
