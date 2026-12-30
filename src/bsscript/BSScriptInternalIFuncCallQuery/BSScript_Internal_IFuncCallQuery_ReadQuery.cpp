#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* pData;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const unsigned char str_empty[];
extern __declspec(thread) int32_t etMemContextS;

void BSFixedString_ctor_char(BSFixedString* self, const char* text);
void atexit_atonexit(void (*func)(void));
void atexit_BSFixedString_QEmptyString_empty();
void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor(void* dest, const void* src);

struct BSTSmartPointerIntrusiveRefCount;

class BSStorage
{
public:
    virtual void unk00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual uint32_t Read(uint32_t size, void* out) const;
};

namespace BSScript
{
    class IVirtualMachine;
    class IVMSaveLoadInterface;

    namespace Internal
    {
        class ReadableStringTable;
        class IFuncCallQuery;
    }
}

template <class T, class P>
class BSTSmartPointer
{
public:
    BSTSmartPointer() {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr)
    {
        if (other.ptr)
            _InterlockedIncrement(&other.ptr->refCount);
    }
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->Release(1);
    }

    T* ptr;
};

namespace BSScript
{
    class Variable
    {
    public:
        Variable() : raw(0), value(0) { type = 0; }
        Variable(const Variable& other) : raw(0), value(0) { type = 0; Assign(other); }
        ~Variable() { Cleanup(); }

    private:
        void Assign(const Variable& other);
    public:
        void Cleanup();
        bool ReadVariable(const BSStorage& storage, const IVMSaveLoadInterface& saveLoad, IVirtualMachine& vm, bool& valid);

        union { uint64_t raw; uint32_t type; };
        uint64_t value;
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual void unk00();
        virtual void GetSize();
        virtual void GetPosition();
        virtual void Seek();
        virtual void unk20();
        virtual void unk28();
        virtual void unk30();
        virtual void unk38();
        virtual void unk40();
        virtual void unk48();
        virtual void unk50();
        virtual void unk58();
        virtual void unk60();
        virtual void unk68();
        virtual void unk70();
        virtual void unk78();
        virtual void unk80();
        virtual void unk88();
        virtual void unk90();
        virtual void unk98();
        virtual void unka0();
        virtual Internal::ReadableStringTable* GetStringTable() const;
    };

    class IVirtualMachine
    {
    public:
        virtual void unk00();
        virtual void GetSize();
        virtual void GetPosition();
        virtual void Seek();
        virtual void unk20();
        virtual void unk28();
        virtual void unk30();
        virtual void unk38();
        virtual bool Resolve(const BSFixedString& name, BSTSmartPointer<Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& result);
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(); }

    void Clear()
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }

    void Reserve(uint32_t count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        InitialReserve(functor, count, sizeof(T));
    }

    void Push(const T& item)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            index = AddUninitialized(functor, this->capacity, sizeof(T));
        }
        if (index != 0xFFFFFFFF) {
            T* slot = static_cast<T*>(this->data) + index;
            if (slot)
                new (slot) T(item);
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class VariableHeapArray
{
public:
    VariableHeapArray(const BSScrapArray<BSScript::Variable>& src) { BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor(this, &src); }

    void* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

namespace BSScript
{
    namespace Internal
    {
        class ReadableStringTable
        {
        public:
            bool ReadString(const BSStorage& storage, BSFixedString& text) const;
        };

        class IFuncCallQuery
        {
        public:
            IFuncCallQuery() : refCount(0) {}
            virtual void Release(uint32_t flags);

            static bool ReadQuery(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, bool& arbDataValid, BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& arkNewQuery);

            long refCount;
        };

        class RawFuncCallQuery : public IFuncCallQuery
        {
        public:
            RawFuncCallQuery(uint32_t akind, const BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& apObjType, const BSFixedString& afuncName, const Variable& acurArg, const BSScrapArray<Variable>& aargs)
                : kind(akind), pObjType(apObjType), funcName(afuncName), curArg(acurArg), args(aargs)
            {
            }
            virtual void Release(uint32_t flags);

            uint32_t kind;
            BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pObjType;
            BSFixedString funcName;
            Variable curArg;
            VariableHeapArray args;
        };
    }
}

class AutoMemContext
{
public:
    AutoMemContext(int32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    int32_t previous;
};

// src: PC_PDB_2019 0x142794af0
bool BSScript::Internal::IFuncCallQuery::ReadQuery(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, bool& arbDataValid, BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& arkNewQuery)
{
    AutoMemContext context(0x12);

    IFuncCallQuery* old = arkNewQuery.ptr;
    if (old) {
        arkNewQuery.ptr = 0;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->Release(1);
    }

    uint8_t type;
    uint8_t decoded = 0;
    bool validType = akStorage.Read(1, &type) == 0 && (decoded = type) < 4;
    uint32_t kind = decoded;

    ReadableStringTable* table = akSaveLoadInterface.GetStringTable();
    BSFixedString sobjTypeName;
    BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pobjType;
    pobjType.ptr = 0;
    bool readFuncName = validType && table->ReadString(akStorage, sobjTypeName);

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, (const char*)str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    if (sobjTypeName.pData != BSFixedString_QEmptyString_empty.pData) {
        bool resolved = arkVM.Resolve(sobjTypeName, pobjType);
        arbDataValid = resolved && pobjType.ptr != 0 && arbDataValid;
    } else {
        IFuncCallQuery* obj = pobjType.ptr;
        if (obj) {
            pobjType.ptr = 0;
            if (_InterlockedExchangeAdd(&obj->refCount, -1) - 1 == 0)
                obj->Release(1);
        }
    }

    BSFixedString sfuncName;
    bool readObjType = readFuncName && table->ReadString(akStorage, sfuncName);

    BSScript::Variable kself;
    bool readArg = readObjType && kself.ReadVariable(akStorage, akSaveLoadInterface, arkVM, arbDataValid);

    uint32_t argCount = 0;
    uint32_t serialized;
    bool hasData;
    if (readArg && akStorage.Read(4, &serialized) == 0) {
        argCount = serialized;
        hasData = true;
    } else {
        hasData = false;
    }

    BSScrapArray<BSScript::Variable> kargs;
    kargs.Reserve(argCount);

    BSScript::Variable kcurArg;
    for (uint32_t i = 0; i < argCount; ++i) {
        if (!hasData)
            break;
        hasData = kcurArg.ReadVariable(akStorage, akSaveLoadInterface, arkVM, arbDataValid);
        kargs.Push(kcurArg);
    }

    if (hasData) {
        void* memory = MemoryManager::Instance().Allocate(sizeof(RawFuncCallQuery), 0, false);
        RawFuncCallQuery* newQuery = memory ? new (memory) RawFuncCallQuery(kind, pobjType, sfuncName, kself, kargs) : 0;

        IFuncCallQuery* prev = arkNewQuery.ptr;
        if (newQuery != prev) {
            if (newQuery)
                _InterlockedIncrement(&newQuery->refCount);
            arkNewQuery.ptr = newQuery;
            if (prev && _InterlockedDecrement(&prev->refCount) == 0)
                prev->Release(1);
        }
    }

    return hasData;
}
