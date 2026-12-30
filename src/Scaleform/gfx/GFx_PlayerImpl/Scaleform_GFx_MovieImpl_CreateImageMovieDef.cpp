// src: Scaleform GFx 4.3.28, GFx/GFx_PlayerImpl.cpp, MovieImpl::CreateImageMovieDef
// src: PC_PDB_2019 0x1420ff130
#include "f4_common.h"

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

typedef size_t UPInt;
typedef long long SInt64;

class MemoryHeap
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void* Alloc(UPInt size, const void* info) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

template<class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr& operator = (T* p) { pObject = p; return *this; }
    Ptr& operator = (T& r) { pObject = &r; return *this; }
    T* operator -> () const { return pObject; }
    T* GetPtr() const { return pObject; }
    T* pObject;
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Release();
    int RefCount;
};

class Log;
class RefCountVHolder : public RefCountVImpl {};

namespace GFx {

class StateBagImpl;
class LoaderImpl;
class MovieDefBindStates;
class FileOpener;
class ImageResource;
class Log;

class ImageCreator : public RefCountVImpl {};

class LogState : public RefCountVImpl
{
public:
    char padLog[0x20 - 0x10];
    Scaleform::Log* pLog;
};

class ResourceKeyInterface
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Release(void* h) = 0;
};

class ResourceKey
{
public:
    ResourceKey(const ResourceKey& src) : pKeyInterface(src.pKeyInterface), hKeyData(src.hKeyData) {}
    ~ResourceKey() { if (pKeyInterface) pKeyInterface->Release(hKeyData); }
    ResourceKeyInterface* pKeyInterface;
    void* hKeyData;
};

class Resource
{
public:
    void Release();
    char pad[0x40];
};

class MovieDataDef : public Resource
{
public:
    enum MovieDataType { MT_Empty, MT_Flash, MT_Image };

    class LoadTaskData
    {
    public:
        bool InitImageFileMovieDef(unsigned fileLength, ImageResource* pimage, ImageCreator* pcreator,
                                   Scaleform::Log* plog, bool bilinear);
    };

    MovieDataDef(const ResourceKey& key, MovieDataType mtype, const char* pfilename, MemoryHeap* pheap,
                 bool debugHeap, UPInt arena);
    static ResourceKey CreateMovieFileKey(const char* purl, SInt64 modifyTime, FileOpener* pfo,
                                          ImageCreator* pimageCreator);

    static MovieDataDef* Create(const ResourceKey& key, MovieDataType mtype, const char* pfilename,
                                MemoryHeap* pheap)
    {
        MemoryHeap* h = pheap ? pheap : Scaleform_Memory_pGlobalHeap;
        void* mem = h->Alloc(sizeof(MovieDataDef), 0);
        return mem ? new(mem) MovieDataDef(key, mtype, pfilename, pheap, false, 0) : 0;
    }

    LoadTaskData* pData;
};

class MovieDefImpl
{
public:
    MovieDefImpl(MovieDataDef* pdataDef, MovieDefBindStates* pbindStates, LoaderImpl* ploaderImpl,
                 unsigned loadConstants, StateBagImpl* pdelegate, MemoryHeap* pheap, bool fullyLoaded,
                 UPInt arena);

    char pad0[0x28];
    LoaderImpl* pLoaderImpl;
    char pad1[0x40 - 0x30];
};

class StateBag
{
public:
    virtual void Slot0() {}
    virtual void Slot1() {}
    virtual void Slot2() {}
    virtual ImageCreator* GetStateAddRef(unsigned state) const { return 0; }
    void* padBag;
};

class RefCountPad
{
public:
    virtual ~RefCountPad() {}
    int RefCount;
};

class StateBagImpl : public RefCountPad, public StateBag
{
public:
    StateBagImpl* GetDelegate() const { return pDelegate; }
    StateBagImpl* pDelegate;
};

class LoadStates : public RefCountVImpl
{
public:
    LoadStates(LoaderImpl* ploader, StateBag* pstates, MovieDefBindStates* pbindStates);
    void SetRelativePathForDataDef(MovieDataDef* pdef);

    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    char pad0[0x60 - 0x20];
    LoaderImpl* pLoaderImpl;
    char pad1[0x90 - 0x68];

    MovieDefBindStates* GetBindStates() const { return pBindStates.GetPtr(); }
    Scaleform::Log* GetLog() const { return pLog.GetPtr() ? pLog->pLog ? pLog->pLog : Scaleform_Log_GetGlobalLog() : 0; }
    static Scaleform::Log* Scaleform_Log_GetGlobalLog();
};

class MovieImpl
{
public:
    MovieDefImpl* CreateImageMovieDef(ImageResource* pimageResource, bool bilinear, const char* purl,
                                      LoadStates* pls);

    LoaderImpl* GetLoaderImpl() const { return pMainMovieDef->pLoaderImpl; }
    MemoryHeap* GetMovieHeap() const { return pHeap; }
    Ptr<ImageCreator> GetImageCreator() const
    {
        Ptr<ImageCreator> p;
        p = *bag.GetStateAddRef(0xe);
        return p;
    }

    char pad0[0x10];
    StateBag bag;
    char pad1[0x40 - 0x20];
    MemoryHeap* pHeap;
    MovieDefImpl* pMainMovieDef;
    char pad2[0x80 - 0x50];
    StateBagImpl* pStateBag;
};

MovieDefImpl* MovieImpl::CreateImageMovieDef(ImageResource* pimageResource, bool bilinear, const char* purl,
                                             LoadStates* pls)
{
    MovieDefImpl* pdefImpl = 0;
    Ptr<LoadStates> plsRef;

    if (!pls)
    {
        void* mem = Scaleform_Memory_pGlobalHeap->Alloc(sizeof(LoadStates), 0);
        plsRef = *(mem ? new(mem) LoadStates(GetLoaderImpl(), pStateBag, 0) : 0);
        pls = plsRef.GetPtr();
    }

    if (pimageResource)
    {
        ResourceKey createKey = MovieDataDef::CreateMovieFileKey(purl, 0, 0, 0);
        MemoryHeap* pheap = GetMovieHeap();

        Ptr<MovieDataDef> pimageMovieDataDef;
        pimageMovieDataDef = MovieDataDef::Create(createKey, MovieDataDef::MT_Image, purl, pheap);

        if (!pimageMovieDataDef.GetPtr())
            return 0;
        if (!pimageMovieDataDef->pData->InitImageFileMovieDef(0, pimageResource, GetImageCreator().GetPtr(),
                                                              pls->GetLog(), bilinear))
            return 0;

        pls->SetRelativePathForDataDef(pimageMovieDataDef.GetPtr());

        void* mem = pheap->Alloc(sizeof(MovieDefImpl), 0);
        pdefImpl = mem ? new(mem) MovieDefImpl(pimageMovieDataDef.GetPtr(), pls->GetBindStates(),
                                               pls->pLoaderImpl, 0, pStateBag->GetDelegate(), pheap, true, 0)
                       : 0;
    }
    return pdefImpl;
}

}}
