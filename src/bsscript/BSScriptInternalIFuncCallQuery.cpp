// Functions of bsscript/BSScriptInternalIFuncCallQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <memory>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x142794870  bsscript/BSScriptInternalIFuncCallQuery.cpp:46
namespace ns_BSScript_Internal_IFuncCallQuery_WriteQuery {
class BSFixedString;
extern "C" void BSFixedString_dtor(BSFixedString*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
extern "C" void BSTArrayBase_dtor(BSTArrayBase*);

// src: PC_PDB_2019, WriteQuery callees
class BSFixedString
{
public:
    BSFixedString();

    static const BSFixedString& QEmptyString();

private:
    const char* data;
};

// src: PC_PDB_2019, BSStorage layout
class BSIntrusiveRefCounted
{
public:
    long refCount;
};

// src: PC_PDB_2019, PrepareStreamBuffer signature and BSStorage layout
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };

    class StreamBuffer
    {
    public:
        unsigned char* begin; // src: reasoned name, stream buffer start
        unsigned char* end; // src: reasoned name, stream buffer limit
        unsigned char* cursor; // src: reasoned name, current write position

        void Write(uint64_t size, const void* bytes)
        {
            memcpy(cursor, bytes, size);
            cursor += size;
        }
    };
}

// src: PC_PDB_2019, WriteQuery parameter layout
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual void StorageSlot1() = 0;
    virtual void StorageSlot2() = 0;
    virtual void StorageSlot3() = 0;
    virtual void StorageSlot4() = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* data) = 0; // src: reasoned name, writes raw bytes

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        return HasStreamBuffer() ? WriteBuffered(value) :
            Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

private:
    bool HasStreamBuffer() const
    {
        return UseStreamBuffer && upStreamBuffer;
    }

    template <class T>
    BSStorageDefs::ErrorCode WriteBuffered(const T& value)
    {
        BSStorageDefs::ErrorCode error = PrepareStreamBuffer(sizeof(T));
        if (error != BSStorageDefs::kSuccess)
            return error;

        upStreamBuffer->Write(sizeof(T), &value);
        return BSStorageDefs::kSuccess;
    }

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

// src: reasoned name, initializes the scrap allocator's fields before the array base
class ScrapArrayStorage : public BSScrapArrayAllocator
{
protected:
    ScrapArrayStorage()
    {
        heap = 0;
        data = 0;
        capacity = 0;
    }
};

// src: PC_PDB_2019, WriteQuery and array callee layouts
template <class T>
class BSScrapArray : public ScrapArrayStorage, public BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }

    void Destroy()
    {
        T* element = static_cast<T*>(data);
        if (element)
        {
            if (size != 0)
            {
                size_t remaining = size;
                do
                {
                    element->Destroy();
                    ++element;
                }
                while (--remaining != 0);
            }

            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    uint32_t GetSize() const { return size; } // src: reasoned name, array element count
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

template <class T> class BSTSmartPointer;

namespace BSScript
{
    class IVMSaveLoadInterface;

    // src: PC_PDB_2019, WriteVariable and Cleanup
    class Variable
    {
    public:
        Variable() : type(), value() {}
        void Destroy() { Cleanup(); }

        bool WriteVariable(BSStorage& storage, const IVMSaveLoadInterface& saveLoadInterface) const;

    private:
        // src: reasoned name, the type can be represented by an enum or a type pointer
        union Type
        {
            Type() : objectType(0) { rawType = 0; }
            const void* objectType;
            uint32_t rawType;
        };

        void Cleanup();

        Type type;
        uint64_t value;
    };

    // src: reasoned name, script object type with an interned name
    class ObjectTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        virtual ~ObjectTypeInfo();
        BSFixedString name;
    };

    namespace Internal
    {
        // src: PC_PDB_2019, WriteString callee
        class WritableStringTable
        {
        public:
            bool WriteString(BSStorage& storage, const BSFixedString& text) const;
        };
    }

    // src: PC_PDB_2019, WriteQuery parameter layout
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void SaveLoadSlot1() = 0;
        virtual void SaveLoadSlot2() = 0;
        virtual void SaveLoadSlot3() = 0;
        virtual void SaveLoadSlot4() = 0;
        virtual void SaveLoadSlot5() = 0;
        virtual void SaveLoadSlot6() = 0;
        virtual void SaveLoadSlot7() = 0;
        virtual void SaveLoadSlot8() = 0;
        virtual void SaveLoadSlot9() = 0;
        virtual void SaveLoadSlot10() = 0;
        virtual void SaveLoadSlot11() = 0;
        virtual void SaveLoadSlot12() = 0;
        virtual void SaveLoadSlot13() = 0;
        virtual void SaveLoadSlot14() = 0;
        virtual void SaveLoadSlot15() = 0;
        virtual void SaveLoadSlot16() = 0;
        virtual void SaveLoadSlot17() = 0;
        virtual void SaveLoadSlot18() = 0;
        virtual const Internal::WritableStringTable& GetWritableStringTable() const = 0; // src: reasoned name, supplies the table used for writes
    };

    namespace Internal
    {
        // src: PC_PDB_2019, WriteQuery owner layout
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            virtual ~IFuncCallQuery();
            bool WriteQuery(BSStorage& arkStorage, const IVMSaveLoadInterface& akSaveLoadInterface) const;

        private:
            enum CallType { kDefaultCall }; // src: reasoned name, serialized call kind

            virtual bool GetCallInfo(CallType& callType, BSTSmartPointer<ObjectTypeInfo>& objectType,
                                     BSFixedString& funcName, Variable& self,
                                     BSScrapArray<Variable>& args) const = 0; // src: reasoned name, outputs the call to serialize
        };
    }
}

// src: reasoned name, ownership through the pointee's reference count
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pointer(0) {}

    void Release()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    operator bool() const { return pointer != 0; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 0x142794870
bool BSScript::Internal::IFuncCallQuery::WriteQuery(
    BSStorage& arkStorage, const BSScript::IVMSaveLoadInterface& akSaveLoadInterface) const
{
    CallType ecallType = kDefaultCall;
    BSTSmartPointer<ObjectTypeInfo> pobjType;
    BSFixedString sfuncName;
    Variable kself;
    BSScrapArray<Variable> kargs;
    const WritableStringTable& stringTable = akSaveLoadInterface.GetWritableStringTable();

    bool success = GetCallInfo(ecallType, pobjType, sfuncName, kself, kargs);
    success = success && arkStorage.Write(static_cast<uint8_t>(ecallType)) == BSStorageDefs::kSuccess;

    if (pobjType)
        success = success && stringTable.WriteString(arkStorage, pobjType->name);
    else
        success = success && stringTable.WriteString(arkStorage, BSFixedString::QEmptyString());

    success = success && stringTable.WriteString(arkStorage, sfuncName);
    success = success && kself.WriteVariable(arkStorage, akSaveLoadInterface);
    success = success && arkStorage.Write(kargs.GetSize()) == BSStorageDefs::kSuccess;

    for (uint32_t index = 0; index < kargs.GetSize() && success; ++index)
        success = kargs[index].WriteVariable(arkStorage, akSaveLoadInterface);

    // Q14: Release query temporaries explicitly in reverse construction order.
    kargs.Destroy();
    kself.Destroy();
    BSFixedString_dtor(&sfuncName);
    pobjType.Release();
    return success;
}
}   // namespace ns_BSScript_Internal_IFuncCallQuery_WriteQuery

// @f4 0x142794f50  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSScript_Variable_ctor_BSScriptInternalIFuncCallQuery {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSScript::Variable>: a BSTArray<BSScript::Variable, BSScrapArrayAllocator>.
class BSScript_VariableScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_VariableScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_VariableScrapArray* BSScript_VariableScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BSScript::Variable) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSScript_Variable_ctor_BSScriptInternalIFuncCallQuery

// @f4 0x142794fc0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_ctor_BSScriptInternalIFuncCallQuery {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
class BSScript_VariableScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_VariableScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_VariableScrapBSTArray* BSScript_VariableScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 16  /* sizeof(BSScript::Variable) */);
    return this;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_ctor_BSScriptInternalIFuncCallQuery

// @f4 0x142b493d0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalIFuncCallQuery {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptInternalIFuncCallQuery;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalIFuncCallQuery();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalIFuncCallQuery()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptInternalIFuncCallQuery, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalIFuncCallQuery);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalIFuncCallQuery

// @f4 0x142b49400  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalIFuncCallQuery {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptInternalIFuncCallQuery[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalIFuncCallQuery();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalIFuncCallQuery()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptInternalIFuncCallQuery, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalIFuncCallQuery);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalIFuncCallQuery

// @f4 0x142b49430  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalIFuncCallQuery {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptInternalIFuncCallQuery;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalIFuncCallQuery();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptInternalIFuncCallQuery()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptInternalIFuncCallQuery, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalIFuncCallQuery);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalIFuncCallQuery

// @f4 0x142b49460  bsscript/bsscriptconstants.h:44
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptInternalIFuncCallQuery;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalIFuncCallQuery();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptInternalIFuncCallQuery()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptInternalIFuncCallQuery, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalIFuncCallQuery);
}

// @f4 0x142b49490  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery

// @f4 0x142c07c80
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalIFuncCallQuery {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptInternalIFuncCallQuery;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalIFuncCallQuery() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptInternalIFuncCallQuery); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalIFuncCallQuery

// @f4 0x142c07c90
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalIFuncCallQuery {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptInternalIFuncCallQuery;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalIFuncCallQuery() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptInternalIFuncCallQuery); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalIFuncCallQuery

// @f4 0x142c07ca0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptInternalIFuncCallQuery;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalIFuncCallQuery() { BSFixedString_dtor(&sSelfVarNameC_BSScriptInternalIFuncCallQuery); }

// @f4 0x142c07cb0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalIFuncCallQuery {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptInternalIFuncCallQuery;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalIFuncCallQuery() { BSFixedString_dtor(&sStateVarNameC_BSScriptInternalIFuncCallQuery); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalIFuncCallQuery

// @f4 0x142c07cc0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalIFuncCallQuery
