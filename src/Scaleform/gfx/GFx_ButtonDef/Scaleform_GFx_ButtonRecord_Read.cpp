// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ButtonDef.cpp, ButtonRecord::Read
// src: PC_PDB_2019 0x14231f190
#include "f4_common.h"

namespace Scaleform {

typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef unsigned int   UInt32;

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    int RefCount;
    void AddRef();
    void Release();
};

template<class C> class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* GetPtr() const { return pObject; }
};

class MemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09();
    virtual void* Alloc(size_t size, void* info);
};

namespace Render {

template<class T> class Matrix2x4 {
public:
    T M[2][4];
};
typedef Matrix2x4<float> Matrix2F;

class Cxform {
public:
    float M[2][4];
};

enum BlendMode { Blend_None = 0 };

class Filter;
class FilterSet : public RefCountVImpl {
public:
    char pad[0x38 - 0x10];
    FilterSet(Filter* f = 0);
};

} // Render

namespace GFx {

enum TagType { Tag_DefineButton2 = 34 };

template<class T> class LogBase {
public:
    void LogParse(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream>
{
public:
    char     pad0[0x29];
    UByte    UnusedBits;
    char     pad1[0x4c - 0x2a];
    unsigned Pos;
    unsigned DataSize;
    char     pad2[8];
    UByte*   pBuffer;

    void Align() { UnusedBits = 0; }
private:
    bool PopulateBuffer(int size);
    bool PopulateBuffer1();
public:
    bool EnsureBufferSize1()
    {
        Align();
        if (((int)DataSize - (int)Pos) < 1)
            return PopulateBuffer1();
        return true;
    }
    bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize - (int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }
    UByte ReadU8()
    {
        EnsureBufferSize1();
        return pBuffer[Pos++];
    }
    UInt16 ReadU16()
    {
        EnsureBufferSize(sizeof(UInt16));
        UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos + 1] << 8));
        Pos += sizeof(UInt16);
        return val;
    }
    void ReadMatrix(Render::Matrix2F* pm);
    void ReadCxformRgba(Render::Cxform* pcx);
    void LogParseClass(const Render::Cxform&) {}
    void LogParseClass(const Render::Matrix2F&) {}
};

unsigned LoadFilters(Stream* pin, Render::FilterSet* filters);

class ResourceId {
    UInt32 Id;
public:
    explicit ResourceId(UInt32 v) { Id = v; }
    ResourceId(const ResourceId& s) { Id = s.Id; }
};

class LoadProcessData {
public:
    char pad[0x38];
    MemoryHeap* pHeap;
    MemoryHeap* GetHeap() const { return pHeap; }
};

class LoadProcess
{
public:
    char     pad0[0x38];
    LoadProcessData* pLoadData;
    char     pad1[0x50 - 0x40];
    char     ProcessInfoStream[0x418 - 0x50];
    Stream*  pAltStream;

    Stream* GetStream() { return !pAltStream ? reinterpret_cast<Stream*>(ProcessInfoStream) : pAltStream; }
    UByte  ReadU8()  { return GetStream()->ReadU8(); }
    UInt16 ReadU16() { return GetStream()->ReadU16(); }
    MemoryHeap* GetLoadHeap() const { return pLoadData->GetHeap(); }
};

class ButtonRecord
{
public:
    enum { Mask_Up = 1 << 3, Mask_Over = 1 << 2, Mask_Down = 1 << 1, Mask_HitTest = 1 << 0 };
    Render::Matrix2F      ButtonMatrix;
    Render::Cxform        ButtonCxform;
    Ptr<Render::FilterSet> pFilters;
    ResourceId            CharacterId;
    UInt16                Depth;
    Render::BlendMode     BlendMode;
    UByte                 Flags;

    bool Read(LoadProcess* p, TagType tagType);
};

} // GFx
} // Scaleform

inline void* operator new(size_t sz, Scaleform::MemoryHeap* h) { return h->Alloc(sz, 0); }
inline void operator delete(void*, Scaleform::MemoryHeap*) {}

namespace Scaleform { namespace GFx {

bool ButtonRecord::Read(LoadProcess* p, TagType tagType)
{
    int flags = p->ReadU8();
    if (flags == 0)
        return false;

    Stream* pin = p->GetStream();

    pin->LogParse("-- action record:  ");
    Flags = 0;
    if (flags & 8)
    {
        Flags |= Mask_HitTest;
        pin->LogParse("HitTest ");
    }
    if (flags & 4)
    {
        Flags |= Mask_Down;
        pin->LogParse("Down ");
    }
    if (flags & 2)
    {
        Flags |= Mask_Over;
        pin->LogParse("Over ");
    }
    if (flags & 1)
    {
        Flags |= Mask_Up;
        pin->LogParse("Up ");
    }
    pin->LogParse("\n");

    int characterId = p->ReadU16();
    CharacterId     = ResourceId(characterId);
    Depth           = p->ReadU16();
    pin->ReadMatrix(&ButtonMatrix);

    pin->LogParse("   CharId = %d, Depth = %d\n", characterId, Depth);
    pin->LogParse("   mat:\n");
    pin->LogParseClass(ButtonMatrix);

    if (tagType == 34)
    {
        pin->ReadCxformRgba(&ButtonCxform);
        pin->LogParse("   cxform:\n");
        pin->LogParseClass(ButtonCxform);
    }

    if (flags & 0x10)
    {
        pin->LogParse("   HasFilters\n");

        Ptr<Render::FilterSet> filters = *new(p->GetLoadHeap()) Render::FilterSet;
        if (LoadFilters(pin, filters.GetPtr()))
            pFilters = filters;
    }
    if (flags & 0x20)
    {
        UByte blendMode = pin->ReadU8();
        if ((blendMode < 1) || (blendMode > 14))
        {
            blendMode = 1;
        }
        BlendMode = (Render::BlendMode)blendMode;
        pin->LogParse("   HasBlending, %d\n", (int)BlendMode);
    }
    else
    {
        BlendMode = Render::Blend_None;
    }

    return true;
}

}}
