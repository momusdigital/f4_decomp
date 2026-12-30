// src: Scaleform GFx 4.3.28, Src/GFx/AS3/IME/AS3_IMEManager.cpp:293, IMEManager::AcquireCandidateList
#define NOMINMAX
#include <stddef.h>
#include <windows.h>
#include <intrin.h>

extern char Scaleform_GFx_URLBuilder_vftable; // src: Render URLBuilder vftable, GFx/GFx_Loader.h:560

namespace Scaleform {

typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef long                SInt32; // src: Kernel/SF_Types.h:480
typedef __int64             SInt64;
typedef __int64             SPInt;
typedef unsigned __int64    UPInt;
typedef unsigned char       UByte;

enum StatBasicValues
{
    StatGroup_Default = 0,
    StatGroup_Core    = 16,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1,
    StatIME_Mem       = 3,
    StatMV_Other_Mem  = 4,
    StatMV_ASString_Mem = 5,
};

class MemoryHeap
{
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(UPInt size, const void* info = 0); // src: Kernel/SF_MemoryHeap.h:408
    virtual void* v11();
    virtual void  Free(void* ptr); // src: Kernel/SF_MemoryHeap.h:414
};

} // Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // src: Scaleform::Memory::pGlobalHeap, Kernel/SF_Memory.h:107

namespace Scaleform {

// src: Kernel/SF_UTF8Util.h:52
namespace UTF8Util
{
    void EncodeString(char* pbuff, const wchar_t* pchar, SPInt length = -1);
}

// src: Kernel/SF_RefCount.h:67
class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    int GetRefCount() const { return RefCount; }
};

// src: Kernel/SF_RefCount.h:143
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Kernel/SF_Memory.h:165 (SF_MEMORY_REDEFINE_NEW_IMPL, operator new(UPInt) via SF_ALLOC)
// src: Kernel/SF_Memory.h:123 (Memory::Alloc -> pGlobalHeap->Alloc(size))
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }
    void* operator new(UPInt sz) { return Scaleform_Memory_pGlobalHeap->Alloc(sz, 0); }
    void operator delete(void* p) { }
};

// src: Kernel/SF_RefCount.h:241
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};

// src: Kernel/SF_Memory.h:222
template<int Stat>
class NewOverrideBase
{
public:
    enum { StatType = Stat };
    void* operator new(UPInt sz, MemoryHeap* heap) { return heap->Alloc(sz, 0); } // src: Kernel/SF_Memory.h:168
    void operator delete(void* p) { }
    void operator delete(void* p, MemoryHeap*) { } // src: Kernel/SF_Memory.h:192
};

// src: Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

// src: Kernel/SF_String.h:60
class String
{
protected:
    enum FlagConstants
    {
        Flag_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
    };
    struct DataDesc
    {
        UPInt         Size;
        volatile SInt32 RefCount;
        char          Data[1];
        static UPInt GetLengthFlagBit() { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        // src: Kernel/SF_String.h:99
        void Release()
        {
            long oldRefCount = InterlockedExchangeAdd(&RefCount, -1); // src: Kernel/SF_Atomic.h:171
            if ((oldRefCount - 1) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this); // src: Kernel/SF_Memory.h:151
        }
    };
    enum HeapType
    {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };
    union
    {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union
    {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    String(); // src: Kernel/SF_String.h:170
    String(const char* data); // src: Kernel/SF_String.h:171
    String(const String& src); // src: Kernel/SF_String.h:174
    // src: Kernel/SF_String.h:181
    ~String()
    {
        GetData()->Release();
    }
    void operator = (const char* str); // src: Kernel/SF_String.h:297
    operator const char*() const        { return GetData()->Data; } // src: Kernel/SF_String.h:197
    const char* ToCStr() const          { return GetData()->Data; } // src: Kernel/SF_String.h:199
    UPInt       GetSize() const         { return GetData()->GetSize(); } // src: Kernel/SF_String.h:202
};

template<class T>
class ArrayPOD
{
};

template<class T>
class AutoPtr
{
    T* pObject;
public:
    AutoPtr() : pObject(0) { }
};

class Log;

} // Scaleform

namespace Scaleform { namespace GFx {

class Movie;
class MovieDef;
class MovieImpl;
class ASMovieRootBase;
class ASSupport;
class DisplayObject;
class TextField;
class Loader;
class IMEManagerBase;
class ASStringManager;

// src: GFx/GFx_Value.h (Value, 32 bytes in the game build)
class Value
{
    char pad[32];
};

// src: GFx/GFx_Loader.h:146
class State : public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
        State_MultitouchInterface,
        State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
        State_AccelerometerInterface,
        State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder
    };
protected:
    StateType SType;
public:
    State(StateType st = State_None) : SType(st) { } // src: GFx/GFx_Loader.h:203
    virtual ~State() { } // src: GFx/GFx_Loader.h:204
};

// src: GFx/GFx_Loader.h:497
class FileOpenerBase : public State
{
public:
    virtual void* OpenFile(const char* purl, int flags = 0, int mode = 0);
    virtual SInt64 GetFileModifyTime(const char* purl); // src: GFx/GFx_Loader.h:513
    virtual void* OpenFileEx(const char* purl, Log* plog, int flags = 0, int mode = 0);
};

// src: GFx/GFx_Loader.h:560
class URLBuilder : public State
{
public:
    enum FileUse
    {
        File_Regular,
        File_Import,
        File_ImageImport,
        File_LoadMovie,
        File_LoadVars,
        File_LoadXML,
        File_LoadCSS,
        File_Sound
    };
    // src: GFx/GFx_Loader.h:587
    struct LocationInfo
    {
        FileUse Use;
        String  FileName;
        String  ParentPath;
        LocationInfo(FileUse use, const String& filename = "", const String& parentPath = "")
            : Use(use), FileName(filename), ParentPath(parentPath) { } // src: GFx/GFx_Loader.h:593
    };
    URLBuilder() : State(State_URLBuilder) // src: GFx/GFx_Loader.h:564
    {
        *reinterpret_cast<char**>(this) = &Scaleform_GFx_URLBuilder_vftable;
    }
    virtual void BuildURL(String* ppath, const LocationInfo& loc); // src: GFx/GFx_Loader.h:599
    static bool IsPathAbsolute(const char* putf8str); // src: GFx/GFx_Loader.h:604
    static bool ExtractFilePath(String* ppath); // src: GFx/GFx_Loader.h:606
    static void DefaultBuildURL(String* ppath, const LocationInfo& loc); // src: GFx/GFx_Loader.h:616
};

// src: GFx/GFx_Loader.h:1227
class StateBag
{
protected:
    virtual StateBag* GetStateBagImpl() const; // src: GFx/GFx_Loader.h:1230
public:
    virtual ~StateBag(); // src: GFx/GFx_Loader.h:1233
    virtual void SetState(State::StateType state, State* pstate); // src: GFx/GFx_Loader.h:1237
    virtual State* GetStateAddRef(State::StateType state) const; // src: GFx/GFx_Loader.h:1246
    virtual void GetStatesAddRef(State** pstateList, const State::StateType* pstates, unsigned count) const;
    Ptr<FileOpenerBase> GetFileOpener() const             { return *(FileOpenerBase*)GetStateAddRef(State::State_FileOpener); } // src: GFx/GFx_Loader.h:1326
    Ptr<URLBuilder>     GetURLBuilder() const             { return *(URLBuilder*)GetStateAddRef(State::State_URLBuilder); } // src: GFx/GFx_Loader.h:1335
};

// src: GFx/GFx_Loader.h:1487
class Loader : public StateBag
{
};

// src: GFx/GFx_ASMovieRootBase.h:41
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*        pMovieImpl; // src: GFx/GFx_ASMovieRootBase.h:44
    Ptr<ASSupport>    pASSupport;
    UByte             AVMVersion;
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; } // src: GFx/GFx_ASMovieRootBase.h:57
};

// src: GFx/GFx_Player.h:1712 (primary RefCountBase, secondary StateBag vptr, then pASMovieRoot)
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>
{
    char stateBagPad[8];
public:
    Ptr<ASMovieRootBase> pASMovieRoot; // src: GFx/GFx_Player.h:1715
    virtual MovieDef* GetMovieDef() const; // src: GFx/GFx_Player.h:1721
};

// src: GFx/GFx_Player.h (MovieDef primary vtable, GetFileURL at slot 12 in the game build)
class MovieDef
{
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v10();
    virtual void* v11();
    virtual const char* GetFileURL() const; // src: GFx/GFx_Player.h:194
};

// src: GFx/GFx_PlayerTasks.h:34
class LoadQueueEntry : public NewOverrideBase<StatMV_Other_Mem>
{
    LoadQueueEntry* pNext;
public:
    enum LoadMethod
    {
        LM_None,
        LM_Get,
        LM_Post,
        LM_Put,
        LM_Delete
    };
    int        Type;
    LoadMethod Method;
    String     URL;
    UInt32     EntryTime;
    bool       QuietOpen;
    bool       Canceled;
    virtual ~LoadQueueEntry();
};

// src: GFx/GFx_PlayerImpl.h:294
class MovieImpl : public Movie
{
    char pad[0x40 - 0x20];
public:
    MemoryHeap* pHeap; // src: GFx/GFx_PlayerImpl.h:1268
    MemoryHeap* GetMovieHeap() const { return pHeap; } // src: GFx/GFx_PlayerImpl.h:580
    void AddLoadQueueEntry(LoadQueueEntry* pentry); // src: GFx/GFx_PlayerImpl.h:674
};

// src: GFx/IME/GFx_IMEManager.h:135
class IMEManagerBase : public State
{
    Ptr<class ASIMEManager> pASIMEManager;
    Movie*                  pMovie;
    Loader*                 pLoader; // src: GFx/IME/GFx_IMEManager.h:139
    Ptr<TextField>          pTextField;
    SPInt                   CursorPosition;
    String                  CandidateSwfPath;
    bool                    IMEDisabled;
    char                    pad[7];
    char                    MovieASIMEManagerHash[8];
protected:
    bool                    bCheckIMEExists; // src: GFx/IME/GFx_IMEManager.h:147
public:
    Loader* GetLoader() { return pLoader; } // src: GFx/IME/GFx_IMEManager.h:176
    bool CheckCandListExists() { return bCheckIMEExists; } // src: GFx/IME/GFx_IMEManager.h:450
};

// src: GFx/GFx_ASString.h:51
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union
    {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;
    void AddRef() { RefCount++; } // src: GFx/GFx_ASString.h:76
    void Release() // src: GFx/GFx_ASString.h:80
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode(); // src: GFx/GFx_ASString.h:87
};

// src: GFx/GFx_ASString.h:366
class ASString
{
    ASStringNode* pNode;
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); } // src: GFx/GFx_ASString.h:374
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); } // src: GFx/GFx_ASString.h:386
    ~ASString() { pNode->Release(); } // src: GFx/GFx_ASString.h:391
};

// src: GFx/GFx_ASString.h:668
class ASStringManager
{
public:
    ASString CreateString(const String& str) // src: GFx/GFx_ASString.h:789
    {
        return ASString(CreateStringNode(str.ToCStr(), str.GetSize()));
    }
    ASStringNode* CreateStringNode(const char* pstr, UPInt length); // src: GFx/GFx_ASString.h:814
};

// src: GFx/GFx_ASIMEManager.h:30
class ASIMEManager : public RefCountBase<ASIMEManager, StatIME_Mem>
{
public:
    class IMEFuncHandler
    {
    public:
        IMEManagerBase* pimeManager;
    };
    String                  CandidateSwfPath; // src: GFx/GFx_ASIMEManager.h:34
    String                  CandidateSwfErrorMsg;
    Movie*                  pMovie; // src: GFx/GFx_ASIMEManager.h:36
    GFx::Value              pLangContext;
    DisplayObject*          pLangContext2;
    DisplayObject*          pStatusContext2;
    GFx::Value              pStatusContext;
    Movie*                  pMovieContext;
    TextField*              pTextField;
    Ptr<IMEFuncHandler>     CustomFuncCandList; // src: GFx/GFx_ASIMEManager.h:68
    Ptr<IMEFuncHandler>     CustomFuncLanguageBar;
    virtual ~ASIMEManager();
    virtual bool AcquireCandidateList(); // src: GFx/GFx_ASIMEManager.h:133
    IMEManagerBase* GetIMEManager() { return pimeManager; } // src: GFx/GFx_ASIMEManager.h:142
    IMEManagerBase* pimeManager; // src: GFx/GFx_ASIMEManager.h:144
};

}} // Scaleform::GFx

namespace Scaleform { namespace GFx { namespace AS3 {

class Object;
class VMAppDomain;
class WeakProxy;
class MovieRoot;
class IMEManager;

// src: GFx/AS3/Abc/AS3_Abc_Type.h:134
template<typename T>
class SPtr
{
    T* pObject;
public:
    SPtr() : pObject(0) { }
    SPtr(T* v) : pObject(v) { }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    operator T*() const { return pObject; }
};

namespace Instances { namespace fl_display { class Loader; class DisplayObjectContainer; } }
namespace Instances { namespace fl_net { class URLRequest; class URLLoader; } }

// src: GFx/AS3/AS3_Value.h:250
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
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 }; // src: GFx/AS3/AS3_Value.h:1155
    Value() : Flags(kUndefined) { } // src: GFx/AS3/AS3_Value.h:322
    ~Value() { Release(); } // src: GFx/AS3/AS3_Value.h:426
    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); } // src: GFx/AS3/AS3_Value.h:1158
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; } // src: GFx/AS3/AS3_Value.h:1376
    static bool IsString(const KindType k) { return k == kString; } // src: GFx/AS3/AS3_Value.h:1358
    bool IsNull() const // src: GFx/AS3/AS3_Value.h:1334
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == NULL;
    }
    static bool IsUndefined(const KindType k) { return k == kUndefined; } // src: GFx/AS3/AS3_Value.h:1361
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); } // src: GFx/AS3/AS3_Value.h:1364
    Object* GetObject() const { return value.VS._1.VObj; } // src: GFx/AS3/AS3_Value.h:1047
private:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; } // src: GFx/AS3/AS3_Value.h:1419
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; } // src: GFx/AS3/AS3_Value.h:1144
    void ReleaseInternal(); // src: GFx/AS3/AS3_Value.h:1533
    void ReleaseWeakRef(); // src: GFx/AS3/AS3_Value.h:1536
    void Release() // src: GFx/AS3/AS3_Value.h:1550
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    union Extra // src: GFx/AS3/AS3_Value.h:1587
    {
        Extra() : pWeakProxy(NULL) { }
        WeakProxy* pWeakProxy;
    };
    union V1U // src: GFx/AS3/AS3_Value.h:1596
    {
        Object* VObj;
    };
    union V2U // src: GFx/AS3/AS3_Value.h:1613
    {
        Object* VObj;
    };
    struct VStruct // src: GFx/AS3/AS3_Value.h:1623
    {
        V1U _1;
        V2U _2;
    };
    union VU // src: GFx/AS3/AS3_Value.h:1631
    {
        VU() { }
        double  VNumber;
        VStruct VS;
    };
    UInt32  Flags; // src: GFx/AS3/AS3_Value.h:1752
    Extra   Bonus;
    VU      value;
};

// src: GFx/AS3/AS3_VM.h (VM, HandleException at 0xa8 and CurrentDomain at 0x1a0 in the game build)
class VM
{
    char pad[0xa8];
    bool HandleException;
    char pad2[0x1a0 - 0xa9];
    SPtr<VMAppDomain> CurrentDomain;
public:
    bool IsException() const { return HandleException; } // src: GFx/AS3/AS3_VM.h:2309
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; } // src: GFx/AS3/AS3_VM.h:2691
    bool ConstructBuiltinValue(Value& v, const char* gname,
                               unsigned argc = 0, const Value* argv = NULL) // src: GFx/AS3/AS3_VM.h:2455
    {
        Construct(gname, GetCurrentAppDomain(), v, argc, argv);
        return (!IsException() && !v.IsNullOrUndefined());
    }
private:
    bool Construct(const char* gname, VMAppDomain& appDomain, Value& result, unsigned argc = 0, const Value* argv = NULL, bool extCall = true); // src: GFx/AS3/AS3_VM.h:2474
};

// src: GFx/AS3/AS3_MovieRoot.h:103
class NotifyLoadInitC : public RefCountBase<NotifyLoadInitC, Stat_Default_Mem>
{
public:
    virtual void OpenEventCallback() = 0;
    virtual void InitEventCallback() = 0;
    virtual void ErrorEventCallback() = 0;
    virtual void LoadEventCallback() = 0;
};

namespace Instances { namespace fl_display {

// src: GFx/AS3/Obj/Display/AS3_Obj_Display_Loader.h:101 (InitInstance at slot 13 in the game build)
class Loader
{
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void InitInstance(bool extCall); // src: GFx/AS3/Obj/Display/AS3_Obj_Display_Loader.h:129
};

} } // Instances::fl_display
namespace Instances { namespace fl_net {

// src: GFx/AS3/Obj/Net/AS3_Obj_Net_URLRequest.h:66
class URLRequest
{
public:
    void urlSet(const Value& result, const ASString& value); // src: GFx/AS3/Obj/Net/AS3_Obj_Net_URLRequest.h:145
};

class URLLoader
{
};

} } // Instances::fl_net

// src: GFx/AS3/AS3_MovieRoot.h:112
class LoadQueueEntry : public GFx::LoadQueueEntry
{
public:
    SPtr<Instances::fl_display::Loader>    mLoader;
    SPtr<Instances::fl_net::URLLoader>     mURLLoader;
    SPtr<Instances::fl_net::URLRequest>    mURLRequest;
    AutoPtr<ArrayPOD<UByte> >              mBytes;
    Ptr<NotifyLoadInitC>                   NotifyLoadInitCInterface;
    bool                                   FirstExec;
    char                                   pad[8];
    LoadQueueEntry(Instances::fl_net::URLRequest* request,
                   Instances::fl_display::Loader* loader,
                   LoadMethod method, bool quietOpen = false); // src: GFx/AS3/AS3_MovieRoot.h:158
    virtual ~LoadQueueEntry();
    void SetNotifyLoadInitCInterface(Ptr<NotifyLoadInitC> pinterface); // src: GFx/AS3/AS3_MovieRoot.h:169
};

// src: GFx/AS3/AS3_MovieRoot.h:411
class MovieRoot : public ASMovieRootBase
{
    char pad[0x48 - 0x28];
    VM* pAVM;
    char pad2[0x368 - 0x50];
    ASStringManager* pStringManager;
public:
    VM* GetAVM() const { return pAVM; } // src: GFx/AS3/AS3_MovieRoot.h:917
    ASStringManager* GetStringManager() { return pStringManager; }
    MemoryHeap* GetMovieHeap() const { return pMovieImpl->GetMovieHeap(); } // src: GFx/AS3/AS3_MovieRoot.h:675
    void AddLoadQueueEntry(LoadQueueEntry* pentry) // src: GFx/AS3/AS3_MovieRoot.h:697
    {
        pMovieImpl->AddLoadQueueEntry(pentry);
    }
};

// src: GFx/AS3/AS3_MovieRoot.h:1109
inline MovieRoot* ToAS3Root(GFx::MovieImpl* pm)
{
    return static_cast<MovieRoot*>(pm->pASMovieRoot.GetPtr());
}

// src: GFx/AS3/IME/AS3_IMEManager.h:37
class IMEManager : public ASIMEManager
{
public:
    unsigned            UnsupportedIMEWindowsFlag; // src: GFx/AS3/IME/AS3_IMEManager.h:42
    Log*                pLog;
    SInt32              CandidateListState; // src: GFx/AS3/IME/AS3_IMEManager.h:64
    GFx::Value          CandListVal;
    Ptr<ASIMEManager::IMEFuncHandler> pCustomFunc;
    virtual bool AcquireCandidateList(); // src: GFx/AS3/IME/AS3_IMEManager.h:205
};

// src: GFx/AS3/IME/AS3_IMEManager.cpp:184
class NotifyLoadInitCandidateList : public NotifyLoadInitC
{
public:
    NotifyLoadInitCandidateList(MovieRoot* pmovieRoot, Instances::fl_display::Loader* loader, IMEManager* pASIMEManager); // src: GFx/AS3/IME/AS3_IMEManager.cpp:188
    virtual void OpenEventCallback();
    virtual void LoadEventCallback();
    virtual void InitEventCallback();
    virtual void ErrorEventCallback();
    MovieRoot*                          pMovieRoot; // src: GFx/AS3/IME/AS3_IMEManager.cpp:263
    SPtr<Instances::fl_display::Loader> pLoader;
    Ptr<IMEManager>                     pASIMEManager;
};

}}} // Scaleform::GFx::AS3

namespace Scaleform { namespace GFx { namespace AS3 {

// src: GFx/AS3/IME/AS3_IMEManager.cpp:293
bool IMEManager::AcquireCandidateList()
{
    MovieRoot* pmovieRoot = ToAS3Root((MovieImpl*)(pMovie));
    Value result;
    Value result2;
    Value tmp;

    if (CandidateListState == 0)
    {
        if (GetIMEManager() && GetIMEManager()->CheckCandListExists())
        {
            // First check to see if the candidate list movie (ime.swf by default) exists in the context of the
            // current active movie- if not, it'll fail to load, so no point creating a load queue entry.

            Ptr<FileOpenerBase> pfileOpener = GetIMEManager()->GetLoader()->GetFileOpener();
            Ptr<URLBuilder> purlBuilder = GetIMEManager()->GetLoader()->GetURLBuilder();

            if (!purlBuilder)
                purlBuilder = *new URLBuilder();
            if (pfileOpener)
            {
                String parentPath;
                parentPath = pMovie->GetMovieDef()->GetFileURL();
                purlBuilder->ExtractFilePath(&parentPath);
                // Check if path is absolute. This needs to be done because: If the user
                // specifies a working directory and swf file to be loaded on start up (using
                // vis studio settings), then getfileurl will just return the name of the file to be loaded
                // for example, IMESample.swf. In this case, we need to use WinAPI to get the current
                // working directory and then append the candidateswfpath to it.
                // if the user drags/drops a swf file, then GetFileURL will return the actual
                // path and candidateswfpath can be appended directly to that path.
                if (purlBuilder->IsPathAbsolute(parentPath))
                {
                    URLBuilder::LocationInfo loc(URLBuilder::File_Regular, CandidateSwfPath, parentPath);

                    String path;
                    if (purlBuilder)
                        purlBuilder->BuildURL(&path, loc);
                    else
                        URLBuilder::DefaultBuildURL(&path, loc);

                    if (pfileOpener->GetFileModifyTime(path) == -1)
                        return false;
                }
                else
                {
                    wchar_t workingDir[MAX_PATH];
                    GetCurrentDirectoryW(MAX_PATH, workingDir);
                    char utf8workingDir[MAX_PATH];
                    UTF8Util::EncodeString(utf8workingDir, workingDir);
                    URLBuilder::LocationInfo loc(URLBuilder::File_Regular, CandidateSwfPath, String(utf8workingDir));
                    String path;
                    if (purlBuilder)
                        purlBuilder->BuildURL(&path, loc);
                    if (pfileOpener->GetFileModifyTime(path) == -1)
                        return false;
                }
            }
        }

        CandidateListState = 1; // means - "loading"
        VM* vm = pmovieRoot->GetAVM();

        if (!vm->ConstructBuiltinValue(result, "flash.display.Loader"))
            return false;

        if (!vm->ConstructBuiltinValue(result2, "flash.net.URLRequest"))
            return false;

        Instances::fl_display::Loader* loader = (Instances::fl_display::Loader*)(result.GetObject());
        loader->InitInstance(false);
        Instances::fl_net::URLRequest* request = (Instances::fl_net::URLRequest*)(result2.GetObject());
        ASString imeFile = pmovieRoot->GetStringManager()->CreateString(CandidateSwfPath);
        request->urlSet(tmp, imeFile);
        LoadQueueEntry::LoadMethod method = LoadQueueEntry::LM_None;

        LoadQueueEntry* pentry = new (pmovieRoot->GetMovieHeap()) LoadQueueEntry(request, loader, method);

        Ptr<NotifyLoadInitC> pnotifyCandidateListInit =
            *new NotifyLoadInitCandidateList(pmovieRoot, loader, this);
        pentry->SetNotifyLoadInitCInterface(pnotifyCandidateListInit);
        // Calling AddLoadQueueEntry ensures candidate list is always loaded in single threaded
        // mode eliminating complications resulting from multithreaded loading
        pmovieRoot->AddLoadQueueEntry(pentry);

        return true;
    }
    return true;
}

}}} // namespace Scaleform::GFx::AS3
