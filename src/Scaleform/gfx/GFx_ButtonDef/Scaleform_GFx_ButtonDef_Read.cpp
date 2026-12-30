// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ButtonDef.cpp, ButtonDef::Read
// src: PC_PDB_2019 0x14231eba0
typedef unsigned __int64 size_t;
extern "C" void* memmove(void*, const void*, size_t);

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

typedef size_t UPInt;

class RefCountVImpl
{
public:
    void AddRef();
    void Release();
};

template<class C> class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& other) { if (other.pObject) other.pObject->AddRef(); pObject = other.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};

namespace Render {

struct FilterSet : RefCountVImpl {};

struct __declspec(align(16)) Matrix2F
{
    float M[2][4];
    Matrix2F()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
    Matrix2F(const Matrix2F& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
};

struct __declspec(align(16)) Cxform
{
    float M[2][4];
    Cxform();
};

typedef int BlendMode;

} // namespace Render

namespace GFx {

enum TagType
{
    Tag_ButtonCharacter  = 7,
    Tag_ButtonSound      = 17,
    Tag_ButtonCharacter2 = 34
};

class LoadProcess;

struct ResourceId
{
    unsigned Id;
    ResourceId() : Id(0x40000) {}
};

class ButtonRecord
{
public:
    Render::Matrix2F      ButtonMatrix;
    Render::Cxform        ButtonCxform;
    Ptr<Render::FilterSet> pFilters;
    ResourceId            CharacterId;
    unsigned short        Depth;
    Render::BlendMode     BlendMode;
    unsigned char         Flags;

    ButtonRecord() : Flags(0) {}
    bool Read(LoadProcess* p, TagType tagType);
};

void SkipButtonSoundDef(LoadProcess* p);

class ButtonActionBase;

template<class T> struct ArrayLH
{
    T*     Data;
    UPInt  Size;
    UPInt  Capacity;

    void Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonRecord(const void* pheapAddr, UPInt newSize);

    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) { return Data[i]; }

    __forceinline void InsertAt(UPInt index, const T& val)
    {
        UPInt oldSize = Size;
        UPInt newSize = Size + 1;
        Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonRecord(this, newSize);
        if (newSize > oldSize)
        {
            T* p = Data + oldSize;
            for (UPInt n = newSize - oldSize; n; --n, ++p)
                if (p) new (p) T;
        }
        if (index < Size - 1)
            memmove(Data + index + 1, Data + index, (Size - 1 - index) * sizeof(T));
        T* d = Data + index;
        if (d) new (d) T(val);
    }
};

class CharacterDef
{
public:
    virtual ~CharacterDef();
    char pad[24];
};

class AS2Support
{
public:
    virtual ~AS2Support();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void ReadButtonActions(LoadProcess* p, class ButtonDef* def, TagType tagType);
    virtual void ReadButton2ActionConditions(LoadProcess* p, class ButtonDef* def, TagType tagType);
};

struct LoadStates
{
    char        pad[0x48];
    AS2Support* pAS2Support;
};

struct LoadData
{
    char     pad[0xd0];
    unsigned FileAttributes;
};

struct Stream
{
    char     pad[0x4c];
    unsigned Pos;
    unsigned DataSize;
    unsigned FilePos;

    int Tell() { return FilePos - DataSize + Pos; }
    void SetPosition(int pos);
};

template<class T> class LogBase
{
public:
    virtual ~LogBase() {}
    void LogError(const char* fmt, ...) const;
};

class LoaderTask
{
public:
    virtual ~LoaderTask();
    char        pad0[0x10];
    LoadStates* pLoadStates;
};

class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    unsigned char ReadU8();
    unsigned short ReadU16();

    LoadStates* GetLoadStates() const { return pLoadStates; }
    unsigned GetFileAttributes() const { return pLoadData->FileAttributes; }
    Stream* GetStream() { return !pAltStream ? &ProcessInfoStream : pAltStream; }
    int Tell() { return GetStream()->Tell(); }
    void SetPosition(int pos) { GetStream()->SetPosition(pos); }

    char        pad2[0x10];
    LoadData*   pLoadData;
    char        pad3a[0x10];
    Stream      ProcessInfoStream;
    char        pad3[0x418 - 0x50 - sizeof(Stream)];
    Stream*     pAltStream;
};

enum { FileAttr_UseActionScript3 = 8 };

class ButtonDef : public CharacterDef
{
public:
    void Read(LoadProcess* p, TagType tagType);

    ArrayLH<ButtonRecord>                 ButtonRecords;
    ArrayLH<Ptr<ButtonActionBase> >       ButtonActions;
    void*                                 pScale9Grid;
    bool                                  Menu;
};

void ButtonDef::Read(LoadProcess* p, TagType tagType)
{
    if (tagType == Tag_ButtonCharacter)
    {
        for (;;)
        {
            ButtonRecord r;
            if (r.Read(p, tagType) == false)
                break;

            unsigned i;
            for (i = 0; i < ButtonRecords.GetSize(); i++)
                if (ButtonRecords[i].Depth > r.Depth)
                    break;
            ButtonRecords.InsertAt(i, r);
        }

        if (!(p->GetFileAttributes() & FileAttr_UseActionScript3))
        {
            if (p->GetLoadStates()->pAS2Support)
                p->GetLoadStates()->pAS2Support->ReadButtonActions(p, this, tagType);
            else
                p->LogError("GFx_ButtonLoader - AS2 support is not installed. Actions are skipped.");
        }
        else
            p->LogError("GFx_ButtonLoader - AS3 Button shouldn't have AS2 actions. Skipped.");
    }
    else if (tagType == Tag_ButtonSound)
    {
        SkipButtonSoundDef(p);
    }
    else if (tagType == Tag_ButtonCharacter2)
    {
        Menu = p->ReadU8() != 0;

        int Button2_actionOffset = p->ReadU16();
        int NextActionPos = p->Tell() + Button2_actionOffset - 2;

        for (;;)
        {
            ButtonRecord r;
            if (r.Read(p, tagType) == false)
                break;
            unsigned i;
            for (i = 0; i < ButtonRecords.GetSize(); i++)
                if (ButtonRecords[i].Depth > r.Depth)
                    break;
            ButtonRecords.InsertAt(i, r);
        }

        if (Button2_actionOffset > 0)
        {
            if (!(p->GetFileAttributes() & FileAttr_UseActionScript3))
            {
                if (p->GetLoadStates()->pAS2Support)
                {
                    p->SetPosition(NextActionPos);
                    p->GetLoadStates()->pAS2Support->ReadButton2ActionConditions(p, this, tagType);
                }
                else
                    p->LogError("GFx_ButtonLoader - AS2 support is not installed. Actions are skipped.");
            }
            else
                p->LogError("GFx_ButtonLoader - AS3 Button shouldn't have AS2 actions. Skipped.");
        }
    }
}

}}
