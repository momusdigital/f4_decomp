// Functions of Scaleform/gfx/GFx_FontManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1422de320  Scaleform/gfx/GFx_FontManager.cpp:88
namespace ns_Scaleform_GFx_FontManager_ctor_MovieImpl {
// src: PC_PDB_2019 0x1422de320
// Scaleform::GFx::FontManager::FontManager(MovieImpl* movie, MovieDefImpl* pdefImpl, FontManagerStates* pstate)
// (Scaleform/GFx/GFx_FontManager.cpp)

extern const void* const Scaleform_GFx_FontManager_vftable[];   // Scaleform::GFx::FontManager vtable

namespace Scaleform {

    // src: RTTI (vtable ??_7RefCountImplCore@Scaleform@@6B@)
    class RefCountImplCore {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

    // src: PC_PDB_2019
    class String {
    public:
        String();

        void* pData;   // 00
    };

    template <class C>
    class Ptr {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    namespace Render {
        namespace Text {
            // src: PC_PDB_2019 (FontManagerBase : RefCountBase<FontManagerBase, Stat>)
            class __declspec(novtable) FontManagerBase : public RefCountImplCore {
            public:
                FontManagerBase(const void* const* apVtable)
                {
                    *reinterpret_cast<const void* const**>(this) = apVtable;
                }
            };
        }
    }

    namespace GFx {
        class MovieImpl;
        class MovieDefImpl;
        class FontManagerStates;
        class ResourceWeakLib;
        class FontHandle;
        class MovieDataDef;

        namespace FontMap {
            // src: PC_PDB_2019
            struct MapEntry {
                MapEntry() : ScaleFactor(1.0f), Flags(0x10) {}

                String Name;          // 00
                float ScaleFactor;    // 08
                unsigned int Flags;   // 0c
            };
        }

        // src: PC_PDB_2019
        class __declspec(novtable) FontManager : public Render::Text::FontManagerBase {
        public:
            FontManager(MovieImpl* movie, MovieDefImpl* pdefImpl, FontManagerStates* pstate);

        private:
            void commonInit();

            struct CreatedFontsSet {
                CreatedFontsSet() : pTable(0) {}
                void* pTable;
            };
            struct FontMoviesArray {
                FontMoviesArray() : Data(0), Size(0), Capacity(0) {}
                Ptr<MovieDataDef>* Data;
                unsigned __int64 Size;
                unsigned __int64 Capacity;
            };

            CreatedFontsSet CreatedFonts;       // 10
            FontMoviesArray FontMovies;         // 18
            MovieDefImpl* pDefImpl;             // 30
            ResourceWeakLib* pWeakLib;          // 38
            FontManagerStates* pState;          // 40
            Ptr<FontHandle> pEmptyFont;         // 48
            FontMap::MapEntry FontMapEntry;     // 50
            MovieImpl* pMovie;                  // 60
            Ptr<FontHandle> pIMECandidateFont;  // 68
        };

        FontManager::FontManager(MovieImpl* movie, MovieDefImpl* pdefImpl, FontManagerStates* pstate)
            : Render::Text::FontManagerBase(Scaleform_GFx_FontManager_vftable)
        {
            pMovie = movie;
            pDefImpl = pdefImpl;
            pWeakLib = 0;
            pState = pstate;
            commonInit();
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontManager_ctor_MovieImpl

// @f4 0x1422df580  Scaleform/gfx/GFx_FontManager.cpp:167
namespace ns_Scaleform_GFx_AddSearchInfo_GFx_FontManager_5 {
// src: reasoned name, 0x1422df580 (Scaleform/GFx/GFx_FontManager.cpp)
// A debug-dump helper of the font manager: appends one line to a text buffer, indented by three spaces per level.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform GFx SDK (MemoryHeap virtual interface; only the slot used here is named)
class MemoryHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* ptr);
};

// Scaleform::Memory::pGlobalHeap
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: Scaleform GFx SDK (AtomicOps<SInt32>::ExchangeAdd_NoSync)
inline long ExchangeAdd_NoSync(long* p, long val)
{
    long old = _InterlockedExchangeAdd(p, val);
    return old;
}

const UPInt String_LengthIsSize = (UPInt)1 << 63;

// src: Scaleform GFx SDK (String, reduced)
class String
{
public:
    enum HeapType
    {
        HT_Mask = 3
    };

    struct DataDesc
    {
        UPInt Size;
        long RefCount;
        char Data[1];

        UPInt GetSize() const { return Size & ~String_LengthIsSize; }
        void Release()
        {
            if (ExchangeAdd_NoSync(&RefCount, -1) - 1 == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    String(const char* data);
    ~String() { GetData()->Release(); }

    const char* ToCStr() const { return GetData()->Data; }
    UPInt GetSize() const { return GetData()->GetSize(); }

protected:
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

// src: Scaleform GFx SDK (StringBuffer, reduced)
class StringBuffer
{
public:
    void AppendString(const char* putf8str, SPInt utf8StrSz = -1);

    char* pData;    // 00
};

namespace GFx {

// The indentation level and text of a font manager dump.  Reasoned names.
struct FontDumpBuffer
{
    int Level;              // 00
    StringBuffer Buffer;    // 08
};

void AppendFontDumpLine(FontDumpBuffer* pdump, const char* line)
{
    if (!pdump)
        return;

    String indent("   ");
    for (int i = 0; i < pdump->Level; ++i)
        pdump->Buffer.AppendString(indent.ToCStr(), indent.GetSize());
    pdump->Buffer.AppendString(line);
    pdump->Buffer.AppendString("\n");
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AddSearchInfo_GFx_FontManager_5

// @f4 0x1422e0410  Scaleform/gfx/GFx_FontManager.cpp:683
namespace ns_Scaleform_GFx_FontManager_CreateFontHandleFromName {
extern void Scaleform_GFx_AddSearchInfo_GFx_FontManager_4(void *, const char *, const char *, const char *,
                          unsigned, const char *);
extern void Scaleform_GFx_AddSearchInfo_GFx_FontManager_3(void *, const char *, const char *, const char *,
                          unsigned, const char *, const char *, const char *,
                          unsigned);
extern void Scaleform_HashSetBase_Add_FontHandle(void *, const void *, const void *);
extern void Scaleform_RefCountImpl_Release(void *);
extern const char str_empty[], str_empty_72[], str_empty_42[];

namespace Scaleform {
class MemoryHeap {
public:
  struct Methods {
    void *inherited[10];
    void *(*Alloc)(MemoryHeap *, size_t, void *);
  } *methods;
  void *Alloc(size_t size) { return methods->Alloc(this, size, 0); }
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
class StringBuffer {
public:
  char *pData;
  size_t Size, BufferSize, GrowSize;
  bool LengthIsSize;
  MemoryHeap *pHeap;
  StringBuffer(MemoryHeap *);
  ~StringBuffer();
  void AppendString(const char *, __int64);
};
namespace Render {
class Font;
namespace Text {
class FontManagerBase {
public:
  void *methods;
  size_t RefCount;
  struct FontSearchPathInfo {
    int Indent;
    StringBuffer Info;
  };
};
class FontHandle {
public:
  virtual ~FontHandle();
  int RefCount;
  FontManagerBase *pFontManager;
  unsigned OverridenFontFlags;
  void *FontName;
  float FontScaleFactor;
  Font *pFont;
  FontHandle(FontManagerBase *, Font *, const char *, unsigned);
};
} // namespace Text
} // namespace Render
namespace GFx {
class MovieDef;
class FontResource {
public:
  char resourceState[24];
  Render::Font *pFont;
};
class FontHandle : public Render::Text::FontHandle {
public:
  MovieDef *pSourceMovieDef;
  FontHandle(const FontHandle &);
  FontHandle(Render::Text::FontManagerBase *manager, Render::Font *font,
             const char *name)
      : Render::Text::FontHandle(manager, font, name, 0) {}
  virtual ~FontHandle();
};
extern void AddSearchInfo(void *, const char *);
struct FontOwner {
  FontHandle *ptr;
  explicit FontOwner(FontHandle *font) : ptr(font) {}
  ~FontOwner() { if (ptr) Scaleform_RefCountImpl_Release(ptr); }
};
class FontManager : public Render::Text::FontManagerBase {

  struct FontSet {
    void *table;
  } CreatedFonts;

protected:
  FontHandle *FindOrCreateHandle(const char *, unsigned, FontResource **,
                                 FontSearchPathInfo *);

  FontHandle *CreateFontHandleFromName(const char *, unsigned,
                                       FontSearchPathInfo *);
};
// src: PC_PDB_2019 0x1422e0410
FontHandle *
FontManager::CreateFontHandleFromName(const char *pfontName,
                                      unsigned matchFontFlags,
                                      FontSearchPathInfo *searchInfo) {
  int indent = 0;
  FontHandle *key;
  if (searchInfo) {
    indent = searchInfo->Indent;
    Scaleform_GFx_AddSearchInfo_GFx_FontManager_4(searchInfo, "Searching for font: \"", pfontName,
                  str_empty_72, matchFontFlags, str_empty);
  }
  FontResource *pfoundFont = 0;
  FontHandle *phandle =
      FindOrCreateHandle(pfontName, matchFontFlags, &pfoundFont, searchInfo);
  if (!phandle && (matchFontFlags & 3)) {
    unsigned plainFlags = matchFontFlags & ~3u;
    if (searchInfo) {
      ++searchInfo->Indent;
      Scaleform_GFx_AddSearchInfo_GFx_FontManager_4(searchInfo, "Searching for font: \"", pfontName,
                    str_empty_72, plainFlags, str_empty);
    }
    FontOwner owner(FindOrCreateHandle(pfontName, plainFlags, 0, searchInfo));
    FontHandle *plain = owner.ptr;
    if (plain) {
      key = new (Scaleform_Memory_pGlobalHeap->Alloc(sizeof(FontHandle))) FontHandle(*plain);
      phandle = key;
      phandle->OverridenFontFlags |= matchFontFlags & 3;
      if (!searchInfo)
        Scaleform_HashSetBase_Add_FontHandle(&CreatedFonts, &CreatedFonts, &key);
      else
        Scaleform_GFx_AddSearchInfo_GFx_FontManager_3(searchInfo, "Font \"", pfontName, str_empty_72,
                      matchFontFlags, " will be generated from \"", pfontName,
                      str_empty_42, plainFlags);
    }
  }
  if (searchInfo)
    searchInfo->Indent = indent;
  if (phandle)
    return phandle;
  FontResource *found = pfoundFont;
  if (found) {
    if (searchInfo) {
      StringBuffer message(Scaleform_Memory_pGlobalHeap);
      message.AppendString("Empty font: \"", -1);
      message.AppendString(pfontName, -1);
      message.AppendString("\" is created", -1);
      AddSearchInfo(searchInfo, message.pData ? message.pData : str_empty);
    }
    void *storage = Scaleform_Memory_pGlobalHeap->Alloc(sizeof(FontHandle));
    if (storage) {
      key = new (storage) FontHandle(searchInfo ? 0 : this, found->pFont, pfontName);
      phandle = key;
      key->pSourceMovieDef = 0;
    } else {
      key = phandle = 0;
    }
    if (!searchInfo)
      Scaleform_HashSetBase_Add_FontHandle(&CreatedFonts, &CreatedFonts, &key);
  }
  if (!phandle)
    AddSearchInfo(searchInfo, "Font not found.");
  return phandle;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_FontManager_CreateFontHandleFromName

// @f4 0x1422e1a60  Scaleform/gfx/GFx_FontManager.cpp:107
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_GFx_FontManager_commonInit {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::Text::FontHandle, GFx::FontHandle vftables
extern const void* const Scaleform_Render_Text_FontHandle_vftable[];
extern const void* const Scaleform_GFx_FontHandle_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* GetPtr() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    class StringLH
    {
    public:
        StringLH();

        void* pData;
    };

    namespace Render
    {
        class Font : public RefCountVImpl
        {
        };

        namespace Text
        {
            class FontManagerBase : public RefCountBase<FontManagerBase, 74>
            {
            };

            class SF_NOVTABLE FontHandle : public RefCountBase<FontHandle, 74>
            {
            public:
                FontHandle(FontManagerBase* pmanager, Font* pfont, unsigned overridenFontFlags = 0)
                    : pFontManager(pmanager), OverridenFontFlags((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_Text_FontHandle_vftable, overridenFontFlags)),
                      FontScaleFactor(1.0f), pFont(pfont)
                {
                }

                FontManagerBase* pFontManager;
                unsigned OverridenFontFlags;
                StringLH FontName;
                float FontScaleFactor;
                Ptr<Font> pFont;
            };
        }
    }

    namespace GFx
    {
        class ResourceLib;
        class ResourceBinding;
        class MovieDef : public RefCountVImpl
        {
        };
        class MovieDataDef;
        class MovieDefImpl;
        class ResourceWeakLib;
        class FontManagerStates;

        class FontData : public Render::Font
        {
        public:
            FontData();

            static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(75)); }
            static void operator delete(void* p, const void* paddr);

            // stand-in layout (PDB size 136)
            void* unk10;
            void* unk18;
            void* unk20;
            void* unk28;
            void* unk30;
            void* unk38;
            void* unk40;
            void* unk48;
            void* unk50;
            void* unk58;
            void* unk60;
            void* unk68;
            void* unk70;
            void* unk78;
            void* unk80;
        };

        class ResourceKey
        {
        public:
            void* pKeyInterface;
            void* hKeyData;
        };

        class Resource
        {
        public:
            void Release();

            const void* const* vfptr;
            int RefCount;
            ResourceLib* pLib;
        };

        class FontResource : public Resource
        {
        public:
            FontResource(Render::Font* pfont, ResourceBinding* pbinding);

            static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(2)); }
            static void operator delete(void* p, const void* paddr);

            Render::Font* GetFont() const { return pFont.GetPtr(); }

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        class FontManager;

        class SF_NOVTABLE FontHandle : public Render::Text::FontHandle
        {
        public:
            FontHandle(FontManager* pmanager, FontResource* pfont, unsigned overridenFontFlags = 0, MovieDef* pdefImpl = 0);

            Ptr<MovieDef> pSourceMovieDef;
        };

        template <class C>
        class ArrayStandIn
        {
        public:
            C* Data;
            UPInt Size;
            UPInt Capacity;
        };

        class FontManager : public Render::Text::FontManagerBase
        {
        public:
            void commonInit();

            void* CreatedFonts;
            ArrayStandIn<Ptr<MovieDataDef> > FontMovies;
            MovieDefImpl* pDefImpl;
            ResourceWeakLib* pWeakLib;
            FontManagerStates* pState;
            Ptr<FontHandle> pEmptyFont;
        };

        inline FontHandle::FontHandle(FontManager* pmanager, FontResource* pfont, unsigned overridenFontFlags, MovieDef* pdefImpl)
            : Render::Text::FontHandle(pmanager, pfont->GetFont(), overridenFontFlags), pSourceMovieDef((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_FontHandle_vftable, pdefImpl))
        {
        }

        // src: PC_PDB_2019 0x1422e1a60
        void FontManager::commonInit()
        {
            Ptr<FontData> pemptyData = *new (this) FontData();
            Ptr<FontResource> pemptyRes = *new (this) FontResource(pemptyData, 0);
            pEmptyFont = *new FontHandle(0, pemptyRes);
        }
    }
}
}   // namespace ns_Scaleform_GFx_FontManager_commonInit
#pragma pop_macro("SF_NOVTABLE")
