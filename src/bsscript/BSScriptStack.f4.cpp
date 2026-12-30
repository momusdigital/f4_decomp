// Functions of bsscript/BSScriptStack in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include <utility>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <stdlib.h>
#include <stdint.h>
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x142701ff0  bsscript/BSScriptStack.cpp:311
namespace ns_BSScript_StackFrame_PreSave {

namespace BSScript {
class Variable {
public:
  void PreSave(class IVMSaveLoadInterface &) const;
  unsigned long long data[2];
};
class IVirtualMachine;
class StackFrame;
class Stack;

namespace Internal {
class WritableStringTable {
public:
  void AddToStringTable(const BSFixedString &);
};
} // namespace Internal

namespace UnlinkedTypes {
class Function {
public:
  Function();
  ~Function();
  void AddToStringTable(Internal::WritableStringTable &) const;
  char data[0xf0];
};
} // namespace UnlinkedTypes

class IVMSaveLoadInterface {
public:
  virtual void s0() = 0;
  virtual void s1() = 0;
  virtual void s2() = 0;
  virtual void s3() = 0;
  virtual void s4() = 0;
  virtual void s5() = 0;
  virtual void s6() = 0;
  virtual void s7() = 0;
  virtual void s8() = 0;
  virtual void s9() = 0;
  virtual void s10() = 0;
  virtual void s11() = 0;
  virtual void s12() = 0;
  virtual void s13() = 0;
  virtual void s14() = 0;
  virtual void s15() = 0;
  virtual void s16() = 0;
  virtual void s17() = 0;
  virtual void s18() = 0;
  virtual void s19() = 0;
  virtual Internal::WritableStringTable &GetWritableStringTable() = 0;
};

class IFunction {
public:
  virtual ~IFunction() = 0;
  virtual const BSFixedString &GetName() const = 0;
  virtual const BSFixedString &GetObjectTypeName() const = 0;
  virtual const BSFixedString &GetStateName() const = 0;
  virtual void v4() = 0;
  virtual void v5() = 0;
  virtual void v6() = 0;
  virtual void v7() = 0;
  virtual void v8() = 0;
  virtual bool GetIsStatic() const = 0;
};

class ObjectTypeInfo {
public:
  void *pad0;
  void *pad1;
  BSFixedString name;
};

template <class T> struct BSTSmartPointer {
  T *ptr;
  T *operator->() const { return ptr; }
};

class MemoryPage {
public:
  unsigned size;
  char data[1];
};

struct MemoryPageData {
  MemoryPage *page;
  unsigned availableMemoryInBytes;
};

class StackFrame {
public:
  Stack &rkParent;
  StackFrame *pPreviousFrame;
  BSTSmartPointer<IFunction> pOwningFunction;
  BSTSmartPointer<ObjectTypeInfo> pOwningObjectType;
  unsigned uiIP;
  Variable kSelf;
  unsigned uiSize;
  bool bInstructionsValid;

  void PreSave(IVMSaveLoadInterface &, const IVirtualMachine &) const;
};

class Stack {
public:
  void *refs;
  void *policy;
  void *profilePolicy;
  unsigned capacity : 31;
  unsigned local : 1;
  unsigned pad;
  union {
    MemoryPageData *heap;
    MemoryPageData local[3];
  } data;
  unsigned size;
  unsigned frames;
  StackFrame *top;

  __forceinline MemoryPageData *pages() { return local ? data.local : data.heap; }
  static __forceinline bool Contains(const MemoryPage *p, const StackFrame *f) {
    return (const char *)f >= p->data && (const char *)f < p->data + p->size;
  }
  __forceinline unsigned GetPageForFrame(const StackFrame *frame) {
    unsigned i = 0;
    bool found = false;
    while (i < size && !found) {
      found = Contains(pages()[i].page, frame);
      if (!found)
        ++i;
    }
    return i;
  }
  __forceinline Variable &GetStackFrameVariable(const StackFrame *frame, unsigned index,
                                  unsigned pageHint) {
    unsigned page = pageHint;
    if (!(page < size && Contains(pages()[page].page, frame)))
      page = GetPageForFrame(frame);
    unsigned offset = (unsigned)(size_t)frame - (unsigned)(size_t)pages()[page].page - 4 + sizeof(StackFrame) + index * sizeof(Variable);
    while (offset + sizeof(Variable) > pages()[page].page->size) {
      unsigned sz = pages()[page].page->size;
      offset += pages()[page].availableMemoryInBytes - sz;
      ++page;
    }
    return *(Variable *)(pages()[page].page->data + offset);
  }
};
} // namespace BSScript

extern bool BSScript_BuildUnlinkedFunction(const void *apLinkedFunction, const void *apObjType,
                          const BSScript::IVirtualMachine &akVM,
                          BSScript::UnlinkedTypes::Function &arkUnlinkedFunction);

namespace BSScript {
// src: PC_PDB_2019 0x142701ff0
void StackFrame::PreSave(IVMSaveLoadInterface &akSaveLoadInterface,
                         const IVirtualMachine &akVM) const {
  Internal::WritableStringTable &table = akSaveLoadInterface.GetWritableStringTable();
  table.AddToStringTable(pOwningObjectType->name);
  table.AddToStringTable(pOwningFunction->GetObjectTypeName());
  table.AddToStringTable(pOwningFunction->GetName());
  if (!pOwningFunction->GetIsStatic())
    table.AddToStringTable(pOwningFunction->GetStateName());
  UnlinkedTypes::Function kunlinkedFunction;
  if (BSScript_BuildUnlinkedFunction(&pOwningFunction, &pOwningObjectType, akVM, kunlinkedFunction))
    kunlinkedFunction.AddToStringTable(table);
  kSelf.PreSave(akSaveLoadInterface);
  unsigned hint = rkParent.GetPageForFrame(this);
  for (unsigned i = 0; i < uiSize; ++i)
    rkParent.GetStackFrameVariable(this, i, hint).PreSave(akSaveLoadInterface);
}
} // namespace BSScript
}   // namespace ns_BSScript_StackFrame_PreSave

// @f4 0x142704120  bsscript/BSScriptStack.cpp:884
namespace ns_BSScript_Stack_ConvertToStackTrace {

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  void reset() {
    tailLink = &head;
    tail = 0;
    write = 0;
    read = 0;
  }
  void releasePage() {
    Page *page = head;
    Page *next = head->next;
    if (page == tail) {
      write = 0;
      read = 0;
      tailLink = &head;
      tail = 0;
    } else
      read = next->entries;
    head->next = freePages;
    freePages = head;
    head = next;
  }
  Page *acquirePage() {
    Page *page = freePages;
    if (page)
      freePages = page->next;
    else
      page = static_cast<Page *>(this->Allocate(sizeof(Page)));
    if (page) {
      page->next = 0;
      *tailLink = page;
      tailLink = &page->next;
      return page;
    }
    return 0;
  }

private:
  void *Reserve();

public:
  void append(const T &line) { new (Reserve()) T(line); }
  void popFront() {
    read->~T();
    if (++read >= head->entries + N)
      releasePage();
    --count;
  }
};

extern __declspec(thread) unsigned etMemContextS;
extern const BSFixedString sEmptyStackTraceC_BSScriptStack;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~MemoryContext() { etMemContextS = previous; }
};
namespace BSScript {
class StackFrame {
public:
  void *owner;
  StackFrame *previous;
};
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> StackTrace;
class Stack {
  char memoryPages[0x58];
  unsigned uiFrames;
  StackFrame *pTop;
  void TranslateStackFrame(const StackFrame &, BSFixedString &, bool) const;

public:
  void ConvertToStackTrace(StackTrace &) const;
};

// src: PC_PDB_2019 0x142704120
void Stack::ConvertToStackTrace(StackTrace &arkStackTrace) const {
  MemoryContext context;

  while (arkStackTrace.count)
    arkStackTrace.popFront();
  while (arkStackTrace.head)
    arkStackTrace.releasePage();
  arkStackTrace.reset();
  if (!uiFrames) {
    arkStackTrace.append(sEmptyStackTraceC_BSScriptStack);
  } else {
    StackFrame *frame = pTop;
    BSFixedString scurrentLine;
    for (; frame; frame = frame->previous) {
      TranslateStackFrame(*frame, scurrentLine, true);
      if (!arkStackTrace.tail ||
          arkStackTrace.write == arkStackTrace.tail->entries + 32) {
        StackTrace::Page *page = arkStackTrace.acquirePage();
        arkStackTrace.tail = page;
        arkStackTrace.write = page ? page->entries : 0;
        if (!arkStackTrace.read)
          arkStackTrace.read = arkStackTrace.write;
      }
      ++arkStackTrace.count;
      new (arkStackTrace.write++) BSFixedString(scurrentLine);
    }
  }
}
} // namespace BSScript
}   // namespace ns_BSScript_Stack_ConvertToStackTrace

// @f4 0x142704440  bsscript/BSScriptStack.cpp:935
struct RefObj
{
    virtual ~RefObj() {}
    volatile long refCount;   // 0x8
    uint32_t pad;
    uint8_t data[1];          // 0x10
};

struct Ref
{
    RefObj* ptr;
    Ref(RefObj* r) : ptr(0) { if (r) { ptr = r; _InterlockedIncrement(&ptr->refCount); } }
    ~Ref() throw() { if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) delete ptr; }
};

struct Inner
{
    uint64_t pad;
    RefObj* ref;              // 0x8
};

struct Visitor
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void* Get();      // 0xa0
};

struct Node
{
    uint64_t pad;
    Node* next;               // 0x8
};

struct Owner
{
    uint8_t pad0[0x60];
    Node* head;               // 0x60
    uint8_t pad1[8];
    uint8_t lock[0x28];       // 0x70
    Inner* inner;             // 0x98
};

void BSScript_Variable_PreSave(void* a);
void BSScript_Internal_WritableStringTable_AddToStringTable(void* a, void* b);
void BSScript_StackFrame_PreSave(Node* n, Visitor* v, void* c);

void BSScript_Stack_PreSave(Owner* self, Visitor* v, void* c)
{
    BSScript_Variable_PreSave(self->lock);
    if (self->inner)
    {
        Ref p(self->inner->ref);
        BSScript_Internal_WritableStringTable_AddToStringTable(v->Get(), p.ptr->data);
    }
    for (Node* n = self->head; n; n = n->next)
        BSScript_StackFrame_PreSave(n, v, c);
}

// @f4 0x142704a50  bsscript/BSScriptStack.cpp:1032
namespace ns_BSScript_Stack_SaveEmptyStack {
struct BSStorage {
  virtual ~BSStorage();
  virtual size_t getSize() const = 0;
  virtual size_t getPosition() const = 0;
  virtual int seek(size_t, int) const = 0;
  virtual int read(size_t, unsigned char *) const = 0;
  virtual int write(size_t, const unsigned char *) = 0;
  struct Buffer {
    size_t size;
    char *start;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;
  int PrepareStreamBuffer(size_t);
  template <class T> int writeValue(T value) {
    if (!buffered || !buffer)
      return write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    int result = PrepareStreamBuffer(sizeof(T));
    if (result)
      return result;
    Buffer &active = *buffer;
    *reinterpret_cast<T *>(active.cursor) = value;
    active.cursor += sizeof(T);
    return 0;
  }
  template <class T> int put(const T &value) { return writeValue(value); }
};
namespace BSScript {
struct Object;
struct IHandleReaderWriter;
struct IVMSaveLoadInterface {
  virtual ~IVMSaveLoadInterface();
  virtual bool SaveGame(BSStorage &, const IHandleReaderWriter &, bool) = 0;
  virtual bool LoadGame(const BSStorage &, const IHandleReaderWriter &, bool &,
                        bool &) = 0;
  virtual void MarkSaveInvalid(BSStorage &) = 0;
  virtual unsigned short GetSaveGameVersion() const = 0;
  virtual void CleanupSave() = 0;
  virtual void CleanupLoad() = 0;
  virtual void DropAllRunningData() = 0;
  virtual unsigned __int64 GetSaveHandleForObject(const Object *) const = 0;
};
struct Variable {
  union {
    unsigned __int64 raw;
    unsigned builtin;
  } type;
  unsigned __int64 data;
  Variable() {
    type.raw = 0;
    type.builtin = 0;
    data = 0;
  }
  bool WriteVariable(BSStorage &, IVMSaveLoadInterface &) const;
};
struct IStackCallbackFunctor {
  virtual ~IStackCallbackFunctor();
  long references;
};
struct CallbackPtr {
  IStackCallbackFunctor *value;
  CallbackPtr() : value(0) {}
  ~CallbackPtr() {
    IStackCallbackFunctor *object = value;
    if (object) {
      long count = _InterlockedExchangeAdd(&object->references, -1) - 1;
      if (!count)
        delete object;
    }
  }
};
struct IStackCallbackSaveInterface {
  virtual ~IStackCallbackSaveInterface();
  virtual bool SaveStackCallback(BSStorage &, const CallbackPtr &) const = 0;
};
} // namespace BSScript
extern unsigned BSScript_Variable_QNoneValue_local_static_guard;
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern void atexit_BSScript_Variable_QNoneValue_noneVar();
extern int atexit_atonexit(void (*)());
inline const BSScript::Variable &emptyValue() {
  if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
    unsigned initialized = BSScript_Variable_QNoneValue_local_static_guard | 1;
    new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
    BSScript_Variable_QNoneValue_local_static_guard = initialized;
    atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
  }
  return BSScript_Variable_QNoneValue_noneVar;
}
// src: Stack callback serialization and empty script variable initialization.
bool BSScript_Stack_SaveEmptyStack(BSStorage &arkStorage, BSScript::IVMSaveLoadInterface &akSaveLoadInterface,
                   const BSScript::IStackCallbackSaveInterface &akStackCallbackSaveInterface) {
  const bool metadataWritten =
      arkStorage.put((unsigned char)0) == 0 && arkStorage.put((unsigned char)0) == 0 &&
      emptyValue().WriteVariable(arkStorage, akSaveLoadInterface) &&
      arkStorage.put((unsigned char)0) == 0 && arkStorage.put((unsigned char)0) == 0 &&
      akStackCallbackSaveInterface.SaveStackCallback(arkStorage, BSScript::CallbackPtr());
  if (metadataWritten && arkStorage.put(akSaveLoadInterface.GetSaveHandleForObject(0)) == 0 &&
      arkStorage.put(0u) == 0)
    return true;
  return false;
}
}   // namespace ns_BSScript_Stack_SaveEmptyStack

// @f4 0x1427053e0  bsscript/BSScriptStack.cpp:1185
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Stack_DumpDebugInfo_BSTSmartPointer {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

int BSsprintf(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

namespace BSStringPool
{
    class Entry;
}


// src: PDB 1.10.155 (struct BSIntrusiveRefCounted, member uiRefCount, IncRef and DecRef; the size, 0x4)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;   // 0x00
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer, member pPtr, the default and copy constructors, the
// destructor, GetPtr and operator->; the size, 0x8)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) { pPtr = RefCountPolicy<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;   // 0x00
};

// src: PDB 1.10.155 (class template BSTArray over its allocator and base: the default constructor, the
// destructor, Clear with its parameter and operator[]; the bases at 0x0 and 0x18)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template BSScrapArray, base BSTArray<T, BSScrapArrayAllocator> at 0x0; the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

namespace BSScript
{
    class IComplexType;
    class ObjectTypeInfo;

    // src: PDB 1.10.155 (class TypeInfo, the union member uData and its members, the enumeration RawType with
    // its enumerators, the default constructor and GetRawType; the size, 0x8)
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12,
            RAWTYPE_FORCE_UINT32_SIZE = -1
        };

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = NONE;
        }

        RawType GetRawType() const;

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;   // 0x00
    };

    // src: PDB 1.10.155 (struct IObjectHandlePolicy, the virtual destructor and the virtual slots in declaration order with their
    // parameters; the size, 0x8)
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& aruiType) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const = 0;
        virtual bool HasParent(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 GetParentHandle(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 auiHandle) const = 0;
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual void PersistHandle(unsigned __int64 auiHandle) = 0;
        virtual void ReleaseHandle(unsigned __int64 auiHandle) = 0;
        virtual void ConvertHandleToString(unsigned __int64 auiHandle, BSFixedString& arsString) const = 0;
    };

    // src: PDB 1.10.155 (class Object, the bit fields and members at their offsets, the destructor, GetHandle, IncRef, DecRef, the static
    // operator delete and pHandlePolicy; the size, 0x30)
    class Object
    {
    public:
        ~Object();
        unsigned __int64 GetHandle() const;
        void IncRef();
        unsigned int DecRef();

        static void operator delete(void* apMem) { if (apMem) MemoryManager::Instance().Deallocate(apMem, false); }
        static IObjectHandlePolicy* pHandlePolicy;

        unsigned int bConstructed : 1;          // 0x00 bit 0
        unsigned int bInitialized : 1;          // 0x00 bit 1
        unsigned int bValid : 1;                // 0x00 bit 2
        unsigned int uiRemainingPropsToInit : 29;   // 0x00 bit 3
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;   // 0x08
        BSFixedString sCurrentState;            // 0x10
        void* pLockStructure;                   // 0x18
        unsigned __int64 hHandle;               // 0x20
        unsigned int uiRefCountAndHandleLock;   // 0x28
    };

    // src: PDB 1.10.155 (class Variable, VarType and uiValue at their offsets, the default constructor, the destructor, QType,
    // AsObjectReference, CastToString and Cleanup with their parameters; the size, 0x10)
    class Variable
    {
    public:
        Variable() : VarType(), uiValue(0) {}
        ~Variable() { Cleanup(); }

        const TypeInfo& QType() const { return VarType; }
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
        void CastToString(char* asBuffer, unsigned int auiBufferSize, bool abQuoteStringType, bool abObjectHandleOnly) const;

    private:
        void Cleanup();

        TypeInfo VarType;           // 0x00
        unsigned __int64 uiValue;   // 0x08
    };

    // src: PDB 1.10.155 (class IComplexType, base BSIntrusiveRefCounted at 0x8, the destructor and virtual
    // slot 1; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class ObjectTypeInfo, base IComplexType, the destructor, virtual slot 1, QName and
    // sName at 0x10; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        virtual ~ObjectTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        const BSFixedString& QName() const { return sName; }

        BSFixedString sName;    // 0x10
        uint8_t unknown018[0x40];
    };

    // src: PDB 1.10.155 (class ICachedErrorMessage, the constructor, the virtual destructor and GetErrorMsg with its parameter; the size, 0x8)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arsMessage) const = 0;
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (class template CachedErrorMessageImpl, base ICachedErrorMessage, members Message
        // at 0x8 and sCachedValue at 0x10, the constructor taking the message and GetErrorMsg; the size, 0x18)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
            virtual void GetErrorMsg(BSFixedString& arsMessage) const;

            T Message;                  // 0x08
            BSFixedString sCachedValue;   // 0x10
        };

        // src: PDB 1.10.155 (class IFuncCallQuery, base BSIntrusiveRefCounted at 0x8, the enumeration CallType
        // with its enumerators, the destructor and virtual slot 1; the size, 0x10)
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            enum CallType
            {
                METHOD = 0,
                STATIC = 1,
                PROP_GET = 2,
                PROP_SET = 3,
                TYPE_MAX = 4
            };

            virtual ~IFuncCallQuery();
            virtual bool GetFunctionCallInfo(CallType& aeCallType, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arkObjType, BSFixedString& arsFuncName, Variable& arkSelf, BSScrapArray<Variable>& arkArgs) const = 0;
        };
    }

    // src: PDB 1.10.155 (class ErrorLogger, the enumeration Severity with its enumerators and the PostCachedError overload used here with its
    // parameters; the members and virtual slots a call here does not use are left out)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };

    private:
        // private in the game: the decorated name of the call target is the private form (src: PDB 1.10.155, the public symbol); Stack calls it
        friend class Stack;
        void PostCachedError(const ICachedErrorMessage& aErrorFunctor, Severity aeSeverity);
    };

    // src: PDB 1.10.155 (class Stack, the DumpDebugInfo overload used here and DumpBaseDebugInfo with their parameters; the members a call
    // here does not use are left out)
    class Stack
    {
    public:
        void DumpDebugInfo(const BSTSmartPointer<Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& akCallQuery, ErrorLogger& arkErrorLogger) const;

    private:
        void DumpBaseDebugInfo(ErrorLogger& arkErrorLogger) const;
    };
}

// BSScript::Object::pHandlePolicy (src: PDB 1.10.155), read through its placeholder.
extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;


// src: PC_PDB_2019 0x1427053e0
void BSScript::Stack::DumpDebugInfo(const BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount>& akCallQuery, BSScript::ErrorLogger& arkErrorLogger) const
{
    DumpBaseDebugInfo(arkErrorLogger);

    BSScript::Internal::IFuncCallQuery::CallType ecallType = BSScript::Internal::IFuncCallQuery::METHOD;
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
    BSFixedString sfuncName;
    BSScript::Variable kself;
    BSScrapArray<BSScript::Variable> kargs;

    if (akCallQuery.GetPtr() != 0 && akCallQuery->GetFunctionCallInfo(ecallType, pobjType, sfuncName, kself, kargs))
    {
        char sbuffer[1024];

        if (kself.QType().GetRawType() == BSScript::TypeInfo::OBJECT)
        {
            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spSelfObj(kself.AsObjectReference());
            BSFixedString sselfObj;
            BSScript_Object_pHandlePolicy->ConvertHandleToString(spSelfObj->GetHandle(), sselfObj);
            BSsprintf(sbuffer, 1024, "\t\t[%s].", sselfObj.QString());
        }
        else
        {
            strcpy_s(sbuffer, 1024, "\t\t<unknown self>.");
        }

        if (pobjType.GetPtr() != 0)
        {
            strcat_s(sbuffer, 1024, pobjType->QName().QString());
            strcat_s(sbuffer, 1024, ".");
        }
        else
        {
            strcat_s(sbuffer, 1024, "<unknown object>.");
        }

        strcat_s(sbuffer, 1024, sfuncName.QString());
        strcat_s(sbuffer, 1024, "() - (requested call)");
        arkErrorLogger.PostCachedError(BSScript::Internal::CachedErrorMessageImpl<char*>(sbuffer), BSScript::ErrorLogger::ERR_INFO);

        for (unsigned int i = 0; i < kargs.size; ++i)
        {
            char svarString[994];
            kargs[i].CastToString(svarString, 994, true, false);
            BSsprintf(sbuffer, 1024, "\t\t\t[param %u]: %s", i, svarString);
            arkErrorLogger.PostCachedError(BSScript::Internal::CachedErrorMessageImpl<char*>(sbuffer), BSScript::ErrorLogger::ERR_INFO);
        }
    }
}
}   // namespace ns_BSScript_Stack_DumpDebugInfo_BSTSmartPointer
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142705790  bsscript/BSScriptStack.cpp:1240
namespace ns_BSScript_Stack_DumpDebugInfo_uint {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char str_empty[];

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

private:
    const char* data;
};

void BSFixedString_ctor(BSFixedString* string) throw();
void BSFixedString_dtor(BSFixedString* string) throw();

inline BSFixedString::BSFixedString() throw()
{
    BSFixedString_ctor(this);
}

inline BSFixedString::~BSFixedString() throw()
{
    BSFixedString_dtor(this);
}

namespace BSScript {

class StackFrame {
public:
    char pad[8];
    StackFrame* pNext;
};

class __declspec(novtable) ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual const char* GetMessage() const = 0;
};

void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* message) throw();
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* message) throw();

inline ICachedErrorMessage::ICachedErrorMessage() throw()
{
    BSScript_ICachedErrorMessage_ctor(this);
}

inline ICachedErrorMessage::~ICachedErrorMessage() throw()
{
    BSScript_ICachedErrorMessage_dtor(this);
}

namespace Internal {

template <class Message>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(Message message) throw() : text(message) {}
    virtual const char* GetMessage() const;

private:
    Message text;
    BSFixedString cachedMessage;
};

}

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };

private:
    friend class Stack;
    void PostCachedError(const ICachedErrorMessage& message, Severity severity);
};

class Stack {

public:
    void DumpDebugInfo(unsigned int auiFrameOffset, ErrorLogger& arkErrorLogger, bool abVerbose) const;

private:
    void DumpFrameDebugInfo(const StackFrame& akFrame, const char* asPrefix, ErrorLogger& arkErrorLogger, bool abVerbose) const;

    char pad[0x60];
    StackFrame* pTop;
    char pad2[0x18];
    unsigned int uiStackID;
};

// src: PC_PDB_2019 0x142705790
void Stack::DumpDebugInfo(unsigned int auiFrameOffset, ErrorLogger& arkErrorLogger, bool abVerbose) const
{
    unsigned int index = 0;
    for (const StackFrame* frame = pTop; frame; frame = frame->pNext) {
        if (index == auiFrameOffset) {
            DumpFrameDebugInfo(*frame, str_empty, arkErrorLogger, abVerbose);
            return;
        }
        ++index;
    }
    char sbuffer[1024];
    FormatTextBuffer(sbuffer, sizeof(sbuffer), "\tFrame %u does not exist on stack %u", auiFrameOffset, uiStackID);
    Internal::CachedErrorMessageImpl<char*> message(sbuffer);
    arkErrorLogger.PostCachedError(message, ErrorLogger::kInfo);
}

}
}   // namespace ns_BSScript_Stack_DumpDebugInfo_uint

// @f4 0x142705d40  bsscript/BSScriptStack.cpp:1552
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Stack_PushBlankFrame {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142705d40 (function name and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)


// src: PDB 1.10.155 (policy, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0) delete apPtr;
    }
};

// src: PDB 1.10.155 (policy, Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerAutoPtr
{
    static T* Acquire(T*& arPtr)
    {
        T* pPtr = arPtr;
        arPtr = 0;
        return pPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr) MemoryManager::Instance().Deallocate(apPtr, false);
    }
};

// src: PDB 1.10.155 (class template, member, the constructors, the destructor, the assignment, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    BSTSmartPointer(BSTSmartPointer&& arOther) : pPtr(RefCountPolicy<T>::Acquire(arOther.pPtr)) {}
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;  // 00
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructors, the destructor, operator[],
// Add with its parameter, AddUninitialized, Clear with its parameter, RemoveLast, InitialReserve, InitialSetup,
// ConstructDefaultItems and DestructItems with their parameters)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize) { InitialSetup(aiReserveSize, aiInitialSize); }
    ~BSTArray() { Clear(true); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int Add(T&& arItem)
    {
        unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(std::move(arItem));
        return uiIndex;
    }

    void RemoveLast()
    {
        DestructItems(BSTArrayBase::size - 1, 1);
        --BSTArrayBase::size;
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, BSTArrayBase::size);
            if (abFreeMemory) this->Deallocate();
            BSTArrayBase::size = 0;
        }
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = this->QBuffer() + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T;
            ++item;
        }
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }

    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)
    {
        BSTArrayBase::size = 0;
        unsigned int reserveSize = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
        bool result = InitialReserve(reserveSize);
        if (result && aiInitialSize)
        {
            ConstructDefaultItems(0, aiInitialSize);
            BSTArrayBase::size = aiInitialSize;
        }
        return result;
    }
};

// src: PDB 1.10.155 (class, members, Initialize, QAllocSize, QBuffer and Deallocate with their parameters)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;          // 00
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;  // 08
};

// src: PDB 1.10.155 (class template over the core: the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;  // 00
};

// src: PDB 1.10.155 (class template over BSTArray with the small-array allocator)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

namespace BSScript
{
    class Stack;
    class StackFrame;

    // src: PDB 1.10.155 (class, the union member)
    class TypeInfo
    {
    public:
        union
        {
            unsigned int unknown000;
            void* unknownPtr;
        };
    };

    // src: PDB 1.10.155 (class, members)
    class Variable
    {
    public:
        TypeInfo VarType;          // 00
        unsigned __int64 uiValue;  // 08
    };

    // src: PDB 1.10.155 (class, member, QSize and QPageMemory)
    class MemoryPage
    {
    public:
        unsigned int QSize() const { return uiPageSize; }
        unsigned char* QPageMemory() { return reinterpret_cast<unsigned char*>(this + 1); }
        const unsigned char* QPageMemory() const { return reinterpret_cast<const unsigned char*>(this + 1); }

        unsigned int uiPageSize;  // 00
    };

    // src: PDB 1.10.155 (struct, the nested enumerations and their enumerators, virtual slots 0 to 5)
    struct IMemoryPagePolicy
    {
        enum AllocationStatus
        {
            ALLOC_SUCCESS = 0,
            ALLOC_FAILED = 1,
            ALLOC_WAIT = 2
        };

        enum NewPageStrategy
        {
            STRATEGY_ALLOC_CAN_WAIT = 0,
            STRATEGY_ALLOC_IF_NEEDED = 1
        };

        virtual ~IMemoryPagePolicy();
        virtual unsigned int MaximumPageSize() const = 0;
        virtual unsigned int MaximumStackDepth() const = 0;
        virtual AllocationStatus AllocatePage(unsigned int auiSize, NewPageStrategy aeStrategy, BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& aspPage) = 0;
        virtual AllocationStatus GetLargestAvailablePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& aspPage) = 0;
        virtual void DisposePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& aspPage) = 0;
    };

    // src: PDB 1.10.155 (class, members, the constructor with its parameters)
    class StackFrame
    {
        friend class Stack;

        StackFrame(Stack& arkParent, unsigned int auiSize);

    public:
        Stack& rkParent;             // 00
        StackFrame* pPreviousFrame;  // 08
        uint8_t unknown010[0x30];    // 10
    };

    // src: PDB 1.10.155 (class, the nested struct MemoryPageData with its members and constructors, the nested enumeration
    // PushResult and its enumerators, members, PushBlankFrame with its parameters)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        struct MemoryPageData
        {
            MemoryPageData(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>&& aspPage, unsigned int auiAvailableMemoryInBytes)
                : pPage(std::move(aspPage)), uiAvailableMemoryInBytes(auiAvailableMemoryInBytes)
            {
            }

            MemoryPageData(MemoryPageData&& arOther)
                : pPage(std::move(arOther.pPage)), uiAvailableMemoryInBytes(arOther.uiAvailableMemoryInBytes)
            {
                arOther.uiAvailableMemoryInBytes = 0;
            }

            BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> pPage;  // 00
            unsigned int uiAvailableMemoryInBytes;                      // 08
            uint32_t unknown00c;                                        // 0c
        };

        enum PushResult
        {
            PUSH_SUCCESS = 0,
            PUSH_FAIL = 1,
            PUSH_WAIT = 2
        };

        PushResult PushBlankFrame(unsigned int auiFrameSize, bool abForceAlloc);

        IMemoryPagePolicy& rkPolicy;                   // 08
        uint8_t unknown010[0x8];                        // 10
        BSTSmallArray<MemoryPageData, 3> kPages;        // 18
        unsigned int uiFrames;                          // 58
        uint32_t unknown05c;                            // 5c
        StackFrame* pTop;                               // 60
        uint8_t unknown068[0x40];                       // 68
    };
}

// src: PC_PDB_2019 0x142705d40
BSScript::Stack::PushResult BSScript::Stack::PushBlankFrame(unsigned int auiFrameSize, bool abForceAlloc)
{
    PushResult eResult = PUSH_SUCCESS;
    unsigned int uiOldPageCount = kPages.size;
    unsigned int uiAvailableMemoryInBytes = uiOldPageCount ? kPages[uiOldPageCount - 1].uiAvailableMemoryInBytes : 0;
    unsigned int uiSavedAvailableMemoryInBytes = uiAvailableMemoryInBytes;
    unsigned char* pFrameMemory = 0;

    if (uiAvailableMemoryInBytes < sizeof(StackFrame))
    {
        BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> knewPage;
        IMemoryPagePolicy::AllocationStatus eStatus = rkPolicy.AllocatePage((auiFrameSize + 4) * sizeof(Variable),
            abForceAlloc ? IMemoryPagePolicy::STRATEGY_ALLOC_IF_NEEDED : IMemoryPagePolicy::STRATEGY_ALLOC_CAN_WAIT, knewPage);
        if (eStatus != IMemoryPagePolicy::ALLOC_SUCCESS)
        {
            eStatus = rkPolicy.GetLargestAvailablePage(knewPage);
            if (eStatus != IMemoryPagePolicy::ALLOC_SUCCESS)
                eResult = eStatus == IMemoryPagePolicy::ALLOC_FAILED ? PUSH_FAIL : PUSH_WAIT;
            else if (knewPage->QSize() < sizeof(StackFrame))
            {
                rkPolicy.DisposePage(knewPage);
                eResult = PUSH_WAIT;
            }
        }
        if (eResult == PUSH_SUCCESS)
        {
            uiAvailableMemoryInBytes = knewPage->QSize() - sizeof(StackFrame);
            pFrameMemory = knewPage->QPageMemory();
            kPages.Add(MemoryPageData(std::move(knewPage), uiAvailableMemoryInBytes));
        }
    }
    else
    {
        unsigned int uiLast1 = kPages.size;
        unsigned int uiOffset = kPages[uiLast1 - 1].pPage->QSize() - uiAvailableMemoryInBytes;
        unsigned int uiLast2 = kPages.size;
        pFrameMemory = kPages[uiLast2 - 1].pPage->QPageMemory() + uiOffset;
        uiAvailableMemoryInBytes -= sizeof(StackFrame);
        unsigned int uiLast3 = kPages.size;
        kPages[uiLast3 - 1].uiAvailableMemoryInBytes = uiAvailableMemoryInBytes;
    }

    if (eResult == PUSH_SUCCESS)
    {
    unsigned int uiAvailableFrames = uiAvailableMemoryInBytes >> 4;
    unsigned int uiTakenFrames = uiAvailableFrames < auiFrameSize ? uiAvailableFrames : auiFrameSize;
    unsigned int uiRemainingFrames = auiFrameSize - uiTakenFrames;
    unsigned int uiLast = kPages.size; kPages[uiLast - 1].uiAvailableMemoryInBytes = uiAvailableMemoryInBytes - uiTakenFrames * sizeof(Variable);

    while (uiRemainingFrames != 0 && eResult == PUSH_SUCCESS)
    {
        BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr> knewPage;
        IMemoryPagePolicy::AllocationStatus eStatus = rkPolicy.AllocatePage(uiRemainingFrames * sizeof(Variable),
            abForceAlloc ? IMemoryPagePolicy::STRATEGY_ALLOC_IF_NEEDED : IMemoryPagePolicy::STRATEGY_ALLOC_CAN_WAIT, knewPage);
        if (eStatus == IMemoryPagePolicy::ALLOC_SUCCESS)
        {
            unsigned int uiPageAvailableMemoryInBytes = knewPage->QSize() - uiRemainingFrames * sizeof(Variable);
            kPages.Add(MemoryPageData(std::move(knewPage), uiPageAvailableMemoryInBytes));
            uiRemainingFrames = 0;
        }
        else
        {
            eStatus = rkPolicy.GetLargestAvailablePage(knewPage);
            if (eStatus != IMemoryPagePolicy::ALLOC_SUCCESS)
            {
                eResult = eStatus == IMemoryPagePolicy::ALLOC_FAILED ? PUSH_FAIL : PUSH_WAIT;
            }
            else if (knewPage->QSize() < sizeof(Variable))
            {
                rkPolicy.DisposePage(knewPage);
                eResult = PUSH_WAIT;
            }
            else
            {
                unsigned int uiPageFrames = knewPage->QSize() >> 4;
                unsigned int uiTakenPageFrames = uiPageFrames < uiRemainingFrames ? uiPageFrames : uiRemainingFrames;
                unsigned int uiPageAvailableMemoryInBytes = knewPage->QSize() - uiTakenPageFrames * sizeof(Variable);
                uiRemainingFrames -= uiTakenPageFrames;
                kPages.Add(MemoryPageData(std::move(knewPage), uiPageAvailableMemoryInBytes));
            }
        }
    }

    }

    if (eResult == PUSH_SUCCESS)
    {
        StackFrame* pNewFrame = new (pFrameMemory) StackFrame(*this, auiFrameSize);
        pNewFrame->pPreviousFrame = pTop;
        ++uiFrames;
        pTop = pNewFrame;
    }
    else
    {
        while (kPages.size > uiOldPageCount)
        {
            unsigned int uiLast = kPages.size; rkPolicy.DisposePage(kPages[uiLast - 1].pPage);
            kPages.RemoveLast();
        }
        if (kPages.size != 0)
            kPages[kPages.size - 1].uiAvailableMemoryInBytes = uiSavedAvailableMemoryInBytes;
    }
    return eResult;
}
}   // namespace ns_BSScript_Stack_PushBlankFrame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1427062f0  bsscript/BSScriptStack.cpp:1324
namespace ns_BSScript_Stack_DumpBaseDebugInfo {
struct Scratch;
// src: symbol map
struct CachedErrorMessage;

void BSFixedString_ctor(Scratch* scratch);
void BSFixedString_dtor(Scratch* scratch);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* items, CachedErrorMessage* message, uint32_t count);

// The message's cached text: a string handle built and released around the report.
struct CachedText
{
    const char* entry;
    CachedText() { BSFixedString_ctor((Scratch*)this); }
    ~CachedText() { BSFixedString_dtor((Scratch*)this); }
};

namespace BSScript
{
class LocalICachedErrorMessage;
}

void BSScript_ICachedErrorMessage_ctor(BSScript::LocalICachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(BSScript::LocalICachedErrorMessage* message);

namespace BSScript
{
// src: RTTI BSScript::ICachedErrorMessage
class __declspec(novtable) LocalICachedErrorMessage
{
public:
    LocalICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
    virtual ~LocalICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
    virtual void unk08(CachedText& text) const = 0;
};

namespace Internal
{
// src: RTTI BSScript::Internal::CachedErrorMessageImpl
template <class T>
class CachedErrorMessageImpl : public LocalICachedErrorMessage
{
    T message;
    CachedText cache;

public:
    explicit CachedErrorMessageImpl(T text) : message(text) {}
    virtual void unk08(CachedText& text) const;
};
} // namespace Internal
} // namespace BSScript

struct Variable
{
    uint64_t VarType;
    uint64_t uiValue;
};

// Field names follow the labels this function prints.
struct Stack
{
    uint8_t unk00[0x50];
    uint32_t pageCount;              // 0x50
    uint32_t pad54;
    uint32_t frameCount;             // 0x58
    uint8_t unk5C[0x68 - 0x5C];
    uint32_t state;                  // 0x68
    uint32_t freezeState;            // 0x6C
    Variable returnValue;// 0x70
    uint32_t stackID;                // 0x80
    uint32_t stackType;              // 0x84
    void* unk88;
    void* callback;                  // 0x90
    void* objectToUnbind;            // 0x98
    void DumpBaseDebugInfo(void* logger) const;
};

int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
const char* BSScript_StackStateToString(uint32_t state);
void BSScript_Variable_CastToString(const Variable* value, char* buffer, uint32_t size, bool first, bool second);
extern const char* sNormalC;
extern const char* sPropInitC;
extern const char* sInitEventC;
extern const char* sInvalidC;

static inline void Report(void* logger, const BSScript::LocalICachedErrorMessage& message)
{
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, (CachedErrorMessage*)&message, 0);
}

// Writes a script stack's summary to the error logger, one line per property.
void Stack::DumpBaseDebugInfo(void* arkErrorLogger) const
{
    using BSScript::Internal::CachedErrorMessageImpl;
    char sbuffer[1024];
    BSsprintf_char_uint64(sbuffer, sizeof(sbuffer), "Dumping stack %u:", stackID);
    Report(arkErrorLogger, CachedErrorMessageImpl<char*>(sbuffer));
    BSsprintf_char_uint64(sbuffer, sizeof(sbuffer), "\tFrame count: %u (Page count: %u)", frameCount, pageCount);
    Report(arkErrorLogger, CachedErrorMessageImpl<char*>(sbuffer));

    const char* freeze = "<invalid freeze state>";
    switch (freezeState)
    {
    case 0: freeze = "Unfrozen"; break;
    case 1: freeze = "Freezing"; break;
    case 2: freeze = "Frozen"; break;
    }
    BSsprintf_char_uint64(sbuffer, sizeof(sbuffer), "\tState: %s (Freeze state: %s)", BSScript_StackStateToString(state), freeze);
    Report(arkErrorLogger, CachedErrorMessageImpl<char*>(sbuffer));

    const char* type = sInvalidC;
    switch (stackType)
    {
    case 0: type = sNormalC; break;
    case 1: type = sPropInitC; break;
    case 2: type = sInitEventC; break;
    }
    BSsprintf_char_uint64(sbuffer, sizeof(sbuffer), "\tType: %s", type);
    Report(arkErrorLogger, CachedErrorMessageImpl<char*>(sbuffer));

    char svarString[1024];
    BSScript_Variable_CastToString(&returnValue, svarString, sizeof(svarString), true, false);
    BSsprintf_char_uint64(sbuffer, sizeof(sbuffer), "\tReturn register: %s", svarString);
    Report(arkErrorLogger, CachedErrorMessageImpl<char*>(sbuffer));
    BSsprintf_char_uint64(sbuffer, sizeof(sbuffer), "\tHas stack callback: %s", callback ? "Yes" : "No");
    Report(arkErrorLogger, CachedErrorMessageImpl<char*>(sbuffer));
    BSsprintf_char_uint64(sbuffer, sizeof(sbuffer), "\tHas unbind object: %s", objectToUnbind ? "Yes" : "No");
    Report(arkErrorLogger, CachedErrorMessageImpl<char*>(sbuffer));
    Report(arkErrorLogger, CachedErrorMessageImpl<const char*>("\tStack trace:"));
}
}   // namespace ns_BSScript_Stack_DumpBaseDebugInfo

// @f4 0x142706700  bsscript/BSScriptStack.cpp:1364
namespace ns_BSScript_Stack_DumpFrameDebugInfo {
// Papyrus stack: writes one stack frame (function, line and every local variable
// with its value) to a script error log.
// src: reasoned from the error log calls and the frame/page walks


// Empty string, built by its own constructor.
class CachedString_BSFixedString_ctor : public BSFixedString
{
public:
	CachedString_BSFixedString_ctor();
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

namespace BSScript
{
	class ErrorMessageBase_BSScript_ICachedErrorMessage_dtor
	{
	public:
		virtual ~ErrorMessageBase_BSScript_ICachedErrorMessage_dtor();
	};

	class BSScript_ICachedErrorMessage_ctor_ : public ErrorMessageBase_BSScript_ICachedErrorMessage_dtor
	{
	public:
		BSScript_ICachedErrorMessage_ctor_();
	};

	namespace Internal
	{
		template <class T>
		class CachedErrorMessageImpl : public BSScript_ICachedErrorMessage_ctor_
		{
		public:
			CachedErrorMessageImpl(T value) : message(value) {}

			T message;
			CachedString_BSFixedString_ctor cached;
		};
	}
}

class ErrorLogger
{
public:
	void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(const BSScript::BSScript_ICachedErrorMessage_ctor_& message, int severity);
};

// Script function (native or compiled), reference counted.
class IFunction
{
public:
	virtual ~IFunction();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual bool GetIsNative();
	virtual void Unk48();
	virtual bool GetIsStatic();
	virtual void Unk58();
	virtual void Unk60();
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual bool TranslateIPToLineNumber(uint32_t ip, uint32_t* line);
	virtual bool GetVarNameForStackIndex(uint32_t index, BSFixedString* name);

	uint32_t refCount;
};

struct FunctionCode
{
	uint32_t BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset(uint32_t ip);
};

class ScriptFunction : public IFunction
{
public:
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	FunctionCode code;
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer(T* p) : ptr(0)
	{
		if (p)
		{
			ptr = p;
			_InterlockedIncrement((long*)&p->refCount);
		}
	}
	~BSTSmartPointer()
	{
		if (ptr && _InterlockedDecrement((long*)&ptr->refCount) == 0)
			delete ptr;
	}

	T* ptr;
};

struct Variable
{
	void* type;
	void* value;
};

struct StackFrame
{
	void* unk00;
	void* unk08;
	IFunction* owningFunction;
	void* unk18;
	uint32_t ip;
	uint32_t pad24;
	void* unk28;
	void* unk30;
	uint32_t size;
	uint32_t pad3c;
};

struct StackPage
{
	uint32_t size;
	char data[4];
};

struct PageEntry
{
	StackPage* page;
	uint32_t unk08;
	uint32_t pad0c;
};

void BSScript_Variable_CastToString(const Variable* var, char* out, uint32_t outSize, bool quoteStrings, bool flag);

static bool InPage(const StackPage* p, const StackFrame* frame)
{
	return (const char*)frame >= p->data && (const char*)frame < p->data + p->size;
}

class Stack
{
public:
	void TranslateStackFrame(StackFrame* frame, BSFixedString* name, bool full);
	void DumpFrameDebugInfo(StackFrame* frame, const char* prefix, ErrorLogger* log, bool full);

	void* unk00;
	void* unk08;
	void* unk10;
	uint32_t capacity;
	uint32_t pad1c;
	union
	{
		PageEntry* heapPages;
		PageEntry inlinePages[3];
	};
	uint32_t pageCount;
};

extern "C" const char str_s_s[];
extern "C" const char str_s_IP_u[];
extern "C" const char str_Instruction_u[];
extern "C" const char str_Line_u[];
extern "C" const char str_s_s_s_5[];
extern "C" const char str_s_index_u_s[];

void Stack::DumpFrameDebugInfo(StackFrame* akFrame, const char* asPrefix, ErrorLogger* arkErrorLogger, bool abVerbose)
{
	char sbuffer[0x400];
	CachedString_BSFixedString_ctor stranslatedFrame;
	TranslateStackFrame(akFrame, &stranslatedFrame, abVerbose);
	FormatTextBuffer(sbuffer, 0x400, str_s_s, asPrefix, stranslatedFrame.QString());
	arkErrorLogger->BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript::Internal::CachedErrorMessageImpl<char*>(sbuffer), 0);

	BSTSmartPointer<IFunction> function(akFrame->owningFunction);
	if (abVerbose)
	{
		uint32_t ip = akFrame->ip;
		FormatTextBuffer(sbuffer, 0x400, str_s_IP_u, asPrefix, ip);
		if (!function.ptr->GetIsNative() && !function.ptr->GetIsStatic())
		{
			uint32_t line = static_cast<ScriptFunction*>(function.ptr)->code.BSScript_ByteCode_PackedInstructionStream_GetInstructionNumberForOffset(ip);
			uint32_t len = (uint32_t)strlen(sbuffer);
			FormatTextBuffer(sbuffer + len, sizeof(sbuffer) - len, str_Instruction_u, line);
		}
		uint32_t uilineNumber = 0;
		if (function.ptr->TranslateIPToLineNumber(ip, &uilineNumber))
		{
			uint32_t len = (uint32_t)strlen(sbuffer);
			FormatTextBuffer(sbuffer + len, sizeof(sbuffer) - len, str_Line_u, uilineNumber);
		}
		arkErrorLogger->BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript::Internal::CachedErrorMessageImpl<char*>(sbuffer), 0);
	}

	uint32_t count = akFrame->size;
	uint32_t page = 0;
	bool found = false;
	while (page < pageCount && !found)
	{
		StackPage* p = ((capacity >> 31) ? inlinePages : heapPages)[page].page;
		if ((const char*)akFrame >= p->data && (const char*)akFrame < p->data + p->size)
			found = true;
		else
		{
			found = false;
			++page;
		}
	}
	CachedString_BSFixedString_ctor svarName;
	uint32_t i = 0;
	if (count)
	{
		uint32_t varOffset = 0;
		do
		{
			char svarString[0x3d8];
			uint32_t at = page;
			if (!(at < pageCount && InPage(((capacity >> 31) ? inlinePages : heapPages)[at].page, akFrame)))
			{
				at = 0;
				bool hit = false;
				while (at < pageCount && !hit)
				{
					StackPage* p = ((capacity >> 31) ? inlinePages : heapPages)[at].page;
					if ((const char*)akFrame >= p->data && (const char*)akFrame < p->data + p->size)
						hit = true;
					else
					{
						hit = false;
						++at;
					}
				}
			}
			uint32_t offset = (uint32_t)((const char*)akFrame - ((capacity >> 31) ? inlinePages : heapPages)[at].page->data) + sizeof(StackFrame) + varOffset;
			while (offset + sizeof(Variable) > ((capacity >> 31) ? inlinePages : heapPages)[at].page->size)
			{
				uint32_t used = ((capacity >> 31) ? inlinePages : heapPages)[at].page->size;
				offset += ((capacity >> 31) ? inlinePages : heapPages)[at].unk08 - used;
				++at;
			}
			BSScript_Variable_CastToString((Variable*)(((capacity >> 31) ? inlinePages : heapPages)[at].page->data + offset), svarString, 0x3d8, true, false);
			if (function.ptr && function.ptr->GetVarNameForStackIndex(i, &svarName))
			{
				if (!abVerbose && strlen(svarString) > 2 && svarName.QString()[0] == ':' && svarName.QString()[1] == ':')
					continue;
				char strimmedVarName[0x1e];
				strncpy_s(strimmedVarName, svarName.QString(), 0x1d);
				strimmedVarName[0x1d] = 0;
				FormatTextBuffer(sbuffer, 0x400, str_s_s_s_5, asPrefix, strimmedVarName, svarString);
			}
			else
			{
				FormatTextBuffer(sbuffer, 0x400, str_s_index_u_s, asPrefix, i, svarString);
			}
			arkErrorLogger->BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript::Internal::CachedErrorMessageImpl<char*>(sbuffer), 0);
		} while (++i, varOffset += sizeof(Variable), i < count);
	}
}
}   // namespace ns_BSScript_Stack_DumpFrameDebugInfo

// @f4 0x142707180  bsscript/BSScriptStack.cpp:161
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSScript_AreFunctionsIdenticalForStack {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

template<class T, template<class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template<class T>
struct BSTSmartPointerIntrusiveRefCount;

template<class T0, class T1>
struct BSTTuple
{
    T0 First;
    T1 Second;
};

namespace BSScript
{
class TypeInfo
{
public:
    TypeInfo()
    {
        uData = 0;
        uiUnknown0 = 0;
    }

    union
    {
        uint64_t uData;
        uint32_t uiUnknown0;  // meaning unknown
    };
};

class IFunction : public BSIntrusiveRefCounted
{
public:
    virtual ~IFunction();
    virtual void UnknownVirtual01() = 0;
    virtual void UnknownVirtual02() = 0;
    virtual void UnknownVirtual03() = 0;
    virtual TypeInfo UnknownVirtual04() const = 0;
    virtual uint32_t GetParamCount() const = 0;
    virtual void GetParam(uint32_t auiIndex, BSFixedString& arName, TypeInfo& arType) const = 0;
    virtual void UnknownVirtual07() = 0;
    virtual bool GetIsNative() const = 0;
    virtual bool GetIsStatic() const = 0;
};

namespace ByteCode
{
// The instruction stream has pointer alignment.
class __declspec(align(8)) PackedInstructionStream
{
public:
    uint32_t GetChecksum() const;
};
}

namespace Internal
{
class VDescTable
{
    typedef BSTTuple<BSFixedString, TypeInfo> Entry;

    static const Entry& QEmpty();

public:
    void GetLocal(uint32_t auiIndex, BSFixedString& arName, TypeInfo& arType) const;

    Entry* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};

extern BSTTuple<BSFixedString, TypeInfo> BSScript_Internal_VDescTable_QEmpty_instance;
extern uint32_t BSScript_Internal_VDescTable_QEmpty_local_static_guard;
void atexit_BSScript_Internal_VDescTable_QEmpty_instance();

inline const VDescTable::Entry& VDescTable::QEmpty()
{
    if (!(BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1))
    {
        BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
        new (&BSScript_Internal_VDescTable_QEmpty_instance) Entry();
        atexit(atexit_BSScript_Internal_VDescTable_QEmpty_instance);
    }
    return BSScript_Internal_VDescTable_QEmpty_instance;
}

// @f4-second-body 0x1427094e0
inline void VDescTable::GetLocal(uint32_t auiIndex, BSFixedString& arName, TypeInfo& arType) const
{
    uint32_t uiIndex = usParamCount + auiIndex;
    const Entry& entry = uiIndex < usTotalEntries ? pEntries[uiIndex] : QEmpty();
    arName = entry.First;
    arType = entry.Second;
}

class ScriptFunction : public IFunction
{
public:
    BSFixedString uiUnknown10;  // meaning unknown
    BSFixedString uiUnknown18;  // meaning unknown
    BSFixedString uiUnknown20;  // meaning unknown
    TypeInfo uiUnknown28;  // meaning unknown
    VDescTable uiUnknown30;  // meaning unknown
    uint32_t uiUnknown40;  // meaning unknown
    ByteCode::PackedInstructionStream uiUnknown48;  // meaning unknown
};
}

namespace
{
// src: PC_PDB_2019 0x142707180
bool AreFunctionsIdenticalForStack(
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunction1,
    const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunction2)
{
    IFunction* pFirst = apFunction1.pPtr;
    if (pFirst && apFunction2.pPtr)
    {
        bool bIdentical;
        // Q14: Operand order preserves the call and compare order.
        if (apFunction2.pPtr->UnknownVirtual04().uData == pFirst->UnknownVirtual04().uData
            && apFunction1.pPtr->GetParamCount() == apFunction2.pPtr->GetParamCount())
        {
            const IFunction* pNative1 = apFunction1.pPtr;  // Cache before the other virtual call.
            const bool bNative2 = apFunction2.pPtr->GetIsNative();
            bIdentical = pNative1->GetIsNative() == bNative2
                && apFunction1.pPtr->GetIsStatic() == apFunction2.pPtr->GetIsStatic();
        }
        else
            bIdentical = false;

        for (uint32_t uiParam = 0; bIdentical && uiParam < apFunction1.pPtr->GetParamCount(); ++uiParam)
        {
            BSFixedString sparamName1;
            BSFixedString sparamName2;
            TypeInfo kparamType1;
            TypeInfo kparamType2;
            apFunction1.pPtr->GetParam(uiParam, sparamName1, kparamType1);
            apFunction2.pPtr->GetParam(uiParam, sparamName2, kparamType2);
            bIdentical = sparamName1.pData == sparamName2.pData
                && kparamType2.uData == kparamType1.uData;  // Q14: Compare in the target operand order.
        }

        if (!bIdentical || apFunction1.pPtr->GetIsNative())
            return bIdentical;

        const Internal::ScriptFunction* pFunction1 = static_cast<const Internal::ScriptFunction*>(apFunction1.pPtr);
        const Internal::ScriptFunction* pFunction2 = static_cast<const Internal::ScriptFunction*>(apFunction2.pPtr);
        const Internal::VDescTable& table1 = pFunction1->uiUnknown30;
        const Internal::VDescTable& table2 = pFunction2->uiUnknown30;
        // Q14: Keep the first count on the ScriptFunction access path for load scheduling.
        bIdentical = pFunction1->uiUnknown30.usTotalEntries - pFunction1->uiUnknown30.usParamCount
            == table2.usTotalEntries - table2.usParamCount;

        for (uint32_t uiLocal = 0; bIdentical && uiLocal < static_cast<uint32_t>(table1.usTotalEntries - table1.usParamCount); ++uiLocal)
        {
            BSFixedString slocalName1;
            BSFixedString slocalName2;
            TypeInfo klocalType1;
            TypeInfo klocalType2;
            table1.GetLocal(uiLocal, slocalName1, klocalType1);
            table2.GetLocal(uiLocal, slocalName2, klocalType2);
            bIdentical = slocalName1.pData == slocalName2.pData
                && klocalType2.uData == klocalType1.uData;  // Q14: Compare in the target operand order.
        }

        // Q14: Operand order preserves the checksum call order.
        if (bIdentical && pFunction1->uiUnknown48.GetChecksum() == pFunction2->uiUnknown48.GetChecksum())
            return true;
        return false;
    }

    if (!pFirst && !apFunction2.pPtr)
        return true;
    return false;
}
}
}
}   // namespace ns_BSScript_AreFunctionsIdenticalForStack
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1427076c0  bsscript/BSScriptStack.cpp:1280
namespace ns_BSScriptStack_lambda_299489c7_operator_call {
namespace BSStringPool
{
    class Entry;
}



// src: PDB 1.10.155 (class, the reference count, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct, Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor and the members)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther);
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs);

    void SetPtr(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            pPtr = apPtr;
            RefCountPolicy<T>::Acquire(apPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
    }

    T* GetPtr() const { return pPtr; }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (FixedLengthMemoryManagementPol: the member, the constructor, the destructor and Deallocate)
template <class T, int CAPACITY>
class FixedLengthMemoryManagementPol
{
protected:
    FixedLengthMemoryManagementPol() {}
    ~FixedLengthMemoryManagementPol() {}
    void Deallocate(T*& arpString) { arpString = 0; }

public:
    T pMemberString[CAPACITY];
};

// src: PDB 1.10.155 (BSStringT over its memory policy: the members, the constructor, the destructor and QString);
// src: PC_PDB_2019 0x140550b00 (SPrintF)
template <class T, int CAPACITY, template <class, int> class TMemoryPolicy>
class BSStringT : private TMemoryPolicy<T, CAPACITY>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT()
    {
        if (pString)
            TMemoryPolicy<T, CAPACITY>::Deallocate(pString);
    }

    const T* QString() const { return pString ? pString : ""; }
    int SPrintF(const char* apFormat, ...);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (BSStaticStringT and its constructor)
template <unsigned int CAPACITY>
class BSStaticStringT : public BSStringT<char, CAPACITY, FixedLengthMemoryManagementPol>
{
public:
    BSStaticStringT() {}
};

namespace BSScript
{
    class ErrorLogger;
    class Stack;
    class StackFrame;
    class TypeInfo;

    namespace Internal
    {
        class VirtualMachine;
    }

    // src: PDB 1.10.155 (class, base, the destructor, virtual slots 0 to 20 and the size, 0x10)
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        enum CallResult;
        enum FunctionType;

        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
        virtual const BSFixedString& GetObjectTypeName() const = 0;
        virtual const BSFixedString& GetStateName() const = 0;
        virtual TypeInfo GetReturnType() const = 0;
        virtual unsigned int GetParamCount() const = 0;
        virtual void GetParam(unsigned int, BSFixedString&, TypeInfo&) const = 0;
        virtual unsigned int GetStackFrameSize() const = 0;
        virtual bool GetIsNative() const = 0;
        virtual bool GetIsStatic() const = 0;
        virtual bool GetIsEmpty() const = 0;
        virtual FunctionType GetFunctionType() const = 0;
        virtual unsigned int GetUserFlags() const = 0;
        virtual const BSFixedString& GetDocString() const = 0;
        virtual void InsertLocals(StackFrame&) const = 0;
        virtual CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>&, ErrorLogger&, Internal::VirtualMachine&,
                                bool) const = 0;
        virtual const BSFixedString& GetSourceFilename() const = 0;
        virtual bool TranslateIPToLineNumber(unsigned int, unsigned int&) const = 0;
        virtual bool GetVarNameForStackIndex(unsigned int, BSFixedString&) const = 0;
        virtual bool CanBeCalledFromTasklets() const = 0;
        virtual void SetCallableFromTasklets(bool) = 0;
    };

    // src: PDB 1.10.155 (class, base and the size, 0xa8; untouched ranges are gaps named by their offset)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        uint8_t unknown004[0x4];
        uint8_t unknown008[0x78];
        unsigned int uiStackID;  // 80
        uint8_t unknown084[0x24];
    };

    // src: PDB 1.10.155 (class, members and the size, 0x40; untouched ranges are gaps named by their offset)
    class StackFrame
    {
    public:
        Stack& rkParent;       // 00
        StackFrame* pPreviousFrame;  // 08
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> pOwningFunction;  // 10
        uint8_t unknown018[0x28];
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSScript::Stack::DumpVarsPointingAtObjToLog.
// src: PDB 1.10.155 (the lambda type and its captures)
class lambda_299489c7fc39f925edd3aa5540d66d13
{
public:
    const char* apLinePrefix;
    unsigned int& curFrameIndex;
    int& curVarIndex;
    const BSScript::StackFrame*& pcurFrame;
    const BSScript::Stack* __this;

    void operator()(BSFixedString& arPrefix) const;
};

// src: PDB 1.10.155 0x1427076c0
void lambda_299489c7fc39f925edd3aa5540d66d13::operator()(BSFixedString& arPrefix) const
{
    // Q14: the counted copy of the frame's function, kept for the bytes (the PDB lists no such local)
    BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount> spFunction;
    spFunction.SetPtr(pcurFrame->pOwningFunction.GetPtr());
    BSFixedString varName;
    if (curVarIndex == -1)
    {
        varName << "self";
    }
    else if (!spFunction->GetVarNameForStackIndex(curVarIndex, varName))
    {
        varName << "<unknown>";
    }

    BSStaticStringT<1024> buffer;
    buffer.SPrintF("%s[Stack %u frame %u] %s.%s.%s().%s", apLinePrefix, __this->uiStackID, curFrameIndex,
                   spFunction->GetObjectTypeName().QString(), spFunction->GetStateName().QString(),
                   spFunction->GetName().QString(), varName.QString());
    arPrefix << buffer.QString();
}
}   // namespace ns_BSScriptStack_lambda_299489c7_operator_call

// @f4 0x142709140  bsscript/BSScriptStack.cpp:268
namespace ns_BSScript_StackFrame_Clear {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;   // 00
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
        {
            __assume(apObject != 0);   // project rules: __assume (drops the redundant null test of delete)
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pold = pObject;
            pObject = apObject;
            if (apObject)
                RefManager::Acquire(apObject);
            if (pold)
                RefManager::Release(pold);
        }
        return *this;
    }

    T* pObject;
};

// stand-in for BSTSmallArray<T, N> (heap allocator with an in-place buffer; the high capacity bit marks local storage)
template <class T, unsigned int N>
class LocalBSTSmallArray
{
public:
    T* GetData() { return bLocal ? kLocal : pHeap; }
    const T* GetData() const { return bLocal ? reinterpret_cast<const T*>(kLocal) : pHeap; }
    const T& operator[](unsigned int auiIndex) const { return GetData()[auiIndex]; }
    unsigned int size() const { return uiSize; }

    unsigned int uiCapacity : 31;   // 00
    unsigned int bLocal : 1;
    union
    {
        T* pHeap;
        char kLocal[N * sizeof(T)];
    };                              // 08
    unsigned int uiSize;            // 08 + N * sizeof(T)
};

namespace BSScript
{
    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable();

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }

    private:
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();
    };

    class ObjectTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        virtual ~ObjectTypeInfo();
    };

    class Stack;

    class StackFrame
    {
    public:
        void Clear();

        Stack& rkParent;                                   // 00
        StackFrame* pPreviousFrame;                        // 08
        BSTSmartPointer<IFunction> pOwningFunction;        // 10
        BSTSmartPointer<ObjectTypeInfo> pOwningObjectType; // 18
        unsigned int uiIP;                                 // 20
        Variable kSelf;                                    // 28
        unsigned int uiSize;                               // 38
        bool bInstructionsValid;                           // 3C
    };

    namespace Internal
    {
        class MemoryPage
        {
        public:
            unsigned int uiPageSize;   // 00
            char cMemory[4];           // 04
        };
    }

    struct StackMemoryPageData
    {
        Internal::MemoryPage* pPage;          // 00
        unsigned int uiAvailableMemoryInBytes; // 08
    };

    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const
        {
            unsigned int uiPage = 0;
            bool bFound = false;
            while (uiPage < kStackMemoryPages.size() && !bFound)
            {
                const Internal::MemoryPage* ppage = kStackMemoryPages[uiPage].pPage;
                if (reinterpret_cast<const char*>(apFrame) >= ppage->cMemory && reinterpret_cast<const char*>(apFrame) < ppage->cMemory + ppage->uiPageSize)
                    bFound = true;
                else
                {
                    bFound = false;
                    ++uiPage;
                }
            }
            return uiPage;
        }

        __forceinline void CalculateVariablePosition(const StackFrame* apFrame, unsigned int auiIndex, unsigned int& aruiPage, unsigned int& aruiOffset) const
        {
            const Internal::MemoryPage* ppage;
            if (aruiPage >= kStackMemoryPages.size() || reinterpret_cast<const char*>(apFrame) < (ppage = kStackMemoryPages[aruiPage].pPage)->cMemory || reinterpret_cast<const char*>(apFrame) >= ppage->cMemory + ppage->uiPageSize)
                aruiPage = GetPageForFrame(apFrame);
            aruiOffset = static_cast<unsigned int>(reinterpret_cast<const char*>(apFrame + 1) + auiIndex * sizeof(Variable) - kStackMemoryPages[aruiPage].pPage->cMemory);
            while (aruiOffset + sizeof(Variable) > kStackMemoryPages[aruiPage].pPage->uiPageSize)
            {
                unsigned int uiPageSize = kStackMemoryPages[aruiPage].pPage->uiPageSize;
                aruiOffset += kStackMemoryPages[aruiPage].uiAvailableMemoryInBytes - uiPageSize;
                ++aruiPage;
            }
        }

        __forceinline Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint)
        {
            unsigned int uiOffset = 0;
            CalculateVariablePosition(apFrame, auiIndex, auiPageHint, uiOffset);
            return *reinterpret_cast<Variable*>(kStackMemoryPages[auiPageHint].pPage->cMemory + uiOffset);
        }

        uint8_t pad00[0x18];
        LocalBSTSmallArray<StackMemoryPageData, 3> kStackMemoryPages;   // 18
    };
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

// the inline accessor around the shared `static BSScript::Variable noneVar;`
inline const BSScript::Variable& NoneVar()
{
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

// src: PC_PDB_2019 0x142709140
void BSScript::StackFrame::Clear()
{
    AutoMemContext kContext(0x12);
    pOwningFunction = 0;
    pOwningObjectType = 0;
    kSelf = NoneVar();
    unsigned int uiPage = rkParent.GetPageForFrame(this);
    for (unsigned int i = 0; i < uiSize; ++i)
        rkParent.GetStackFrameVariable(this, i, uiPage) = NoneVar();
}
}   // namespace ns_BSScript_StackFrame_Clear
