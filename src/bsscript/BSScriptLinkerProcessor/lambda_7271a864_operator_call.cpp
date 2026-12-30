#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSScript_TypeInfo.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "shared/NoOpPreviousValueFunctor.h"
#include "enums/BSContainer.h"

extern unsigned BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty();
// The private logger entry receives the cached message by reference.
extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript::ErrorLogger*, const BSScript::ICachedErrorMessage&,
                          BSScript::ErrorLogger::Severity);
extern const void *BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_vftable[], *BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_vftable[], *BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_vftable[], *BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_vftable[];
extern BSFixedString sEmptyStateNameC_BSScriptLinkerProcessor;
static __forceinline const BSFixedString& EmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

namespace BSScript
{
class IFunction : public BSIntrusiveRefCounted
{
  public:
    virtual ~IFunction();
};
struct FunctionPtr
{
    IFunction* ptr;
    __forceinline FunctionPtr() : ptr(0) {}
    __forceinline void Assign(IFunction* replacement)
    {
        IFunction* previous = ptr;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(reinterpret_cast<long*>(&replacement->uiRefCount));
            ptr = replacement;
            if (previous && !_InterlockedDecrement(reinterpret_cast<long*>(&previous->uiRefCount)))
                delete previous;
        }
    }
    __forceinline ~FunctionPtr()
    {
        IFunction* function = ptr;
        if (function && !_InterlockedDecrement(reinterpret_cast<long*>(&function->uiRefCount)))
            delete function;
    }
};
class LinkerProcessor
{
  public:
    void* methods;
    void* pVM;
    ErrorLogger* rErrorHandler;
};
struct PropertyNameContext
{
    const BSFixedString* property;
    const void* owner;
};
struct PropertyErrorContext
{
    const BSFixedString* property;
    const void* owner;
    const void* propertySlot;
};
template <const void** Table> struct __declspec(novtable) PropertyError : ICachedErrorMessage
{
    const void* Message;
    BSFixedString sCachedValue;
    struct MessageBinding
    {
        static __forceinline const void* Bind(PropertyError* message, const void* context)
        {
            *reinterpret_cast<const void***>(message) = Table;
            return context;
        }
    };
    __forceinline PropertyError(const void* context) : Message(MessageBinding::Bind(this, context)) {}
    virtual void GetErrorMsg(BSFixedString&) const;
};
namespace UnlinkedTypes
{
class Function;
struct Object
{
    char definitions[0xc0];
    BSFixedString sName;
};
struct Property
{
    unsigned ePermissions;
    BSFixedString sType;
    Function *pGetFunction, *pSetFunction;
    BSFixedString sAutoVar, sDocString;
    unsigned uiUserFlags;
};
}
extern void BSCRC32_GenerateCRC_uint64(unsigned&, unsigned __int64, unsigned);
template <class T> struct Lookup
{
    struct Entry
    {
        BSFixedString key;
        T value;
        Entry* next;
    };
    char allocator[12];
    unsigned capacity;
    unsigned freeCount, lastFree;
    Entry* sentinel;
    void* arena;
    Entry* entries;
    static __forceinline unsigned Hash(const BSFixedString& key)
    {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        return hash;
    }
    __forceinline bool GetAt(const BSFixedString& key, T& out) const
    {
        Entry* found = Find(key);
        bool success = found != 0;
        if (success)
            out = found->value;
        return success;
    }
    __forceinline Entry* Find(const BSFixedString& key) const
    {
        unsigned hash = Hash(key);

        Entry* result = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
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
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};
template <> __forceinline bool Lookup<TypeInfo>::GetAt(const BSFixedString& key, TypeInfo& out) const
{
    Entry* found = Find(key);
    bool success = found != 0;
    if (success)
        new (&out) TypeInfo(found->value);
    return success;
}
struct OutputTable
{
    char allocatorAndCounts[0x20];
    void* entries;
};
struct ClassTables
{
    char stateTables[0x48];
    Lookup<TypeInfo> types;
    char nameTables[0x60];
    Lookup<unsigned> indices;
    char allocatorState[8];
    OutputTable properties;
};
struct PropertyVisitor
{
    LinkerProcessor* linker;
    const UnlinkedTypes::Object* owner;
    bool* success;
    ClassTables* tables;
    template <const void** Table>
    __forceinline void Report(const BSFixedString& name, UnlinkedTypes::Property** slot)
    {
        PropertyErrorContext context = {&name, owner, slot};
        ErrorLogger* logger = linker->rErrorHandler;
        {
            PropertyError<Table> error(&context);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, error, ErrorLogger::ERR_ERROR);
        }
        *success = false;
    }
    template <const void** Table> __forceinline void Report(const BSFixedString& name)
    {
        PropertyNameContext context = {&name, owner};
        ErrorLogger* logger = linker->rErrorHandler;
        {
            PropertyError<Table> error(&context);
            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, error, ErrorLogger::ERR_ERROR);
        }
        *success = false;
    }
};
class PropertyTypeInfo
{
  public:
    BSFixedString sParentObjName, sPropertyName;
    TypeInfo kType;
    unsigned ePermissions;
    FunctionPtr kGetFunction, kSetFunction;
    unsigned uiAutoVarIndex, uiUserFlags;
    BSFixedString sDocString;
    __forceinline PropertyTypeInfo(const BSFixedString& owner, const BSFixedString& name, TypeInfo type,
                                   unsigned access, unsigned index, unsigned flags, const BSFixedString& doc,
                                   const FunctionPtr& getter, const FunctionPtr& setter)
        : sParentObjName(owner), sPropertyName(name), kType(type), ePermissions(access),
          uiAutoVarIndex(index), uiUserFlags(flags), sDocString(doc)
    {
        if ((ePermissions == 1 || ePermissions == 3) && uiAutoVarIndex == ~0u)
            kGetFunction.Assign(getter.ptr);
        if ((ePermissions == 2 || ePermissions == 3) && uiAutoVarIndex == ~0u)
            kSetFunction.Assign(setter.ptr);
    }
};
}
using namespace BSScript;
extern bool BSScript_LinkerProcessor_ConvertVariableType(LinkerProcessor*, const BSFixedString&, TypeInfo&);
// The callback passes the lookup and intrusive function pointer by address.
extern bool BSScript_LinkerProcessor_ConvertFunction(LinkerProcessor*, const UnlinkedTypes::Object&, UnlinkedTypes::Function&,
                          const BSFixedString&, const BSFixedString&, const Lookup<unsigned>*, FunctionPtr&);
// The table calls use the kernel subobject and the current entry buffer.
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor(OutputTable*, void*, unsigned, const BSFixedString&, const PropertyTypeInfo&,
                          NoOpPreviousValueFunctor&);
extern void BSTScatterTableBase_Rehash_PropertyTypeInfo(OutputTable*);

static __forceinline void Insert(PropertyVisitor* visitor, const BSFixedString& name,
                                 const PropertyTypeInfo& info)
{
    OutputTable& properties = visitor->tables->properties;
    unsigned hash = Lookup<unsigned>::Hash(name);
    NoOpPreviousValueFunctor ignore;
    void* entries = properties.entries;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptLinkerProcessor(&properties, entries, hash, name, info, ignore))
    {
        BSTScatterTableBase_Rehash_PropertyTypeInfo(&properties);
        entries = properties.entries;
    }
}

// The callback receives its captures first, then the name and property.
// src: PC_PDB_2019 0x14279cd10
int BSScriptLinkerProcessor_lambda_7271a864_operator_call(PropertyVisitor* visitor, const BSFixedString& asName, UnlinkedTypes::Property* apProp)
{
    if (apProp)
    {
        // Initialize the full type word before setting its raw type tag.
        union {
            TypeInfo value;
            unsigned raw;
        } converted;
        converted.value.uData = 0;
        converted.raw = 0;
        TypeInfo& outType = converted.value;
        if (!BSScript_LinkerProcessor_ConvertVariableType(visitor->linker, apProp->sType, outType))
            visitor->Report<BSScript_Internal_CachedErrorMessageImpl_lambda_45e5f2e4_vftable>(asName);

        unsigned index = ~0u;
        const BSFixedString& empty = EmptyString();
        TypeInfo propType = outType;
        if (apProp->sAutoVar.pData != empty.pData)
        {
            TypeInfo varType;

            if (visitor->tables->indices.GetAt(apProp->sAutoVar, index) &&
                visitor->tables->types.GetAt(apProp->sAutoVar, varType))
            {
                if (propType.uData != varType.uData)
                    visitor->Report<BSScript_Internal_CachedErrorMessageImpl_lambda_aff48f6c_vftable>(asName, &apProp);
            }
            else
            {
                visitor->Report<BSScript_Internal_CachedErrorMessageImpl_lambda_22821478_vftable>(asName, &apProp);
            }
        }
        FunctionPtr pconvertedGetFunc, pconvertedSetFunc;
        if (apProp->pGetFunction)
            *visitor->success = BSScript_LinkerProcessor_ConvertFunction(visitor->linker, *visitor->owner, *apProp->pGetFunction, asName,
                                              sEmptyStateNameC_BSScriptLinkerProcessor, &visitor->tables->indices, pconvertedGetFunc) &&
                                *visitor->success;
        if (apProp->pSetFunction)
            *visitor->success = BSScript_LinkerProcessor_ConvertFunction(visitor->linker, *visitor->owner, *apProp->pSetFunction, asName,
                                              sEmptyStateNameC_BSScriptLinkerProcessor, &visitor->tables->indices, pconvertedSetFunc) &&
                                *visitor->success;
        Insert(visitor, asName,
               PropertyTypeInfo(visitor->owner->sName, asName, propType, apProp->ePermissions, index,
                                apProp->uiUserFlags, apProp->sDocString, pconvertedGetFunc,
                                pconvertedSetFunc));
    }
    else
    {
        visitor->Report<BSScript_Internal_CachedErrorMessageImpl_lambda_d95749bd_vftable>(asName);
    }
    return BSContainer::Continue;
}
