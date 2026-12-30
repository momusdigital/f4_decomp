#include "f4_common.h"

// Scaleform::GFx::AS3::IMEManager::DispatchEvent
// src: PC_PDB_2019 0x14241a940
// src: Scaleform GFx 4.3.28 Src\GFx\AS3\IME\AS3_IMEManager.cpp:387 (function body)

namespace Scaleform {

typedef unsigned char    UByte;
typedef unsigned int     UInt32;
typedef unsigned __int64 UPInt;

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Std.h:175
inline int SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_RefCount.h:360 (Ptr)
template <class C>
class Ptr
{
protected:
    C* pObject;

public:
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Std.h (AutoPtr)
template <class C>
class AutoPtr
{
    C* pObject;

public:
    C* GetPtr() const { return pObject; }
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_String.h (StringDataPtr)
class StringDataPtr
{
public:
    StringDataPtr(const char* pstr)
        : pStr(pstr), Size(strlen(pstr))
    {
    }

protected:
    const char* pStr;
    UPInt       Size;
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Array.h:33 (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    UPInt Capacity;
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_MemoryHeap.h:301 (MemoryHeap virtual order up to Free)
class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const void* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const void* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Memory.h:151
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;

    static void Free(void* p) { return pGlobalHeap->Free(p); }
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Allocator.h:131 (AllocatorBaseLH)
template <int SID>
class AllocatorBaseLH
{
public:
    enum { StatId = SID };

    static void Free(void* p)
    {
        Memory::Free(p);
    }
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Allocator.h:313 (ConstructorMov)
template <class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Allocator.h:466
template <class T, int SID>
struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T>
{
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Array.h:85 (ArrayDataBase; the destructor body stays out of line in the game)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }

    T*         Data;
    UPInt      Size;
    SizePolicy Policy;
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Array.h:217 (ArrayData)
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    ArrayData() : BaseType() {}
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Array.h:428 (ArrayBase)
template <class ArrayData>
class ArrayBase
{
public:
    ArrayBase() : Data() {}

    ArrayData Data;
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Array.h:871 (ArrayLH)
// Q14: the stat id is 331, the instance the game's (shared, out-of-line) ArrayDataBase destructor is bound under.
template <class T, int SID = 331, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > BaseType;

    ArrayLH() : BaseType() {}
};

namespace GFx {

class ASStringManager;

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_ASString.h:52
struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pLower;
    UInt32           RefCount;
    UInt32           HashFlags;
    unsigned         Size;

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_ASString.h (ASString)
class ASString
{
public:
    explicit ASString(ASStringNode* pnode)
        : pNode(pnode)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }

    void operator=(const char* pstr);

private:
    ASStringNode* pNode;
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_ASString.h:781
class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr);

    ASString CreateString(const char* pstr)
    {
        return ASString(CreateStringNode(pstr));
    }
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_DisplayObject.h:60
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_DisplayObject.h (DisplayObjectBase, layout from the listing)
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();

    char  pad_08[0x6d - 0x08];
    UByte AvmObjOffset;

    // src: Scaleform GFx 4.3.28 Src\GFx\GFx_DisplayObject.h:948
    AvmDisplayObjBase* GetAvmObjImpl()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
    }
};

class DisplayObject : public DisplayObjectBase
{
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_Player.h (Movie)
class Movie
{
public:
    virtual ~Movie();
};

class ASMovieRootBase;

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_PlayerImpl.h (MovieImpl; pASMovieRoot at +0x18 in the game)
class MovieImpl : public Movie
{
public:
    char                 pad_08[0x18 - 0x08];
    Ptr<ASMovieRootBase> pASMovieRoot;
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_ASMovieRootBase.h:41
class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_ASIMEManager.h:30 (layout from the listing)
class ASIMEManager
{
public:
    virtual ~ASIMEManager();

    // Q14: the RefCountBase<ASIMEManager> count, the two String members and the GFx::Value pLangContext
    // stand in as plain fields of the same sizes.
    int            RefCount;
    const char*    CandidateSwfPath;
    const char*    CandidateSwfErrorMsg;
    Movie*         pMovie;
    char           pLangContext[0x20];
    DisplayObject* pLangContext2;
    DisplayObject* pStatusContext2;
};

namespace AS3 {

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_GC.h:66
template <int Stat>
class RefCountBaseGC
{
    template <typename T> friend class SPtr;

    enum
    {
        Mask_State = 0x7,
        Shift_State = 28,
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount = 0x03FFFFF
    };

    enum States
    {
        State_InUse = 0
    };

public:
    virtual ~RefCountBaseGC();

private:
    UPInt pRCCRaw;
    const RefCountBaseGC* pNext;
    const RefCountBaseGC* pPrev;
    mutable UInt32 RefCount;

    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }

    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }

    void ReleaseInternal() const;

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }

    void Release() const
    {
        if (IsRefCntZero())
            return;

        Decrement();
        ReleaseInternal();
    }
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\Abc\AS3_Abc_Type.h:134
template <typename T>
class SPtr
{
public:
    typedef T ObjType;
    typedef SPtr<T> SelfType;

    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }

    SelfType& operator=(ObjType* p)
    {
        return SetPtr(p);
    }

    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType* GetPtr() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }

    SelfType& SetPtr(ObjType* p);

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }

    mutable ObjType* pObject;
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_Object.h (Object)
class Object : public RefCountBaseGC<328>
{
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
};

}} // namespace Instances::fl

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_Class.h (Class)
class Class : public Object
{
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_Value.h:250
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits
    };

    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    Value()
        : Flags(kUndefined)
    {
    }
    explicit Value(bool v)
        : Flags(kBoolean)
        , value(v)
    {
    }
    Value(const ASString& v);

    ~Value()
    {
        Release();
    }

    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    union Extra
    {
        Extra() : pWeakProxy(NULL) {}

        void* pWeakProxy;
    };

    // Q14: the 4.3.28 VU union of every value kind is reduced to the boolean and pointer members used here.
    union VU
    {
        VU() {}
        VU(bool v) { VBool = v; }

        bool  VBool;
        void* VPair[2];
    };

    UInt32 Flags;
    Extra  Bonus;
    VU     value;
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_Value.h:1921
typedef ArrayLH<Value> ValueArray;

namespace Instances { namespace fl_events {

class Event;

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\Obj\Events\AS3_Obj_Events_EventDispatcher.h
class EventDispatcher : public fl::Object
{
public:
    bool HasEventHandler(const ASString& type, bool useCapture) const;
    bool Dispatch(Event* evtObj, GFx::DisplayObject* dispObj);
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\Obj\Events\AS3_Obj_Events_Event.h:209 (layout from the listing)
class Event : public fl::Object
{
public:
    char              pad_28[0x48 - 0x28];
    SPtr<fl::Object>  CurrentTarget;
    SPtr<fl::Object>  Target;
};

}} // namespace Instances::fl_events

namespace Instances { namespace fl_display {

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\Obj\Display\AS3_Obj_Display_DisplayObject.h (layout from the listing)
class DisplayObject : public fl_events::EventDispatcher
{
public:
    char                    pad_28[0x60 - 0x28];
    Ptr<GFx::DisplayObject> pDispObj;
};

}} // namespace Instances::fl_display

namespace Instances { namespace fl_gfx {

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\Obj\Gfx\AS3_Obj_Gfx_IMEEventEx.h:59
class IMEEventEx : public fl_events::Event
{
public:
    void SetMessage(const char* messageName) { message = messageName; }

    char     pad_58[0x60 - 0x58];
    ASString message;
};

}} // namespace Instances::fl_gfx

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_AvmDisplayObj.h:48
class AvmDisplayObj : public AvmDisplayObjBase
{
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;

public:
    inline Instances::fl_display::DisplayObject* GetAS3Obj() const;
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_AvmDisplayObj.h:281
inline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        UPInt v;
        Instances::fl_display::DisplayObject* p;
    } u;
    u.p = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
    if (u.v & 1)
        u.v -= 1;
    return u.p;
}

class VMAppDomain;

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_VM.h (VM; CurrentDomain at +0x1a0 in the game)
class VM
{
public:
    Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);

    // src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_VM.h:2691
    VMAppDomain& GetCurrentAppDomain() const
    {
        return *CurrentDomain;
    }

    char         pad_00[0x1a0];
    VMAppDomain* CurrentDomain;
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_MovieRoot.h (ASVM)
class ASVM : public VM
{
public:
    // src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_MovieRoot.h:351
    template <class T>
    bool ConstructInstance(SPtr<T>& pobj, Object* classObj,
                           unsigned argc = 0, const Value* argv = 0)
    {
        return _constructInstance(
            reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
    }

private:
    bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned argc, const Value* argv);
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_StringManager.h:156
class StringManager
{
public:
    ASString CreateString(const char* pstr) const { return pStringManager->CreateString(pstr); }

    // Q14: the builtin string table (ASStringNodeHolder Builtins[]) stands in as a pointer array of its size.
    void*            Builtins[74];
    ASStringManager* pStringManager;
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_MovieRoot.h (MovieRoot; pAVM at +0x48 in the game)
class MovieRoot : public ASMovieRootBase
{
public:
    StringManager* GetStringManager() { return &BuiltinsMgr; }
    ASVM* GetAVM() const { return pAVM.GetPtr(); }

    char          pad_08[0x48 - 0x08];
    AutoPtr<ASVM> pAVM;
    char          pad_50[0x118 - 0x50];
    StringManager BuiltinsMgr;
};

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\AS3_MovieRoot.h:1109
inline MovieRoot* ToAS3Root(GFx::MovieImpl* pm)
{
    return static_cast<MovieRoot*>(pm->pASMovieRoot.GetPtr());
}

// src: Scaleform GFx 4.3.28 Src\GFx\AS3\IME\AS3_IMEManager.h:37
class IMEManager : public ASIMEManager
{
    void DispatchEvent(const char* message, const char* messageType, const char* type);
};

// src: PC_PDB_2019 0x14241a940
// src: Scaleform GFx 4.3.28 Src\GFx\AS3\IME\AS3_IMEManager.cpp:387
void IMEManager::DispatchEvent(const char* message, const char* messageType, const char* type)
{
    AS3::ValueArray params;
    AS3::MovieRoot* proot = AS3::ToAS3Root((MovieImpl*)(pMovie));

    bool isdispObj = true;
    if (isdispObj)
    {
        AvmDisplayObjBase* avmDispObj = 0;
        AS3::Value as3val;
        if (pLangContext2 && !SFstrcmp(type, "LangBar"))
        {
            avmDispObj = pLangContext2->GetAvmObjImpl();
        }
        else if (pStatusContext2 && !SFstrcmp(type, "StatusWindow"))
        {
            avmDispObj = pStatusContext2->GetAvmObjImpl();
        }

        if (proot && avmDispObj)
        {
            AS3::Instances::fl_display::DisplayObject* as3obj = ((AvmDisplayObj*)avmDispObj)->GetAS3Obj();
            const ASString& evtName = proot->GetStringManager()->CreateString(messageType);
            if (as3obj != NULL && as3obj->HasEventHandler(evtName, false))
            {
                SPtr<Instances::fl_gfx::IMEEventEx> evt;
                Value params[] = { Value(evtName), Value(true), Value(true) };
                ASVM* asvm = proot->GetAVM();
                asvm->ConstructInstance(evt, asvm->GetClass("scaleform.gfx.IMEEventEx", asvm->GetCurrentAppDomain()), 3, params);
                evt->Target = as3obj;
                evt->SetMessage(message);
                as3obj->Dispatch(evt, as3obj->pDispObj);
            }
        }
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
