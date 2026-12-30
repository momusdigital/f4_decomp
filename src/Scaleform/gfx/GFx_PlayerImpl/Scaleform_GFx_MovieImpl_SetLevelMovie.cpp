// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp, MovieImpl::SetLevelMovie
// src: PC_PDB_2019 0x1421097b0

typedef unsigned __int64 UPInt;
typedef unsigned long UInt32;

inline void* operator new(UPInt, void* p) { return p; }
inline void operator delete(void*, void*) { }

extern "C" void* memmove(void*, const void*, UPInt);

namespace Scaleform {

template<class C>
class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) { }
    Ptr(C* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; }
    Ptr(const Ptr<C>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    Ptr<C>& operator=(const Ptr<C>& src) { return operator=(src.pObject); }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) { }
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH {
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
};

template<class T, class A, class P>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    P Policy;
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

template<class T, class A, class P>
struct ArrayData : public ArrayDataBase<T, A, P> {
    typedef ArrayDataBase<T, A, P> BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            A::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};

template<class T, int SID, class P>
class ArrayLH {
public:
    typedef AllocatorLH<T, SID> AllocatorType;
    typedef T ValueType;
    ArrayData<T, AllocatorLH<T, SID>, P> Data;

    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    void InsertAt(UPInt index, const ValueType& val = ValueType())
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        AllocatorType::Construct(Data.Data + index, val);
    }
};

namespace GFx {

class Resource {
public:
    virtual ~Resource();
    void Scaleform_GFx_Resource_AddRef();
    void Scaleform_GFx_Resource_Release();
    void AddRef() { Scaleform_GFx_Resource_AddRef(); }
    void Release() { Scaleform_GFx_Resource_Release(); }
};

class StateBagImpl {
public:
    virtual ~StateBagImpl();
    char pad[0x18];
    Ptr<StateBagImpl> pDelegate;
    void Scaleform_RefCountImpl_AddRef();
    void Scaleform_RefCountImpl_Release();
    void AddRef() { Scaleform_RefCountImpl_AddRef(); }
    void Release() { Scaleform_RefCountImpl_Release(); }
};

class AmpStats {
public:
    void AddRef();
    void Release();
    virtual ~AmpStats();
    virtual void a01();
    virtual void a02();
    virtual void a03();
    virtual void a04();
    virtual void a05();
    virtual void a06();
    virtual void SetName(const char* pcName);

};

class MovieDefImpl : public Resource {
public:
    char pad[0x18];
    Ptr<StateBagImpl> pStateBag;
    virtual ~MovieDefImpl();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual float GetWidth();
    virtual float GetHeight();
    virtual void f08();
    virtual float GetFrameRate();
    virtual void f0a();
    virtual void f0b();
    virtual const char* GetFileURL();

};

class DisplayObjContainer {
public:
    virtual ~DisplayObjContainer();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void d0a();
    virtual void d0b();
    virtual void d0c();
    virtual void d0d();
    virtual void d0e();
    virtual void d0f();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d1a();
    virtual void d1b();
    virtual void d1c();
    virtual void d1d();
    virtual void d1e();
    virtual void d1f();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d2a();
    virtual void d2b();
    virtual void d2c();
    virtual void d2d();
    virtual void d2e();
    virtual void d2f();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d3a();
    virtual void d3b();
    virtual void d3c();
    virtual void d3d();
    virtual void d3e();
    virtual void d3f();
    virtual void d40();
    virtual void d41();
    virtual MovieDefImpl* GetResourceMovieDef();
    virtual void e43();
    virtual void e44();
    virtual void e45();
    virtual void e46();
    virtual void e47();
    virtual void e48();
    virtual void e49();
    virtual void e4a();
    virtual void e4b();
    virtual void e4c();
    virtual void e4d();
    virtual void e4e();
    virtual void e4f();
    virtual void e50();
    virtual void e51();
    virtual void e52();
    virtual void e53();
    virtual void e54();
    virtual void e55();
    virtual void e56();
    virtual void e57();
    virtual void e58();
    virtual void e59();
    virtual void e5a();
    virtual void e5b();
    virtual void e5c();
    virtual void e5d();
    virtual void e5e();
    virtual void e5f();
    virtual void e60();
    virtual void e61();
    virtual void e62();
    virtual void e63();
    virtual void e64();
    virtual void e65();
    virtual void e66();
    virtual void e67();
    virtual void e68();
    virtual void e69();
    virtual void e6a();
    virtual void e6b();
    virtual void e6c();
    virtual void e6d();
    virtual void e6e();
    virtual void e6f();
    virtual void e70();
    virtual void e71();
    virtual void e72();
    virtual void e73();
    virtual void e74();
    virtual void e75();
    virtual void e76();
    virtual void e77();
    virtual void e78();
    virtual void e79();
    virtual void OnInsertionAsLevel(int level);

    UInt32 RefCount;
    void AddRef() { ++RefCount; }
    void Release() const { Scaleform_RefCountNTSImpl_Release(); }
    void Scaleform_RefCountNTSImpl_Release() const;
};

struct Viewport {
    int BufferWidth, BufferHeight;
    int Left, Top, Width, Height;
    unsigned Flags;
    int ScissorLeft, ScissorTop, ScissorWidth, ScissorHeight;
    float Scale, AspectRatio;
    Viewport(int bw, int bh, int left, int top, int w, int h, unsigned flags = 0)
    {
        BufferWidth = bw; BufferHeight = bh; Left = left; Top = top; Width = w; Height = h;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
        Flags = flags;
        AspectRatio = 1.0f; Scale = 1.0f;
    }
};

enum {
    Flag_ViewportSet = 0x1,
    Flag_NeedMouseUpdate = 0x80,
    Flag_LevelClipsChanged = 0x100
};

template <UInt32 mask>
inline void G_SetFlag(UInt32& pvalue, bool state)
{
    (state) ? (pvalue |= mask) : (pvalue &= (~mask));
}

template <UInt32 mask>
inline bool G_IsFlagSet(UInt32 value)
{
    return (value & mask) != 0;
}

class MovieImpl {
public:
    struct LevelInfo {
        int Level;
        Ptr<DisplayObjContainer> pSprite;
    };

    char pad0[0x28];
    Ptr<AmpStats> AdvanceStats;
    char pad1[0x10];
    Ptr<MovieDefImpl> pMainMovieDef;
    DisplayObjContainer* pMainMovie;
    ArrayLH<LevelInfo, 327, ArrayDefaultPolicy> MovieLevels;
    char pad2[0x10];
    Ptr<StateBagImpl> pStateBag;
    char pad3[0x1d4];
    float FrameTime;
    char pad4[0x2d20];
    UInt32 Flags;

    virtual ~MovieImpl();
    virtual MovieDefImpl* GetMovieDef();
    virtual void m02();
    virtual void m03();
    virtual void m04();
    virtual void m05();
    virtual void m06();
    virtual void m07();
    virtual void m08();
    virtual void m09();
    virtual void m0a();
    virtual void m0b();
    virtual void SetViewport(const Viewport& viewDesc);

    void SetMainContainer(DisplayObjContainer* p) { pMainMovie = p; }
    void SetMovieDefImpl(MovieDefImpl* p) { pMainMovieDef = p; }
    bool SetLevelMovie(int level, DisplayObjContainer* psprite);
};

bool MovieImpl::SetLevelMovie(int level, DisplayObjContainer* psprite)
{
    unsigned i = 0;

    for (; i < MovieLevels.GetSize(); i++)
    {
        if (MovieLevels[i].Level >= level)
        {
            if (MovieLevels[i].Level == level)
            {
                return 0;
            }
            break;
        }
    }
    G_SetFlag<Flag_LevelClipsChanged>(Flags, true);

    MovieImpl::LevelInfo li;
    li.Level = level;
    li.pSprite = psprite;
    MovieLevels.InsertAt(i, li);

    psprite->OnInsertionAsLevel(level);

    if (level == 0)
    {
        SetMainContainer(psprite);
        SetMovieDefImpl(psprite->GetResourceMovieDef());
        if (pMainMovieDef && AdvanceStats)
        {
            AdvanceStats->SetName(pMainMovieDef->GetFileURL());
        }
        pStateBag->pDelegate = pMainMovieDef->pStateBag;
        FrameTime = 1.0f / GetMovieDef()->GetFrameRate();

        if (!G_IsFlagSet<Flag_ViewportSet>(Flags))
        {
            MovieDefImpl* pdef = psprite->GetResourceMovieDef();
            Viewport desc((int)pdef->GetWidth(), (int)pdef->GetHeight(), 0, 0, (int)pdef->GetWidth(), (int)pdef->GetHeight());
            SetViewport(desc);
        }
    }

    G_SetFlag<Flag_NeedMouseUpdate>(Flags, true);
    return 1;
}

}}
