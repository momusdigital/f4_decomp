#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"

inline void ourFree(void* aPtr) {
    MemoryManager::Instance().Deallocate(aPtr, false);
}

inline void operator delete(void* aPtr) {
    if (aPtr) {
        ourFree(aPtr);
    }
}

inline long BSAtomicIncrement(volatile long& arValue) {
    return _InterlockedIncrement(&arValue);
}

inline long BSAtomicDecrement(volatile long& arValue) {
    return _InterlockedDecrement(&arValue);
}

inline int BSmemcpy(void* apDest, size_t aDestSize, const void* apSrc, size_t aCount) {
    return memcpy_s(apDest, aDestSize, apSrc, aCount);
}

class BSIntrusiveRefCounted {
public:
    void IncRef() { BSAtomicIncrement(uiRefCount); }
    uint32_t DecRef() { return static_cast<uint32_t>(BSAtomicDecrement(uiRefCount)); }

    volatile long uiRefCount;
};


extern __declspec(thread) uint32_t etMemContextS;

enum MEM_CONTEXT {
    MC_VM_OBJECT = 0x14
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT aeMemContext) : iOldMemContext(static_cast<MEM_CONTEXT>(etMemContextS)) {
        etMemContextS = aeMemContext;
    }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

extern "C" {
extern void* const BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_vftable[];
extern void* const BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_vftable[];
extern void* const BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_vftable[];
extern void* const BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_vftable[];
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    operator const char*() const { return QString(); }

    const char* data;
};

namespace BSStorageDefs {
enum ErrorCode {
    NONE = 0,
    FAILED = 1,
    NOTSUPPORTED = 2
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t aOffset, uint32_t aMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t aSize, unsigned char* aBuf) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t aSize, const unsigned char* aBuf);

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arkValue) const {
        __declspec(align(8)) unsigned char ucbytes[sizeof(T)];
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), ucbytes);
        if (eError == BSStorageDefs::NONE) {
            arkValue = *reinterpret_cast<T*>(ucbytes);
        }
        return eError;
    }
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& aCRC, uint32_t aData, uint32_t aSeed);
void GenerateCRC(uint32_t& aCRC, uint64_t aData, uint32_t aSeed);

template <class T>
inline uint32_t CRC(const T& aData, uint32_t aSeed, BSIntToType<4>) {
    uint32_t crc;
    GenerateCRC(crc, aData, aSeed);
    return crc;
}

template <class T>
inline uint32_t CRC(const T& aData, uint32_t aSeed, BSIntToType<8>) {
    uint32_t crc;
    GenerateCRC(crc, aData, aSeed);
    return crc;
}

template <class T>
inline uint32_t CRC(const T& aData, uint32_t aSeed = 0) {
    return CRC(aData, aSeed, BSIntToType<sizeof(T)>());
}
}

class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();
    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAlloc() {}
    ~BSTObjectArenaScrapAlloc() {}
    void* Allocate(uint32_t aSize) const;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* aPtr) {
        if (aPtr) {
            aPtr->IncRef();
        }
    }
    static void Release(T* aPtr) {
        if (aPtr && aPtr->DecRef() == 0) {
            delete aPtr;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    typedef void (*SafeBoolType)();
    static void SafeBoolTrue() {}

    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(T* aPtr) : ptr(aPtr) {
        RefManager<T>::Acquire(aPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : ptr(aRhs.ptr) {
        RefManager<T>::Acquire(aRhs.ptr);
    }
    ~BSTSmartPointer() {
        RefManager<T>::Release(ptr);
    }
    const BSTSmartPointer& operator=(T* aPtr) {
        if (aPtr != ptr) {
            T* pOld = ptr;
            RefManager<T>::Acquire(aPtr);
            ptr = aPtr;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs) {
        if (aRhs.ptr != ptr) {
            T* pOld = ptr;
            T* pNew = aRhs.ptr;
            RefManager<T>::Acquire(pNew);
            ptr = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    bool operator!() const { return ptr == 0; }
    operator SafeBoolType() const { return (!*this) ? 0 : &SafeBoolTrue; }
    bool operator==(const T* aPtr) const { return ptr == aPtr; }
    bool operator!=(const T* aPtr) const { return !(*this == aPtr); }
    bool operator==(const BSTSmartPointer& aRhs) const { return ptr == aRhs.ptr; }
    bool operator<=(const BSTSmartPointer& aRhs) const { return ptr <= aRhs.ptr; }

    T* ptr;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() {
        Clear();
    }

    uint32_t Add(const T& aItem) {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Alloc>(this), this->QAllocSize(), sizeof(T));
        if (index != 0xFFFFFFFFu) {
            new (static_cast<T*>(this->QBuffer()) + index) T(aItem);
        }
        return index;
    }

    void Clear() {
        if (this->QBuffer()) {
            DestructItems(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }

private:
    void DestructItems(uint32_t aStart, uint32_t aCount) {
        T* items = static_cast<T*>(this->QBuffer());
        for (uint32_t i = aStart; i < aStart + aCount; ++i) {
            items[i].~T();
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    ~BSScrapArray() {}
};

namespace BSScript {

struct ErrorLogger {
    enum Severity {
        ERR_INFO = 0,
        ERR_WARNING = 1,
        ERR_ERROR = 2
    };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {
// A message built on demand by a closure. The game's closures are lambdas, and source cannot spell the name of a lambda's
// class (<lambda_7d3df9f885eea772d0b9a7fa8e04bd8a> and so on), so each closure names the table of its message class by
// address, and this base stores it where the constructor of CachedErrorMessageImpl<lambda> stores its own.
class ClosureErrorMessage : public ICachedErrorMessage {
protected:
    explicit ClosureErrorMessage(void* const* apMessageTable) {
        // Q14: written by hand, in place of the store the compiler emits for a class whose name can be spelled
        *reinterpret_cast<void* const**>(this) = apMessageTable;
    }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public ClosureErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : ClosureErrorMessage(T::QMessageTable()), Message(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    T Message;
    BSFixedString sCachedValue;
};

template <>
class CachedErrorMessageImpl<const char*> : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(const char* aMessage) : Message(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    const char* Message;
    BSFixedString sCachedValue;
};

template <class Capture, void* const* MessageTable>
struct MessageClosure {
    explicit MessageClosure(const Capture& arCapture) : rCapture(arCapture) {}
    static void* const* QMessageTable() { return MessageTable; }
    const Capture& rCapture;
};
}

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
    uint32_t uiPad;
    BSFixedString sName;

    const BSFixedString& QName() const { return sName; }
    uint32_t GetVariableCount() const;
};

class Stack;

namespace Internal {
class VirtualMachine;
}

struct IObjectHandlePolicy;

class Object {
public:
    ~Object();
    uint64_t GetHandle() const;
    void IncRef();
    uint32_t DecRef();
    bool GetBoundToCObject() const;

    static void* operator new(size_t aSize, uint32_t auiVariableCount) {
        return MemoryManager::Instance().Allocate((auiVariableCount + uint64_t(3)) * sizeof(uint64_t) * 2, 0, false);
    }
    static void operator delete(void* aPtr, uint32_t) { operator delete(aPtr); }
    static void operator delete(void* aPtr) {
        if (aPtr) {
            ourFree(aPtr);
        }
    }

private:
    friend class Internal::VirtualMachine;
    Object(const BSTSmartPointer<ObjectTypeInfo>& aspType, IObjectHandlePolicy& arHandlePolicy, uint32_t auiPropsToInit);
    void Construct();
    void UnlockForRunning(Stack* aStack);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class IComplexType;

class TypeInfo {
public:
    enum RawType {
        kRawTypeNone = 0
    };

    TypeInfo() { MakeNone(); }
    void MakeNone() {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = kRawTypeNone;
    }

    union {
        RawType eRawType;
        IComplexType* pComplexTypeInfo;
    } uData;
};

class Variable {
public:
    Variable() : VarType(), uiValue(0) {}
    ~Variable() { Cleanup(); }
    const BSTSmartPointer<Object>& AsObjectReference() const;
    void Cleanup();

    TypeInfo VarType;
    uint64_t uiValue;
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<const BSTSmartPointer<Object>&> {
    static const BSTSmartPointer<Object>& ExtractFromVariable(const Variable& aVar) {
        return aVar.AsObjectReference();
    }
};

struct StackFrame {
    StackFrame* QPreviousFrame() const { return pPreviousFrame; }
    Variable& QSelf() { return kSelf; }

    void* pParent;
    StackFrame* pPreviousFrame;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Variable kSelf;
};

class Stack : public BSIntrusiveRefCounted {
public:
    ~Stack();
    bool PopFrame();
    StackFrame* QTopFrame() const { return pTop; }
    uint32_t QStackID() const { return uiStackID; }

    static void operator delete(void*, void*) {}
    static void operator delete(void* aPtr) {
        if (aPtr) {
            ourFree(aPtr);
        }
    }

    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    StackFrame* pTop;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint32_t uiStackID;
};

struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual uint16_t GetHandleVersion() const;
    virtual bool WriteHandle(BSStorage& aStorage, uint64_t aHandle) const;
    virtual bool ReadHandle(const BSStorage& aStorage, uint64_t& aOutHandle) const;
    virtual bool ReadHandleNoRemap(const BSStorage& aStorage, uint64_t& aOutHandle) const;
};

struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t aTypeID, uint64_t aHandle) const;
    virtual bool GetHandleType(uint64_t aHandle, uint32_t& aOutTypeID) const;
    virtual bool IsHandleLoaded(uint64_t aHandle) const;
    virtual bool IsHandleObjectAvailable(uint64_t aHandle) const;
    virtual bool ShouldAttemptToCleanHandle(uint64_t aHandle) const;
    virtual uint64_t EmptyHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t aTypeID, const void* aObj) const;
    virtual bool HasParent(uint64_t aHandle) const;
    virtual uint64_t GetParentHandle(uint64_t aHandle) const;
    virtual uint64_t GetHandleScriptsMovedFrom(uint64_t aHandle) const;
    virtual uint64_t GetSaveRemappedHandle(uint64_t aHandle) const;
};

class ObjectBindPolicy {
public:
    void BindObject(const BSTSmartPointer<Object>& aObj, uint64_t aHandle);
    void HandleLoadedBinding(const BSTSmartPointer<Object>& aObj, uint64_t aHandle, bool aHasBaseData);
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual bool GetScriptObjectType(uint32_t aTypeID, BSTSmartPointer<ObjectTypeInfo>& aOutType);
    virtual bool GetScriptObjectType(const BSFixedString& aTypeName, BSTSmartPointer<ObjectTypeInfo>& aOutType);
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual bool CreateObject(const BSFixedString& aTypeName, BSTSmartPointer<Object>& aOutObj);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& aMsg, ErrorLogger::Severity aSeverity) const;

    template <class T>
    void PostErrorToLogger(const T& aMsg, ErrorLogger::Severity aSeverity) const {
        Internal::CachedErrorMessageImpl<T> msg(aMsg);
        PostCachedErrorToLogger(msg, aSeverity);
    }

    uint64_t vmBasePad08;
};

template <>
void IVirtualMachine::PostErrorToLogger<const char[81]>(const char (&aMsg)[81], ErrorLogger::Severity aSeverity) const;

struct IVMObjectBindInterface {
    virtual ~IVMObjectBindInterface();
    virtual uint64_t GetBoundHandle(const BSTSmartPointer<Object>& aObj) const;
    virtual bool TypeCanBeBound(const BSFixedString& aTypeName, uint64_t aHandle) const;
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual bool CreateObject(const BSFixedString& aTypeName, uint32_t aPropsToInit, BSTSmartPointer<Object>& aOutObj);
};

namespace Internal {

class ReadableStringTable {
public:
    bool ReadString(const BSStorage& aStorage, BSFixedString& aOutStr) const;
};

class IFuncCallQuery : public BSIntrusiveRefCounted {
public:
    enum CallType {
        METHOD = 0,
        STATIC = 1,
        PROP_GET = 2,
        PROP_SET = 3,
        TYPE_MAX = 4
    };

    virtual ~IFuncCallQuery();
    virtual bool GetFunctionCallInfo(CallType& aCallType, BSTSmartPointer<ObjectTypeInfo>& aObjType, BSFixedString& aFuncName, Variable& aSelf, BSScrapArray<Variable>& aArgs) const;
};

struct FunctionMessage {
    enum Type {
        MSG_INVALID = 0,
        MSG_CALL = 1,
        MSG_RETURN = 2,
        MSG_MAX = 3
    };

    FunctionMessage() : eType(MSG_INVALID), pStack(), pFuncQuery() {}
    Type eType;
    BSTSmartPointer<Stack> pStack;
    BSTSmartPointer<IFuncCallQuery> pFuncQuery;
};

} // namespace Internal
} // namespace BSScript

extern "C" BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

inline bool BSScript::Object::GetBoundToCObject() const {
    return GetHandle() != BSScript_Object_pHandlePolicy->EmptyHandle();
}

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

template <class Ptr, uint32_t FlagBits>
class BSTPointerAndFlags {
public:
    typedef Ptr PointerType;
    static const uint64_t uiFlagMaskC = (1ULL << FlagBits) - 1;
    static const uint64_t uiPtrMaskC = ~uiFlagMaskC;

    BSTPointerAndFlags() : uiPtrAndFlagsStorage(0) {}
    BSTPointerAndFlags(const BSTPointerAndFlags& aRhs) {
        new (&uiPtrAndFlagsStorage) PointerType(aRhs.QPtr());
        uiPtrAndFlagsStorage = aRhs.uiPtrAndFlagsStorage;
    }
    ~BSTPointerAndFlags() {
        uiPtrAndFlagsStorage &= uiPtrMaskC;
        reinterpret_cast<PointerType*>(&uiPtrAndFlagsStorage)->~PointerType();
    }
    BSTPointerAndFlags& operator=(const BSTPointerAndFlags& aRhs) {
        uint64_t rhsRaw = aRhs.uiPtrAndFlagsStorage;
        uiPtrAndFlagsStorage &= uiPtrMaskC;
        *reinterpret_cast<PointerType*>(&uiPtrAndFlagsStorage) = reinterpret_cast<BSScript::Object*>(rhsRaw & uiPtrMaskC);
        uiPtrAndFlagsStorage = rhsRaw;
        return *this;
    }
    BSScript::Object* QPtr() const {
        return reinterpret_cast<BSScript::Object*>(uiPtrAndFlagsStorage & uiPtrMaskC);
    }
    operator BSScript::Object*() const {
        return QPtr();
    }

    uint64_t uiPtrAndFlagsStorage;
};

namespace BSScript {
namespace Internal {

class AttachedScript : public BSTPointerAndFlags<BSTSmartPointer<Object>, 1> {
public:
    typedef BSTPointerAndFlags<BSTSmartPointer<Object>, 1> Base;
    AttachedScript() {}
    AttachedScript(const AttachedScript& arOther) : Base(arOther) {}
    bool operator==(const BSTSmartPointer<Object>& arOther) const { return QPtr() == arOther.get(); }
    static void operator delete(void*, void*) {}
    static void operator delete(void* aPtr) {
        if (aPtr) {
            ourFree(aPtr);
        }
    }
};

} // namespace Internal
} // namespace BSScript

template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray() : uiSize(0) {}
    BSTSmallSharedArray(const BSTSmallSharedArray& aRhs) : uiSize(aRhs.uiSize) {
        if (IsSingle()) {
            new (QInternal()) T(*aRhs.QInternal());
        } else {
            pExternalStorage = aRhs.pExternalStorage;
        }
    }
    ~BSTSmallSharedArray() {
        if (IsSingle()) {
            QInternal()->~T();
        }
    }
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& aRhs) {
        if (aRhs.IsSingle()) {
            if (IsSingle()) {
                *QInternal() = *aRhs.QInternal();
            } else {
                new (QInternal()) T(*aRhs.QInternal());
            }
        } else {
            if (IsSingle()) {
                QInternal()->~T();
            }
            pExternalStorage = aRhs.pExternalStorage;
        }
        uiSize = aRhs.uiSize;
        return *this;
    }
    void RemoveFast(uint32_t aIndex);
    uint32_t QSize() const { return uiSize; }
    bool IsSingle() const { return uiSize == 1; }
    bool IsExternal() const { return uiSize > 1; }
    T* QInternal() { return reinterpret_cast<T*>(InternalStorage); }
    const T* QInternal() const { return reinterpret_cast<const T*>(InternalStorage); }

    const T* QPtr() const {
        return IsExternal() ? pExternalStorage : QInternal();
    }
    T* QPtr() {
        return const_cast<T*>(static_cast<const BSTSmallSharedArray*>(this)->QPtr());
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunc) const {
        const T* pData = QPtr();
        BSContainer::ForEachResult eRes = BSContainer::Continue;
        for (uint32_t i = 0; i < uiSize && eRes == BSContainer::Continue; ++i) {
            eRes = aFunc(pData[i]);
        }
        return eRes;
    }
    template <class F>
    BSContainer::ForEachResult ForEach(const F& aFunc) const {
        F func(aFunc);
        return ForEach(func);
    }

    uint32_t uiSize;
    union {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static uint32_t Hash(const K& aKey) {
        return BSCRC32::CRC(aKey, 0);
    }
};

template <class K, class V>
struct BSTScatterTableKVStorageImpl {
    BSTScatterTableKVStorageImpl(const K& aKey, const V& aValue) : key(aKey), value(aValue) {}
    const K& QKey() const { return key; }
    const V& QValue() const { return value; }
    V& QValue() { return value; }
    void SetValue(const V& aValue) { value = aValue; }
    K key;
    V value;
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry : public BSTScatterTableKVStorageImpl<K, V> {
    typedef BSTScatterTableKVStorageImpl<K, V> StorageBase;
    BSTScatterTableEntry(BSTScatterTableEntry* aNext, const K& aKey, const V& aValue)
        : StorageBase(aKey, aValue), pNext(aNext) {}
    BSTScatterTableEntry* QNext() const { return pNext; }
    void SetNext(BSTScatterTableEntry* aNext) { pNext = aNext; }
    bool QEmpty() const { return pNext == 0; }
    BSTScatterTableEntry* pNext;
};


template <class K, class V, class Storage, class HashPolicy, class Allocator, uint32_t InitialSize>
struct BSTScatterTableTraits {};

template <class Traits>
struct BSTScatterTableKernel;

template <class K, class V>
struct BSTScatterTableKernel<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableDefaultHashPolicy<K> HashPolicy;
    struct NoOpPreviousValueFunctor {
        void operator()(const V&) const {}
    };
    struct AlwaysMatchFunctor {};

    template <class F>
    bool SetAt(Entry* aEntries, uint32_t aHash, const K& aKey, const V& aValue, F& aFunctor);
    template <class F>
    bool ConditionalRemoveAt(Entry* aEntries, uint32_t aHash, const K& aKey, F& aFunctor);
    Entry* GetNewEntry(Entry* aEntries);

    uint32_t HashToIndex(uint32_t aHash) const { return aHash & (uiSize - 1); }
    Entry* HashToEntry(Entry* aEntries, uint32_t aHash) const { return &aEntries[HashToIndex(aHash)]; }
    const Entry* HashToEntry(const Entry* aEntries, uint32_t aHash) const { return &aEntries[HashToIndex(aHash)]; }

    static void ConstructEntry(Entry* aEntry, Entry* aNext, const K& aKey, const V& aValue) {
        new (aEntry) Entry(aNext, aKey, aValue);
    }

    bool Remove(Entry* aEntries, uint32_t aHash, const K& aKey) {
        AlwaysMatchFunctor fn;
        return ConditionalRemoveAt(aEntries, aHash, aKey, fn);
    }

    const Entry* GetAt(const Entry* aEntries, uint32_t aHash, const K& aKey) const {
        const Entry* found = 0;
        if (aEntries) {
            const Entry* e = HashToEntry(aEntries, aHash);
            if (e && !e->QEmpty()) {
                do {
                    if (e->QKey() == aKey) {
                        found = e;
                        break;
                    }
                    e = e->QNext();
                } while (e && e != pSentinel);
            }
        }
        return found;
    }

    template <class U>
    bool GetAt(const Entry* aEntries, uint32_t aHash, const K& aKey, U& aOutVal) const {
        const Entry* pEntry = GetAt(aEntries, aHash, aKey);
        bool bFound = (pEntry != 0);
        if (bFound) {
            aOutVal = pEntry->QValue();
        }
        return bFound;
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t pad18;
    Entry* pEntries;
};

template <class K, class V>
template <class F>
bool BSTScatterTableKernel<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >::SetAt(
    Entry* aEntries, uint32_t aHash, const K& aKey, const V& aValue, F& aFn) {
    bool bSuccess = false;
    if (aEntries) {
        Entry* bucket = HashToEntry(aEntries, aHash);
        if (bucket->QEmpty()) {
            ConstructEntry(bucket, pSentinel, aKey, aValue);
            --uiFreeCount;
            bSuccess = true;
        } else {
            Entry* cur = bucket;
            do {
                if (cur->QKey() == aKey) {
                    aFn(cur->QValue());
                    cur->SetValue(aValue);
                    bSuccess = true;
                } else {
                    cur = cur->QNext();
                }
            } while (!bSuccess && cur != pSentinel);
            if (!bSuccess) {
                Entry* newEntry = GetNewEntry(aEntries);
                if (newEntry) {
                    Entry* origBucket = HashToEntry(aEntries, HashPolicy::Hash(bucket->QKey()));
                    if (bucket == origBucket) {
                        ConstructEntry(newEntry, bucket->QNext(), aKey, aValue);
                        bucket->SetNext(newEntry);
                    } else {
                        Entry* prev = origBucket;
                        while (prev->QNext() != bucket) {
                            prev = prev->QNext();
                        }
                        BSmemcpy(newEntry, sizeof(Entry), bucket, sizeof(Entry));
                        prev->SetNext(newEntry);
                        ConstructEntry(bucket, pSentinel, aKey, aValue);
                    }
                    bSuccess = true;
                }
            }
        }
    }
    return bSuccess;
}

template <class Traits>
struct BSTScatterTableBase;

template <class K, class V>
struct BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
    : public BSTScatterTableKernel<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> Traits;
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableDefaultHashPolicy<K> HashPolicy;

    bool GetAtImpl(const K& aKey, V& aOutVal) const {
        return this->Kernel::GetAt(this->pEntries, HashPolicy::Hash(aKey), aKey, aOutVal);
    }

    template <class F>
    bool SetAtImpl(const K& aKey, const V& aValue, F& aFn) {
        const uint32_t hash = HashPolicy::Hash(aKey);
        while (!this->Kernel::SetAt(this->pEntries, hash, aKey, aValue, aFn)) {
            Rehash();
        }
        return true;
    }
    bool SetAtImpl(const K& aKey, const V& aValue) {
        typename Kernel::NoOpPreviousValueFunctor fn;
        return SetAtImpl(aKey, aValue, fn);
    }

    bool RemoveImpl(const K& aKey) {
        const uint32_t hash = HashPolicy::Hash(aKey);
        return this->Kernel::Remove(this->pEntries, hash, aKey);
    }

private:
    void Rehash();
};

template <class K, class V>
void BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >::Rehash() {
    uint32_t oldSize = this->uiSize;
    Entry* oldEntries = this->pEntries;
    uint32_t newSize = oldSize ? (oldSize * 2) : 8;
    Entry* newEntries = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry) * newSize, 0, false));
    this->uiSize = newSize;
    this->uiFreeCount = newSize;
    this->pEntries = newEntries;
    this->uiLastFree = newSize;
    if (newEntries) {
        for (uint32_t i = 0; i < newSize; ++i) {
            newEntries[i].pNext = 0;
        }
    }
    if (oldEntries) {
        for (uint32_t i = 0; i < oldSize; ++i) {
            if (oldEntries[i].pNext) {
                uint32_t h = HashPolicy::Hash(oldEntries[i].key);
                typename Kernel::NoOpPreviousValueFunctor fn;
                this->Kernel::SetAt(this->pEntries, h, oldEntries[i].key, oldEntries[i].value, fn);
            }
        }
        MemoryManager::Instance().Deallocate(oldEntries, false);
    }
}

template <class K, class V>
struct BSTHashMapBase {
    uint64_t pad00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;

    bool GetAt(const K& aKey, V& aOutVal) const {
        return table.GetAtImpl(aKey, aOutVal);
    }
    bool SetAt(const K& aKey, const V& aValue) {
        return table.SetAtImpl(aKey, aValue);
    }
    bool Remove(const K& aKey) {
        return table.RemoveImpl(aKey);
    }
};

template <class K, class V>
struct BSTHashMap : public BSTHashMapBase<K, V> {
};

template <class T>
class BSTScrapSet;

template <class K, class V, class EntryT, class Alloc, uint32_t NodeSize, uint32_t Flag>
struct BSTBTree;

template <class K, class V, class EntryT, class Alloc, uint32_t NodeSize, uint32_t Flag>
struct BSTBTreePolicy {
    friend struct BSTBTree<K, V, EntryT, Alloc, NodeSize, Flag>;
    struct EntryAccum;
    struct Node {
        K keys[6];
        Node* children[7];
        uint32_t count;
        uint32_t uiPad6C[5];

        uint32_t QEntryCount() const { return count; }
        const K& QKey(uint32_t aIdx) const { return keys[aIdx]; }
        Node* QLeftEntryNode(uint32_t aIdx) const { return children[aIdx]; }
        void SetFromAccum(uint32_t aIdx, const EntryAccum& arAccum) {
            new (&keys[aIdx]) K(arAccum.key);
            children[aIdx + 1] = arAccum.rightChild;
        }
    };
    struct EntryAccum {
        EntryAccum() : key(), rightChild(0) {}
        K key;
        Node* rightChild;
    };
    struct NoOpFunctor {};
    template <class F>
    struct PreviousValueInvokedDetect {
        PreviousValueInvokedDetect(F& aFn) : pFunctor(&aFn), count(1) {}
        F* pFunctor;
        uint32_t count;
    };

    BSTBTreePolicy() : alloc(), uiSize(0), uiCapacity(6), pRoot(0), pFreeList(0) {
        Node* n = static_cast<Node*>(alloc.Allocate(NodeSize));
        n->count = 0;
        n->children[0] = 0;
        pRoot = n;
    }

    Node* NewNode() {
        Node* n = pFreeList;
        if (n) {
            pFreeList = n->QLeftEntryNode(0);
        } else {
            n = static_cast<Node*>(alloc.Allocate(NodeSize));
            uiCapacity += 6;
        }
        return n;
    }

    template <class F>
    bool InsertEntry(Node*& arpNode, const K& aKey, const V& aVal, F& aFn, bool abOnlyIfNotPresent) {
        Node* root = arpNode;
        EntryAccum accum;
        uint32_t split = 0;
        PreviousValueInvokedDetect<F> detect(aFn);
        bool bInserted = InsertEntry(root, split, accum, aKey, aVal, detect, abOnlyIfNotPresent);
        if (split != 0) {
            Node* newRoot = NewNode();
            newRoot->count = 1;
            newRoot->children[0] = root;
            newRoot->SetFromAccum(0, accum);
            arpNode = newRoot;
        }
        uiSize += detect.count;
        return bInserted;
    }

    template <class F>
    bool InsertEntryAtRoot(const K& aKey, const V& aVal, F& aFn, bool abOnlyIfNotPresent) {
        if (!pRoot) {
            Node* n = NewNode();
            n->count = 0;
            pRoot = n;
            n->children[0] = 0;
        }
        return InsertEntry(pRoot, aKey, aVal, aFn, abOnlyIfNotPresent);
    }

    template <class F>
    bool SetAtImpl(const K& aKey, const V& aVal, F& aFn) {
        return InsertEntryAtRoot(aKey, aVal, aFn, false);
    }

    bool SetAtImpl(const K& aKey, const V& aVal) {
        NoOpFunctor noop;
        return SetAtImpl(aKey, aVal, noop);
    }

    template <class F>
    static bool Search(const Node* apNode, const K& aKey, F& aFn) {
        while (apNode) {
            const uint32_t uiCount = apNode->QEntryCount();
            uint32_t lo = 0;
            uint32_t hi = uiCount;
            while (lo < hi) {
                uint32_t mid = (lo + hi) >> 1;
                if (aKey <= apNode->QKey(mid)) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            if (hi < uiCount && apNode->QKey(hi) == aKey) {
                return true;
            }
            apNode = apNode->QLeftEntryNode(hi);
        }
        return false;
    }

    bool QContainsKeyImpl(const K& aKey) const {
        NoOpFunctor fn;
        return pRoot ? Search(pRoot, aKey, fn) : false;
    }

    Alloc alloc;
    uint32_t uiSize;
    uint32_t uiCapacity;
    Node* pRoot;
    Node* pFreeList;

private:
    template <class F>
    bool InsertEntry(Node* aNode, uint32_t& aSplit, EntryAccum& aAccum, const K& aKey, const V& aVal, F& aDetect, bool abOnlyIfNotPresent);
};

template <class K, class V, class EntryT, class Alloc, uint32_t NodeSize, uint32_t Flag>
struct BSTBTree : public BSTBTreePolicy<K, V, EntryT, Alloc, NodeSize, Flag> {
    typedef BSTBTreePolicy<K, V, EntryT, Alloc, NodeSize, Flag> Policy;
    typedef typename Policy::Node Node;

    BSTBTree() {}
    ~BSTBTree();

    bool SetAt(const K& aKey, const V& aVal) {
        return this->SetAtImpl(aKey, aVal);
    }
    bool QContainsKey(const K& aKey) const {
        return this->QContainsKeyImpl(aKey);
    }
};

template <class T>
class BSTScrapSet {
public:
    struct Entry {};
    BSTScrapSet() {}
    ~BSTScrapSet() {}
    BSTBTree<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> tree;

    bool AddElement(const T& aKey) {
        return tree.SetAt(aKey, aKey);
    }
    bool GetIsElement(const T& aKey) const {
        return tree.QContainsKey(aKey);
    }
};

// The game keeps the insertion into a set of handles out of line.
template <>
bool BSTBTreePolicy<uint64_t, uint64_t, BSTScrapSet<uint64_t>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(const uint64_t& aKey, const uint64_t& aVal);

template <class T, class Alloc, uint32_t ChunkCount>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char cBuffer[ChunkCount * sizeof(T)];
        Page* pNext;
    };

    struct Iterator {
        Iterator(T* apCurrPos, Page* apCurrPage)
            : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}
        Iterator(const Iterator& aOther)
            : pCurrPos(aOther.pCurrPos), pCurrPage(aOther.pCurrPage) {}

        bool operator==(const Iterator& aRhs) const {
            return pCurrPos == aRhs.pCurrPos;
        }
        bool operator!=(const Iterator& aRhs) const {
            return !(*this == aRhs);
        }
        Iterator& operator++() {
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage)) {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage) {
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
                }
            }
            return *this;
        }
        T& operator*() const {
            return *pCurrPos;
        }

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena()
        : pHead(0)
        , ppTail(&pHead)
        , pCurr(0)
        , pAvail(0)
        , pCurrAddPos(0)
        , pCurrHeadPos(0)
        , Size(0) {}
    ~BSTObjectArena() {
        Clear(true);
    }

    uint32_t Add(const T& aItem) {
        void* pMem = Reserve();
        if (pMem) {
            new (pMem) T(aItem);
        }
        return Size;
    }

    Iterator Begin() {
        return (pCurrHeadPos == pCurrAddPos)
            ? End()
            : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }
    Iterator End() {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= PageEnd(pCurr)) {
            if (pCurr->pNext) {
                pPos = pCurr->pNext->cBuffer;
            }
        }
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }
    Iterator begin() { return Begin(); }
    Iterator end() { return End(); }

    void Clear(bool aFreePages);

    static const char* PageEnd(const Page* apPage) {
        return apPage->cBuffer + sizeof(apPage->cBuffer);
    }
    static const T* PageEndT(const Page* apPage) {
        return reinterpret_cast<const T*>(PageEnd(apPage));
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

private:
    void* Reserve();
};

extern "C" {
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_d3213256(const void* aVM, const void* aLambda, BSScript::ErrorLogger::Severity aSeverity);
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_7ae6587c(const void* aVM, const void* aLambda, BSScript::ErrorLogger::Severity aSeverity);
}

namespace BSScript {
namespace Internal {

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface {
public:
    uint8_t pad18[0x78];
    IObjectHandlePolicy& rkHandlePolicy;
    ObjectBindPolicy& rkObjectBindPolicy;
    uint8_t padA0[0x1A0];
    BSSpinLock kFuncQueueLock;
    uint8_t pad248[0xBB18];
    BSTHashMap<uint32_t, BSTSmartPointer<Stack> > kAllRunningStacks;
    uint8_t padBD90[0x70];
    BSTHashMap<uint64_t, BSTSmallSharedArray<AttachedScript> > kAttachedScripts;
    uint8_t padBE30[0x10];
    BSTArray<BSTSmartPointer<Object> > kDetachedScripts;
    uint8_t padBE58[0x70];
    BSSpinLock LoadTableLock;
    BSTHashMap<uint64_t, BSTSmartPointer<Object> > LoadTable;
    BSTHashMap<uint64_t, uint64_t> LoadHandlesTable;
    uint8_t padBF30[0xE0];
    ReadableStringTable kReadableStringTable;

    bool QueueFunctionCall(Stack* aStack, const BSTSmartPointer<IFuncCallQuery>& aQuery);
    bool FindBoundObjectImpl(uint64_t aHandle, const char* aTypeName, bool abFallbackNeedsExactType, bool abExactTypeOnly, BSTSmartPointer<Object>& aOutObj) const;
    bool CreateDetachedObject(const BSFixedString& aTypeName, BSTSmartPointer<Object>& aOutObj);

private:
    bool PopNextFunctionMessage(FunctionMessage& aOutMsg);
    void EmptyStack(Stack* apStack) {
        StackFrame* pCurFrame = apStack->QTopFrame();
        while (pCurFrame) {
            const BSTSmartPointer<Object>& spSelf = TypeTraits<const BSTSmartPointer<Object>&>::ExtractFromVariable(pCurFrame->QSelf());
            if (spSelf) {
                spSelf->UnlockForRunning(apStack);
            }
            pCurFrame = pCurFrame->QPreviousFrame();
            apStack->PopFrame();
        }
    }

    bool LoadObjectTable(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, uint32_t& aruiObjCount, BSTScrapSet<uint64_t>& arObjToLoadBaseDataOn, bool& arbDataValid);
};

template <class T>
struct SingleCapture {
    explicit SingleCapture(const T& arVal) : pVal(&arVal) {}
    const T* pVal;
};

struct ScriptLoadCapture {
    ScriptLoadCapture(
        const VirtualMachine* aVm,
        const bool& aRemapped,
        const uint64_t& aNew,
        const uint64_t& aObj,
        const uint64_t& aScript,
        const BSFixedString& aType)
        : vm(aVm), bRemapped(&aRemapped), hNew(&aNew), hObj(&aObj), hScript(&aScript), sType(&aType) {}
    const VirtualMachine* vm;
    const bool* bRemapped;
    const uint64_t* hNew;
    const uint64_t* hObj;
    const uint64_t* hScript;
    const BSFixedString* sType;
};

// @f4-second-body 0x142742db0
bool VirtualMachine::CreateDetachedObject(const BSFixedString& aTypeName, BSTSmartPointer<Object>& aOutObj) {
    AutoMemContext memContext(MC_VM_OBJECT);
    aOutObj = 0;

    BSTSmartPointer<ObjectTypeInfo> spobjType;
    bool bSuccess = GetScriptObjectType(aTypeName, spobjType);
    if (bSuccess) {
        aOutObj = new (spobjType->GetVariableCount()) Object(spobjType, rkHandlePolicy, 0);
        if (aOutObj != 0) {
            kDetachedScripts.Add(aOutObj);
            aOutObj->Construct();
        } else {
            bSuccess = false;
        }
    }
    return bSuccess;
}

// src: PC_PDB_2019 0x1427448a0
bool VirtualMachine::LoadObjectTable(
    const BSStorage& aStorage,
    const IHandleReaderWriter& aHandleReaderWriter,
    uint32_t& aruiObjCount,
    BSTScrapSet<uint64_t>& arObjToLoadBaseDataOn,
    bool& arbDataValid) {

    AutoMemContext memContext(MC_VM_OBJECT);

    bool bSuccess = (aStorage.Read(aruiObjCount) == BSStorageDefs::NONE);

    BSTScrapSet<BSTSmartPointer<Object> > objectsToHaveStacksReset;

    for (uint32_t i = 0; i < aruiObjCount && bSuccess; ++i) {
        uint64_t uiscriptHandle = 0;
        bSuccess = bSuccess && (aStorage.Read(uiscriptHandle) == BSStorageDefs::NONE);

        BSFixedString sobjTypeName;
        bSuccess = bSuccess && kReadableStringTable.ReadString(aStorage, sobjTypeName);

        uint64_t hcobjHandle = rkHandlePolicy.EmptyHandle();
        uint8_t bHasBaseData = 0;
        bSuccess = bSuccess && aHandleReaderWriter.ReadHandleNoRemap(aStorage, hcobjHandle) && (aStorage.Read(bHasBaseData) == BSStorageDefs::NONE);
        if (bSuccess) {
            uint64_t hnewObjHandle = rkHandlePolicy.GetSaveRemappedHandle(hcobjHandle);
            bool bhandleRemapped = (hnewObjHandle != rkHandlePolicy.EmptyHandle());
            BSTSmartPointer<Object> pnewObj;

            if (FindBoundObjectImpl(hcobjHandle, sobjTypeName, true, true, pnewObj)) {
                objectsToHaveStacksReset.AddElement(pnewObj);
                if (bhandleRemapped) {
                    rkObjectBindPolicy.HandleLoadedBinding(pnewObj, hnewObjHandle, bHasBaseData != 0);
                }
            } else {
                uint64_t hmovedFromHandle = rkHandlePolicy.GetHandleScriptsMovedFrom(hcobjHandle);
                if (hmovedFromHandle != rkHandlePolicy.EmptyHandle() && FindBoundObjectImpl(hmovedFromHandle, sobjTypeName, true, true, pnewObj)) {
                    objectsToHaveStacksReset.AddElement(pnewObj);
                    rkObjectBindPolicy.HandleLoadedBinding(pnewObj, bhandleRemapped ? hnewObjHandle : hcobjHandle, bHasBaseData != 0);
                } else {
                    if (static_cast<IVMObjectBindInterface*>(this)->CreateObject(sobjTypeName, 0, pnewObj) && pnewObj) {
                        arObjToLoadBaseDataOn.AddElement(hcobjHandle);
                        rkObjectBindPolicy.HandleLoadedBinding(pnewObj, bhandleRemapped ? hnewObjHandle : hcobjHandle, bHasBaseData != 0);
                    }
                }
            }

            if (pnewObj != 0) {
                BSAutoLock<BSSpinLock> autoLock(LoadTableLock);
                BSTSmartPointer<Object> ptemp;
                if (!LoadTable.GetAt(uiscriptHandle, ptemp) || ptemp == 0) {
                    LoadTable.SetAt(uiscriptHandle, pnewObj);
                } else {
                    SingleCapture<uint64_t> lambdaCap(uiscriptHandle);
                    PostErrorToLogger(MessageClosure<SingleCapture<uint64_t>, BSScript_Internal_CachedErrorMessageImpl_lambda_7d3df9f8_vftable>(lambdaCap), ErrorLogger::ERR_ERROR);
                    arbDataValid = false;
                }
            } else {
                {
                    BSAutoLock<BSSpinLock> autoLock(LoadTableLock);
                    uint64_t existingHandle = rkHandlePolicy.EmptyHandle();
                    if (!LoadHandlesTable.GetAt(uiscriptHandle, existingHandle) || existingHandle == rkHandlePolicy.EmptyHandle()) {
                        const uint64_t cobjForOriginalObj = bhandleRemapped ? hnewObjHandle : hcobjHandle;
                        LoadHandlesTable.SetAt(uiscriptHandle, cobjForOriginalObj);
                        uint32_t nativeTypeID = 0;
                        BSTSmartPointer<ObjectTypeInfo> spnativeType;
                        if (rkHandlePolicy.GetHandleType(cobjForOriginalObj, nativeTypeID) && GetScriptObjectType(nativeTypeID, spnativeType) && spnativeType != 0) {
                            BSTSmartPointer<Object> sptemp;
                            if (!FindBoundObjectImpl(cobjForOriginalObj, spnativeType->QName(), false, false, sptemp)
                                && TypeCanBeBound(spnativeType->QName(), cobjForOriginalObj)
                                && static_cast<IVirtualMachine*>(this)->CreateObject(spnativeType->QName(), sptemp)) {
                                rkObjectBindPolicy.BindObject(sptemp, cobjForOriginalObj);
                            }
                        }
                    } else {
                        SingleCapture<uint64_t> lambdaCap(uiscriptHandle);
                        PostErrorToLogger(MessageClosure<SingleCapture<uint64_t>, BSScript_Internal_CachedErrorMessageImpl_lambda_897dc3f8_vftable>(lambdaCap), ErrorLogger::ERR_ERROR);
                        arbDataValid = false;
                    }
                }
                ScriptLoadCapture cap(this, bhandleRemapped, hnewObjHandle, hcobjHandle, uiscriptHandle, sobjTypeName);
                PostErrorToLogger(MessageClosure<ScriptLoadCapture, BSScript_Internal_CachedErrorMessageImpl_lambda_523ce1a6_vftable>(cap), ErrorLogger::ERR_ERROR);
                arbDataValid = false;
            }
        } else {
            PostErrorToLogger<const char*>("Unable to load object table entry from save game", ErrorLogger::ERR_ERROR);
        }
    }

    if (bSuccess) {
        uint32_t uiDetachedCount = 0;
        bSuccess = (aStorage.Read(uiDetachedCount) == BSStorageDefs::NONE);
        aruiObjCount += uiDetachedCount;

        for (uint32_t i = 0; i < uiDetachedCount && bSuccess; ++i) {
            uint64_t uiscriptHandle = 0;
            bSuccess = bSuccess && (aStorage.Read(uiscriptHandle) == BSStorageDefs::NONE);

            BSFixedString sobjTypeName;
            bSuccess = bSuccess && kReadableStringTable.ReadString(aStorage, sobjTypeName);
            if (bSuccess) {
                BSTSmartPointer<Object> pnewObj;
                if (CreateDetachedObject(sobjTypeName, pnewObj) && pnewObj != 0) {
                    BSAutoLock<BSSpinLock> autoLock(LoadTableLock);
                    BSTSmartPointer<Object> ptemp;
                    if (!LoadTable.GetAt(uiscriptHandle, ptemp) || ptemp == 0) {
                        LoadTable.SetAt(uiscriptHandle, pnewObj);
                    } else {
                        bool bReplaced = false;
                        if (ptemp->GetBoundToCObject()) {
                            BSTSmallSharedArray<AttachedScript> attachedList;
                            if (kAttachedScripts.GetAt(ptemp->GetHandle(), attachedList)) {
                                uint32_t uifoundIndex = 0xFFFFFFFFu;
                                uint32_t uicurIndex = 0;
                                attachedList.ForEach([&](const AttachedScript& arScript) -> BSContainer::ForEachResult {
                                    if (arScript == ptemp) {
                                        uifoundIndex = uicurIndex;
                                    }
                                    ++uicurIndex;
                                    return (uifoundIndex == 0xFFFFFFFFu) ? BSContainer::Continue : BSContainer::Stop;
                                });
                                if (uifoundIndex != 0xFFFFFFFFu) {
                                    attachedList.RemoveFast(uifoundIndex);
                                    if (attachedList.QSize() == 0) {
                                        kAttachedScripts.Remove(ptemp->GetHandle());
                                    } else {
                                        kAttachedScripts.SetAt(ptemp->GetHandle(), attachedList);
                                    }
                                    LoadTable.SetAt(uiscriptHandle, pnewObj);
                                    bReplaced = true;
                                }
                            }
                        }
                        if (bReplaced) {
                            SingleCapture<uint64_t> cap(uiscriptHandle);
                            BSScript_IVirtualMachine_PostErrorToLogger_lambda_d3213256(this, &cap, ErrorLogger::ERR_WARNING);
                        } else {
                            SingleCapture<uint64_t> cap(uiscriptHandle);
                            BSScript_IVirtualMachine_PostErrorToLogger_lambda_7ae6587c(this, &cap, ErrorLogger::ERR_ERROR);
                            arbDataValid = false;
                        }
                    }
                } else {
                    SingleCapture<BSFixedString> cap(sobjTypeName);
                    PostErrorToLogger(MessageClosure<SingleCapture<BSFixedString>, BSScript_Internal_CachedErrorMessageImpl_lambda_65ce5eb2_vftable>(cap), ErrorLogger::ERR_ERROR);
                    arbDataValid = false;
                }
            } else {
                PostErrorToLogger<const char*>("Unable to load object table entry from save game", ErrorLogger::ERR_ERROR);
            }
        }
    }

    {
        BSAutoLock<BSSpinLock> autoLock(kFuncQueueLock);
        BSTObjectArena<FunctionMessage, BSTObjectArenaScrapAlloc, 32> messagesToKeepA;
        FunctionMessage curMessage;
        while (PopNextFunctionMessage(curMessage)) {
            IFuncCallQuery::CallType ecallType = IFuncCallQuery::METHOD;
            BSTSmartPointer<ObjectTypeInfo> pobjType;
            BSFixedString sfuncName;
            Variable selfVar;
            BSScrapArray<Variable> argsA;

            bool bKeep = false;
            if (curMessage.pFuncQuery && curMessage.pFuncQuery->GetFunctionCallInfo(ecallType, pobjType, sfuncName, selfVar, argsA)) {
                BSTSmartPointer<Object> pself = TypeTraits<const BSTSmartPointer<Object>&>::ExtractFromVariable(selfVar);
                bKeep = (pself && !objectsToHaveStacksReset.GetIsElement(pself));
            }

            if (bKeep) {
                messagesToKeepA.Add(curMessage);
            } else if (curMessage.pStack) {
                EmptyStack(curMessage.pStack.get());
                kAllRunningStacks.Remove(curMessage.pStack->QStackID());
            }
        }

        for (auto& msg : messagesToKeepA) {
            if (!QueueFunctionCall(msg.pStack.get(), msg.pFuncQuery)) {
#ifdef __clang__
                PostErrorToLogger<const char*>("Unable to restore a function call request - an object may fail to be initialized", ErrorLogger::ERR_ERROR);
#else
                PostErrorToLogger("Unable to restore a function call request - an object may fail to be initialized", ErrorLogger::ERR_ERROR);
#endif
                arbDataValid = false;
            }
        }
    }

    return bSuccess;
}

} // namespace Internal
} // namespace BSScript
