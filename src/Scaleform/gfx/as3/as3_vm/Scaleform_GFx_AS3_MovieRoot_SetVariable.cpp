#include "Scaleform_GFx_Value.h"
#include <string.h>
#include <xmmintrin.h>

namespace Scaleform {
class SysAllocPaged;
struct AllocInfo;
class MemoryHeap {
  public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged *);
    virtual void DestroyArena(size_t);
    virtual bool ArenaIsEmpty(size_t);
    virtual MemoryHeap *CreateHeap(const char *, const HeapDesc &);
    virtual void SetLimitHandler(LimitHandler *);
    virtual void SetLimit(size_t);
    virtual void AddRef();
    virtual void Release();
    virtual void *Alloc(size_t, const AllocInfo *);
    virtual void *Alloc(size_t, size_t, const AllocInfo *);
    virtual void *Realloc(void *, size_t);
    virtual void Free(void *);
    virtual void *AllocAutoHeap(const void *, size_t, const AllocInfo *);
    virtual void *AllocAutoHeap(const void *, size_t, size_t, const AllocInfo *);
};
}
extern Scaleform::MemoryHeap *Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char *pData;
    ASStringManager *pManager;
    ASStringNode *pNext;
    unsigned RefCount, HashFlags, Size;
    void ReleaseNode();
    void Release() {
        if (!--RefCount)
            ReleaseNode();
    }
};
class ASStringManager {
  public:
    char managerState[0x68];
    ASStringNode NullStringNode;
    ASStringNode *CreateStringNode(const char *);
    ASStringNode *CreateStringNode(const char *, size_t);
};
class ASConstString {
  public:
    ASStringNode *pNode;
    ASStringNode *SubstringNode(int, int) const;
    unsigned GetSize() const { return pNode->Size; }
};
class ASString : public ASConstString {
  public:
    explicit ASString(ASStringNode *n) {
        pNode = n;
        ++pNode->RefCount;
    }
    ASString(const ASString &src) {
        pNode = src.pNode;
        ++pNode->RefCount;
    }
    ASString &operator=(const ASString &src) {
        ++src.pNode->RefCount;
        pNode->Release();
        pNode = src.pNode;
        return *this;
    }
    ~ASString() { pNode->Release(); }
};
namespace AS3 {
class Multiname;
class Value;
// The release routine takes the owning value as its only argument.
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value *);
class CheckResult {
    bool Result;

  public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};
template <int> class RefCountCollector;
template <int Stat> class RefCountBaseGC {
  public:
    virtual void ForEachChild_GC(RefCountCollector<Stat> *,
                                 void (*)(RefCountCollector<Stat> *, const RefCountBaseGC **)) const;
    virtual ~RefCountBaseGC();

  protected:
    virtual void Finalize_GC();

  public:
    char collectorState[24];
    unsigned RefCount;
    void AddRef() {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release();
};
typedef RefCountBaseGC<328> GCObject;
// The collector release receives only its const reference-count base.
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const GCObject *);
template <> inline void RefCountBaseGC<328>::Release() {
    if (RefCount & 0x3fffff) {
        --RefCount;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
    }
}
struct Traits {
    char traitsState[0x70];
    unsigned __int64 flags;
    unsigned type;
    bool isInstance() const {
        return (static_cast<unsigned char>(~(static_cast<unsigned char>(flags) >> 5)) & 1) != 0;
    }
};
struct Object : GCObject {
    virtual CheckResult SetProperty(const Multiname &, const Value &);
    Traits *pTraits;
};
struct SPtr {
    GCObject *p;
    SPtr(GCObject *obj) : p(obj) {
        if (p)
            p->AddRef();
    }
    ~SPtr() {
        if (p) {
            if (size_t(p) & 1)
                p = reinterpret_cast<GCObject *>(size_t(p) - 1);
            else
                p->Release();
        }
    }
};
// The receiver and new namespace pointer are the two arguments to SetPtr.
extern SPtr &Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(SPtr *, GCObject *);
class WeakProxy {
  public:
    int RefCount;
    GCObject *pObject;
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }
};
class Value {
  public:
    unsigned long Flags;
    union Extra {
        WeakProxy *pWeakProxy;
        Extra(WeakProxy *proxy = 0) : pWeakProxy(proxy) {}
    } Bonus;
    union Data {
        GCObject *obj;
        ASStringNode *str;
    };
    union VU {
        double number;
        struct {
            Data first, second;
        } objects;
        VU() {}
        explicit VU(ASStringNode *s) { objects.first.str = s; }
        explicit VU(GCObject *obj) { objects.first.obj = obj; }
    } value;
    Value() : Flags(0), Bonus(0) {}
    explicit Value(const ASString &str) : Flags(10), Bonus(0) {
        ASStringNode *const node = str.pNode;
        value.objects.first.str = node;
        if (node == &node->pManager->NullStringNode) {
            value = VU(static_cast<GCObject *>(0));
            Flags = 12;
        } else
            ++node->RefCount;
    }
    Value(const Value &source) : Flags(source.Flags), Bonus(source.Bonus), value(source.value) {
        source.addRef();
    }
    void Assign(const ASString &);
    enum KindType { kUndefined, kString = 10, kObject = 12, kThunkFunction = 15 };
    KindType kind() const { return static_cast<KindType>(Flags & 31); }
    __forceinline void copyFrom(const Value &src) {
        _mm_prefetch(reinterpret_cast<const char *>(&src), _MM_HINT_T1);
        *this = src;
        addRef();
    }
    __forceinline void addRef() const {
        int k = kind();
        if (k <= 9)
            return;
        if (static_cast<unsigned char>(Flags >> 9) & 1) {
            Bonus.pWeakProxy->AddRef();
            return;
        }
        switch (k) {
        case 10:
            ++value.objects.first.str->RefCount;
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (value.objects.first.obj)
                value.objects.first.obj->AddRef();
            break;
        case 16:
        case 17:
            if (value.objects.second.obj)
                value.objects.second.obj->AddRef();
            break;
        }
    }

    __forceinline void Release(bool clearWeak = true) {
        if (kind() > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1) {
                Bonus.pWeakProxy->Release();
                if (!clearWeak)
                    return;
                Flags &= ~0x21fu;
                Bonus = Extra();
                value.objects.first.obj = 0;
                value.objects.second.obj = 0;
            } else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};
template <class T> __forceinline void ReleaseTagged(T *&object) {
    if (reinterpret_cast<size_t>(object) & 1)
        object = reinterpret_cast<T *>(reinterpret_cast<size_t>(object) - 1);
    else if (object)
        object->Release();
}

// @f4-second-body 0x1420c6890
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value *self) {
    switch (self->kind()) {
    case 10:
        self->value.objects.first.str->Release();
        break;
    case 11:
        ReleaseTagged(self->value.objects.first.obj);
        break;
    case 12:
        ReleaseTagged(self->value.objects.first.obj);
        break;
    case 13:
        ReleaseTagged(self->value.objects.first.obj);
        break;
    case 14:
        ReleaseTagged(self->value.objects.first.obj);
        break;
    case 15:
        ReleaseTagged(self->value.objects.first.obj);
        break;
    case 16:
        ReleaseTagged(self->value.objects.second.obj);
        break;
    case 17:
        ReleaseTagged(self->value.objects.second.obj);
        break;
    }
}

// The assignment takes the destination value first and the string by reference.
// @f4-second-body 0x1420810c0
extern "C" void Scaleform_GFx_AS3_Value_Assign_ASString(Value *self, const ASString &v) {
    self->Release();
    if (v.pNode == &v.pNode->pManager->NullStringNode) {
        self->Flags = (self->Flags & ~31u) | 12;
        self->value = Value::VU(static_cast<GCObject *>(0));
    } else {
        self->Flags = (self->Flags & ~31u) | 10;
        self->value = Value::VU(v.pNode);
        ++self->value.objects.first.str->RefCount;
    }
}
__forceinline void Value::Assign(const ASString &v) { Scaleform_GFx_AS3_Value_Assign_ASString(this, v); }
struct ScopedValue : Value {
    ScopedValue() {}
    explicit ScopedValue(const ASString &s) : Value(s) {}
    ~ScopedValue() { Release(); }
};
struct QName : Object {
    char instanceState[16];
    ASString localName;
    GCObject *ns;
};
class Multiname {
  public:
    unsigned Kind;
    SPtr Ns;
    ScopedValue Name;
    __forceinline Multiname(GCObject *ns, const Value &v) : Kind(0), Ns(ns) {
        QName *q = static_cast<QName *>(v.value.objects.first.obj);
        if (v.kind() >= Value::kObject && v.kind() <= Value::kThunkFunction && q && q->pTraits->type == 12 &&
            q->pTraits->isInstance()) {
            Name.Assign(q->localName);
            Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(&Ns, q->ns);
            Kind &= ~6u;
        } else {
            Name.copyFrom(v);
            if (Name.kind() == 10) {
                ASString str(Name.value.objects.first.str);
                if (str.GetSize() && str.pNode->pData[0] == '@') {
                    Kind |= 8;
                    Name.Assign(ASString(str.SubstringNode(1, str.GetSize())));
                }
            }
        }
    }
};

class VM {
  public:
    char state[0xa8];
    bool exception;
    char execution[0xff];
    GCObject *publicNamespace;
    void OutputAndIgnoreException();
};

}
class Movie {
  public:
    enum SetVarType { SV_Normal, SV_Sticky, SV_Permanent };
};
class MovieImpl {
  public:
    struct StickyVarNode {
        virtual ~StickyVarNode();
        ASString Name;
        StickyVarNode *pNext;
        StickyVarNode(const ASString &name) : Name(name), pNext(0) {}
    };
    char movieState[0x40];
    MemoryHeap *pHeap;
    void AddStickyVariableNode(const ASString &, StickyVarNode *);
};
namespace AS3 {
class MovieRoot {
  public:
    struct StickyVarNode : MovieImpl::StickyVarNode {
        bool Permanent;
        Value Var;
        StickyVarNode(const ASString &name, const Value &val, bool permanent)
            : MovieImpl::StickyVarNode(name), Permanent(permanent), Var(val) {}
        virtual ~StickyVarNode();
        void *operator new(size_t size, MemoryHeap *heap) { return heap->Alloc(size, 0); }
        void operator delete(void *memory, MemoryHeap *heap) { heap->Free(memory); }
        void operator delete(void *memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };
    char rootState[8];
    MovieImpl *pMovieImpl;
    char scriptState[0x30];
    VM *pAVM;
    char libraryState[0x110];
    struct StringManager {
        ASStringNode *builtins[65];
        ASStringManager *pManager;
    } BuiltinsMgr;

  protected:
    // ExtractPathAndName writes the path and property name through separate outputs.
    bool ExtractPathAndName(const char *, ASString *, ASString *);
    bool GetASVariableAtPath(Value *, const char *) const;

  public:
    void GFxValue2ASValue(const GFx::Value &, Value *);
    virtual bool SetVariable(const char *, const GFx::Value &, Movie::SetVarType);
};

static inline const char *findLastDot(const char *fullPath) {
    for (size_t pos = strlen(fullPath); pos; --pos)
        if (fullPath[pos] == '.')
            return fullPath + pos;
    return *fullPath == '.' ? fullPath : 0;
}
// @f4-second-body 0x1420999e0
bool MovieRoot::ExtractPathAndName(const char *fullPath, ASString *ppath, ASString *pname) {
    const char *dot = findLastDot(fullPath);
    if (dot) {
        int len = static_cast<int>(dot - fullPath);
        *pname = ASString(BuiltinsMgr.pManager->CreateStringNode(fullPath + len + 1));
        *ppath = ASString(BuiltinsMgr.pManager->CreateStringNode(fullPath, len));
        return true;
    }
    return false;
}
// src: PC_PDB_2019 0x1420d3db0
bool MovieRoot::SetVariable(const char *ppathToVar, const GFx::Value &value, Movie::SetVarType setType) {
    ASString path(BuiltinsMgr.builtins[0]), name(BuiltinsMgr.builtins[0]);
    if (!ExtractPathAndName(ppathToVar, &path, &name)) {
        name = ASString(BuiltinsMgr.pManager->CreateStringNode(ppathToVar));
        path = ASString(BuiltinsMgr.pManager->CreateStringNode("root"));
    }
    const char *fullPath = path.pNode->pData;
    // Both exits release the parent without clearing its expired weak storage.
    struct ParentValue : Value {
        ~ParentValue() { Release(false); }
    } parentVal;
    if (!GetASVariableAtPath(&parentVal, fullPath))
        return false;
    Multiname prop(pAVM->publicNamespace, ScopedValue(name));
    ScopedValue putval;
    GFxValue2ASValue(value, &putval);
    Object *object = static_cast<Object *>(parentVal.value.objects.first.obj);
    bool result = object->SetProperty(prop, putval);
    if (((!result && setType != Movie::SV_Normal) || setType == Movie::SV_Permanent) && name.pNode->Size) {
        StickyVarNode *node = new (pMovieImpl->pHeap) StickyVarNode(name, putval, setType == Movie::SV_Permanent);
        if (node)
            pMovieImpl->AddStickyVariableNode(path, node);
    }
    if (pAVM->exception)
        pAVM->OutputAndIgnoreException();

    return result;
}
}
}
}
