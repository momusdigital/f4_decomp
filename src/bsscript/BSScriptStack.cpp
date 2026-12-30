// Functions of bsscript/BSScriptStack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <intrin.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <new>
#include "BSSpinLock.h"
#include "shared/ArrayCount.h"
#include "shared/DatabaseHandles.h"
#include "shared/InitObject.h"
#include "shared/RefStub.h"
#include "shared/SavedContext.h"
#include "shared/Scratch.h"
#include "BSTArray_inst.h"

// @f4 0x142701ac0  bsscript/BSScriptStack.cpp:239
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_IStackCallbackFunctor_vftable[];
}

void BSScript_IStackCallbackFunctor_dtor(void* self)
{
    *(void**)self = BSScript_IStackCallbackFunctor_vftable;
}

// @f4 0x142701ae0  bsscript/BSScriptStack.cpp:245
namespace ns_BSScript_IStackCallbackFunctor_CanSave {
namespace BSScript {
class IStackCallbackFunctor;

// src: RTTI and the Fallout 4 modding community scripting interface
bool CanSave(const IStackCallbackFunctor*)
{
    return false;
}
}
}   // namespace ns_BSScript_IStackCallbackFunctor_CanSave

// @f4 0x142701af0  bsscript/BSScriptStack.cpp:251
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSScript_IProfilePolicy_vftable[];
}

void BSScript_IProfilePolicy_dtor(void* self)
{
    *(void**)self = BSScript_IProfilePolicy_vftable;
}

// @f4 0x142701b10  bsscript/BSScriptStack.cpp:259
namespace ns_BSScript_StackFrame_ctor {
void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace BSScript
{
class Variable;
extern Variable BSScript_Variable_QNoneValue_noneVar;
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;

class IFunction;
class ObjectTypeInfo;
struct IMemoryPagePolicy;
class IProfilePolicy;
class Stack;

// src: reasoned names for the tagged script type
class TypeInfo
{
public:
    TypeInfo() : complexType(nullptr) { SetNone(); }

    void ClearComplexType() { complexType = nullptr; }
    void SetNone() { rawType = None; }

private:
    enum RawType { None };

    union {
        void* complexType;
        RawType rawType;
    };
};

// src: PC_PDB_2019 0x140c04000
class Variable
{
public:
    Variable() : type(), data(0) {}
    ~Variable();

    static const Variable& QNoneValue()
    {
        unsigned int initialized = BSScript_Variable_QNoneValue_local_static_guard;
        if ((initialized & 1) == 0) {
            initialized |= 1;
            BSScript_Variable_QNoneValue_noneVar.type.ClearComplexType();
            void (*destroyNone)() = atexit_BSScript_Variable_QNoneValue_noneVar;
            BSScript_Variable_QNoneValue_noneVar.type.SetNone();
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = initialized;
            atexit(destroyNone);
        }
        return BSScript_Variable_QNoneValue_noneVar;
    }

    Variable& operator=(const Variable& other)
    {
        Assign(other);
        return *this;
    }

private:
    void Assign(const Variable& other) throw();

    TypeInfo type;
    uint64_t data;
};

// src: PC_PDB_2019 0x142701b10
class StackFrame
{
    friend class Stack;

    StackFrame(Stack& arkParent, unsigned int auiSize);

    Stack& rkParent;
    StackFrame* pPreviousFrame;
    IFunction* pOwningFunction;
    ObjectTypeInfo* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

// src: PC_PDB_2019 0x14271d880
class MemoryPage
{
public:
    bool Contains(const StackFrame* frame) const
    {
        const char* address = reinterpret_cast<const char*>(frame);
        return address >= data && address < data + size;
    }

    unsigned int size;
    char data[1];
};

// src: PC_PDB_2019 0x142704000
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* frame) const
    {
        const unsigned int pageCount = kPages.size;
        bool found = false;
        unsigned int pageIndex = 0;
        while (pageIndex < pageCount && !found) {
            if (kPages[pageIndex].page->Contains(frame)) {
                found = true;
            } else {
                found = false;
                ++pageIndex;
            }
        }
        return pageIndex;
    }

private:
    friend class StackFrame;

    // src: reasoned names for the page and unused bytes at its end
    struct MemoryPageData
    {
        MemoryPage* page;
        unsigned int unusedBytes;
    };

    // src: reasoned names for small-array storage
    struct PageAllocator
    {
        unsigned int capacity : 31;
        unsigned int usesInlineStorage : 1;
        union {
            MemoryPageData* heap;
            MemoryPageData local[3];
        };

        const MemoryPageData& operator[](unsigned int index) const
        {
            return GetData()[index];
        }

        const MemoryPageData* GetData() const
        {
            if (usesInlineStorage) {
                return local;
            }
            return heap;
        }
    };

    struct PageArray : PageAllocator, BSTArrayBase
    {};

    unsigned int refCount;
    IMemoryPagePolicy& rkPolicy;
    IProfilePolicy* pProfilePolicy;
    PageArray kPages;
};

// src: PC_PDB_2019 0x142701b10
StackFrame::StackFrame(Stack& arkParent, unsigned int auiSize)
    : rkParent(arkParent),
      pPreviousFrame(nullptr),
      pOwningFunction(nullptr),
      pOwningObjectType(nullptr),
      uiIP(0),
      kSelf(),
      uiSize(auiSize),
      bInstructionsValid(true)
{
    unsigned int pageIndex = arkParent.GetPageForFrame(this);
    unsigned int index = 0;
    if (auiSize != 0) {
        do {
            const Variable& none = Variable::QNoneValue();
            Stack& parent = rkParent;
            unsigned int variablePage = pageIndex;
            if (variablePage >= parent.kPages.size ||
                !parent.kPages[variablePage].page->Contains(this)) {
                variablePage = parent.GetPageForFrame(this);
            }

            const char* pageMemory = parent.kPages[variablePage].page->data;
            const char* variables = reinterpret_cast<const char*>(this + 1);
            unsigned int variableOffset = index * static_cast<unsigned int>(sizeof(Variable));
            unsigned int offset = variableOffset + static_cast<unsigned int>(variables - pageMemory);
            while (offset + sizeof(Variable) > parent.kPages[variablePage].page->size) {
                const unsigned int pageSize = parent.kPages[variablePage].page->size;
                offset += parent.kPages[variablePage].unusedBytes - pageSize;
                ++variablePage;
            }
            *reinterpret_cast<Variable*>(parent.kPages[variablePage].page->data + offset) = none;
            ++index;
        } while (index < uiSize);
    }
}
}
}   // namespace ns_BSScript_StackFrame_ctor

// @f4 0x142701d60  bsscript/BSScriptStack.cpp:286
namespace ns_BSScript_StackFrame_InitFrame {
struct StackFrame;
struct ObjectTypeInfo {
  virtual ~ObjectTypeInfo();
  long references;
};

struct ScriptName;
struct ScriptTypeInfo;
struct IFunction : ObjectTypeInfo {
  virtual const ScriptName &GetName() const = 0;
  virtual const ScriptName &GetObjectTypeName() const = 0;
  virtual const ScriptName &GetStateName() const = 0;
  virtual ScriptTypeInfo GetReturnType() const = 0;
  virtual unsigned GetParamCount() const = 0;
  virtual void GetParam(unsigned index, ScriptName &name,
                        ScriptTypeInfo &type) const = 0;
  virtual unsigned GetStackFrameSize() const = 0;
  virtual bool GetIsNative() const = 0;
  virtual bool GetIsStatic() const = 0;
  virtual bool GetIsEmpty() const = 0;
  virtual unsigned GetFunctionType() const = 0;
  virtual unsigned GetUserFlags() const = 0;
  virtual const ScriptName &GetDocString() const = 0;
  virtual void InsertLocals(StackFrame &frame) const = 0;
};

template <class T> struct ScriptPtr {
  T *object;
  void assign(T *next) {
    T *old = object;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->references);
      object = next;
      if (old && !_InterlockedDecrement(&old->references))
        delete old;
    }
  }
};

struct Variable {
  unsigned long long type, data;
};
extern void BSScript_Variable_Assign(Variable &dst, const Variable &src);

struct StackPage {
  unsigned size;
  char *begin() { return reinterpret_cast<char *>(this + 1); }
  bool contains(char *address) {
    return address >= begin() && address < begin() + size;
  }
};
struct PageEntry {
  StackPage *page;
  unsigned availableBytes;
};
struct Stack {
  long references;
  void *memoryPagePolicy;
  void *profilePolicy;
  struct PageList {
    unsigned capacity;
    union {
      PageEntry *heap;
      PageEntry local[3];
    } pages;
    unsigned count;
    PageEntry &page(unsigned i) {
      return (capacity >> 31 ? pages.local : pages.heap)[i];
    }
  } list;
  PageEntry &page(unsigned i) { return list.page(i); }
  unsigned find(char *address) {
    unsigned i = 0;
    bool found = false;
    while (i < list.count && !found) {
      found = page(i).page->contains(address);
      if (!found)
        ++i;
    }
    return i;
  }
};
struct StackFrame {
  Stack *stack;
  StackFrame *previous;
  ScriptPtr<IFunction> function;
  ScriptPtr<ObjectTypeInfo> owner;
  unsigned instructionPointer;
  Variable self;
  unsigned variableCount;
  bool instructionsValid;
};
struct FrameArgs {
  void *allocator;
  Variable *values;
  unsigned long long capacity;
  unsigned count;
};

bool BSScript_StackFrame_InitFrame(StackFrame &frame, const ScriptPtr<IFunction> &apFunc,
                   const ScriptPtr<ObjectTypeInfo> &apObjType,
                   const Variable &akSelf, const FrameArgs &akArguments) {
  frame.function.assign(apFunc.object);
  frame.owner.assign(apObjType.object);
  BSScript_Variable_Assign(frame.self, akSelf);
  bool success = true;
  unsigned hint = frame.stack->find(reinterpret_cast<char *>(&frame));
  for (unsigned i = 0; success && i < akArguments.count; ++i) {
    success = i < frame.variableCount;
    if (success) {
      Stack *stack = frame.stack;
      char *address = reinterpret_cast<char *>(&frame);
      unsigned page = hint;
      if (!(page < stack->list.count &&
            stack->page(page).page->contains(address)))
        page = stack->find(address);
      unsigned offset =
          static_cast<unsigned>(
              address - reinterpret_cast<char *>(stack->page(page).page)) +
          (sizeof(StackFrame) - sizeof(StackPage)) +
          i * static_cast<unsigned>(sizeof(Variable));
      while (offset + sizeof(Variable) > stack->page(page).page->size) {
        unsigned size = stack->page(page).page->size;
        unsigned available = stack->page(page).availableBytes;
        offset += available - size;
        ++page;
      }
      Variable &dst = *reinterpret_cast<Variable *>(
          stack->page(page).page->begin() + offset);
      BSScript_Variable_Assign(dst, akArguments.values[i]);
    }
  }
  if (success)
    apFunc.object->InsertLocals(frame);
  return success;
}
}   // namespace ns_BSScript_StackFrame_InitFrame

// @f4 0x142703960  bsscript/BSScriptStack.cpp:687
namespace ns_BSScript_Stack_ctor {
// src: PC_PDB_2019 0x142703960 (BSScript/BSScriptStack.cpp)
// BSScript::Stack::Stack: an empty script stack with its page policy, profiler, id, type, completion callback and the
// object to unbind when it finishes.

// BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet)
void BSTArrayBase_ctor(BSTArrayBase* apArray);

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    long uiRefCount;   // 00
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRHS) : pPtr(aRHS.pPtr)
    {
        if (aRHS.pPtr)
            RefManager<T>::Acquire(aRHS.pPtr);
    }

    T* pPtr;   // 00
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: inline storage flagged in the top bit of the capacity)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    unsigned int uiCapacity;   // 00
    union
    {
        void* pHeap;
        char cLocal[N];
    } Data;                    // 08
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>
{
public:
    BSTSmallArray() { BSTArrayBase_ctor(&kBase); }

    BSTArrayBase kBase;   // after the allocator
};

namespace BSScript
{
    struct IMemoryPagePolicy;
    class IProfilePolicy;
    class StackFrame;

    namespace Internal
    {
        class CodeTasklet;
    }

    // src: PC_PDB_2019 (reduced)
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();

        void IncRef() { kRefCount.IncRef(); }

        BSIntrusiveRefCounted kRefCount;   // 08
    };

    // src: PC_PDB_2019 (reduced)
    class Object
    {
    public:
        void IncRef();
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNoneType = 0
        };

        TypeInfo() : uiRawType(0) {}

        union
        {
            unsigned __int64 uiRawType;   // 00
            RawType eRawType;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable)
    class Variable
    {
    public:
        Variable()
        {
            varType.eRawType = TypeInfo::kNoneType;
            value.p = 0;
        }

        TypeInfo varType;   // 00
        union
        {
            void* p;
            int i;
        } value;            // 08
    };

    // src: PC_PDB_2019
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        enum StackType
        {
        };

        enum State
        {
        };

        enum FreezeState
        {
        };

        // src: PC_PDB_2019 (16-byte page record)
        struct MemoryPageData
        {
            void* pPage;                  // 00
            unsigned int uiAvailable;     // 08
        };

        Stack(IMemoryPagePolicy& arkPagePolicy, IProfilePolicy* apProfilePolicy, unsigned int auiStackID,
              StackType aeStackType, const BSTSmartPointer<IStackCallbackFunctor>& akCallback,
              const BSTSmartPointer<Object>& akObjToUnbind);

        IMemoryPagePolicy& rkPolicy;                               // 08
        IProfilePolicy* pProfilePolicy;                            // 10
        BSTSmallArray<MemoryPageData, 3> kPages;                   // 18
        unsigned int uiFrames;                                     // 58
        StackFrame* pTop;                                          // 60
        State eState;                                              // 68
        FreezeState eFreezeState;                                  // 6c
        Variable kReturnValue;                                     // 70
        unsigned int uiStackID;                                    // 80
        StackType eStackType;                                      // 84
        BSTSmartPointer<Internal::CodeTasklet> pOwningTasklet;     // 88
        BSTSmartPointer<IStackCallbackFunctor> kCallback;          // 90
        BSTSmartPointer<Object> kObjToUnbind;                      // 98
        BSTSmartPointer<Stack> kNextStack;                         // a0
    };

    Stack::Stack(IMemoryPagePolicy& arkPagePolicy, IProfilePolicy* apProfilePolicy, unsigned int auiStackID,
                 StackType aeStackType, const BSTSmartPointer<IStackCallbackFunctor>& akCallback,
                 const BSTSmartPointer<Object>& akObjToUnbind) :
        rkPolicy(arkPagePolicy),
        pProfilePolicy(apProfilePolicy),
        uiFrames(0),
        pTop(0),
        eState(State(0)),
        eFreezeState(FreezeState(0)),
        uiStackID(auiStackID),
        eStackType(aeStackType),
        kCallback(akCallback),
        kObjToUnbind(akObjToUnbind)
    {
    }
}
}   // namespace ns_BSScript_Stack_ctor

// @f4 0x142703a20  bsscript/BSScriptStack.cpp:695
namespace ns_BSScript_Stack_dtor {
extern __declspec(thread) uint32_t etMemContextS;

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* initState);

struct ContextSlot {
    uint32_t old;
    explicit ContextSlot(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
};

class Counted {
public:
    virtual ~Counted();
    long refCount;
};

struct Storage;
struct Block;
struct Stack {
    uint8_t pad00[0x18];
    uint8_t part18[0x38];
    uint8_t part50[0x20];
    uint8_t part70[0x18];
    Counted* shared88;
    Counted* shared90;
    Block* block98;
    Storage* storageA0;
};

bool BSScript_Stack_PopFrame(Stack* o);
void BSTSmartPointerIntrusiveRefCount_BSScript_Stack_Release(Storage* s);
uint32_t BSScript_Object_DecRef(Block* b);
void BSScript_Object_dtor(Block* b);
void BSScript_Variable_Cleanup(void* p);
void BSTArray_Clear_Stack(void* p, bool flag);
void BSTArrayBase_dtor(void* p);

void BSScript_Stack_dtor(Stack* self)
{
    ContextSlot context(0x12);
    while (BSScript_Stack_PopFrame(self)) {
    }
    context.Restore();
    BSTSmartPointerIntrusiveRefCount_BSScript_Stack_Release(self->storageA0);
    Block* block = self->block98;
    if (block) {
        if (BSScript_Object_DecRef(block) == 0) {
            BSScript_Object_dtor(block);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(block, false);
        }
    }
    Counted* shared = self->shared90;
    if (shared) {
        if (_InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    shared = self->shared88;
    if (shared) {
        if (_InterlockedDecrement(&shared->refCount) == 0)
            delete shared;
    }
    BSScript_Variable_Cleanup(self->part70);
    BSTArray_Clear_Stack(self->part18, true);
    BSTArrayBase_dtor(self->part50);
}
}   // namespace ns_BSScript_Stack_dtor

// @f4 0x142703b30  bsscript/BSScriptStack.cpp:708
namespace ns_BSScript_Stack_PopFrame {
extern __declspec(thread) unsigned etMemContextS;
struct ScriptMemoryContext {
  unsigned previous;
  ScriptMemoryContext() : previous(etMemContextS) { etMemContextS = 18; }
  void Restore() { etMemContextS = previous; }
};

namespace BSScript {
class Variable {
public:
  uint64_t type, value;
};
class IFunction {
public:
  virtual ~IFunction();
  virtual const BSFixedString &GetName() const = 0;
  virtual const BSFixedString &GetObjectTypeName() const = 0;
  virtual const BSFixedString &GetStateName() const = 0;
  volatile long refCount;
};
class IProfilePolicy {
public:
  virtual ~IProfilePolicy();
  virtual void StackFramePushQueued(unsigned, unsigned,
                                    const class FunctionCallQueryPointer &) = 0;
  virtual void StackFramePushed(unsigned, unsigned, const Variable &,
                                const BSFixedString &, const BSFixedString &,
                                const BSFixedString &) = 0;
  virtual void StackFramePopQueued(unsigned, unsigned, const Variable &,
                                   const BSFixedString &, const BSFixedString &,
                                   const BSFixedString &) = 0;
  virtual void StackFramePopped(unsigned, unsigned, const Variable &,
                                const BSFixedString &, const BSFixedString &,
                                const BSFixedString &) = 0;
};
class Stack;
class StackFrame {
public:
  Stack &rkParent;
  StackFrame *pPreviousFrame;
  IFunction *pOwningFunction;
  void *pOwningObjectType;
  unsigned uiIP;
  Variable kSelf;
  unsigned uiSize;
  bool bInstructionsValid;
  void Clear();
};
struct MemoryPage {
  unsigned size;
  char data[1];
};
class IMemoryPagePolicy {
public:
  virtual ~IMemoryPagePolicy();
  virtual unsigned MaximumStackDepth() const = 0;
  virtual unsigned StackLimitSlot2() const = 0;
  virtual unsigned AllocatePage(unsigned, unsigned, MemoryPage *&) = 0;
  virtual unsigned GetLargestAvailablePage(MemoryPage *&) = 0;
  virtual void DisposePage(MemoryPage *&) = 0;
};
class Stack {
public:
  struct MemoryPageData {
    MemoryPage *page;
    unsigned availableMemoryInBytes;
  };
  struct PageArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
      MemoryPageData *heap;
      MemoryPageData pages[3];
    };
    unsigned size;
    MemoryPageData &operator[](unsigned i) { return (local ? pages : heap)[i]; }
    void BSTArray_RemoveLast_Stack();
  };
  unsigned refCount;
  IMemoryPagePolicy &rkPolicy;
  IProfilePolicy *pProfilePolicy;
  PageArray kPages;
  unsigned uiFrames;
  StackFrame *pTop;
  unsigned eState, eFreezeState;
  Variable kReturnValue;
  unsigned uiStackID;
  unsigned GetPageForFrame(const StackFrame *) const;
  bool PopFrame();
};

// src: PC_PDB_2019 0x142703b30
bool Stack::PopFrame() {
  ScriptMemoryContext context;
  bool popped = false;
  if (uiFrames > 0 && kPages.size > 0 && pTop) {
    if (pProfilePolicy) {
      IFunction *function = pTop->pOwningFunction;
      if (function) {
        _InterlockedIncrement(&function->refCount);
        StackFrame *profiled = pTop;
        pProfilePolicy->StackFramePopped(
            uiStackID, uiFrames - 1, profiled->kSelf,
            function->GetObjectTypeName(), function->GetStateName(),
            function->GetName());
        if (_InterlockedDecrement(&function->refCount) == 0)
          delete function;
      }
    }
    StackFrame *frame = pTop;
    pTop = frame->pPreviousFrame;
    unsigned bytes = sizeof(StackFrame) + frame->uiSize * sizeof(Variable);
    frame->Clear();
    unsigned first = GetPageForFrame(frame);
    if (reinterpret_cast<char *>(frame) != kPages[first].page->data)
      ++first;
    for (unsigned i = kPages.size - 1; i >= first && kPages.size > 0; --i) {
      unsigned pageSize = kPages[i].page->size;
      unsigned available = kPages[i].availableMemoryInBytes;
      bytes += available - pageSize;
      rkPolicy.DisposePage(kPages[i].page);
      kPages.BSTArray_RemoveLast_Stack();
    }
    if (bytes && first) {
      memset(frame, 0, bytes);
      kPages[first - 1].availableMemoryInBytes += bytes;
    }
    --uiFrames;
    popped = true;
  }
  context.Restore();
  return popped;
}
} // namespace BSScript
}   // namespace ns_BSScript_Stack_PopFrame

// @f4 0x142703d70  bsscript/BSScriptStack.cpp:782
namespace ns_BSScript_Stack_PushFrame {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};



template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSScript {

class TypeInfo {
public:
    uint64_t uiRawType;
};

class Variable {
public:
    TypeInfo VarType;
    uint64_t uiValue;
};

class ObjectTypeInfo;

class IFunction {
public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const = 0;
    virtual const BSFixedString& GetObjectTypeName() const = 0;
    virtual const BSFixedString& GetStateName() const = 0;
    virtual TypeInfo GetReturnType() const = 0;
    virtual uint32_t GetParamCount() const = 0;
    virtual void GetParam(uint32_t auiIndex, BSFixedString& aName, TypeInfo& aType) const = 0;
    virtual uint32_t GetStackFrameSize() const = 0;
};

class IProfilePolicy {
public:
    virtual ~IProfilePolicy();
    virtual void StackFramePushQueued(uint32_t auiStackID, uint32_t auiFrameNumber, const void* apCallQuery) = 0;
    virtual void StackFramePushed(uint32_t auiStackID, uint32_t auiFrameNumber, const Variable& akSelf, const BSFixedString& asScriptName, const BSFixedString& asStateName, const BSFixedString& asFunctionName) = 0;
};

class IMemoryPagePolicy;

// Stand-in for BSTSmallArray<Stack::MemoryPageData,3> (0x40 bytes).
struct MemoryPageData {
    void* pPage;
    uint32_t uiPageSize;
};
struct MemoryPages {
    uint32_t uiBufferSize;
    union {
        void* pHeapBuffer;
        MemoryPageData kLocal[3];
    };
    uint32_t uiSize;
};

class StackFrame {
    bool InitFrame(const BSTSmartPointer<IFunction>& apFunc, const BSTSmartPointer<ObjectTypeInfo>& apObjType, const Variable& akSelf, const BSScrapArray<Variable>& akArguments);
    friend class Stack;
};

class Stack {
public:
    enum PushResult { PR_OK, PR_FAILED };

    PushResult PushFrame(const BSTSmartPointer<IFunction>& apFunc, const BSTSmartPointer<ObjectTypeInfo>& apObjType, const Variable& akSelf, const BSScrapArray<Variable>& akArguments);
    bool PopFrame();

private:
    PushResult PushBlankFrame(uint32_t auiFrameSize, bool abIsNative);

    uint32_t uiRefCount;               // +0x0
    IMemoryPagePolicy* pPolicy;        // +0x8 (reference in the engine)
    IProfilePolicy* pProfilePolicy;    // +0x10
    MemoryPages kPages;                // +0x18 BSTSmallArray<MemoryPageData,3>
    uint32_t uiFrames;                 // +0x58
    StackFrame* pTop;                  // +0x60
    uint32_t eState;                   // +0x68
    uint32_t eFreezeState;             // +0x6c
    Variable kReturnValue;             // +0x70
    uint32_t uiStackID;                // +0x80
};

// src: PC_PDB_2019 0x142703d70
Stack::PushResult Stack::PushFrame(const BSTSmartPointer<IFunction>& apFunc, const BSTSmartPointer<ObjectTypeInfo>& apObjType, const Variable& akSelf, const BSScrapArray<Variable>& akArguments)
{
    PushResult eResult = PR_FAILED;
    if (apFunc.pPtr && apObjType.pPtr) {
        uint32_t uiNumArgs = akArguments.size;
        if (uiNumArgs <= apFunc.pPtr->GetStackFrameSize()) {
            eResult = PushBlankFrame(apFunc.pPtr->GetStackFrameSize(), false);
            if (eResult == PR_OK && pTop) {
                if (pProfilePolicy) {
                    IFunction* pFunc = apFunc.pPtr;
                    pProfilePolicy->StackFramePushed(uiStackID, uiFrames - 1, akSelf, pFunc->GetObjectTypeName(), pFunc->GetStateName(), pFunc->GetName());
                }
                if (!pTop->InitFrame(apFunc, apObjType, akSelf, akArguments)) {
                    PopFrame();
                    eResult = PR_FAILED;
                }
            }
        }
    }
    return eResult;
}

}
}   // namespace ns_BSScript_Stack_PushFrame

// @f4 0x142704000  bsscript/BSScriptStack.cpp:845
namespace ns_BSScript_Stack_GetPageForFrame {
namespace BSScript {
class StackFrame;
class IMemoryPagePolicy;
class IProfilePolicy;

struct MemoryPage {
    uint32_t size;
    uint8_t data[1];

    bool Contains(const StackFrame* frame) const {
        const uint8_t* address = reinterpret_cast<const uint8_t*>(frame);
        return address >= data && address < data + size;
    }
};

class Stack {
public:
    unsigned int GetPageForFrame(const StackFrame* frame) const;

private:
    struct MemoryPageData {
        MemoryPage* page;
        size_t used;
    };
    struct PageArray {
        uint32_t capacityAndFlags;
        union {
            MemoryPageData local[3];
            MemoryPageData* heap;
        };
        uint32_t size;
        const MemoryPageData& operator[](uint32_t index) const {
            return ((capacityAndFlags & 0x80000000u) ? local : heap)[index];
        }
    };
    uint64_t referenceState;
    IMemoryPagePolicy* policy;
    IProfilePolicy* profilePolicy;
    PageArray pages;
};

// src: PC_PDB_2019 0x142704000
unsigned int Stack::GetPageForFrame(const StackFrame* apFrame) const {
    uint32_t index = 0;
    bool found = false;
    while (index < pages.size && !found) {
        found = pages[index].page->Contains(apFrame);
        if (!found)
            ++index;
    }
    return index;
}
}
}   // namespace ns_BSScript_Stack_GetPageForFrame

// @f4 0x142704060  bsscript/BSScriptStack.cpp:861
namespace ns_BSScript_Stack_GetStackFrameVariable_BSScriptStack {
// One block of bytes.
struct Segment {
    uint8_t* base;
    uint64_t size;
};

// A list of segments that is kept in place while it is small.
struct SegmentList {
    Segment* GetData() throw() { return local ? reinterpret_cast<Segment*>(&heap) : heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    Segment* heap;
};

struct Stack;
void BSScript_Stack_CalculateVariablePosition(Stack* data, void* first, void* second, uint32_t* segment, uint32_t* offset) throw();

struct Stack {
    uint8_t* BSScript_Stack_GetStackFrameVariable(void* first, void* second, uint32_t segment) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    SegmentList segments;
};

// Finds where the item is stored and returns the address just past its 4-byte header.
uint8_t* Stack::BSScript_Stack_GetStackFrameVariable(void* apFrame, void* auiIndex, uint32_t segment) throw()
{
    uint32_t index = segment;
    uint32_t uioffset = 0;
    BSScript_Stack_CalculateVariablePosition(this, apFrame, auiIndex, &index, &uioffset);
    return segments.GetData()[index].base + (uioffset + sizeof(uint32_t));
}
}   // namespace ns_BSScript_Stack_GetStackFrameVariable_BSScriptStack

// @f4 0x1427040c0  bsscript/BSScriptStack.cpp:873
namespace ns_BSScript_Stack_GetStackFrameVariable_BSScriptStack_2 {
// src: PC_PDB_2019 0x1427040c0

namespace BSScript {

class TypeInfo {
    unsigned char opaque[8];
};

class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

class StackFrame;

struct MemoryPageData {
    Variable* pVariables;
    unsigned char reserved[8];
};

class MemoryPages {
public:
    uint32_t uiSize;
    uint32_t uiCapacity;
    union {
        MemoryPageData* pHeapData;
        MemoryPageData sInlineData[3];
    };
};

class Stack {
    void* refCount;
    void* rkPolicy;
    void* pProfilePolicy;
    MemoryPages kPages;
    uint32_t uiFrames;
    void* pTop;
    uint32_t eState;
    uint32_t eFreezeState;
    Variable kReturnValue;
    uint32_t uiStackID;
    uint32_t eStackType;
    void* pOwningTasklet;
    void* kCallback;
    void* kObjToUnbind;
    void* kNextStack;

    void CalculateVariablePosition(StackFrame const* apFrame, unsigned int auiIndex,
                                   unsigned int& auiPage, unsigned int& auiOffset) const;

public:
    Variable const& GetStackFrameVariable(StackFrame const* apFrame, unsigned int auiIndex,
                                          unsigned int auiPageHint) const;
};

Variable const& Stack::GetStackFrameVariable(StackFrame const* apFrame, unsigned int auiIndex,
                                             unsigned int auiPageHint) const
{
    unsigned int uipage = auiPageHint;
    unsigned int uioffset = 0;
    CalculateVariablePosition(apFrame, auiIndex, uipage, uioffset);

    MemoryPageData const* pages = (kPages.uiSize & 0x80000000u)
        ? kPages.sInlineData
        : kPages.pHeapData;
    Variable const* variables = pages[uipage].pVariables;
    return *reinterpret_cast<Variable const*>(
        reinterpret_cast<char const*>(variables) + uioffset + 4);
}

} // namespace BSScript
}   // namespace ns_BSScript_Stack_GetStackFrameVariable_BSScriptStack_2

// @f4 0x142704350  bsscript/BSScriptStack.cpp:908
namespace ns_BSScript_Stack_GetStackTraceFrame {
struct BSFixedString {
    void* data;

    BSFixedString* BSFixedString_ctor_char(const char* text);
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);
};

struct StackFrame {
    void* unk00;
    StackFrame* next;  // 08
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*func)());
extern __declspec(thread) uint32_t etMemContextS;

struct Stack {
    uint8_t unk00[0x58];
    uint32_t count;     // 58
    StackFrame* head;    // 60

    void BSScript_Stack_TranslateStackFrame(StackFrame* entry, BSFixedString* name, bool flag);
    void BSScript_Stack_GetStackTraceFrame(uint32_t index, bool flag, BSFixedString& name);
};

// Clears the name, then fills it from the entry at the given position in the list.
void Stack::BSScript_Stack_GetStackTraceFrame(uint32_t auiFrame, bool abWantFilename, BSFixedString& arsStackFrame)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x12;
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString_ctor_char("");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    arsStackFrame.BSFixedString_operator_assign(BSFixedString_QEmptyString_empty);
    if (auiFrame < count) {
        uint32_t i = 0;
        for (StackFrame* entry = head; entry; entry = entry->next, ++i) {
            if (i == auiFrame) {
                BSScript_Stack_TranslateStackFrame(entry, &arsStackFrame, abWantFilename);
                break;
            }
        }
    }
    etMemContextS = saved.value;
}
}   // namespace ns_BSScript_Stack_GetStackTraceFrame

// @f4 0x142705370  bsscript/BSScriptStack.cpp:1164
uint64_t BSScript_Stack_DumpBaseDebugInfo();
uint64_t BSScript_Stack_DumpFrameDebugInfo(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t);

extern unsigned char str_empty_26[];

uint64_t BSScript_Stack_DumpDebugInfo_BSScriptStack(uint64_t self, uint64_t arkErrorLogger)
{
    const uint64_t callResult211 = BSScript_Stack_DumpBaseDebugInfo();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(self + 0x60);
    if (value261 == 0) {
        return callResult211;
    } else {
        uint64_t loopValue1 = value261;
        for (;;) {
            const uint64_t callResult691 = BSScript_Stack_DumpFrameDebugInfo(self, loopValue1, reinterpret_cast<uintptr_t>(str_empty_26), arkErrorLogger, 1);
            const uint64_t value741 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x8);
            loopValue1 = value741;
            if (loopValue1 != 0) {
                continue;
            } else {
                return callResult691;
            }
        }
    }
}

// @f4 0x142705c00  bsscript/BSScriptStack.cpp:1518
namespace ns_BSScript_Stack_CalculateVariablePosition {
namespace BSScript
{
    struct Variable
    {
        uint64_t uiType;
        uint64_t uiValue;
    };

    struct MemoryPage
    {
        bool IsInRange(const void* apPtr) const
        {
            const uint8_t* pPtr = static_cast<const uint8_t*>(apPtr);
            return pPtr >= cData && pPtr < cData + uiPageSize;
        }

        unsigned int uiPageSize;
        uint8_t cData[4];
    };

    template <class T, uint32_t N>
    struct BSTSmallArrayAllocator
    {
        const T* QBuffer() const
        {
            return bLocal ? aLocal : pHeap;
        }

        uint32_t uiCapacity : 31;
        uint32_t bLocal : 1;
        uint32_t uiPad04;
        union
        {
            T aLocal[N];
            T* pHeap;
        };
    };

    template <class T, uint32_t N>
    class SmallPageArray : public BSTSmallArrayAllocator<T, N>, public BSTArrayBase
    {
    public:
        const T& operator[](unsigned int auiIndex) const
        {
            return this->QBuffer()[auiIndex];
        }
    };

    class StackFrame
    {
    public:
        uint64_t pParent;
        StackFrame* pPreviousFrame;
        uint64_t pOwningFunction;
        uint64_t pOwningObjectType;
        unsigned int uiIP;
        unsigned int uiPad24;
        Variable kSelf;
        unsigned int uiSize;
        bool bInstructionsValid;
        uint8_t cPad3D;
        uint16_t usPad3E;
    };

    class Stack
    {
    public:
        struct MemoryPageData
        {
            MemoryPage* pPage;
            unsigned int uiAvailableMemoryInBytes;
            unsigned int uiPad0C;
        };

    private:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const
        {
            unsigned int uiPage = 0;
            bool bFound = false;
            while (uiPage < kPages.size && !bFound)
            {
                bFound = kPages[uiPage].pPage->IsInRange(apFrame);
                if (!bFound)
                {
                    ++uiPage;
                }
            }
            return uiPage;
        }

        void CalculateVariablePosition(const StackFrame* apFrame, unsigned int auiIndex, unsigned int& aruiPageIndex, unsigned int& aruiByteOffset) const;

        uint64_t uiRefCount;
        uint64_t pPolicy;
        uint64_t pProfilePolicy;
        SmallPageArray<MemoryPageData, 3> kPages;
    };
}

// src: PC_PDB_2019 0x142705c00
void BSScript::Stack::CalculateVariablePosition(
    const BSScript::StackFrame* apFrame,
    unsigned int auiIndex,
    unsigned int& aruiPageIndex,
    unsigned int& aruiByteOffset) const
{
    if (aruiPageIndex >= kPages.size || !kPages[aruiPageIndex].pPage->IsInRange(apFrame))
    {
        aruiPageIndex = GetPageForFrame(apFrame);
    }

    aruiByteOffset = static_cast<unsigned int>(
        reinterpret_cast<const uint8_t*>(apFrame + 1) - kPages[aruiPageIndex].pPage->cData) +
        auiIndex * static_cast<unsigned int>(sizeof(Variable));

    while (static_cast<uint64_t>(aruiByteOffset) + sizeof(Variable) > kPages[aruiPageIndex].pPage->uiPageSize)
    {
        unsigned int uiPageSize = kPages[aruiPageIndex].pPage->uiPageSize;
        aruiByteOffset += kPages[aruiPageIndex].uiAvailableMemoryInBytes - uiPageSize;
        ++aruiPageIndex;
    }
}
}   // namespace ns_BSScript_Stack_CalculateVariablePosition

// @f4 0x142706c40  bsscript/BSScriptStack.cpp:1436
namespace ns_BSScript_Stack_TranslateStackFrame {
extern const char str_empty_2[];  // "."
extern const char str_u[];  // "%u"
extern const char str_empty_23[];  // "?"
extern const char str_empty_42[];  // "\""
extern const char str_empty_72[];  // "\" "
extern const char str_unknown_object[];  // "<unknown object>."
extern const char str_s_12[];  // "[%s]."
extern const char str_unknown_self[];  // "<unknown self>."
extern const char str_empty_78[];  // "() - "
extern const char str_Line[];  // "Line "
extern const char str_unknown_function_unknown_source_Line[];  // "<unknown function>() - \"unknown source\" Line ?"
extern const char str_unknown_function_Line[];  // "<unknown function>() - Line ?"

extern BSFixedString sEmptyStateNameC_BSScriptStack;  // sEmptyStateNameC

namespace BSScript {

struct Object;
struct ObjectTypeInfo;
struct IFunction;

// A reference to a script object: one pointer wide.  src: PDB 1.10.155
struct ObjectPtr {
    Object* pPtr;
};

// The value part of a variable: a raw type, or the complex type it points at.
union TypeInfoData {
    unsigned int eRawType;
    void* pComplexTypeInfo;
};

// src: PDB 1.10.155
struct TypeInfo {
    TypeInfoData uData;
};

// src: PDB 1.10.155
struct Variable {
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

// One call frame of a paused script.  src: PDB 1.10.155
struct StackFrame {
    void* rkParent;
    void* pPreviousFrame;
    ObjectPtr pOwningFunction;
    ObjectPtr pOwningObjectType;
    unsigned int uiIP;
    unsigned int uiUnused;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

// The script function of a frame; only its reference count and the slots read here.  src: PDB 1.10.155
struct IFunction {
    volatile long refCount;
    virtual void dtr(unsigned int flags) = 0;
    virtual const BSFixedString* GetName() = 0;
    virtual void* GetObjectTypeName() = 0;
    virtual const BSFixedString* GetStateName() = 0;
    virtual void* GetReturnType() = 0;
    virtual unsigned int GetParamCount() = 0;
    virtual void* GetParam() = 0;
    virtual unsigned int GetStackFrameSize() = 0;
    virtual bool GetIsNative() = 0;
    virtual bool GetIsStatic() = 0;
    virtual bool GetIsEmpty() = 0;
    virtual void* GetFunctionType() = 0;
    virtual unsigned int GetUserFlags() = 0;
    virtual const BSFixedString* GetDocString() = 0;
    virtual void* InsertLocals() = 0;
    virtual void* Call() = 0;
    virtual const BSFixedString* GetSourceFilename() = 0;
    virtual bool TranslateIPToLineNumber(unsigned int uiIP, unsigned int* puiLineNumber) = 0;
};

// The type of a script object; sName is the type's name.  src: PDB 1.10.155
struct ObjectTypeInfo {
    volatile long refCount;
    BSFixedString sName;
    virtual void dtr(unsigned int flags) = 0;
};

// The handle policy's vtable; only the slot that spells a handle out is used.
struct HandlePolicyVtbl {
    void* unusedSlots[15];
    void (*ConvertHandleToString)(void* self, unsigned __int64 handle, BSFixedString* name);
};

struct HandlePolicy {
    HandlePolicyVtbl* __vftable;
};

class Stack {
    void TranslateStackFrame(const StackFrame& akFrame, BSFixedString& arsTrace, bool abIncludeFilename) const;
};

}  // namespace BSScript

extern BSScript::HandlePolicy* BSScript_Object_pHandlePolicy;  // Object::pHandlePolicy

extern "C" {
int BSsprintf_char_uint64(char* dst, size_t dstSize, const char* format, ...);        // BSsprintf
int BSScript_TypeInfo_GetRawType(const BSScript::TypeInfo* type);                           // TypeInfo::GetRawType
void BSFixedString_ctor(BSFixedString* str);                                      // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString* str);                                      // BSFixedString::~BSFixedString
void BSFixedString_operator_shl(BSFixedString* str, const char* text);                    // BSFixedString::operator<<
const char* BSFixedString_QString(const BSFixedString* str);                         // BSFixedString::QString
void BSScript_Object_dtor(BSScript::Object* object);                                // Object::~Object
unsigned __int64 BSScript_Object_GetHandle(const BSScript::Object* object);              // Object::GetHandle
void BSScript_Object_IncRef(BSScript::Object* object);                                // Object::IncRef
unsigned int BSScript_Object_DecRef(BSScript::Object* object);                        // Object::DecRef
BSScript::ObjectPtr* BSScript_Variable_AsObjectReference(const BSScript::Variable* variable);      // Variable::AsObjectReference
void BSScript_Variable_Cleanup(BSScript::Variable* variable);                            // Variable::Cleanup
void BSScript_Variable_Assign(BSScript::Variable* dst, const BSScript::Variable* src);  // Variable::Assign
}

// Builds one line of a script stack trace.  src: PC_PDB_2019 0x142706c40
void BSScript::Stack::TranslateStackFrame(const BSScript::StackFrame& akFrame,
                                          BSFixedString& arsTrace,
                                          bool abIncludeFilename) const
{
    BSFixedString sselfObj;
    BSScript::Variable kself;
    char slineNumber[24];
    char scurrentLine[0x400];

    kself.VarType.uData.pComplexTypeInfo = nullptr;
    kself.uiValue = 0;
    kself.VarType.uData.eRawType = 0;
    BSScript_Variable_Assign(&kself, &akFrame.kSelf);

    if (BSScript_TypeInfo_GetRawType(&kself.VarType) == 1) {
        BSScript::Object* pSelf = BSScript_Variable_AsObjectReference(&kself)->pPtr;
        if (pSelf != nullptr)
            BSScript_Object_IncRef(pSelf);
        BSFixedString_ctor(&sselfObj);
        BSScript::HandlePolicyVtbl* pPolicyVtbl = BSScript_Object_pHandlePolicy->__vftable;
        unsigned __int64 handle = BSScript_Object_GetHandle(pSelf);
        pPolicyVtbl->ConvertHandleToString(BSScript_Object_pHandlePolicy, handle, &sselfObj);
        BSsprintf_char_uint64(scurrentLine, 0x400, str_s_12, BSFixedString_QString(&sselfObj));
        BSFixedString_dtor(&sselfObj);
        if (pSelf != nullptr && BSScript_Object_DecRef(pSelf) == 0) {
            BSScript_Object_dtor(pSelf);
            MemoryManager::Instance().Deallocate(pSelf, false);
        }
    } else {
        strcpy_s(scurrentLine, 0x400, str_unknown_self);
    }

    BSScript::ObjectTypeInfo* pOwningType = nullptr;
    const char* pTypeSeparator;
    if (akFrame.pOwningObjectType.pPtr != nullptr) {
        pOwningType = (BSScript::ObjectTypeInfo*)akFrame.pOwningObjectType.pPtr;
        _InterlockedIncrement(&pOwningType->refCount);
        strcat_s(scurrentLine, 0x400, BSFixedString_QString(&pOwningType->sName));
        pTypeSeparator = str_empty_2;
    } else {
        pTypeSeparator = str_unknown_object;
    }
    strcat_s(scurrentLine, 0x400, pTypeSeparator);

    BSScript::IFunction* pFunction = nullptr;
    if (akFrame.pOwningFunction.pPtr != nullptr) {
        pFunction = (BSScript::IFunction*)akFrame.pOwningFunction.pPtr;
        _InterlockedIncrement(&pFunction->refCount);
        if (pFunction->GetStateName()->pData != sEmptyStateNameC_BSScriptStack.pData) {
            strcat_s(scurrentLine, 0x400, BSFixedString_QString(pFunction->GetStateName()));
            strcat_s(scurrentLine, 0x400, str_empty_2);
        }
        strcat_s(scurrentLine, 0x400, BSFixedString_QString(pFunction->GetName()));
        strcat_s(scurrentLine, 0x400, str_empty_78);
        if (abIncludeFilename) {
            strcat_s(scurrentLine, 0x400, str_empty_42);
            strcat_s(scurrentLine, 0x400, BSFixedString_QString(pFunction->GetSourceFilename()));
            strcat_s(scurrentLine, 0x400, str_empty_72);
        }
        strcat_s(scurrentLine, 0x400, str_Line);
        {
            // Q14: the scope keeps the zero of uiLineNumber next to the call that fills it in.
            unsigned int uiLineNumber = 0;
            if (pFunction->TranslateIPToLineNumber(akFrame.uiIP, &uiLineNumber)) {
                BSsprintf_char_uint64(slineNumber, 0x10, str_u, uiLineNumber);
                strcat_s(scurrentLine, 0x400, slineNumber);
            } else {
                strcat_s(scurrentLine, 0x400, str_empty_23);
            }
        }
    } else if (abIncludeFilename) {
        strcat_s(scurrentLine, 0x400, str_unknown_function_unknown_source_Line);
    } else {
        strcat_s(scurrentLine, 0x400, str_unknown_function_Line);
    }

    BSFixedString_operator_shl(&arsTrace, scurrentLine);
    if (pFunction != nullptr && _InterlockedDecrement(&pFunction->refCount) == 0)
        pFunction->dtr(1);
    if (pOwningType != nullptr && _InterlockedDecrement(&pOwningType->refCount) == 0)
        pOwningType->dtr(1);
    BSScript_Variable_Cleanup(&kself);
}
}   // namespace ns_BSScript_Stack_TranslateStackFrame

// @f4 0x142706ff0  bsscript/BSScriptStack.cpp:1692
namespace ns_BSScript_Stack_MemoryPageData_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// Frees the held block on the engine heap.
void BSScript_Stack_MemoryPageData_dtor(void** holder)
{
    void* block = *holder;
    if (block) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
}
}   // namespace ns_BSScript_Stack_MemoryPageData_dtor

// @f4 0x142707040  bsscript/BSScriptStack.cpp:57

// src: REASONED 0x142707040
//
// Names the VM stack states of the scripting engine.

const char* BSScript_StackStateToString(int iState)
{
	const char* pcName = "<invalid stack state>";
	switch (iState)
	{
	case 0:
		pcName = "Running";
		break;
	case 1:
		pcName = "Finished";
		break;
	case 2:
		pcName = "Waiting on memory";
		break;
	case 3:
		pcName = "Waiting on latent function";
		break;
	case 4:
		pcName = "Waiting on other stack for call";
		break;
	case 5:
		pcName = "Waiting on other stack for return";
		break;
	case 6:
		pcName = "Waiting on other stack for return - no pop";
		break;
	case 7:
		pcName = "Retry return - no pop";
		break;
	case 8:
		pcName = "Retry call";
		break;
	}
	return pcName;
}


// @f4 0x142707100  bsscript/BSScriptStack.cpp:106
// Returns the display name of a freeze state.
const char* BSScript_StackFreezeStateToString(int state)
{
	const char* result = "<invalid freeze state>";
	switch (state) {
	case 0: result = "Unfrozen"; break;
	case 1: result = "Freezing"; break;
	case 2: result = "Frozen"; break;
	}
	return result;
}

// @f4 0x142707140  bsscript/BSScriptStack.cpp:137
extern unsigned __int64 sInitEventC;
extern unsigned __int64 sInvalidC;
extern unsigned __int64 sPropInitC;
extern unsigned __int64 sNormalC;

unsigned __int64 BSScript_StackTypeToString(unsigned int auiArg0)
{
	unsigned __int64 uResult = sInvalidC;
	switch (auiArg0)
	{
	case 0:
		uResult = sNormalC;
		break;
	case 1:
		uResult = sPropInitC;
		break;
	case 2:
		uResult = sInitEventC;
		break;
	}
	return uResult;
}

// @f4 0x142707860  bsscript/BSScriptStack.cpp:1302
extern "C" {
    uint64_t BSScript_Object_GetHandle(void* param);
}

bool BSScriptStack_lambda_95c1f664_operator_call(void* self, void* param) {
    uint64_t result = BSScript_Object_GetHandle(param);
    return result == *(uint64_t*)self;
}

// @f4 0x142707970  bscore/bstscrapfunction.h:74
void BSCore_CreateThreadScrapFunction_lambda_299489c7(void* apThis);

void* BSTThreadScrapFunction_void_cdecl_BSFixedString_ctor_lambda_299489c7(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_299489c7(apThis);
	return apThis;
}

// @f4 0x142707b90  VC/functional:618
namespace ns_std_function_void_cdecl_BSFixedString_ctor_lambda_299489c7 {
struct Arg;

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_void_cdecl_BSFixedString_ctor_lambda_299489c7(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_lambda_299489c7(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_void_cdecl_BSFixedString_ctor_lambda_299489c7(Arg* b, Arg* _Ax, Arg* _Func)
{
    Scratch scratch;
    std_Func_class_Do_alloc_lambda_299489c7(this, _Func, &scratch);
    return this;
}
}   // namespace ns_std_function_void_cdecl_BSFixedString_ctor_lambda_299489c7

// @f4 0x142707d30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_uint_BSTScatterTableScrapAllocator {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_BSFixedString_uint_BSTScatterTableScrapAllocator(Table* table, Callback aFunctor, bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    aFunctor(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_uint_BSTScatterTableScrapAllocator

// @f4 0x142707dd0  bsscript/BSScriptErrorLogger.h:236
namespace ns_BSScript_ErrorLogger_PostError_char_14 {
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_char_14(void* logger, void* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.lambda = aFunctorOrString;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, aSeverity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_14

// @f4 0x142707e70  VC/xrefwrap:431
extern "C" {
    uint64_t BSScript_Object_GetHandle(void* param);
}

bool std_Callable_obj_lambda_95c1f664_0_ApplyX_bool_BSScript_Object(void* self, void* param) {
    uint64_t result = BSScript_Object_GetHandle(param);
    return result == *(uint64_t*)self;
}

// @f4 0x142708140  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_BSScript_StackFrame_ctor {
struct ScriptObjectData;

void BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_ctor(ScriptObjectData* data);

// Initializes the data in place and returns it.
ScriptObjectData* BSScrapArray_BSScript_StackFrame_ctor(ScriptObjectData* data)
{
    BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_ctor(data);
    return data;
}
}   // namespace ns_BSScrapArray_BSScript_StackFrame_ctor

// @f4 0x142708160  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_ctor(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_ctor(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (BSTArrayBase_InitialReserve(&base, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, 8) && aiInitialSize != 0) {
        base.size = aiInitialSize;
    }
    return this;
}
}   // namespace ns_BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_ctor

// @f4 0x1427081f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_MemoryPageData {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor_MemoryPageData(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTArray_ctor_MemoryPageData

// @f4 0x142708220  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_unsigned_int_ctor {
extern const char BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BSFixedString_unsigned_int_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_unsigned_int_ctor

// @f4 0x142708280  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_uint_BSTDefaultScrapScatterTable {
struct ScratchHeap;
struct MemoryManager;
struct ScatterEntry;

extern ScatterEntry BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScratchStorage
{
    ScratchHeap* heap;
    ScatterEntry* entries;

    explicit ScratchStorage(ScratchHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    const void* dispatch;
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* BSTHashMapBase_ctor_BSFixedString_uint_BSTDefaultScrapScatterTable();
};

ScratchScatterTable* ScratchScatterTable::BSTHashMapBase_ctor_BSFixedString_uint_BSTDefaultScrapScatterTable()
{
    chainEnd = &BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    storage = ScratchStorage(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer));
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_uint_BSTDefaultScrapScatterTable

// @f4 0x1427082e0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_uint_BSTScatterTableScrapAllocator {
struct ScratchHeap;
struct MemoryManager;
struct ScatterEntry;

extern ScatterEntry BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScratchHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScratchStorage
{
    ScratchHeap* heap;
    ScatterEntry* entries;

    explicit ScratchStorage(ScratchHeap* scratchHeap) : heap(scratchHeap), entries(0) {}
};

struct ScratchScatterTable
{
    uint32_t population;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    ScratchStorage storage;

    ScratchScatterTable* BSTScatterTableBase_ctor_BSFixedString_uint_BSTScatterTableScrapAllocator();
};

ScratchScatterTable* ScratchScatterTable::BSTScatterTableBase_ctor_BSFixedString_uint_BSTScatterTableScrapAllocator()
{
    chainEnd = &BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator;
    capacity = 0;
    freeCount = 0;
    freeHint = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    storage = ScratchStorage(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer));
    return this;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_uint_BSTScatterTableScrapAllocator

// @f4 0x142708360  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString_uint {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSFixedString_uint(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString_uint

// @f4 0x1427083a0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_unsigned_int_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_unsigned_int_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_unsigned_int_ctor

// @f4 0x142708400  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSScript_Stack_MemoryPageData_3_ctor {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_BSScript_Stack_MemoryPageData_3_ctor(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTSmallArray_BSScript_Stack_MemoryPageData_3_ctor

// @f4 0x1427084f0  bscore/bsttuple.h:29
namespace ns_BSTTuple_BSFixedString_BSScript_TypeInfo_ctor {
uint64_t BSFixedString_ctor();

uint64_t BSTTuple_BSFixedString_BSScript_TypeInfo_ctor(uint64_t self)
{
    BSFixedString_ctor();
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
    return self;
}
}   // namespace ns_BSTTuple_BSFixedString_BSScript_TypeInfo_ctor

// @f4 0x1427085c0  bsscript/BSScriptUnlinkedTypes.h:164
namespace ns_BSScript_UnlinkedTypes_Function_ctor {
struct Function;

struct Function
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    uint8_t bNative;
    uint8_t bStatic; // +0x10
    uint8_t pad12[0x2];
    int eFunctionType; // +0x14
    uint8_t pad18[0x8];
    void* ArgumentNamesA_pScrapHeap; // +0x20
    void* ArgumentNamesA_pBuffer; // +0x28
    int ArgumentNamesA_uiAllocSize; // +0x30
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    void* ArgumentTypesA_pScrapHeap; // +0x40
    void* ArgumentTypesA_pBuffer; // +0x48
    int ArgumentTypesA_uiAllocSize; // +0x50
    uint8_t pad54[0x4];
    unsigned char m58; // +0x58
    uint8_t pad59[0x7];
    void* LocalNamesA_pScrapHeap; // +0x60
    void* LocalNamesA_pBuffer; // +0x68
    int LocalNamesA_uiAllocSize; // +0x70
    uint8_t pad74[0x4];
    unsigned char m78; // +0x78
    uint8_t pad79[0x7];
    void* LocalTypesA_pScrapHeap; // +0x80
    void* LocalTypesA_pBuffer; // +0x88
    int LocalTypesA_uiAllocSize; // +0x90
    uint8_t pad94[0x4];
    unsigned char m98; // +0x98
    uint8_t pad99[0x7];
    unsigned char ma0; // +0xa0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSTArrayBase_ctor(void*);
void* BSFixedString_ctor(void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_ctor_2(void*, void*);
void* BSScript_UnlinkedTypes_InstructionStream_ctor_uint(void*, int);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BSScript_UnlinkedTypes_Function_ctor(Function* apArg1)
{
    BSFixedString_ctor(apArg1);
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_ctor_2(&apArg1->m8, BSFixedString_QEmptyString_empty);
    apArg1->bNative = 0x0; apArg1->bStatic = 0x0;
    (&apArg1->eFunctionType)[0] = 0;
    apArg1->ArgumentNamesA_pScrapHeap = 0;
    apArg1->ArgumentNamesA_pBuffer = 0;
    apArg1->ArgumentNamesA_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m38);
    apArg1->ArgumentTypesA_pScrapHeap = 0;
    apArg1->ArgumentTypesA_pBuffer = 0;
    apArg1->ArgumentTypesA_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m58);
    apArg1->LocalNamesA_pScrapHeap = 0;
    apArg1->LocalNamesA_pBuffer = 0;
    apArg1->LocalNamesA_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m78);
    apArg1->LocalTypesA_pScrapHeap = 0;
    apArg1->LocalTypesA_pBuffer = 0;
    apArg1->LocalTypesA_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m98);
    BSScript_UnlinkedTypes_InstructionStream_ctor_uint(&apArg1->ma0, 0);
    return apArg1;
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_ctor

// @f4 0x1427086a0
namespace ns_BSScrapArray_BSScript_StackFrame_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSScript_StackFrame_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSScript_StackFrame_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSScript_StackFrame_dtor

// @f4 0x1427086d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_dtor

// @f4 0x142708700  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_MemoryPageData {
void BSTArray_Clear_Stack(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_Stack(void* apArg1)
{
    BSTArray_Clear_Stack(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTArray_dtor_MemoryPageData

// @f4 0x142708740  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint_BSTScatterTableScrapAllocator(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint_BSTScatterTableScrapAllocator(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator

// @f4 0x142708810
void BSTArray_Clear_Stack(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_BSScript_Stack_MemoryPageData_3_dtor(void* apArg1)
{
    BSTArray_Clear_Stack(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}

// @f4 0x142708850  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_BSScript_MemoryPage_BSTSmartPointerAutoPtr_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// Frees the held block on the engine heap.
void BSTSmartPointer_BSScript_MemoryPage_BSTSmartPointerAutoPtr_dtor(void** holder)
{
    void* block = *holder;
    if (block) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
}
}   // namespace ns_BSTSmartPointer_BSScript_MemoryPage_BSTSmartPointerAutoPtr_dtor

// @f4 0x1427088a0  bscore/bstscrapfunction.h:95
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSFixedString_BSScript_TypeInfo_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void BSTThreadScrapFunction_bool_cdecl_BSFixedString_BSScript_TypeInfo_dtor();
};

void ObjectStub::BSTThreadScrapFunction_bool_cdecl_BSFixedString_BSScript_TypeInfo_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSFixedString_BSScript_TypeInfo_dtor

// @f4 0x142708940  VC/functional:516
namespace ns_std_Func_class_dtor_TypeInfo {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_TypeInfo(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_TypeInfo

// @f4 0x1427089a0  VC/functional:637
namespace ns_std_function_bool_cdecl_BSFixedString_BSScript_TypeInfo_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_bool_cdecl_BSFixedString_BSScript_TypeInfo_dtor();
};

void ObjectStub::std_function_bool_cdecl_BSFixedString_BSScript_TypeInfo_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_bool_cdecl_BSFixedString_BSScript_TypeInfo_dtor

// @f4 0x1427089f0
namespace ns_BSScript_UnlinkedTypes_Function_dtor {
struct Array
{
    void* pad;
    void* data;
    uint64_t capacity;
    uint32_t size;
};

struct Function
{
    void* m0;
    unsigned char m8[0x18];
    Array arr20;
    Array arr40;
    Array arr60;
    Array arr80;
    unsigned char ma0;
};

void BSFixedString_dtor(void* object);
void BSScrapArrayAllocator_Deallocate(void* object);
void BSTArrayBase_dtor(void* object);
void BSScript_UnlinkedTypes_InstructionStream_dtor(void* object);

static inline void ClearArray(Array* arr)
{
    void** p = (void**)arr->data;
    if (p != 0)
    {
        if (arr->size != 0)
        {
            uint64_t count = arr->size;
            do
            {
                BSFixedString_dtor(p);
                p = p + 1;
            } while (--count != 0);
        }
        BSScrapArrayAllocator_Deallocate(arr);
        (&arr->size)[0] = 0;
    }
    BSTArrayBase_dtor(&arr->size);
}

void BSScript_UnlinkedTypes_Function_dtor(Function* a)
{
    BSScript_UnlinkedTypes_InstructionStream_dtor((uint8_t*)a + 0xa0);
    ClearArray(&a->arr80);
    ClearArray(&a->arr60);
    ClearArray(&a->arr40);
    ClearArray(&a->arr20);
    BSFixedString_dtor((uint8_t*)a + 8);
    BSFixedString_dtor(a);
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_dtor

// @f4 0x142708b60  bsscript/BSScriptMemoryPagePolicy.h:56
namespace ns_BSScript_MemoryPage_operator_delete {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSScript_MemoryPage_operator_delete(void* apMem)
{
    if (apMem != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apMem, 0);
    }
}
}   // namespace ns_BSScript_MemoryPage_operator_delete

// @f4 0x142708c90  bsscript/BSScriptInternalVDescTable.h:65
namespace ns_BSScript_Internal_VDescTable_operator_index {
struct Scratch;

struct Element
{
    uint64_t unk00;
    uint64_t unk08;
};

struct ArrayLike
{
    Element* items;
    uint16_t unk08;
    uint16_t count;
};

extern Element BSScript_Internal_VDescTable_QEmpty_instance;
extern uint64_t instance_Second_uData_eRawType;
extern uint32_t BSScript_Internal_VDescTable_QEmpty_local_static_guard;
extern uint8_t atexit_BSScript_Internal_VDescTable_QEmpty_instance;
void BSFixedString_ctor(Scratch*);
void atexit_atonexit(void* arg);

Element* BSScript_Internal_VDescTable_operator_index(ArrayLike* array, uint32_t auiIndex)
{
    if (auiIndex < array->count)
        return &array->items[auiIndex];

    if ((BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1) == 0)
    {
        BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
        BSFixedString_ctor((Scratch*)&BSScript_Internal_VDescTable_QEmpty_instance);
        instance_Second_uData_eRawType = 0;
        *(uint32_t*)&instance_Second_uData_eRawType = 0;
        atexit_atonexit(&atexit_BSScript_Internal_VDescTable_QEmpty_instance);
    }
    return &BSScript_Internal_VDescTable_QEmpty_instance;
}
}   // namespace ns_BSScript_Internal_VDescTable_operator_index

// @f4 0x142708d40
namespace ns_std_Func_base_scalar_deleting_dtor_TypeInfo {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_TypeInfo[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_base_scalar_deleting_dtor_TypeInfo(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_base_scalar_deleting_dtor_TypeInfo(uint32_t flags)
{
    vftable = std_Func_base_vftable_TypeInfo;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_TypeInfo

// @f4 0x142708d90
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_07eb95b2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_TypeInfo[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_07eb95b2(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_TypeInfo;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_07eb95b2

// @f4 0x142708de0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_299489c7 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSFixedString[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_299489c7(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSFixedString;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_299489c7

// @f4 0x142708e30
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_95c1f664 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_bool_Object[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_95c1f664(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_bool_Object;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_95c1f664

// @f4 0x142708e80
namespace ns_BSScript_MemoryPage_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScript_MemoryPage_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace ns_BSScript_MemoryPage_scalar_deleting_dtor

// @f4 0x142708ed0
namespace ns_BSScript_Stack_MemoryPageData_scalar_deleting_dtor {
struct MemoryPageData;

struct MemoryPageData
{
    void* pPage; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

MemoryPageData* BSScript_Stack_MemoryPageData_scalar_deleting_dtor(MemoryPageData* apArg1, int apArg2)
{
    void* value3 = apArg1->pPage;
    if (apArg1->pPage != 0)
    {
        void* value2 = apArg1->pPage;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value = apArg1->pPage;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value2 = value;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
        value3 = value2;
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_Stack_MemoryPageData_scalar_deleting_dtor

// @f4 0x142708f90  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSScript_Stack_MemoryPageData_BSTSmallArrayHeapAllocator_48_Add {
// One page of script stack memory: a smart pointer to the page and the number of
// bytes still available in it.  src: PC_PDB_2019 0x142708f90
struct MemoryPageData {
    void* pPage;
    uint32_t uiAvailableMemoryInBytes;
};

// The array's small-block allocator.  The top bit of the capacity word marks that
// the storage is the inline buffer rather than a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    uint32_t pad0C;
    union {
        void* heapData;
        uint8_t inlineData[N];
    };
};

// A script stack's array of memory pages: the allocator, then the element count.
struct PageArray : BSTSmallArrayHeapAllocator<48>, BSTArrayBase {
    uint32_t BSTArray_BSScript_Stack_MemoryPageData_BSTSmallArrayHeapAllocator_48_Add(MemoryPageData&& amValue);
};

uint32_t PageArray::BSTArray_BSScript_Stack_MemoryPageData_BSTSmallArrayHeapAllocator_48_Add(MemoryPageData&& amValue) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48> > functor(this);
    uint32_t index = AddUninitialized(functor, capacityAndFlags & 0x7FFFFFFFu, sizeof(MemoryPageData));

    MemoryPageData* data = (capacityAndFlags & 0x80000000u)
        ? reinterpret_cast<MemoryPageData*>(inlineData)
        : static_cast<MemoryPageData*>(heapData);
    MemoryPageData* slot = data + index;
    if (slot) {
        void*& rPage = amValue.pPage;
        uint32_t& rAvail = amValue.uiAvailableMemoryInBytes;
        slot->pPage = rPage;
        rPage = nullptr;
        slot->uiAvailableMemoryInBytes = rAvail;
        rAvail = 0;
    }
    return index;
}
}   // namespace ns_BSTArray_BSScript_Stack_MemoryPageData_BSTSmallArrayHeapAllocator_48_Add

// @f4 0x142709010  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MemoryPageData {
// The heap block of a BSTSmallArray with N bytes of local storage.  src: RTTI (the functor's class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;  // bit 31: the items are in the local storage
    char pad04[4];
    union {
        void* heap;
        char local[N];
    } data;
};

struct Array : public BSTSmallArrayHeapAllocator<48>, public BSTArrayBase {
};

// Grows the array by one uninitialized 16-byte item (BSTArrayBase::AddUninitialized).
uint32_t BSTArray_AddUninitialized_MemoryPageData(Array* array)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48> > functor(array);
    return array->AddUninitialized(functor, array->capacity & 0x7FFFFFFF, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_MemoryPageData

// @f4 0x142709050  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_Clear

// @f4 0x142709080  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_MemoryPageData {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct OwnedBuffer
{
    void* data;
    size_t size;
};

struct BufferArray
{
    uint32_t capacityAndStorage;
    union
    {
        OwnedBuffer* heapEntries;
        OwnedBuffer inlineEntries[3];
    };
    uint32_t size;

    OwnedBuffer* Entries()
    {
        return (capacityAndStorage >> 31) ? inlineEntries : heapEntries;
    }

    void BSTArray_Clear_Stack(bool releaseStorage);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(BufferArray* array);

void BufferArray::BSTArray_Clear_Stack(bool abFreeMemory)
{
    if (Entries())
    {
        const uint32_t count = size;
        OwnedBuffer* entry = Entries();
        if (count)
        {
            size_t remaining = count;
            do
            {
                void* buffer = entry->data;
                if (buffer)
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
                }
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MemoryPageData

// @f4 0x142709440  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_MemoryPageData {
// 16-byte element owning a block from the default memory pool.
struct PooledBlockEntry {
    void* block;
    uint64_t extra;
};

// Array with small-buffer storage: the high bit of the header says the elements live inline.
struct SmallPooledBlockArray {
    uint32_t header;
    uint32_t pad04;
    union {
        PooledBlockEntry* heapData;
        PooledBlockEntry localData[1];
    };

    PooledBlockEntry* GetData() { return (header & 0x80000000) ? localData : heapData; }
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// src: reasoned name; frees the pooled blocks of `count` elements starting at `index`.
void SmallPooledBlockArray_FreeRange(SmallPooledBlockArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    PooledBlockEntry* entry = &array->GetData()[aiStartIndex];
    if (aiCount) {
        uint64_t remaining = aiCount;
        do {
            void* block = entry->block;
            if (block) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
            }
            ++entry;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_MemoryPageData

// @f4 0x1427094e0  bsscript/BSScriptInternalVDescTable.h:89
namespace ns_BSScript_Internal_VDescTable_GetLocal {
class BSFixedString {
    void* pData;
public:
    BSFixedString();
    BSFixedString(BSFixedString const&);
    BSFixedString& operator=(BSFixedString const&);
    ~BSFixedString();
};

// src: PC_PDB_2019 0x1427094e0
namespace BSScript {
class TypeInfo {
public:
    union { void* ptr; unsigned int dword; } uData;
    TypeInfo() { uData.ptr = 0; uData.dword = 0; }
};
namespace Internal {
struct EmptyEntry {
    BSFixedString name;
    BSScript::TypeInfo type;
};
typedef struct {
    EmptyEntry* pEntries;
    unsigned short usParamCount;
    unsigned short usTotalEntries;
    void GetLocal(unsigned int auiLocal, BSFixedString& arsLocalName, BSScript::TypeInfo& arkLocalType) const throw();
} VDescTable;
}}
// src: PC_PDB_2019 0x1427094e0
extern "C" BSScript::Internal::EmptyEntry BSScript_Internal_VDescTable_QEmpty_instance;
extern "C" unsigned int BSScript_Internal_VDescTable_QEmpty_local_static_guard;
extern "C" void atexit_BSScript_Internal_VDescTable_QEmpty_instance_address();

void BSScript::Internal::VDescTable::GetLocal(unsigned int auiLocal,
    BSFixedString& arsLocalName, BSScript::TypeInfo& arkLocalType) const throw()
{
    unsigned int index = usParamCount + auiLocal;
    EmptyEntry const* ent;
    if (index < usTotalEntries) {
        ent = &pEntries[index];
    } else {
        if (!(BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1)) {
            BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
            new (&BSScript_Internal_VDescTable_QEmpty_instance.name) BSFixedString();
            BSScript_Internal_VDescTable_QEmpty_instance.type.uData.ptr = 0;
            BSScript_Internal_VDescTable_QEmpty_instance.type.uData.dword = 0;
            atexit((void (*)())atexit_BSScript_Internal_VDescTable_QEmpty_instance_address);
        }
        ent = &BSScript_Internal_VDescTable_QEmpty_instance;
    }
    arsLocalName = *(BSFixedString const*)ent;
    arkLocalType.uData = ent->type.uData;
}
}   // namespace ns_BSScript_Internal_VDescTable_GetLocal

// @f4 0x142709580  bsscript/BSScriptStack.h:484
namespace ns_BSScript_StackFrame_GetVariable {
extern "C" void BSScript_Stack_CalculateVariablePosition(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

struct Tail {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t flags;
    uint32_t unk2c;
    uint64_t data;
};

int64_t BSScript_StackFrame_GetVariable(Tail** self, uint32_t auiVarIndex, uint32_t auiPageHint)
{
    Tail* value1 = *self;
    Tail* tail = (Tail*)((char*)value1 - 0x10);
    uint32_t value3 = 0;
    uint32_t value4 = auiPageHint;
    BSScript_Stack_CalculateVariablePosition((uint64_t)value1, (uint64_t)self, (uint32_t)auiVarIndex, (uint64_t)&value4, (uint64_t)&value3);
    int64_t value2 = (int64_t)value1 + 0x20;
    if ((tail->flags & 0x80000000) == 0)
        value2 = (int64_t)tail->data;
    return *(int64_t*)(value2 + (uint64_t)value4 * 0x10) + value3 + 4;
}
}   // namespace ns_BSScript_StackFrame_GetVariable

// @f4 0x1427095e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_InitialReserve

// @f4 0x142709620  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_InitialSetup {
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

void BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_InitialSetup(uint64_t self, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = self;
    *reinterpret_cast<uint32_t*>(self + 0x18) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InitialReserve(self + 0x18, reinterpret_cast<uintptr_t>(&localState1), (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize, 8);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        if (!(aiInitialSize == 0)) {
            *reinterpret_cast<uint32_t*>(self + 0x18) = aiInitialSize;
            return;
        }
        return;
    }
    return;
}
}   // namespace ns_BSTArray_BSScript_StackFrame_BSScrapArrayAllocator_InitialSetup

// @f4 0x142709680  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint_BSTScatterTableScrapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint_BSTScatterTableScrapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_uint_BSTScatterTableScrapAllocator

// @f4 0x142709690  bsscript/BSScriptInternalVDescTable.h:38
namespace ns_BSScript_Internal_VDescTable_QEmpty {
namespace BSScript
{
    class TypeInfo
    {
    public:
        union
        {
            unsigned __int64 raw;
            unsigned int low;
        };
    };

    class BSFixedString
    {
    public:
        const void* data;
    };

    template<class A, class B>
    class BSTTuple
    {
    public:
        A First;
        B Second;
    };

    namespace Internal
    {
        class VDescTable
        {
            static BSTTuple<BSFixedString, TypeInfo> const& QEmpty();
        };
    }
}

// src: PC_PDB_2019 0x142709690
// Original source file: BSScript/BSScriptStack.cpp
extern BSScript::BSTTuple<BSScript::BSFixedString, BSScript::TypeInfo> BSScript_Internal_VDescTable_QEmpty_instance;
extern unsigned int BSScript_Internal_VDescTable_QEmpty_local_static_guard;

extern "C" void BSFixedString_ctor(void* self);
extern "C" void atexit_BSScript_Internal_VDescTable_QEmpty_instance();
extern "C" void __cdecl atexit_atonexit(void (__cdecl*)());

BSScript::BSTTuple<BSScript::BSFixedString, BSScript::TypeInfo> const&
BSScript::Internal::VDescTable::QEmpty()
{
    if ((BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1) == 0)
    {
        BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
        BSFixedString_ctor(&BSScript_Internal_VDescTable_QEmpty_instance.First);
        BSScript_Internal_VDescTable_QEmpty_instance.Second.raw = 0;
        BSScript_Internal_VDescTable_QEmpty_instance.Second.low = 0;
        atexit_atonexit(atexit_BSScript_Internal_VDescTable_QEmpty_instance);
    }
    return BSScript_Internal_VDescTable_QEmpty_instance;
}
}   // namespace ns_BSScript_Internal_VDescTable_QEmpty

// @f4 0x142709880  bssystem/BSTSmartPointer.h:547
namespace ns_BSTSmartPointerAutoPtr_BSScript_MemoryPage_Release {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTSmartPointerAutoPtr_BSScript_MemoryPage_Release(void* apPtr)
{
    if (apPtr != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, 0);
    }
}
}   // namespace ns_BSTSmartPointerAutoPtr_BSScript_MemoryPage_Release

// @f4 0x1427098f0  bscore/BSTArray.inl:1173
namespace ns_BSTArray_RemoveLast_Stack {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

static MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct Entry_BSTArray_RemoveLast_Stack {
    void* memory;
    uint64_t unk08;
};

// Small-buffer stack: the top bit of flags says the entries live inside the object.
struct BSTArray_RemoveLast_Stack_ {
    uint32_t flags;
    uint32_t unk04;
    union {
        Entry_BSTArray_RemoveLast_Stack* heapEntries;  // +0x08
        Entry_BSTArray_RemoveLast_Stack localEntries[3];
    };
    uint32_t count;  // +0x38

    Entry_BSTArray_RemoveLast_Stack* Entries() { return (flags & 0x80000000) ? localEntries : heapEntries; }
};

void BSTArray_RemoveLast_Stack(BSTArray_RemoveLast_Stack_* stack)
{
    uint32_t last = stack->count - 1;
    void* memory = stack->Entries()[last].memory;
    if (memory) {
        GetMemoryManager()->Deallocate(memory, false);
    }
    --stack->count;
}
}   // namespace ns_BSTArray_RemoveLast_Stack

// @f4 0x142709960  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_07eb95b2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_07eb95b2;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_07eb95b259b64dbe637196df0095a500>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_07eb95b2_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_07eb95b2;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_07eb95b2

// @f4 0x1427099e0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_299489c7 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_299489c7;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_299489c7fc39f925edd3aa5540d66d13>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_299489c7_Copy(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_299489c7;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_299489c7

// @f4 0x142709a80  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_95c1f664 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_95c1f664;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c1f664d5de6418541cd3f8f73d60d6>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_95c1f664_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_95c1f664;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_95c1f664

// @f4 0x142709b00  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_07eb95b2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_07eb95b2...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda07eb95b2FuncImpl
{
    virtual Lambda07eb95b2FuncImpl* _Copy(void* where) = 0;
    virtual Lambda07eb95b2FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda07eb95b2FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda07eb95b2FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_07eb95b2

// @f4 0x142709b60  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_299489c7 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_299489c7...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda299489c7FuncImpl
{
    virtual Lambda299489c7FuncImpl* _Copy(void* where) = 0;
    virtual Lambda299489c7FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda299489c7FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda299489c7FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_299489c7

// @f4 0x142709bc0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_95c1f664 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_95c1f664...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda95c1f664FuncImpl
{
    virtual Lambda95c1f664FuncImpl* _Copy(void* where) = 0;
    virtual Lambda95c1f664FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda95c1f664FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda95c1f664FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_95c1f664

// @f4 0x142709c20  VC/functional:239
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void BSScript_StringAsType(unsigned __int64, void*);
void std_Func_impl_Do_call_lambda_07eb95b2(Obj* self, unsigned __int64 a) { BSScript_StringAsType(a, self->m_v); }

// @f4 0x142709c30  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_299489c7 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSScriptStack_lambda_299489c7_operator_call(void*);

void std_Func_impl_Do_call_lambda_299489c7(Object* apArg1)
{
    BSScriptStack_lambda_299489c7_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_299489c7

// @f4 0x142709c40  VC/functional:239
extern "C" {
    uint64_t BSScript_Object_GetHandle(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

bool std_Func_impl_Do_call_lambda_95c1f664(TargetObject* self, void* param) {
    uint64_t result = BSScript_Object_GetHandle(param);
    return result == self->unk_field_2;
}

// @f4 0x142709cc0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_07eb95b2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_07eb95b2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_07eb95b2

// @f4 0x142709cd0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_299489c7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_299489c7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_299489c7

// @f4 0x142709ce0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_95c1f664 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_95c1f664(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_95c1f664

// @f4 0x142709cf0  VC/functional:516
class NiPointer {
public:
    bool std_Func_class_Local_TypeInfo();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_TypeInfo()
{
    return pointer == this;
}

// @f4 0x142709d00  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_07eb95b2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_07eb95b2;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_07eb95b259b64dbe637196df0095a500>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_07eb95b2_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_07eb95b2;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_07eb95b2

// @f4 0x142709d80  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_299489c7 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_299489c7;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_299489c7fc39f925edd3aa5540d66d13>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_299489c7_Move(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_299489c7;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_299489c7

// @f4 0x142709e20  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_95c1f664 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_95c1f664;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_95c1f664d5de6418541cd3f8f73d60d6>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_95c1f664_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_95c1f664;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_95c1f664

// @f4 0x142709eb0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_07eb95b2_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_07eb95b2()
{
    return lambda_07eb95b2_RTTI_Type_Descriptor;
}

// @f4 0x142709ec0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_299489c7_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_299489c7()
{
    return lambda_299489c7_RTTI_Type_Descriptor;
}

// @f4 0x142709ed0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_95c1f664_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_95c1f664()
{
    return lambda_95c1f664_RTTI_Type_Descriptor;
}

// @f4 0x142709ee0  VC/functional:516
namespace ns_std_Func_class_Tidy_TypeInfo {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_TypeInfo(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_TypeInfo

// @f4 0x142709f10  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_07eb95b2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_07eb95b2(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_07eb95b2

// @f4 0x142709f60  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_299489c7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_299489c7(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_299489c7

// @f4 0x142709fb0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_95c1f664 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_95c1f664(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_95c1f664

// @f4 0x14270a000  bscore/bstscrapstlallocator.h:114
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_07eb95b2(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}

// @f4 0x14270a050  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_299489c7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_299489c7(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_299489c7

// @f4 0x14270a0a0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_95c1f664 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_95c1f664(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_95c1f664

// @f4 0x142b47bd0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptStack {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptStack;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptStack();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptStack()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptStack, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptStack);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptStack

// @f4 0x142b47c00  bsscript/BSScriptStack.cpp:36
namespace ns_init_BSScript_sEmptyStackTraceC_BSScriptStack {
class BSFixedString;

extern BSFixedString sEmptyStackTraceC_BSScriptStack;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sEmptyStackTraceC_BSScriptStack();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sEmptyStackTraceC_BSScriptStack()
{
    BSFixedString_ctor_char(&sEmptyStackTraceC_BSScriptStack, "<empty stack>");
    atexit_atonexit(atexit_BSScript_sEmptyStackTraceC_BSScriptStack);
}
}   // namespace ns_init_BSScript_sEmptyStackTraceC_BSScriptStack

// @f4 0x142b47c30  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptStack {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptStack[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStack();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptStack()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptStack, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStack);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptStack

// @f4 0x142b47c60  bsscript/BSScriptStack.cpp:37
namespace ns_init_BSScript_sSaveFilenameC {
class BSFixedString;

extern BSFixedString sSaveFilenameC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sSaveFilenameC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sSaveFilenameC()
{
    BSFixedString_ctor_char(&sSaveFilenameC, "<savegame>");
    atexit_atonexit(atexit_BSScript_sSaveFilenameC);
}
}   // namespace ns_init_BSScript_sSaveFilenameC

// @f4 0x142b47c90  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptStack {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptStack;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptStack();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptStack()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptStack, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptStack);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptStack

// @f4 0x142b47cc0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptStack {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptStack;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptStack();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptStack()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptStack, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptStack);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptStack

// @f4 0x142b47cf0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStack {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptStack[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStack();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStack()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptStack, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStack);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStack

// @f4 0x142c074e0
namespace ns_atexit_BSScript_Internal_VDescTable_QEmpty_instance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSScript_Internal_VDescTable_QEmpty_instance;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Internal_VDescTable_QEmpty_instance() { BSFixedString_dtor(&BSScript_Internal_VDescTable_QEmpty_instance); }
}   // namespace ns_atexit_BSScript_Internal_VDescTable_QEmpty_instance

// @f4 0x142c074f0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptStack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptStack;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptStack() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptStack); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptStack

// @f4 0x142c07500
namespace ns_atexit_BSScript_sEmptyStackTraceC_BSScriptStack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStackTraceC_BSScriptStack;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sEmptyStackTraceC_BSScriptStack() { BSFixedString_dtor(&sEmptyStackTraceC_BSScriptStack); }
}   // namespace ns_atexit_BSScript_sEmptyStackTraceC_BSScriptStack

// @f4 0x142c07510
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptStack;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStack() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptStack); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStack

// @f4 0x142c07520
namespace ns_atexit_BSScript_sSaveFilenameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSaveFilenameC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sSaveFilenameC() { BSFixedString_dtor(&sSaveFilenameC); }
}   // namespace ns_atexit_BSScript_sSaveFilenameC

// @f4 0x142c07530
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptStack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptStack;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptStack() { BSFixedString_dtor(&sSelfVarNameC_BSScriptStack); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptStack

// @f4 0x142c07540
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptStack;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptStack() { BSFixedString_dtor(&sStateVarNameC_BSScriptStack); }

// @f4 0x142c07550
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptStack;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStack() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptStack); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStack
