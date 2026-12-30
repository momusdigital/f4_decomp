// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp, DisplayObject::CreateCharacterHandle
// src: PC_PDB_2019 0x1421e5170
// Note: Ptr<C>::operator=(C&) uses __forceinline, which is what the library's SF_INLINE on it (Kernel/SF_RefCount.h:457) expands to on MSVC (Kernel/SF_Types.h:388).
typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;

inline void* operator new(UPInt, void* p, int) { return p; }
inline void operator delete(void*, void*, int) {}

namespace Scaleform {

class MemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09();
    virtual void* Alloc(UPInt size, void* info);
    virtual void* v0b();
    virtual void Free(void* p);
};

}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class Memory {
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template<int Stat>
class NewOverrideBase {
public:
    void operator delete(void* p) { Memory::Free(p); }
    void* operator new(UPInt, void* p, int) { return p; }
    void operator delete(void*, void*, int) {}
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    operator C* () const { return pObject; }
    __forceinline const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
};

namespace GFx {

class ASStringManager;

class ASStringNode
{
public:
    const char* pData;
    ASStringManager* pManager;
    void* pOther;
    unsigned RefCount;
    unsigned pad1c[6];
    void ReleaseNode();
    void AddRef() { RefCount++; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString
{
public:
    ASStringNode* pNode;
    ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASStringManager* GetManager() const { return pNode->pManager; }
    const char* ToCStr() const { return pNode->pData; }
    ASString& operator = (const ASString& src)
    {
        src.pNode->AddRef();
        pNode->Release();
        pNode = src.pNode;
        return *this;
    }
};

class String
{
    void* pData;
public:
    String();
    ~String();
    void operator += (const char* str);
};

class ASStringManager
{
public:
    unsigned char pad[0x40];
    ASStringNode EmptyStringNode;
    ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
    ASString CreateString(const String& str);
};

class DisplayObject;

class CharacterHandle : public NewOverrideBase<322>
{
    int RefCount;
    DisplayObject* pCharacter;
    ASString Name;
    ASString NamePath;
    ASString OriginalName;
public:
    CharacterHandle(const ASString& name, DisplayObject* pparent, DisplayObject* pcharacter = 0);
    ~CharacterHandle() {}
    void AddRef() { RefCount++; }
    void Release(unsigned flags = 0)
    {
        RefCount--;
        if (RefCount <= 0)
            delete this;
    }
};

class ASMovieRootBase
{
public:
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27(); virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31(); virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35(); virtual void a36(); virtual void a37(); virtual void a38(); virtual void a39(); virtual void a40(); virtual void a41(); virtual void a42(); virtual void a43(); virtual void a44(); virtual void a45(); virtual void a46(); virtual void a47(); virtual void a48(); virtual void a49(); virtual void a50(); virtual void a51(); virtual void a52(); virtual void a53(); virtual void a54(); virtual void a55(); virtual void a56(); virtual void a57(); virtual void a58(); virtual void a59();

    virtual ASStringManager* GetStringManager();
};

class MovieImpl
{
public:
    unsigned char pad0[0x18];
    ASMovieRootBase* pASMovieRoot;
    unsigned char pad1[0x40 - 0x20];
    MemoryHeap* pHeap;
    ASStringManager* GetStringManager() { return pASMovieRoot->GetStringManager(); }
    MemoryHeap* GetMovieHeap() { return pHeap; }
};

class MovieRoot
{
public:
    virtual int GetAVMVersion() const;
    unsigned char pad[8];
    MovieImpl* pMovieImpl;
};

class DisplayObject
{
public:
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5(); virtual void b6(); virtual void b7(); virtual void b8(); virtual void b9(); virtual void b10(); virtual void b11(); virtual void b12(); virtual void b13(); virtual void b14(); virtual void b15(); virtual void b16(); virtual void b17(); virtual void b18(); virtual void b19(); virtual void b20(); virtual void b21(); virtual void b22(); virtual void b23(); virtual void b24(); virtual void b25(); virtual void b26(); virtual void b27(); virtual void b28(); virtual void b29();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3(); virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7(); virtual void c8(); virtual void c9(); virtual void c10(); virtual void c11(); virtual void c12(); virtual void c13(); virtual void c14(); virtual void c15(); virtual void c16(); virtual void c17(); virtual void c18(); virtual void c19(); virtual void c20(); virtual void c21(); virtual void c22(); virtual void c23(); virtual void c24(); virtual void c25(); virtual void c26(); virtual void c27(); virtual void c28(); virtual void c29();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21();
    virtual ASString CreateNewInstanceName() const;

    unsigned char pad08[0x18];
    MovieRoot* pASRoot;
    unsigned char pad28[0x10];
    DisplayObject* pParent;
    unsigned char pad40[0x2a];
    UInt16 Flags;
    unsigned char pad6c[4];
    mutable Ptr<CharacterHandle> pNameHandle;

    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
    int GetAVMVersion() const { return pASRoot->GetAVMVersion(); }
    bool IsAVM1() const { return GetAVMVersion() == 1; }
    const char* GetAbsolutePath(String* ppath) const;
    bool IsUnloaded() const { return (Flags & 0x10) != 0; }
    CharacterHandle* CreateCharacterHandle() const;
};

CharacterHandle::CharacterHandle(const ASString& name, DisplayObject* pparent, DisplayObject* pcharacter)
    : Name(name), NamePath(name.GetManager()->CreateEmptyString()), OriginalName(name)
{
    RefCount = 1;
    pCharacter = pcharacter;

    if (pcharacter && pcharacter->IsAVM1())
    {
        String namePathBuff;
        if (pparent)
        {
            pparent->GetAbsolutePath(&namePathBuff);
            namePathBuff += ".";
        }
        namePathBuff += Name.ToCStr();
        NamePath = name.GetManager()->CreateString(namePathBuff);
    }
}

CharacterHandle* DisplayObject::CreateCharacterHandle() const
{
    if (!pNameHandle)
    {
        MovieImpl* proot = GetMovieImpl();

        if (IsUnloaded())
        {
            void* mem = proot->GetMovieHeap()->Alloc(sizeof(CharacterHandle), 0);
            pNameHandle = *(mem ? new(mem, 0) CharacterHandle(proot->GetStringManager()->CreateEmptyString(), 0, 0) : 0);
            return pNameHandle;
        }

        ASString name(CreateNewInstanceName());
        void* mem = proot->GetMovieHeap()->Alloc(sizeof(CharacterHandle), 0);
        pNameHandle = *(mem ? new(mem, 0) CharacterHandle(name, pParent, const_cast<DisplayObject*>(this)) : 0);
    }

    return pNameHandle;
}

}}
