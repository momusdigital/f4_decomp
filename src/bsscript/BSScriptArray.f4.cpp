// Functions of bsscript/BSScriptArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <utility>
#include "BSIntrusiveRefCounted.h"
#include "shared/BSStorage.h"

// @f4 0x1427180c0  bsscript/BSScriptArray.cpp:39
namespace ns_BSScript_Array_CastToString {

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t aSize, size_t aAlignment);
        ~AutoScrapBuffer();

        void* pBuffer;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t aIndex) const { return static_cast<const T*>(this->data)[aIndex]; }
};

namespace BSScript {

class TypeInfo {
public:
    uint64_t uiRawType;   // field name guessed
};

class Variable {
public:
    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abQuoteStrings, bool abObjectHandleOnly) const;   // third flag name guessed

    TypeInfo VarType;
    uint64_t uiValue;
};

class Array : public BSIntrusiveRefCounted {
public:
    void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const;

    TypeInfo ElementType;
    mutable BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
};

}

extern const char sseperatorC[];   // sseperatorC
extern const char sellipsisC[];   // sellipsisC

// src: PC_PDB_2019 0x1427180c0
void BSScript::Array::CastToString(char* asBuffer, unsigned int auiBufferSize, bool abObjectHandleOnly) const
{
    unsigned int uiRemaining = auiBufferSize - 6;
    if (auiBufferSize > uiRemaining) {
        BSAutoLock<BSSpinLock> kLock(ElementsLock);
        asBuffer[0] = '[';
        asBuffer[1] = '\0';
        char* pOut = asBuffer + 1;

        MemoryManager::AutoScrapBuffer elementBufferMemory(auiBufferSize, 8);
        char* pElementBuffer = static_cast<char*>(elementBufferMemory.pBuffer);

        bool bTruncated = false;
        for (uint32_t i = 0; i < ElementsA.QSize() && !bTruncated; ++i) {
            ElementsA[i].CastToString(pElementBuffer, auiBufferSize, true, abObjectHandleOnly);
            uint32_t uiLength = (uint32_t)strlen(pElementBuffer);
            uint32_t uiNeeded = uiLength + (i != 0 ? 2 : 0);
            uint32_t uiLimit = (i == ElementsA.QSize() - 1) ? uiRemaining - 2 : uiRemaining - 7;
            bTruncated = uiNeeded >= uiLimit;
            if (i != 0) {
                strcpy_s(pOut, uiRemaining, sseperatorC);
                uiRemaining -= 2;
                pOut += 2;
            }
            if (!bTruncated) {
                strcpy_s(pOut, uiRemaining, pElementBuffer);
                uiRemaining -= uiLength;
                pOut += uiLength;
            } else {
                strcpy_s(pOut, uiRemaining, sellipsisC);
                uiRemaining -= 3;
                pOut += 3;
            }
        }
        pOut[0] = ']';
        pOut[1] = '\0';
    } else if (auiBufferSize == uiRemaining) {   // as the game tests it; never true for unsigned sizes
        strcpy_s(asBuffer, auiBufferSize, "[...]");
    }
}
}   // namespace ns_BSScript_Array_CastToString

// @f4 0x142718450  bsscript/BSScriptArray.cpp:183
#pragma push_macro("VSLOT")
namespace ns_BSScript_Array_LoadArray {
// BSScript::Array::LoadArray: reads auiElementCount variables from the save storage under the script-array memory
// context. Each element is read into a temporary; if an array is being filled, a good element is copied in (object
// references to the base "ScriptObject" type go through FromObject), and a failed read posts an error naming the
// element (kError). Stops at the first failure and returns whether every read succeeded.
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_abf18b61e9a88b34f8d4407b67f904e0>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_vftable as the vptr (user OK 2026-12-03).

#define VSLOT(n) virtual void VirtualSlot##n();

extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext {
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

namespace BSScript {
class Object;
class IVMSaveLoadInterface;

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class ObjectTypeInfo {
public:
    const BSFixedString& GetName() const { return sName; }

    void* pVtable;           // 00
    unsigned int uiRefCount; // 08
    BSFixedString sName;     // 10
};

class TypeInfo {
public:
    enum RawType { kNone = 0, kObject, kString, kInt, kFloat, kBool, kVar, kStruct };

    TypeInfo() : uiData(0) { eType = 0; }

    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;

    union {
        unsigned int eType;
        unsigned __int64 uiData;
    };
};

class IVirtualMachine;

class Variable {
public:
    Variable() { kValue.p = 0; }
    ~Variable() { Cleanup(); }

    Variable& operator=(const Variable& arOther) {
        Assign(arOther);
        return *this;
    }

    const TypeInfo& GetType() const { return kType; }
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
    void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arObject);
    bool ReadVariable(const BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid);

private:
    void Assign(const Variable& arOther);
    void Cleanup();

    TypeInfo kType;   // 00
    union {
        int i;
        unsigned int u;
        float f;
        bool b;
        void* p;
    } kValue;         // 08
};

class IVirtualMachine {
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60)
    virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);   // +0x1e8

    template <class T>
    void PostErrorToLogger(const T& arFunctor, ErrorLogger::Severity aeSeverity) {
        PostError(Internal::CachedErrorMessageImpl<T>(arFunctor), aeSeverity);
    }
};

class Array {
public:
    static bool LoadArray(Array* apArrayToLoad, unsigned int auiElementCount, const BSStorage& arStorage,
                          const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid);

    unsigned int uiRefCount;                         // 00
    TypeInfo ElementType;                            // 08
    BSSpinLock ElementsLock;                         // 10
    BSTArray<Variable> ElementsA;                    // 18
};
}

extern BSFixedString sBaseObjectNameC_BSScriptArray;   // sBaseObjectNameC
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_vftable[];   // vtable of CachedErrorMessageImpl<lambda_abf18b61e9a88b34f8d4407b67f904e0>

namespace BSScript {
// the read-error lambda's closure: [&aSaveLoadInterface, &apArrayToLoad, &i]
struct LoadArrayErrorClosure {
    LoadArrayErrorClosure(const IVMSaveLoadInterface& arInterface, Array*& arpArray, unsigned int& arIndex)
        : aSaveLoadInterface(arInterface), apArrayToLoad(arpArray), i(arIndex) {}
    static const void* const* Vtable() { return BSScript_Internal_CachedErrorMessageImpl_lambda_abf18b61_vftable; }

    const IVMSaveLoadInterface& aSaveLoadInterface;
    Array*& apArrayToLoad;
    unsigned int& i;
};
}

// src: PC_PDB_2019 0x142718450
bool BSScript::Array::LoadArray(Array* apArrayToLoad, unsigned int auiElementCount, const BSStorage& arStorage,
                                const IVMSaveLoadInterface& aSaveLoadInterface, IVirtualMachine& arVM, bool& arbDataValid) {
    AutoMemContext kContext(0x14);
    bool bResult = true;
    for (unsigned int uicurElement = 0; bResult && uicurElement < auiElementCount; ++uicurElement) {
        Variable variableRead;
        bResult = variableRead.ReadVariable(arStorage, aSaveLoadInterface, arVM, arbDataValid);
        if (apArrayToLoad) {
            if (bResult) {
                Variable& rDest = apArrayToLoad->ElementsA[uicurElement];
                if (variableRead.GetType().GetRawType() == TypeInfo::kObject && variableRead.GetType().GetObjectTypeInfo()->GetName() == sBaseObjectNameC_BSScriptArray)
                    rDest.FromObject(variableRead.AsObjectReference());
                else
                    rDest = variableRead;
            } else {
                arVM.PostErrorToLogger(LoadArrayErrorClosure(aSaveLoadInterface, apArrayToLoad, uicurElement), ErrorLogger::kError);
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSScript_Array_LoadArray
#pragma pop_macro("VSLOT")

// @f4 0x142718610  bsscript/BSScriptArray.cpp:22
namespace ns_BSScript_Array_ctor {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
// BSTArrayBase::InitialReserve  src: f4decomp_symbols.json
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A count of references kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

namespace BSScript {

// The type of a script value.  src: PC_PDB_2019 BSScript::TypeInfo
class TypeInfo {
public:
    enum RawType {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct,
        kNoneArray = 11,
        kObjectArray,
        kStringArray,
        kIntArray,
        kFloatArray,
        kBoolArray,
        kVarArray
    };

    static const uint64_t uiComplexTypeIsArrayFlagC = 1;

    TypeInfo(RawType aType)
    {
        uData.uiRawType = 0;
        uData.eRawType = aType;
    }
    TypeInfo(const TypeInfo& aType) : uData(aType.uData) {}

    uint32_t GetRawType() const { return static_cast<uint32_t>(uData.uiRawType); }
    bool IsComplex() const { return GetRawType() >= 0x12; }
    bool IsArray() const
    {
        uint32_t type = GetRawType();
        return (type >= kNoneArray && type <= kVarArray) || (IsComplex() && (uData.uiRawType & uiComplexTypeIsArrayFlagC));
    }

    union Data {
        RawType eRawType;
        uint64_t uiRawType;
    } uData;
};

// A script value.  src: PC_PDB_2019 BSScript::Variable
class Variable {
public:
    Variable() : VarType(TypeInfo::kNone), uiValue(0) {}
    explicit Variable(const TypeInfo& aType) : VarType(aType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void Swap(Variable& aOther)
    {
        TypeInfo type(VarType);
        VarType = aOther.VarType;
        aOther.VarType = type;
        uint64_t value = uiValue;
        uiValue = aOther.uiValue;
        aOther.uiValue = value;
    }

private:
    void Cleanup();

public:
    TypeInfo VarType;
    uint64_t uiValue;
};

// A BSTArray<Variable>.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_Array {
public:
    Unknown_Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(Variable));
    }

    void Push(Variable& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Variable));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        Variable* slot = static_cast<Variable*>(allocator.data) + index;
        if (slot) {
            Variable* added = new (slot) Variable();
            item.Swap(*added);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The element type of an array type; any other type unchanged.
inline TypeInfo ElementTypeOf(const TypeInfo& aType)
{
    TypeInfo result(aType);
    if (result.IsArray()) {
        if (result.IsComplex()) {
            result.uData.uiRawType &= ~TypeInfo::uiComplexTypeIsArrayFlagC;
        } else {
            uint32_t type = result.GetRawType();
            if (type >= TypeInfo::kNoneArray && type <= TypeInfo::kVarArray) {
                type -= 10;
            }
            result.uData.eRawType = static_cast<TypeInfo::RawType>(type);
        }
    }
    return result;
}

// A BSSpinLock that starts unlocked.
struct Unknown_Lock : BSSpinLock {
    Unknown_Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// A script array.  src: PC_PDB_2019 BSScript::Array
class Array : public BSIntrusiveRefCounted {
private:
    Array(const TypeInfo& aType, unsigned int auiElementCount);

public:
    TypeInfo ElementType;
    Unknown_Lock ElementsLock;
    Unknown_Array ElementsA;
};

// Makes an array of auiElementCount values of the element type of aType (aType itself when it is not an array type).
// src: PC_PDB_2019 0x142718610
Array::Array(const TypeInfo& aType, unsigned int auiElementCount) : ElementType(ElementTypeOf(aType))
{
    ElementsA.Reserve(auiElementCount);
    for (unsigned int i = 0; i < auiElementCount; ++i) {
        Variable element(aType);
        ElementsA.Push(element);
    }
}

}
}   // namespace ns_BSScript_Array_ctor

// @f4 0x1427189c0  bsscript/BSScriptArray.cpp:271
namespace ns_BSScript_Array_DumpToLogIfObjIs {
extern "C" {
    extern void* std_Func_impl_vftable_lambda_2f5407eb;
    extern int MemoryManager_Instance_uiinitFence;
    extern uint64_t MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
    void* MemoryManager_GetThreadScrapHeap(uint64_t* heap);
}

void* ScrapHeap_Allocate(void* scrapHeap, uint32_t size, uint32_t alignment);

struct FunctorImpl {
    void** vtable;
    uint32_t* index;
    void* callback;
};

struct ThreadScrapFunction {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* impl;
};

struct Variable {
    uint64_t unk00;
    uint64_t unk08;
    void BSScript_Variable_DumpToLogIfObjIs(void* logger, void* condFunc, ThreadScrapFunction& reportFunc);
};

struct TypeInfo {
    uint64_t unk00;
    uint32_t BSScript_TypeInfo_GetRawType() const;
};

struct Array {
    uint64_t unk00;
    TypeInfo ElementType;
    BSSpinLock lock;
    Variable* ElementsA_pBuffer;
    uint64_t unk20;
    uint32_t ElementsA_iSize;
    uint32_t unk2c;
    void DumpToLogIfObjIs(void* logger, void* condFunc, void* reportFunc);
};

void Array::DumpToLogIfObjIs(void* arLogger, void* aPredicate, void* aNameGenerator)
{
    uint32_t curVar = 0;
    uint32_t type = ElementType.BSScript_TypeInfo_GetRawType();
    if (type != 1 && type != 6 && type != 7)
        return;

    curVar = 0;
    FunctorImpl lambda;
    lambda.index = &curVar;
    lambda.callback = aNameGenerator;
    BSAutoLock<BSSpinLock> autoLock(lock);
    for (; curVar < ElementsA_iSize; ++curVar)
    {
        lambda.vtable = (void**)&std_Func_impl_vftable_lambda_2f5407eb;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* scrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        FunctorImpl* impl = (FunctorImpl*)ScrapHeap_Allocate(scrapHeap, 0x20, 8);
        if (impl)
            *impl = lambda;
        else
            impl = 0;
        ThreadScrapFunction func;
        func.impl = impl;
        ElementsA_pBuffer[curVar].BSScript_Variable_DumpToLogIfObjIs(arLogger, aPredicate, func);
        FunctorImpl* held = (FunctorImpl*)func.impl;
        if (held)
            ((void (__cdecl *)(void*, bool))held->vtable[4])(held, held != (void*)&func);
    }
}
}   // namespace ns_BSScript_Array_DumpToLogIfObjIs

// @f4 0x142719620  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Add_BSScriptArray {
namespace BSScript {
    class IComplexType;

    // The type of a script value: a basic type code or a pointer to a complex type.
    class TypeInfo {
    public:
        enum RawType {
            kNone = 0
        };

        union TypeData {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        };

        TypeInfo() { uData.pComplexTypeInfo = 0; }

        void SetNone() { uData.eRawType = kNone; }
        void Swap(TypeInfo& arOther) { std::swap(arOther.uData, uData); }

        TypeData uData;
    };

    // A script value.
    class Variable {
    public:
        // Starts as an empty value, then takes the other value's type and data and leaves it empty.
        Variable(Variable&& arOther)
        {
            VarType.SetNone();
            uiValue = 0;
            VarType.Swap(arOther.VarType);
            std::swap(arOther.uiValue, uiValue);
        }

        TypeInfo VarType;
        uint64_t uiValue;
    };
}

extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator functor for the length of one call. When it goes out of scope the functor's destructor
// leaves the table of its base class (BSTArrayBase::IAllocatorFunctor, at BSTArrayBase_IAllocatorFunctor_vftable) in the object.
template <class Allocator>
struct BSTArrayAllocatorFunctorScope {
    BSTArrayAllocatorFunctorScope(Allocator* allocator) : functor(allocator) {}
    ~BSTArrayAllocatorFunctorScope() { *reinterpret_cast<const void* const**>(&functor) = BSTArrayBase_IAllocatorFunctor_vftable; }

    BSTArrayAllocatorFunctor<Allocator> functor;
};

// The engine's dynamic array.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(T&& amValue);

    T* GetData() { return static_cast<T*>(data); }

    // Makes room for one more element and returns its index.
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctorScope<Allocator> scope(this);
        unsigned int uiIndex = capacity;
        uiIndex = BSTArrayBase::AddUninitialized(scope.functor, uiIndex, sizeof(T));
        return uiIndex;
    }
};

// src: PC_PDB_2019 0x142719620
template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(T&& amValue)
{
    const unsigned int uiIndex = AddUninitialized();
    new (GetData() + uiIndex) T(std::move(amValue));
    return uiIndex;
}

template unsigned int BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Add(BSScript::Variable&&);
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Add_BSScriptArray
